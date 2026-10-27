/* Partial CRI codec work-area view. The offsets come from the original ARM
 * loads and stores in this translation unit (0x02079ea0..0x0207a8d0); the
 * remaining bytes stay opaque until another function establishes them. */
#include "types.h"

typedef struct Cri02079ea0Work {
    u8 unk_000[0x0d];
    s8 unk_00d;     /* signed byte returned by 0207a720 */
    u8 unk_00e[2];
    u32 unk_010;    /* word returned by 0207a730 */
    u32 unk_014;    /* word returned by 0207a6f4 */
    u32 unk_018;    /* word returned by 0207a738 */
    u8 unk_01c[8];
    s16 unk_024;    /* signed halfword returned by 0207a740 */
    u8 unk_026[2];
    s32 unk_028;    /* word returned by 0207a748 */
    u32 unk_02c;
    s32 unk_030;    /* word returned by 0207a760 */
    s32 unk_034;    /* word returned by 0207a768 */
    u8 unk_038[4];
    u32 unk_03c;    /* word returned by 0207a6e4 */
    u8 unk_040[0x38];
    void (*unk_078)(void *, s32 *, s32 *, s32 *); /* installed by 0207a6d8 */
    void *unk_07c;  /* context stored alongside unk_078 by 0207a6d8 */
    u8 unk_080[0x18];
    s16 unk_098;    /* signed halfword returned by 0207a6ec */
    u8 unk_09a[0x2a];
    s32 unk_0c4;    /* word returned by 0207a770 */
    u8 unk_0c8[0x10];
    s16 unk_0d8;    /* signed halfword returned by 0207a778 */
    s16 unk_0da[11]; /* 0207a780 index array; extent from the 0xf0-byte record
                      * stride in 0207a1ac (0xda..0xf0) */
} Cri02079ea0Work;

/* Header of the module-wide registration block at data_02172534. Only the
 * final word is observed here: 0207a0bc stores it and the neighbouring
 * 0207a0cc reads it back. */
typedef struct Cri02079ea0Global {
    u8 unk_000[0x18];
    void *unk_018;
} Cri02079ea0Global;

extern Cri02079ea0Global data_02172534;

/** Stores value as the registration-block word at offset 0x18 (0207a0bc:
 * `ldr r1,=data_02172534; str r0,[r1,#24]; bx lr`). The cleanup path at
 * 0207a0dc passes zero to clear it; the block stays module-owned and the
 * function does not take ownership of value. */
void func_0207a0bc(void *value)
{
    data_02172534.unk_018 = value;
}

/** Installs the callback/context pair at offsets 0x78 and 0x7c (0207a6d8:
 * `str r1,[r0,#120]; str r2,[r0,#124]; bx lr`). The neighbouring setup
 * routine fills the same pair with its own handlers, and the caller
 * func_0207c868 passes a callback plus a record pointer as the context. The
 * work area is caller-owned; this only borrows it for the stores. */
void func_0207a6d8(Cri02079ea0Work *self,
                   void (*callback)(void *, s32 *, s32 *, s32 *),
                   void *context)
{
    self->unk_078 = callback;
    self->unk_07c = context;
}

/** Returns the word at offset 0x3c (0207a6e4: `ldr r0,[r0,#60]`). The work
 * area is borrowed; ownership stays with the caller. */
u32 func_0207a6e4(Cri02079ea0Work *self)
{
    return self->unk_03c;
}

/** Returns the signed halfword at offset 0x98 (0207a6ec: `ldrsh
 * r0,[r0,#152]`). The work area remains caller-owned. */
s32 func_0207a6ec(Cri02079ea0Work *self)
{
    return self->unk_098;
}

/** Returns the word at offset 0x14 (0207a6f4: `ldr r0,[r0,#20]`). The work
 * area is borrowed and no storage changes hands. */
u32 func_0207a6f4(Cri02079ea0Work *self)
{
    return self->unk_014;
}

/** Returns the signed byte at offset 0x0d (0207a720: `ldrsb r0,[r0,#13]`),
 * which is the first of the three format bytes following the state word. */
s32 func_0207a720(Cri02079ea0Work *self)
{
    return self->unk_00d;
}

/** Returns the constant 16 (0207a728: `mov r0,#16; bx lr`). No work area is
 * read; the original exposes the value as a plain entry point. */
s32 func_0207a728(void)
{
    return 16;
}

/** Returns the word at offset 0x10 (0207a730: `ldr r0,[r0,#16]`). The work
 * area is borrowed and remains caller-owned. */
u32 func_0207a730(Cri02079ea0Work *self)
{
    return self->unk_010;
}

/** Returns the word at offset 0x18 (0207a738: `ldr r0,[r0,#24]`). The work
 * area is borrowed and remains caller-owned. */
u32 func_0207a738(Cri02079ea0Work *self)
{
    return self->unk_018;
}

/** Returns the signed halfword at offset 0x24 (0207a740: `ldrsh
 * r0,[r0,#36]`). The work area remains caller-owned. */
s32 func_0207a740(Cri02079ea0Work *self)
{
    return self->unk_024;
}

/** Returns the word at offset 0x28 (0207a748: `ldr r0,[r0,#40]`). Caller
 * func_0207d7f0 forwards a borrowed provider pointer and treats the result as
 * a signed query value. No storage changes hands. */
s32 func_0207a748(Cri02079ea0Work *self)
{
    return self->unk_028;
}

/** Returns the word at offset 0x30 (0207a760: `ldr r0,[r0,#48]`). Caller
 * func_0207d81c forwards a borrowed provider pointer and treats the result as
 * a signed query value. No storage changes hands. */
s32 func_0207a760(Cri02079ea0Work *self)
{
    return self->unk_030;
}

/** Returns the word at offset 0x34 (0207a768: `ldr r0,[r0,#52]`). Caller
 * func_0207d82c forwards a borrowed provider pointer and treats the result as
 * a signed query value. No storage changes hands. */
s32 func_0207a768(Cri02079ea0Work *self)
{
    return self->unk_034;
}

/** Returns the signed word at offset 0xc4 (0207a770: `ldr r0,[r0,#196]`).
 * Caller func_0207d83c tests the result for a positive value before querying
 * the following accessors. The work area remains caller-owned. */
s32 func_0207a770(Cri02079ea0Work *self)
{
    return self->unk_0c4;
}

/** Returns the signed halfword at offset 0xd8 (0207a778: `ldrsh
 * r0,[r0,#216]`). Caller func_0207d83c uses it only after 0207a770 reports a
 * positive value. The work area remains caller-owned. */
s32 func_0207a778(Cri02079ea0Work *self)
{
    return self->unk_0d8;
}

/** Returns the signed halfword at offset 0xda plus two bytes per index
 * (0207a780: `add r0,r0,r1,lsl #1; ldrsh r0,[r0,#218]`). Caller func_0207d884
 * forwards a caller-supplied index under the same guard as 0207a778. The
 * array extent is given by the 0xf0-byte record stride in 0207a1ac, so valid
 * indices are 0..10; the function performs no bounds check. */
s32 func_0207a780(Cri02079ea0Work *self, s32 index)
{
    return self->unk_0da[index];
}

