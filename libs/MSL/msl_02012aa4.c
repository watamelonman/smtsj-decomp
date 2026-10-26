#include "libs/MSL/msl_02012aa4.h"

/** Shared output state for the MSL formatted-output engine.
 * `position` counts the bytes emitted so far and never exceeds `size`, because
 * the write callback clips each request to the remaining capacity. */
typedef struct MslOutBuffer {
    char *buffer;
    u32 size;
    u32 position;
} MslOutBuffer;

/** Reader state for the MSL formatted-input engine. `input` is the current
 * cursor and `atEnd` records that the cursor reached the terminator. */
typedef struct MslInBuffer {
    const s8 *input;
    s32 atEnd;
} MslInBuffer;

/** Byte copy used throughout the MSL runtime (memcpy). */
extern void *func_020119a0(void *destination, const void *source, u32 length);

/** The MSL formatted-output engine; args points at the first variadic word.
 * The callback receives this module's output state, a byte range and returns
 * nonzero on success. */
extern s32 func_0201332c(s32 (*write)(MslOutBuffer *, const void *, u32),
                         MslOutBuffer *state, const char *format, void *args);

/** Character source callback shared by the formatted-input engine and the
 * integer converters. `operation` 0 reads the next byte, 1 pushes `character`
 * back, and 2 reports whether the cursor is at the terminator. */
typedef s32 (*MslReadFn)(void *context, s32 character, s32 operation);

/** The MSL formatted-input engine; args points at the first variadic word.
 * The trailing mode argument selects the scanner variant; vsscanf passes 0. */
extern s32 func_020142c4(MslReadFn read, MslInBuffer *state, const char *format,
                         void *args, s32 mode);

/** Character/seek callback used by the MSL scanner and integer converters. */
s32 func_02015018(void *context, s32 character, s32 operation);

/** 64-bit signed division helper used for the strtoll range check. */
extern s64 func_0201f194(s64 dividend, s64 divisor);

/** The C library's errno storage; strto* sets it to ERANGE (34) on overflow. */
extern s32 data_02155d30;

/** Bounded write callback: append `length` bytes from `source` to the state's
 * buffer, clipping to the remaining capacity, then advance the position.
 * Returns 1 unconditionally, because the formatter only needs to know that the
 * sink accepted the request; the null-buffer guard lives in func_02013b94.
 * Evidence: the formatter calls this with the state and a byte range, and every
 * path returns the constant 1. */
s32 func_02013b50(MslOutBuffer *state, const void *source, u32 length)
{
    if (state->position + length > state->size)
        length = state->size - state->position;
    func_020119a0(state->buffer + state->position, source, length);
    state->position += length;
    return 1;
}

/** vsnprintf core: format into `buffer`, always NUL-terminating when the buffer
 * is non-null and `size` permits (an exactly full buffer keeps its last byte
 * for the terminator). Returns the formatter's result, which may exceed `size`.
 * Evidence: func_02013bfc forwards size -1, while func_02013c14/func_02013c3c
 * share this argument layout and clamp behaviour. */
s32 func_02013b94(char *buffer, u32 size, const char *format, void *args)
{
    MslOutBuffer state;
    s32 result;

    state.buffer = buffer;
    state.size = size;
    state.position = 0;
    result = func_0201332c(func_02013b50, &state, format, args);

    if (buffer != 0) {
        if (result < size)
            buffer[result] = 0;
        else if (size != 0)
            *(buffer + size - 1) = 0;
    }
    return result;
}

/** vsprintf: format with no size limit.
 * Evidence: tail-calls func_02013b94 with size -1, the MSL vsnprintf contract. */
s32 func_02013bfc(char *buffer, const char *format, void *args)
{
    return func_02013b94(buffer, -1, format, args);
}

/** snprintf: bounded formatted output.
 * The pushed register block and rounded address of the last named argument
 * identify the standard AAPCS varargs prologue used by MSL. */
s32 func_02013c14(char *buffer, u32 size, const char *format, ...)
{
    void *args = (void *)(((u32)&format & ~3u) + sizeof(format));
    return func_02013b94(buffer, size, format, args);
}

/** sprintf: unbounded formatted output.
 * Evidence: same varargs prologue as snprintf, with size forced to -1. */
