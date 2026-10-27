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
    u8 unk_026[0x16];
    u32 unk_03c;    /* word returned by 0207a6e4 */
    u8 unk_040[0x58];
    s16 unk_098;    /* signed halfword returned by 0207a6ec */
} Cri02079ea0Work;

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
