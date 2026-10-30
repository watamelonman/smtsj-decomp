/* CRI record helpers and sequence wrappers at 0x0208093c.
 *
 * Field offsets and the 0x48-byte record size come from the delinked ARM
 * instructions in this unit (0208093c..020815b0). No public CRI/ADX source
 * matching these wrappers was identified, so the configured func_ symbols are
 * retained and the record fields stay mostly opaque. */
#include "types.h"

/* Two-word byte range consumed by func_020812dc (`ldm r4,{r1,r2}` at 02081334). */
typedef struct Cri0208093cRange {
    s32 offset; /* +0x00: source byte address passed to func_020119a0 (memcpy) */
    s32 length; /* +0x04: byte count; non-positive counts are ignored */
} Cri0208093cRange;

/* The +0x38 word is called with the +0x3c context and status -3 (02080ed0);
 * the installers below only store it, while the ring-buffer helpers invoke it
 * as callback(+0x3c, -3), so the argument names stay generic. */
typedef void (*Cri0208093cCallback)(void *context, int status);

/* The +0x40 word receives the range pointer in mode 1 of func_02081130
 * (`ldr r2,[r5,#0x40]` then `mov r1,r4; blx r2`). */
typedef void (*Cri0208093cRangeCallback)(void *context, Cri0208093cRange *range);

/* 72-byte object; func_02080cc0 clears sizeof(record) bytes at 02080cf8.
 * The +0x28..+0x2f bytes are flag/output storage (0208095c writes them one by
 * one) but 02080f8c and 020812dc add/subtract whole words at +0x28 and +0x2c,
 * so those are reached through FIELD(). Fields +0x18/+0x1c/+0x20 and +0x38 are
 * aliased: 020809b8 uses +0x18/+0x1c/+0x20 as input pointer/count/output
 * pointer and +0x38 as its last coefficient halfword, while the ring-buffer
 * helpers use +0x18/+0x1c/+0x20 as position/base/capacity and +0x38 as the
 * callback pointer. */
typedef struct Cri0208093cRecord {
    u32 unknown_00; /* +0x00: func_02080c04 installs data_02146378 */
    u32 handle;     /* +0x04: zero is reported as an invalid handle (02080cc0, 02080d44) */
    void *value;    /* +0x08: returned when the handle is valid (ldrne r0, [r0, #8]) */
    s32 state;  /* +0x0c: 0 idle, 1 started (0208093c), 2 active (020809b8), 3 finished (02080988) */
    s32 result; /* +0x10: returned by 0208099c; 020809b8 stores a helper result here */
    s32 field_14; /* +0x14: mode 0 buffer position (02080f8c, 020812dc) */
    s32 field_18; /* +0x18: mode 1 buffer position (02080f8c, 020812dc); aliases the decoder input pointer in 020809b8 */
    s32 field_1c; /* +0x1c: buffer base address (02081130); aliases the decoder input count in 020809b8 */
    s32 field_20; /* +0x20: buffer capacity, zero reported (02080f8c/020812dc); aliases the decoder output pointer in 020809b8 */
    s32 field_24; /* +0x24: mode-independent headroom (02080f8c, 020812dc) */
    u8 unk_28[8];  /* +0x28: eight bytes cleared by 0208095c */
    s32 field_30;  /* +0x30: mode 1 counter (02080e30 clears it, 020812dc subtracts) */
    s16 field_34;  /* +0x34: first halfword of the decoder state passed to 020809b8 */
    s16 field_36;  /* +0x36: decoder coefficient */
    Cri0208093cCallback callback; /* +0x38: invoked as callback(+0x3c, -3) */
    void *callback_context;       /* +0x3c */
    Cri0208093cRangeCallback range_callback; /* +0x40: mode 1 range hook */
    void *range_callback_context;            /* +0x44 */
} Cri0208093cRecord;

/* Bss word cleared by the pool reset at 0208073c; 020809a4 writes 1 to it. */
extern int data_021734f0;
/* Data object whose address 02080aac forwards; 02081718 tail-calls 0208228c. */
extern u8 data_021463a8[];
/* Record tag installed at +0x00 by func_02080c04 (str r3,[r5,lr] at 02080c54). */
extern u8 data_02146378[];

