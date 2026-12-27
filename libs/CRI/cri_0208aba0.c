#include "libs/CRI/cri_0208aba0.h"
#include "libs/CRI/cri_0208d1fc.h"

/* CRI/ADX provider unit 0208aba0. The four-byte entries are the lock/unlock
 * brackets used by every neighbouring CRI wrapper; the accessors expose fields
 * of the process-wide state and of the provider entry. No string or public CRI
 * source names these tiny entry points, so the linker-visible names stay the
 * neutral func_ symbols. */

/* Provider entry points of the same delinked unit that the thunks below tail
 * call; they are still supplied by the delink until their own cards land. */
extern void func_0208b8f4(Cri0208aba0Entry *entry, const char *fileName);
extern void func_0208b944(Cri0208aba0Entry *entry);
extern s32 func_0208ba58(Cri0208aba0Entry *entry);
extern void func_0208bb60(Cri0208aba0Entry *entry);

/* Neighbouring entries of the same delinked unit that the wrappers below call;
 * they are still supplied by the delink. */
extern Cri0208aba0State *data_02148da8;
extern void func_0208ae44(void);
extern void func_0208d2fc(AcsvhlWork *self);
extern void func_0208be60(Cri0208aba0Entry *entry);
extern void func_0208ca20(Cri0208aba0Record *record);
extern s32 func_0208cd30(Cri0208aba0Record *record, s32 value);
extern s32 func_0208cf68(Cri0208aba0Record *record);

/** Releases the voice work area between the empty lock pair. Evidence: the
 * original is `push {r3,lr}; bl func_0208ae78; bl func_0208ae44; bl
 * func_0208ae7c; pop {r3,pc}`, and func_0208ae44 loads data_02148da8 and hands
 * its +0x10 work area to func_0208d2fc. Only caller 020794dc in func_02079388
 * runs it during CRI shutdown. */
void func_0208ae30(void)
{
    func_0208ae78();
    func_0208ae44();
    func_0208ae7c();
}

/** Releases the voice work area held by the process-wide CRI state. Evidence:
 * the original is `push {r3,lr}; ldr r0,[pc,#0xc] (data_02148da8); ldr r0,[r0];
 * bl func_0208b418; bl func_0208d2fc; pop {r3,pc}`. It is defined here because
 * func_0208ae30 calls it and the branch only resolves when the callee lives in
 * the same unit; func_0208d2fc only clears AcsvhlWork::unk_04c. */
void func_0208ae44(void)
{
    func_0208d2fc((AcsvhlWork *)func_0208b418(data_02148da8));
}

/** Lock bracket: the original is exactly `bx lr`, so it has no state effect in
 * this build. Every provider wrapper calls it before touching the entry. */
void func_0208ae78(void)
{
}

/** Unlock counterpart of func_0208ae78; also only `bx lr` in the original. */
void func_0208ae7c(void)
{
}

/* M2-T954: symbols used by the owner finish, AHX attach/detach, record reset
 * and slot dispatch bodies below. They are declared here so those bodies can
 * stay in address order ahead of their definitions in this unit. */
extern const char data_02148e24[];
extern const char data_021491a8[];
extern const char data_021491d8[];
extern const char data_02149208[];
extern const char data_02149238[];
extern const char data_021492fc[];
extern void func_0208b494(const char *message);
extern void func_0208b0c4(Cri0208aba0Entry *owner, Cri0208aba0Entry *entry);
extern void func_0208c0fc(Cri0208aba0Entry *entry, Cri0208aba0StartArgs *args);
extern void func_0208c1b4(Cri0208aba0Entry *entry, Cri0208aba0Slot *slot,
    s32 value, s32 mode);
extern void func_0208c424(Cri0208aba0Entry *entry, Cri0208aba0Slot *slot);
extern void func_0208c548(Cri0208aba0Entry *entry);
extern void func_0208c5f8(Cri0208aba0Entry *entry);
extern void func_0208c6c0(Cri0208aba0Entry *entry, Cri0208aba0Slot *slot);
extern void func_0208c8ec(Cri0208aba0Record *record);
extern s32 func_0208c758(Cri0208aba0Entry *entry);
extern void func_0208c41c(Cri0208aba0Entry *entry, s32 flag);
extern void func_0208d2d8(AcsvhlWork *self);
extern void func_0208d244(AcsvhlWork *self);
extern void func_020823b4(s32 first, s32 second);
extern void func_0207c644(void);
extern void func_02087f20(void *context, void *storage, s32 size);
extern void func_02088040(void *context);

/** ACSSVR_Finish: drops one reference and tears the owner down when the last
 * one goes away. The message at data_02148e24 reads
 * "E2003090800 ACSSVR_Finish : Too many Finish was called.", which names the
 * operation. Evidence: `ldr r0,[r4,#0x78]; cmp r0,#0; ldreq r0,[r4,#0x74];
 * subeq r0,r0,#1; streq r0,[r4,#0x74]` decrements the +0x74 reference count
 * unless the +0x78 setup flag is set; a negative count logs the message and
 * returns; `ldrne r0,[r4,#0x78]; cmpne r0,#1; popne` then returns while the
 * count is still nonzero and the flag is not 1. The teardown removes the four
 * slot entries through func_0208b0c4, releases the +0x10 voice work
 * (func_0208d2d8/func_0208d244), reports (2,4) and (5,+0x7c) through
 * func_020823b4, flushes with func_0207c644 and clears +0x78. The only caller
 * is func_0208aab0, which passes the process-wide state data_02148da8, so the
 * same +0x74 word is the state's reference count here and the AHX work-buffer
 * base in func_0208bb60 (see DEC-549). */
