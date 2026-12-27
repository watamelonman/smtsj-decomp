#include "types.h"

typedef void (*WorkCallback)(void *work);

typedef struct CriStream CriStream;
typedef void (*CriHook)(void *arg);

/* Virtual table of the borrowed provider/stream objects. Only the slots called
 * from this unit are named; the gaps are unknown. */
typedef struct CriStreamVtbl {
    void *pad_00[3];
    void (*unk_0c)(CriStream *self);
    void *pad_10;
    void (*unk_14)(CriStream *self);
    void (*unk_18)(CriStream *self, s32 first, s32 second, void *chunk);
    void (*unk_1c)(CriStream *self, s32 side, void *chunk);
    void (*unk_20)(CriStream *self, s32 side, void *chunk);
    s32 (*unk_24)(CriStream *self, s32 arg);
} CriStreamVtbl;

struct CriStream {
    const CriStreamVtbl *vtbl;
};

/* Two-word buffer descriptor filled and consumed by the provider callbacks. */
typedef struct CriChunk {
    void *data;
    s32 size;
} CriChunk;

extern s32 func_0207de00(const s8 *slot);
extern s32 func_0207deac(void *slot);
extern void func_0207c1e0(const char *message);
extern s32 func_0207f08c(void *self);
extern void func_0207f238(void *self, s32 value);
extern void func_0207f428(void *self, s32 value);
extern const char data_02146018[];
extern const char data_02146124[];
extern void func_0207e000(void *slot, s32 value);
extern void *func_0207e820(s32 count, void *buffer, s32 bytes);
extern void func_0207ebcc(void *work);
extern void func_0207efbc(void *work);
extern void func_0207f2f4(u32 value);
extern void func_02082f08(void);
extern void func_0207ae14(void);
extern void func_0207ae20(void);
extern void func_0207ae2c(void);
extern void func_0207ae30(void);
extern u32 func_02082788(u32 *state);
extern void func_0207e6ec(void);
extern void func_0207ed6c(void);
extern void func_0207e75c(void);
extern void func_0207e7d4(void);
extern void func_0207e7e0(void);
extern u32 func_0207e7a0(void *self, u32 first, u32 second);
extern void func_0207dc38(void *slot);
extern void func_0207dd3c(void *slot);
extern void func_0207dd88(void *slot);
extern void func_0207def4(void *slot);
extern void func_0207df58(void *slot);
extern void func_0207f31c(void);
extern u8 data_0217347c[];
extern u32 data_0217307c[];
extern void func_020119c0(void *dst, int value, u32 size);
extern void func_0207de4c(void *slot);
extern void func_0207dd6c(void *slot);
extern void func_0207ded8(void *slot);
extern void func_0207df3c(void *slot);
extern void func_0207dfd0(void *slot, u32 first, u32 second);
extern void func_0207e7b0(void);
extern void func_0207e7bc(void);
extern void *func_0207eb70(void *buffer, s32 bytes);
extern void func_0207f0f4(void *self, u32 first, s32 second);
extern void func_0207e010(void);
extern void func_0207e028(void *slot);
extern void func_0207e420(void *slot);
extern u32 func_02082f40(void *handle);
extern u32 func_0208316c(void *handle);
extern u32 func_02082e58(void *handle, u32 arg1, u32 arg2);
extern u32 func_02082eb0(void *handle, u32 arg1, u32 arg2);
extern s32 func_02082e00(void *handle);
extern s32 func_02083054(void *handle);
extern s32 func_02082f98(const char *source);
extern void func_02082db0(void *handle);
extern void *func_02082b08(const char *source, u32 arg1, u32 arg2);
extern void func_0207c23c(const char *format, const char *argument);
extern void func_020820d8(const void *input, s32 maximum, void *first, void *remaining);
extern void func_02083984(void *object);
extern void func_0207c978(void *work);
extern void func_0208d65c(void *arg);
extern void func_0208d638(void *arg);
extern s32 func_0207d884(void *self, s32 index);
extern void func_02083a08(void *object, s32 index, s32 value);
extern void *func_02080bd0(void *object, int arg1, int arg2);
extern void *func_0207dbc0(void *provider, s32 selector);
extern void *func_0207c868(s32 value, s32 count, void **sources);
extern s32 func_02083978(u32 *entries, s32 count, s32 value);
extern void *func_0208d658(void *handle);
extern void func_0208d668(void *handle, void *other);
extern void func_0207f60c(void *work, s32 value);
extern void func_0207f2d0(void *work, u32 value);
extern const char data_02145f44[];
extern const char data_02145f6c[];
extern const char data_02145f98[];
extern const char data_02145ee4[];
extern const char data_02145f10[];
extern const char data_02145fc8[];
extern const char data_0214606c[];
extern const char data_021460a0[];
extern const char data_021460cc[];
extern u8 data_02172a78[];
extern void *data_02172a60;

/** Run func_0207dc38 on the slot inside the shared lock (func_0207e7d4/func_0207e7e0). */
void func_0207dc1c(void *slot)
{
    func_0207e7d4();
    func_0207dc38(slot);
    func_0207e7e0();
}

/** Stop a non-null slot through func_0207df3c/func_0207dd6c, clear its first byte, then fill 100 bytes with zero. */
void func_0207dc38(void *slot)
{
    if (slot == 0)
        return;
    func_0207df3c(slot);
    func_0207dd6c(slot);
    FIELD(u8, slot, 0x00) = 0;
    func_020119c0(slot, 0, 100);
}

/** Run func_0207dd3c on the slot inside the shared lock. */
void func_0207dd20(void *slot)
{
    func_0207e7d4();
    func_0207dd3c(slot);
    func_0207e7e0();
}

/** After func_0207ded8, set +0x4a to 1 when the signed byte at +0x4d is 1 and clear +0x49, inside the func_0207e7b0/func_0207e7bc guard. */
void func_0207dd3c(void *slot)
{
    func_0207ded8(slot);
    func_0207e7b0();
    if (FIELD(s8, slot, 0x4d) == 1)
        FIELD(u8, slot, 0x4a) = 1;
    FIELD(u8, slot, 0x49) = 0;
    func_0207e7bc();
}