s32 func_02013c3c(char *buffer, const char *format, ...)
{
    void *args = (void *)(((u32)&format & ~3u) + sizeof(format));
    return func_02013b94(buffer, -1, format, args);
}

/** vsscanf core: scan `input` according to `format` and store the converted
 * values through `args`. Returns -1 for a null or empty input, like MSL.
 * Evidence: func_020150f0 forwards its varargs here, and every caller passes a
 * string to scan rather than a stream. */
s32 func_0201509c(const s8 *input, const char *format, void *args)
{
    MslInBuffer state;

    state.input = input;
    if (input == 0 || *input == 0)
        return -1;
    state.atEnd = 0;
    return func_020142c4(func_02015018, &state, format, args, 0);
}

/** sscanf: formatted input from a string.
 * Evidence: forwards the caller's format and varargs to func_0201509c, whose
 * first check rejects a null or empty input string before scanning. */
s32 func_020150f0(const s8 *input, const char *format, ...)
{
    void *args = (void *)(((u32)&format & ~3u) + sizeof(format));
    return func_0201509c(input, format, args);
}

/** strlen: count bytes up to, but not including, the NUL terminator. */
s32 func_02015118(const char *string)
{
    const s8 *cursor = (const s8 *)string;
    s32 length = -1;
    do {
        length++;
    } while (*cursor++ != 0);
    return length;
}

/** strncpy: copy at most `count` bytes from `source` to `destination`.
 * The NUL terminator is copied when it occurs within `count`; otherwise the
 * rest of the destination range is zero-filled. Returns `destination`.
 * Evidence: the byte-at-a-time copy-then-pad sequence is the Standard C
 * contract, and the padding loop writes exactly the remaining count. */
s8 *func_020151fc(s8 *destination, const s8 *source, u32 count)
{
    s8 *dst = destination;

    if (count != 0) {
        do {
            if ((*dst++ = *source++) == 0) {
                while (--count != 0)
                    *dst++ = 0;
                return destination;
            }
        } while (--count != 0);
    }
    return destination;
}

/** strcat: find the destination terminator, then copy the source onto it.
 * The return value is the untouched destination pointer, as in Standard C. */
s8 *func_0201524c(s8 *destination, const s8 *source)
{
    s8 *cursor = destination;

    while (*cursor++ != 0) {
        ;
    }
    cursor--;
    while ((*cursor++ = *source++) != 0) {
        ;
    }
    return destination;
}

/** strncat: append at most `count` bytes from `source` to the destination and
 * always NUL-terminate the result. Returns `destination`.
 * Evidence: after locating the destination terminator it copies while the
 * source is non-empty and count remains, then stores one NUL. */
s8 *func_0201527c(s8 *destination, const s8 *source, u32 count)
{
    s8 *s = destination;

    while (*s++ != 0) {
        ;
    }
    s--;
    if (count != 0) {
        do {
            if ((*s++ = *source++) == 0) {
                s--;
                break;
            }
        } while (--count != 0);
    }
    *s = 0;
    return destination;
}

/** strncmp: compare up to count bytes, stopping at a mismatch or both NULs.
 * Returns the signed difference of the first differing unsigned byte pair. */
s32 func_020153e0(const char *left, const char *right, u32 count)
{
    u8 a;
    u8 b;

    if (count != 0) {
        do {
            b = (u8)*right++;
            a = (u8)*left++;
            if (a != b) {
                return a - b;
            }
            if (a == 0) {
                break;
            }
        } while (--count != 0);
    }
    return 0;
}

/** strchr: find the first occurrence of `character` in `string`.
 * A zero character matches the terminator; otherwise a missing character
 * returns null. Evidence: the loop tests the loaded byte for zero before
 * comparing it, and the zero-character case returns the terminator pointer. */
s8 *func_02015414(const s8 *string, int character)
{
    s8 c;

    character = (s8)character;
    while ((c = *string++) != 0) {
        if (c == character)
            return (s8 *)string - 1;
    }
    if (character != 0)
        return 0;
    return (s8 *)string - 1;
}

/** strrchr: find the last occurrence of `character` in `string`.
 * A zero character matches the terminator; otherwise a missing character
 * returns null. Evidence: the pointer advances past each byte while a separate
 * result slot keeps the most recent match. */
