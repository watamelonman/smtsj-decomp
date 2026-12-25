#ifndef LIBS_NITROSDK_SDK_0200F064_H
#define LIBS_NITROSDK_SDK_0200F064_H

#include "types.h"

/* Accessor routine handed out by func_020102d0; it reads its request through r0. */
typedef void (*Unk0200f064Accessor)(void *request);

/* Same-unit providers still linked from the delink. */
int func_0200f2f8(void);
int func_0200f344(void);
void func_0200f0a0(u32 lockId, u32 target);
void func_0200ff84(void *request);

u32 func_0200f2c0(void);
void func_0200f2e8(u32 value);
void func_0200f3c8(u32 lockId);
int func_0200fbd0(void);
int func_0200fbdc(void);
int func_020102c4(void);
Unk0200f064Accessor func_020102d0(void);
u32 func_02010534(void);

#endif
