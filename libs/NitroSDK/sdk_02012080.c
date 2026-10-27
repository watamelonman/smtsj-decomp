#include "types.h"

/** Largest digit/precision count both formatters accept. MSL formats into a
 * 512-byte working buffer per conversion; 509 leaves headroom for the sign,
 * the `0x`/`0X` prefix, the radix point and the terminator. The original tests
 * this bound literally, so the value is not adjustable. */
#define MAX_FORMAT_DIGITS 509

/** MSL conversion format flags. The integers match the print_format byte
 * fields parsed by func_02011af0 in the neighbouring unit. */
enum justification_options { left_justification, right_justification, zero_fill };
/** Sign rendering selected by '+' and ' '. */
enum sign_options { only_minus, sign_always, space_holder };
/** Length modifiers; only the first entry matters to the routines below. */
enum argument_options {
    normal_argument,
    char_argument,
    short_argument,
    long_argument,
    long_long_argument,
    long_double_argument,
    wchar_argument
};

/** Format descriptor passed by value, as the AAPCS register layout proves: the
 * callee reads the first six bytes from r2/r3 and the two ints from the stack.
 * The fixed fields are the public MSL print_format. */
typedef struct {
    unsigned char justification_options;
    unsigned char sign_options;
    unsigned char precision_specified;
    unsigned char alternate_form;
    unsigned char argument_options;
    unsigned char conversion_char;
    int field_width;
    int precision;
} print_format;

/** Local decimal view used by double2hex. The first byte is the sign, +2 the
 * signed exponent, +4 the digit count and +5 the ASCII digits. The 32-digit
 * text matches the 0x20 digit request double2hex passes to func_0201c7c8;
 * callers own the storage. */
typedef struct decimal {
    s8 sign;
    s8 pad;
    s16 exponent;
    struct {
        unsigned char length;
        unsigned char text[32];
        unsigned char pad;
    } sig;
} decimal;

/** Precision request for func_0201c7c8; only the digit count at +2 is read. */
typedef struct decform {
    char style;
    char pad;
    short digits;
} decform;

/** Unsigned 32-bit division intrinsic: returns the quotient in r0 and the
 * remainder in r1. */
extern u32 _u32_div_f(u32 value, u32 divisor);
/** MSL double equality comparison; returns nonzero (1) when the values are
 * equal and zero otherwise (the MSL `_deq` contract). */
extern int _deq(double left, double right);
/** MSL fabs: clears the sign bit of the double. */
extern double func_0201b3ec(double value);
/** MSL __num2dec: converts a double to the caller-owned decimal digits. */
extern void func_0201c7c8(const decform *format, double number, decimal *value);

/** MSL double2hex literals for zero, infinities and NaNs. They live in the
 * shared MSL data gap, so the original object refers to them by symbol. */
extern const char data_0213d1bc[], data_0213d1c4[], data_0213d1cc[];
extern const char data_0213d1d4[], data_0213d1d8[], data_0213d1dc[];
extern const char data_0213d1e4[], data_0213d1ec[], data_0213d1f0[];

/** Integer-to-ASCII conversion (public MSL `long2str`).
 * Writes backwards from `buff`, returns a pointer to the first digit and stores
 * a NUL at buff[-1], so the caller passes the end of its digit storage. The
 * zero case returns the empty string unless a precision or alternate octal
 * output forces a digit. The conversion character selects the base and case;
 * a negative value is negated except for INT_MIN, whose magnitude cannot be
 * represented as a signed value. */
char *func_02012080(s32 num, char *buff, print_format format)
{
    u32 unsigned_num, base;
    s8 *p;
    int n, digits;
    int minus = 0;
    unsigned_num = num;
    minus = 0;

    p = (s8 *)buff;
    *--p = 0;
    digits = 0;

    if (!num && !format.precision &&
        !(format.alternate_form && format.conversion_char == 'o')) {
        return (char *)p;
    }

    switch (format.conversion_char) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            if (num != (s32)0x80000000)
                unsigned_num = -num;
            minus = 1;
        }
        break;
    case 'o':
        base = 8;
        format.sign_options = only_minus;
        break;
    case 'u':
        base = 10;
        format.sign_options = only_minus;
        break;
    case 'x':
    case 'X':
        base = 16;
        format.sign_options = only_minus;
        break;
    }

    do {
        n = unsigned_num % base;
        unsigned_num /= base;
        if (n < 10) {
            n += '0';
        } else {
            n -= 10;
            if (format.conversion_char == 'x') {
                n += 'a';
            } else {
                n += 'A';
            }
        }
        *--p = n;
        ++digits;
    } while (unsigned_num != 0);

    if (base == 8 && format.alternate_form && *p != '0') {
        *--p = '0';
        ++digits;
    }

    if (format.justification_options == zero_fill) {
        format.precision = format.field_width;
        if (minus || format.sign_options != only_minus)
            --format.precision;
        if (base == 16 && format.alternate_form)
            format.precision -= 2;
    }

    if ((s8 *)buff - p + format.precision > MAX_FORMAT_DIGITS)
        return 0;

    while (digits < format.precision) {
        *--p = '0';
        ++digits;
    }

    if (base == 16 && format.alternate_form) {
        *--p = format.conversion_char;
        *--p = '0';
    }

    if (minus) {
        *--p = '-';
    } else if (format.sign_options == sign_always) {
        *--p = '+';
    } else if (format.sign_options == space_holder) {
        *--p = ' ';
    }

    return (char *)p;
}

