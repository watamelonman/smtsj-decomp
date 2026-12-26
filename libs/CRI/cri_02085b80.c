#include "types.h"

/** Borrowed pool record; only fields used by these helpers are exposed. */
typedef struct Unk02085b80Record {
    u16 unk_000;
    u16 unk_002;
    u8 *buffer;
    u32 unk_008;
    u32 unk_00c;
    u32 unk_010;
    u32 unk_014;
    u16 unk_018;
    u16 unk_01a;
    u16 unk_01c;
    u16 unk_01e;
    u16 unk_020;
    s16 unk_022;
    u16 unk_024;
    s16 unk_026;
    u16 unk_028;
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

extern u32 data_02175580;
extern u8 data_02147608[];
extern void func_0202ab84(void *context);
extern s16 *func_02086448(Unk02085b80Record *record, const s16 *source, s32 count);
extern void func_02008848(void *destination, s32 value, u32 size);
extern void func_02008904(const void *source, void *destination, u32 size);
extern void func_0200870c(s32 value, void *destination, u32 size);
typedef void (*Unk02085b80Callback)(s32 mode, void *unused1, void *unused2, u32 count,
                                    void *unused3, Unk02085b80Record *record);
extern s32 func_0202a990(void *context, s32 mode, void *buffer, u32 size,
                       u32 setting, s32 format, Unk02085b80Callback callback, void *argument);
extern void func_02085e14(s32 mode, void *unused1, void *unused2, u32 count, void *unused3,
                          Unk02085b80Record *record);
extern void func_0202ac60(void *context, s32 channel, u32 setting);
extern void func_0202aba0(void *context, s32 setting);
extern void func_0202ac0c(void *context, s32 first, s32 second);
extern void func_020860d4(const Unk02085b80Record *record, u16 *first, u16 *second);

/** Reset the eight provider-owned records and install the original default settings. */
void func_02085b80(void)
{
    __builtin__clear(data_02175584, sizeof(data_02175584));
    data_02175580 = 0;
    func_02085bfc(0, 1);
    func_02085bd8(2);
}

/** Reset circular-buffer counters and flag mask two while preserving hardware IME. */
void func_02086140(Unk02085b80Record *record)
{
    volatile u16 *ime = (volatile u16 *)0x04000208;
    u16 previous = *ime;
    *ime = 0;
    record->unk_01a = 0;
    record->unk_01e = 0x1800;
    record->unk_01c = 0;
    record->unk_00c = 0;
    record->unk_010 = 0;
    record->unk_000 &= ~2;
    (void)*ime;
    *ime = previous;
}

/** Stop flag-eight playback and account for pending halfwords in the progress word. */
void func_02086070(Unk02085b80Record *record)
{
    u16 first, second;
    if (!(record->unk_000 & 8)) return;
    func_0202ab84(record->unk_034);
    record->unk_000 &= ~8;
    func_020860d4(record, &first, &second);
    if (second != 0) record->unk_014 += (u32)second >> 1;
    record->unk_024 = 0;
}

/** Submit caller-owned samples and optionally store their absolute-magnitude metric. */
u32 func_0208636c(Unk02085b80Record *record, const s16 *source, u32 count)
{
    func_02086108(record, count);
    source = func_02086448(record, source, count);
    if ((record->unk_000 & 4) && count >= 2) {
        u32 sum = 0;
        u32 i = 0;
        for (; i < count; i++) {
            s32 value = source[i];
            if (value < 0) value = -value;
            sum += value;
        }
        record->unk_024 = sum / (count >> 1);
    }
    return count;
}

/** Zero available circular-buffer bytes without transferring buffer ownership. */
u32 func_02086acc(Unk02085b80Record *record)
{
    u16 available, pending;
    u16 first, second;
    s32 total;
    u32 result;
    if (record == 0) return 0;
    func_020860d4(record, &available, &pending);
    if (available == 0) return 0;
    result = available;
    total = record->unk_01a + result;
    if (total <= 0x1800) {
        first = available;
        second = 0;
    } else {
        first = 0x1800 - record->unk_01a;
        second = total - 0x1800;
    }
    func_02008848(record->buffer + record->unk_01a, 0, first);
    if (second != 0) func_02008848(record->buffer, 0, second);
    record->unk_02a = 0;
    return result;
}

/** Configure the embedded provider once and mark playback active; buffer remains borrowed. */
s32 func_02085d5c(Unk02085b80Record *record)
{
    s32 result;
    if (record->unk_000 & 8) return 0;
    func_0200870c(0, record->buffer, record->unk_018);
    func_02086140(record);
    result = func_0202a990(record->unk_034, 1, record->buffer, record->unk_018,
                         record->unk_008, (s16)record->unk_02c, func_02085e14, record);
    func_0202ac60(record->unk_034, 0, record->unk_020);
    func_0202aba0(record->unk_034, record->unk_022);
    func_0202ac0c(record->unk_034, 0, 0);
    record->unk_02a = 0;
    record->unk_000 |= 8;
    return result;
}

/**
 * Split the available circular-buffer bytes at the 0x1800 wrap boundary and
 * return that available count. Both caller-owned outputs are always written:
 * *first gets the bytes before the boundary, *second the wrapped remainder.
 * The `total > 0x1800` arm is written first because the original predicates
 * that comparison and keeps the wrap subtraction in the fall-through arm.
 */
u32 func_020863f0(Unk02085b80Record *record, u16 *first, u16 *second)
{
    u16 available, pending;
    s32 total;
    func_020860d4(record, &available, &pending);
    total = record->unk_01a + available;
    if (total > 0x1800) {
        *first = 0x1800 - record->unk_01a;
        *second = total - 0x1800;
    } else {
        *first = available;
        *second = 0;
    }
    return available;
}

extern void func_0202a890(void *context);
extern s32 func_0202a908(void *context, s32 mode, u32 *arguments);

/** Reserve the first free record and borrow the channel's 0x1800-byte buffer.
 * The provider reads the argument block starting at the first settings word.
 * Return null on exhaustion or setup failure. See DEC-543 for pool offsets.
 */
Unk02085b80Record *func_02085c48(s32 channel, u8 *buffer, u32 arguments, ...)
{
    s32 i;
    Unk02085b80Record *entry = data_02175584;
    for (i = 0; i < 8; i++, entry++) {
        if (entry->unk_000 == 0) break;
    }
    if (i == 8) return 0;
    entry = &data_02175584[i];
    func_0202a890(entry->unk_034);
    if (func_0202a908(entry->unk_034, 1, &arguments) == 0) return 0;
    data_02175584[i].buffer = buffer + channel * 0x1800;
    data_02175584[i].unk_008 = 16;
    data_02175584[i].unk_018 = 0x1800;
    data_02175584[i].unk_000 = 1;
    data_02175584[i].unk_002 = *(u8 *)&arguments;
    return &data_02175584[i];
}

/** Provider completion callback (02085e14). The sound driver calls it with a
 * mode, three unused words, a byte count and the registered record. Mode 1
 * advances the write cursor, consumes pending bytes and, when the cursor moves
 * past the read cursor, notifies the registered seek hook and resynchronises
 * the circular-buffer position. Other modes only advance the cursor. The
 * +0x1e halfword always receives the remaining buffer space. */
void func_02085e14(s32 mode, void *unused1, void *unused2, u32 count, void *unused3,
                   Unk02085b80Record *record)
{
    s32 notify = 0;

    if (mode == 1) {
        record->unk_00c += count;
        if (record->unk_01c != 0) {
            if (count > record->unk_01c) count = record->unk_01c;
            record->unk_01c -= count;
            record->unk_014 += count >> 1;
        }
        if (!(record->unk_000 & 2)) {
            if (record->unk_00c > record->unk_010) {
                if (record->unk_00c - record->unk_010 < 0x80000000) notify = 1;
            } else {
                if (record->unk_010 - record->unk_00c >= 0x80000000) notify = 1;
            }
            if (notify) {
                void (*hook)(Unk02085b80Record *, void *) =
                    (void (*)(Unk02085b80Record *, void *))data_02175580;
                if (hook != 0) hook(record, data_02147608);
                record->unk_01a = record->unk_00c % 0x1800;
                record->unk_010 = record->unk_00c;
            }
        }
    } else {
        record->unk_00c += count;
        record->unk_01a = record->unk_00c % 0x1800;
        record->unk_010 = record->unk_00c;
    }
    record->unk_01e = 0x1800 - record->unk_01c;
}

/** Maps a supported output rate to the record's format at +0x28 and derives
 * the block size at +8 (02085f30). Rates 4091, 8182, 12273, 16364, 20455 and
 * 24546 select formats 1..6; any other rate selects format 8. A zero signed
 * setting at +0x26 also forces format 8. The block size is
 * (s32)(0.5f + 523655.0f / rate). Active playback is restarted through the
 * existing stop/start helpers. Returns the (possibly scaled) rate. */
s32 func_02085f30(Unk02085b80Record *record, s32 rate)
{
    if (record == 0) return 0;
    if (record->unk_026 != 0) {
        if (rate == 0xffb) {
            record->unk_028 = 1;
            rate = 0xffb * 8;
        } else if (rate == 0xffb * 2) {
            record->unk_028 = 2;
            rate = 0xffb * 8;
        } else if (rate == 0x2ff1) {
            record->unk_028 = 3;
            rate = 0xffb * 8;
        } else if (rate == 0xffb * 4) {
            record->unk_028 = 4;
            rate = 0xffb * 8;
        } else if (rate == 0x4fe7) {
            record->unk_028 = 5;
            rate = 0xffb * 8;
        } else if (rate == 0x2ff1 * 2) {
            record->unk_028 = 6;
            rate = 0xffb * 8;
        } else {
            record->unk_028 = 8;
        }
    } else {
        record->unk_028 = 8;
    }
    record->unk_008 = (s32)(0.5f + 523655.0f / (float)rate);
    if (record->unk_000 & 8) {
        func_02086070(record);
        func_02085d5c(record);
    }
    return rate;
}

/** Computes how many source bytes can be submitted for the record's format
 * (02086184). It snapshots the circular-buffer space through 020863f0, clamps
 * the requested count to 3072 and to the available bytes, then rounds the
 * count to the format's block size and writes the resulting sample count
 * through out. Returns the adjusted byte count. The record and out pointer are
 * borrowed; out is always written on the non-early paths. */
s32 func_02086184(Unk02085b80Record *record, u32 countArg, u16 *out)
{
    u32 count = countArg;
    u16 first, second;
    /* The extra record local and the goto labels below reproduce the original
     * register allocation and branch layout; both are needed for the match. */
    Unk02085b80Record *rec = record;
    u32 produced;
    u32 scale;
    u32 available;
    u32 format;

    if (count == 0) {
        *out = 0;
        return 0;
    }
    func_020863f0(record, &first, &second);
    available = first;
    if (available == 0) {
        *out = 0;
        return 0;
    }
    count = (u16)count;
    if (count > 3072) count = 3072;
    format = rec->unk_028;
    if (count > available) count = available;

    if (format == 8) goto format8;
    if (format == 5) {
        if (count < 10) {
            *out = 0;
            return count;
        }
        count = (u16)(((s32)count / 10) * 10);
        scale = 0;
        produced = (u16)(((s32)count / (s32)format) << 3);
    } else if (format == 3 || format == 6) {
        if (count < 6) {
            *out = 0;
            return count;
        }
        count = (u16)(((s32)count / 6) * 6);
        scale = 0;
        produced = (u16)(((s32)count / (s32)format) << 3);
    } else {
        scale = (u16)(8 / (s32)format);
        produced = (u16)(count * scale);
    }
    goto after;

format8:
    produced = count;
    scale = 1;

after:
    if (produced > available) {
        if (format == 3 || (u16)(format + 0xfffb) <= 1) {
            count = (u16)(((s32)format * (s32)available) / 8);
            *out = (u16)(((s32)count / (s32)format) << 3);
        } else {
            count = (u16)(count - ((s32)(produced - available) / (s32)scale));
            *out = (u16)(count * scale);
        }
    } else {
        *out = produced;
    }
    return count;
}
