/* Partial CRI work-area view for the translation unit that spans
 * 0x0207ca2c..0x0207d7e0. These eight entry points only touch the fields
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
} Cri0207ca2cWork;

/** Player handle prefix; only the borrowed work-area pointer at +4 is observed
 * by func_0207d780 (target `ldr r0,[r0,#4]`). */
typedef struct Cri0207ca2cHandle {
    u32 unk_000;
    void *unk_004;
} Cri0207ca2cHandle;

/* Returns the signed halfword at work+0x98; defined in cri_02079ea0.c. */
extern s32 func_0207a6ec(void *work);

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