/* Pool refcount and the 24-slot (24 * 0x48 = 0x6c0 byte) record pool it guards. */
extern int data_021735e4;
extern u32 data_021735e8[];

/* Diagnostic code/message strings referenced by the validators below; the
 * delinked relocations name these data_ symbols directly. */
extern const char data_021463b4[], data_021463c0[];
extern const char data_021463dc[], data_021463e8[];
extern const char data_02146408[], data_02146414[];
extern const char data_02146430[], data_0214643c[];
extern const char data_0214645c[], data_02146468[];
extern const char data_02146484[], data_02146490[];
extern const char data_021464b0[], data_021464bc[];
extern const char data_021464d8[], data_021464e4[];
extern const char data_02146504[], data_02146510[];
extern const char data_0214652c[], data_02146538[];
extern const char data_02146558[], data_02146564[];
extern const char data_02146580[], data_0214658c[];
extern const char data_021465ac[], data_021465b8[];
extern const char data_021465d0[], data_021465dc[];
extern const char data_021465f8[], data_02146604[];
extern const char data_02146624[], data_02146630[];
extern const char data_0214664c[], data_02146658[];
extern const char data_02146678[], data_02146684[];
extern const char data_0214669c[], data_021466a8[];
extern const char data_021466c4[], data_021466d0[];

extern void func_02081718(void *object);
extern void func_02081f9c(void);
extern void func_02081fc4(void);
extern void func_02081fec(void);
extern void func_02081ff8(void);
extern void func_02080b14(void);
extern void func_02080b84(void);
extern void func_02080cc0(Cri0208093cRecord *record);
extern void func_02081130(Cri0208093cRecord *record, int mode, Cri0208093cRange *range);
extern Cri0208093cRecord *func_02080c04(void *object, int arg1, int arg2);
extern void *func_02080d44(Cri0208093cRecord *record);
extern void func_02080dc4(Cri0208093cRecord *record, Cri0208093cCallback callback, void *context);
extern void func_02080e30(Cri0208093cRecord *record);
extern int func_02080ed0(Cri0208093cRecord *record, int mode);
extern void func_020812dc(Cri0208093cRecord *record, int mode, Cri0208093cRange *range);

extern void *func_020119c0(void *destination, int value, u32 size);
extern void func_020119a0(void *destination, const void *source, u32 size);
extern char *func_0208d68c(char *destination, u32 size, const char *source);
extern char *func_0208d6b0(char *destination, u32 size, const char *source);
extern void func_02080ac0(const char *code, const char *message);
extern void func_02080f8c(Cri0208093cRecord *record, int mode, int length, Cri0208093cRange *range);
extern int func_020814c0(Cri0208093cRecord *record, int mode, int length, int *out);

/* ADX-style decoder entry points: the call sites pass the input pointer/count,
 * output pointer, the 0x28 coefficient state and its five tail halfwords
 * (0x30, 0x32, 0x34, 0x36, 0x38 at 020809b8..02080a7c). Only the argument
 * positions are established here. */
extern s32 func_0207b784(s16 *input, s32 count, s16 *output, s16 *state,
                         s16 a, s16 b, s16 *c, s16 d, s16 e);
extern s32 func_0207c0dc(s16 *input, s32 count, s16 *output, s16 *state,
                         s32 a, s16 *b, s16 c, s16 d, s16 *e, s16 f, s16 g);

/** Move an idle record to the started state; a non-idle record is returned untouched (0208093c..02080950). */
void func_0208093c(Cri0208093cRecord *record)
{
    if (record->state != 0) {
        return;
    }
    record->result = 0;
    record->state = 1;
}

/** Reset the state word and the eight flag bytes at +0x28 (eight `strb` at 02080960..02080978). */
void func_0208095c(Cri0208093cRecord *record)
{
    record->state = 0;
    record->unk_28[0] = 0;
    record->unk_28[1] = 0;
    record->unk_28[2] = 0;
    record->unk_28[3] = 0;
    record->unk_28[4] = 0;
    record->unk_28[5] = 0;
    record->unk_28[6] = 0;
    record->unk_28[7] = 0;
}

