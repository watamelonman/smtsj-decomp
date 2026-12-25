/*
 * NitroSDK file-transfer helpers.
 *
 * The symbols in this translation unit are still the neutral names from
 * config/arm9/symbols.txt. The behaviour below is reconstructed from the
 * delinked instructions and from the existing callers.
 */
#include "types.h"

/* Copy helper already used across the repository (memset-like for MSL and
 * referenced as the SDK copy routine by sdk_020585a8.c). Argument order is
 * the one used by include/game/unit_020a163c.h: source, destination, size. */
extern void func_02008904(const void *source, void *destination, u32 size);

/* Bit split of the +0x1c word: func_0200c1d8 tests bit 24 and returns the
 * low 24 bits. Evidence: the `lsr #24; tst #1` and `lsl #8; lsr #8` pair in
 * the delinked body. */
typedef struct Unk0200a528Flags {
    u32 low : 24;
    u32 flag : 8;
} Unk0200a528Flags;

/* Borrowed word view of the buffers handled by the small transfer wrappers.
 * Every member is addressed by offset only; the owners retain the storage.
 * Evidence: the +0x08/+0x1c/+0x20/+0x24/+0x28/+0x2c/+0x30/+0x34/+0x38 and
 * +0x54/+0x58 members observed in the delinked bodies below. */
typedef struct Unk0200a528Work {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    union {
        u32 field_1c;
        Unk0200a528Flags flags_1c;
    } u1c;
    u32 field_20;
    u32 field_24;
    u8 *data_28;
    u32 field_2c;
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u32 field_40;
    u32 field_44;
    u32 field_48;
    u32 field_4c;
    u32 field_50;
    u32 field_54;
    u32 field_58;
} Unk0200a528Work;

/* Same-unit providers still supplied by the delink. */
extern void func_0200b9dc(Unk0200a528Work *work, u32 mode);
extern void func_0200c070(u32 mode);
extern u32 func_02010534(void);
extern int func_0200b898(Unk0200a528Work *work, void *buffer, u32 size);

/* Guard word for the one-shot filesystem initializer at 0x02154218. */
extern u32 data_02154218;
/* Shared initializer state passed by func_0200c1b8 to func_0200b898. */
extern Unk0200a528Work data_02154234;

/* Block transfer over the caller's work area. It clamps the requested size to
 * the space between the +44 and +40 cursors, stores the destination at +48,
 * the requested size at +52 and the clamped size at +56, and returns the
 * transferred byte count (or -1 on failure). Evidence: the delinked body
 * 0x0200bbf4 and its use of the +40/+44/+48/+52/+56 members. */
extern int func_0200bbf4(void *work, void *destination, u32 size, int flag);

/* Walks the allocation free list rooted at data_02155d44 and merges the
 * released block back into its neighbours. Evidence: the delinked body at
 * 0x0200c664, and sdk_020519e8.c documents the same call chain. */
extern void func_0200c664(void *block);

/* Dispatch-table entry loaded from 0x0212af04 (relocation in
 * src/game/unit_02126178 at 0x02126178+0x4d8c); returns 0 without reading any
 * argument. Evidence: `mov r0, #0; bx lr` at 0x0200b1c4. */
int func_0200b1c4(void)
{
    return 0;
}

/* Forwards the third argument as the copy source, the second as the
 * destination and the fourth as the size, then returns 0; the incoming r0 is
 * ignored. The delinked body is `mov r0, r2; mov r2, r3; bl func_02008904`.
 * Evidence: 0x0200b260 plus the func_02008904 prototype. */
int func_0200b260(void *unused, void *destination, const void *source, u32 size)
{
    func_02008904(source, destination, size);
    return 0;
}

/* Forwards its arguments to func_0200bbf4 with the fourth argument set to 1.
 * The func_0200bbf4 body branches at 0x1720-0x1724 to skip func_0200bdec when
 * the flag is nonzero, so flag 1 is non-blocking: it returns at once without
 * waiting for completion.
 * Evidence: the delinked body is `ldr ip, [pc]; mov r3, #1; bx ip` with the
 * literal func_0200bbf4, so the first three arguments are forwarded unchanged. */
int func_0200bef4(void *work, void *destination, u32 size)
{
    return func_0200bbf4(work, destination, size, 1);
}

/* Forwards its arguments to func_0200bbf4 with the fourth argument set to 0.
 * With flag 0 func_0200bbf4 calls func_0200bdec and waits for the transfer to
 * complete. Evidence: the delinked body is `ldr ip, [pc]; mov r3, #0; bx ip`
 * with the literal func_0200bbf4. */
