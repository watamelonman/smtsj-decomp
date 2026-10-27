#include "types.h"

/* Provider-owned work records have a queue at +8 and a 0x3a34-byte stride. */
typedef struct {
    u32 unknown00[2];
    u8 queue[0x3a2c];
} Unk056090Work;

/* Borrowed attribute prefix; the second attribute begins at byte four. */
typedef struct {
    u32 attribute0;
    u16 attribute1;
} Unk056090Attributes;

extern Unk056090Work data_02160f60[];
extern void func_0205bff4(void *queue, u32 value);

/* Updates sub-display bits 5..6; evidence: the original accesses DISPCNT at
 * 0x04001000. The caller supplies the already-positioned bits. */
void func_02056090(u32 bits)
{
    volatile u32 *display = (volatile u32 *)0x04001000;
    *display = (*display & ~0x60) | bits;
}

/* Updates main-display bits 5..6 and clears bit 22; evidence: the original
 * DISPCNT address and mask. The caller supplies positioned bits. */
void func_020560ac(u32 bits)
{
    volatile u32 *display = (volatile u32 *)0x04000000;
    *display = (*display & 0xffbfff9f) | bits;
}

/* Returns a borrowed indexed record; evidence: original base 0x02160f60
 * and multiply-add stride 0x3a34. Index validity is the caller's contract. */
Unk056090Work *func_02056110(s32 index)
{
    return &data_02160f60[index];
}

/* Deliberately empty hook: the original consists solely of a return. */
void func_02056420(void)
{
}

/* Replaces attribute1 bits 10..11; evidence: original halfword access at +4.
 * The caller supplies an unshifted two-bit value. */
void func_02056bbc(Unk056090Attributes *attributes, u32 value)
{
    attributes->attribute1 = (attributes->attribute1 & ~0xc00) | (value << 10);
}

/* Selects attribute0 bit 10 while clearing bit 11; evidence: the original
 * conditional masks at +0. Any nonzero argument enables bit 10. */
void func_02056bd0(Unk056090Attributes *attributes, s32 enabled)
{
    if (enabled) {
        attributes->attribute0 = (attributes->attribute0 & ~0xc00) | 0x400;
    } else {
        attributes->attribute0 &= ~0xc00;
    }
}

/* Clears the original mask's attribute0 fields; evidence: word access at +0
 * and literal 0xc1fffcff. Storage remains caller-owned. */
void func_02056bec(Unk056090Attributes *attributes)
{
    attributes->attribute0 &= 0xc1fffcff;
}

/* Forwards a value to the selected work queue; evidence: the original calls
 * 0x02056110 then passes its +8 address to 0x0205bff4. */
void func_02056c90(s32 index, u32 value)
{
    func_0205bff4(func_02056110(index)->queue, value);
}
