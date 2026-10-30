#include "types.h"

/* Callback records and buffers remain provider-owned. Callbacks borrow their
 * source and destination for exactly size bytes during each synchronous call. */
typedef void (*Unk020504a4Copy)(const void *source, void *destination, u32 size);
typedef struct Unk020504a4Record {
    u32 unk_00;
    u32 size;
    void *buffer;
    Unk020504a4Copy read;
    Unk020504a4Copy write;
} Unk020504a4Record;

/* Borrowed provider state: only the halfword and pointer at +0/+4 are read.
 * No helper in this partial unit acquires ownership of the backing buffers. */
typedef struct Unk020504a4Buffer {
    struct Unk020504a4Record *records;
    u32 unk_04;
    u16 size;
    u16 alignment;
    u32 capacity;
    u32 unk_10;
    void *packet;
    u32 enabled;
    void *unk_1c;
} Unk020504a4Buffer;

typedef struct Unk020504a4State {
    u16 unk_00;
    u16 pad_02;
    Unk020504a4Buffer *unk_04;
} Unk020504a4State;

extern Unk020504a4State data_0215f010;
extern u32 data_021437c0[6];
extern int func_0200fbdc(void);
extern int func_020504a4(void);
extern u32 func_020505f4(void);
extern void func_02008848(void *destination, int value, u32 size);
extern int func_02050afc(void);
extern int func_02050c40(u32 index, int mode);
int func_0205135c(void);

/* Tests membership in the six-word table at 021437c0: CMP and early BX at
 * 020504f4..02050500. The input and table entries are compared as raw words. */
int func_020504e8(u32 value)
{
    u32 i;
    for (i = 0; i < 6; i++) {
        if (value == data_021437c0[i]) {
            return 1;
        }
    }
    return 0;
}

/* Sums size signed bytes from caller-owned storage, as shown by LDRSB at
 * 020505bc. A zero size reads nothing; the sum wraps in 32 bits. */
u32 func_020505ac(const s8 *bytes, u32 size)
{
    u32 sum = 0;
    u32 i;
    for (i = 0; i < size; i++) {
        sum += bytes[i];
    }
    return sum;
}

/* Normalizes the unsigned halfword at state +0 to a boolean (LDRH/CMP at
 * 020505dc..020505e0); shared state remains provider-owned. */
int func_020505d8(void)
{
    return data_0215f010.unk_00 != 0;
}

/* Clears the provider buffer at state->unk_04 +28, using the byte count
 * returned by 020505f4. Evidence: ordered BL/LDR/BL at 020506b0..020506c8.
 * The provider must have supplied a valid state and writable buffer. */
void func_020506ac(void)
{
    u32 size = func_020505f4();
    func_02008848(data_0215f010.unk_04->unk_1c, 0, size);
}

/* Returns 2 when provider 0200fbdc reports zero, otherwise forwards the
 * result of 020504a4 (conditional return at 02050aec..02050af0). */
int func_02050ae0(void)
{
    if (!func_0200fbdc()) {
        return 2;
    }
    return func_020504a4();
}

/* Tests the borrowed pointer at state +4 without dereferencing it: LDR/CMP
 * at 02051360..02051364. No ownership or lifetime change occurs. */
int func_0205135c(void)
{
    return data_0215f010.unk_04 != 0;
}

/* Requires the state pointer before forwarding to 02050afc; the original
 * conditional return at 0205104c yields status 8 when absent. */
int func_02051040(void)
{
    if (!func_0205135c()) {
        return 8;
    }
    return func_02050afc();
}

/* Forwards an index with mode zero only when the state pointer exists;
 * 02051100..02051114 establishes the status-8 guard and constant mode. */
int func_020510f4(u32 index)
{
    if (!func_0205135c()) {
        return 8;
    }
    return func_02050c40(index, 0);
}


extern u32 func_0200f37c(void);
extern int func_0205105c(void);
extern void func_02008904(const void *source, void *destination, u32 size);

/* Maps provider status zero to 1 and statuses 1..7 or unknown to 3.
 * Evidence: the eight-entry branch table at 020504b8. */
int func_020504a4(void)
{
    switch (func_0200f37c()) {
    case 0: return 1;
    case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    default: return 3;
    }
}