s8 *func_02015450(const s8 *string, int character)
{
    s8 *found = 0;
    s8 c;
    s8 *p;

    character = (s8)character;
    p = (s8 *)string + 1;
    c = string[0];
    while (c != 0) {
        if (c == character)
            found = p - 1;
        c = *p++;
    }
    if (found != 0)
        return found;
    if (character != 0)
        return 0;
    return p - 1;
}

/** strstr: find the first occurrence of `substring` in `string`.
 * An empty substring matches at the start, a missing substring returns null,
 * and comparison stops as soon as the candidate cannot contain the substring.
 * Evidence: the inner loop walks both strings in lockstep and only reports a
 * match when the substring cursor lands on its terminator. */
u8 *func_02015498(const u8 *string, const u8 *substring)
{
    const u8 *p = string;
    const u8 *next;
    u8 first;
    u8 c;

    if (substring == 0 || *substring == 0)
        return (u8 *)p;
    first = *substring;
    next = p + 1;
    c = *p;
    while (c != 0) {
        if (c == first) {
            const u8 *a = next;
            const u8 *b = substring + 1;
            u8 ca, cb;

            do {
                cb = *b++;
                ca = *a++;
            } while (ca == cb && ca != 0);
            if (cb == 0)
                return (u8 *)(next - 1);
        }
        c = *next++;
    }
    return 0;
}

/** One character of the MSL scanned-input state. Operation 0 reads a byte and
 * returns -1 at the terminator (recording that fact), operation 1 pushes a
 * byte back (or clears the end flag), and operation 2 reports the end flag.
 * Evidence: both the scanf engine and the integer converters call this with
 * those three operations and read the return value as a character. */
s32 func_02015018(void *context, s32 character, s32 operation)
{
    MslInBuffer *state = context;
    s8 c;

    switch (operation) {
    case 0:
        c = *state->input;
        if (c == 0) {
            state->atEnd = 1;
            return -1;
        }
        state->input++;
        return (u8)c;
    case 1:
        if (state->atEnd == 0)
            state->input--;
        else
            state->atEnd = 0;
        return character;
    case 2:
        return state->atEnd;
    default:
        return 0;
    }
}

/** Decimal rounding state used by the %e/%f/%g formatter: a sign byte, a
 * 16-bit decimal exponent, a digit count and the digit bytes themselves.
 * The layout is fixed by func_02012bc8, which passes a pointer here. */
typedef struct MslDecimal {
    s8 negative;
    s8 pad;
    s16 exponent;
    u8 length;
    s8 digits[1];
} MslDecimal;

/** Round the decimal digit string to `index` digits, half to even. Trailing
 * zeros created by a carry are removed and a carry out of the leading digit
 * bumps the exponent and leaves a single "1". A negative index resets the
 * value to "0" with exponent 0. Evidence: func_02012bc8 calls this only from
 * its %e/%f/%g paths with a digit position, before emitting the exponent. */
void func_02012aa4(MslDecimal *decimal, s32 index)
{
    s8 *p;
    s8 *end;
    s8 digit;
    s32 carry;

    if (index < 0)
        goto zero;
    if (index >= decimal->length)
        return;

    p = decimal->digits + index;
    p++;
    digit = *--p - '0';
    if (digit == 5) {
        end = decimal->digits + decimal->length;
        do {
            end--;
            if (end <= p)
                break;
        } while (*end == '0');
        if (end == p)
            carry = p[-1] & 1;
        else
            carry = 1;
    } else {
        carry = digit > 5;
    }

    if (index == 0)
        goto finish;
    do {
        digit = *--p - '0' + carry;
        carry = digit > 9;
        if (carry != 0 || digit == 0) {
            index--;
        } else {
            *p = digit + '0';
            goto finish;
        }
    } while (index != 0);

finish:
    if (carry != 0) {
        decimal->exponent++;
        decimal->length = 1;
        decimal->digits[0] = '1';
        return;
    }
    if (index == 0)
        goto zero;
    decimal->length = index;
    return;

zero:
    decimal->exponent = 0;
    decimal->length = 1;
    decimal->digits[0] = '0';
}

