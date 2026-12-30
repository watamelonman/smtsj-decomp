#ifndef MSL_02017850_H
#define MSL_02017850_H

#include "types.h"

/** MSL double-precision math entry points.
 *
 * The four forwarding functions below pass a double argument unchanged to a
 * routine in this library; callers in libs/CRI pass the result of _f2d, so the
 * argument and result are doubles. The remaining helpers expose the MSL free
 * path, sign/exponent operations and an integer bound. */

/** Bit view of a double, so sign and exponent helpers can test words without
 * converting the value (the ARM ABI passes the low word in r0 and the high
 * word in r1). */
typedef union MslDoubleBits {
    double value;
    u32 words[2];
} MslDoubleBits;

/** Decimal value used by the MSL dtoa helpers: a sign byte and pad byte, a
 * signed decimal exponent at +2, a digit count at +4 and the decimal digits at
 * +5. The sign is stored as the first byte only (the MSL text parser clears it
 * with a byte store); the count is one byte and the conversion helpers retain at most
 * 32 digits, making the complete value 38 bytes. */
typedef struct MslDecimal {
    s8 sign;
    u8 pad;
    s16 exponent;
    u8 length;
    u8 digits[32];
} MslDecimal;

/** Forward a double argument to func_02017058. */
double func_0201ba48(double value);

/** Forward a double argument to func_02017850. */
double func_0201ba54(double value);

/** Forward a double argument to func_020186d4. */
double func_0201ba60(double value);

/** Forward two double arguments to func_020188ac (the power entry point). */
double func_0201ba6c(double base, double exponent);

/** Decide whether the decimal value must round up at digit `digits`: the digit
 * itself, the trailing digits, and the previous digit's parity (round-half to
 * even). Returns 1 to round up and -1 to leave the value unchanged. */
int func_0201ba78(MslDecimal *value, int digits);

/** Parse integer digits into `value`, store the binary exponent, and set the
 * round-up flag for the first discarded character (MSL `__str2dec`). */
void func_0201bdc4(MslDecimal *value, const s8 *text, s16 exponent);

/** Population count of a 64-bit word (0..64), used to measure how many
 * significant bits a normalised double mantissa has. */
int func_0201ce94(u64 value);

/** Classify a double by its IEEE bit pattern: 1 NaN, 2 infinity, 3 zero,
 * 4 normal, 5 denormal (MSL `__dclass` semantics). */
int func_0201cf3c(double value);

/** No-op helper; its whole body is a return. */
void func_0201bb30(void);

/** Clear the sign bit of a double and return it. */
double func_0201b3ec(double value);

/** Copy the sign of the second double onto the first. */
double func_0201b254(double magnitude, double sign_source);

/** Set a decimal digit count and propagate the rounding increment. */
void func_0201bb34(MslDecimal *value, int digits);

/** Add an integer to a double's binary exponent. */
double func_0201cfac(double value, int exponent_adjust);

/** Return the sign bit (0x80000000) of the high word of a double. */
s32 func_0201cf28(double value);

/** Release a heap block through MSL's allocator (arena 0, heap -1). */
s32 func_0201cfd8(void *block);

/** Return the largest positive signed 32-bit value (0x7fffffff). */
s32 func_0201e048(void);

/** Borrowed formatting request. Only the signed precision at offset two is
 * observed by __num2dec; callers retain ownership of the request. */
typedef struct MslDecimalFormat {
    u8 style;
    u8 pad;
    s16 digits;
} MslDecimalFormat;

/** Split a double into a fraction and binary exponent; nonfinite inputs and
 * signed zero pass through with exponent zero. The exponent output is required. */
double func_0201b5cc(double value, int *exponent);

/** Compare numeric decimal magnitudes, ignoring signs and trailing zeros.
 * Both inputs must contain at least a leading digit, including for zero. */
int func_0201c1e4(const MslDecimal *left, const MslDecimal *right);

/** Return whether the left numeric decimal magnitude is smaller; input signs
 * are ignored, and both inputs must have a valid leading digit. */
int func_0201c2c4(const MslDecimal *left, const MslDecimal *right);

/** Subtract decimal magnitudes (`left - right`, left >= right) into
 * caller-owned output, rounding half to even and trimming leading zeros. */
void func_0201c3a4(MslDecimal *result, const MslDecimal *left, const MslDecimal *right);

/** Format a double to ASCII decimal digits at at most 32 digits of precision.
 * Request and output are borrowed; special markers pass through unchanged. */
void func_0201c7c8(const MslDecimalFormat *format, double number, MslDecimal *value);

/** Compute cosine in radians, reducing finite arguments through the MSL kernel. */
double func_0201b27c(double value);

/** Round toward negative infinity, preserving signed zero and nonfinite values. */
double func_0201b40c(double value);

/** Compute sine in radians, reducing finite arguments through the MSL kernel. */
double func_0201b8d4(double value);

/** Reduce `value` modulo pi/2 into the caller-owned pair `remainder[0]` and
 * `remainder[1]` and return the quadrant (MSL `__ieee754_rem_pio2`). */
int func_02019a34(double value, double *remainder);

/** Convert to at most 32 numeric decimal digits in caller-owned storage.
 * Zero, infinity and NaN have a single digit (0, 'I' or 'N'). */
void func_0201c648(MslDecimal *value, double number);

/** Multiply decimal magnitudes into output, with ties-to-even rounding.
 * Output and input storage remain caller-owned. */
void func_0201bc40(MslDecimal *out, const MslDecimal *left, const MslDecimal *right);

/** Compute log10; zero and negative inputs set the existing MSL errno to 33. */
double func_020186d4(double value);

/** Compute square root of a binary64 value. The body is the precompiled MSL
 * runtime assembly `_dsqrt` at 0x0201d8c4 (it needs inline CLZ normalization),
 * so it stays in the delink until a human resolves the compiler limit.
 * See DEC-552 and `docs/functions/libs-msl-msl-02017850.md`. */
double func_0201d8c4(double value);

/** Add two binary32 values. The body is the precompiled MSL runtime assembly
 * `_fadd` at 0x0201de2c; it branches into _fsub + 12 in another delink unit
 * without a relocation, so it stays in the delink pending human configuration
 * resolution. See DEC-552 and `docs/functions/libs-msl-msl-02017850.md`. */
float _fadd(float left, float right);

/** Add two binary64 values. The body is the precompiled MSL runtime assembly
 * archived as RUNTIME_d_add.s; it enters the subtract routine at +0x10 for
 * opposite signs and uses carry-rotate rounding not selectable from C, so it
 * stays delinked. See the shared hard list in `docs/functions/libs-msl-msl-02017850.md`. */
double func_0201cff0(double left, double right);

/** Multiply two binary64 values. The body is the precompiled MSL runtime
 * assembly archived as RUNTIME_d_mul.s; it needs inline UMULL carry chains and
 * CLZ normalization unavailable from C in this compiler, so it stays delinked.
 * See the shared hard list in `docs/functions/libs-msl-msl-02017850.md`. */
double _dmul(double left, double right);

/** Subtract two binary64 values (`left - right`). The current ROM symbol map
 * names this 0x0201da78 entry `_dadd`, but archived MSL names the identical
 * body `_dsub` (DEC-541). It enters the add routine at +0x10 for opposite signs
 * and uses CLZ normalization, so it stays delinked. */
double _dadd(double left, double right);

#endif
