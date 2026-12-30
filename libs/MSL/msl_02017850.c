#include "libs/MSL/msl_02017850.h"

/** Existing MSL errno storage; math domain errors use EDOM = 33. */
extern int data_02155d30;
/** Existing MSL zero used to raise domain exceptions through division. */
extern double data_02155d3c;
/** MSL zero operand for the natural logarithm's zero and negative paths. */
extern double data_02155d34;
/** Natural logarithm kernel used by the base-ten conversion. */
extern double func_02017f9c(double value);
/** MSL binary64 division entry point used by the logarithm series. */
extern double _ddiv(double left, double right);
static const double two54 = 1.80143985094819840000e+16;
static const double ln2_hi = 6.93147180369123816490e-01;
static const double ln2_lo = 1.90821492927058770002e-10;
static const double Lg1 = 6.666666666666735130e-01;
static const double Lg2 = 3.999999999940941908e-01;
static const double Lg3 = 2.857142874366239149e-01;
static const double Lg4 = 2.222219843214978396e-01;
static const double Lg5 = 1.818357216161805012e-01;
static const double Lg6 = 1.531383769920937332e-01;
static const double Lg7 = 1.479819860511658591e-01;
static const double ivln10 = 4.34294481903251816668e-01;
static const double log10_2hi = 3.01029995663611771306e-01;
static const double log10_2lo = 3.69423907715893078616e-13;

/** ROM symbol _dadd is binary64 subtraction, identified by its archived
 * MSL _dsub body and the cosine/sine negation paths; preserve its relocation. See DEC-541. */
extern double _dadd(double left, double right);
/** Cosine kernel: arguments are the two parts of a reduced radian angle. */
extern double func_0201a0fc(double high, double low);
/** Sine kernel: tail_present indicates whether low contributes to the angle. */
extern double func_0201afd8(double high, double low, int tail_present);
/** Reduce radians by pi/2 into two caller-owned doubles; return the quadrant. */
extern int func_02019a34(double value, double *remainder);
/** ROM binary64 addition routine, identified by archived MSL _d_add. */
extern double func_0201cff0(double left, double right);
/** Convert a nonnegative integral double to an unsigned 64-bit integer. */
extern u64 func_0201d458(double value);
/** Convert an unsigned integer to numeric decimal digits in borrowed storage. */
extern void func_0201bb74(MslDecimal *value, u64 integer);
/** Write the numeric decimal representation of two raised to exponent. */
extern void func_0201be60(MslDecimal *value, int exponent);
/** Multiply decimal magnitudes into caller-owned output; inputs remain borrowed. */
extern void func_0201bc40(MslDecimal *out, const MslDecimal *left,
                          const MslDecimal *right);

/** Decimal digit strings for the tabulated powers of two, held in rodata. */
extern const char data_0213d23c[], data_0213d26c[], data_0213d294[], data_0213d2ac[],
    data_0213d2bc[], data_0213d2c4[], data_0213d2cc[], data_0213d2d4[], data_0213d2dc[],
    data_0213d2e0[], data_0213d2e4[], data_0213d2e8[], data_0213d2ec[], data_0213d2f0[],
    data_0213d2f4[], data_0213d2f8[], data_0213d2fc[], data_0213d300[], data_0213d304[],
    data_0213d308[], data_0213d30c[];

/** MSL double-precision routine; the thunks only forward to it. */
extern double func_02017058(double value);
/** MSL double-precision routine; the thunks only forward to it. */
extern double func_02017850(double value);
/** MSL double-precision routine; the thunks only forward to it. */
extern double func_020186d4(double value);
/** MSL double-precision routine; the thunks only forward to it. */
extern double func_020188ac(double base, double exponent);

/** Shared MSL binary64 positive infinity literal and decimal conversion tables. */
extern const float data_0213cf90;
extern const double data_0213d1fc[8];
extern const char data_0213d310[];

/** MSL runtime conversion and comparison entry points used by __dec2num. */
extern double _dflt(int value);
extern double _dfltu(u32 value);
extern double _f2d(float value);
extern int _deq(double left, double right);
extern int _dfix(double value);
extern int func_0201a41c(double *x, double *y, int e0, int nx, int prec,
                         const int *ipio2);
/** Preceding code symbol used to anchor the rodata npio2_hw table (see DEC-009). */
extern void func_021261d8(void);

/** MSL heap operation: arena index, heap index and block pointer.
 * A negative heap index selects the arena's default heap, which is how the
 * free wrapper below reaches the allocator. */
extern s32 func_02007170(s32 arena, s32 heap, void *block);

/** MSL decimal mantissa increment helper. It adds one to the n-digit decimal
 * mantissa, carrying toward the most significant digit and bumping the
 * exponent on overflow. This routine is still delinked assembly (see the
 * function document), but func_0201bb34 calls it with the decimal state. */
extern void func_0201bae4(MslDecimal *value, int digits);

/** MSL exponent helper: rebuilds a double from a mantissa and binary exponent
 * (ldexp-style combine); it is the inverse of func_0201b5cc. */
extern double func_0201b688(double value, int exponent);

/** Forward a double to func_02017058.
 * Evidence: the body loads the target address and branches with the argument
 * registers untouched, and libs/CRI callers pass a double produced by _f2d. */
double func_0201ba48(double value)
{
    return func_02017058(value);
}

/** Forward a double to func_02017850.
 * Evidence: same untouched-register tail call; the caller in
 * libs/CRI/cri_0208aba0.c passes the result of _f2d. */
double func_0201ba54(double value)
{
    return func_02017850(value);
}

/** Forward a double to func_020186d4.
 * Evidence: same untouched-register tail call and a double argument at every
 * libs/CRI call site. */
double func_0201ba60(double value)
{
    return func_020186d4(value);
}

/** Forward two doubles to func_020188ac.
 * Evidence: same untouched-register tail call; libs/CRI/cri_0208aba0.c calls
 * it as a two-argument power helper. */
