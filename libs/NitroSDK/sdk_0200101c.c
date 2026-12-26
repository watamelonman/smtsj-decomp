#include "types.h"

#define DIV_CONTROL (*(volatile u16 *)0x04000280)
#define DIV_NUMERATOR (*(volatile u64 *)0x04000290)
#define DIV_DENOMINATOR (*(volatile u64 *)0x04000298)
#define DIV_RESULT (*(const s64 *)0x040002a0)
#define SQRT_CONTROL (*(volatile u16 *)0x040002b0)
#define SQRT_RESULT (*(volatile u32 *)0x040002b4)
#define SQRT_PARAM (*(volatile u64 *)0x040002b8)

extern s32 func_02002204(void);
s32 func_0200226c(void);
void func_02002298(s32 numerator, s32 denominator);

/* FX_Div in pret/pokediamond FX_cp.c pairs the async start with the
 * rounded Q12 result reader, as do the two calls at 0x0200219c. */
s32 func_0200219c(s32 numerator, s32 denominator)
{
    func_02002298(numerator, denominator);
    return func_02002204();
}

/* FX_Sqrt (FX_cp.c) starts a 64-bit root only for positive Q12 inputs.
 * SQRT_PARAM receives the input in its upper word. */
s32 func_020021ac(s32 x)
{
    if (x <= 0)
        return 0;

    SQRT_CONTROL = 1;
    SQRT_PARAM = (u64)x << 32;
    return func_0200226c();
}

/* FX_GetDivResultFx64c (FX_cp.c) waits for DIVCNT bit 15 to clear
 * before returning all 32 fractional bits of the quotient. */
s64 func_020021e0(void)
{
    while (DIV_CONTROL & 0x8000) {
        /* The divider owns the result until completion. */
    }
    /* The completed quotient stays stable until the next division. */
    return DIV_RESULT;
}

/* FX_InvAsync (FX_cp.c) divides Q12 unity by x in 64/32 mode.
 * The caller must consume the result before reusing the divider. */
void func_0200223c(s32 x)
{
    DIV_CONTROL = 1;
    DIV_NUMERATOR = (u64)4096 << 32;
    DIV_DENOMINATOR = (u32)x;
}

/* FX_GetSqrtResult (FX_cp.c) polls SQRTCNT and rounds the hardware
 * root from 22 fractional bits to the SDK's 12. */
s32 func_0200226c(void)
{
    while (SQRT_CONTROL & 0x8000) {
        /* Wait for the pending square root. */
    }
    return (SQRT_RESULT + 512) >> 10;
}

/* FX_DivAsync (FX_cp.c) places the numerator in the high word for
 * a Q32 quotient. Writing the divisor last starts the operation. */
void func_02002298(s32 numerator, s32 denominator)
{
    DIV_CONTROL = 1;
    DIV_NUMERATOR = (u64)numerator << 32;
    DIV_DENOMINATOR = (u32)denominator;
}