/** strcpy: copy `source` including its terminator to `destination` and return
 * `destination`. The word-at-a-time fast path keeps the MSL contract but needs
 * source/destination to share alignment; the leading and trailing bytes are
 * copied one at a time. Evidence: called wherever the game copies a string. */
s8 *func_02015134(s8 *destination, const s8 *source)
{
    u32 srcAlign;
    u32 dstAlign;
    u8 *d;
    const u8 *s;
    u32 count;
    u32 word;
    u32 *dw;

    srcAlign = (u32)source & 3;
    dstAlign = (u32)destination & 3;
    d = (u8 *)destination;
    s = (const u8 *)source;

    if (srcAlign != dstAlign)
        goto bytes;
    if (srcAlign != 0) {
        if ((*d = *s) == 0)
            return destination;
        count = 3 - srcAlign;
        if (count != 0) {
            do {
                if ((*++d = *++s) == 0)
                    return destination;
            } while (--count != 0);
        }
        d++;
        s++;
    }

    word = *(const u32 *)s;
    if (((word + 0xfefefeffu) & ~word & 0x80808080u) == 0) {
        dw = (u32 *)d - 1;
        do {
            *++dw = word;
            s += 4;
            word = *(const u32 *)s;
        } while (((word + 0xfefefeffu) & ~word & 0x80808080u) == 0);
        d = (u8 *)(dw + 1);
    }

bytes:
    *d = *s;
    if (*d == 0)
        return destination;
    while (1) {
        if ((*++d = *++s) == 0)
            return destination;
    }
}

/** strcmp: compare two NUL-terminated strings and return the signed
 * difference of the first differing unsigned byte pair, or zero when equal.
 * The word-at-a-time path is used only when the strings share alignment, so
 * the byte tails preserve the exact ANSI result. The loop test is the cheaper
 * conservative form; a false positive falls into the byte comparison. */
s32 func_020152cc(const s8 *left, const s8 *right)
{
    u32 a;
    u32 b;
    u32 diff;
    u32 align;
    u32 count;

    a = (u8)*left;
    b = (u8)*right;
    diff = a - b;
    if (diff != 0)
        return diff;
    if (((u32)right & 3) != ((u32)left & 3))
        goto bytes;
    align = (u32)left & 3;
    if (align != 0) {
        if (a == 0)
            return 0;
        count = 3 - align;
        if (count != 0) {
            do {
                a = (u8)*++left;
                b = (u8)*++right;
                diff = a - b;
                if (diff != 0)
                    return diff;
                if (a == 0)
                    return 0;
            } while (--count != 0);
        }
        left++;
        right++;
    }

    a = *(const u32 *)left;
    b = *(const u32 *)right;
    if (((a + 0xfefefeffu) & ~a & 0x80808080u) != 0)
        goto compare_byte;
    while (a == b) {
        a = *(const u32 *)(left += 4);
        b = *(const u32 *)(right += 4);
        if ((a + 0xfefefeffu) & 0x80808080u)
            goto compare_byte;
    }
    left--;
    right--;
    goto bytes;

compare_byte:
    a = (u8)*left;
    b = (u8)*right;
    diff = a - b;
    if (diff != 0)
        return diff;

bytes:
    if (a == 0)
        return 0;
    do {
        a = (u8)*++left;
        b = (u8)*++right;
        diff = a - b;
        if (diff != 0)
            return diff;
    } while (a != 0);
    return 0;
}

/** qsort: sort `nmemb` elements of `size` bytes with `compar`. Implements the
 * MSL heapsort: build a heap by sifting down each parent from the middle to
 * the first element, then repeatedly swap the root with the shrinking last
 * element and sift the new root down. Returns nothing. */
void func_02013c68(void *base, u32 nmemb, u32 size,
                   s32 (*compar)(const void *, const void *))
{
    s8 *base8 = base;
    s8 *p;
    s8 *last;
    s8 *root;
    s8 *child;
    u32 gap;
    u32 n;
    u32 i;
    u32 k;
    s8 ca;
    s8 cb;

    if (nmemb < 2)
        return;

    n = nmemb;
    gap = nmemb / 2 + 1;
    p = base8 + (gap - 1) * size;
    last = base8 + (n - 1) * size;

    while (n > 1) {
        if (gap > 1) {
            gap--;
            p -= size;
        } else {
            for (k = 0; k < size; k++) {
                cb = last[k];
                ca = p[k];
                p[k] = cb;
                last[k] = ca;
            }
            n--;
            if (n == 1)
                break;
            last -= size;
        }

        root = p;
        i = gap;
        while (n >= i * 2) {
            i *= 2;
            child = base8 + (i - 1) * size;
            if (n > i && compar(child, child + size) < 0) {
                i++;
                child += size;
            }
            if (compar(root, child) >= 0)
                break;
            for (k = 0; k < size; k++) {
                ca = root[k];
                cb = child[k];
                root[k] = cb;
                child[k] = ca;
            }
            root = child;
        }
    }
}