/** Run func_0207dd88 on the slot inside the shared lock. */
void func_0207dd6c(void *slot)
{
    func_0207e7d4();
    func_0207dd88(slot);
    func_0207e7e0();
}

/** Keep the slot locked during the update and return its result after unlock. */
s32 func_0207de88(void *slot)
{
    s32 result;

    func_0207e7d4();
    result = func_0207deac(slot);
    func_0207e7e0();
    return result;
}

/** Read the signed slot byte under the lock and retain it across unlock. */
s32 func_0207dddc(const s8 *slot)
{
    s32 result;

    func_0207e7d4();
    result = func_0207de00(slot);
    func_0207e7e0();
    return result;
}

/** Return the slot's second byte with the sign extension used by the guarded reader. */
s32 func_0207de00(const s8 *slot)
{
    return slot[1];
}

/** Run func_0207de34 on the object inside the shared lock, returning its result after unlock. */
s32 func_0207de08(void *object, s32 value)
{
    s32 result;

    func_0207e7d4();
    result = func_0207de34(object, value);
    func_0207e7e0();
    return result;
}

/** Store value at +0x5c, clamped to the limit word at +0x18, and return the stored value. */
s32 func_0207de34(void *slot, s32 value)
{
    FIELD(s32, slot, 0x5c) = value;
    if (value > FIELD(s32, slot, 0x18))
        FIELD(s32, slot, 0x5c) = FIELD(s32, slot, 0x18);
    return FIELD(s32, slot, 0x5c);
}

/** Inside the func_0207e7b0/func_0207e7bc guard, run func_0207de4c and store 0xfffff at +0x60; returns 1. */
s32 func_0207deac(void *slot)
{
    func_0207e7b0();
    func_0207de4c(slot);
    FIELD(u32, slot, 0x60) = 0x000fffff;
    func_0207e7bc();
    return 1;
}

/** Run func_0207def4 on the slot inside the shared lock. */
void func_0207ded8(void *slot)
{
    func_0207e7d4();
    func_0207def4(slot);
    func_0207e7e0();
}

/** Run func_0207df58 on the slot inside the shared lock. */
void func_0207df3c(void *slot)
{
    func_0207e7d4();
    func_0207df58(slot);
    func_0207e7e0();
}

/** Run func_0207dfd0 with both words inside the shared lock. */
void func_0207dfa4(void *slot, u32 first, u32 second)
{
    func_0207e7d4();
    func_0207dfd0(slot, first, second);
    func_0207e7e0();
}

/** Store both words in the borrowed slot while func_0207dfa4 holds the guard. */
void func_0207dfd0(void *slot, u32 first, u32 second)
{
    FIELD(u32, slot, 0x3c) = first;
    FIELD(u32, slot, 0x40) = second;
}

/** Guard the +0x34 write, including the limit lookup for negative values. */
void func_0207dfdc(void *slot, s32 value)
{
    func_0207e7d4();
    func_0207e000(slot, value);
    func_0207e7e0();
}

/** Copy a positive value to +0x34, or fall back to the +0x18 field when negative. */
void func_0207e000(void *slot, s32 value)
{
    if (value < 0)
        value = FIELD(s32, slot, 0x18);
    FIELD(s32, slot, 0x34) = value;
}

/** Increment the counter word at data_0217307c + 0x14. */
void func_0207e010(void)
{
    data_0217307c[5]++;
}

/** Advance one opened 100-byte slot through its provider stages: stage 1
 * completes the pending read and refreshes the block progress, stage 3 retries
 * the source and updates the retry counter, and the second half advances state
 * from stage 0 by requesting one provider chunk. */
