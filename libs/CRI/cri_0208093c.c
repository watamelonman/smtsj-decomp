/* CRI record helpers and sequence wrappers at 0x0208093c.
 *
 * Field offsets and the 0x48-byte record size come from the delinked ARM
 * instructions in this unit (02080988..02080d1c). No public CRI/ADX source
 * matching these wrappers was identified, so the configured func_ symbols are
 * retained and the record fields stay mostly opaque. */
#include "types.h"

/* 72-byte object; func_02080cc0 clears sizeof(record) bytes at 02080cf8. */
typedef struct Cri0208093cRecord {
    u8 pad_00[0x0c];
    s32 state;  /* +0x0c: 0 idle, 1 started (0208093c), 2 active (020809b8), 3 finished (02080988) */
    s32 result; /* +0x10: returned by 0208099c; 020809b8 stores a helper result here */
    u8 pad_14[0x34];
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

/** Bracket a func_02080cc0(record) call with 02081fec and 02081ff8 (02080ca4..02080cb4). */
void func_02080ca4(Cri0208093cRecord *record)
{
    func_02081fec();
    func_02080cc0(record);
    func_02081ff8();
}

/** Forward the three arguments unchanged to func_02081130 (ldr ip/bx ip at 02081124..0208112c). */
void func_02081124(void *object, int mode, int *lengths)
{
    func_02081130(object, mode, lengths);
}