/** Return a record from state 3 to idle; other states are left untouched (02080988..02080994). */
void func_02080988(Cri0208093cRecord *record)
{
    if (record->state == 3) {
        record->state = 0;
    }
}

/** Read the result word at +0x10 (ldr r0, [r0, #16] at 0208099c). */
s32 func_0208099c(Cri0208093cRecord *record)
{
    return record->result;
}

/** Set the bss word data_021734f0 to 1 (ldr/mov/str at 020809a4..020809ac). */
void func_020809a4(void)
{
    data_021734f0 = 1;
}

/** Decode one block on a record in the active state: state 1 becomes 2, any
 * other state below 2 returns, then the +0x14 selector chooses the 9-argument
 * func_0207b784 (selector 1) or the 11-argument func_0207c0dc (otherwise).
 * The decoder result lands in +0x10; an odd result of the second decoder sets
 * data_021734f0 through func_020809a4, and the record always ends in state 3.
 * Evidence: state tests at 020809c4..020809e0, the selector branch at
 * 020809e4..020809ec, the `% 2 == 1` test at 02080a80..02080a98, and the
 * final `mov r0,#3; str r0,[r4,#0xc]` at 02080a9c..02080aa0. */
void func_020809b8(Cri0208093cRecord *record)
{
    if (record->state == 1) {
        record->state = 2;
    }
    if (record->state != 2) {
        return;
    }
    if (FIELD(s32, record, 0x14) == 1) {
        record->result = func_0207b784((s16 *)record->field_18, record->field_1c,
                                       (s16 *)record->field_20, (s16 *)record->unk_28,
                                       FIELD(s16, record, 0x30), FIELD(s16, record, 0x32),
                                       &record->field_34, record->field_36,
                                       FIELD(s16, record, 0x38));
    } else {
        record->result = func_0207c0dc((s16 *)record->field_18, record->field_1c,
                                       (s16 *)record->field_20, (s16 *)record->unk_28,
                                       record->field_24, (s16 *)&record->unk_28[4],
                                       FIELD(s16, record, 0x30), FIELD(s16, record, 0x32),
                                       &record->field_34, record->field_36,
                                       FIELD(s16, record, 0x38));
        if (record->result % 2 == 1) {
            func_020809a4();
        }
    }
    record->state = 3;
}

/** Tail-call func_02081718 with the address of data_021463a8 (02080aac..02080ab4). */
void func_02080aac(void)
{
    func_02081718(data_021463a8);
}

/** Report a diagnostic: concatenate the error code and its message into a
 * 64-byte stack buffer with func_0208d68c (strcpy) and func_0208d6b0 (strcat),
 * then hand the text to func_02081718 (02080ac0..02080ab8). Every caller in
 * this unit passes one "E20040902NN" code (data_021463b4, ...) and one
 * " : ..." message (data_021463c0, ...). */
void func_02080ac0(const char *code, const char *message)
{
    char buffer[64];
    func_0208d68c(buffer, sizeof(buffer), code);
    func_0208d6b0(buffer, sizeof(buffer), message);
    func_02081718(buffer);
}

/** Run the observed call sequence 02081f9c, 02081fec, func_02080b14, 02081ff8. */
void func_02080afc(void)
{
    func_02081f9c();
    func_02081fec();
    func_02080b14();
    func_02081ff8();
}

/** Run the observed call sequence 02081fec, func_02080b84, 02081ff8, 02081fc4. */
void func_02080b6c(void)
{
    func_02081fec();
    func_02080b84();
    func_02081ff8();
    func_02081fc4();
}

/** Acquire the 24-slot record pool: the first reference clears the whole
 * 0x6c0-byte pool at data_021735e8 with __builtin__clear (54 stores of eight
 * zero words), every reference then increments data_021735e4
 * (02080b14..02080b50). */
void func_02080b14(void)
{
    if (data_021735e4 == 0) {
        __builtin__clear(data_021735e8, 0x6c0);
    }
    data_021735e4++;
}

/** Release the record pool: decrement data_021735e4 and, when the last
 * reference goes away, clear the same 0x6c0 bytes at data_021735e8 with
 * __builtin__clear (02080b84..02080bc0). */