double func_0201ba6c(double base, double exponent)
{
    return func_020188ac(base, exponent);
}

/** Decide whether the decimal mantissa must round up at digit `digits`.
 * Evidence: the body compares the digit at that index with 5, scans the
 * following digits for a nonzero value when it is exactly 5, and otherwise
 * tests the previous digit's low bit, which is round-half-to-even. Returns 1
 * to increment the mantissa and -1 to round down; func_0201bb34 tests the
 * sign of this result. */
int func_0201ba78(MslDecimal *value, int digits)
{
    u8 *p = value->digits + digits;

    if (*p > 5)
        return 1;
    if (*p < 5)
        return -1;
    {
        u8 *end = value->digits + value->length;
        for (p++; p < end; p++) {
            if (*p != 0)
                return 1;
        }
    }
    if (value->digits[digits - 1] & 1)
        return 1;
    return -1;
}

/** Do nothing.
 * Evidence: the delinked body is a single `bx lr`, so the routine has no
 * observable effect; the name stays neutral because no caller identifies it. */
void func_0201bb30(void)
{
}

/** Clear the sign bit of a double in place.
 * Evidence: the body loads the high word of the first argument and masks it
 * with 0x7fffffff; the low word is returned unchanged. The name stays neutral
 * because no caller or string identifies the intended math entry point. */
double func_0201b3ec(double value)
{
    MslDoubleBits *bits = (MslDoubleBits *)&value;
    bits->words[1] &= 0x7fffffff;
    return value;
}

/** Copy the sign of `sign_source` onto `magnitude`.
 * Evidence: the body clears the high-word sign of the first double argument
 * and ORs in the high-word sign of the second, which is copysign semantics.
 * Both arguments are doubles at the ABI level (two core registers each). */
double func_0201b254(double magnitude, double sign_source)
{
    ((MslDoubleBits *)&magnitude)->words[1] =
        (((MslDoubleBits *)&magnitude)->words[1] & 0x7fffffff) |
        (((MslDoubleBits *)&sign_source)->words[1] & 0x80000000);
    return magnitude;
}

/** Set the digit count of a decimal value and propagate a rounding increment.
 * Evidence: the body stores the new count at +4, asks func_0201ba78 whether the
 * digit string is usable, and only then calls func_0201bae4 to increment the
 * mantissa. Both helpers use the same decimal state. The name stays neutral
 * because no caller or string identifies the public formatting entry point. */
void func_0201bb34(MslDecimal *value, int digits)
{
    int result;

    if (digits <= 0)
        return;
    if (digits >= value->length)
        return;

    result = func_0201ba78(value, digits);
    value->length = digits;
    if (result < 0)
        return;
    func_0201bae4(value, digits);
}

/** Parse the integer digit run at `text` into `value`, then decide the rounding
 * flag from the first discarded character. Evidence: the body copies at most
 * 32 characters minus '0' into digits[+5], stores the count at +4 and the
 * binary exponent at +2, then compares the next character with 5 and scans
 * following zeros before calling func_0201bae4. This is MSL's `__str2dec`
 * (the same routine is reconstructed under that name in the public MSL
 * sources), with the sign byte cleared first. */
void func_0201bdc4(MslDecimal *value, const s8 *text, s16 exponent)
{
    int i = 0;
    int c;

    value->exponent = exponent;
    value->sign = 0;
    while (i < 32 && *text != 0) {
        value->digits[i++] = *text++ - '0';
    }
    value->length = i;
    c = *text;
    if (c == 0)
        return;
    if (c < 5)
        return;
    if (c > 5)
        goto round;
    c = text[1];
    text++;
    if (c != 0) {
        do {
            if (c != '0')
                goto round;
            c = *++text;
        } while (c != 0);
    }
    if ((value->digits[i - 1] & 1) == 0)
        return;
round:
    func_0201bae4(value, value->length);
}

/** Add an integer to a double's binary exponent.
 * Evidence: the body splits the double with func_0201b5cc, adds the third
 * argument to the stored exponent, then rebuilds the double with
 * func_0201b688. The name stays neutral because no caller or string identifies
 * the public math entry point. */
double func_0201cfac(double value, int exponent_adjust)
{
    int exponent;

    value = func_0201b5cc(value, &exponent);
    exponent += exponent_adjust;
    return func_0201b688(value, exponent);
}

/** Population count of a 64-bit word. Evidence: the body is the standard
 * 64-bit SWAR sequence with the masks 0x55555555, 0x33333333 and 0x0f0f0f0f,
 * then adds the two halves and returns the low byte. The dtoa caller subtracts
 * the count from 53 to size the significant-digit run of a normalised
 * mantissa. The value is passed as one u64 so the ABI keeps it in r0/r1. */
int func_0201ce94(u64 value)
{
    value = value - ((value >> 1) & 0x5555555555555555ULL);
    value = (value & 0x3333333333333333ULL) +
            ((value >> 2) & 0x3333333333333333ULL);
    value = (value + (value >> 4)) & 0x0f0f0f0f0f0f0f0fULL;
    value = value + (value >> 8);
    value = value + (value >> 16);
    value = value + (value >> 32);
    return value & 0xff;
}

/** Return the sign bit of `value` as an s32.
 * Evidence: the high word of the double argument is masked with 0x80000000.
 * The argument is spilled to the stack because the code inspects its
 * representation; aliasing the parameter is what produces the 16-byte save. */
s32 func_0201cf28(double value)
{
    return ((MslDoubleBits *)&value)->words[1] & 0x80000000;
}

/** Classify a double by its IEEE-754 bit pattern. Evidence: the body masks the
 * high word with 0x7ff00000 and returns 3 for zero, 5 for a denormal, 2 for an
 * infinity, 1 for a NaN and 4 for a normal value; the mantissa/low-word tests
 * distinguish zero from denormal and infinity from NaN. Callers compare the
 * result with 1 and 2, matching the NaN/infinity checks in func_0201c648. */
