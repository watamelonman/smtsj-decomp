#include "types.h"

/* The other six requested helpers are handwritten assembly in the public
 * NitroSDK reference and remain in the delink; see
 * docs/functions/libs-nitrosdk-sdk-02000d60.md for the hard list. */

#pragma thumb on

/* MTX_Rot22_: caller supplies Q12 sine and cosine (FX_mtx22.c). */
void func_02000d78(s32 *m, s32 sine, s32 cosine)
{
    m[0] = cosine;
    m[1] = sine;
    m[2] = -sine;
    m[3] = cosine;
}
/* MTX_RotX33_: Q12 sine/cosine build the X rotation (FX_mtx33.c). */
void func_02000ec0(s32 *m, s32 sine, s32 cosine)
{
    m[0] = 4096;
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