void func_02080b84(void)
{
    if (--data_021735e4 != 0) {
        return;
    }
    __builtin__clear(data_021735e8, 0x6c0);
}

/** Claim a pool slot and build a record, bracketed by 02081fec/02081ff8 (02080bd0..02080bec). */
Cri0208093cRecord *func_02080bd0(void *object, int arg1, int arg2)
{
    Cri0208093cRecord *created;
    func_02081fec();
    created = func_02080c04(object, arg1, arg2);
    func_02081ff8();
    return created;
}

/** Claim the first free slot in the 24-record pool and initialise it: the scan
 * tests each +4 handle and returns null when all 24 are busy (02080c08..02080c34).
 * The claimed slot gets handle 1, the data_02146378 tag, the three constructor
 * arguments at +0x1c/+0x20/+0x24, the anonymous 0x0212ec54 word at +0x08, and
 * func_02080aac/record as the +0x38/+0x3c callback pair before func_02080e30
 * resets the state. Evidence: the 24-iteration loop at 02080c10..02080c34,
 * the literal pool at 02080c94..02080ca0 and the tail call at 02080c88. */
Cri0208093cRecord *func_02080c04(void *object, int arg1, int arg2)
{
    int index;
    Cri0208093cRecord *record = (Cri0208093cRecord *)data_021735e8;

    for (index = 0; index < 24; index++, record++) {
        if (record->handle == 0) {
            break;
        }
    }
    if (index == 24) {
        record = 0;
    } else {
        record = (Cri0208093cRecord *)data_021735e8 + index;
        record->handle = 1;
        record->unknown_00 = (u32)data_02146378;
        record->field_1c = (s32)object;
        record->field_20 = arg1;
        record->field_24 = arg2;
        record->value = (void *)0x0212ec54;
        record->callback = (Cri0208093cCallback)func_02080aac;
        record->callback_context = record;
        record->range_callback = 0;
        record->range_callback_context = 0;
        func_02080e30(record);
    }
    return record;
}

/** Bracket a func_02080cc0(record) call with 02081fec and 02081ff8 (02080ca4..02080cb4). */
void func_02080ca4(Cri0208093cRecord *record)
{
    func_02081fec();
    func_02080cc0(record);
    func_02081ff8();
}

/** Reset a valid record: a null record reports E2004090201 and a zero +4
 * handle reports E2004090202; otherwise clear all 0x48 bytes with
 * func_020119c0 (memset) and zero the +4 handle again (02080cc0..02080d08). */
void func_02080cc0(Cri0208093cRecord *record)
{
    if (record == 0) {
        func_02080ac0(data_021463b4, data_021463c0);
        return;
    }
    if (record->handle == 0) {
        func_02080ac0(data_021463dc, data_021463e8);
        return;
    }
    func_020119c0(record, 0, sizeof(*record));
    record->handle = 0;
}

/** Read the +8 value of a valid record: a null record reports E2004090203 and
 * a zero +4 handle reports E2004090204, both returning null; otherwise the
 * word at +8 is returned unchanged (02080d44..02080d70). */
void *func_02080d44(Cri0208093cRecord *record)
{
    if (record == 0) {
        func_02080ac0(data_02146408, data_02146414);
        return 0;
    }
    if (record->handle != 0) {
        return record->value;
    }
    func_02080ac0(data_02146430, data_0214643c);
    return 0;
}

/** Read the record's +8 word between 02081fec and 02081ff8; zero when the record is invalid (02080d20..02080d40). */
void *func_02080d20(Cri0208093cRecord *record)
{
    void *value;
    func_02081fec();
    value = func_02080d44(record);
    func_02081ff8();
    return value;
}

/** Install the +0x38 callback and +0x3c context on a valid record: a null
 * record reports E2004090205 and a zero +4 handle reports E2004090206,
 * otherwise the two words are stored unchanged (02080dc4..02080df0). */
void func_02080dc4(Cri0208093cRecord *record, Cri0208093cCallback callback, void *context)
{
    if (record == 0) {
        func_02080ac0(data_0214645c, data_02146468);
        return;
    }
    if (record->handle != 0) {
        record->callback = callback;
        record->callback_context = context;
        return;
    }
    func_02080ac0(data_02146484, data_02146490);
}

