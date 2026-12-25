#include "libs/CRI/cri_0208aba0.h"

/* CRI/ADX provider unit 0208aba0. The four-byte entries are the lock/unlock
 * brackets used by every neighbouring CRI wrapper; the accessors expose fields
 * of the process-wide state and of the provider entry. No string or public CRI
 * source names these tiny entry points, so the linker-visible names stay the
 * neutral func_ symbols. */

/* Provider entry points of the same delinked unit that the thunks below tail
 * call; they are still supplied by the delink until their own cards land. */
extern void func_0208b8f4(Cri0208aba0Entry *entry, Cri0208aba0Argument *argument);
extern void func_0208b944(Cri0208aba0Entry *entry);
extern void func_0208b9ac(Cri0208aba0Entry *entry, Cri0208aba0Argument *argument);
extern s32 func_0208ba58(Cri0208aba0Entry *entry);
extern void func_0208bac8(Cri0208aba0Entry *entry, Cri0208aba0Argument *argument);
extern void func_0208bb60(Cri0208aba0Entry *entry);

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

/** Stores the caller's word at offset 0xbc (`str r1,[r0,#0xbc]`). No caller in
 * the ROM's ARM9 .text reaches this entry directly, so it is the fourth word of
 * the same provider field block as func_0208bb38..func_0208bb48. */
void func_0208bb50(Cri0208aba0Entry *entry, s32 value)
{
    entry->unk_0bc = value;
}

/** Stores the caller's word at offset 0xc0 (`str r1,[r0,#0xc0]`). Like
 * func_0208bb50 it has no direct call site in ARM9 .text and closes the setter
 * block. */
void func_0208bb58(Cri0208aba0Entry *entry, s32 value)
{
    entry->unk_0c0 = value;
}

/** Stores only the low byte of the caller's flag at offset 0xac
 * (`strb r1,[r0,#0xac]`). The three call sites in this unit load the constant 1
 * (0208c270/0208c3ac) or 0 (0208c6b4) into r1 first, so the field is a byte
 * flag; the parameter stays a full word because the callers pass a plain
 * integer register. */
void func_0208c41c(Cri0208aba0Entry *entry, s32 flag)
{
    entry->unk_0ac = (u8)flag;
}

/** Returns the signed status byte at offset 0 of the record (`ldrsb r0,[r0]`).
 * Callers 0208baa8, 0208c578, 0208c64c, 0208c77c, 0208c8f4, 0208d44c and
 * 0208d4d8 compare the result against 0, 1 or 2 (0208c8f4 tests it with
 * `movs`), and 0208c8e0 clears the same byte with a byte store. */
s8 func_0208c828(Cri0208aba0Record *record)
{
    return record->unk_000;
}

/** Returns the word at offset 0x1c of the record (`ldr r0,[r0,#0x1c]`). The
 * callers at 0208c6f0/0208d560 use it as a length: it is multiplied by a count
 * and added to a base offset, so it is a plain signed word. */
s32 func_0208c830(Cri0208aba0Record *record)
{
    return record->unk_01c;
}

/** Interworking tail call into func_0208b8f4 with both incoming registers
 * unchanged (`ldr ip,[pc,#0x0]; bx ip`, literal 0208b8f4). Wrapper func_0208aba0
 * brackets it with func_0208ae78/func_0208ae7c. */
void func_0208abc4(Cri0208aba0Entry *entry, Cri0208aba0Argument *argument)
{
    func_0208b8f4(entry, argument);
}

/** Interworking tail call into func_0208b944 with the entry unchanged
 * (`ldr ip,[pc,#0x0]; bx ip`, literal 0208b944). Wrapper func_0208abd0 is the
 * only caller and passes just the entry. */
void func_0208abec(Cri0208aba0Entry *entry)
{
    func_0208b944(entry);
}

/** Interworking tail call into func_0208b9ac with both incoming registers
 * unchanged (`ldr ip,[pc,#0x0]; bx ip`, literal 0208b9ac). Wrapper func_0208abf8
 * supplies the entry and the argument block. */
void func_0208ac1c(Cri0208aba0Entry *entry, Cri0208aba0Argument *argument)
{
    func_0208b9ac(entry, argument);
}

/** Interworking tail call into func_0208ba58 with the entry unchanged
 * (`ldr ip,[pc,#0x0]; bx ip`, literal 0208ba58). Wrapper func_0208ac28 forwards
 * the result, so this thunk keeps the provider status query's return value. */
s32 func_0208ac4c(Cri0208aba0Entry *entry)
{
    return func_0208ba58(entry);
}

/** Interworking tail call into func_0208bac8 with both incoming registers
 * unchanged (`ldr ip,[pc,#0x0]; bx ip`, literal 0208bac8). Wrapper func_0208ac58
 * supplies the entry and the argument block. */
void func_0208ac7c(Cri0208aba0Entry *entry, Cri0208aba0Argument *argument)
{
    func_0208bac8(entry, argument);
}

/** Interworking tail call into setter func_0208bb38 with both incoming
 * registers unchanged (`ldr ip,[pc,#0x0]; bx ip`, literal 0208bb38). Wrapper
 * func_0208ac88 supplies the entry and the field value. */
void func_0208acac(Cri0208aba0Entry *entry, s32 value)
{
    func_0208bb38(entry, value);
}

/** Interworking tail call into setter func_0208bb40 with both incoming
 * registers unchanged (`ldr ip,[pc,#0x0]; bx ip`, literal 0208bb40). Wrapper
 * func_0208acb8 supplies the entry and the field value. */
void func_0208acdc(Cri0208aba0Entry *entry, s32 value)
{
    func_0208bb40(entry, value);
}

/** Interworking tail call into setter func_0208bb48 with both incoming
 * registers unchanged (`ldr ip,[pc,#0x0]; bx ip`, literal 0208bb48). Wrapper
 * func_0208ace8 supplies the entry and the field value. */
void func_0208ad0c(Cri0208aba0Entry *entry, s32 value)
{
    func_0208bb48(entry, value);
}

/** Interworking tail call into setter func_0208bb50 with both incoming
 * registers unchanged (`ldr ip,[pc,#0x0]; bx ip`, literal 0208bb50). Wrapper
 * func_0208ad18 supplies the entry and the field value. */
void func_0208ad3c(Cri0208aba0Entry *entry, s32 value)
{
    func_0208bb50(entry, value);
}

/** Interworking tail call into setter func_0208bb58 with both incoming
 * registers unchanged (`ldr ip,[pc,#0x0]; bx ip`, literal 0208bb58). Wrapper
 * func_0208ad48 supplies the entry and the field value. */
void func_0208ad6c(Cri0208aba0Entry *entry, s32 value)
{
    func_0208bb58(entry, value);
}

/** Interworking tail call into func_0208bb60 with the entry unchanged
 * (`ldr ip,[pc,#0x0]; bx ip`, literal 0208bb60). Wrapper func_0208ad78 passes
 * only the entry and returns void. */
void func_0208ad94(Cri0208aba0Entry *entry)
{
    func_0208bb60(entry);
}
