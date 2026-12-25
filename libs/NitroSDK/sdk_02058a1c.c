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

extern Unk058a1cPool data_0216a0f4;
extern Unk058a1cGlobal data_0216a0fc;
extern u8 data_0216a100[];
extern Unk058a1cResult data_02169968;
extern void func_02008848(void *dest, s32 value, u32 size);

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