/** Install the +0x38 callback and +0x3c context between 02081fec and 02081ff8 (02080d98..02080db8). */
void func_02080d98(Cri0208093cRecord *record, Cri0208093cCallback callback, void *context)
{
    func_02081fec();
    func_02080dc4(record, callback, context);
    func_02081ff8();
}

/** Reset the record through func_02080e30 between 02081fec and 02081ff8 (02080e14..02080e28). */
void func_02080e14(Cri0208093cRecord *record)
{
    func_02081fec();
    func_02080e30(record);
    func_02081ff8();
}

/** Reset a valid record before decoding: state +0x0c becomes 0, the +0x10
 * result is copied from +0x20, +0x14 and +0x18 are cleared, and the four words
 * at +0x28/+0x2c/+0x30/+0x34 are zeroed. A null record reports
 * E2004090207 and a zero +4 handle reports E2004090208 (02080e30..02080e90). */
void func_02080e30(Cri0208093cRecord *record)
{
    if (record == 0) {
        func_02080ac0(data_021464b0, data_021464bc);
        return;
    }
    if (record->handle == 0) {
        func_02080ac0(data_021464d8, data_021464e4);
        return;
    }
    record->state = 0;
    record->result = record->field_20;
    record->field_14 = 0;
    record->field_18 = 0;
    FIELD(s32, record, 0x28) = 0;
    FIELD(s32, record, 0x2c) = 0;
    record->field_30 = 0;
    FIELD(s32, record, 0x34) = 0;
}

/** Read one of the record's counters selected by mode between 02081fec and 02081ff8 (02080ea4..02080ec4). */
int func_02080ea4(Cri0208093cRecord *record, int mode)
{
    int value;
    func_02081fec();
    value = func_02080ed0(record, mode);
    func_02081ff8();
    return value;
}

/** Read a record counter by mode: mode 1 returns the +0x0c state, mode 0 the
 * +0x10 result, and every other mode calls the +0x38 callback with the +0x3c
 * context and status -3 then returns 0. A null record reports E2004090209
 * (" : NULL pointer is passed.") and a zero +4 handle reports E2004090210
 * (" : Specified handle is invalid.") (02080ed0..02080f44). */
int func_02080ed0(Cri0208093cRecord *record, int mode)
{
    if (record == 0) {
        func_02080ac0(data_02146504, data_02146510);
        return 0;
    }
    if (record->handle == 0) {
        func_02080ac0(data_0214652c, data_02146538);
        return 0;
    }
    if (mode == 1) {
        return record->state;
    }
    if (mode == 0) {
        return record->result;
    }
    if (record->callback != 0) {
        record->callback(record->callback_context, -3);
    }
    return 0;
}

/** Preserve (record, mode, length, range) across func_02081fec, forward them to
 * func_02080f8c, then call func_02081ff8 (02080f58..02080f78). */
void func_02080f58(Cri0208093cRecord *record, int mode, int length, Cri0208093cRange *range)
{
    func_02081fec();
    func_02080f8c(record, mode, length, range);
    func_02081ff8();
}

/** Describe the readable part of the ring buffer as one range: mode 0 uses the
 * +0x14 position and +0x10 result, mode 1 the +0x18 position and +0x0c state,
 * clamping the byte count to the free space (+0x20 minus position plus +0x24)
 * and to the caller's length. The chosen range starts at +0x1c plus the
 * position; the position then advances modulo +0x20 and the matching counter
 * (+0x10/+0x28 for mode 0, +0x0c/+0x30 for mode 1) is adjusted by the count.
 * Any other mode clears the range and reports status -3 through +0x38/+0x3c.
 * A null record reports E2004090211 (" : NULL pointer is passed."), a zero +4
 * handle E2004090212 (" : Specified handle is invalid.") and a zero +0x20
 * capacity E2004090219 (" : Illegal buffer size.") (02080f8c..02081108). */