int func_0201cf3c(double value)
{
    u32 exponent = ((u32 *)&value)[1] & 0x7ff00000;

    if (exponent == 0)
        goto zero;
    if (exponent != 0x7ff00000)
        goto normal;
    if ((((u32 *)&value)[1] & 0xfffff) != 0 || ((u32 *)&value)[0] != 0)
        return 1;
    return 2;
zero:
    if ((((u32 *)&value)[1] & 0xfffff) != 0 || ((u32 *)&value)[0] != 0)
        return 5;
    return 3;
normal:
    return 4;
}

/** Release `block` through MSL's arena allocator.
 * Evidence: forwards arena 0 and heap -1 to func_02007170, the MSL allocation
 * entry point; func_020117f0 calls it only for a non-null pointer and discards
 * the result, as free does. */
s32 func_0201cfd8(void *block)
{
    return func_02007170(0, -1, block);
}

/** Return the largest positive signed 32-bit value.
 * Evidence: the body complements 0x80000000, leaving 0x7fffffff. */
s32 func_0201e048(void)
{
    return 0x7fffffff;
}

/** Convert a double to internal numeric decimal digits for formatting. */
extern void func_0201c648(MslDecimal *value, double number);

/** Split a finite double into a signed fraction and binary exponent.
 * Evidence: IEEE exponent mask and 2^54 scaling match MSL frexp semantics;
 * zero and nonfinite inputs are returned unchanged with exponent zero.
 * The named archived MSL frexp body is cited in the function document. */
double func_0201b5cc(double value, int *exponent)
{
    int high = ((int *)&value)[1];
    int low = ((int *)&value)[0];
    int magnitude = high & 0x7fffffff;
    *exponent = 0;
    if (magnitude >= 0x7ff00000 || (magnitude | low) == 0)
        return value;
    if (magnitude < 0x100000) {
        value *= 18014398509481984.0;
        *exponent = -54;
        high = ((int *)&value)[1];
        magnitude = high & 0x7fffffff;
    }
    *exponent += (magnitude >> 20) - 1022;
    ((int *)&value)[1] = (high & 0x800fffff) | 0x3fe00000;
    return value;
}

/** Compare unsigned decimal magnitudes for equality, ignoring trailing zeros.
 * Evidence: exponent comparison followed by paired digits and a zero-tail scan;
 * a leading zero represents zero regardless of the exponent. This matches
 * archived MSL __equals_dec (source link in the function document). */
int func_0201c1e4(const MslDecimal *left, const MslDecimal *right)
{
    int i, length;
    if (left->digits[0] == 0)
        return right->digits[0] == 0;
    if (right->digits[0] == 0)
        return left->digits[0] == 0;
    if (left->exponent == right->exponent) {
        length = left->length;
        if (length > right->length)
            length = right->length;
        for (i = 0; i < length; i++) {
            if (left->digits[i] != right->digits[i])
                return 0;
        }
        if (length == left->length)
            left = right;
        for (; i < left->length; i++) {
            if (left->digits[i] != 0)
                return 0;
        }
        return 1;
    }
    return 0;
}

/** Order unsigned decimal magnitudes, ignoring trailing zeros.
 * Evidence: zero checks, signed exponent ordering and lexicographic digits;
 * signs are deliberately not consulted by this internal magnitude helper.
 * See archived MSL __less_dec, cited in the function document. */
int func_0201c2c4(const MslDecimal *left, const MslDecimal *right)
{
    int i, length;
    if (left->digits[0] == 0)
        return right->digits[0] != 0;
    if (right->digits[0] == 0)
        return 0;
    if (left->exponent == right->exponent) {
        length = left->length;
        if (length > right->length)
            length = right->length;
        for (i = 0; i < length; i++) {
            if (left->digits[i] < right->digits[i])
                return 1;
            if (right->digits[i] < left->digits[i])
                return 0;
        }
        if (length == left->length) {
            for (; i < right->length; i++) {
                if (right->digits[i] != 0)
                    return 1;
            }
        }
        return 0;
    }
    return left->exponent < right->exponent;
}

/** Subtract decimal magnitude `right` from `left` into caller-owned `result`,
 * where left >= right; rounds half-to-even on discarded right digits and trims
 * leading/trailing zeros. Inputs contain numeric digits (0..9); `result` may
 * alias neither input. Evidence: public MSL __minus_dec in zeldaret/tp
 * ansi_fp.c matches the borrow, rounding and normalization loops byte for byte. */
void func_0201c3a4(MslDecimal *z, const MslDecimal *x, const MslDecimal *y)
{
    int zlen, dexp;
    u8 *ib, *i, *ie;
    const u8 *jb, *j, *jn;

    *z = *x;

    if (y->digits[0] == 0)
        return;

    zlen = z->length;
    if (zlen < y->length)
        zlen = y->length;

    dexp = z->exponent - y->exponent;
    zlen += dexp;

    if (zlen > 32)
        zlen = 32;

    while (z->length < zlen) {
        z->digits[z->length++] = 0;
    }

    ib = z->digits;
    i = ib + zlen;

    if (y->length + dexp < zlen) {
        i = ib + (y->length + dexp);
    }

    jb = y->digits;
    j = jb + (i - ib - dexp);
    jn = j;

    while (i > ib && j > jb) {
        i--;
        j--;
        if (*i < *j) {
            u8 *k = i - 1;
            while (*k == 0)
                k--;
            while (k != i) {
                --*k;
                *++k += 10;
            }
        }
        *i -= *j;
    }

    if (jn - jb < y->length) {
        int round_down = 0;
        if (*jn < 5)
            round_down = 1;
        else if (*jn == 5) {
            const u8 *ibPtr = y->digits + y->length;

            for (j = jn + 1; j < ibPtr; j++) {
                if (*j != 0)
                    goto done;
            }
            i = ib + (jn - jb) + dexp - 1;
            if (*i & 1)
                round_down = 1;
        }
        if (round_down) {
            if (*i < 1) {
                u8 *k = i - 1;
                while (*k == 0)
                    k--;
                while (k != i) {
                    --*k;
                    *++k += 10;
                }
            }
            *i -= 1;
        }
    }
done:
    for (i = ib; *i == 0; ++i) {
    }

    if (i > ib) {
        u8 dl = (u8)(i - ib);
        z->exponent -= dl;
        ie = ib + z->length;
        for (; i < ie; ++i, ++ib)
            *ib = *i;
        z->length -= dl;
    }

    ib = z->digits;
    for (i = ib + z->length; i > ib;) {
        i--;
        if (*i != 0)
            break;
    }
    z->length = (u8)(i - ib + 1);
}

