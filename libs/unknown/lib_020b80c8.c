/* Growth-curve helpers reconstructed from the delinked ARM code at
 * 0x020b80c8..0x020b8660. They read the game's level tables through the
 * NitroSDK archive accessors func_020445d0/func_0204fde0/func_0204fe18.
 * See docs/functions/libs-unknown-lib-020b80c8.md for the evidence. */
#include "libs/unknown/lib_020b80c8.h"

/* Archive/resource accessors owned by the neighbouring NitroSDK unit
 * (libs/NitroSDK/sdk_0204fce8.c). func_020445d0 returns the resource handle
 * for (resource id, sub-index); func_0204fde0 returns its data base;
 * func_0204fe18 returns its entry count. */
extern void *func_020445d0(u32 resource, u32 index);
extern void *func_0204fde0(void *resource);
extern u32 func_0204fe18(void *resource);

/* Loads one per-curve growth record into a caller-owned stack buffer and
 * returns it; only the byte at +3 (the curve's base level) is read here.
 * Evidence: the func_02011810 load at 020a1428+0x58 and the ldrb at
 * 020b80f8+0x3c. */
extern u8 *func_020a1428(u16 curve);

/* Base experience required for `level` on the default curve, read from the
 * 32-bit table in resource 4/1. Levels at or above 99 are the cap and have no
 * entry, so they return 0. Evidence: the `cmp #99; movge #0` guard and the
 * `ldr [table + (level - 1) * 4]` at 020b80c8. */
u32 func_020b80c8(s32 level)
{
    u32 *table;

    if (level >= 99) {
        return 0;
    }
    table = func_0204fde0(func_020445d0(4, 1));
    return table[level - 1];
}

/* Experience still needed for the next level of `curve` starting at `level`.
 * The curve record's +3 byte is the curve's base level; the 16-bit table in
 * resource 4/2 is indexed from one and clamped to 10, with 100 as the
 * fallback when the curve has no remaining level. Evidence: the ldrb/add/sub
 * at 020b80f8+0x3c..0x44, the `<= 0` and `> 10` clamps, and the ldrh at
 * 020b80f8+0x74. */
u32 func_020b80f8(u16 curve, s32 level)
{
    s32 index = level + 1 - func_020a1428(curve)[3];

    if (index <= 0) {
        return 100;
    }
    if (index > 10) {
        index = 10;
    }
    return ((u16 *)func_0204fde0(func_020445d0(4, 2)))[index - 1];
}

/* Tail-call thunk: func_020b8154(curve, level, level). The default curve has
 * no separate target level, so the current level is passed twice. Evidence:
 * the `mov r2, r1` before the `bx` to func_020b8154 at 020b8144. */
u32 func_020b8144(u16 curve, s32 level)
{
    return func_020b8154(curve, level, level);
}

/* Total experience from `level` to `target_level` on `curve`, expressed as
 * base(level) * next(target_level) / 100. Levels at or above 99 have no
 * requirement. Evidence: the #99 guard, the two table calls, the 0x51eb851f
 * reciprocal and the `>> 5` division by 100 at 020b8154. */
u32 func_020b8154(u16 curve, s32 level, s32 target_level)
{
    u32 base;

    if (level >= 99) {
        return 0;
    }
    base = func_020b80c8(level);
    return base * func_020b80f8(curve, target_level) / 100;
}

/* Consume experience from *remaining for consecutive levels starting at
 * `start`, stopping at the first level that costs more than is left or at the
 * level cap (99). Returns how many levels were paid for. Evidence: the
 * `== 99` exit, the unsigned `cost > *remaining` test and the loop increment
 * at 020b819c. */
s32 func_020b819c(s32 start, u32 *remaining)
{
    s32 level = start;

    for (;;) {
        u32 cost;

        if (level == 99) {
            break;
        }
        cost = func_020b80c8(level);
        if (cost > *remaining) {
            break;
        }
        *remaining -= cost;
        level++;
    }
    return level - start;
}

/* Same level walk as func_020b819c, but each level costs
 * base(level) * next(start) / 100, i.e. the progress towards the next level
 * of the curve at the starting level. Evidence: the func_020b80f8 call before
 * the loop and the multiply/reciprocal/`>> 5` inside it at 020b81e0. */
s32 func_020b81e0(u16 curve, s32 start, u32 *remaining)
{
    s32 level = start;
    u32 factor = func_020b80f8(curve, start);
    u32 base;
    u32 cost;

    for (;;) {
        if (level == 99) {
            break;
        }
        base = func_020b80c8(level);
        cost = base * factor / 100;
        if (cost > *remaining) {
            break;
        }
        *remaining -= cost;
        level++;
    }
    return level - start;
}

/* Halfword from resource 4/3 at the level offset `index`, clamped to
 * [0, count - 1]. Evidence: the `+ 10` offset, the signed negative clamp, the
 * unsigned count comparison and the repeated func_0204fe18 call at
 * 020b8240. */
u32 func_020b8240(s32 index, s32 level)
{
    void *resource = func_020445d0(4, 3);
    s32 offset = index - level + 10;

    if (offset < 0) {
        offset = 0;
    }
    if ((u32)offset >= func_0204fe18(resource)) {
        offset = func_0204fe18(resource) - 1;
    }
    return ((u16 *)func_0204fde0(resource))[offset];
}

/* Record for `index` from the 14-byte-entry table in resource 4/0, falling
 * back to entry 0 when `index` is out of range. Evidence: the 14-byte `mla`
 * at 020b8628+0x30 and the unsigned count test that clears the index. */
u8 *func_020b8628(u32 index)
{
    void *resource = func_020445d0(4, 0);

    if (index >= func_0204fe18(resource)) {
        index = 0;
    }
    return (u8 *)func_0204fde0(resource) + index * 14;
}