void func_02080f8c(Cri0208093cRecord *record, int mode, int length, Cri0208093cRange *range)
{
    s32 count;
    s32 room;

    if (record == 0) {
        func_02080ac0(data_02146558, data_02146564);
        return;
    }
    if (record->handle == 0) {
        func_02080ac0(data_02146580, data_0214658c);
        return;
    }
    if (record->field_20 == 0) {
        func_02080ac0(data_021465ac, data_021465b8);
        return;
    }
    if (mode == 0) {
        room = record->field_20 - record->field_14 + record->field_24;
        count = record->result;
        if (count >= room) {
            count = room;
        }
        range->length = count;
        if (count >= length) {
            count = length;
        }
        range->length = count;
        range->offset = record->field_1c + record->field_14;
        record->field_14 = (record->field_14 + range->length) % record->field_20;
        record->result -= range->length;
        FIELD(s32, record, 0x28) += range->length;
        return;
    }
    if (mode == 1) {
        room = record->field_20 - record->field_18 + record->field_24;
        count = record->state;
        if (count >= room) {
            count = room;
        }
        range->length = count;
        if (count >= length) {
            count = length;
        }
        range->length = count;
        range->offset = record->field_1c + record->field_18;
        record->field_18 = (record->field_18 + range->length) % record->field_20;
        record->state -= range->length;
        record->field_30 += range->length;
        return;
    }
    range->length = 0;
    range->offset = 0;
    if (record->callback != 0) {
        record->callback(record->callback_context, -3);
    }
}

/** Forward the three arguments unchanged to func_02081130 (ldr ip/bx ip at 02081124..0208112c). */
void func_02081124(Cri0208093cRecord *record, int mode, Cri0208093cRange *range)
{
    func_02081130(record, mode, range);
}

/** Submit a source range to the record's ring buffer. In mode 1 the +0x40
 * range callback runs first, then func_020119a0 copies the part that fits
 * before the wrap point and the wrapped tail back to the buffer start; the
 * +0x0c state and +0x34 counter advance by the range length. Mode 0 only
 * advances the +0x10 result and +0x2c counter. Any other mode clears the range
 * and reports status -3 through +0x38/+0x3c. A null record reports
 * E2004090213 (" : NULL pointer is passed.") and a zero +4 handle reports
 * E2004090214 (" : Specified handle is invalid."); non-positive lengths and
 * null source addresses are ignored (02081130..0208129c). */
void func_02081130(Cri0208093cRecord *record, int mode, Cri0208093cRange *range)
{
    s32 diff;
    s32 count;
    s32 end;

    if (record == 0) {
        func_02080ac0(data_021465d0, data_021465dc);
        return;
    }
    if (record->handle == 0) {
        func_02080ac0(data_021465f8, data_02146604);
        return;
    }
    if (range->length <= 0) {
        return;
    }
    if (range->offset == 0) {
        return;
    }
    if (mode == 1) {
        if (record->range_callback != 0) {
            record->range_callback(record->range_callback_context, range);
        }
        diff = range->offset - record->field_1c;
        if (diff < record->field_24) {
            count = range->length;
            if (count >= record->field_24 - diff) {
                count = record->field_24 - diff;
            }
            func_020119a0((void *)(record->field_1c + (record->field_20 + diff)),
                          (void *)range->offset, count);
        }
        diff = range->offset - record->field_1c;
        end = range->length + diff;
        if (end > record->field_20) {
            count = range->length;
            if (count >= end - record->field_20) {
                count = end - record->field_20;
            }
            func_020119a0((void *)record->field_1c,
                          (void *)(record->field_1c + (end - count)), count);
        }
        func_02081fec();
        record->state += range->length;
        FIELD(s32, record, 0x34) += range->length;
        func_02081ff8();
        return;
    }
    if (mode == 0) {
        func_02081fec();
        record->result += range->length;
        FIELD(s32, record, 0x2c) += range->length;
        func_02081ff8();
        return;
    }
    func_02081fec();
    range->length = 0;
    range->offset = 0;
    func_02081ff8();
    if (record->callback != 0) {
        record->callback(record->callback_context, -3);
    }
}

/** Advance the record by a byte range through func_020812dc between 02081fec and 02081ff8 (020812b0..020812d0). */
void func_020812b0(Cri0208093cRecord *record, int mode, Cri0208093cRange *range)
{
    func_02081fec();
    func_020812dc(record, mode, range);
    func_02081ff8();
}