int func_0200bf04(void *work, void *destination, u32 size)
{
    return func_0200bbf4(work, destination, size, 0);
}

/* Dispatch-table entry loaded from 0x0200c1a8; returns 1. Evidence:
 * `mov r0, #1; bx lr` at 0x0200bfec. */
int func_0200bfec(void)
{
    return 1;
}

/* Dispatch-table entry loaded from 0x0200c1a4; returns 1. Evidence:
 * `mov r0, #1; bx lr` at 0x0200c060. */
int func_0200c060(void)
{
    return 1;
}

/* Dispatch-table entry loaded from 0x0200c1a0; returns 4. Evidence:
 * `mov r0, #4; bx lr` at 0x0200c068. */
int func_0200c068(void)
{
    return 4;
}

/* Releases a block through func_0200c664 and always reports success.
 * Evidence: the delinked body at 0x0200c754 calls func_0200c664 and returns 1,
 * and func_0200c7b8 branches on the result as a success flag. */
int func_0200c754(void *block)
{
    func_0200c664(block);
    return 1;
}

/* Resets four cursor words from the saved values at +0x30/+0x34/+0x38.
 * Evidence: the delinked body copies +0x30 to +0x24 and +0x2c, +0x34 to
 * +0x28 and +0x38 to +0x20, then returns 0. */
int func_0200b19c(Unk0200a528Work *work)
{
    work->field_24 = work->field_30;
    work->field_2c = work->field_30;
    work->data_28 = (u8 *)work->field_34;
    work->field_20 = work->field_38;
    return 0;
}

/* Copies size bytes from work->data_28 + offset into destination; the block
 * base comes from the caller's work area. Evidence: `ldr r0,[r0,#0x28];
 * add r0,r0,r2; mov r2,r3; bl func_02008904` at 0x0200b224. */
int func_0200b224(Unk0200a528Work *work, void *destination, u32 offset, u32 size)
{
    func_02008904(work->data_28 + offset, destination, size);
    return 0;
}

/* Copies size bytes from source into work->data_28 + offset; the reverse of
 * func_0200b224. Evidence: `ldr ip,[r0,#0x28]; mov r0,r1; add r1,ip,r2;
 * mov r2,r3; bl func_02008904` at 0x0200b240. */
int func_0200b240(Unk0200a528Work *work, const void *source, u32 offset, u32 size)
{
    func_02008904(source, work->data_28 + offset, size);
    return 0;
}

/* Stores two words at +0x54/+0x58, clearing the first when the second is zero
 * and clearing the second when the first is zero, so the pair is either both
 * nonzero or both zero. Evidence: the paired `cmp/moveq` sequence at
 * 0x0200b9bc. */
void func_0200b9bc(Unk0200a528Work *work, u32 first, u32 second)
{
    if (second == 0) {
        first = 0;
    } else if (first == 0) {
        second = 0;
    }
    work->field_54 = first;
    work->field_58 = second;
}

/* Runs the one-shot filesystem initializer once, guarded by data_02154218,
 * and forwards the mode to func_0200c070. Evidence: the `ldr`/`cmp`/`popne`
 * guard in the delinked body at 0x0200ba60 and its caller in sdk_02051378.c. */
void func_0200ba60(u32 mode)
{
    if (data_02154218) {
        return;
    }
    data_02154218 = 1;
    func_0200c070(mode);
}

/* Selects mode 5 when the card/provider query func_02010534 succeeds and mode
 * 0 otherwise, then hands the work area to func_0200b9dc. Evidence: the
 * `bl func_02010534; cmp; movne r1,#5; moveq r1,#0` sequence at
 * 0x0200bf80. */
void func_0200bf80(Unk0200a528Work *work)
{
    func_0200b9dc(work, func_02010534() ? 5 : 0);
}

/* Forwards the shared state and the caller's buffer/size to func_0200b898.
 * Evidence: the tail call at 0x0200c1b8 loads data_02154234 into r0 and moves
 * the original r0/r1 into r1/r2; sdk_02051378.c uses the return value as the
 * required buffer size. */
int func_0200c1b8(void *buffer, u32 size)
{
    return func_0200b898(&data_02154234, buffer, size);
}

/* Returns the low 24 bits of the flag word at +0x1c when its high byte has bit
 * 0 set, otherwise the word at +0x08. Evidence: the `lsr #24; tst #1` test and
 * the `lsl #8; lsr #8` masking at 0x0200c1d8. */
u32 func_0200c1d8(Unk0200a528Work *work)
{
    if (work->u1c.flags_1c.flag & 1) {
        return work->u1c.flags_1c.low;
    }
    return work->field_08;
}
