#include "types.h"

/* The other six requested helpers are handwritten assembly in the public
 * NitroSDK reference and remain in the delink; see
 * docs/functions/libs-nitrosdk-sdk-02000d60.md for the hard list. */

enum { FX_ONE = 1 << 12 };

#pragma thumb on

/* MTX_Rot22_: write a caller-owned 2x2 rotation from Q12 sine and cosine
 * in the order used by NitroSDK FX_mtx22.c. */
void func_02000d78(s32 *m, s32 sine, s32 cosine)
{
    m[0] = cosine;
    m[1] = sine;
    m[2] = -sine;
    m[3] = cosine;
}

/* MTX_RotX33_: write a caller-owned 3x3 X rotation from Q12 sine and cosine.
 * NitroSDK FX_mtx33.c places the positive sine in row 2, column 3. */
void func_02000ec0(s32 *m, s32 sine, s32 cosine)
{
    m[0] = FX_ONE;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    m[4] = cosine;
    m[5] = sine;
    m[6] = 0;
    m[7] = -sine;
    m[8] = cosine;
}

#pragma thumb off
