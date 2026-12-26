#include "types.h"

/* The other six requested helpers are handwritten assembly in the public
 * NitroSDK reference and remain in the delink; see
 * docs/functions/libs-nitrosdk-sdk-02000d60.md for the hard list. */

/** Signed 20.12 fixed-point value, matching NitroSDK's fx32. */
typedef s32 fx32;
/** 64-bit intermediate used by the SDK fixed-point multiply helpers. */
typedef s64 fx64;

/** 2x2 Q12 matrix layout from NitroSDK's MtxFx22. */
typedef struct NitroMtx22 {
    fx32 m[4];
} NitroMtx22;

/** 3x3 Q12 matrix layout from NitroSDK's MtxFx33. */
typedef struct NitroMtx33 {
    fx32 m[9];
} NitroMtx33;

/** 4x3 Q12 matrix layout from NitroSDK's MtxFx43 (three words per row). */
typedef struct NitroMtx43 {
    fx32 m[12];
} NitroMtx43;

/** Three-component Q12 vector from NitroSDK's VecFx32. */
typedef struct NitroVec3 {
    fx32 x;
    fx32 y;
    fx32 z;
} NitroVec3;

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

#pragma thumb off

/* MTX_ScaleApply22_ in NitroSDK FX_mtx22.c: multiply both entries of each
 * source row by x (row 0) or y (row 1), truncating the signed Q12 product.
 * Source and destination may alias because every matrix entry is read before
 * its destination is written. */
void func_02000d84(const NitroMtx22 *src, NitroMtx22 *dst, fx32 x, fx32 y)
{
    dst->m[0] = (fx32)(((fx64)x * src->m[0]) >> 12);
    dst->m[1] = (fx32)(((fx64)x * src->m[1]) >> 12);
    dst->m[2] = (fx32)(((fx64)y * src->m[2]) >> 12);
    dst->m[3] = (fx32)(((fx64)y * src->m[3]) >> 12);
}

/* MTX_ScaleApply33_ in NitroSDK FX_mtx33.c: scale row 0 by x, row 1 by y and
 * row 2 by z. Each signed Q12 product truncates before being stored, and the
 * source may alias the destination. */
void func_02000e00(const NitroMtx33 *src, NitroMtx33 *dst,
                   fx32 x, fx32 y, fx32 z)
{
    fx64 v;

    v = (fx64)x;
    dst->m[0] = (fx32)((v * src->m[0]) >> 12);
    dst->m[1] = (fx32)((v * src->m[1]) >> 12);
    dst->m[2] = (fx32)((v * src->m[2]) >> 12);

    v = (fx64)y;
    dst->m[3] = (fx32)((v * src->m[3]) >> 12);
    dst->m[4] = (fx32)((v * src->m[4]) >> 12);
    dst->m[5] = (fx32)((v * src->m[5]) >> 12);

    v = (fx64)z;
    dst->m[6] = (fx32)((v * src->m[6]) >> 12);
    dst->m[7] = (fx32)((v * src->m[7]) >> 12);
    dst->m[8] = (fx32)((v * src->m[8]) >> 12);
}

#pragma thumb on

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

/* MTX_MultVec33_ in NitroSDK FX_mtx33.c: rotate a Q12 vector by the upper
 * three rows of a 3x3 column-major matrix, shifting each three-term sum down
 * by 12. The vector, matrix and output are caller-owned; output may alias
 * input because all three inputs are loaded before the stores. */
void func_02000f10(const NitroVec3 *vec, const NitroMtx33 *mtx,
                   NitroVec3 *dst)
{
    fx32 x, y, z;

    x = vec->x;
    y = vec->y;
    z = vec->z;
    dst->x = (fx32)(((fx64)x * mtx->m[0] + (fx64)y * mtx->m[3] +
                     (fx64)z * mtx->m[6]) >> 12);
    dst->y = (fx32)(((fx64)x * mtx->m[1] + (fx64)y * mtx->m[4] +
                     (fx64)z * mtx->m[7]) >> 12);
    dst->z = (fx32)(((fx64)x * mtx->m[2] + (fx64)y * mtx->m[5] +
                     (fx64)z * mtx->m[8]) >> 12);
}

/* MTX_ScaleApply43_ in NitroSDK FX_mtx43.c: scale the 4x3 matrix's upper 3x3
 * block via func_02000e00 and copy the three translation entries unchanged.
 * The matrix is borrowed and destination may alias source. */
void func_02000fe8(const NitroMtx43 *src, NitroMtx43 *dst,
                   fx32 x, fx32 y, fx32 z)
{
    func_02000e00((const NitroMtx33 *)src, (NitroMtx33 *)dst, x, y, z);
    dst->m[9] = src->m[9];
    dst->m[10] = src->m[10];
    dst->m[11] = src->m[11];
}
