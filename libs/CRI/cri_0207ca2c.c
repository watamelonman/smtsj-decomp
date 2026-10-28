/* Partial CRI work-area view for the translation unit that spans
 * 0x0207ca2c..0x0207d7e0. These sixteen entry points only touch the fields
 * established by their delinked ARM loads and stores, so the remaining bytes
 * stay opaque and the unit keeps linking from the delink until a human marks
 * it `complete` in config/arm9/delinks.txt. */
#include "types.h"

/** Borrowed work-area prefix. Offsets +0x2c..+0x4c are read or written by the
 * accessors below; +0x48/+0x4c are the callback/context pair installed by
 * func_0207d75c (caller func_0207f9e8 passes func_0207fa6c and its object). */
typedef struct Cri0207ca2cWork {
    u8 pad_000[0x2c];
    s32 unk_02c;
    s32 unk_030;
    s32 unk_034;
    s32 unk_038;
    s32 unk_03c;
    s32 unk_040;
    s32 unk_044;
    void *unk_048;
    void *unk_04c;
    u8 pad_050[0x48];
    s16 unk_098;
} Cri0207ca2cWork;

/** Player handle prefix; only the borrowed work-area pointer at +4 is observed
 * by func_0207d780 (target `ldr r0,[r0,#4]`). */
typedef struct Cri0207ca2cHandle {
    u32 unk_000;
    void *unk_004;
} Cri0207ca2cHandle;

/** Player/provider prefix used by the update helpers below. The +4 slot borrows
 * the codec work area described by Cri0207ca2cWork; +0x2c/+0x30/+0x34 are the
 * player's accumulated position words, and +0xa4 mirrors the raw value that
 * func_0207a8d0 reduces to the work flag at +0xac. */
typedef struct Cri0207ca2cProvider {
    u8 pad_000[4];
    Cri0207ca2cWork *unk_004;
    u8 pad_008[0x24];
    s32 unk_02c;
    s32 unk_030;
    s32 unk_034;
    u8 pad_038[0x6c];
    s32 unk_0a4;
} Cri0207ca2cProvider;

/* Returns the signed halfword at work+0x98; defined in cri_02079ea0.c. */
extern s32 func_0207a6ec(void *work);
/* Query entry points called with the borrowed codec work area; all are defined
 * in cri_02079ea0.c except where noted. */
extern u32 func_0207a6f4(void *work);
extern s32 func_0207a6fc(void *work);
extern s32 func_0207a728(void *work);
extern u32 func_0207a730(void *work);
extern u32 func_0207a738(void *work);
extern u32 func_0207a8e4(void *work);
extern u32 func_0207a9b4(void *work);
extern u32 func_0207a9bc(void *work);
extern void func_0207a8d0(void *work, s32 value);
extern void func_0207ad3c(void *work);
/* Same-unit providers still linked from the delink. */
extern void func_0207cd80(void *provider);
extern void func_0207d190(void *provider);

/** Advances the player's three accumulated position words from the codec work
 * state (0207d33c). The step is the work's result word at +0x90, clamped to the
 * remaining stream length (work+0x18 minus the player's +0x34 word); the same
 * clamped step is added to +0x2c and +0x34, while the +0x94 word advances
 * +0x30. Both the player and its borrowed work area remain caller-owned. */
void func_0207d33c(Cri0207ca2cProvider *self)
{
    Cri0207ca2cWork *work = self->unk_004;
    s32 remaining = func_0207a738(work);
    s32 advanced = func_0207a9b4(work);
    s32 step = func_0207a9bc(work);
    s32 limit = remaining - self->unk_034;

    if (step >= limit)
        step = limit;

    self->unk_02c += step;
    self->unk_030 += advanced;
    self->unk_034 += step;
}

/** Runs the codec state machine for one player update (0207d3a0). A zero state
 * word at work+4 first dispatches the reset helper func_0207cd80;
 * func_0207ad3c then always runs, and state 3 additionally runs
 * func_0207d190. Finally, only for the stream states 10/20/11/12/15 held in the
 * state halfword at work+0x98, the position advance is committed via
 * func_0207d33c. Both objects remain caller-owned. */
void func_0207d3a0(Cri0207ca2cProvider *self)
{
    Cri0207ca2cWork *work = self->unk_004;
    s16 state;

    if (func_0207a8e4(work) == 0)
        func_0207cd80(self);

    func_0207ad3c(work);

    if (func_0207a8e4(work) == 3)
        func_0207d190(self);

    state = work->unk_098;
    if (state == 10 || state == 20 || state == 11 || state == 12 || state == 15)
        func_0207d33c(self);
}

