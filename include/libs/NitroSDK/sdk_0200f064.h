#ifndef LIBS_NITROSDK_SDK_0200F064_H
#define LIBS_NITROSDK_SDK_0200F064_H

#include "types.h"

/* Accessor routine handed out by func_020102d0; it reads its request through r0. */
typedef void (*Unk0200f064Accessor)(void *request);

/* Same-unit providers still linked from the delink. */
int func_0200f2f8(void);
int func_0200f344(void);
void func_0200f0a0(s32 owner, s32 target);
void func_0200f124(s32 owner, s32 target);
void func_0200ff84(void *request);
void func_0200fc74(u32 cmd1, u32 cmd2);
void func_0200fcd4(void);
u32 func_02010074(void);
void func_02010260(void);
void func_020104e0(u32 tag, u32 data, s32 error);
void func_020105d0(u32 id);

u32 func_0200f2c0(void);
void func_0200f2d0(void);
void func_0200f2e8(u32 value);
int func_0200f360(void);
u32 func_0200f37c(void);
int func_0200f390(u32 lockId);
void func_0200f3c8(u32 lockId);
u32 func_0200fa5c(void);
u32 func_0200fa70(void);
u32 func_0200fa84(void);
int func_0200fbd0(void);
int func_0200fbdc(void);
int func_020102c4(void);
Unk0200f064Accessor func_020102d0(void);
u32 func_02010534(void);

#endif