/** Hexadecimal floating-point conversion (public MSL `double2hex`). Produces
 * `0x1.<hex>p<exp>` from the IEEE-754 bits and handles zero, infinity and NaN
 * with the shared strings above. `buff` is caller-owned; for the special
 * values the returned pointer is up to six bytes before it, matching the
 * original's negative write headroom. The machine is little-endian, so the
 * local double is byte-reversed before the big-endian-style mantissa walk.
 * See DEC-046 for why both that reversal and the `long double` staging below
 * are kept. */
char *func_020125c8(double num, char *buff, print_format format)
{
    char *p;
    unsigned char *q;
    unsigned char working_byte;
    int expbits, expmask;
    unsigned snum;
    long exp;
    print_format exp_format;
    int hex_precision;
    int mantissa_bit;
    decform form;
    decimal dec;

    /* The original stages the argument through a long-double local and takes
     * its short view before the precision test; retaining both reproduces its
     * early argument copies and stack layout (the values are otherwise
     * unread once func_0201c7c8 supplies the decimal form). See DEC-046. */
    long double ld;
    signed short *sptr;
    p = buff;
    ld = num;
    sptr = (signed short *)&ld;
    if (format.precision > MAX_FORMAT_DIGITS) {
        return 0;
    }

    form.style = (char)0;
    form.digits = 0x20;
    func_0201c7c8(&form, num, &dec);

    if (_deq(0.0, func_0201b3ec(num))) {
        p = buff - 6;
        __memcpy(p, data_0213d1bc, 6);
        return p;
    }

    if (dec.sig.text[0] == 'I') {
        if (dec.sign) {
            p = buff - 5;
            if (format.conversion_char == 'A')
                __memcpy(p, data_0213d1c4, 5);
            else
                __memcpy(p, data_0213d1cc, 5);
        } else {
            p = buff - 4;
            if (format.conversion_char == 'A')
                __memcpy(p, data_0213d1d4, 4);
            else
                __memcpy(p, data_0213d1d8, 4);
        }
        return p;
    } else if (dec.sig.text[0] == 'N') {
        if (dec.sign) {
            p = buff - 5;
            if (format.conversion_char == 'A')
                __memcpy(p, data_0213d1dc, 5);
            else
                __memcpy(p, data_0213d1e4, 5);
        } else {
            p = buff - 4;
            if (format.conversion_char == 'A')
                __memcpy(p, data_0213d1ec, 4);
            else
                __memcpy(p, data_0213d1f0, 4);
        }
        return p;
    }

    exp_format.justification_options = right_justification;
    exp_format.sign_options = sign_always;
    exp_format.precision_specified = 0;
    exp_format.alternate_form = 0;
    exp_format.argument_options = 0;
    exp_format.field_width = 0;
    exp_format.precision = 1;
    exp_format.conversion_char = 'd';

    /* Reverse the local double to the big-endian element order the mantissa
     * walk below assumes. See DEC-046. */
    {
        int i;
        s8 *rev = (s8 *)&num;
        for (i = 0; i < 4; i++) {
            s8 tmp = rev[i];
            rev[i] = rev[7 - i];
            rev[7 - i] = tmp;
        }
    }

    expbits = 11;
    expmask = 0x7FF;

    snum = ((unsigned char *)&num)[0] << 25;
    if (expbits > 7)
        snum |= ((unsigned char *)&num)[1] << 17;
    if (expbits > 15)
        snum |= ((unsigned char *)&num)[2] << 9;
    if (expbits > 23)
        snum |= ((unsigned char *)&num)[3] << 1;

    snum = (snum >> (32 - expbits)) & expmask;
    exp = snum - 0x3FF;

    p = func_02012080(exp, buff, exp_format);

    if (format.conversion_char == 'a')
        *--p = 'p';
    else
        *--p = 'P';

    mantissa_bit = (1 + expbits + format.precision * 4) - 1;

    q = (unsigned char *)&num;

    for (hex_precision = format.precision; hex_precision >= 1; hex_precision--) {
        if (mantissa_bit < 64) {
            int mantissa_byte;

            mantissa_byte = mantissa_bit >> 3;
            working_byte = (*(q + mantissa_byte)) >> (7 - (mantissa_bit & 7));

            if ((mantissa_bit & ~7) != ((mantissa_bit - 4) & ~7)) {
                working_byte |= ((*(q + (mantissa_byte - 1))) << 8) >>
                                (7 - ((mantissa_bit) & 7));
            }

            if ((working_byte &= 0xF) < 10) {
                working_byte += '0';
            } else if (format.conversion_char == 'a') {
                working_byte += 'a' - 10;
            } else {
                working_byte += 'A' - 10;
            }
        } else {
            working_byte = '0';
        }

        *--p = working_byte;
        mantissa_bit -= 4;
    }

    if (format.precision || format.alternate_form)
        *--p = '.';

    *--p = '1';

    if (format.conversion_char == 'a') {
        *--p = 'x';
    } else {
        *--p = 'X';
    }

    *--p = '0';

    if (dec.sign) {
        *--p = '-';
    } else if (format.sign_options == sign_always) {
        *--p = '+';
    } else if (format.sign_options == space_holder) {
        *--p = ' ';
    }

    return p;
}
