#ifndef LIBS_NITROSDK_SDK_0200101C_H
#define LIBS_NITROSDK_SDK_0200101C_H

#include "types.h"

/* Q12 fixed-point 3-vector (NitroSDK VecFx32). */
typedef struct Vec3Fx {
    s32 x;
    s32 y;
    s32 z;
} Vec3Fx;

/* Q12 4x3 affine matrix: three axis columns then the translation row (NitroSDK MtxFx43). */
typedef struct Mtx43Fx {
    s32 m[4][3];
} Mtx43Fx;

/* Q12 4x4 projection matrix (NitroSDK MtxFx44), row-major. */
typedef struct Mtx44Fx {
    s32 m[4][4];
} Mtx44Fx;

s32 func_0200219c(s32 numerator, s32 denominator);
s64 func_020021e0(void);
s32 func_02002204(void);
s32 func_020022c0(const Vec3Fx *a, const Vec3Fx *b);
void func_020022fc(const Vec3Fx *a, const Vec3Fx *b, Vec3Fx *out);
s32 func_02002380(const Vec3Fx *v);
void func_020023e0(const Vec3Fx *src, Vec3Fx *dst);
u16 func_020024f8(s32 y, s32 x);
void func_0200167c(const Vec3Fx *eye, const Vec3Fx *up, const Vec3Fx *target, Mtx43Fx *out);
void func_02001e48(s32 fovSin, s32 fovCos, s32 aspect, s32 near, s32 far, s32 scale, Mtx44Fx *out);

#endif