void func_0207e028(void *slot)
{
    CriStream *provider;
    CriChunk first;
    CriChunk remaining;
    CriChunk chunk;
    s32 status;
    s32 count;
    s32 blocks;
    s32 limit;
    s32 total;

    provider = FIELD(CriStream *, slot, 4);
    status = func_02082f40(FIELD(void *, slot, 8));
    func_0207e7b0();
    if (FIELD(s8, slot, 2) == 1) {
        if (status == 1) {
            FIELD(u8, slot, 2) = 0;
            func_0207e7bc();
            count = FIELD(s32, slot, 0x24);
            func_020820d8((u8 *)slot + 0x28, count << 11, &first, &remaining);
            provider->vtbl->unk_20(provider, 1, &first);
            provider->vtbl->unk_1c(provider, 0, &remaining);
            FIELD(s32, slot, 0x5c) += FIELD(s32, slot, 0x24);
            FIELD(s32, slot, 0x38) += count << 11;
            FIELD(u32, slot, 0x28) = 0;
            FIELD(u32, slot, 0x2c) = 0;
            total = FIELD(s32, slot, 0x18);
            if (FIELD(s32, slot, 0x5c) == FIELD(s32, slot, 0x34)) {
                CriHook callback = FIELD(CriHook, slot, 0x3c);
                if (callback)
                    callback(FIELD(void *, slot, 0x40));
            }
            if (FIELD(s32, slot, 0x5c) >= total) {
                FIELD(u8, slot, 1) = 3;
            } else if (FIELD(u32, slot, 0x60) <= ((u32)FIELD(s32, slot, 0x38) >> 11) &&
                       FIELD(u32, slot, 0x60) < 0xfffff) {
                FIELD(u8, slot, 1) = 3;
            }
            FIELD(u32, slot, 0x50) = 0;
        } else if (status == 3) {
            FIELD(u8, slot, 2) = 0;
            func_0207e7bc();
            provider->vtbl->unk_1c(provider, 0, (u8 *)slot + 0x28);
            FIELD(u32, slot, 0x28) = 0;
            FIELD(u32, slot, 0x2c) = 0;
            if (func_0208316c(FIELD(void *, slot, 8)) == 0) {
                FIELD(u8, slot, 1) = 4;
            } else if ((s32)data_0217307c[4] >= 0 &&
                       FIELD(s32, slot, 0x50) >= (s32)data_0217307c[4]) {
                FIELD(u8, slot, 1) = 4;
            } else if (FIELD(s32, slot, 0x50) < 0x7fffffff) {
                FIELD(s32, slot, 0x50)++;
            }
        } else {
            func_0207e7bc();
        }
    } else {
        func_0207e7bc();
    }

    if (FIELD(s8, slot, 1) == 4)
        return;
    func_0207e7b0();
    if (FIELD(s8, slot, 2) == 0) {
        FIELD(u8, slot, 2) = 1;
        FIELD(u32, slot, 0x28) = 0;
        FIELD(u32, slot, 0x2c) = 0;
        func_0207e7bc();
        if (FIELD(s8, slot, 0x48) == 1 || FIELD(s8, slot, 0x4c) == 1) {
            FIELD(u8, slot, 2) = 0;
            return;
        }
        if (FIELD(s32, slot, 0x18) == 0) {
            FIELD(u8, slot, 2) = 0;
            FIELD(u32, slot, 0x24) = 0;
            FIELD(u8, slot, 1) = 3;
            return;
        }
        if (provider == 0 || provider->vtbl == 0) {
            FIELD(u8, slot, 2) = 0;
            func_0207e010();
            return;
        }
        if (FIELD(s32, slot, 0x44) - provider->vtbl->unk_24(provider, 0) >=
            FIELD(s32, slot, 0x20)) {
            FIELD(u8, slot, 2) = 0;
            return;
        }
        provider->vtbl->unk_18(provider, 0, FIELD(s32, slot, 0x1c), &chunk);
        blocks = chunk.size / 2048;
        limit = FIELD(s32, slot, 0x34) - FIELD(s32, slot, 0x5c);
        if (limit <= blocks)
            blocks = limit;
        limit = FIELD(s32, slot, 0x18) - FIELD(s32, slot, 0x5c);
        if (blocks >= limit)
            blocks = limit;
        limit = FIELD(s32, slot, 0x30);
        if (blocks >= limit)
            blocks = limit;
        func_02082e58(FIELD(void *, slot, 8), FIELD(s32, slot, 0xc) + FIELD(s32, slot, 0x5c), 0);
        if (FIELD(s32, slot, 0x60) != 0xfffff) {
            limit = FIELD(s32, slot, 0x60) - FIELD(s32, slot, 0x38) / 2048;
            if (blocks >= limit)
                blocks = limit;
        }
        FIELD(s32, slot, 0x24) = func_02082eb0(FIELD(void *, slot, 8), blocks, (u32)chunk.data);
        FIELD(u32, slot, 0x28) = (u32)chunk.data;
        FIELD(s32, slot, 0x2c) = chunk.size;
        if (FIELD(s32, slot, 0x24) > 0)
            return;
        provider->vtbl->unk_1c(provider, 0, (u8 *)slot + 0x28);
        FIELD(u32, slot, 0x28) = 0;
        FIELD(u32, slot, 0x2c) = 0;
        FIELD(u8, slot, 2) = 0;
        if (func_02082f40(FIELD(void *, slot, 8)) != 3)
            return;
        if (func_0208316c(FIELD(void *, slot, 8)) == 0) {
            FIELD(u8, slot, 1) = 4;
            return;
        }
        if ((s32)data_0217307c[4] >= 0 && FIELD(s32, slot, 0x50) >= (s32)data_0217307c[4]) {
            FIELD(u8, slot, 1) = 4;
            return;
        }
        if (FIELD(s32, slot, 0x50) < 0x7fffffff)
            FIELD(s32, slot, 0x50)++;
    } else {
        func_0207e7bc();
    }
}

/** Manage one 100-byte slot: apply completed state flags, open the configured
 * source through the provider handle when needed, size its block range from
 * the provider, and hand an active slot to func_0207e028. */
void func_0207e420(void *slot)
{
    s64 bytes;
    s32 blocks;
    s32 count;

    if (FIELD(s8, slot, 2) != 0)
        goto check_state;
    if (FIELD(s8, slot, 0x4c) == 1) {
        FIELD(u8, slot, 0x4c) = 0;
        if (FIELD(s8, slot, 0x4b) == 0)
            FIELD(u8, slot, 1) = 1;
    }
    if (FIELD(s8, slot, 0x4a) == 1) {
        if (FIELD(void *, slot, 8) != 0) {
            void *handle = FIELD(void *, slot, 8);
            FIELD(void *, slot, 8) = 0;
            func_02082db0(handle);
        }
        func_0207e7b0();
        FIELD(u8, slot, 0x4a) = 0;
        FIELD(u8, slot, 0x4d) = 0;
        func_0207e7bc();
    }
    func_0207e7b0();
    count = 0;
    if (FIELD(s8, slot, 0x49) == 1) {
        /* Repeating +0x49 here reproduces the original predicated comparison. */
        if (FIELD(s8, slot, 0x49) == 1 && FIELD(s8, slot, 0x4a) == 1)
            return;
        if (FIELD(s8, slot, 0x4d) == 0) {
            FIELD(u8, slot, 0x4d) = 1;
            func_0207e7bc();
            count = 1;
            if (FIELD(void *, slot, 8) == 0) {
                FIELD(void *, slot, 8) = func_02082b08((const char *)FIELD(u32, slot, 0x54),
                                                       FIELD(u32, slot, 0x58), 0);
                if (FIELD(void *, slot, 8) == 0) {
                    func_0207c23c(data_02145ee4, (const char *)FIELD(u32, slot, 0x54));
                    FIELD(u8, slot, 1) = 4;
                    FIELD(u8, slot, 0x4d) = 0;
                    FIELD(u8, slot, 0x49) = 0;
                    return;
                }
            }
        }
        if (FIELD(s8, slot, 0x4d) == 1) {
            if (count == 0)
                func_0207e7bc();
            if (FIELD(s8, slot, 0x49) == 1 && FIELD(s8, slot, 0x4a) == 1)
                return;
            if (FIELD(u32, slot, 0x58) == 0) {
                bytes = func_02083054(FIELD(void *, slot, 8));
                if (bytes < 0)
                    bytes = func_02082f98((const char *)FIELD(u32, slot, 0x54));
                blocks = (bytes + 0x7ff) / 2048;
            } else {
                func_02082e58(FIELD(void *, slot, 8), 0, 2);
                blocks = func_02082e00(FIELD(void *, slot, 8));
                bytes = blocks * 2048;
                func_02082e58(FIELD(void *, slot, 8), 0, 0);
            }
            if (FIELD(s64, slot, 0x10) == 0x7ffff800) {
                FIELD(s64, slot, 0x10) = bytes;
                FIELD(s32, slot, 0x18) = blocks;
            }
            if (FIELD(s32, slot, 0xc) > blocks)
                FIELD(s32, slot, 0xc) = blocks;
            if (FIELD(s32, slot, 0x18) + FIELD(s32, slot, 0xc) > blocks) {
                FIELD(s32, slot, 0x18) = blocks - FIELD(s32, slot, 0xc);
                FIELD(s64, slot, 0x10) = (s64)FIELD(s32, slot, 0x18) * 2048;
            }
            func_0207de08(slot, 0);
            FIELD(u8, slot, 0x49) = 0;
            if (func_02082f40(FIELD(void *, slot, 8)) == 3) {
                func_0207c23c(data_02145f10, (const char *)FIELD(u32, slot, 0x54));
                if (FIELD(void *, slot, 8) != 0) {
                    void *handle = FIELD(void *, slot, 8);
                    FIELD(void *, slot, 8) = 0;
                    func_02082db0(handle);
                }
                FIELD(u8, slot, 1) = 4;
                FIELD(u8, slot, 0x4d) = 0;
                FIELD(u8, slot, 0x49) = 0;
                return;
            }
        }
    } else {
        func_0207e7bc();
    }
check_progress:
    if (FIELD(s8, slot, 0x4b) == 1)
        FIELD(u8, slot, 0x4b) = 0;
check_state:
    if (FIELD(s8, slot, 1) == 2 && FIELD(s8, slot, 0x4d) == 1 &&
        FIELD(s8, slot, 0x49) == 0)
        func_0207e028(slot);
}