/** Multiply decimal magnitudes, retaining at most 32 digits with ties-to-even
 * rounding. Inputs contain numeric digits (0..9), rather than ASCII; the
 * caller supplies output storage distinct from both inputs.
 * Evidence: public MSL __timesdec in zeldaret/tp ansi_fp.c matches
 * the original column products, carry propagation and rounding helper. */
void func_0201bc40(MslDecimal *result, const MslDecimal *x, const MslDecimal *y)
{
    unsigned int accumulator = 0;
    unsigned char mantissa[32 * 2];
    int i = x->length + y->length - 1;
    unsigned char *pDigit;
    unsigned char *ip = mantissa + i + 1;
    unsigned char *ep = ip;

    result->sign = 0;

    for (; i > 0; i--) {
        int k = y->length - 1;
        int j = i - k - 1;
        int l;
        int t;
        const unsigned char *jp;
        const unsigned char *kp;

        if (j < 0) {
            j = 0;
            k = i - 1;
        }

        jp = x->digits + j;
        kp = y->digits + k;
        l = k + 1;
        t = x->length - j;

        if (l > t)
            l = t;

        for (; l > 0; l--, jp++, kp--) {
            accumulator += *jp * *kp;
        }

        *--ip = (unsigned char)(accumulator % 10);
        accumulator /= 10;
    }

    result->exponent = (short)(x->exponent + y->exponent);

    if (accumulator) {
        *--ip = (unsigned char)(accumulator);
        result->exponent++;
    }

    for (i = 0; i < 32 && ip < ep; i++, ip++) {
        result->digits[i] = *ip;
    }
    result->length = (unsigned char)(i);

    if (ip < ep && *ip >= 5) {
        if (*ip == 5) {
            unsigned char *jp = ip + 1;
            for (; jp < ep; jp++) {
                if (*jp != 0)
                    goto round;
            }
            if ((ip[-1] & 1) == 0)
                return;
        }
    round:
        func_0201bae4(result, result->length);
    }
}

/** Convert binary64 to a decimal magnitude, then restore its sign.
 * Output is caller-owned; digits are numeric, with 'N' and 'I' reserved for
 * NaN and infinity. The sign is retained even for zero.
 * Evidence: archived MSL __num2dec_internal has identical classification,
 * frexp, trailing-bit count, power-of-two and decimal multiplication calls.
 * A separate bit copy keeps the fraction available across the count helper. */
void func_0201c648(MslDecimal *value, double number)
{
    int exponent, bits;
    double fraction, bitcopy;
    MslDecimal integer, power;
    u64 mantissa;
    s8 sign = func_0201cf28(number) != 0;
    if (number == 0.0) {
        value->sign = sign;
        value->exponent = 0;
        value->length = 1;
        value->digits[0] = 0;
        return;
    }
    if (func_0201cf3c(number) <= 2) {
        value->sign = sign;
        value->exponent = 0;
        value->length = 1;
        value->digits[0] = func_0201cf3c(number) == 1 ? 'N' : 'I';
        return;
    }
    if (sign)
        number = _dadd(0.0, number);
    fraction = func_0201b5cc(number, &exponent);
    bitcopy = fraction;
    mantissa = *(u64 *)&bitcopy | 0x0010000000000000ULL;
    bits = 53 - func_0201ce94((mantissa & -mantissa) - 1);
    func_0201be60(&power, exponent - bits);
    func_0201bb74(&integer, func_0201d458(func_0201b688(fraction, bits)));
    func_0201bc40(value, &integer, &power);
    value->sign = sign;
}
/** Produce ASCII digits at the requested precision (capped at 32).
 * Evidence: converter call, decimal rounding helper, zero padding, exponent
 * adjustment, and addition of '0'; special markers above nine pass through.
 * See archived MSL __num2dec, cited in the function document. */
void func_0201c7c8(const MslDecimalFormat *format, double number, MslDecimal *value)
{
    int precision = format->digits;
    int i;
    func_0201c648(value, number);
    if (value->digits[0] > 9)
        return;
    if (precision > 32)
        precision = 32;
    func_0201bb34(value, precision);
    while (value->length < precision)
        value->digits[value->length++] = 0;
    value->exponent -= value->length - 1;
    for (i = 0; i < value->length; i++)
        value->digits[i] += '0';
}

/** Convert a decimal value to binary64 (MSL `__dec2num`).
 * Evidence: the public MSL ansi_fp.c body matches the decimal copy, power-of-ten
 * accumulation, overflow clamp, neighbour refinement loop and sign restore
 * instruction for instruction. `pow` is reached through the two-argument
 * wrapper func_0201ba6c, while shared constants/tables live at the relocated
 * data symbols data_0213cf90, data_0213d310 and data_0213d1fc. */