void func_0208af40(Cri0208aba0Entry *entry)
{
    s32 i;

    if (entry->unk_078 == 0)
        entry->unk_074--;
    if (entry->unk_074 < 0) {
        func_0208b494(data_02148e24);
        return;
    }
    if (entry->unk_074 != 0 && entry->unk_078 != 1)
        return;
    for (i = 0; i < 4; i++)
        func_0208b0c4(entry, (Cri0208aba0Entry *)entry->unk_000[i]);
    if (entry->unk_010 != 0) {
        func_0208d2d8((AcsvhlWork *)entry->unk_010);
        func_0208d244((AcsvhlWork *)entry->unk_010);
        entry->unk_010 = 0;
    }
    func_020823b4(2, 4);
    func_020823b4(5, entry->unk_07c);
    func_0207c644();
    entry->unk_078 = 0;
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

/** Reports whether the provider entry still holds queued voices. Evidence:
 * the original is `ldr r0,[r0,#0x74]; cmp r0,#0; movgt r0,#1; movle r0,#0`,
 * so the predicate is `count > 0` rather than `count != 0`. Callers
 * func_0208ae80, func_0208afe8, func_0208b31c and func_0208b398 bail out when
 * it is false, and func_0208be60 zeroes the same word when it initialises the
 * entry. */
s32 func_0208b458(Cri0208aba0Entry *entry)
{
    return entry->unk_074 > 0;
}

/** Runs the provider's per-frame restart work on a non-null entry between the
 * empty lock pair and returns 0. Evidence: the original is `push
 * {r4,lr}; movs r4,r0; moveq r0,#0; popeq {r4,pc}; bl func_0208ae78; mov r0,r4;
 * bl func_0208b31c; bl func_0208ae7c; mov r0,#0; pop {r4,pc}`, so a null entry
 * returns 0 without taking the lock and the function always returns 0.
 * func_0208ae80 installs it as the callback passed to func_02082464. */
s32 func_0208b46c(Cri0208aba0Entry *entry)
{
    if (entry == 0)
        return 0;
    func_0208ae78();
    func_0208b31c(entry);
    func_0208ae7c();
    return 0;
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

/** ACSSND_AttachAhx: installs the AHX work areas for the entry's play slots.
 * The messages at data_021491a8 ("E2003052911 ACSSND_AttachAhx : Not
 * initialized.") and data_021491d8 ("E2003052912 ACSSND_AttachAhx : Can't use
 * AHX.") name the operation and its two guards: a zero +0x58 ready flag and a
 * zero +0xa0 AHX word each log and return. Per slot it hands the object from
 * the AHX query func_0208bd34 (when +0x9c == 1) or func_0208bc98 to
 * func_02087f20 with the +0x74 work buffer advanced by 0x1800 per slot, the
 * size func_02087f20 requires. The AHX branch keeps the original's missing
 * assignment: `bl func_0208bd34; b join; ... bl func_0208bc98; mov r5,r0;
 * join: mov r0,r5` never writes r5 on the AHX path, so that path passes the
 * uninitialized local. See DEC-550. */
void func_0208bb60(Cri0208aba0Entry *entry)
{
    s32 i;
    Cri0208aba0Object *object;

    if (entry->unk_058 == 0) {
        func_0208b494(data_021491a8);
        return;
    }
    if (entry->unk_0a0 == 0) {
        func_0208b494(data_021491d8);
        return;
    }
    for (i = 0; i < entry->unk_0a8; i++) {
        if (entry->unk_09c == 1)
            func_0208bd34(entry, i);
        else
            object = (Cri0208aba0Object *)func_0208bc98(entry, i);
        func_02087f20(object, (void *)(entry->unk_074 + i * 0x1800), 0x1800);
    }
}

/** ACSSND_DetachAhx: releases the AHX work installed by func_0208bb60. The
 * messages at data_02149208 ("E2003052913 ACSSND_DetachAhx : Not
 * initialized.") and data_02149238 ("E2003052914 ACSSND_DetachAhx : Can't use
 * AHX.") name the operation and the same two guards. Per slot it passes the
 * object from the AHX query func_0208bd34 (when +0x9c == 1) or func_0208bc98
 * to func_02088040. The AHX branch keeps the original's discarded query result
 * exactly as func_0208bb60 does (`bl func_0208bd34; b join; ... mov r4,r0;
 * join: mov r0,r4`), so that path passes the uninitialized local. See
 * DEC-550. */
void func_0208bc08(Cri0208aba0Entry *entry)
{
    s32 i;
    Cri0208aba0Object *object;

    if (entry->unk_058 == 0) {
        func_0208b494(data_02149208);
        return;
    }
    if (entry->unk_0a0 == 0) {
        func_0208b494(data_02149238);
        return;
    }
    for (i = 0; i < entry->unk_0a8; i++) {
        if (entry->unk_09c == 1)
            func_0208bd34(entry, i);
        else
            object = (Cri0208aba0Object *)func_0208bc98(entry, i);
        func_02088040(object);
    }
}

/** ACSSND_ApplyAllVol: applies the current volume to every armed slot. The
 * message at data_021492fc reads "E2003052915 ACSSND_ApplyAllVol : Not
 * initialized."; a zero +0x58 ready flag logs it and returns. Otherwise the
 * work runs between the func_0208ae60/func_0208ae6c lock pair: when the +0xac
 * byte flag is 1 the per-frame restart func_0208c548 runs, then every slot
 * whose +4 state byte is nonzero (or every slot when +0xd0 is 1) is updated
 * through func_0208c6c0, and func_0208c5f8 finishes the pass. */
void func_0208bdc0(Cri0208aba0Entry *entry)
{
    s32 i;

    if (entry->unk_058 == 0) {
        func_0208b494(data_021492fc);
        return;
    }
    func_0208ae60();
    if (entry->unk_0ac == 1)
        func_0208c548(entry);
    for (i = 0; i < entry->unk_0a8; i++) {
        if (entry->unk_0d0 == 1 || entry->unk_018[i].unk_004 != 0)
            func_0208c6c0(entry, &entry->unk_018[i]);
    }
    func_0208c5f8(entry);
    func_0208ae6c();
}

/** Dispatches the +0x30 start-argument block to the current play object's
 * method table. Evidence: the original switches on the block's first word
 * (`ldr r1,[lr]; cmp r1,#4; addls pc,pc,r1,lsl #2`). Mode 0 calls the +0x08
 * method with +0x04; mode 1 calls +0x0c with +0x04, +0x20 and +0x24; modes 2,
 * 3 and 4 call the +0x10/+0x14/+0x18 methods with the +0x08/+0x0c,
 * +0x10/+0x14 and +0x18/+0x1c pairs. Modes above 4 do nothing. The object is
 * the entry's +0x08 table word, the same play object func_0208b944 and
 * func_0208ba58 dispatch through. */
void func_0208c0fc(Cri0208aba0Entry *entry, Cri0208aba0StartArgs *args)
{
    Cri0208aba0Object *object;

    switch (args->unk_000) {
    case 0:
        object = (Cri0208aba0Object *)entry->unk_000[2];
        ((Cri0208aba0ObjectVtable *)object->vtable)->unk_008(object,
            args->unk_004);
        break;
    case 1:
        object = (Cri0208aba0Object *)entry->unk_000[2];
        ((Cri0208aba0ObjectVtable *)object->vtable)->unk_00c(object,
            args->unk_004, args->unk_020, args->unk_024);
        break;
    case 2:
        object = (Cri0208aba0Object *)entry->unk_000[2];
        ((Cri0208aba0ObjectVtable *)object->vtable)->unk_010(object,
            args->unk_008, args->unk_00c);
        break;
    case 3:
        object = (Cri0208aba0Object *)entry->unk_000[2];
        ((Cri0208aba0ObjectVtable *)object->vtable)->unk_014(object,
            args->unk_010, args->unk_014);
        break;
    case 4:
        object = (Cri0208aba0Object *)entry->unk_000[2];
        ((Cri0208aba0ObjectVtable *)object->vtable)->unk_018(object,
            args->unk_018, args->unk_01c);
        break;
    }
}

/** Arms one play slot for playback. Evidence: func_0208c41c(entry,1) sets the
 * +0xac byte, the +0x08 object's +0x20 method receives 1 (the pause call of
 * func_0208b9ac), +0x6c becomes 1, the slot's ACSFDR record is re-sampled from
 * -960 through func_0208c838, configured by func_0208c850(record, +0xc4,
 * +0xb4, value, +0xc0), given the func_0208c7b0/entry callback triples with
 * modes 1 and 4, and finally the slot's +4 state byte becomes 2 while +5 takes
 * the caller's mode. Caller func_0208c424 passes mode 0 and the volume
 * headroom. */
void func_0208c1b4(Cri0208aba0Entry *entry, Cri0208aba0Slot *slot, s32 value,
    s32 mode)
{
    Cri0208aba0Record *record = slot->unk_008;
    Cri0208aba0Object *object;

    func_0208c41c(entry, 1);
    object = (Cri0208aba0Object *)entry->unk_000[2];
    ((Cri0208aba0ObjectVtable *)object->vtable)->unk_020(object, 1);
    entry->unk_06c = 1;
    func_0208c838(record, -960);
    func_0208c850(record, entry->unk_0c4, entry->unk_0b4, value,
        entry->unk_0c0);
    func_0208ca00((Cri0208aba0Callback *)record,
        (void (*)(void *))func_0208c7b0, entry, 1);
    func_0208ca10((Cri0208aba0Callback *)record,
        (void (*)(void *))func_0208c7b0, entry, 4);
    slot->unk_004 = 2;
    slot->unk_005 = mode;
}

/** Stores only the low byte of the caller's flag at offset 0xac
 * (`strb r1,[r0,#0xac]`). The three call sites in this unit load the constant 1
 * (0208c270/0208c3ac) or 0 (0208c6b4) into r1 first, so the field is a byte
 * flag; the parameter stays a full word because the callers pass a plain
 * integer register. */
void func_0208c41c(Cri0208aba0Entry *entry, s32 flag)
{
    entry->unk_0ac = (s8)flag;
}

/** Runs the pending command of one play slot. Evidence: the original switches
 * on the signed command byte at slot +5 (`ldrsb r1,[r4,#5]; cmp r1,#3; addls
 * pc,pc,r1,lsl #2`). Command 0 and commands above 3 do nothing. Command 1
 * starts the slot between the func_0208ae60/func_0208ae6c lock pair through
 * func_0208c1b4 with the +0xbc/+0xb0 volume headroom as its value and mode 0,
 * then updates the position with func_0208c6c0 and dispatches the +0x30 start
 * block with func_0208c0fc. Command 2 calls the slot object's +0x1c method and
 * command 3 its +0x20 method with 1. The caller func_0208c5f8 clears the +4
 * state byte before dispatching, so +5 is the command and +4 the state. */
void func_0208c424(Cri0208aba0Entry *entry, Cri0208aba0Slot *slot)
{
    Cri0208aba0Object *object;
    s32 value;

    switch (slot->unk_005) {
    case 0:
        break;
    case 1:
        func_0208ae60();
        value = entry->unk_0bc > entry->unk_0b0 ? entry->unk_0bc - entry->unk_0b0
                                               : 0;
        func_0208c1b4(entry, slot, value, 0);
        func_0208ae6c();
        func_0208c6c0(entry, slot);
        func_0208c0fc(entry, &entry->unk_030);
        break;
    case 2:
        object = slot->unk_000;
        ((Cri0208aba0ObjectVtable *)object->vtable)->unk_01c(object);
        break;
    case 3:
        object = slot->unk_000;
        ((Cri0208aba0ObjectVtable *)object->vtable)->unk_020(object, 1);
        break;
    }
}

/** Per-frame restart of the active playback slot. Evidence: a +0x68 pause
 * value of 1 returns immediately; when +0x6c is 1 and the current slot's record
 * (entry + 0x20 + 12*+0x10) does not report state 1 through func_0208c828, the
 * +0x08 object's +0x28 status must be 2 or the function returns, then its
 * +0x20 method is called with 0 and +0x6c is cleared. The tail then resets
 * every slot whose +4 state byte is nonzero through func_0208c8ec. Caller
 * func_0208bdc0 runs it before updating the slots. */
void func_0208c548(Cri0208aba0Entry *entry)
{
    Cri0208aba0Object *object;
    s32 i;

    if (entry->unk_068 == 1)
        return;
    if (entry->unk_06c == 1) {
        if (func_0208c828(entry->unk_018[entry->unk_010].unk_008) != 1) {
            object = (Cri0208aba0Object *)entry->unk_000[2];
            if (((Cri0208aba0ObjectVtable *)object->vtable)->unk_028(object) != 2)
                return;
            object = (Cri0208aba0Object *)entry->unk_000[2];
            ((Cri0208aba0ObjectVtable *)object->vtable)->unk_020(object, 0);
            entry->unk_06c = 0;
        }
    }
    for (i = 0; i < entry->unk_0a8; i++) {
        if (entry->unk_018[i].unk_004 != 0)
            func_0208c8ec(entry->unk_018[i].unk_008);
    }
}

/** Per-frame slot pass run by func_0208bdc0 after the volume update. Evidence:
 * a +0xac byte flag other than 1 returns immediately. For every slot it takes
 * the object from the +0x00 table and the record from the slot, resets the
 * record through func_0208c8c8 when the object's +0x28 status is 3, and when
 * the record reports state 0 while the slot's +4 byte is nonzero it clears +4
 * and runs the slot command func_0208c424. Finally func_0208c758 detects the
 * end of the playlist, in which case the +0xdc handler is called with mode 6
 * and func_0208c41c clears the +0xac flag. */
void func_0208c5f8(Cri0208aba0Entry *entry)
{
    s32 i;
    Cri0208aba0Slot *slot;
    Cri0208aba0Record *record;
    Cri0208aba0Object *object;

    if (entry->unk_0ac != 1)
        return;
    for (i = 0; i < entry->unk_0a8; i++) {
        slot = &entry->unk_018[i];
        record = slot->unk_008;
        object = (Cri0208aba0Object *)entry->unk_000[i];
        if (((Cri0208aba0ObjectVtable *)object->vtable)->unk_028(object) == 3)
            func_0208c8c8(record);
        if (func_0208c828(record) == 0 && slot->unk_004 != 0) {
            slot->unk_004 = 0;
            func_0208c424(entry, slot);
        }
    }
    if (func_0208c758(entry) == 1) {
        if (entry->unk_0dc != 0)
            entry->unk_0dc(entry, 6);
        func_0208c41c(entry, 0);
    }
}

/** Advances the playback position of one slot. Evidence: when +0x9c is 1
 * (AHX mode) the original walks the +0x8c sub-blocks: each position is the
 * record length from func_0208c830 plus the +0xc8 offset table entry plus the
 * +0xcc base, and the object's +0x34 method receives (index, position). In
 * non-AHX mode a single +0x2c call receives the record length plus the +0xcc
 * base. The record comes from the slot's +0x08 word. */
void func_0208c6c0(Cri0208aba0Entry *entry, Cri0208aba0Slot *slot)
{
    s32 i;
    Cri0208aba0Record *record = slot->unk_008;
    Cri0208aba0Object *object;
    s32 position;

    if (entry->unk_09c == 1) {
        for (i = 0; i < entry->unk_08c; i++) {
            position = func_0208c830(record) + ((s32 *)entry->unk_0c8)[i]
                + entry->unk_0cc;
            object = slot->unk_000;
            ((Cri0208aba0ObjectVtable *)object->vtable)->unk_034(object, i,
                position);
        }
        return;
    }
    position = func_0208c830(record) + entry->unk_0cc;
    object = slot->unk_000;
    ((Cri0208aba0ObjectVtable *)object->vtable)->unk_02c(object, position);
}

/** Dispatches through the handler stored at entry +0xdc. Evidence: the
 * original is `push {r3,lr}; cmp r0,#0; ldrne r2,[r0,#220]; cmpne r2,#0;
 * popeq {r3,pc}; blx r2; pop {r3,pc}`, so the handler is loaded only when the
 * entry is non-null and is not called when zero; the incoming r1 (the callback
 * mode word at the func_0208ca00/func_0208ca10 call sites) is forwarded
 * untouched. func_0208be60 zeroes the field when it initialises the entry. */
void func_0208c7b0(Cri0208aba0Entry *entry, s32 argument)
{
    if (entry != 0 && entry->unk_0dc != 0)
        entry->unk_0dc(entry, argument);
}

/** Resets a caller-owned record to its empty state. Evidence: the original is
 * `push {r3,lr}; cmp r0,#0; popeq {r3,pc}; bl func_0208ca20; pop {r3,pc}`, and
 * func_0208ca20 writes byte 0 and the words at +0x04..+0x28 of the same
 * Cri0208aba0Record that func_0208c838 fills in. Caller func_0208d2d8 resets
 * the record it has just detached; func_0208b868 resets one in the entry. */
void func_0208c814(Cri0208aba0Record *record)
{
    if (record != 0)
        func_0208ca20(record);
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

/** Stores a record length and the sample count derived from it. Evidence: the
 * original is `push {r4,lr}; mov r4,r0; str r1,[r4,#0x1c]; bl func_0208cd30;
 * str r0,[r4,#0x20]`, and func_0208cd30 takes the same record in r0 and the
 * word in r1, reading the record's mode byte at +0x18. Callers pass -960 and
 * the record's previous +0x24 word, then read the sampled length through
 * func_0208c830. */
void func_0208c838(Cri0208aba0Record *record, s32 value)
{
    record->unk_01c = value;
    record->unk_020 = func_0208cd30(record, value);
}

/** Re-samples the record from its own +0x24 length, clears its status byte and
 * dispatches its +0x38 callback. Evidence: the original is `push {r4,lr}; mov
 * r4,r0; ldr r1,[r4,#36]; bl func_0208c838; mov r1,#0; mov r0,r4; strb
 * r1,[r4]; bl func_0208cf68; pop {r4,pc}`. func_0208cf68 calls the handler at
 * +0x38 with the context at +0x3c and the argument at +0x40. Callers
 * func_0208c260 and func_0208c5f8 run it on a record they are resetting. */
void func_0208c8c8(Cri0208aba0Record *record)
{
    func_0208c838(record, record->unk_024);
    record->unk_000 = 0;
    func_0208cf68(record);
}

/** Returns an ACSFDR record to its empty state. Evidence: the original is one
 * straight-line block with no calls: byte 0, the five words +0x04..+0x14 and
 * the byte at +0x18 are zeroed, the three length words +0x1c/+0x24/+0x28 get
 * the original's -960 (0xfffffc40, the same value func_0208c1b4 passes to
 * func_0208c838), +0x20 is cleared, and the 24-byte callback area
 * +0x2c..+0x43 is cleared with 24 byte stores. The byte stores are the
 * original's own form: they are kept as an explicit list so mwcc emits the
 * same `strb` sequence instead of a memset call (DEC-551). Callers
 * func_0208c7cc (ACSFDR_Create) and func_0208c814 use it on a caller-owned
 * record. */
void func_0208ca20(Cri0208aba0Record *record)
{
    u8 *callbacks = (u8 *)record + 0x2c;

    record->unk_000 = 0;
    record->unk_004 = 0;
    record->unk_008 = 0;
    record->unk_00c = 0;
    record->unk_010 = 0;
    record->unk_014 = 0;
    record->unk_018 = 0;
    record->unk_01c = -960;
    record->unk_020 = 0;
    record->unk_024 = -960;
    record->unk_028 = -960;
    callbacks[0] = 0;
    callbacks[1] = 0;
    callbacks[2] = 0;
    callbacks[3] = 0;
    callbacks[4] = 0;
    callbacks[5] = 0;
    callbacks[6] = 0;
    callbacks[7] = 0;
    callbacks[8] = 0;
    callbacks[9] = 0;
    callbacks[10] = 0;
    callbacks[11] = 0;
    callbacks[12] = 0;
    callbacks[13] = 0;
    callbacks[14] = 0;
    callbacks[15] = 0;
    callbacks[16] = 0;
    callbacks[17] = 0;
    callbacks[18] = 0;
    callbacks[19] = 0;
    callbacks[20] = 0;
    callbacks[21] = 0;
    callbacks[22] = 0;
    callbacks[23] = 0;
}

/** Starts provider playback for an entry between the empty lock pair. Evidence:
 * the original is `push {r4,lr}; mov r4,r0; bl func_0208ae78; mov r0,r4; bl
 * func_0208abec; bl func_0208ae7c; pop {r4,pc}`, and its only caller 02079b3c
 * in func_02079af0 loads the entry from [data_021490bc] first. */
void func_0208abd0(Cri0208aba0Entry *entry)
{
    func_0208ae78();
    func_0208abec(entry);
    func_0208ae7c();
}

/** Starts provider playback with the caller's argument block between the empty
 * lock pair. Evidence: the original is `push {r3,r4,r5,lr}; mov r5,r0; mov
 * r4,r1; bl func_0208ae78; mov r0,r5; mov r1,r4; bl func_0208abc4; bl
 * func_0208ae7c; pop {r3,r4,r5,pc}`. Only caller 02079ae0 forwards the
 * caller's entry and file name unchanged. */
void func_0208aba0(Cri0208aba0Entry *entry, const char *fileName)
{
    func_0208ae78();
    func_0208abc4(entry, fileName);
    func_0208ae7c();
}

/** Forwards the entry and pause flag to func_0208ac1c (ACSSND_Pause) between the empty
 * lock pair. Evidence: the original is `push {r3,r4,r5,lr}; mov r5,r0; mov
 * r4,r1; bl func_0208ae78; mov r0,r5; mov r1,r4; bl func_0208ac1c; bl
 * func_0208ae7c; pop {r3,r4,r5,pc}`. Only caller 02079ba0 forwards both
 * registers unchanged. */
void func_0208abf8(Cri0208aba0Entry *entry, s32 argument)
{
    func_0208ae78();
    func_0208ac1c(entry, argument);
    func_0208ae7c();
}

/** Interworking tail call into func_0208b8f4 with both incoming registers
 * unchanged (`ldr ip,[pc,#0x0]; bx ip`, literal 0208b8f4). Wrapper func_0208aba0
 * brackets it with func_0208ae78/func_0208ae7c. */
void func_0208abc4(Cri0208aba0Entry *entry, const char *fileName)
{
    func_0208b8f4(entry, fileName);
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
 * supplies the entry and the pause flag. */
void func_0208ac1c(Cri0208aba0Entry *entry, s32 argument)
{
    func_0208b9ac(entry, argument);
}

/** Runs the provider status query func_0208ac4c on the entry between the empty
 * lock pair and returns its result. Evidence: the original is `push {r4,lr};
 * mov r4,r0; bl func_0208ae78; mov r0,r4; bl func_0208ac4c; mov r4,r0; bl
 * func_0208ae7c; mov r0,r4; pop {r4,pc}`, so the result stays live across the
 * unlock. Only caller 02079a28 forwards the result to its own caller. */
s32 func_0208ac28(Cri0208aba0Entry *entry)
{
    s32 result;

    func_0208ae78();
    result = func_0208ac4c(entry);
    func_0208ae7c();
    return result;
}

/** Forwards the entry and output volume to func_0208ac7c (ACSSND_SetOutVol) between the empty
 * lock pair. Evidence: the original is `push {r3,r4,r5,lr}; mov r5,r0; mov
 * r4,r1; bl func_0208ae78; mov r0,r5; mov r1,r4; bl func_0208ac7c; bl
 * func_0208ae7c; pop {r3,r4,r5,pc}`. Only caller 02079c60 forwards both
 * registers unchanged. */
void func_0208ac58(Cri0208aba0Entry *entry, s32 argument)
{
    func_0208ae78();
    func_0208ac7c(entry, argument);
    func_0208ae7c();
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
 * supplies the entry and the output volume. */
void func_0208ac7c(Cri0208aba0Entry *entry, s32 argument)
{
    func_0208bac8(entry, argument);
}

/** Stores the caller's value through the first provider setter between the
 * empty lock pair. Evidence: the original is `push {r3,r4,r5,lr}; mov r5,r0;
 * mov r4,r1; bl func_0208ae78; mov r0,r5; mov r1,r4; bl func_0208acac; bl
 * func_0208ae7c; pop {r3,r4,r5,pc}`. Callers func_02079670 (constant 16) and
 * func_02079c7c (float-derived frame count) supply the value. */
void func_0208ac88(Cri0208aba0Entry *entry, s32 value)
{
    func_0208ae78();
    func_0208acac(entry, value);
    func_0208ae7c();
}

/** Interworking tail call into setter func_0208bb38 with both incoming
 * registers unchanged (`ldr ip,[pc,#0x0]; bx ip`, literal 0208bb38). Wrapper
 * func_0208ac88 supplies the entry and the field value. */
void func_0208acac(Cri0208aba0Entry *entry, s32 value)
{
    func_0208bb38(entry, value);
}

/** Stores the caller's value through the second provider setter between the
 * empty lock pair. Evidence: the original is `push {r3,r4,r5,lr}; mov r5,r0;
 * mov r4,r1; bl func_0208ae78; mov r0,r5; mov r1,r4; bl func_0208acdc; bl
 * func_0208ae7c; pop {r3,r4,r5,pc}`. Callers func_02079670 (constant 0) and
 * func_02079c7c (float-derived frame count) supply the value. */
void func_0208acb8(Cri0208aba0Entry *entry, s32 value)
{
    func_0208ae78();
    func_0208acdc(entry, value);
    func_0208ae7c();
}

/** Interworking tail call into setter func_0208bb40 with both incoming
 * registers unchanged (`ldr ip,[pc,#0x0]; bx ip`, literal 0208bb40). Wrapper
 * func_0208acb8 supplies the entry and the field value. */
void func_0208acdc(Cri0208aba0Entry *entry, s32 value)
{
    func_0208bb40(entry, value);
}

/** Stores the caller's value through the third provider setter between the
 * empty lock pair. Evidence: the original is `push {r3,r4,r5,lr}; mov r5,r0;
 * mov r4,r1; bl func_0208ae78; mov r0,r5; mov r1,r4; bl func_0208ad0c; bl
 * func_0208ae7c; pop {r3,r4,r5,pc}`. Caller func_02079670 supplies 0. */
void func_0208ace8(Cri0208aba0Entry *entry, s32 value)
{
    func_0208ae78();
    func_0208ad0c(entry, value);
    func_0208ae7c();
}

/** Interworking tail call into setter func_0208bb48 with both incoming
 * registers unchanged (`ldr ip,[pc,#0x0]; bx ip`, literal 0208bb48). Wrapper
 * func_0208ace8 supplies the entry and the field value. */
void func_0208ad0c(Cri0208aba0Entry *entry, s32 value)
{
    func_0208bb48(entry, value);
}

/** Stores the caller's value through the fourth provider setter between the
 * empty lock pair. Evidence: the original is `push {r3,r4,r5,lr}; mov r5,r0;
 * mov r4,r1; bl func_0208ae78; mov r0,r5; mov r1,r4; bl func_0208ad3c; bl
 * func_0208ae7c; pop {r3,r4,r5,pc}`. Caller func_02079670 supplies 0. */
void func_0208ad18(Cri0208aba0Entry *entry, s32 value)
{
    func_0208ae78();
    func_0208ad3c(entry, value);
    func_0208ae7c();
}

/** Interworking tail call into setter func_0208bb50 with both incoming
 * registers unchanged (`ldr ip,[pc,#0x0]; bx ip`, literal 0208bb50). Wrapper
 * func_0208ad18 supplies the entry and the field value. */
void func_0208ad3c(Cri0208aba0Entry *entry, s32 value)
{
    func_0208bb50(entry, value);
}

/** Stores the caller's value through the fifth provider setter between the
 * empty lock pair. Evidence: the original is `push {r3,r4,r5,lr}; mov r5,r0;
 * mov r4,r1; bl func_0208ae78; mov r0,r5; mov r1,r4; bl func_0208ad6c; bl
 * func_0208ae7c; pop {r3,r4,r5,pc}`. Caller func_02079670 supplies 0. */
void func_0208ad48(Cri0208aba0Entry *entry, s32 value)
{
    func_0208ae78();
    func_0208ad6c(entry, value);
    func_0208ae7c();
}

/** Interworking tail call into setter func_0208bb58 with both incoming
 * registers unchanged (`ldr ip,[pc,#0x0]; bx ip`, literal 0208bb58). Wrapper
 * func_0208ad48 supplies the entry and the field value. */
void func_0208ad6c(Cri0208aba0Entry *entry, s32 value)
{
    func_0208bb58(entry, value);
}

/** Runs the provider release func_0208ad94 on the entry between the empty lock
 * pair. Evidence: the original is `push {r4,lr}; mov r4,r0; bl func_0208ae78;
 * mov r0,r4; bl func_0208ad94; bl func_0208ae7c; pop {r4,pc}`. Only caller
 * 0207985c forwards the caller's entry unchanged. */
void func_0208ad78(Cri0208aba0Entry *entry)
{
    func_0208ae78();
    func_0208ad94(entry);
    func_0208ae7c();
}

/** Runs the provider query func_0208adbc on the entry between the empty lock
 * pair. Evidence: the original is `push {r4,lr}; mov r4,r0; bl func_0208ae78;
 * mov r0,r4; bl func_0208adbc; bl func_0208ae7c; pop {r4,pc}`. Only caller
 * 02079980 forwards the caller's entry unchanged. */
void func_0208ada0(Cri0208aba0Entry *entry)
{
    func_0208ae78();
    func_0208adbc(entry);
    func_0208ae7c();
}

/** Interworking tail call into func_0208bb60 with the entry unchanged
 * (`ldr ip,[pc,#0x0]; bx ip`, literal 0208bb60). Wrapper func_0208ad78 passes
 * only the entry and returns void. */
void func_0208ad94(Cri0208aba0Entry *entry)
{
    func_0208bb60(entry);
}

/* Provider entry points that are still supplied by the delink. They are the
 * tail-call targets of the thunks below. */
extern void func_0208bc08(Cri0208aba0Entry *entry);
extern void *func_0208bc98(Cri0208aba0Entry *entry, s32 index);
extern s32 func_0208bcfc(Cri0208aba0Entry *entry);
extern void func_02082200(void);
extern void func_02082210(void);
extern void func_0207c1e0(const char *message);

/** Interworking tail call into func_0208bc08 with the entry unchanged
 * (`ldr ip,[pc,#0x0]; bx ip`, literal 0208bc08). Wrapper func_0208ada0
 * brackets it with func_0208ae78/func_0208ae7c. */
void func_0208adbc(Cri0208aba0Entry *entry)
{
    func_0208bc08(entry);
}

/** Interworking tail call into func_0208bc98 with the entry and index
 * unchanged (`ldr ip,[pc,#0x0]; bx ip`, literal 0208bc98). Wrapper
 * func_0208adc8 forwards the result, so this thunk keeps the provider
 * query's return value. */
void *func_0208adf4(Cri0208aba0Entry *entry, s32 index)
{
    return func_0208bc98(entry, index);
}

/** Runs the provider query func_0208ae24 on the entry between the empty lock
 * pair and returns its result. Evidence: the original is `push {r4,lr}; mov
 * r4,r0; bl func_0208ae78; mov r0,r4; bl func_0208ae24; mov r4,r0; bl
 * func_0208ae7c; mov r0,r4; pop {r4,pc}`, so the result stays live across the
 * unlock. Caller func_02079670 uses it as the loop bound over the provider's
 * entries. */
s32 func_0208ae00(Cri0208aba0Entry *entry)
{
    s32 result;

    func_0208ae78();
    result = func_0208ae24(entry);
    func_0208ae7c();
    return result;
}

/** Interworking tail call into func_0208bcfc with the entry unchanged
 * (`ldr ip,[pc,#0x0]; bx ip`, literal 0208bcfc). Wrapper func_0208ae00
 * forwards the result, so this thunk keeps the provider query's return
 * value. */
s32 func_0208ae24(Cri0208aba0Entry *entry)
{
    return func_0208bcfc(entry);
}

/** Interworking tail call into func_02082200 (`ldr ip,[pc,#0x0]; bx ip`,
 * literal 02082200). The provider sets its own argument to 3, so the thunk
 * takes none; callers use it as the lock half of a bracket pair. */
void func_0208ae60(void)
{
    func_02082200();
}

/** Interworking tail call into func_02082210 (`ldr ip,[pc,#0x0]; bx ip`,
 * literal 02082210). The provider sets its own argument to 3, so the thunk
 * takes none; callers use it as the unlock half of a bracket pair. */
void func_0208ae6c(void)
{
    func_02082210();
}

/** Interworking tail call into the CRI error logger func_0207c1e0
 * (`ldr ip,[pc,#0x0]; bx ip`, literal 0207c1e0). Callers pass a message
 * literal; the logger treats null as its default message. */
void func_0208b494(const char *message)
{
    func_0207c1e0(message);
}

/** Returns the provider entry to its initial empty state. Evidence: the
 * original is `push {r3,lr}; cmp r0,#0; popeq {r3,pc}; bl func_0208be60; pop
 * {r3,pc}`, so it is a null-checked destructor. Caller func_0208b0c4 runs it on
 * a slot pointer it clears, and func_0208be60 writes +0x08..+0xdc. */
void func_0208b4e8(Cri0208aba0Entry *entry)
{
    if (entry != 0)
        func_0208be60(entry);
}

/** Adds a record length to the provider's running total and marks it dirty.
 * Evidence: the original is `ldr r3,[r0,#0xcc]; mov r2,#1; add r1,r3,r1;
 * str r1,[r0,#0xcc]; str r2,[r0,#0xd0]`. Caller func_0208b398 passes the word
 * returned by func_0208d318 (the record length from func_0208c830) right before
 * func_0208bdc0 consumes the total, and func_0208bdb0 clears both words. */
void func_0208bd98(Cri0208aba0Entry *entry, s32 delta)
{
    entry->unk_0cc += delta;
    entry->unk_0d0 = 1;
}

/** Clears the two provider counters at +0xcc/+0xd0 (`mov r1,#0`;
 * `str r1,[r0,#0xcc]; str r1,[r0,#0xd0]; bx lr`). Caller func_0208b46c runs
 * it after the ready-flag and state-byte checks, before restarting the voice
 * work area. */
void func_0208bdb0(Cri0208aba0Entry *entry)
{
    entry->unk_0cc = 0;
    entry->unk_0d0 = 0;
}

/** Stores a callback triple at +0x2c/+0x30/+0x34 (`str r1,[r0,#0x2c]`,
 * `str r2,[r0,#0x30]`, `str r3,[r0,#0x34]`, `bx lr`). Every call site passes
 * func_0208c7b0 as the handler, the provider entry as the context and a small
 * mode word (0..5) as the last argument. */
void func_0208ca00(Cri0208aba0Callback *callback, void (*handler)(void *context),
    void *context, s32 mode)
{
    callback->handler = handler;
    callback->context = context;
    callback->mode = mode;
}

/** Fills the callback record's second triple at +0x38/+0x3c/+0x40. Evidence:
 * the original is `str r1,[r0,#0x38]; str r2,[r0,#0x3c]; str r3,[r0,#0x40];
 * bx lr`. All four call sites of func_0208ca00 (two in func_0208c260, one each
 * in func_0208c1b4 and func_0208c39c) call this one right afterwards with
 * func_0208c7b0 as the handler, the same context in r2 and a second small mode
 * word (3, 4 or 5). */
void func_0208ca10(Cri0208aba0Callback *callback, void (*handler)(void *context),
    void *context, s32 mode)
{
    callback->handler2 = handler;
    callback->context2 = context;
    callback->mode2 = mode;
}

/* M2-T951: provider lifecycle, dispatch and work-area helpers. The four
 * diagnostic strings are the ROM's own CRI messages, so the error paths pass
 * the existing global symbols instead of creating new literals. */
extern const char data_02148f00[];
extern const char data_02148f34[];
extern const char data_02149114[];
extern const char data_02149298[];

/** Runs the provider index query through the empty lock pair and returns its
 * result. Evidence: the original is `push {r3,r4,r5,lr}; mov r5,r0; mov r4,r1;
 * bl func_0208ae78; mov r0,r5; mov r1,r4; bl func_0208adf4; mov r4,r0; bl
 * func_0208ae7c; mov r0,r4; pop {r3,r4,r5,pc}`, so both arguments are kept in
 * r5/r4 and the result overwrites r4 across the unlock. Only caller 020798b0
 * forwards an entry and an index. */
void *func_0208adc8(Cri0208aba0Entry *entry, s32 index)
{
    void *result;

    func_0208ae78();
    result = func_0208adf4(entry, index);
    func_0208ae7c();
    return result;
}

/* M2-T955: ACSSVR setup, entry allocation, entry reset, record update and
 * slot restart helpers; the targets they call are declared here. */
extern const char data_02148de0[];
extern const char data_02148df0[];
extern const char data_02148e5c[];
extern const char data_02148e8c[];
extern const char data_02148ec8[];
extern void func_0207c4fc(void);
extern void func_02082464(s32 id, s32 sub,
    s32 (*callback)(Cri0208aba0Entry *entry), void *arg, const char *name);
extern void *func_020119c0(void *destination, int value, u32 size);
extern AcsvhlWork *func_0208d1fc(AcsvhlWork *work, u32 size);
extern s32 func_0208d258(AcsvhlWork *self);
extern void func_0208d328(AcsvhlWork *self, void *value);
extern s32 func_0208b4fc(Cri0208aba0Entry *entry, Cri0208aba0Config *config,
    u8 *buffer, s32 size);
extern s32 func_0208cb00(Cri0208aba0Record *record, s32 level);

/** ACSSVR_Init body: the failure message at data_02148df0 reads
 * "E2003053001 ACSSVR_Init : Failed to initialize VHL.", and the server task
 * registered through func_02082464(2, 4, func_0208b46c, entry, ...) is
 * labelled "adxcs_exec_svr" (data_02148de0). On the first call (not yet
 * initialised and +0x78 clear) it resets the state, sets the +0x78 setup flag,
 * builds the ACSVHL work in the +0x14 area (0x60 bytes) and keeps its pointer
 * at +0x10; a failing func_0208d258 logs, tears down with func_0208af40 and
 * returns 0. Every successful call bumps the +0x74 reference count that
 * func_0208af40 (ACSSVR_Finish) drops, and returns 1. */
s32 func_0208ae80(Cri0208aba0Entry *entry)
{
    if (func_0208b458(entry) == 0 && entry->unk_078 == 0) {
        func_0208b420(entry);
        entry->unk_078 = 1;
        func_0207c4fc();
        func_02082464(2, 4, func_0208b46c, entry,
            data_02148de0);
        entry->unk_010 = (s32)func_0208d1fc((AcsvhlWork *)&entry->unk_014,
            0x60);
        if (func_0208d258((AcsvhlWork *)entry->unk_010) == 0) {
            func_0208b494(data_02148df0);
            func_0208af40(entry);
            return 0;
        }
        func_0208d328((AcsvhlWork *)entry->unk_010, entry);
        entry->unk_078 = 0;
    }
    entry->unk_074++;
    return 1;
}

/** ACSSVR_CreatSnd body: its three messages are data_02148e5c
 * "E2003053002 ACSSVR_CreatSnd : Not initialized.", data_02148e8c
 * "... Can't create sound any more." and data_02148ec8 "... Failed to create
 * sound.". It takes the first free of the owner's four +0x00 slots, carves a
 * 0xe0-byte entry from the caller's buffer through func_0208b4a0 and hands the
 * rest of the buffer to func_0208b4fc. On either failure the entry is released
 * with func_0208b0c4 and 0 is returned; otherwise the new entry. */
Cri0208aba0Entry *func_0208afe8(Cri0208aba0Entry *owner,
    Cri0208aba0Config *config,
    u8 *buffer, u32 size)
{
    s32 i;
    Cri0208aba0Entry *entry = 0;

    if (func_0208b458(owner) == 0) {
        func_0208b494(data_02148e5c);
        return entry;
    }
    for (i = 0; i < 4; i++) {
        if (owner->unk_000[i] == 0) {
            entry = owner->unk_000[i] =
                func_0208b4a0((Cri0208aba0Entry *)buffer, size);
            buffer += 0xe0;
            size -= 0xe0;
            break;
        }
    }
    if (i == 4) {
        func_0208b494(data_02148e8c);
        func_0208b0c4(owner, entry);
        return 0;
    }
    if (func_0208b4fc(entry, config, buffer, size) != 0)
        return entry;
    func_0208b494(data_02148ec8);
    func_0208b0c4(owner, entry);
    return 0;
}

/** Dispatches the record's first callback triple and reports whether it ran.
 * Evidence: the original loads +0x2c, returns 0 when it is null
 * (`moveq r0,#0; popeq`), otherwise loads the context at +0x30 and the mode at
 * +0x34 and calls them with `blx r2`, then returns 1. Caller 0208c92c in
 * func_0208c8ec passes the provider record that func_0208ca00 fills in. */
s32 func_0208cf3c(Cri0208aba0Record *record)
{
    if (record->unk_02c == 0)
        return 0;
    record->unk_02c(record->unk_030, record->unk_034);
    return 1;
}

/** Dispatches the record's second callback triple at +0x38/+0x3c/+0x40 and
 * reports whether it ran. Evidence: the original is the same shape as
 * func_0208cf3c but loads the three words 12 bytes further on. Callers are
 * func_0208c8c8 at 0208c8e4 and func_0208c8ec at 0208c9f4, both on the
 * provider record that func_0208ca10 fills in. */
s32 func_0208cf68(Cri0208aba0Record *record)
{
    if (record->unk_038 == 0)
        return 0;
    record->unk_038(record->unk_03c, record->unk_040);
    return 1;
}

/** Clears the provider's four pointer slots and the seven words from +0x74 to
 * +0x8c. Evidence: the original is a `str r1,[r0,r2,lsl #2]` loop for r2 =
 * 0..3 followed by seven `str r1,[r0,#0x74..#0x8c]` stores of the same zero.
 * Caller 0208aea4 in func_0208ae80 runs it just before marking +0x78 active,
 * so this is the reusable part of the provider's reset. */
void func_0208b420(Cri0208aba0Entry *entry)
{
    s32 i;

    for (i = 0; i < 4; i++)
        entry->unk_000[i] = 0;
    entry->unk_074 = 0;
    entry->unk_078 = 0;
    entry->unk_07c = 0;
    entry->unk_080 = 0;
    entry->unk_084 = 0;
    entry->unk_088 = 0;
    entry->unk_08c = 0;
}

/** Queries the slot object's pause state method. Evidence: the original tests
 * the ready flag at +0x58 and, when zero, logs data_02149114 ("E2003062001
 * ACSSND_GetStatPause : Not initialized.") and returns 4; otherwise it loads
 * the slot object at +0x08, its vtable at +0 of that object, and calls the
 * method at +0x24 with the object in r0 (`blx r1`). Only caller 0208d3a4
 * forwards the entry unchanged. */
s32 func_0208ba20(Cri0208aba0Entry *entry)
{
    Cri0208aba0Object *object;

    if (entry->unk_058 == 0) {
        func_0208b494(data_02149114);
        return 4;
    }
    object = (Cri0208aba0Object *)entry->unk_000[2];
    return ((Cri0208aba0ObjectVtable *)object->vtable)->unk_024(object);
}

/** Returns the provider's ADXT count, or 0 when it is not initialised or is
 * paused. Evidence: the original tests +0x58 and logs data_02149298
 * ("E2003052907 ACSSND_GetNumAdxt : Not initialized.") before returning 0,
 * then returns 0 when +0x9c equals 1 and otherwise returns +0xa8
 * (`moveq r0,#0; ldrne r0,[r0,#0xa8]`). Caller is the thunk func_0208ae24. */
s32 func_0208bcfc(Cri0208aba0Entry *entry)
{
    if (entry->unk_058 == 0) {
        func_0208b494(data_02149298);
        return 0;
    }
    if (entry->unk_09c == 1)
        return 0;
    return entry->unk_0a8;
}

/** Removes an entry from an owner's four-slot table. Evidence: the original
 * returns immediately when the entry is null (`movs r5,r1; popeq`), runs the
 * slot teardown func_0208b868 on it, then scans `owner->unk_000[i]` for i =
 * 0..3; on a match it calls func_0208b4e8 on the slot value (the value already
 * loaded in r0) and clears that slot. Callers are func_0208af40 (0208af8c)
 * and both failure paths of func_0208afe8 (0208b070/0208b0ac). */
void func_0208b0c4(Cri0208aba0Entry *owner, Cri0208aba0Entry *entry)
{
    s32 i;

    if (entry == 0)
        return;
    func_0208b868(entry);
    for (i = 0; i < 4; i++) {
        if (owner->unk_000[i] == entry) {
            func_0208b4e8((Cri0208aba0Entry *)owner->unk_000[i]);
            owner->unk_000[i] = 0;
            return;
        }
    }
}

/** Allocates a provider entry out of caller-supplied work memory. Evidence:
 * the original returns 0 and logs data_02148f00 ("E2003091205 ACSSND_Create :
 * Work pointor is NULL.") when the pointer is null, and returns 0 and logs
 * data_02148f34 ("E2003091206 ACSSND_Create : Work size is too small.") when
 * the size is below 0xe0 (`cmp r1,#224; bcs` accepts the rest). On success it
 * initialises the block with func_0208be60 and returns the pointer. Caller
 * 0208b034 in func_0208afe8 passes one 0xe0-byte slice of the work area. */
Cri0208aba0Entry *func_0208b4a0(Cri0208aba0Entry *entry, u32 size)
{
    if (entry == 0) {
        func_0208b494(data_02148f00);
        return 0;
    }
    if (size < 0xe0) {
        func_0208b494(data_02148f34);
        return 0;
    }
    func_0208be60(entry);
    return entry;
}

/* M2-T952: the provider entry points behind the StartFname/Stop/GetStat/
 * GetAdxt/GetAixp wrappers, plus the ACSFDR record create and its two helpers.
 * Their purposes come from the ROM's own error strings, which are referenced
 * through the existing global symbols so no new .rodata is added. */
extern const char data_02149088[];
extern const char data_021490bc[];
extern const char data_02149148[];
extern const char data_02149268[];
extern const char data_021492cc[];
extern const char data_0214935c[];
extern const char data_02149390[];
extern char *func_0208d69c(char *destination, u32 size, const char *source,
    u32 count);
extern void func_0208bf54(Cri0208aba0Entry *entry, Cri0208aba0StartArgs *args);
extern void func_0208c260(Cri0208aba0Entry *entry, Cri0208aba0Slot *slot,
    s32 start, s32 mode);

/** Starts playback from a file name. The entry's own message is
 * "E2003052810 ACSSND_StartFname : Not initialized." at data_02149088, which
 * names the operation. Evidence: when the ready flag at +0x58 is zero the
 * function only logs that message; otherwise it clears the start mode at +0x30
 * (`mov r0,#0; str r0,[r4,#48]`), copies the caller's name into the 0x100-byte
 * buffer whose address sits at +0x34 (`func_0208d69c(buffer,256,name,256)`,
 * i.e. the string copy that tail-calls func_020151fc) and hands the whole
 * +0x30 block to func_0208bf54 with the entry. */
void func_0208b8f4(Cri0208aba0Entry *entry, const char *fileName)
{
    if (entry->unk_058 == 0) {
        func_0208b494(data_02149088);
        return;
    }
    entry->unk_030.unk_000 = 0;
    func_0208d69c(entry->unk_030.unk_004, 0x100, fileName, 0x100);
    func_0208bf54(entry, &entry->unk_030);
}

/** Stops the playing object. The entry's message at data_021490bc is
 * "E2003052901 ACSSND_Stop : Not initialized.", which names the operation.
 * Evidence: after the ready-flag check the original queries the +0x08 slot
 * object's vtable method at +0x28 (`ldr r0,[r4,#8]; ... ldr r1,[r1,#40];
 * blx r1`) and returns when it reports 0. Otherwise it brackets the work with
 * func_0208ae60/func_0208ae6c and re-initialises the current play slot
 * (+0x18 + 12*entry->unk_010) through func_0208c260(entry, slot, 0, 2). */
void func_0208b944(Cri0208aba0Entry *entry)
{
    Cri0208aba0Object *object;

    if (entry->unk_058 == 0) {
        func_0208b494(data_021490bc);
        return;
    }
    object = (Cri0208aba0Object *)entry->unk_000[2];
    if (((Cri0208aba0ObjectVtable *)object->vtable)->unk_028(object) == 0)
        return;
    func_0208ae60();
    func_0208c260(entry, &entry->unk_018[entry->unk_010], 0, 2);
    func_0208ae6c();
}

/** Returns the playing object's status, or 4 when the provider is not
 * initialised. The message at data_02149148 reads
 * "E2003060200 ACSSND_GetStat : Not initialized.", which names the operation.
 * Evidence: the +0x08 object's vtable method at +0x28 yields the status; when
 * it is 3 and the current play slot's ACSFDR record (slot +0x08) reports a
 * nonzero state byte through func_0208c828, the status is reported as 2. Caller
 * func_0208d330 switches on the result (0..4) to decide what to do with the
 * voice. */
s32 func_0208ba58(Cri0208aba0Entry *entry)
{
    Cri0208aba0Object *object;
    s32 status;

    if (entry->unk_058 == 0) {
        func_0208b494(data_02149148);
        return 4;
    }
    object = (Cri0208aba0Object *)entry->unk_000[2];
    status = ((Cri0208aba0ObjectVtable *)object->vtable)->unk_028(object);
    if (status == 3
        && func_0208c828(entry->unk_018[entry->unk_010].unk_008) != 0)
        status = 2;
    return status;
}

/** Returns the index-th provider context, or null when unavailable. The
 * message at data_02149268 reads
 * "E2003052906 ACSSND_GetAdxt : Not initialized.", naming the operation.
 * Evidence: after the ready-flag check it also returns 0 while +0x9c equals 1
 * (`ldr r2,[r0,#156]; cmp r2,#1; moveq r0,#0; popeq`), rejects a negative
 * index and an index at or above the count at +0xa8, then forwards the +0x00
 * table entry through its vtable method at +0x40. Callers func_0208bb60
 * (0208bbcc) and func_0208bc08 (0208bc6c) hand the result to func_02087f20 and
 * func_02088040 as the provider context. */
void *func_0208bc98(Cri0208aba0Entry *entry, s32 index)
{
    Cri0208aba0Object *object;

    if (entry->unk_058 == 0) {
        func_0208b494(data_02149268);
        return 0;
    }
    if (entry->unk_09c == 1)
        return 0;
    if (index < 0 || index >= entry->unk_0a8)
        return 0;
    object = (Cri0208aba0Object *)entry->unk_000[index];
    return ((Cri0208aba0ObjectVtable *)object->vtable)->unk_040(object);
}

/** Returns the index-th AIXP context, the pause-state counterpart of
 * func_0208bc98. The message at data_021492cc reads
 * "E2003052909 ACSSND_GetAixp : Not initialized.", naming the operation.
 * Evidence: it has the same shape as func_0208bc98 but returns 0 when +0x9c
 * is zero (`cmp r2,#0; moveq r0,#0; popeq`), then applies the same index
 * checks and forwards the +0x00 table entry's vtable method at +0x40. */
void *func_0208bd34(Cri0208aba0Entry *entry, s32 index)
{
    Cri0208aba0Object *object;

    if (entry->unk_058 == 0) {
        func_0208b494(data_021492cc);
        return 0;
    }
    if (entry->unk_09c == 0)
        return 0;
    if (index < 0 || index >= entry->unk_0a8)
        return 0;
    object = (Cri0208aba0Object *)entry->unk_000[index];
    return ((Cri0208aba0ObjectVtable *)object->vtable)->unk_040(object);
}

/** Reports whether every play slot has finished. Evidence: the original walks
 * the slots as long as the count at +0xa8 is positive, calling
 * func_0208c828 on each slot's ACSFDR record (+0x18 + 12*i + 8) and stopping on
 * the first nonzero state byte; it returns 1 exactly when the loop reached the
 * count. Caller 0208c68c then invokes the +0xdc handler with mode 6, i.e. this
 * is the "all voices idle" completion test. */
s32 func_0208c758(Cri0208aba0Entry *entry)
{
    s32 i;
    s32 result = 0;

    for (i = 0; i < entry->unk_0a8; i++) {
        if (func_0208c828(entry->unk_018[i].unk_008) != 0)
            break;
    }
    if (i == entry->unk_0a8)
        result = 1;
    return result;
}

/** Creates (reinitialises) an ACSFDR record in caller-owned memory. The two
 * messages name the operation: data_0214935c reads
 * "E2003052803 ACSFDR_Create : Work pointor is NULL." and data_02149390 reads
 * "E2003091202 ACSFDR_Create : Work size is too small.". Evidence: a null
 * record or a size below sizeof(Cri0208aba0Record) (`cmp r1,#68; bcs`) logs the
 * matching message and returns 0; otherwise func_0208ca20 clears the 68-byte
 * record and the same pointer is returned. func_0208d258 stores the result as
 * the ACSFDR handle. */
Cri0208aba0Record *func_0208c7cc(Cri0208aba0Record *record, u32 size)
{
    if (record == 0) {
        func_0208b494(data_0214935c);
        return 0;
    }
    if (size < sizeof(*record)) {
        func_0208b494(data_02149390);
        return 0;
    }
    func_0208ca20(record);
    return record;
}

/** Returns the step from "from" to "to" in the units func_0208cd30 produces,
 * scaled by the caller's divisor. Evidence: the original refuses a divisor
 * that is not positive (`cmp r5,#0; ldrle r0,[pc,#40]; pople`) and returns the
 * ROM's fixed 0x00316938 word in that case; otherwise it computes
 * (func_0208cd30(record,to) - func_0208cd30(record,from)) / divisor through
 * the compiler's _s32_div_f helper. Caller func_0208c850 passes the record's
 * previous position at +0x1c as "from", the new position as "to" and its own
 * third argument as the divisor. */
s32 func_0208cab8(Cri0208aba0Record *record, s32 from, s32 to, s32 divisor)
{
    if (divisor <= 0)
        return 0x00316938;
    return (func_0208cd30(record, to) - func_0208cd30(record, from))
        / divisor;
}

/* M2-T953: provider update/teardown and the ACSSND_Pause/ACSSND_SetOutVol
 * bodies. They sit at the end of the file so already-matched callers keep
 * their relocation shape. */
extern const char data_021490e8[];
extern const char data_02149178[];
extern s32 func_0208d308(AcsvhlWork *self);
extern s8 func_0208d310(AcsvhlWork *self);
extern s32 func_0208d318(AcsvhlWork *self);
extern void func_0208d330(AcsvhlWork *self);
extern void func_0208bdc0(Cri0208aba0Entry *entry);
extern void func_0208cfdc(Cri0208aba0Object *object);

/** Per-frame update of a provider owner: when func_0208b458 reports it active,
 * runs the +0x80 hook, updates the ACSVHL work held in +0x10 (see DEC-548) if
 * func_0208d308 says it is live, updates each of the four entries through
 * func_0208b398 and finally runs the +0x88 hook. Caller func_0208b46c wraps it
 * in the lock pair. */
void func_0208b31c(Cri0208aba0Entry *owner)
{
    s32 i;

    if (func_0208b458(owner) == 0)
        return;
    if (owner->unk_080 != 0)
        owner->unk_080(owner->unk_084);
    if (func_0208d308((AcsvhlWork *)owner->unk_010) != 0)
        func_0208d330((AcsvhlWork *)owner->unk_010);
    for (i = 0; i < 4; i++) {
        if (owner->unk_000[i] != 0)
            func_0208b398(owner, owner->unk_000[i]);
    }
    if (owner->unk_088 != 0)
        owner->unk_088(owner->unk_08c);
}

/** Updates one ready entry of an active owner: clears its running total
 * (func_0208bdb0), adds the ACSVHL record length from func_0208d318 when the
 * owner's voice work is live with a nonzero state and the entry's state byte
 * is 1, then hands the total to func_0208bdc0. */
void func_0208b398(Cri0208aba0Entry *owner, Cri0208aba0Entry *entry)
{
    if (func_0208b458(owner) == 0)
        return;
    if (func_0208b8ec(entry) == 0)
        return;
    func_0208bdb0(entry);
    if (func_0208d308((AcsvhlWork *)owner->unk_010) != 0
        && func_0208d310((AcsvhlWork *)owner->unk_010) != 0
        && func_0208bac0(entry) == 1)
        func_0208bd98(entry, func_0208d318((AcsvhlWork *)owner->unk_010));
    func_0208bdc0(entry);
}

/** Tears an entry down once: if either state flag (+0x58, +0x5c) is 1 it
 * clears both, resets every slot's ACSFDR record and calls each play object's
 * vtable +0x04 method, releasing the object through func_0208cfdc unless the
 * +0x9c word is set. Caller func_0208b0c4 runs it before removing the entry. */
void func_0208b868(Cri0208aba0Entry *entry)
{
    Cri0208aba0Object *object;
    s32 i;

    if (entry->unk_058 != 1 && entry->unk_05c != 1)
        return;
    entry->unk_058 = 0;
    entry->unk_05c = 0;
    for (i = 0; i < entry->unk_0a8; i++) {
        func_0208c814(entry->unk_018[i].unk_008);
        object = entry->unk_000[i];
        if (object != 0) {
            ((Cri0208aba0ObjectVtable *)object->vtable)->unk_004(object);
            if (entry->unk_09c == 0)
                func_0208cfdc(entry->unk_000[i]);
        }
    }
}

/** ACSSND_Pause body: the not-initialised path logs data_021490e8
 * ("E2003052902 ACSSND_Pause : Not initialized."). Otherwise it passes the
 * flag to every play object's vtable +0x20 method and records it at +0x68. */
void func_0208b9ac(Cri0208aba0Entry *entry, s32 paused)
{
    Cri0208aba0Object *object;
    s32 i;

    if (entry->unk_058 == 0) {
        func_0208b494(data_021490e8);
        return;
    }
    func_0208ae60();
    for (i = 0; i < entry->unk_0a8; i++) {
        object = entry->unk_018[i].unk_000;
        ((Cri0208aba0ObjectVtable *)object->vtable)->unk_020(object, paused);
    }
    entry->unk_068 = paused;
    func_0208ae6c();
}

/** (Re)arms a play slot's ACSFDR record: sets the entry's +0xac flag, runs
 * func_0208c850 with the caller's values and the entry's +0xb8/+0xc0 words,
 * installs func_0208c7b0 with the entry as both callback triples (modes 2
 * and 5), then marks the slot state 3 and stores the caller's byte at +5. */
void func_0208c39c(Cri0208aba0Entry *entry, Cri0208aba0Slot *slot, s32 length,
    s32 slotByte, s32 start)
{
    Cri0208aba0Record *record = slot->unk_008;

    func_0208c41c(entry, 1);
    func_0208c850(record, start, entry->unk_0b8, length, entry->unk_0c0);
    func_0208ca00((Cri0208aba0Callback *)record,
        (void (*)(void *))func_0208c7b0, entry, 2);
    func_0208ca10((Cri0208aba0Callback *)record,
        (void (*)(void *))func_0208c7b0, entry, 5);
    slot->unk_004 = 3;
    slot->unk_005 = slotByte;
}

/** ACSSND_SetOutVol body: the not-initialised path logs data_02149178
 * ("E2003052903 ACSSND_SetOutVol : Not initialized."). Otherwise it stores the
 * volume at +0xc4 and, unless the current slot's state byte is 1, restarts
 * that slot through func_0208c39c with the new volume. */
void func_0208bac8(Cri0208aba0Entry *entry, s32 volume)
{
    Cri0208aba0Slot *slot;

    if (entry->unk_058 == 0) {
        func_0208b494(data_02149178);
        return;
    }
    func_0208ae60();
    slot = &entry->unk_018[entry->unk_010];
    entry->unk_0c4 = volume;
    if (slot->unk_004 != 1)
        /* The original reloads +0x10 and recomputes the slot address here
         * (second `mla`); passing `slot` drops it and breaks the match. */
        func_0208c39c(entry, &entry->unk_018[entry->unk_010], 0, 0, volume);
    func_0208ae6c();
}

/** Returns a sound entry to its initial empty state: clears the slot table,
 * both play slots byte by byte (12 `strb` per slot in the original), the +0x30
 * start block and the +0x80 hook block (func_020119c0 memset, 40 bytes each)
 * and every word up to +0xdc, except that +0xb0 starts at 30 and +0xc0 at 60.
 * Callers func_0208b4a0 (entry creation) and func_0208b4e8 (release). */
void func_0208be60(Cri0208aba0Entry *entry)
{
    s32 i;
    u8 *bytes;

    entry->unk_000[2] = 0;
    entry->unk_000[3] = 0;
    entry->unk_010 = 0;
    entry->unk_014 = 0;
    bytes = (u8 *)entry->unk_018;
    for (i = 0; i < 2; i++) {
        entry->unk_000[i] = 0;
        bytes[0] = 0;
        bytes[1] = 0;
        bytes[2] = 0;
        bytes[3] = 0;
        bytes[4] = 0;
        bytes[5] = 0;
        bytes[6] = 0;
        bytes[7] = 0;
        bytes[8] = 0;
        bytes[9] = 0;
        bytes[10] = 0;
        bytes[11] = 0;
        bytes += 12;
    }
    func_020119c0(&entry->unk_030, 0, sizeof(entry->unk_030));
    entry->unk_058 = 0;
    entry->unk_05c = 0;
    entry->unk_060 = 0;
    entry->unk_064 = 0;
    entry->unk_068 = 0;
    entry->unk_06c = 0;
    entry->unk_070 = 0;
    entry->unk_074 = 0;
    entry->unk_078 = 0;
    entry->unk_07c = 0;
    func_020119c0(&entry->unk_080, 0, 40);
    entry->unk_0a8 = 0;
    entry->unk_0ac = 0;
    entry->unk_0b0 = 30;
    entry->unk_0b4 = 0;
    entry->unk_0b8 = 0;
    entry->unk_0bc = 0;
    entry->unk_0c0 = 60;
    entry->unk_0c4 = 0;
    entry->unk_0c8 = 0;
    entry->unk_0cc = 0;
    entry->unk_0d0 = 0;
    entry->unk_0dc = 0;
    entry->unk_0d4 = 0;
    entry->unk_0d8 = 0;
}

/** Starts one play slot. Sets the +0xac flag; if the slot's object is the
 * current (+0x08) object it unpauses it through the +0x20 method when not
 * paused and +0x6c is 1, and clears +0x6c. When the slot object's +0x28
 * status is 2 and the entry is not paused, the slot's record is configured
 * from -960 with +0xb0/+0xc0 and the caller's value; otherwise it is
 * configured with zeros, reset through func_0208c8c8 and the object's +0x1c
 * method runs. Both paths install func_0208c7b0 as the mode 0/3 callbacks,
 * then the slot state becomes 1 and +5 takes the caller's mode. */
void func_0208c260(Cri0208aba0Entry *entry, Cri0208aba0Slot *slot,
    s32 value, s32 mode)
{
    Cri0208aba0Record *record = slot->unk_008;
    Cri0208aba0Object *object;

    func_0208c41c(entry, 1);
    object = (Cri0208aba0Object *)entry->unk_000[2];
    if (slot->unk_000 == object) {
        if (entry->unk_068 == 0 && entry->unk_06c == 1)
            ((Cri0208aba0ObjectVtable *)object->vtable)->unk_020(object, 0);
        entry->unk_06c = 0;
    }
    object = slot->unk_000;
    if (((Cri0208aba0ObjectVtable *)object->vtable)->unk_028(object) == 2
        && entry->unk_068 == 0) {
        func_0208c850(record, -960, entry->unk_0b0, value, entry->unk_0c0);
        func_0208ca00((Cri0208aba0Callback *)record,
            (void (*)(void *))func_0208c7b0, entry, 0);
        func_0208ca10((Cri0208aba0Callback *)record,
            (void (*)(void *))func_0208c7b0, entry, 3);
    } else {
        func_0208c850(record, -960, 0, 0, 0);
        func_0208ca00((Cri0208aba0Callback *)record,
            (void (*)(void *))func_0208c7b0, entry, 0);
        func_0208ca10((Cri0208aba0Callback *)record,
            (void (*)(void *))func_0208c7b0, entry, 3);
        func_0208c8c8(record);
        object = slot->unk_000;
        ((Cri0208aba0ObjectVtable *)object->vtable)->unk_01c(object);
    }
    slot->unk_004 = 1;
    slot->unk_005 = mode;
}

/** Advances to the next play slot. When not paused (+0x68 is 0) and +0x6c is
 * 1 it first calls the current object's (+0x08) vtable +0x20 method with 0;
 * then it saves the index at +0x14, increments +0x10 and wraps it at the slot
 * count +0xa8, and refreshes the previous (+0x0c) and current (+0x08) object
 * pointers from the slot array. */
void func_0208c4c4(Cri0208aba0Entry *entry)
{
    Cri0208aba0Object *object;

    func_0208ae60();
    if (entry->unk_068 == 0 && entry->unk_06c == 1) {
        object = entry->unk_000[2];
        ((Cri0208aba0ObjectVtable *)object->vtable)->unk_020(object, 0);
    }
    entry->unk_014 = entry->unk_010;
    if (++entry->unk_010 >= entry->unk_0a8)
        entry->unk_010 = 0;
    entry->unk_000[3] = entry->unk_018[entry->unk_014].unk_000;
    entry->unk_000[2] = entry->unk_018[entry->unk_010].unk_000;
    func_0208ae6c();
}

/** Configures an ACSFDR record: keeps the old +0x24 start in +0x28, stores the
 * new start, derives +0x04 from func_0208cab8 over the +0x1c length, stores
 * the two trailing values and clears +0x08/+0x0c. A positive divisor or
 * +0x10 value leaves the record in state 1; otherwise it enters state 2 and
 * func_0208c838 applies the start. */
void func_0208c850(Cri0208aba0Record *record, s32 start, s32 divisor,
    s32 value10, s32 value14)
{
    record->unk_028 = record->unk_024;
    record->unk_024 = start;
    record->unk_004 = func_0208cab8(record, record->unk_01c, start, divisor);
    record->unk_010 = value10;
    record->unk_014 = value14;
    record->unk_008 = 0;
    record->unk_00c = 0;
    if (divisor > 0 || value10 > 0) {
        record->unk_000 = 1;
        return;
    }
    record->unk_000 = 2;
    func_0208c838(record, start);
}

/** Per-frame step of an ACSFDR record (the counterpart of func_0208c850).
 * State 0 is idle. Every step advances the +0x08 frame counter; nothing more
 * happens until it reaches the +0x10 delay. State 1 then enters state 2 and
 * fires the first callback (func_0208cf3c). State 2 adds the +0x04 step to the
 * +0x20 accumulator, clamps it to 0..0x316938, recomputes the +0x1c level with
 * func_0208cb00 and, once the level reaches the +0x24 target in the step's
 * direction (or the step is 0), applies the target, records the frame in
 * +0x0c and enters state 3. State 3 waits +0x14 frames, then returns to
 * state 0 and fires the second callback (func_0208cf68). Caller
 * func_0208c548. */
void func_0208c8ec(Cri0208aba0Record *record)
{
    s32 state = func_0208c828(record);

    if (state == 0)
        return;
    if (++record->unk_008 < record->unk_010)
        return;
    if (state == 1) {
        state = 2;
        record->unk_000 = state;
        func_0208cf3c(record);
    }
    if (state == 2) {
        record->unk_020 += record->unk_004;
        record->unk_020 = record->unk_020 <= 0 ? 0 : record->unk_020;
        /* 0x316938 is the accumulator's full-scale ceiling; the original
         * loads it from the literal pool (no named constant survives). */
        record->unk_020 = record->unk_020 >= 0x316938 ? 0x316938
                                                      : record->unk_020;
        record->unk_01c = func_0208cb00(record, record->unk_020);
        if ((record->unk_004 > 0 && record->unk_01c >= record->unk_024)
            || (record->unk_004 < 0 && record->unk_01c <= record->unk_024)
            || record->unk_004 == 0) {
            func_0208c838(record, record->unk_024);
            record->unk_00c = record->unk_008;
            state = 3;
            record->unk_000 = state;
        }
    }
    if (state != 3)
        return;
    if (record->unk_008 - record->unk_00c < record->unk_014)
        return;
    record->unk_000 = 0;
    func_0208cf68(record);
}

/* M2-T956 work-size query and sound setup. */
extern Cri0208aba0Object *func_0208cf94(void *work, u32 size);

/* Length of one play block area: `count` blocks of `perBlock` sixteenths,
 * rounded to the 2 KiB granule plus a 36-byte header. The original adds 0x800
 * before the signed divide, so exact multiples still gain one granule. */
static inline s32 Cri0208aba0_BlockArea(s32 count, s32 perBlock)
{
    return (count * (perBlock / 16) + 0x800) / 0x800 * 0x800 + 36U;
}

/** Returns the buffer size func_0208afe8 needs for a sound created with
 * `config`. Evidence: the result starts at 0xe0 (the entry size carved by
 * func_0208afe8) and adds the same per-slot terms func_0208b4fc consumes from
 * the buffer: 16 or 12 bytes of object header, the rounded block area, 68
 * bytes for the func_0208c7cc record, 0x1800 per slot when +0x20 is set, the
 * 0x100 file-name buffer and the +0x0c offset words in AHX mode. Doubling
 * happens when +0x18 selects two slots. The state argument is unused. Called
 * by func_0208a978's wrapper with data_02148da8. */
s32 func_0208b10c(Cri0208aba0State *state, Cri0208aba0Config *config)
{
    s32 size = 0;
    s32 total = 0;

    total += sizeof(Cri0208aba0Entry);

    if (config->unk_01c != 0) {
        size += 16;
        if (config->unk_024 != 0) {
            size += config->unk_00c * (Cri0208aba0_BlockArea(config->unk_000 + 1,
                config->unk_008 / 1000 * 2500) + 5216 * sizeof(s16)) + 64;
        } else {
            size += config->unk_00c * (Cri0208aba0_BlockArea(config->unk_000 + 1,
                config->unk_008 / 1000 * (config->unk_004 * 2500))
                + config->unk_004 * 5216 * sizeof(s16)) + 64;
        }
    } else {
        size += 12;
        if (config->unk_024 != 0) {
            size += config->unk_010 * Cri0208aba0_BlockArea(config->unk_000 + 1,
                config->unk_008 / 1000 * 2500) + 5216 * sizeof(s16) + 64;
        } else {
            size += config->unk_010 * Cri0208aba0_BlockArea(config->unk_000 + 1,
                config->unk_008 / 1000 * (config->unk_004 * 2500))
                + config->unk_004 * 5216 * sizeof(s16) + 64;
        }
    }
    if (config->unk_020 != 0)
        size += 0x1800;
    size += 68;
    if (config->unk_018 != 0)
        size *= 2;
    total += size;
    total += 0x100;
    if (config->unk_01c != 0)
        total += config->unk_00c * sizeof(s32);
    return total;
}

extern const char data_02149330[];

/** Apply pending output volume and route a start request according to the
 * current and previous objects' status (+0x28), dispatching outside the lock. */
void func_0208bf54(Cri0208aba0Entry *entry, Cri0208aba0StartArgs *args)
{
    s32 start = 0;
    s32 current, previous;
    Cri0208aba0Object *object;

    if (!entry->unk_058) {
        func_0208b494(data_02149330);
        return;
    }
    func_0208ae60();
    current = entry->unk_0bc;
    if (current < 0) {
        previous = -current;
        current = 0;
    } else {
        previous = 0;
    }
    if (entry->unk_0d8 == 1) {
        entry->unk_0c4 = entry->unk_0d4;
        entry->unk_0d4 = 0;
        entry->unk_0d8 = 0;
    }
    if (entry->unk_064) {
        func_0208c4c4(entry);
        object = entry->unk_018[entry->unk_014].unk_000;
        if (((Cri0208aba0ObjectVtable *)object->vtable)->unk_028(object))
            func_0208c260(entry, &entry->unk_018[entry->unk_014], previous, 2);
        object = entry->unk_018[entry->unk_014].unk_000;
        if (((Cri0208aba0ObjectVtable *)object->vtable)->unk_028(object) == 2)
            func_0208c1b4(entry, &entry->unk_018[entry->unk_010], current, 0);
        else
            func_0208c1b4(entry, &entry->unk_018[entry->unk_010], 0, 0);
        start = 1;
    } else {
        object = entry->unk_000[2];
        if (((Cri0208aba0ObjectVtable *)object->vtable)->unk_028(object)) {
            func_0208c260(entry, &entry->unk_018[entry->unk_010], 0, 1);
        } else {
            func_0208c1b4(entry, &entry->unk_018[entry->unk_010], 0, 0);
            start = 1;
        }
    }
    func_0208ae6c();
    if (start == 1) {
        func_0208c6c0(entry, &entry->unk_018[entry->unk_010]);
        func_0208c0fc(entry, args);
    }
}

extern double func_0201b27c(double x);
extern double func_0201b8d4(double x);
extern double func_0201ba48(double x);
extern double func_0201ba54(double x);
extern double func_0201ba60(double x);
extern double func_0201ba6c(double base, double exponent);

enum { FADE_MAX = 3238200, VOLUME_MIN = -960 };

/** Convert the bounded fade accumulator to volume using the record's curve.
 * Keep the original single-precision rounding around double math calls. */
s32 func_0208cb00(Cri0208aba0Record *record, s32 level)
{
    float volume, fraction;
    if (level == 0)
        return VOLUME_MIN;
    if (level == FADE_MAX)
        return 0;

    switch (record->unk_018) {
    default:
    case 0:
        volume = 200.0 * func_0201ba60((float)level / FADE_MAX);
        break;
    case 1:
        volume = -960.0f + 960.0f * ((float)level / FADE_MAX);
        break;
    case 2:
        fraction = func_0201b8d4(1.5707964f * level / FADE_MAX);
        volume = 200.0 * func_0201ba60(FADE_MAX * fraction / FADE_MAX);
        break;
    case 3:
        fraction = 1.0f - (float)func_0201b27c(1.5707964f * level / FADE_MAX);
        volume = 200.0 * func_0201ba60(FADE_MAX * fraction / FADE_MAX);
        break;
    case 4:
        fraction = func_0201ba60(960.0);
        fraction = fraction * (FADE_MAX - level) / FADE_MAX;
        volume = 0.0f - (float)func_0201ba6c(10.0, fraction);
        break;
    }
    volume = volume > VOLUME_MIN ? volume : VOLUME_MIN;
    volume = volume < 0.0f ? volume : 0.0f;
    return (s32)volume;
}

/** Map volume back to a fade accumulator, preserving exact endpoints for
 * the step calculation in the record update. */
s32 func_0208cd30(Cri0208aba0Record *record, s32 value)
{
    float level, fraction;
    if (value == 0)
        return FADE_MAX;
    if (value == VOLUME_MIN)
        return 0;

    switch (record->unk_018) {
    default:
    case 0:
        level = FADE_MAX * (float)func_0201ba6c(10.0, value / 200.0f);
        break;
    case 1:
        level = FADE_MAX * ((value + 960) / 960.0f);
        break;
    case 2:
        fraction = FADE_MAX * (float)func_0201ba6c(10.0, value / 200.0f) / FADE_MAX;
        level = FADE_MAX * ((float)func_0201ba54(fraction) / 1.5707964f);
        break;
    case 3:
        fraction = FADE_MAX * (float)func_0201ba6c(10.0, value / 200.0f) / FADE_MAX;
        level = FADE_MAX * ((float)func_0201ba48(1.0f - fraction) / 1.5707964f);
        break;
    case 4:
        fraction = func_0201ba60(960.0);
        level = FADE_MAX * (float)func_0201ba60(-value) / fraction;
        break;
    }
    level = level > 0.0f ? level : 0.0f;
    level = level < FADE_MAX ? level : FADE_MAX;
    return (s32)level;
}

extern const char data_02148f68[], data_02148f98[], data_02148fd0[];
extern const char data_02149008[], data_02149044[];

/** Set up one or two slots in the caller's work buffer. The size must come
 * from the matching configuration since the final check follows setup. */
s32 func_0208b4fc(Cri0208aba0Entry *entry, Cri0208aba0Config *config,
    u8 *buffer, s32 size)
{
    s32 bytes; u32 i;
    s32 used = 0;
    Cri0208aba0Object *object;

    if (entry->unk_058 == 1 || entry->unk_05c == 1) {
        func_0208b494(data_02148f68);
        return 0;
    }
    func_0208be60(entry);
    entry->unk_05c = 1;
    *(Cri0208aba0Config *)&entry->unk_080 = *config;
    s32 args[3] = {0};
    args[0] = config->unk_004;
    if (config->unk_01c == 1)
        args[1] = config->unk_00c;
    else
        args[1] = 1;
    args[2] = config->unk_024;
    if (config->unk_018 == 1) {
        entry->unk_064 = 1;
        entry->unk_0a8 = 2;
    } else {
        entry->unk_064 = 0;
        entry->unk_0a8 = 1;
    }
    for (i = 0; (s32)i < entry->unk_0a8; i++) {
        if (config->unk_01c == 0) {
            object = func_0208cf94(buffer + used, 12);
            entry->unk_000[i] = object;
            if (!object) {
                func_0208b494(data_02148f98);
                func_0208b868(entry);
                return 0;
            }
            s32 pos = used + 12;
            if (config->unk_024 != 0) {
                bytes = config->unk_010 * Cri0208aba0_BlockArea(config->unk_000 + 1,
                    config->unk_008 / 1000 * 2500) + 5216 * sizeof(s16) + 64;
            } else {
                bytes = config->unk_010 * Cri0208aba0_BlockArea(config->unk_000 + 1,
                    config->unk_008 / 1000 * (config->unk_004 * 2500))
                    + config->unk_004 * 5216 * sizeof(s16) + 64;
            }
            if (!((Cri0208aba0ObjectVtable *)object->vtable)->unk_000(
                    object, args, buffer + pos, bytes)) {
                func_0208b494(data_02148fd0);
                func_0208b868(entry);
                return 0;
            }
            used = pos + bytes;
            ((Cri0208aba0Slot *)((u8 *)entry + i * 12 + 24))->unk_000 = entry->unk_000[i];
        }
        ((Cri0208aba0Slot *)((u8 *)entry + i * 12 + 24))->unk_008 = func_0208c7cc((Cri0208aba0Record *)(buffer + used), 68);
        if (!((Cri0208aba0Slot *)((u8 *)entry + i * 12 + 24))->unk_008) {
            func_0208b494(data_02149008);
            func_0208b868(entry);
            return 0;
        }
        used += 68;
    }
    s32 offset = used;
    entry->unk_010 = 0;
    entry->unk_000[2] = entry->unk_018[entry->unk_010].unk_000;
    if (config->unk_020 == 1) {
        entry->unk_074 = (s32)(buffer + offset);
        offset += entry->unk_0a8 * 0x1800;
    }
    entry->unk_078 = (s32)(buffer + offset);
    entry->unk_030.unk_004 = (char *)entry->unk_078;
    offset += 0x100;
    if (config->unk_01c == 1) {
        entry->unk_0c8 = buffer + offset;
        offset += config->unk_00c * sizeof(s32);
        func_020119c0(entry->unk_0c8, 0, config->unk_00c * sizeof(s32));
    }
    if (offset > size) {
        func_0208b494(data_02149044);
        func_0208b868(entry);
        return 0;
    }
    entry->unk_058 = 1;
    entry->unk_05c = 0;
    return 1;
}