/** Enter the guard, run the ten-slot callback scan, then release the guard. */
void func_0207e6d8(void)
{
    func_0207e7d4();
    func_0207e6ec();
    func_0207e7e0();
}

/** Enter the guard, dispatch the callback table walker, then release the guard. */
void func_0207e748(void)
{
    func_0207e7d4();
    func_0207e75c();
    func_0207e7e0();
}

/** Dispatch registered callbacks through the table walker in func_02082f08. */
void func_0207e75c(void)
{
    func_02082f08();
}

/** The original entry at 0207e768 returns immediately without changing state. */
void func_0207e768(void)
{
    return;
}

/** Run func_0207e7a0 inside the shared lock and return its result after unlock. */
u32 func_0207e76c(void *slot, u32 first, u32 second)
{
    u32 result;

    func_0207e7d4();
    result = func_0207e7a0(slot, first, second);
    func_0207e7e0();
    return result;
}

/** Store the two words in the slot and report success to the caller at 0207e76c. */
u32 func_0207e7a0(void *slot, u32 first, u32 second)
{
    FIELD(u32, slot, 0x20) = first;
    FIELD(u32, slot, 0x1c) = second;
    return 1;
}

/** Enter the guard used around slot initialization in func_0207d9ac. */
void func_0207e7b0(void)
{
    func_0207ae14();
}

/** Release the guard after func_0207d9ac publishes the initialized slot. */
void func_0207e7bc(void)
{
    func_0207ae20();
}

/** Pass the borrowed state to the hook dispatcher and return its slot-scan decision. */
u32 func_0207e7c8(u32 *state)
{
    return func_02082788(state);
}

/** Enter the shared lock through the no-op stub at 0207ae2c. */
void func_0207e7d4(void)
{
    func_0207ae2c();
}

/** Release the shared lock through the no-op stub at 0207ae30. */
void func_0207e7e0(void)
{
    func_0207ae30();
}

/** Run func_0207e820 inside the lock stub pair and return the entry it produced. */
void *func_0207e7ec(s32 count, void *buffer, s32 bytes)
{
    void *result;

    func_0207ae2c();
    result = func_0207e820(count, buffer, bytes);
    func_0207ae30();
    return result;
}

/** Allocate one of the four 196-byte work records from the 64-byte-aligned
 * prefix of the caller's buffer and initialise its channel streams, provider,
 * player and range fields. Returns the record, or zero after cleanup on any
 * failure. */
