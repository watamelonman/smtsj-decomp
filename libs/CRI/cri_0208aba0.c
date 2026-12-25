#include "libs/CRI/cri_0208aba0.h"

/* CRI/ADX provider unit 0208aba0. The four-byte entries are the lock/unlock
 * brackets used by every neighbouring CRI wrapper; the accessors expose fields
 * of the process-wide state and of the provider entry. No string or public CRI
 * source names these tiny entry points, so the linker-visible names stay the
 * neutral func_ symbols. */

/** Lock bracket: the original is exactly `bx lr`, so it has no state effect in
 * this build. Every provider wrapper calls it before touching the entry. */
void func_0208ae78(void)
{
}

/** Unlock counterpart of func_0208ae78; also only `bx lr` in the original. */
void func_0208ae7c(void)
{
}

/** Returns the voice work-area pointer at offset 0x10 of the process-wide CRI
 * state. Evidence: func_0208ae44 loads data_02148da8, calls this entry and
 * passes the result to func_0208d2fc, while func_0208af40 tests the same field
 * and forwards it to func_0208d2d8/func_0208d244. The original is
 * `ldr r0,[r0,#0x10]; bx lr`. */
void *func_0208b418(Cri0208aba0State *state)
{
    return state->unk_010;
}

/** Returns the provider state flag at offset 0x58 (`ldr r0,[r0,#0x58]`).
 * func_0208b4fc sets it to 1 after setup and func_0208b868 clears it, so the
 * word is the entry's ready flag rather than a count. */
s32 func_0208b8ec(Cri0208aba0Entry *entry)
{
    return entry->unk_058;
}

/** Returns the signed state byte at offset 0x94 (`ldrsb r0,[r0,#0x94]`). The
 * caller func_0208d330 compares it with the literal 2. */
s8 func_0208bac0(Cri0208aba0Entry *entry)
{
    return entry->unk_094;
}

/** Stores the caller's word at offset 0xb0 (`str r1,[r0,#0xb0]`). The wrapper
 * func_0208ac88 forwards an integer converted from a float, so the field is a
 * plain signed word. */
void func_0208bb38(Cri0208aba0Entry *entry, s32 value)
{
    entry->unk_0b0 = value;
}

/** Stores the caller's word at offset 0xb4 (`str r1,[r0,#0xb4]`). Wrapper
 * func_0208acb8 supplies the same float-derived integer form as the preceding
 * setter. */
void func_0208bb40(Cri0208aba0Entry *entry, s32 value)
{
    entry->unk_0b4 = value;
}

/** Stores the caller's word at offset 0xb8 (`str r1,[r0,#0xb8]`). Wrapper
 * func_0208ace8 supplies the third float-derived integer of the block. */
void func_0208bb48(Cri0208aba0Entry *entry, s32 value)
{
    entry->unk_0b8 = value;
}