/** Validate one decoded range against the ring buffer. Mode 0 compares the
 * +0x14 position with the source offset modulo the +0x20 capacity; on a match
 * the position is stored and +0x10 advances, otherwise the +0x38 callback
 * reports status -3. Mode 1 does the same with +0x18 and +0x0c. Both modes
 * finally subtract the range length from +0x28 (mode 0) or +0x30 (mode 1).
 * Any other mode clears the range and reports status -3. A null record reports
 * E2004090215 (" : NULL pointer is passed."), a zero +4 handle E2004090216
 * (" : Specified handle is invalid.") and a zero +0x20 capacity E2004090220
 * (" : Illegal buffer size.") (020812dc..0208144c). */
void func_020812dc(Cri0208093cRecord *record, int mode, Cri0208093cRange *range)
{
    s32 first;
    s32 second;

    if (record == 0) {
        func_02080ac0(data_02146624, data_02146630);
        return;
    }
    if (record->handle == 0) {
        func_02080ac0(data_0214664c, data_02146658);
        return;
    }
    if (record->field_20 == 0) {
        func_02080ac0(data_02146678, data_02146684);
        return;
    }
    if (range->length <= 0) {
        return;
    }
    if (range->offset == 0) {
        return;
    }
    if (mode == 0) {
        first = (record->field_14 + record->field_20 - range->length) % record->field_20;
        second = (range->offset - record->field_1c) % record->field_20;
        if (first == second) {
            record->field_14 = first;
            record->result += range->length;
        } else if (record->callback != 0) {
            record->callback(record->callback_context, -3);
        }
        FIELD(s32, record, 0x28) -= range->length;
        return;
    }
    if (mode == 1) {
        first = (record->field_18 + record->field_20 - range->length) % record->field_20;
        second = (range->offset - record->field_1c) % record->field_20;
        if (first == second) {
            record->field_18 = first;
            record->state += range->length;
        } else if (record->callback != 0) {
            record->callback(record->callback_context, -3);
        }
        record->field_30 -= range->length;
        return;
    }
    range->length = 0;
    range->offset = 0;
    if (record->callback != 0) {
        record->callback(record->callback_context, -3);
    }
}

/** Preserve (record, mode, length, out-length) across func_02081fec, forward
 * them to func_020814c0, call func_02081ff8, and return its result: 1 when the
 * requested length was satisfied, otherwise 0 (02081484..020814b8). */
int func_02081484(Cri0208093cRecord *record, int mode, int length, int *out)
{
    int result;

    func_02081fec();
    result = func_020814c0(record, mode, length, out);
    func_02081ff8();
    return result;
}

/** Return how many bytes of the requested length are currently available and
 * store that count through the fourth argument. Mode 0 derives the count from
 * the +0x10 result, mode 1 from the +0x0c state, in both cases capped by the
 * +0x20 capacity plus +0x24 headroom minus the +0x14/+0x18 position and by the
 * requested length. Any other mode reports status -3 through +0x38/+0x3c and
 * returns 0. The result is 1 only when the available count equals the request.
 * A null record reports E2004090217 (" : NULL pointer is passed.") and a zero
 * +4 handle E2004090218 (" : Specified handle is invalid.") (020814c0..0208159c). */
int func_020814c0(Cri0208093cRecord *record, int mode, int length, int *out)
{
    s32 count;

    if (record == 0) {
        func_02080ac0(data_0214669c, data_021466a8);
        return 0;
    }
    if (record->handle == 0) {
        func_02080ac0(data_021466c4, data_021466d0);
        return 0;
    }
    if (mode == 0) {
        s32 room = record->field_20 - record->field_14 + record->field_24;

        count = record->result;
        if (count >= room) {
            count = room;
        }
        if (count >= length) {
            count = length;
        }
    } else if (mode == 1) {
        s32 room = record->field_20 - record->field_18 + record->field_24;

        count = record->state;
        if (count >= room) {
            count = room;
        }
        if (count >= length) {
            count = length;
        }
    } else {
        count = 0;
        if (record->callback != 0) {
            record->callback(record->callback_context, -3);
        }
    }
    *out = count;
    return count == length;
}
