#include "types.h"
#include "libs/NitroSDK/sdk_0200101c.h"

#define DIV_CONTROL (*(volatile u16 *)0x04000280)
/* Plain 64-bit operand views reproduce the original coalesced divider stores
 * and instruction order; the busy flags and results stay volatile. See DEC-544. */
#define DIV_NUMERATOR (*(u64 *)0x04000290)
#define DIV_DENOMINATOR (*(u64 *)0x04000298)
#define DIV_RESULT (*(const s64 *)0x040002a0)
#define SQRT_CONTROL (*(volatile u16 *)0x040002b0)
#define SQRT_RESULT (*(volatile u32 *)0x040002b4)
#define SQRT_PARAM (*(u64 *)0x040002b8)

/* Arctangent table (s16, indexed by a Q12 ratio >> 5) owned by the data section. */
extern const s16 data_0212a29c[];

s32 func_0200226c(void);
void func_02002298(s32 numerator, s32 denominator);

/* MTX_LookAt (the load-free G3i_LookAt_ body in pret/pokediamond GX_g3_util.c):
 * builds the Q12 view matrix from eye position, up vector and target. */
void func_0200167c(const Vec3Fx *eye, const Vec3Fx *up, const Vec3Fx *target, Mtx43Fx *out)
{
    Vec3Fx zAxis;
    Vec3Fx xAxis;
    Vec3Fx yAxis;

    zAxis.x = eye->x - target->x;
    zAxis.y = eye->y - target->y;
    zAxis.z = eye->z - target->z;
    func_020023e0(&zAxis, &zAxis);
    func_020022fc(up, &zAxis, &xAxis);
    func_020023e0(&xAxis, &xAxis);
    func_020022fc(&zAxis, &xAxis, &yAxis);

    out->m[0][0] = xAxis.x;
    out->m[0][1] = yAxis.x;
    out->m[0][2] = zAxis.x;
    out->m[1][0] = xAxis.y;
    out->m[1][1] = yAxis.y;
    out->m[1][2] = zAxis.y;
    out->m[2][0] = xAxis.z;
    out->m[2][1] = yAxis.z;
    out->m[2][2] = zAxis.z;
    out->m[3][0] = -func_020022c0(eye, &xAxis);
    out->m[3][1] = -func_020022c0(eye, &yAxis);
    out->m[3][2] = -func_020022c0(eye, &zAxis);
}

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