void *func_0207e820(s32 count, void *buffer, s32 bytes)
{
    void *handle;
    u8 *record;
    s32 i;
    u8 *scan;
    s32 stride;
    s32 limit;
    s32 remaining;
    u8 *aligned;

    aligned = (u8 *)(((u32)buffer + 63) & ~63u);
    remaining = bytes - (s32)(aligned - (u8 *)buffer);
    if (count < 0 || buffer == 0 || bytes < 0) {
        func_0207c1e0(data_02145f44);
        return 0;
    }
    scan = data_02172a78;
    for (i = 0; i < 4; i++) {
        if (FIELD(s8, scan, 0) == 0)
            break;
        scan += 0xc4;
    }
    if (i == 4) {
        func_0207c1e0(data_02145f6c);
        return 0;
    }
    record = data_02172a78 + i * 0xc4;
    func_020119c0(record, 0, 196);
    FIELD(u8, record, 3) = (u8)count;
    stride = count * 0x1460;
    FIELD(s32, record, 0x20) = (s32)(aligned + stride * 2);
    FIELD(s32, record, 0x24) = (remaining - stride * 2 - 0x124) / 2048 * 2048;
    if (FIELD(s32, record, 0x24) < 0) {
        func_0207c1e0(data_02145f98);
        return 0;
    }
    FIELD(s32, record, 0x28) = 36;
    FIELD(s32, record, 0xac) = FIELD(s32, record, 0x24) + FIELD(s32, record, 0x28) + FIELD(s32, record, 0x20);
    FIELD(s32, record, 0x2c) = (s32)aligned;
    FIELD(s32, record, 0x30) = 2048;
    FIELD(s32, record, 0x34) = 2144;
    FIELD(u32, record, 0x14) = 0;
    handle = func_02080bd0((void *)FIELD(s32, record, 0x20),
                           FIELD(s32, record, 0x24), FIELD(s32, record, 0x28));
    FIELD(void *, record, 0x10) = handle;
    if (handle == 0) {
        func_0207ebcc(record);
        return 0;
    }
    handle = func_0207dbc0(handle, 0);
    FIELD(void *, record, 8) = handle;
    if (handle == 0) {
        func_0207ebcc(record);
        return 0;
    }
    for (i = 0; i < count; i++) {
        handle = func_02080bd0((u8 *)FIELD(s32, record, 0x2c) + FIELD(s32, record, 0x34) * i * 2,
                               FIELD(s32, record, 0x30) * 2,
                               (FIELD(s32, record, 0x34) - FIELD(s32, record, 0x30)) * 2);
        ((void **)record)[i + 6] = handle;
        if (handle == 0) {
            func_0207ebcc(record);
            return 0;
        }
    }
    handle = func_0207c868(FIELD(s32, record, 0x10), count, (void **)(record + 0x18));
    FIELD(void *, record, 4) = handle;
    if (handle == 0) {
        func_0207ebcc(record);
        return 0;
    }
    limit = func_02083978((u32 *)(record + 0x18), count, (s32)(aligned + count * 4288));
    FIELD(s32, record, 0xc) = limit;
    if (limit == 0) {
        func_0207ebcc(record);
        return 0;
    }
    handle = func_0208d658(FIELD(void *, record, 0x10));
    FIELD(void *, record, 0x94) = handle;
    if (handle == 0) {
        func_0207ebcc(record);
        return 0;
    }
    func_0208d668(handle, FIELD(void *, record, 8));
    func_0207ae14();
    FIELD(u32, record, 0x38) = FIELD(u32, data_0217347c, 0x28);
    FIELD(s16, record, 0x3c) = (s16)(FIELD(s32, record, 0x24) / 2048);
    FIELD(s16, record, 0x3e) = (s16)((float)FIELD(s16, record, 0x3c) * 0.85f);
    FIELD(s16, record, 0x40) = 0;
    for (i = 0; i < count; i++)
        ((s16 *)record)[33 + i] = -128;
    FIELD(s16, record, 0x46) = 0;
    FIELD(u8, record, 0x6c) = 1;
    FIELD(u32, record, 0x54) = 0;
    FIELD(u32, record, 0x58) = 0;
    FIELD(u32, record, 0x5c) = 0;
    FIELD(s16, record, 0x60) = 0;
    FIELD(u32, record, 0x64) = 0;
    FIELD(s16, record, 0x68) = 0;
    FIELD(s16, record, 0x6a) = 0;
    FIELD(u8, record, 0x6d) = 1;
    FIELD(u8, record, 0x72) = 0;
    FIELD(u32, record, 0x88) = 0;
    func_0207f60c(record, 0);
    func_0207f2d0(record, 1);
    FIELD(u8, record, 0) = 1;
    func_0207ae20();
    return record;
}

/** Run func_0207eb70 inside the lock stub pair and return the entry it produced. */
void *func_0207eb44(void *buffer, s32 bytes)
{
    void *result;

    func_0207ae2c();
    result = func_0207eb70(buffer, bytes);
    func_0207ae30();
    return result;
}

/** Request one entry from the caller's buffer and propagate allocation failure. */
void *func_0207eb70(void *buffer, s32 bytes)
{
    void *work = func_0207e820(1, buffer, bytes);

    if (!work)
        return 0;
    return work;
}

/** Notify the optional callback at shared offset +0x30 before processing work. */
void func_0207eb90(void *work)
{
    WorkCallback callback = FIELD(WorkCallback, data_0217347c, 0x30);

    if (callback)
        callback(work);
}

/** Tear down one 196-byte work record: release its player, provider, slot,
 * stream and hook resources, then clear the whole record. */
void func_0207ebcc(void *work)
{
    CriStream *object;
    s32 i;

    if (work == 0) {
        func_0207c1e0(data_02145fc8);
        return;
    }
    func_0207eb90(work);
    if (FIELD(s8, work, 0) == 1)
        func_0207efbc(work);
    if (FIELD(void *, work, 0xc) != 0) {
        object = FIELD(CriStream *, work, 0xc);
        FIELD(u32, work, 0xc) = 0;
        func_02083984(object);
    }
    if (FIELD(void *, work, 4) != 0) {
        object = FIELD(CriStream *, work, 4);
        FIELD(u32, work, 4) = 0;
        func_0207c978(object);
    }
    object = FIELD(CriStream *, work, 8);
    if (object != 0) {
        FIELD(u32, work, 8) = 0;
        func_0207dfa4(object, 0, 0);
        func_0207dc1c(object);
    }
    if (FIELD(void *, work, 0x94) != 0) {
        object = FIELD(CriStream *, work, 0x94);
        FIELD(u32, work, 0x94) = 0;
        func_0208d65c(object);
    }
    func_0207ae14();
    if (FIELD(void *, work, 0x10) != 0) {
        object = FIELD(CriStream *, work, 0x10);
        FIELD(u32, work, 0x10) = 0;
        object->vtbl->unk_0c(object);
    }
    for (i = 0; i < FIELD(s8, work, 3); i++) {
            object = ((CriStream **)work)[i + 6];
            if (object != 0) {
                ((CriStream **)work)[i + 6] = 0;
                object->vtbl->unk_0c(object);
            }
            object = ((CriStream **)work)[i + 30];
            if (object != 0) {
                ((CriStream **)work)[i + 30] = 0;
                object->vtbl->unk_0c(object);
            }
            object = ((CriStream **)work)[i + 32];
            if (object != 0) {
                ((CriStream **)work)[i + 32] = 0;
                object->vtbl->unk_0c(object);
            }
        }
    if (FIELD(void *, work, 0x74) != 0) {
        object = FIELD(CriStream *, work, 0x74);
        FIELD(u32, work, 0x74) = 0;
        func_0208d638(object);
    }
    func_020119c0(work, 0, 196);
    FIELD(u8, work, 0) = 0;
    func_0207ae20();
}

