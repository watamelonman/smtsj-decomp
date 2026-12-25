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

/* Dispatch-table entry loaded from 0x0200c1a0; returns 0 without reading any
 * argument. Evidence: `mov r0, #0; bx lr` at 0x0200b1c4. */
int func_0200b1c4(void)
{
    return 0;
}

/* Forwards the fourth argument as the copy size and returns 0. The first,
 * second and third arguments stay in r1, r2 and r3: the delinked body is
 * `mov r0, r2; mov r2, r3; bl func_02008904`, so this routine maps its third
 * argument to the copy source, its second to the destination and its fourth
 * to the size. Evidence: 0x0200b260 plus the func_02008904 prototype. */
int func_0200b260(void *a, void *destination, const void *source, u32 size)
{
    func_02008904(source, destination, size);
    return 0;
}

/* Reads from the work area with the blocking flag set. Evidence: the
 * delinked body is `ldr ip, [pc]; mov r3, #1; bx ip` with the literal
 * func_0200bbf4, so the first three arguments are forwarded unchanged. */
int func_0200bef4(void *work, void *destination, u32 size)
{
    return func_0200bbf4(work, destination, size, 1);
}

/* Reads from the work area with the blocking flag cleared. Evidence: the
 * delinked body is `ldr ip, [pc]; mov r3, #0; bx ip` with the literal
 * func_0200bbf4. */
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