/* FX_GetDivResult (FX_cp.c): waits for the divider and rounds the Q32 quotient to Q12. */
s32 func_02002204(void)
{
    while (DIV_CONTROL & 0x8000) {
    }
    return (DIV_RESULT + 0x80000) >> 20;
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

/* VEC_DotProduct (FX_vec.c): Q12 dot product with rounding. */
s32 func_020022c0(const Vec3Fx *a, const Vec3Fx *b)
{
    s64 d = (s64)a->x * b->x + (s64)a->y * b->y + (s64)a->z * b->z;
    return (d + 0x800) >> 12;
}

/* VEC_Mag (pret/pokediamond FX_vec.c): Q12 magnitude via the hardware square
 * root. The squared length is scaled by four before the root and the extra
 * bit is rounded back off so the result is the rounded Q12 length. */
s32 func_02002380(const Vec3Fx *v)
{
    s64 l2 = (s64)v->x * v->x;
    l2 += (s64)v->y * v->y;
    l2 += (s64)v->z * v->z;
    SQRT_CONTROL = 1;
    SQRT_PARAM = (u64)(l2 * 4);
    while (SQRT_CONTROL & 0x8000) {
        /* Wait for the pending square root. */
    }
    return ((s32)SQRT_RESULT + 1) >> 1;
}

/* VEC_Normalize (pret/pokediamond FX_vec.c): normalizes src into dst by
 * computing 1/sqrt(l2) as sqrt(l2) * (1/l2) with the hardware divider and
 * square root, then scaling the vector in Q45 fixed point. src and dst may
 * alias. */
void func_020023e0(const Vec3Fx *src, Vec3Fx *dst)
{
    s64 l2 = (s64)src->x * src->x;
    l2 += (s64)src->y * src->y;
    l2 += (s64)src->z * src->z;
    DIV_CONTROL = 2;
    DIV_NUMERATOR = 0x0100000000000000ULL;
    DIV_DENOMINATOR = (u64)l2;
    SQRT_CONTROL = 1;
    SQRT_PARAM = (u64)(l2 * 4);
    while (SQRT_CONTROL & 0x8000) {
        /* Wait for the pending square root. */
    }
    s32 sqrtResult = (s32)SQRT_RESULT;
    while (DIV_CONTROL & 0x8000) {
        /* Wait for the pending division. */
    }
    l2 = DIV_RESULT;
    l2 = (s64)sqrtResult * l2;
    dst->x = (s32)((l2 * src->x + (1LL << 44)) >> 45);
    dst->y = (s32)((l2 * src->y + (1LL << 44)) >> 45);
    dst->z = (s32)((l2 * src->z + (1LL << 44)) >> 45);
}

/* MTX_PerspectiveW (NitroSDK perspective builder; G3i_PerspectiveW_ in
 * pret/pokediamond GX_g3_util.c without the GX load side effect): builds a
 * Q12 4x4 projection matrix from the Q12 sine/cosine of the field of view,
 * aspect ratio, near/far clip planes and extra Q12 W scale. The hardware
 * divider builds the X scale (fovcot / aspect) and the far-plane terms. */
void func_02001e48(s32 fovSin, s32 fovCos, s32 aspect, s32 nearPlane, s32 farPlane, s32 scale, Mtx44Fx *out)
{
    s32 fovcot = func_0200219c(fovCos, fovSin);
    s64 temp0;
    s32 temp1;
    s32 temp2;

    DIV_NUMERATOR = (s64)0x1000 << 32;
    DIV_DENOMINATOR = (u32)(nearPlane - farPlane);

    if (scale != 0x1000)
        fovcot = (fovcot * scale) / 0x1000;

    out->m[0][1] = 0;
    out->m[0][2] = 0;
    out->m[0][3] = 0;
    out->m[1][0] = 0;
    out->m[1][1] = fovcot;
    out->m[1][2] = 0;
    out->m[1][3] = 0;
    out->m[2][0] = 0;
    out->m[2][1] = 0;
    out->m[2][3] = -scale;
    out->m[3][0] = 0;
    out->m[3][1] = 0;
    out->m[3][3] = 0;

    temp0 = func_020021e0();
    DIV_NUMERATOR = (s64)fovcot << 32;
    DIV_DENOMINATOR = (u32)aspect;
    if (scale != 0x1000)
        temp0 = (temp0 * scale) / 0x1000;

    temp1 = (s32)(((s64)(farPlane + nearPlane) * temp0 + (1LL << 31)) >> 32);
    temp2 = (s32)((((s32)(((s64)(nearPlane << 1) * farPlane + (1 << 11)) >> 12)) *
                   temp0 + (1LL << 31)) >> 32);

    out->m[2][2] = temp1;
    out->m[3][2] = temp2;
    out->m[0][0] = func_02002204();
}

/* VEC_CrossProduct (FX_vec.c): out = a x b, Q12 with rounding. */
void func_020022fc(const Vec3Fx *a, const Vec3Fx *b, Vec3Fx *out)
{
    s32 x = ((s64)a->y * b->z - (s64)a->z * b->y + 0x800) >> 12;
    s32 y = ((s64)a->z * b->x - (s64)a->x * b->z + 0x800) >> 12;
    s32 z = ((s64)a->x * b->y - (s64)a->y * b->x + 0x800) >> 12;
    out->x = x;
    out->y = y;
    out->z = z;
}

/* FX_Atan2Idx (FX_atan.c): angle index (65536 per turn) of the vector (x, y) from the arctangent table. */
u16 func_020024f8(s32 y, s32 x)
{
    s32 num;
    s32 den;
    s32 base;
    s32 plus;

    if (y > 0) {
        if (x > 0) {
            if (x > y) {
                num = y;
                den = x;
                base = 0;
                plus = 1;
            } else if (x < y) {
                num = x;
                den = y;
                base = 0x4000;
                plus = 0;
            } else {
                return 0x2000;
            }
        } else if (x < 0) {
            x = -x;
            if (x < y) {
                num = x;
                den = y;
                base = 0x4000;
                plus = 1;
            } else if (x > y) {
                num = y;
                den = x;
                base = 0x8000;
                plus = 0;
            } else {
                return 0x6000;
            }
        } else {
            return 0x4000;
        }
    } else if (y < 0) {
        y = -y;
        if (x < 0) {
            x = -x;
            if (x > y) {
                num = y;
                den = x;
                base = -0x8000;
                plus = 1;
            } else if (x < y) {
                num = x;
                den = y;
                base = -0x4000;
                plus = 0;
            } else {
                return 0xa000;
            }
        } else if (x > 0) {
            if (x < y) {
                num = x;
                den = y;
                base = -0x4000;
                plus = 1;
            } else if (x > y) {
                num = y;
                den = x;
                base = 0;
                plus = 0;
            } else {
                return 0xe000;
            }
        } else {
            return 0xc000;
        }
    } else {
        return x >= 0 ? (u16)0 : (u16)0x8000;
    }
    if (den == 0) {
        return 0;
    }
    if (plus != 0) {
        return base + data_0212a29c[func_0200219c(num, den) >> 5];
    }
    return base - data_0212a29c[func_0200219c(num, den) >> 5];
}

/* MI_Copy48B copies an in-place inverse back to its caller. */
extern void func_020087f8(void *source, void *destination);

/* MTX_Inverse43 in pokediamond FX_mtx43.c uses the divider on the rounded Q12 determinant. A singular matrix
 * returns -1 without writing inv. */
s32 func_0200101c(const Mtx43Fx *mtx, Mtx43Fx *inv)
{
    Mtx43Fx tempmat;
    Mtx43Fx *dst;
    s32 minor00, minor01, minor02, det;
    s32 minor10, minor20, minor11, minor21;
    if (mtx == inv)
        dst = &tempmat;
    else
        dst = inv;

    /* Round the first-row minors before expanding the determinant. */
    minor00 = (s32)(((s64)mtx->m[1][1] * mtx->m[2][2] - (s64)mtx->m[1][2] * mtx->m[2][1] + 0x800) >> 12);
    minor01 = (s32)(((s64)mtx->m[1][0] * mtx->m[2][2] - (s64)mtx->m[1][2] * mtx->m[2][0] + 0x800) >> 12);
    minor02 = (s32)(((s64)mtx->m[1][0] * mtx->m[2][1] - (s64)mtx->m[1][1] * mtx->m[2][0] + 0x800) >> 12);
    det = (s32)(((s64)mtx->m[0][0] * minor00 - (s64)mtx->m[0][1] * minor01 + (s64)mtx->m[0][2] * minor02 + 0x800) >>
                12);

    if (det == 0)
        return -1;

    func_0200223c(det);

    minor10 = (s32)(((s64)mtx->m[0][1] * mtx->m[2][2] - (s64)mtx->m[2][1] * mtx->m[0][2]) >> 12);
    minor20 = (s32)(((s64)mtx->m[0][1] * mtx->m[1][2] - (s64)mtx->m[1][1] * mtx->m[0][2]) >> 12);
    minor11 = (s32)(((s64)mtx->m[0][0] * mtx->m[2][2] - (s64)mtx->m[2][0] * mtx->m[0][2]) >> 12);
    minor21 = (s32)(((s64)mtx->m[0][0] * mtx->m[1][2] - (s64)mtx->m[1][0] * mtx->m[0][2]) >> 12);

    s32 invDet = func_02002204();
    dst->m[0][0] = (s32)(((s64)invDet * minor00) >> 12);
    dst->m[0][1] = -(s32)(((s64)invDet * minor10) >> 12);
    dst->m[0][2] = (s32)(((s64)invDet * minor20) >> 12);
    dst->m[1][0] = -(s32)(((s64)invDet * minor01) >> 12);
    dst->m[1][1] = (s32)(((s64)invDet * minor11) >> 12);
    dst->m[1][2] = -(s32)(((s64)invDet * minor21) >> 12);

    dst->m[2][0] = (s32)(((s64)invDet * minor02) >> 12);
    s32 minor12 = (s32)(((s64)mtx->m[0][0] * mtx->m[2][1] - (s64)mtx->m[2][0] * mtx->m[0][1]) >> 12);
    dst->m[2][1] = -(s32)(((s64)invDet * minor12) >> 12);
    s32 minor22 = (s32)(((s64)mtx->m[0][0] * mtx->m[1][1] - (s64)mtx->m[1][0] * mtx->m[0][1]) >> 12);
    dst->m[2][2] = (s32)(((s64)invDet * minor22) >> 12);
    dst->m[3][0] = -(s32)(((s64)dst->m[0][0] * mtx->m[3][0] + (s64)dst->m[1][0] * mtx->m[3][1] +
                           (s64)dst->m[2][0] * mtx->m[3][2]) >>
                          12);
    dst->m[3][1] = -(s32)(((s64)dst->m[0][1] * mtx->m[3][0] + (s64)dst->m[1][1] * mtx->m[3][1] +
                           (s64)dst->m[2][1] * mtx->m[3][2]) >>
                          12);
    dst->m[3][2] = -(s32)(((s64)dst->m[0][2] * mtx->m[3][0] + (s64)dst->m[1][2] * mtx->m[3][1] +
                           (s64)dst->m[2][2] * mtx->m[3][2]) >>
                          12);

    if (dst == &tempmat)
        func_020087f8(&tempmat, inv);
    return 0;
}

/* MTX_Concat43 in pokediamond FX_mtx43.c composes Q12 affine transforms. Cache rows for c == a and defer writes for
 * c == b. */
void func_020013a8(const Mtx43Fx *a, const Mtx43Fx *b, Mtx43Fx *c)
{
    Mtx43Fx temp;
    Mtx43Fx *dst;
    s32 a0, a1, a2;
    s32 b0, b1, b2;

    if (c == b)
        dst = &temp;
    else
        dst = c;

    a0 = a->m[0][0];
    a1 = a->m[0][1];
    a2 = a->m[0][2];
    dst->m[0][0] = (s32)(((s64)a0 * b->m[0][0] + (s64)a1 * b->m[1][0] + (s64)a2 * b->m[2][0]) >> 12);
    dst->m[0][1] = (s32)(((s64)a0 * b->m[0][1] + (s64)a1 * b->m[1][1] + (s64)a2 * b->m[2][1]) >> 12);
    b0 = b->m[0][2];
    b1 = b->m[1][2];
    b2 = b->m[2][2];
    dst->m[0][2] = (s32)(((s64)a0 * b0 + (s64)a1 * b1 + (s64)a2 * b2) >> 12);
    a0 = a->m[1][0];
    a1 = a->m[1][1];
    a2 = a->m[1][2];
    dst->m[1][2] = (s32)(((s64)a0 * b0 + (s64)a1 * b1 + (s64)a2 * b2) >> 12);
    dst->m[1][1] = (s32)(((s64)a0 * b->m[0][1] + (s64)a1 * b->m[1][1] + (s64)a2 * b->m[2][1]) >> 12);
    b0 = b->m[0][0];
    b1 = b->m[1][0];
    b2 = b->m[2][0];
    dst->m[1][0] = (s32)(((s64)a0 * b0 + (s64)a1 * b1 + (s64)a2 * b2) >> 12);
    a0 = a->m[2][0];
    a1 = a->m[2][1];
    a2 = a->m[2][2];
    dst->m[2][0] = (s32)(((s64)a0 * b0 + (s64)a1 * b1 + (s64)a2 * b2) >> 12);
    dst->m[2][1] = (s32)(((s64)a0 * b->m[0][1] + (s64)a1 * b->m[1][1] + (s64)a2 * b->m[2][1]) >> 12);
    b0 = b->m[0][2];
    b1 = b->m[1][2];
    b2 = b->m[2][2];
    dst->m[2][2] = (s32)(((s64)a0 * b0 + (s64)a1 * b1 + (s64)a2 * b2) >> 12);
    a0 = a->m[3][0];
    a1 = a->m[3][1];
    a2 = a->m[3][2];
    dst->m[3][2] = (s32)((((s64)a0 * b0 + (s64)a1 * b1 + (s64)a2 * b2) >> 12) + b->m[3][2]);
    dst->m[3][1] = (s32)((((s64)a0 * b->m[0][1] + (s64)a1 * b->m[1][1] + (s64)a2 * b->m[2][1]) >> 12) + b->m[3][1]);
    dst->m[3][0] = (s32)((((s64)a0 * b->m[0][0] + (s64)a1 * b->m[1][0] + (s64)a2 * b->m[2][0]) >> 12) + b->m[3][0]);
    if (dst == &temp)
        *c = temp;
}

/* MTX_Concat44 in pokediamond FX_mtx44.c multiplies Q12 matrices, truncating each dot product once. Either input
 * may alias c. */
void func_020017e4(const Mtx44Fx *a, const Mtx44Fx *b, Mtx44Fx *c)
{
    Mtx44Fx temp;
    Mtx44Fx *dst;
    s32 a0, a1, a2, a3;
    s32 b0, b1, b2, b3;

    if (c == b)
        dst = &temp;
    else
        dst = c;

    a0 = a->m[0][0];
    a1 = a->m[0][1];
    a2 = a->m[0][2];
    a3 = a->m[0][3];
    dst->m[0][0] =
        (s32)(((s64)a0 * b->m[0][0] + (s64)a1 * b->m[1][0] + (s64)a2 * b->m[2][0] + (s64)a3 * b->m[3][0]) >> 12);
    dst->m[0][1] =
        (s32)(((s64)a0 * b->m[0][1] + (s64)a1 * b->m[1][1] + (s64)a2 * b->m[2][1] + (s64)a3 * b->m[3][1]) >> 12);
    dst->m[0][3] =
        (s32)(((s64)a0 * b->m[0][3] + (s64)a1 * b->m[1][3] + (s64)a2 * b->m[2][3] + (s64)a3 * b->m[3][3]) >> 12);
    b0 = b->m[0][2];
    b1 = b->m[1][2];
    b2 = b->m[2][2];
    b3 = b->m[3][2];
    dst->m[0][2] = (s32)(((s64)a0 * b0 + (s64)a1 * b1 + (s64)a2 * b2 + (s64)a3 * b3) >> 12);
    a0 = a->m[1][0];
    a1 = a->m[1][1];
    a2 = a->m[1][2];
    a3 = a->m[1][3];
    dst->m[1][2] = (s32)(((s64)a0 * b0 + (s64)a1 * b1 + (s64)a2 * b2 + (s64)a3 * b3) >> 12);
    dst->m[1][1] =
        (s32)(((s64)a0 * b->m[0][1] + (s64)a1 * b->m[1][1] + (s64)a2 * b->m[2][1] + (s64)a3 * b->m[3][1]) >> 12);
    dst->m[1][3] =
        (s32)(((s64)a0 * b->m[0][3] + (s64)a1 * b->m[1][3] + (s64)a2 * b->m[2][3] + (s64)a3 * b->m[3][3]) >> 12);
    b0 = b->m[0][0];
    b1 = b->m[1][0];
    b2 = b->m[2][0];
    b3 = b->m[3][0];
    dst->m[1][0] = (s32)(((s64)a0 * b0 + (s64)a1 * b1 + (s64)a2 * b2 + (s64)a3 * b3) >> 12);
    a0 = a->m[2][0];
    a1 = a->m[2][1];
    a2 = a->m[2][2];
    a3 = a->m[2][3];
    dst->m[2][0] = (s32)(((s64)a0 * b0 + (s64)a1 * b1 + (s64)a2 * b2 + (s64)a3 * b3) >> 12);
    dst->m[2][1] =
        (s32)(((s64)a0 * b->m[0][1] + (s64)a1 * b->m[1][1] + (s64)a2 * b->m[2][1] + (s64)a3 * b->m[3][1]) >> 12);
    dst->m[2][3] =
        (s32)(((s64)a0 * b->m[0][3] + (s64)a1 * b->m[1][3] + (s64)a2 * b->m[2][3] + (s64)a3 * b->m[3][3]) >> 12);
    b0 = b->m[0][2];
    b1 = b->m[1][2];
    b2 = b->m[2][2];
    b3 = b->m[3][2];
    dst->m[2][2] = (s32)(((s64)a0 * b0 + (s64)a1 * b1 + (s64)a2 * b2 + (s64)a3 * b3) >> 12);
    a0 = a->m[3][0];
    a1 = a->m[3][1];
    a2 = a->m[3][2];
    a3 = a->m[3][3];
    dst->m[3][2] = (s32)(((s64)a0 * b0 + (s64)a1 * b1 + (s64)a2 * b2 + (s64)a3 * b3) >> 12);
    dst->m[3][1] =
        (s32)(((s64)a0 * b->m[0][1] + (s64)a1 * b->m[1][1] + (s64)a2 * b->m[2][1] + (s64)a3 * b->m[3][1]) >> 12);
    dst->m[3][0] =
        (s32)(((s64)a0 * b->m[0][0] + (s64)a1 * b->m[1][0] + (s64)a2 * b->m[2][0] + (s64)a3 * b->m[3][0]) >> 12);
    dst->m[3][3] =
        (s32)(((s64)a0 * b->m[0][3] + (s64)a1 * b->m[1][3] + (s64)a2 * b->m[2][3] + (s64)a3 * b->m[3][3]) >> 12);
    if (dst == &temp)
        *c = temp;
}

/* G3i_OrthoW_ in pokediamond GX_g3_util.c pipelines three divider reciprocals for a scaled Q12 orthographic matrix.
 * This variant only writes memory. */
void func_02001f94(s32 top, s32 bottom, s32 left, s32 right, s32 near, s32 far, s32 scale, Mtx44Fx *mtx)
{
    s64 invWidth, invHeight, invDepth;
    s32 translateX, translateY, translateZ;

    func_0200223c(right - left);
    mtx->m[0][1] = 0;
    mtx->m[0][2] = 0;
    mtx->m[0][3] = 0;
    mtx->m[1][0] = 0;
    mtx->m[1][2] = 0;
    mtx->m[1][3] = 0;
    mtx->m[2][0] = 0;
    mtx->m[2][1] = 0;
    mtx->m[2][3] = 0;
    mtx->m[3][3] = scale;

    invWidth = func_020021e0();
    DIV_NUMERATOR = (s64)0x1000 << 32;
    DIV_DENOMINATOR = (u32)(top - bottom);
    if (scale != 0x1000)
        invWidth = (invWidth * scale) / 0x1000;
    mtx->m[0][0] = (s32)((0x2000 * invWidth + (1LL << 31)) >> 32);

    invHeight = func_020021e0();
    DIV_NUMERATOR = (s64)0x1000 << 32;
    DIV_DENOMINATOR = (u32)(near - far);
    if (scale != 0x1000)
        invHeight = (invHeight * scale) / 0x1000;
    mtx->m[1][1] = (s32)((0x2000 * invHeight + (1LL << 31)) >> 32);

    invDepth = func_020021e0();
    if (scale != 0x1000)
        invDepth = (invDepth * scale) / 0x1000;
    mtx->m[2][2] = (s32)((0x2000 * invDepth + (1LL << 31)) >> 32);
    translateX = (s32)(((-(right + left)) * invWidth + (1LL << 31)) >> 32);
    translateY = (s32)(((-(top + bottom)) * invHeight + (1LL << 31)) >> 32);
    translateZ = (s32)(((far + near) * invDepth + (1LL << 31)) >> 32);
    mtx->m[3][0] = translateX;
    mtx->m[3][1] = translateY;
    mtx->m[3][2] = translateZ;
}
