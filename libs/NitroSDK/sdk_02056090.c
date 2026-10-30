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
extern u32 *func_0205bff4(void *queue, u32 value);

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

/* Deliberately empty hook: the original consists solely of a return.
 * Bits and display index are accepted by the observed callers. */
void func_02056420(u32 bits, s32 index)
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

/* Returns the provider lookup for a value in the selected work queue; evidence: the original calls
 * 0x02056110 then passes its +8 address to 0x0205bff4. */
u32 *func_02056c90(s32 index, u32 value)
{
    return func_0205bff4(func_02056110(index)->queue, value);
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

/* Returns the original division result when work +0x2020 is nonzero, or
 * the numerator otherwise; evidence: original r0 return path and relocation.
 * Both inputs remain borrowed. */
u32 func_020569c0(const u32 *work, const u32 *input)
{
    u32 denominator = work[0x2020 / 4];
    u32 numerator = *input;
    if (denominator != 0) {
        return _u32_div_f(numerator, denominator);
    }
    return numerator;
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

/* Computes the byte extent for formats 3, 4 and 7; evidence: original
 * format comparisons and unsigned shifts. Other formats have zero extent. */
u32 func_020563dc(u32 format, u32 width, u32 height)
{
    switch (format) {
    case 3: return (width * height) >> 1;
    case 4: return width * height;
    case 7: return (width * height) << 1;
    default: return 0;
    }
}

/* Toggles bit 12 through the five-bit DISPCNT field; evidence: original
 * addresses 04000000/04001000 and mask 1f00. Zero selects main display. */
void func_02056128(s32 display, s32 enabled)
{
    u32 bits;
    if (display == 0) {
        bits = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
    } else {
        bits = (*(volatile u32 *)0x04001000 & 0x1f00) >> 8;
    }
    if (enabled) bits |= 0x10;
    else bits &= ~0x10;
    if (display == 0) {
        volatile u32 *reg = (volatile u32 *)0x04000000;
        *reg = (*reg & ~0x1f00) | (bits << 8);
    } else {
        volatile u32 *reg = (volatile u32 *)0x04001000;
        *reg = (*reg & ~0x1f00) | (bits << 8);
    }
}

extern u32 data_02143b90[];

/* Clears both work prefixes and the display flag, then invalidates the
 * shared +10 word; evidence: original two-iteration loop and stores. */
void func_0205657c(void)
{
    s32 i;
    for (i = 0; i < 2; i++) {
        Unk056090Work *work = func_02056110(i);
        work->state = 0;
        work->value = 0;
        func_02056128(0, 0);
    }
    data_02143b90[4] = -1;
}

/* Resets each active record's selected buffer; evidence: signed selector
 * +3a32, base +2e28 and stride 604. Storage remains provider-owned. */
void func_02056688(void)
{
    s32 i;
    for (i = 0; i < 2; i++) {
        Unk056090Work *work = func_02056110(i);
        if (work->state != 0) {
            func_0205665c((Unk056090Buffer *)((u8 *)work + 0x2e28 +
                *(s8 *)((u8 *)work + 0x3a32) * 0x604));
        }
    }
}

extern void func_02006c94(const void *source, u32 size);
extern void func_02004810(const void *source, u32 offset, u32 size);
extern void func_02004864(const void *source, u32 offset, u32 size);
extern void func_020059d8(u32 mask);
extern void func_020059a8(u32 mask);
extern s32 func_0205677c(void *buffer, const void *input, s32 value, const s32 *matrix);

/* Flushes and uploads eight-byte entries through the selected display
 * provider; evidence: original calls 02006c94, 02004810 and 02004864.
 * Source storage is borrowed for the synchronous operation. */
void func_02056c04(s32 index, u32 offset, const void *source, u32 count)
{
    func_02056110(index);
    count <<= 3;
    func_02006c94(source, count);
    if (index == 0) func_02004810(source, offset << 3, count);
    else func_02004864(source, offset << 3, count);
}

/* Submits to the opposite buffer of active work; evidence: signed selector
 * +3a30, base +2e28, stride 604 and the 0205677c relocation. */
void func_02056900(s32 index, const void *input, u32 value, const s32 *mode)
{
    Unk056090Work *work = func_02056110(index);
    if (work->state == 0) return;
    func_0205677c((u8 *)work + 0x2e28 +
        (1 - *(s8 *)((u8 *)work + 0x3a30)) * 0x604, input, value, mode);
}

/* Filters eight-byte attributes before submission; evidence: original masks
 * 300/30000000 and excluded value 200. The input array remains borrowed. */
void func_02056954(s32 index, const Unk056090Attributes *entries, u32 count, const s32 *mode)
{
    u32 i = 0;
    const Unk056090Attributes *entry;
    if (count == 0) return;
    entry = entries;
    do {
        u32 word = entries[i].attribute0;
        u32 flags = word & 0x300;
        if (flags != 0x100 && flags != 0x300) flags |= word & 0x30000000;
        if (flags != 0x200) func_02056900(index, entry, -1, mode);
        i++;
        entry++;
    } while (i < count);
}

/* Flushes selected active buffers while the provider mask is held, then
 * records their selector; evidence: calls and offsets +3a32/+3a31. */
void func_020566d4(void)
{
    s32 i;
    func_020059d8(1);
    for (i = 0; i < 2; i++) {
        Unk056090Work *work = func_02056110(i);
        if (work->state != 0) {
            func_02006c94((u8 *)work + 0x2e28 +
                *(s8 *)((u8 *)work + 0x3a32) * 0x604, 0x604);
            *((u8 *)work + 0x3a31) = *(s8 *)((u8 *)work + 0x3a32);
        }
    }
    func_020059a8(1);
}

/* Maps display configuration to a queue extent; evidence: original constant
 * switch tables. Unknown configurations return zero. */
u32 func_0205618c(u32 configuration, s32 mode)
{
    if (mode) {
        switch (configuration) {
        case 0: return 0;
        case 0x20: return 0;
        case 0x40: return 128;
        case 0x400040: return 256;
        }
    } else {
        switch (configuration) {
        case 0x10: return 32;
        case 0x100010: return 64;
        case 0x200010: return 128;
        case 0x300010: return 256;
        case 0: return 0;
        }
    }
    return 0;
}

/* Translates provider configuration flags for state one; evidence: original
 * unsigned switch and DISPCNT-shaped constants. Unsupported flags yield zero. */
u32 func_02056274(u32 flags)
{
    switch (flags) {
    case 0x20: case 0x40: case 0x60: case 0x100: return 0x10;
    case 0x10: return 0x100010;
    case 1: case 2: case 8: case 0x30: case 0x50: case 0x70: return 0x200010;
    case 3: return 0x300010;
    default: return 0;
    }
}

/* Translates provider configuration flags for other active states; evidence:
 * original switch constants. Unsupported flags yield zero. */
u32 func_0205633c(u32 flags)
{
    switch (flags) {
    case 1: case 2: case 8: case 0x20: case 0x30: case 0x40:
    case 0x50: case 0x60: case 0x70: case 0x100: return 0x40;
    case 3: return 0x400040;
    default: return 0;
    }
}

/* Publishes the pending buffer and uploads 128 entries for each active work
 * record; evidence: selectors +3a30..32 and original 02056c04 call. */
void func_020565c4(void)
{
    s32 i;
    for (i = 0; i < 2; i++) {
        Unk056090Work *work = func_02056110(i);
        if (work->state != 0) {
            *((u8 *)work + 0x3a30) = *(s8 *)((u8 *)work + 0x3a31);
            *((u8 *)work + 0x3a32) = 1 - *(s8 *)((u8 *)work + 0x3a31);
            func_02056c04(i, 0, (u8 *)work + 0x2e28 +
                *(s8 *)((u8 *)work + 0x3a30) * 0x604, 128);
            if (work->value != 0) func_02056420(0x60, i);
        }
    }
}

/* Builds caller-owned attribute words from active work and positioned fields;
 * evidence: original state branch and shifts 10, 13 and 12. The repeated
 * affine cases preserve the original instruction-level branch structure. */
void func_02056a94(Unk056090Attributes *output, s32 index, u32 bits,
                  u32 tile, u32 color, u32 palette, s32 affine)
{
    Unk056090Work *work = func_02056110(index);
    u32 mode;
    if (work->state == 0) return;
    mode = work->state == 1 ? 0 : 3;
    if ((affine ? 0x300 : 0) == 0x100 || (affine ? 0x300 : 0) == 0x300) {
        if (mode == 3) output->attribute0 = (affine ? 0x300 : 0) | (bits | (mode << 10));
        else output->attribute0 = (affine ? 0x300 : 0) | (bits | ((mode << 10) | (color << 13)));
    } else {
        if (mode == 3) output->attribute0 = (affine ? 0x300 : 0) | (bits | (mode << 10));
        else output->attribute0 = (affine ? 0x300 : 0) | (bits | ((mode << 10) | (color << 13)));
    }
    output->attribute1 = tile | (palette << 12);
}

/* Resolves the queue entry and derives tile/format arguments for the attribute
 * builder; evidence: provider calls and format bits 22..25 of entry word one. */
void func_020569e4(Unk056090Attributes *output, s32 index, u32 bits,
                  u32 key, u32 palette, s32 affine)
{
    Unk056090Work *work = func_02056110(index);
    u32 *entry;
    u32 color;
    if (work->state == 0) return;
    entry = func_02056c90(index, key);
    if (entry == 0) return;
    if (work->state == 1) {
        if (((entry[1] << 6) >> 28) == 3) color = 0;
        else color = 1;
    } else color = 0;
    func_02056a94(output, index, bits, func_020569c0((u32 *)work, entry), color, palette, affine);
}