/** Guard the work processing in func_0207ebcc, including its callback. */
void func_0207ebb0(void *work)
{
    func_0207ae2c();
    func_0207ebcc(work);
    func_0207ae30();
}

/** Enter the lock, run the four-slot callback scan, then release the lock. */
void func_0207ed58(void)
{
    func_0207ae2c();
    func_0207ed6c();
    func_0207ae30();
}

/** Keep work locked through the null check and processing in func_0207efbc. */
void func_0207efa0(void *work)
{
    func_0207ae2c();
    func_0207efbc(work);
    func_0207ae30();
}

/** Run func_0207f044 on the object inside the lock stub pair, returning its result. */
s32 func_0207f020(void *self)
{
    s32 result;

    func_0207ae2c();
    result = func_0207f044(self);
    func_0207ae30();
    return result;
}

/** Read the signed byte at +0x01, or report data_02146018 and return -1 for a null object. */
s32 func_0207f044(void *self)
{
    if (self != 0)
        return FIELD(s8, self, 0x01);
    func_0207c1e0(data_02146018);
    return -1;
}

/** Run func_0207f08c on the object inside the lock stub pair, returning its result. */
s32 func_0207f068(void *self)
{
    s32 result;

    func_0207ae2c();
    result = func_0207f08c(self);
    func_0207ae30();
    return result;
}

/** Run func_0207f0f4 with all three arguments inside the lock stub pair. */
void func_0207f0c8(void *self, u32 first, u32 second)
{
    func_0207ae2c();
    func_0207f0f4(self, first, second);
    func_0207ae30();
}

/** Set one channel value on a 196-byte work record: validate the record and
 * channel index, clamp the value to [-15, 15] while preserving -128, fold in
 * the provider adjustment when +0xa9 is set, store the halfword at
 * +0x42/+0x44 and forward the computed value to the player. */
void func_0207f0f4(void *self, u32 index, s32 value)
{
    s32 adjustment;
    s32 result;

    if (self == 0) {
        func_0207c1e0(data_0214606c);
        return;
    }
    if (index != 0 && index != 1) {
        func_0207c1e0(data_021460a0);
        return;
    }
    if (value != -128) {
        if (value < -15)
            value = -15;
        else if (value > 15)
            value = 15;
    }
    if (FIELD(s8, self, 0xa9) == 1) {
        adjustment = func_0207d884(FIELD(void *, self, 4), index);
        if (adjustment == -128)
            adjustment = 0;
    } else {
        adjustment = 0;
    }
    if (data_02172a60 == 0) {
        if (value == -128) {
            if (func_0207d7a0(FIELD(void *, self, 4)) == 2) {
                if (index == 0)
                    result = -15;
                else
                    result = 15;
            } else {
                result = 0;
            }
            result += adjustment;
        } else {
            result = value + adjustment;
        }
    } else {
        result = 0;
    }
    FIELD(s16, (u8 *)self + index * 2, 0x42) = (s16)value;
    if ((s32)index < FIELD(s8, self, 3)) {
        func_02083a08(FIELD(void *, self, 0xc), index, result);
        return;
    }
    func_0207c1e0(data_021460cc);
}

/** Run func_0207f238 on the object and value inside the lock stub pair. */
void func_0207f214(void *self, s32 value)
{
    func_0207ae2c();
    func_0207f238(self, value);
    func_0207ae30();
}

/** Run func_0207f2ac on the object inside the lock stub pair, returning its result. */
s32 func_0207f288(void *self)
{
    s32 result;

    func_0207ae2c();
    result = func_0207f2ac(self);
    func_0207ae30();
    return result;
}

/** Read the signed halfword at +0x40, or report data_02146124 and return 0 for a null object. */
s32 func_0207f2ac(void *self)
{
    if (self != 0)
        return FIELD(s16, self, 0x40);
    func_0207c1e0(data_02146124);
    return 0;
}

/** Update only the low byte of the supplied value at work offset 0xa9. */
void func_0207f2d0(void *work, u32 value)
{
    FIELD(u8, work, 0xa9) = (u8)value;
}

/** Publish both shared words under a single lock. */
void func_0207f2d8(u32 value)
{
    func_0207ae2c();
    func_0207f2f4(value);
    func_0207ae30();
}

/** Publish the same value into the two words at +0x28 and +0x2c of data_0217347c. */
void func_0207f2f4(u32 value)
{
    FIELD(u32, data_0217347c, 0x28) = value;
    FIELD(u32, data_0217347c, 0x2c) = value;
}

/** Run func_0207f31c between the lock stub func_0207ae2c and unlock stub func_0207ae30. */
void func_0207f308(void)
{
    func_0207ae2c();
    func_0207f31c();
    func_0207ae30();
}

/** Run func_0207f428 on the object and value inside the lock stub pair. */
void func_0207f404(void *self, s32 value)
{
    func_0207ae2c();
    func_0207f428(self, value);
    func_0207ae30();
}

extern void func_0207dcb4(void *slot, u32 first, u32 second, u32 third, u64 bytes);
extern void func_0207c3cc(void);
extern void func_020065fc(u32 delay);
extern u32 data_02172a58;
extern u8 data_02172a78[];
extern const char data_02146040[];
extern const char data_021460f8[];
extern s32 func_0207d7a0(void *provider);
extern s32 func_0207d83c(const void *provider);
extern void func_020839fc(void *object, s32 value);

/** Hold the slot lock while func_0207dcb4 rounds the byte count to 2048-byte blocks. */
void func_0207dc68(void *slot, u32 first, u32 second, u32 third, u64 bytes)
{
    func_0207e7d4();
    func_0207dcb4(slot, first, second, third, bytes);
    func_0207e7e0();
}

