/* CRI record helpers and sequence wrappers at 0x0208093c.
 *
 * Field offsets and the 0x48-byte record size come from the delinked ARM
 * instructions in this unit (0208093c..020815b0). No public CRI/ADX source
 * matching these wrappers was identified, so the configured func_ symbols are
 * retained and the record fields stay mostly opaque. */
#include "types.h"

/* The +0x38 word is called with the +0x3c context and status -3 (02080ed0);
 * the callers below only install it, so the argument names stay generic. */
typedef void (*Cri0208093cCallback)(void *context, int status);

/* Two-word byte range consumed by func_020812dc (`ldm r4,{r1,r2}` at 02081334). */
typedef struct Cri0208093cRange {
    s32 offset; /* +0x00 */
    s32 length; /* +0x04 */
} Cri0208093cRange;

/* 72-byte object; func_02080cc0 clears sizeof(record) bytes at 02080cf8. */
typedef struct Cri0208093cRecord {
    u8 pad_00[0x0c];
    s32 state;  /* +0x0c: 0 idle, 1 started (0208093c), 2 active (020809b8), 3 finished (02080988) */
    s32 result; /* +0x10: returned by 0208099c; 020809b8 stores a helper result here */
    u8 pad_14[0x14];
    u8 unk_28[8];                  /* +0x28: eight bytes cleared by 0208095c */
    u8 pad_30[8];
    Cri0208093cCallback callback;  /* +0x38: invoked as callback(+0x3c, -3) */
    void *callback_context;        /* +0x3c */
    u8 pad_40[8];
} Cri0208093cRecord;

/* Bss word cleared by the pool reset at 0208073c; 020809a4 writes 1 to it. */
extern int data_021734f0;
/* Data object whose address 02080aac forwards; 02081718 tail-calls 0208228c. */
extern u8 data_021463a8[];

extern void func_02081718(void *object);
extern void func_02081f9c(void);
extern void func_02081fc4(void);
extern void func_02081fec(void);
extern void func_02081ff8(void);
extern void func_02080b14(void);
extern void func_02080b84(void);
extern void func_02080cc0(Cri0208093cRecord *record);
extern void func_02081130(void *object, int mode, int *lengths);
extern Cri0208093cRecord *func_02080c04(void *object, int arg1, int arg2);
extern void *func_02080d44(Cri0208093cRecord *record);
extern void func_02080dc4(Cri0208093cRecord *record, Cri0208093cCallback callback, void *context);
extern void func_02080e30(Cri0208093cRecord *record);
extern int func_02080ed0(Cri0208093cRecord *record, int mode);
extern void func_020812dc(Cri0208093cRecord *record, int mode, Cri0208093cRange *range);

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

/** Tail-call func_02081718 with the address of data_021463a8 (02080aac..02080ab4). */
void func_02080aac(void)
{
    func_02081718(data_021463a8);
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

/** Claim a pool slot and build a record, bracketed by 02081fec/02081ff8 (02080bd0..02080bec). */
Cri0208093cRecord *func_02080bd0(void *object, int arg1, int arg2)
{
    Cri0208093cRecord *created;
    func_02081fec();
    created = func_02080c04(object, arg1, arg2);
    func_02081ff8();
    return created;
}

/** Bracket a func_02080cc0(record) call with 02081fec and 02081ff8 (02080ca4..02080cb4). */
void func_02080ca4(Cri0208093cRecord *record)
{
    func_02081fec();
    func_02080cc0(record);
    func_02081ff8();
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

/** Read one of the record's counters selected by mode between 02081fec and 02081ff8 (02080ea4..02080ec4). */
int func_02080ea4(Cri0208093cRecord *record, int mode)
{
    int value;
    func_02081fec();
    value = func_02080ed0(record, mode);
    func_02081ff8();
    return value;
}

/** Forward the three arguments unchanged to func_02081130 (ldr ip/bx ip at 02081124..0208112c). */
void func_02081124(void *object, int mode, int *lengths)
{
    func_02081130(object, mode, lengths);
}

/** Advance the record by a byte range through func_020812dc between 02081fec and 02081ff8 (020812b0..020812d0). */
void func_020812b0(Cri0208093cRecord *record, int mode, Cri0208093cRange *range)
{
    func_02081fec();
    func_020812dc(record, mode, range);
    func_02081ff8();
}