/* Returns 8 without state; otherwise rounds the size halfword at block +8
 * plus the eight-byte prefix up to a word boundary (02050610..0205061c). */
u32 func_020505f4(void)
{
    if (!func_0205135c()) return 8;
    return (int)(((u32)data_0215f010.unk_04->size + 11) / 4) * 4;
}

/* Tests whether the byte at buffer +8+index equals one (02050648..0205065c).
 * The caller supplies an in-range index into provider storage. */
int func_02050628(u32 index)
{
    if (!func_0205135c()) return 0;
    if (((u8 *)data_0215f010.unk_04->unk_1c + index)[8] == 1) return 1;
    return 0;
}

/* Stores a normalized flag at buffer +8+index when state exists;
 * conditional byte stores at 02050698/020506a0 establish the contract. */
void func_02050668(u32 index, int enabled)
{
    u8 *flags;
    if (!func_0205135c()) return;
    flags = (u8 *)data_0215f010.unk_04->unk_1c + 8;
    if (enabled) flags[index] = 1;
    else flags[index] = 0;
}

/* Installs a borrowed write callback in the indexed 20-byte record;
 * 0205084c..02050854 selects provider 02008904 when callback is null. */
void func_0205081c(u32 index, Unk020504a4Copy callback)
{
    Unk020504a4Record *record;
    if (!func_0205135c()) return;
    record = &data_0215f010.unk_04->records[index];
    if (callback) record->write = callback;
    else record->write = func_02008904;
}

/* Returns 1 for an enabled, already-marked index; otherwise marks the byte
 * and forwards provider 0205105c's status (02050bc4..02050bf4). */
int func_02050bb4(u32 index)
{
    if (!data_0215f010.unk_04->enabled || !func_02050628(index)) {
        func_02050668(index, 1);
        return func_0205105c();
    }
    return 1;
}

/* Validates the signed-byte sum in the first word before invoking the read
 * callback on the payload; mismatch returns 6 (02050c08..02050c34). */
int func_02050bfc(Unk020504a4Record *record, u32 *packet)
{
    u32 checksum = func_020505ac((const s8 *)(packet + 1), record->size);
    if (checksum != *packet) return 6;
    record->read(packet + 1, record->buffer, record->size);
    return 1;
}

/* Invokes the write callback into caller-owned packet payload, then writes
 * its signed-byte checksum prefix (02050cf0..02050d10). */
int func_02050ce4(Unk020504a4Record *record, u32 *packet)
{
    record->write(record->buffer, packet + 1, record->size);
    *packet = func_020505ac((const s8 *)(packet + 1), record->size);
    return 1;
}

extern void func_02007e94(void);
extern u32 func_0200fa70(void);
extern int func_0200f2c0(void);
extern int func_02005d6c(void);
extern void func_02005dd4(u16 lock);
extern void func_0200f3c8(u16 lock);
extern void func_0200f3d8(void);
extern void *func_02052fe0(u32 size);
extern void func_02053000(void *buffer);
extern int func_020508c4(u32 offset, void *packet, u32 size, int mode);
extern int func_020509b4(u32 offset, void *packet, u32 size, int mode);
u32 func_02050864(u32 index);
int func_020506d4(u32 index, u32 offset, u32 size, void *buffer);

/* Maps the six raw tags by the signed comparison tree at 02050518.
 * The tag values alone do not establish a public SDK API identity. */
int func_02050518(int tag)
{
    switch (tag) {
    case 0x901: return 16;
    case 0xd01: return 32;
    case 0x1001: return 128;
    case 0x1202: case 0x1302: case 0x1402: return 256;
    default: return 1;
    }
}

/* Computes the next aligned record offset; index zero uses the header size.
 * The previous record loads at 0205088c establish offset + payload + prefix. */
u32 func_02050864(u32 index)
{
    u32 offset;
    u32 alignment;
    if (index == 0) offset = func_020505f4();
    else {
        Unk020504a4Record *record = &data_0215f010.unk_04->records[index];
        offset = record[-1].unk_00 + 4 + record[-1].size;
    }
    alignment = data_0215f010.unk_04->alignment;
    return ((offset + alignment - 1) / alignment) * alignment;
}

/* Rejects invalid record ranges via 02007e94; LDRH +8/+10 and the two
 * capacity queries at 02050728/02050740 establish the unsigned bounds. */