extern u32 data_02173080[];
extern u8 data_02173094[];
extern const char data_02145ff0[];
extern const char data_02146150[];
extern s32 data_02145f3c;
extern s32 data_02172a64;
extern u32 func_0207e7c8(u32 *state);
extern void func_0207e420(void *slot);
extern void func_0207eda4(void *work, s32 value);
extern void func_0207ef20(void *work);
extern void func_0208d62c(void *arg);
extern void func_0208d630(void *arg);
extern void func_0208d66c(void *arg);
extern void func_0208399c(void *player, s32 value);
extern void func_020839a8(void *player, s32 value);
extern s32 func_0207c9c0(void *provider, s32 value);
extern void func_0207c9f8(void *provider);
extern void func_0207ca10(void *provider);
extern s32 func_0207d730(void *provider);
extern s32 func_0207d800(void *provider);
extern s32 func_0207d82c(void *provider);
extern void func_0207d6c4(void);
extern void func_020806a0(void *work);
extern void func_020839d8(void);
extern void func_0207dc68(void *slot, u32 first, u32 second, u32 third, u64 bytes);
extern void func_0207dfdc(void *slot, s32 value);
extern void func_0207dfa4(void *slot, u32 first, u32 second);
extern s32 func_0207de08(void *object, s32 value);
extern void func_0207ded8(void *slot);
extern void func_0207dd20(void *slot);
extern s32 func_0207de88(void *slot);
extern u32 func_0207e76c(void *slot, u32 first, u32 second);
extern void func_0207f404(void *self, s32 value);
extern void func_0207ae14(void);
extern void func_0207ae20(void);

/** Under the guard, store the stream parameters and the byte count, rounded up to 2048-byte blocks at +0x18. */
void func_0207dcb4(void *slot, u32 first, u32 second, u32 third, u64 bytes)
{
    func_0207e7b0();
    FIELD(u32, slot, 0x0c) = third;
    FIELD(u64, slot, 0x10) = bytes;
    FIELD(s32, slot, 0x18) = (s64)(bytes + 0x7ff) / 2048;
    FIELD(u32, slot, 0x54) = first;
    FIELD(u32, slot, 0x58) = second;
    FIELD(u8, slot, 0x49) = 1;
    func_0207e7bc();
}

/** After both slot operations, service pending work until both flags clear. */
void func_0207dd88(void *slot)
{
    func_0207df3c(slot);
    func_0207dd20(slot);
    for (;;) {
        if (FIELD(s8, slot, 0x4d) == 0 && FIELD(s8, slot, 0x4a) == 0)
            break;
        func_0207c3cc();
        if (data_02172a58)
            func_020065fc(1);
    }
}

/** Reset slot progress and select state 2 for a nonzero block count, 3 otherwise. */
void func_0207de4c(void *slot)
{
    FIELD(u32, slot, 0x38) = 0;
    FIELD(u32, slot, 0x50) = 0;
    FIELD(u8, slot, 1) = FIELD(u32, slot, 0x18) == 0 ? 3 : 2;
    FIELD(u8, slot, 2) = 0;
    FIELD(u32, slot, 0x28) = 0;
    FIELD(u32, slot, 0x2c) = 0;
    FIELD(u8, slot, 0x4b) = 1;
}

/** Under the guard, update flags for state (2, 1) or switch to state 1. */
void func_0207def4(void *slot)
{
    func_0207e7b0();
    if (FIELD(s8, slot, 1) == 2 && FIELD(s8, slot, 2) == 1) {
        FIELD(u8, slot, 0x4c) = 1;
        if (FIELD(s8, slot, 0x4b) == 1)
            FIELD(u8, slot, 0x4b) = 0;
    } else {
        FIELD(u8, slot, 1) = 1;
    }
    func_0207e7bc();
}

/** Service the slot until it reaches state 1 with the word at +0x28 cleared. */
void func_0207df58(void *slot)
{
    func_0207ded8(slot);
    for (;;) {
        if (FIELD(s8, slot, 1) == 1 && FIELD(u32, slot, 0x28) == 0)
            break;
        func_0207c3cc();
        if (data_02172a58)
            func_020065fc(1);
    }
}

/** When func_0207e7c8 allows it, service each active one of the ten 100-byte slots, then clear the pending word. */
void func_0207e6ec(void)
{
    int i;
    u8 *slot;

    if (func_0207e7c8(data_02173080) == 0)
        return;
    slot = data_02173094;
    for (i = 0; i < 10; slot += 100, i++) {
        if (FIELD(s8, slot, 0) == 1)
            func_0207e420(slot);
    }
    data_0217307c[1] = 0;
}

/** Dispatch only active entries in the four-record work table. */
void func_0207ed6c(void)
{
    int i;
    u8 *work;

    work = data_02172a78;
    for (i = 0; i < 4; work += 0xc4, i++) {
        if (FIELD(s8, work, 0) == 1)
            func_0207ebcc(work);
    }
}

/** Notify every attached stream, restart the provider at the given position and reset the playback fields. */
void func_0207eda4(void *work, s32 value)
{
    int i;

    for (i = 0; i < FIELD(s8, work, 3); i++) {
        CriStream *stream = ((CriStream **)((u8 *)work + 0x18))[i];
        stream->vtbl->unk_14(stream);
    }
    func_0207c9c0(FIELD(void *, work, 4), value);
    FIELD(s32, work, 0x14) = value;
    func_0207c9f8(FIELD(void *, work, 4));
    FIELD(u8, work, 1) = 1;
    FIELD(u32, work, 0x4c) = 0;
    FIELD(u8, work, 0x71) = 0;
    FIELD(s32, work, 0x8c) = 0x7fffffff;
    FIELD(s32, work, 0x90) = -1;
    FIELD(u32, work, 0x9c) = 0;
    FIELD(u32, work, 0xa4) = 0;
    FIELD(s32, work, 0xa0) = data_02172a64;
    FIELD(u32, work, 0xc0) = 0;
    if (FIELD(s8, work, 2) == 4)
        func_0207f404(work, 0);
    if (FIELD(void *, work, 0x74))
        func_0208d62c(FIELD(void *, work, 0x74));
}