/** Returns the word at +0x30 (0207d730: `ldr r0,[r0,#48]`), the value written
 * through the +4 work-area handle by the neighbouring CRI provider. The work
 * area is borrowed and ownership stays with the caller. */
s32 func_0207d730(Cri0207ca2cWork *self)
{
    return self->unk_030;
}

/** Returns the word at +0x2c (0207d738: `ldr r0,[r0,#44]`); callers
 * func_0207ff28 feed it to the position stride setup. The work area remains
 * caller-owned. */
s32 func_0207d738(Cri0207ca2cWork *self)
{
    return self->unk_02c;
}

/** Stores the caller's word at +0x34 (0207d740: `str r1,[r0,#52]`). Callers
 * func_0207f9e8/func_0207fbd0 pass the result of func_0207d7f0; no storage
 * changes hands. */
void func_0207d740(Cri0207ca2cWork *self, s32 value)
{
    self->unk_034 = value;
}

/** Mirrors the caller's value into the player word at +0xa4 and forwards it to
 * func_0207a8d0, which reduces it to the work flag at +0xac (0207d748:
 * `str r1,[r0,#164]; ldr r0,[r0,#4]; bx ip`). Caller func_0207f60c passes the
 * provider from its own +4 slot; the provider and work area stay borrowed. */
void func_0207d748(Cri0207ca2cProvider *self, s32 value)
{
    self->unk_0a4 = value;
    func_0207a8d0(self->unk_004, value);
}

/** Installs the callback/context pair at +0x48/+0x4c (0207d75c:
 * `str r1,[r0,#72]; str r2,[r0,#76]`). Caller func_0207f9e8 passes
 * func_0207fa6c and its owning object; the pair stays borrowed. */
void func_0207d75c(Cri0207ca2cWork *self, void *callback, void *context)
{
    self->unk_048 = callback;
    self->unk_04c = context;
}

/** Stores the caller's word at +0x3c (0207d768: `str r1,[r0,#60]`), the
 * current-position word read by func_0207a6e4. The work area is borrowed. */
void func_0207d768(Cri0207ca2cWork *self, s32 value)
{
    self->unk_03c = value;
}

/** Stores the caller's word at +0x40 (0207d770: `str r1,[r0,#64]`), the stream
 * position read by func_0207a120. The work area is borrowed. */
void func_0207d770(Cri0207ca2cWork *self, s32 value)
{
    self->unk_040 = value;
}

/** Stores the caller's word at +0x44 (0207d778: `str r1,[r0,#68]`), the fourth
 * setup word written by func_0207a1ac. The work area is borrowed. */
void func_0207d778(Cri0207ca2cWork *self, s32 value)
{
    self->unk_044 = value;
}

/** Forwards the handle's +4 work area to func_0207a6ec, the signed-halfword
 * reader at work+0x98 (0207d780: `ldr r0,[r0,#4]; bx ip`). The provider and
 * the work area remain caller-owned. */
s32 func_0207d780(Cri0207ca2cHandle *self)
{
    return func_0207a6ec(self->unk_004);
}

/** Tail-forwards the handle's borrowed work area to func_0207a6f4, the word
 * reader at work+0x14 (0207d790: `ldr r0,[r0,#4]; bx ip`). */
u32 func_0207d790(Cri0207ca2cHandle *self)
{
    return func_0207a6f4(self->unk_004);
}

/** Tail-forwards the handle's borrowed work area to func_0207a6fc, the
 * signed-byte channel/format reader at work+0x0e (0207d7a0:
 * `ldr r0,[r0,#4]; bx ip`). */
s32 func_0207d7a0(Cri0207ca2cHandle *self)
{
    return func_0207a6fc(self->unk_004);
}

/** Tail-forwards the handle's borrowed work area to func_0207a728 (0207d7b0:
 * `ldr r0,[r0,#4]; bx ip`). That entry point returns the constant 16 and
 * reads no field, but the thunk still loads and passes the work pointer, so
 * the declared parameter records the register contract rather than a read. */
s32 func_0207d7b0(Cri0207ca2cHandle *self)
{
    return func_0207a728(self->unk_004);
}

/** Tail-forwards the handle's borrowed work area to func_0207a730, the word
 * reader at work+0x10 (0207d7c0: `ldr r0,[r0,#4]; bx ip`). */
u32 func_0207d7c0(Cri0207ca2cHandle *self)
{
    return func_0207a730(self->unk_004);
}

/** Tail-forwards the handle's borrowed work area to func_0207a738, the word
 * reader at work+0x18 (0207d7d0: `ldr r0,[r0,#4]; bx ip`). */
u32 func_0207d7d0(Cri0207ca2cHandle *self)
{
    return func_0207a738(self->unk_004);
}