double func_0201c870(const MslDecimal *d)
{
    if (d->length == 0) {
        return func_0201b254(0.0, d->sign == 0 ? 1.0 : -1.0);
    }

    switch (d->digits[0]) {
    case '0':
        return func_0201b254(0.0, d->sign == 0 ? 1.0 : -1.0);
    case 'I':
        return func_0201b254((double)data_0213cf90,
                             d->sign == 0 ? 1.0 : -1.0);
    case 'N': {
        double result;
        u64 *ll = (u64 *)&result;

        *ll = 0x7FF0000000000000ULL;
        if (d->sign)
            *ll |= 0x8000000000000000ULL;
        *ll |= 0x0008000000000000ULL;
        return result;
    }
    }

    {
        MslDecimal dec = *d;
        u8 *i = dec.digits;
        u8 *e = i + dec.length;
        double first_guess;
        int exponent;

        for (; i < e; ++i)
            *i -= '0';
        dec.exponent += dec.length - 1;
        exponent = dec.exponent;

        {
            MslDecimal max;

            func_0201bdc4(&max, (const s8 *)data_0213d310, 308);
            if (func_0201c2c4(&max, &dec)) {
                return func_0201b254((double)data_0213cf90,
                                     d->sign == 0 ? 1.0 : -1.0);
            }
        }

        i = dec.digits;
        first_guess = *i++;

        while (i < e) {
            u32 ival = 0;
            int j;
            double temp1, temp2;
            int ndig = (int)(e - i) % 8;

            if (ndig == 0)
                ndig = 8;

            for (j = 0; j < ndig; ++j, ++i)
                ival = ival * 10 + *i;

            temp1 = _dmul(first_guess, data_0213d1fc[ndig - 1]);
            temp2 = func_0201cff0(temp1, (double)ival);

            if (ival != 0 && temp1 == temp2)
                break;

            first_guess = temp2;
            exponent -= ndig;
        }

        if (exponent < 0) {
            first_guess /= func_0201ba6c(5.0, -exponent);
        } else {
            first_guess *= func_0201ba6c(5.0, exponent);
        }

        first_guess = func_0201b688(first_guess, exponent);

        if (func_0201cf3c(first_guess) == 2)
            first_guess = 1.7976931348623157e+308;

        {
            MslDecimal feedback1, feedback2, difflow, diffhigh;
            double next_guess;
            u64 *ull = (u64 *)&next_guess;
            int guessed_low = 0;

            func_0201c648(&feedback1, first_guess);

            if (func_0201c1e4(&feedback1, &dec))
                goto done;
            if (func_0201c2c4(&feedback1, &dec))
                guessed_low = 1;

            next_guess = first_guess;

            for (;;) {
                if (guessed_low) {
                    ++*ull;
                    switch (func_0201cf3c(next_guess)) {
                    case 2:
                        goto done;
                    }
                } else {
                    --*ull;
                }

                func_0201c648(&feedback2, next_guess);
                if (guessed_low && !func_0201c2c4(&feedback2, &dec)) {
                    break;
                } else if (!guessed_low && !func_0201c2c4(&dec, &feedback2)) {
                    difflow = feedback1;
                    feedback1 = feedback2;
                    feedback2 = difflow;
                    {
                        double temp = first_guess;

                        first_guess = next_guess;
                        next_guess = temp;
                    }
                    break;
                }
                feedback1 = feedback2;
                first_guess = next_guess;
            }

            func_0201c3a4(&difflow, &dec, &feedback1);
            func_0201c3a4(&diffhigh, &feedback2, &dec);

            if (func_0201c1e4(&difflow, &diffhigh)) {
                if (*(u64 *)&first_guess & 1)
                    first_guess = next_guess;
            } else if (!func_0201c2c4(&difflow, &diffhigh)) {
                first_guess = next_guess;
            }
        }
    done:
        if (dec.sign)
            first_guess = _dadd(0.0, first_guess);
        return first_guess;
    }
}

/** Reduce x modulo pi/2 and return the quadrant; y[0] + y[1] is the remainder.
 * Evidence: fdlibm e_rem_pio2.c matches the thresholds, split pi/2 constants,
 * npio2_hw cancellation table, three-stage medium refinement and large-argument
 * kernel_rem_pio2 call. Both tables live in the delinked rodata gap with no
 * symbols: npio2_hw is anchored at func_021261d8 + 0x4fac (0x0212b184, See
 * DEC-009) so its literal load matches, and two_over_pi is passed at its fixed
 * ROM address 0x0212b204. Matches 100% objdiff. */