/** Configure the slot at +8 (window from the halfwords at +0x3c/+0x3e, defaults, 2048-byte block count) and restart through func_0207eda4. */
void func_0207ee64(void *work, u32 first, u32 second, u32 third, s32 blocks)
{
    func_0207e76c(FIELD(void *, work, 8), FIELD(s16, work, 0x3e) << 11, FIELD(s16, work, 0x3c) << 11);
    func_0207dfdc(FIELD(void *, work, 8), data_02145f3c);
    func_0207dfa4(FIELD(void *, work, 8), 0, 0);
    func_0207de08(FIELD(void *, work, 8), 0);
    func_0207ded8(FIELD(void *, work, 8));
    func_0207dd20(FIELD(void *, work, 8));
    func_0207dc68(FIELD(void *, work, 8), first, second, third, (s64)blocks << 11);
    func_0207de88(FIELD(void *, work, 8));
    func_0207eda4(work, FIELD(s32, work, 0x10));
}

/** Under the guard, silence the player at +0xc, stop the provider, release the stream in state 2, pass +0x74 to the
 *  func_0208d630 hook when set, then clear the stream word and the state bytes. */
void func_0207ef20(void *work)
{
    CriStream *stream;

    func_0207ae14();
    func_0208399c(FIELD(void *, work, 0xc), 0);
    func_020839a8(FIELD(void *, work, 0xc), 0);
    func_0207ca10(FIELD(void *, work, 4));
    if (FIELD(s8, work, 2) == 2) {
        stream = FIELD(CriStream *, work, 0x14);
        if (stream) {
            FIELD(CriStream *, work, 0x14) = 0;
            stream->vtbl->unk_0c(stream);
        }
    }
    if (FIELD(void *, work, 0x74))
        func_0208d630(FIELD(void *, work, 0x74));
    FIELD(u32, work, 0x14) = 0;
    FIELD(u8, work, 1) = 0;
    FIELD(u8, work, 0xa8) = 0;
    func_0207ae20();
}

/** Report a null handle via data_02145ff0; otherwise stop the slot at +8, in state 4 notify the hook and stream, then run func_0207ef20. */
void func_0207efbc(void *work)
{
    CriStream *stream;

    if (!work) {
        func_0207c1e0(data_02145ff0);
        return;
    }
    if (FIELD(void *, work, 8))
        func_0207dd20(FIELD(void *, work, 8));
    if (FIELD(s8, work, 2) == 4) {
        func_0208d66c(FIELD(void *, work, 0x94));
        stream = FIELD(CriStream *, work, 0x14);
        if (stream)
            stream->vtbl->unk_14(stream);
    }
    func_0207ef20(work);
}

/** Query the provider from state 2 onward, returning -1 for a missing object. */
s32 func_0207f08c(void *self)
{
    if (!self) {
        func_0207c1e0(data_02146040);
        return -1;
    }
    if (FIELD(s8, self, 1) < 2)
        return 0;
    return func_0207d7a0(FIELD(void *, self, 4));
}

/** Store the signed halfword and apply it with the optional provider adjustment. */
void func_0207f238(void *self, s32 value)
{
    s32 adjustment;

    if (!self) {
        func_0207c1e0(data_021460f8);
        return;
    }
    FIELD(s16, self, 0x40) = (s16)value;
    adjustment = FIELD(s8, self, 0xa9) == 1 ? func_0207d83c(FIELD(void *, self, 4)) : 0;
    func_020839fc(FIELD(void *, self, 0xc), FIELD(s16, self, 0x40) + adjustment);
}

/** Run one service pass unless one is already active: hooks at +0x18, +0x08, +0x00 and +0x10 of data_0217347c bracket the four-record scan, with +0x24 tracking the phase. */
void func_0207f31c(void)
{
    int i;
    u8 *work;

    func_0207ae14();
    if (FIELD(u32, data_0217347c, 0x24)) {
        func_0207ae20();
        return;
    }
    FIELD(u32, data_0217347c, 0x24) = 1;
    func_0207ae20();
    if (FIELD(CriHook, data_0217347c, 0x18))
        FIELD(CriHook, data_0217347c, 0x18)(FIELD(void *, data_0217347c, 0x14));
    func_0207d6c4();
    FIELD(u32, data_0217347c, 0x24) = 2;
    work = data_02172a78;
    for (i = 0; i < 4; work += 0xc4, i++) {
        if (FIELD(s8, work, 0) == 1)
            func_020806a0(work);
    }
    FIELD(u32, data_0217347c, 0x24) = 3;
    if (FIELD(CriHook, data_0217347c, 0x08))
        FIELD(CriHook, data_0217347c, 0x08)(FIELD(void *, data_0217347c, 0x04));
    func_020839d8();
    if (FIELD(CriHook, data_0217347c, 0x00))
        FIELD(CriHook, data_0217347c, 0x00)(FIELD(void *, data_0217347c, 0x1c));
    FIELD(u32, data_0217347c, 0x24) = 0;
    if (FIELD(CriHook, data_0217347c, 0x10))
        FIELD(CriHook, data_0217347c, 0x10)(FIELD(void *, data_0217347c, 0x0c));
}

/** Report a null handle via data_02146150. Otherwise, when resuming (+0x6c was 1, value 0) outside state 4, place the
 *  +0xc0 position inside the provider's 2048-byte aligned window, then store value at +0x6c. */
void func_0207f428(void *self, s32 value)
{
    CriStream *stream;
    s32 pos;
    s32 cur;
    s32 lo;
    s32 span;

    if (!self) {
        func_0207c1e0(data_02146150);
        return;
    }
    stream = FIELD(CriStream *, self, 0x14);
    if (stream == 0)
        pos = 0;
    else
        pos = stream->vtbl->unk_24(stream, 1);
    if (FIELD(s8, self, 2) != 4 && FIELD(s8, self, 0x6c) == 1 && value == 0) {
        cur = pos + func_0207d730(FIELD(void *, self, 4));
        lo = (func_0207d800(FIELD(void *, self, 4)) + 0x7ff) / 2048;
        span = (func_0207d82c(FIELD(void *, self, 4)) + 0x7ff) / 2048 * 2048 - lo * 2048;
        if (span <= 0)
            FIELD(s32, self, 0xc0) = 0;
        else
            FIELD(s32, self, 0xc0) = span * ((cur - lo * 2048) / span) + lo * 2048;
    }
    FIELD(u8, self, 0x6c) = value;
}