/** Parse an unsigned/signed integer from a callback-fed character stream.
 * `limit` is the maximum number of characters to consume, `endOffset` receives
 * the consumed offset, `negative` records a leading minus and `overflow` is
 * set when the unsigned result would exceed 32 bits. Handles leading space,
 * sign, 0x/0 prefixes, auto-detected base and digit validation. Returns the
 * accumulated 32-bit value; the caller applies the sign. Evidence: only
 * func_02016fa4 (strtol wrapper) and func_02016b38 (64-bit variant) call it. */
s32 func_02016750(s32 base, s32 limit, MslReadFn read, void *context,
                  s32 *endOffset, s32 *negative, s32 *overflow)
{
    const u16 *ctype = (const u16 *)0x0212b01c;
    const u8 *upper = (const u8 *)0x0212af9c;
    s32 value;
    s32 state;
    s32 count;
    s32 c;
    s32 maxPerBase;
    s32 consumed;
    s32 digit;

    *overflow = 0;
    maxPerBase = 0;
    *negative = 0;
    consumed = 0;
    count = 0;
    value = 0;
    state = 1;
    if (base < 0 || base == 1 || base > 36 || limit < 1) {
        state = 64;
    } else {
        c = read(context, 0, 0);
        count = consumed + 1;
    }
    if (base != 0)
        maxPerBase = (s32)((u32)-1 / (u32)base);

    while (count <= limit && c != -1 && (state & 0x60) == 0) {
        switch (state) {
        case 1:
            if (c >= 0 && c < 128 && (ctype[c] & 0x100) != 0) {
                c = read(context, 0, 0);
                consumed++;
                break;
            }
            if (c == '+') {
                c = read(context, 0, 0);
                count++;
            } else if (c == '-') {
                c = read(context, 0, 0);
                count++;
                *negative = 1;
            }
            state = 2;
            break;
        case 2:
            if ((base == 0 || base == 16) && c == '0') {
                c = read(context, 0, 0);
                state = 4;
                count++;
            } else {
                state = 8;
            }
            break;
        case 4:
            if (c == 'X' || c == 'x') {
                c = read(context, 0, 0);
                base = 16;
                state = 8;
                count++;
            } else {
                if (base == 0)
                    base = 8;
                state = 16;
            }
            break;
        case 8:
        case 16:
            if (base == 0)
                base = 10;
            if (maxPerBase == 0)
                maxPerBase = (s32)((u32)-1 / (u32)base);
            if (c >= 0 && c < 128 && (ctype[c] & 8) != 0) {
                digit = c - '0';
                if (digit < base) {
                    c = digit;
                    goto accumulate;
                }
                state = (state == 16) ? 32 : 64;
                break;
            }
            if (c >= 0 && c < 128 && (ctype[c] & 1) != 0) {
                digit = upper[c] - 55;
                if (digit < base) {
                    c = digit;
                    goto accumulate;
                }
            }
            state = (state == 16) ? 32 : 64;
            break;
        default:
            break;
        }
        continue;

accumulate:
        if (value > maxPerBase)
            *overflow = 1;
        value *= base;
        if (c > (s32)((u32)-1 - (u32)value))
            *overflow = 1;
        value += c;
        count++;
        c = read(context, 0, 0);
        state = 16;
    }

    if ((state & 0x34) == 0)
        *endOffset = 0;
    else
        *endOffset = consumed + count - 1;
    read(context, c, 1);
    return value;
}