int func_02019a34(double x, double *y)
{
    double z, w, t, r, fn;
    double tx[3];
    int e0, i, j, nx, n, ix, hx;

    hx = ((int *)&x)[1];
    ix = hx & 0x7fffffff;
    if (ix <= 0x3fe921fb) {
        y[0] = x;
        y[1] = 0;
        return 0;
    }
    if (ix < 0x4002d97c) {
        if (hx > 0) {
            z = _dadd(x, 1.57079632673412561417e+00);
            if (ix != 0x3ff921fb) {
                y[0] = _dadd(z, 6.07710050650619224932e-11);
                y[1] = _dadd(_dadd(z, y[0]), 6.07710050650619224932e-11);
            } else {
                z = _dadd(z, 6.07710050630396597660e-11);
                y[0] = _dadd(z, 2.02226624879595063154e-21);
                y[1] = _dadd(_dadd(z, y[0]), 2.02226624879595063154e-21);
            }
            return 1;
        } else {
            z = func_0201cff0(1.57079632673412561417e+00, x);
            if (ix != 0x3ff921fb) {
                y[0] = func_0201cff0(6.07710050650619224932e-11, z);
                y[1] = func_0201cff0(6.07710050650619224932e-11, _dadd(z, y[0]));
            } else {
                z = func_0201cff0(z, 6.07710050630396597660e-11);
                y[0] = func_0201cff0(2.02226624879595063154e-21, z);
                y[1] = func_0201cff0(2.02226624879595063154e-21, _dadd(z, y[0]));
            }
            return -1;
        }
    }
    if (ix <= 0x413921fb) {
        t = func_0201b3ec(x);
        n = _dfix(func_0201cff0(0.5, _dmul(6.36619772367581382433e-01, t)));
        fn = _dflt(n);
        r = _dadd(t, _dmul(1.57079632673412561417e+00, fn));
        w = _dmul(6.07710050650619224932e-11, fn);
        if (n < 32 &&
            ix != ((const int *)((u8 *)func_021261d8 + 0x4fac))[n - 1]) {
            y[0] = _dadd(r, w);
        } else {
            j = ix >> 20;
            y[0] = _dadd(r, w);
            i = j - (((((int *)&y[0])[1]) >> 20) & 0x7ff);
            if (i > 16) {
                t = r;
                w = _dmul(6.07710050630396597660e-11, fn);
                r = _dadd(t, w);
                w = _dadd(_dmul(2.02226624879595063154e-21, fn),
                          _dadd(_dadd(t, r), w));
                y[0] = _dadd(r, w);
                i = j - (((((int *)&y[0])[1]) >> 20) & 0x7ff);
                if (i > 49) {
                    t = r;
                    w = _dmul(2.02226624871116645580e-21, fn);
                    r = _dadd(t, w);
                    w = _dadd(_dmul(8.47842766036889956997e-32, fn),
                              _dadd(_dadd(t, r), w));
                    y[0] = _dadd(r, w);
                }
            }
        }
        y[1] = _dadd(_dadd(r, y[0]), w);
        if (hx < 0) {
            y[0] = _dadd(0.0, y[0]);
            y[1] = _dadd(0.0, y[1]);
            return -n;
        }
        return n;
    }
    if (ix >= 0x7ff00000) {
        y[0] = y[1] = _dadd(x, x);
        return 0;
    }
    ((int *)&z)[0] = ((int *)&x)[0];
    e0 = (ix >> 20) - 1046;
    ((int *)&z)[1] = ix - (e0 << 20);
    for (i = 0; i < 2; i++) {
        tx[i] = _dflt(_dfix(z));
        z = _dmul(1.67772160000000000000e+07, _dadd(z, tx[i]));
    }
    tx[2] = z;
    nx = 3;
    while (_deq(0.0, tx[nx - 1]))
        nx--;
    n = func_0201a41c(tx, y, e0, nx, 2, (const int *)0x0212b204);
    if (hx < 0) {
        y[0] = _dadd(0.0, y[0]);
        y[1] = _dadd(0.0, y[1]);
        return -n;
    }
    return n;
}

/** Cosine in radians. Evidence: fdlibm s_cos.c and the MSL quadrant/kernel
 * calls in the original body; nonfinite inputs propagate through subtraction. */
double func_0201b27c(double x)
{
    double y[2], zero = 0.0;
    int n, ix;
    ix = ((int *)&x)[1] & 0x7fffffff;
    if (ix <= 0x3fe921fb)
        return func_0201a0fc(x, zero);
    else if (ix >= 0x7ff00000)
        return _dadd(x, x);
    else {
        n = func_02019a34(x, y);
        switch (n & 3) {
        case 0:
            return func_0201a0fc(y[0], y[1]);
        case 1:
            return _dadd(0.0, func_0201afd8(y[0], y[1], 1));
        case 2:
            return _dadd(0.0, func_0201a0fc(y[0], y[1]));
        default:
            return func_0201afd8(y[0], y[1], 1);
        }
    }
}
/** Sine in radians. Evidence: fdlibm s_sin.c and the original MSL kernel
 * dispatch with the same pi/4 threshold and quadrant signs. */
double func_0201b8d4(double x)
{
    double y[2], zero = 0.0;
    int n, ix;
    ix = ((int *)&x)[1] & 0x7fffffff;
    if (ix <= 0x3fe921fb)
        return func_0201afd8(x, zero, 0);
    else if (ix >= 0x7ff00000)
        return _dadd(x, x);
    else {
        n = func_02019a34(x, y);
        switch (n & 3) {
        case 0:
            return func_0201afd8(y[0], y[1], 1);
        case 1:
            return func_0201a0fc(y[0], y[1]);
        case 2:
            return _dadd(0.0, func_0201afd8(y[0], y[1], 1));
        default:
            return _dadd(0.0, func_0201a0fc(y[0], y[1]));
        }
    }
}

/* Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 * Developed at SunSoft, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this software is freely
 * granted, provided that this notice is preserved. */
/** Round toward negative infinity. Evidence: fdlibm s_floor.c matches the
 * original exponent masks, inexact-triggering addition and carry handling. */
double func_0201b40c(double x)
{
    int i0, i1, j0;
    unsigned i, j;
    i0 = ((int *)&x)[1];
    i1 = ((int *)&x)[0];
    j0 = ((i0 >> 20) & 0x7ff) - 0x3ff;
    if (j0 < 20) {
        if (j0 < 0) {                              /* raise inexact if x != 0 */
            if (func_0201cff0(1.0e300, x) > 0.0) { /* return 0*sign(x) if |x|<1 */
                if (i0 >= 0) {
                    i0 = i1 = 0;
                } else if (((i0 & 0x7fffffff) | i1) != 0) {
                    i0 = 0xbff00000;
                    i1 = 0;
                }
            }
        } else {
            i = (0x000fffff) >> j0;
            if (((i0 & i) | i1) == 0)
                return x;                          /* x is integral */
            if (func_0201cff0(1.0e300, x) > 0.0) { /* raise inexact flag */
                if (i0 < 0)
                    i0 += (0x00100000) >> j0;
                i0 &= (~i);
                i1 = 0;
            }
        }
    } else if (j0 > 51) {
        if (j0 == 0x400)
            return func_0201cff0(x, x); /* inf or NaN */
        else
            return x; /* x is integral */
    } else {
        i = ((unsigned)(0xffffffff)) >> (j0 - 20);
        if ((i1 & i) == 0)
            return x;                          /* x is integral */
        if (func_0201cff0(1.0e300, x) > 0.0) { /* raise inexact flag */
            if (i0 < 0) {
                if (j0 == 20)
                    i0 += 1;
                else {
                    j = i1 + (1 << (52 - j0));
                    if (j < i1)
                        i0 += 1; /* got a carry */
                    i1 = j;
                }
            }
            i1 &= (~i);
        }
    }
    ((int *)&x)[1] = i0;
    ((int *)&x)[0] = i1;
    return x;
}

