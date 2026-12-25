#include "types.h"

/*
 * Borrowed views of the globals and object layouts established by this TU's
 * ARM instructions. Providers retain ownership of the storage; this unit only
 * reads or writes the offsets shown here.
 */

/** Pool header at data_0216a0f4: element count followed by the record base. */
typedef struct Unk058a1cPool {
    u32 count;      /* +0x00 */
    void *records;  /* +0x04 */
} Unk058a1cPool;

/** Object prefix used by the accessor at func_0205ad0c (fields +0x4c/+0x50). */
typedef struct Unk058a1cState {
    u8 pad_0000[0x4c];
    u32 unk_4c; /* +0x4c */
    u32 unk_50; /* +0x50 */
} Unk058a1cState;

/** Object prefix at data_0216a0fc: a pointer plus a field at +0x84. */
typedef struct Unk058a1cGlobal {
    void *unk_00;              /* +0x00 */
    u8 pad_04[0x80];
    u32 unk_84;                /* +0x84 */
} Unk058a1cGlobal;

/** Three-word result block at data_02169968. */
typedef struct Unk058a1cResult {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
} Unk058a1cResult;

/** 12-byte record reached through a table entry's +0x00 pointer; six halfwords. */
typedef struct Unk058a1cRecord {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
    u16 unk_08;
    u16 unk_0a;
} Unk058a1cRecord;

/** 24-byte table entry; the +0x00 pointer is the page of 128 records. */
typedef struct Unk058a1cEntry {
    Unk058a1cRecord *records; /* +0x00 */
    u8 pad_04[0x11];          /* +0x04 .. +0x14 */
    u8 unk_15;                /* +0x15: boolean state flag */
    u8 pad_16[2];             /* +0x16 .. +0x17 */
} Unk058a1cEntry;

/** Three-word state block at data_02143bb0 filled by func_02059ce8. */
typedef struct Unk058a1cQueue {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
} Unk058a1cQueue;

/** Provider-owned transfer buffer reached from the copy state's +0x14 pointer. */
typedef struct Unk058a1cCopyBuffer {
    u8 pad_00[0x10];
    void *unk_10; /* +0x10: bulk copy/fill destination */
} Unk058a1cCopyBuffer;

/** Copy state whose +0x14 context and +0x30 size configure the bulk helpers. */
typedef struct Unk058a1cCopyState {
    u8 pad_00[0x14];
    Unk058a1cCopyBuffer *unk_14; /* +0x14 */
    u8 pad_18[0x18];
    u32 unk_30; /* +0x30: transfer size in bytes */
} Unk058a1cCopyState;

extern Unk058a1cPool data_0216a0f4;
extern Unk058a1cGlobal data_0216a0fc;
extern u8 data_0216a100[];
extern Unk058a1cResult data_02169968;
extern Unk058a1cQueue data_02143bb0;
extern void func_02008644(u32 value, void *dest, u32 size);
extern void func_02008848(void *dest, s32 value, u32 size);
extern void func_02008904(const void *src, void *dest, u32 size);

/* Stores the three-word result block; the caller owns the values. */
void func_02059cd8(u32 first, u32 second, u32 third)
{
    data_02169968.unk_00 = first;
    data_02169968.unk_04 = second;
    data_02169968.unk_08 = third;
}

/* Returns the shared pool header at data_0216a0f4. */
Unk058a1cPool *func_0205a990(void)
{
    return &data_0216a0f4;
}

/* Clears the pool's 92-byte record area through the SDK fill helper. */
void func_0205aa54(void *records)
{
    func_02008848(records, 0, 92);
}

/* Returns the pool's element count. */
u32 func_0205aa68(void)
{
    return func_0205a990()->count;
}

/* Advances 28 bytes into the caller's object, yielding its following member. */
void *func_0205accc(void *object)
{
    return (u8 *)object + 28;
}

/* Stores the two state words; which field is which follows the original stores. */
void func_0205ad0c(Unk058a1cState *state, u32 value_50, u32 value_4c)
{
    state->unk_50 = value_50;
    state->unk_4c = value_4c;
}

/* Address of the path buffer at data_0216a100, used by the SDK path helpers. */
u8 *func_0205ad6c(void)
{
    return data_0216a100;
}

/* Returns the record-base pointer held by the global at data_0216a0fc. */
void *func_0205ad8c(void)
{
    return data_0216a0fc.unk_00;
}

/* Copies the state words at +0x50 and +0x4c into the two caller pointers. */
void func_0205ad18(Unk058a1cState *state, u32 *value_50, u32 *value_4c)
{
    *value_50 = state->unk_50;
    *value_4c = state->unk_4c;
}

/* Stores the two words in the global at data_0216a0fc (+0x00 and +0x84). */
void func_0205ad78(void *value_00, u32 value_84)
{
    data_0216a0fc.unk_00 = value_00;
    data_0216a0fc.unk_84 = value_84;
}

/* Returns entry `index` of the 24-byte table reached through data_0216a0fc. */
Unk058a1cEntry *func_0205ad9c(u32 index)
{
    return &((Unk058a1cEntry *)func_0205ad8c())[index];
}

/* Reports whether entry `index` of the 24-byte table has its +0x15 flag set. */
u32 func_02058af8(Unk058a1cEntry *entries, u32 index)
{
    return entries[index].unk_15 != 0;
}

/* Fills data_02143bb0: word 0 = 16, word 1 = second arg, word 2 = first arg. */
void func_02059ce8(u32 value_08, u32 value_04)
{
    data_02143bb0.unk_08 = value_08;
    data_02143bb0.unk_04 = value_04;
    data_02143bb0.unk_00 = 16;
}

/* Returns the 12-byte record selected by the low 7 bits within the high-bit page. */
Unk058a1cRecord *func_02059c4c(u32 index)
{
    Unk058a1cEntry *entry = func_0205ad9c(index >> 7);

    return &entry->records[index & 0x7f];
}

/* Tail-calls the bulk copy helper with the state's buffer and +0x30 size. */
void func_02059ea8(Unk058a1cCopyState *state, const void *src)
{
    func_02008904(src, state->unk_14->unk_10, state->unk_30);
}

/* Tail-calls the bulk fill helper with the state's buffer and +0x30 size. */
void func_02059ec8(Unk058a1cCopyState *state, u32 value)
{
    func_02008644(value, state->unk_14->unk_10, state->unk_30);
}