/** strtol: parse a signed long from `input` in `base`, store the first
 * unconverted character through `endptr` when non-null, and return the value.
 * A range error sets errno to ERANGE (34) and returns -1, matching this MSL
 * build; the character stream is the shared string reader func_02015018.
 * Evidence: CRI calls this as a three-argument conversion and the wrapper
 * forwards INT_MAX as the character limit. */
s32 func_02016fa4(const s8 *input, s8 **endptr, s32 base)
{
    s32 endOffset;
    s32 negative;
    s32 overflow;
    s32 value;
    MslInBuffer state;

    state.input = input;
    state.atEnd = 0;
    value = func_02016750(base, 0x7fffffff, func_02015018, &state,
                          &endOffset, &negative, &overflow);
    if (endptr != 0)
        *endptr = (s8 *)input + endOffset;
    if (overflow != 0) {
        data_02155d30 = 34;
        return -1;
    }
    if (negative != 0)
        value = -value;
    return value;
}

/** 64-bit counterpart of func_02016750, used by the strtoll path. The value is
 * accumulated as a 64-bit unsigned number; `maxPerBase` is the 64-bit quotient
 * of 2^64-1 by the base, used to detect overflow before each multiply/add.
 * Returns the low/high pair of the accumulated value. */
s64 func_02016b38(s32 base, s32 limit, MslReadFn read, void *context,
                  s32 *endOffset, s32 *negative, s32 *overflow)
{
    const u16 *ctype = (const u16 *)0x0212b01c;
    const u8 *upper = (const u8 *)0x0212af9c;
    u64 value = 0;
    u64 maxPerBase = 0;
    s32 maxLow = 0;
    s32 consumed = 0;
    s32 count = 1;
    s32 state = 1;
    s32 c = 0;
    s32 digit;
    s32 high;

    *overflow = 0;
    *negative = 0;
    if (base < 0 || base == 1 || base > 36 || limit < 1) {
        state = 64;
    } else {
        c = read(context, 0, 0);
        count = 1;
    }
    if (base != 0) {
        maxPerBase = (u64)func_0201f194(-1, base);
        maxLow = (s32)(u32)maxPerBase;
    }

    while (count <= limit && c != -1 && (state & 0x60) == 0) {
        switch (state) {
        case 1:
            if (c >= 0 && c < 128 && (ctype[c] & 0x100) != 0) {
                c = read(context, 0, 0);
                consumed++;
                break;
            }
            if (c == '+') {
                c = read(context, 0, 0);
                count++;
            } else if (c == '-') {
                c = read(context, 0, 0);
                count++;
                *negative = 1;
            }
            state = 2;
            break;
        case 2:
            if ((base == 0 || base == 16) && c == '0') {
                c = read(context, 0, 0);
                state = 4;
                count++;
            } else {
                state = 8;
            }
            break;
        case 4:
            if (c == 'X' || c == 'x') {
                c = read(context, 0, 0);
                base = 16;
                state = 8;
                count++;
            } else {
                if (base == 0)
                    base = 8;
                state = 16;
            }
            break;
        case 8:
        case 16:
            if (base == 0)
                base = 10;
            if (maxPerBase == 0) {
                maxPerBase = (u64)func_0201f194(-1, base);
                maxLow = (s32)(u32)maxPerBase;
                high = (s32)(u32)(maxPerBase >> 32);
            }
            if (c >= 0 && c < 128 && (ctype[c] & 8) != 0) {
                digit = c - '0';
                if (digit < base) {
                    c = digit;
                    goto accumulate;
                }
                state = (state == 16) ? 32 : 64;
                break;
            }
            if (c >= 0 && c < 128 && (ctype[c] & 1) != 0) {
                digit = upper[c] - 55;
                if (digit < base) {
                    c = digit;
                    goto accumulate;
                }
            }
            state = (state == 16) ? 32 : 64;
            break;
        default:
            break;
        }
        continue;

accumulate:
        if (value >> 32 > (u32)high ||
            ((u32)(value >> 32) == (u32)high && (u32)value > (u32)maxLow))
            *overflow = 1;
        value *= base;
        if ((u64)c > ~value)
            *overflow = 1;
        value += c;
        count++;
        c = read(context, 0, 0);
        state = 16;
    }

    if ((state & 0x34) == 0)
        *endOffset = 0;
    else
        *endOffset = consumed + count - 1;
    read(context, c, 1);
    return (s64)value;
}