/** Natural logarithm. Evidence: public fdlibm e_log.c matches the subnormal
 * scaling, exponent/mantissa split, small-f series, rational approximation
 * coefficients Lg1..Lg7 and the two remainder forms. Zero returns -inf through
 * -two54/zero, negative inputs set errno to EDOM (33) and return NaN. */
double func_02017f9c(double x)
{
    double hfsq, f, s, z, R, w, t1, t2, dk;
    int k, hx, i, j;
    unsigned lx;

    hx = ((int *)&x)[1];
    lx = ((int *)&x)[0];
    k = 0;
    if (hx < 0x00100000) {
        if (((hx & 0x7fffffff) | lx) == 0)
            return -two54 / data_02155d34;
        if (hx < 0) {
            data_02155d30 = 33;
            return _dadd(x, x) / data_02155d34;
        }
        k -= 54;
        x = _dmul(x, two54);
        hx = ((int *)&x)[1];
    }
    if (hx >= 0x7ff00000)
        return func_0201cff0(x, x);
    k += (hx >> 20) - 1023;
    hx &= 0x000fffff;
    i = (hx + 0x95f64) & 0x100000;
    ((int *)&x)[1] = hx | (i ^ 0x3ff00000);
    k += i >> 20;
    f = _dadd(x, 1.0);
    if ((0x000fffff & (2 + hx)) < 3) {
        if (_deq(f, data_02155d34)) {
            if (k == 0)
                return data_02155d34;
            else {
                dk = (double)k;
                return func_0201cff0(ln2_hi * dk, ln2_lo * dk);
            }
        }
        R = _dmul(_dadd(0.5, _dmul(0.33333333333333333, f)), _dmul(f, f));
        if (k == 0)
            return _dadd(f, R);
        else {
            dk = (double)k;
            return _dadd(_dmul(ln2_hi, dk),
                         _dadd(_dadd(R, _dmul(ln2_lo, dk)), f));
        }
    }
    s = _ddiv(f, func_0201cff0(2.0, f));
    dk = (double)k;
    z = _dmul(s, s);
    i = hx - 0x6147a;
    w = z * z;
    j = 0x6b851 - hx;
    t1 = _dmul(w, func_0201cff0(Lg2, _dmul(w, func_0201cff0(Lg4, _dmul(Lg6, w)))));
    t2 = _dmul(z, func_0201cff0(Lg1, _dmul(w, func_0201cff0(Lg3, _dmul(w, func_0201cff0(Lg5, _dmul(Lg7, w)))))));
    i |= j;
    R = func_0201cff0(t2, t1);
    if (i > 0) {
        hfsq = _dmul(_dmul(0.5, f), f);
        if (k == 0)
            return _dadd(f, _dadd(hfsq, _dmul(s, func_0201cff0(hfsq, R))));
        else
            return _dadd(_dmul(ln2_hi, dk),
                         _dadd(_dadd(hfsq, func_0201cff0(_dmul(s, func_0201cff0(hfsq, R)), _dmul(ln2_lo, dk))), f));
    } else {
        if (k == 0)
            return _dadd(f, _dmul(s, _dadd(f, R)));
        else
            return _dadd(_dmul(ln2_hi, dk),
                         _dadd(_dadd(_dmul(s, _dadd(f, R)), _dmul(ln2_lo, dk)), f));
    }
}

/* Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 * Developed at SunSoft, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this software is freely
 * granted, provided that this notice is preserved. */
/** Base-ten logarithm. Evidence: public MSL e_log10.c identifies the scaling,
 * split log10(2) constants and domain-error paths. Zero and negative arguments
 * set the existing MSL errno storage to EDOM (33). */
double func_020186d4(double x)
{
    double y, z;
    int i, k, hx;
    unsigned lx;

    hx = ((int *)&x)[1]; /* high word of x */
    lx = ((int *)&x)[0]; /* low word of x */

    k = 0;
    if (hx < 0x00100000) { /* x < 2**-1022  */
        if (((hx & 0x7fffffff) | lx) == 0) {
            data_02155d30 = 33;
            return -two54 / data_02155d3c;
        } /* log(+-0)=-inf */
        if (hx < 0) {
            data_02155d30 = 33;
            return _dadd(x, x) / data_02155d3c;
        } /* log(-#) = NaN */
        k -= 54;
        x *= two54;          /* subnormal number, scale up x */
        hx = ((int *)&x)[1]; /* high word of x */
    }
    if (hx >= 0x7ff00000)
        return func_0201cff0(x, x);
    k += (hx >> 20) - 1023;
    i = ((unsigned)k & 0x80000000) >> 31;
    hx = (hx & 0x000fffff) | ((0x3ff - i) << 20);
    y = (double)(k + i);
    ((int *)&x)[1] = hx;
    z = func_0201cff0(y * log10_2lo, ivln10 * func_02017f9c(x));
    return func_0201cff0(z, y * log10_2hi);
}

/** Words of a binary64 lvalue: the low word comes first on this little-endian
 * ABI. Raw int access is required for matching: going through MslDoubleBits
 * changes the code of both users (796 of 800 and 576 of 588 bytes). */
#define HI(x) (*(1 + (int *)&(x)))
#define LO(x) (*(int *)&(x))