int func_020506d4(u32 index, u32 offset, u32 size, void *buffer)
{
    u32 alignment;
    u32 minimum;
    if (index >= data_0215f010.unk_04->size) {
        func_02007e94(); return 0;
    }
    alignment = data_0215f010.unk_04->alignment;
    minimum = func_020505f4();
    minimum = ((alignment + minimum - 1) / alignment) * alignment;
    if (offset < minimum) { func_02007e94(); return 0; }
    if (size > func_0200fa70()) { func_02007e94(); return 0; }
    if (offset + size + 4 <= func_0200fa70()) return 1;
    func_02007e94(); return 0;
}

/* Installs a borrowed record and default copy callbacks, grows packet capacity,
 * then returns the next offset; stores at 020507cc..0205080c show ownership. */
u32 func_02050770(u32 index, u32 offset, void *buffer, u32 size,
                  Unk020504a4Copy read, Unk020504a4Copy write)
{
    Unk020504a4Record *record;
    u32 result = func_0205135c();
    if (!result) return result;
    result = func_020506d4(index, offset, size, buffer);
    if (!result) return result;
    record = &data_0215f010.unk_04->records[index];
    record->unk_00 = offset;
    record->size = size;
    record->buffer = buffer;
    if (read) record->read = read;
    else record->read = func_02008904;
    if (write) record->write = write;
    else record->write = func_02008904;
    if (record->size + 4 > data_0215f010.unk_04->capacity)
        data_0215f010.unk_04->capacity = record->size + 4;
    return func_02050864(index + 1);
}

/* Requires an enabled record, reads its prefixed packet, and validates/copies
 * it with 02050bfc; return guards and callback order follow 02050c40. */
int func_02050c40(u32 index, int mode)
{
    Unk020504a4Record *record;
    int result;
    if (index >= data_0215f010.unk_04->size) return 8;
    record = &data_0215f010.unk_04->records[index];
    result = func_02050afc();
    if (result == 4) return 4;
    if (result == 3) return 3;
    if (!func_02050628(index)) return 5;
    result = func_020508c4(record->unk_00, data_0215f010.unk_04->packet,
                         record->size + 4, mode);
    if (result != 1) return result;
    return func_02050bfc(record, data_0215f010.unk_04->packet);
}

/* Acquires the provider lock and optional packet storage; the -3 lock failure
 * and halfword lock token are explicit at 02050e24..02050e50. */
int func_02050df4(void)
{
    int lock;
    if (!func_0200f2c0()) return 0;
    if (data_0215f010.unk_00) return 0;
    lock = func_02005d6c();
    if (lock == -3) { data_0215f010.unk_00 = 0; return 0; }
    data_0215f010.unk_00 = lock;
    func_0200f3c8(data_0215f010.unk_00);
    if (data_0215f010.unk_04 && data_0215f010.unk_04->capacity)
        data_0215f010.unk_04->packet = func_02052fe0(data_0215f010.unk_04->capacity);
    return 1;
}

/* Releases the halfword lock and optional packet allocation; the ordered
 * provider calls and null store follow 02050e9c..02050edc. */
int func_02050e80(void)
{
    if (!data_0215f010.unk_00) return 1;
    func_0200f3d8();
    func_02005dd4(data_0215f010.unk_00);
    data_0215f010.unk_00 = 0;
    if (data_0215f010.unk_04 && data_0215f010.unk_04->packet) {
        func_02053000(data_0215f010.unk_04->packet);
        data_0215f010.unk_04->packet = 0;
    }
    return 1;
}

/* Writes the header identity and signed-byte checksum before submission;
 * the enable word is set only after status 1 at 020510dc..020510ec. */
int func_0205105c(void)
{
    u32 size;
    if (!func_0205135c()) return 8;
    ((u32 *)data_0215f010.unk_04->unk_1c)[0] = data_0215f010.unk_04->unk_04;
    size = func_020505f4();
    ((u32 *)data_0215f010.unk_04->unk_1c)[1] =
        func_020505ac((s8 *)data_0215f010.unk_04->unk_1c + 8, size - 8);
    size = func_020505f4();
    if (func_020509b4(0, data_0215f010.unk_04->unk_1c, size, 0) != 1) return 3;
    data_0215f010.unk_04->enabled = 1;
    return 1;
}
