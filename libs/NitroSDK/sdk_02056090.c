#include "types.h"

/* Provider-owned work records have a queue at +8 and a 0x3a34-byte stride. */
typedef struct {
    u32 state;
    u32 value;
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

/* Updates sub DISPCNT bits selected by 0x00300010; evidence: the original
 * volatile register address and mask. Bits are already positioned by callers. */
void func_020560cc(u32 bits)
{
    volatile u32 *display = (volatile u32 *)0x04001000;
    *display = (*display & 0xffcfffef) | bits;
}

/* Updates main DISPCNT bits selected by 0x00300010; evidence: the original
 * volatile register address and mask. Bits are already positioned by callers. */
void func_020560f0(u32 bits)
{
    volatile u32 *display = (volatile u32 *)0x04000000;
    *display = (*display & 0xffcfffef) | bits;
}

/* Sets the selected work record's first two words; evidence: stores at +0/+4
 * after 02056110. Nonzero mode selects state two, zero selects state one.
 * Volatile accesses preserve the separate, ordered writes to provider work. */
void func_02056424(s32 index, s32 mode, u32 value)
{
    volatile Unk056090Work *work = func_02056110(index);
    work->state = mode ? 2 : 1;
    work->value = value;
}

/* Caller-owned 1024-byte buffer followed by two halfword counters; evidence:
 * 0205665c passes exactly 1024 bytes to the fill provider, then clears +400/+402. */
typedef struct {
    u8 bytes[1024];
    u16 count;
    u16 position;
} Unk056090Buffer;

extern void func_020086a0(u32 value, void *destination, u32 size);

/* Resets the borrowed buffer to 0xc0 and clears its trailing counters;
 * evidence: fill arguments and halfword stores in the original. */
void func_0205665c(Unk056090Buffer *buffer)
{
    func_020086a0(0xc0, buffer, 1024);
    buffer->count = 0;
    buffer->position = 0;
}

/* Resets two embedded buffers only for active work; evidence: the +0 guard
 * and calls with offsets 0x2e28/0x342c. The provider retains work ownership. */
void func_02056748(s32 index)
{
    Unk056090Work *work = func_02056110(index);
    if (work->state == 0) {
        return;
    }
    func_0205665c((Unk056090Buffer *)((u8 *)work + 0x2e28));
    func_0205665c((Unk056090Buffer *)((u8 *)work + 0x342c));
}

extern u32 _u32_div_f(u32 numerator, u32 denominator);

/* Calls the original arithmetic provider when work +0x2020 is nonzero;
 * evidence: its call relocation and word loads. Both inputs are borrowed. */
void func_020569c0(const u32 *work, const u32 *input)
{
    u32 denominator = work[0x2020 / 4];
    u32 numerator = *input;
    if (denominator != 0) {
        _u32_div_f(numerator, denominator);
    }
}

/* Replaces the low eight and bits 16..24 of word zero; evidence: mask
 * 0xfe00ff00 and original shifts. Coordinates wrap to eight/nine bits. */
void func_02056b94(Unk056090Attributes *attributes, u32 x, u32 y)
{
    attributes->attribute0 = (attributes->attribute0 & 0xfe00ff00) |
        (y & 0xff) | ((x << 23) >> 7);
}

extern void func_0205be68(void *queue, u32 arg1, u32 arg2, u32 arg3, u32 arg4);

/* Forwards four values to the selected work queue; evidence: 02056110 lookup,
 * +8 queue address and 0205be68 call. Queue storage stays provider-owned. */
void func_02056c54(s32 index, u32 arg1, u32 arg2, u32 arg3, u32 arg4)
{
    func_0205be68(func_02056110(index)->queue, arg1, arg2, arg3, arg4);
}