/** Cosine of the reduced angle x + y in radians, |x| <= pi/4; y is the tail of x.
 * Evidence: the coefficients, thresholds and branches are those of fdlibm
 * k_cos.c (__kernel_cos). Additions and subtractions call the runtime symbols
 * explicitly (see DEC-541); the hz temporary preserves evaluation order. */
double func_0201a0fc(double x, double y)
{
    double a, hz, z, r, qx;
    int ix;
    ix = HI(x) & 0x7fffffff;
    if (ix < 0x3e400000) {
        if ((int)x == 0)
            return 1.0;
    }
    z = x * x;
    r = z * func_0201cff0(4.16666666666666019037e-02, z * func_0201cff0(-1.38888888888741095749e-03, z * func_0201cff0(2.48015872894767294178e-05, z * func_0201cff0(-2.75573143513906633035e-07, z * func_0201cff0(2.08757232129817482790e-09, z * -1.13596475577881948265e-11)))));
    if (ix < 0x3FD33333)
    {
        hz = 0.5 * z;
        return _dadd(1.0, _dadd(hz, _dadd(z * r, x * y)));
    }
    if (ix > 0x3fe90000) {
        qx = 0.28125;
    } else {
        HI(qx) = ix - 0x00200000;
        LO(qx) = 0;
    }
    hz = _dadd(0.5 * z, qx);
    a = _dadd(1.0, qx);
    return _dadd(a, _dadd(hz, _dadd(z * r, x * y)));
}

/** Return x * 2^n, saturating to signed huge values on overflow and to signed
 * tiny values on underflow; zero, infinity and NaN pass through.
 * Evidence: fdlibm s_scalbn.c constants and branches, and func_0201cfac
 * rebuilds a double with it after splitting the exponent. */
double func_0201b688(double x, int n)
{
    int k, hx, lx;
    if (func_0201cf3c(x) <= 2 || x == 0.0)
        return x;
    hx = HI(x);
    lx = LO(x);
    k = (hx & 0x7ff00000) >> 20;
    if (k == 0) {
        if ((lx | (hx & 0x7fffffff)) == 0)
            return x;
        x *= 1.80143985094819840000e+16;
        hx = HI(x);
        k = ((hx & 0x7ff00000) >> 20) - 54;
        if (n < -50000)
            return 1.0e-300 * x;
    }
    if (k == 0x7ff)
        return func_0201cff0(x, x);
    k = k + n;
    if (k > 0x7fe)
        return 1.0e300 * func_0201b254(1.0e300, x);
    if (k > 0) {
        HI(x) = (hx & 0x800fffff) | (k << 20);
        return x;
    }
    if (k <= -54) {
        if (n > 50000)
            return 1.0e300 * func_0201b254(1.0e300, x);
        else
            return 1.0e-300 * func_0201b254(1.0e-300, x);
    }
    k += 54;
    HI(x) = (hx & 0x800fffff) | (k << 20);
    return x * 5.55111512312578270212e-17;
}

#undef HI
#undef LO

/** Write the numeric decimal representation of 2^exponent into value: small
 * and common exponents come from strings, others are built by squaring the
 * half power. Evidence: func_0201c648 scales its integral mantissa by this
 * result, and the recursion matches public MSL ansi_fp.c __two_exp. The
 * explicit sign-bit addition reproduces the original signed halving. */
void func_0201be60(MslDecimal *result, int exponent)
{
    switch (exponent) {
    case -64: func_0201bdc4(result, (const s8 *)data_0213d23c, -20); break;
    case -53: func_0201bdc4(result, (const s8 *)data_0213d26c, -16); break;
    case -32: func_0201bdc4(result, (const s8 *)data_0213d294, -10); break;
    case -16: func_0201bdc4(result, (const s8 *)data_0213d2ac, -5); break;
    case -8: func_0201bdc4(result, (const s8 *)data_0213d2bc, -3); break;
    case -7: func_0201bdc4(result, (const s8 *)data_0213d2c4, -3); break;
    case -6: func_0201bdc4(result, (const s8 *)data_0213d2cc, -2); break;
    case -5: func_0201bdc4(result, (const s8 *)data_0213d2d4, -2); break;
    case -4: func_0201bdc4(result, (const s8 *)data_0213d2dc, -2); break;
    case -3: func_0201bdc4(result, (const s8 *)data_0213d2e0, -1); break;
    case -2: func_0201bdc4(result, (const s8 *)data_0213d2e4, -1); break;
    case -1: func_0201bdc4(result, (const s8 *)data_0213d2e8, -1); break;
    case 0: func_0201bdc4(result, (const s8 *)data_0213d2ec, 0); break;
    case 1: func_0201bdc4(result, (const s8 *)data_0213d2f0, 0); break;
    case 2: func_0201bdc4(result, (const s8 *)data_0213d2f4, 0); break;
    case 3: func_0201bdc4(result, (const s8 *)data_0213d2f8, 0); break;
    case 4: func_0201bdc4(result, (const s8 *)data_0213d2fc, 1); break;
    case 5: func_0201bdc4(result, (const s8 *)data_0213d300, 1); break;
    case 6: func_0201bdc4(result, (const s8 *)data_0213d304, 1); break;
    case 7: func_0201bdc4(result, (const s8 *)data_0213d308, 2); break;
    case 8: func_0201bdc4(result, (const s8 *)data_0213d30c, 2); break;
    default: {
        MslDecimal temp;
        func_0201be60(&temp, (s32)(exponent + ((u32)(exponent & 0x80000000) >> 31)) >> 1);
        func_0201bc40(result, &temp, &temp);
        if (exponent & 1) {
            MslDecimal copy = *result;
            if (exponent > 0)
                func_0201bdc4(&temp, (const s8 *)data_0213d2f0, 0);
            else
                func_0201bdc4(&temp, (const s8 *)data_0213d2e8, -1);
            func_0201bc40(result, &copy, &temp);
        }
        break;
    }
    }
}
