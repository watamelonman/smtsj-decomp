#include "types.h"

/** Borrowed pool record; only fields used by these helpers are exposed. */
typedef struct Unk02085b80Record {
    u16 unk_000;
    u8 padding_002[0x1a];
    u16 unk_01c;
    u16 unk_01e;
    u8 padding_020[6];
    s16 unk_026;
    s16 unk_028;
    u16 unk_02a;
    u16 unk_02c;
    u16 unk_02e;
    u32 unk_030;
    u8 unk_034[0x5c];
} Unk02085b80Record;

extern Unk02085b80Record data_02175584[8];
extern void func_02086070(Unk02085b80Record *record);
extern void func_0202a968(void *context);
extern s32 func_02085d5c(Unk02085b80Record *record);
extern s32 func_0202ab30(void *context);

/** Original argument-free hook returns without changing state (02085bd4). */
void func_02085bd4(void)
{
}

/** Write the +0x2c halfword in each of the eight 0x90-byte pool records. */
void func_02085bd8(u16 value)
{
    s32 i;
    Unk02085b80Record *record = data_02175584;
    for (i = 0; i < 8; i++, record++) {
        record->unk_02c = value;
    }
}

/** Set +0x26 and reset +0x28 to eight; a null record selects the whole pool. */
void func_02085bfc(Unk02085b80Record *record, s16 value)
{
    if (record == 0) {
        s32 i;
        Unk02085b80Record *entry = data_02175584;
        for (i = 0; i < 8; i++, entry++) {
            entry->unk_026 = value;
            entry->unk_028 = 8;
        }
    } else {
        record->unk_026 = value;
        record->unk_028 = 8;
    }
}

/** Return the signed setting at +0x26; the record remains caller-owned. */
s32 func_02085c40(const Unk02085b80Record *record)
{
    return record->unk_026;
}

/** Stop an active record, release its embedded +0x34 context, and clear its guard. */
void func_02085d2c(Unk02085b80Record *record)
{
    if (record == 0 || record->unk_000 == 0) {
        return;
    }
    func_02086070(record);
    func_0202a968(record->unk_034);
    record->unk_030 = 0;
    record->unk_000 = 0;
}

/** Prepare the record through 02085d5c and return the +0x34 provider's result. */
s32 func_02086058(Unk02085b80Record *record)
{
    func_02085d5c(record);
    return func_0202ab30(record->unk_034);
}

/** Snapshot the +0x1e/+0x1c counters with IME disabled; outputs are caller-owned. */
void func_020860d4(const Unk02085b80Record *record, u16 *first, u16 *second)
{
    volatile u16 *ime = (volatile u16 *)0x04000208;
    u16 previous = *ime;
    *ime = 0;
    *first = record->unk_01e;
    *second = record->unk_01c;
    (void)*ime;
    *ime = previous;
}

/** Transfer a halfword count from +0x1e to +0x1c while preserving hardware IME. */
void func_02086108(Unk02085b80Record *record, u32 count)
{
    volatile u16 *ime = (volatile u16 *)0x04000208;
    u16 previous = *ime;
    *ime = 0;
    record->unk_01e -= count;
    record->unk_01c += count;
    (void)*ime;
    *ime = previous;
}
