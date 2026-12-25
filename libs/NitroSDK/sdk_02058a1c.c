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

/** 92-byte pool record; the +0x58 byte marks a record as in use. */
typedef struct Unk058a1cPoolRecord {
    u8 pad_00[0x58];
    u8 unk_58;        /* +0x58: nonzero once the record is allocated */
    u8 pad_59[0x03];  /* +0x59 .. +0x5b */
} Unk058a1cPoolRecord;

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
    Unk058a1cRecord *records; /* +0x00: also the animation link freed on release */
    u32 unk_04;               /* +0x04: render-object pool base */
    u32 unk_08;               /* +0x08: render-object index */
    u8 pad_0c[8];             /* +0x0c .. +0x13 */
    u8 unk_14;                /* +0x14: low byte of a word also read whole */
    u8 unk_15;                /* +0x15: boolean state flag */
    u8 pad_16[2];             /* +0x16 .. +0x17 */
} Unk058a1cEntry;

/** Object behind the entry's +0x00 pointer for func_02058b14. */
typedef struct Unk058a1cB14State {
    s32 unk_00;   /* +0x00: value in 4096ths */
    u8 pad_04[4];
    void *unk_08; /* +0x08: object whose +0x04 halfword bounds unk_00 */
} Unk058a1cB14State;

/** Entry view for func_02058b14: +0x00 points at the scaled-value state. */
typedef struct Unk058a1cB14Entry {
    Unk058a1cB14State *state; /* +0x00 */
    u32 unk_04;               /* +0x04 */
    u32 unk_08;               /* +0x08 */
    u8 pad_0c[8];             /* +0x0c .. +0x13 */
    u8 unk_14;                /* +0x14 */
    u8 unk_15;                /* +0x15 */
    u8 pad_16[2];             /* +0x16 .. +0x17 */
} Unk058a1cB14Entry;

/** Work prefix bound by func_0205ac68: two words, 16-byte copy and two halfwords. */
typedef struct Unk058a1cAC68 {
    u8 pad_00[0x0c];
    u32 unk_0c;       /* +0x0c */
    u32 unk_10;       /* +0x10 */
    u8 unk_14[0x14];  /* +0x14 .. +0x27: receives the 16-byte copy at +0x18 */
    u16 unk_28;       /* +0x28: fourth out value */
    u16 unk_2a;       /* +0x2a: third out value */
    u8 pad_2c[0x2c];  /* +0x2c .. +0x57 */
    u8 unk_58;        /* +0x58: set to one once bound */
} Unk058a1cAC68;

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

/** 60-byte slot in the data_02169974 table; the +0x38 word is the busy marker. */
typedef struct Unk058a1cSlot {
    u8 pad_00[0x38];
    u32 unk_38; /* +0x38 */
} Unk058a1cSlot;

/** Object prefix for the release helper: +0x28 allocation, +0x38 cleared with it. */
typedef struct Unk058a1cE7c {
    u8 pad_00[0x28];
    void *unk_28; /* +0x28: allocation released by func_02053000 */
    u8 pad_2c[0x0c];
    u32 unk_38; /* +0x38: cleared after the release */
} Unk058a1cE7c;

/** Object prefix filled by func_02058b78; two halfword flags sit at +0x34/+0x36. */
typedef struct Unk058a1cB78 {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1c;
    u32 unk_20;
    u8 pad_24[0x10];
    u16 unk_34;
    u16 unk_36;
} Unk058a1cB78;

extern Unk058a1cPool data_0216a0f4;
extern Unk058a1cGlobal data_0216a0fc;
extern Unk058a1cSlot data_02169974[32];
extern u8 data_0216a100[];
extern Unk058a1cResult data_02169968;
extern Unk058a1cQueue data_02143bb0;
extern void func_02007e94(void);
extern void func_02008644(u32 value, void *dest, u32 size);
extern void func_02008848(void *dest, s32 value, u32 size);
extern void func_02008904(const void *src, void *dest, u32 size);
extern void *func_02052fe0(u32 size);
extern void func_02053000(void *block);
extern Unk058a1cPool *func_0205a990(void);
extern void func_0205aa78(void *bounds, u32 *first, u32 *second, u16 *third, u16 *fourth);
extern void func_02021994(void *render, void *item);
extern int Unk05ae50_Unk_05b358(void *work);
extern void func_02058fd0(void *provider, u32 index, void *packet);
extern void func_020151fc(void *dest, const void *source, u32 size);
extern u32 func_02015118(const char *text);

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

/* Returns the index of the first free (null +0x00) entry of a 128-entry table. */
s32 func_02058a64(Unk058a1cEntry *entries)
{
    s32 i;

    for (i = 0; i < 128; i++) {
        if (entries[i].records == 0) return i;
    }
    return -1;
}

/*
 * Fills the object prefix from seven caller values. The +0x0c/+0x10 words both
 * receive the fourth argument and the two halfword flags at +0x34/+0x36 are set
 * to one; the original stmib groups the +0x04/+0x08 stores.
 */
void func_02058b78(Unk058a1cB78 *object, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6)
{
    object->unk_00 = a1;
    object->unk_04 = a2;
    object->unk_08 = a3;
    object->unk_0c = a4;
    object->unk_10 = a4;
    object->unk_14 = a5;
    object->unk_18 = a6;
    object->unk_1c = 0;
    object->unk_20 = 0;
    object->unk_34 = 1;
    object->unk_36 = 1;
}

/* Clears the busy marker of all 32 slots in the data_02169974 table. */
void func_02059d04(void)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        data_02169974[i].unk_38 = 0;
    }
}

/* Returns the index of the first free slot in the data_02169974 table. */
s32 func_02059d2c(void)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        if (data_02169974[i].unk_38 == 0) return i;
    }
    return -1;
}

/* Releases the object's +0x28 allocation, clears it and the +0x38 word, returns 1. */
u32 func_02059e7c(Unk058a1cE7c *object)
{
    if (object != 0 && object->unk_28 != 0) {
        func_02053000(object->unk_28);
        object->unk_28 = 0;
        object->unk_38 = 0;
    }
    return 1;
}

/* Returns record `index` of the pool; out-of-range indices terminate via OS_Terminate. */
void *func_0205a99c(u32 index)
{
    if (index >= data_0216a0f4.count) func_02007e94();
    return (u8 *)data_0216a0f4.records + index * 92;
}

/* Resizes the pool: allocates count 92-byte records, clears them and stores the count. */
void func_0205a9d0(u32 count)
{
    Unk058a1cPool *pool = func_0205a990();
    u32 size = count * 92;

    pool->records = func_02052fe0(size);
    func_02008848(pool->records, 0, size);
    pool->count = count;
}

/*
 * Calls func_0205aa78 on the object's +0x0c region with a scratch word and returns
 * the +0x1c member advanced by the length the callee reports at that scratch word.
 */
void *func_0205acd4(void *object)
{
    u32 offset;

    func_0205aa78((u8 *)object + 12, &offset, 0, 0, 0);
    return (u8 *)object + 28 + offset;
}

/*
 * Releases table entry `index`. The +0x00 pointer is an animation link, so it is
 * removed from the render object at entry->+0x04 + entry->+0x08*92 (evidence:
 * func_02021994 is NNS_G3dRenderObjRemoveAnmObj in libs/unknown/lib_02021920.c)
 * and then freed; a null slot is already released and is left alone.
 */
void func_02058a1c(Unk058a1cEntry *entries, u32 index)
{
    if (entries[index].records != 0) {
        func_02021994((void *)(entries[index].unk_04 +
                               entries[index].unk_08 * 92),
                      entries[index].records);
        func_02053000(entries[index].records);
        entries[index].records = 0;
    }
}

/*
 * Stores value*4096 in the entry's state, then enforces the state's bound. Below
 * the bound the store stands; at or above it a one-shot entry (+0x14 == 1)
 * clears the value, otherwise the value becomes one page under the bound and
 * the +0x15 flag is raised.
 */
void func_02058b14(Unk058a1cB14Entry *entries, u32 index, s32 value)
{
    s32 limit;

    if (entries[index].state == 0) return;
    entries[index].state->unk_00 = value << 12;
    limit = *(u16 *)((u8 *)entries[index].state->unk_08 + 4) << 12;
    if (entries[index].state->unk_00 < limit) return;
    if (entries[index].unk_14 == 1) {
        entries[index].state->unk_00 = 0;
        return;
    }
    entries[index].state->unk_00 = limit - 0x1000;
    entries[index].unk_15 = 1;
}

/*
 * Fills a descriptor prefix: +0x00/+0x04/+0x08 take the format and first two
 * coordinates, +0x0c/+0x10 the next two, +0x18 the stride, +0x14/+0x1c/+0x20 are
 * cleared, and the +0x34/+0x36 halfword flags are set to one.
 */
void func_02058bb8(Unk058a1cB78 *object, u32 format, s32 x, s32 y, s32 w, s32 h,
                   s32 stride)
{
    object->unk_00 = format;
    object->unk_04 = x;
    object->unk_08 = y;
    object->unk_0c = w;
    object->unk_10 = h;
    object->unk_14 = 0;
    object->unk_18 = stride;
    object->unk_1c = 0;
    object->unk_20 = 0;
    object->unk_34 = 1;
    object->unk_36 = 1;
}

/*
 * Fills a descriptor prefix for a format with bit 15 forced on: +0x00 is
 * (format | 0x8000), +0x0c/+0x10 are 1.0f, +0x14 is cleared, and the remaining
 * values land at +0x18/+0x1c/+0x20 in the order the original stores them.
 */
void func_02058bf8(Unk058a1cB78 *object, u32 format, s32 x, s32 y, s32 w, s32 h,
                   s32 stride)
{
    object->unk_00 = format | 0x8000;
    object->unk_04 = x;
    object->unk_08 = y;
    object->unk_0c = 0x3f800000;
    object->unk_10 = 0x3f800000;
    object->unk_14 = 0;
    object->unk_18 = stride;
    object->unk_1c = w;
    object->unk_20 = h;
    object->unk_34 = 1;
    object->unk_36 = 1;
}

/*
 * Submits a packet through the provider cached at work[index>>7]->+0x14. A null
 * work, or a provider that rejects the work, drops the packet; the low seven
 * bits select the slot (evidence: func_02058fd0 takes provider,index,packet in
 * libs/NitroSDK/sdk_0205de1c.c).
 */
void func_02058f84(u32 index, void *packet, void *work)
{
    void *provider = 0;

    if (work != 0) {
        provider = *(void **)((u8 *)work + (index >> 7) * 24 + 0x14);
        if (Unk05ae50_Unk_05b358(provider) == 0) return;
    }
    func_02058fd0(provider, index & 0x7f, packet);
}

/*
 * Returns the first pool record whose +0x58 byte is clear, or null when every
 * record is in use. The pool header is at data_0216a0f4 and each record is 92
 * bytes.
 */
void *func_0205aa08(void)
{
    Unk058a1cPool *pool = func_0205a990();
    u32 i;

    for (i = 0; i < pool->count; i++) {
        if (((Unk058a1cPoolRecord *)pool->records)[i].unk_58 == 0)
            return (u8 *)pool->records + i * 92;
    }
    return 0;
}

/*
 * Binds a transfer: records the two caller words at +0x0c/+0x10, copies 16 bytes
 * of data to +0x18, parses the data into the two halfword results at
 * +0x28/+0x2a (fourth out value then third) and marks +0x58.
 */
void func_0205ac68(Unk058a1cAC68 *work, u32 first, u32 second, void *data)
{
    u16 out[2];

    work->unk_0c = first;
    work->unk_10 = second;
    func_02008904(data, (u8 *)work + 0x18, 16);
    func_0205aa78(data, 0, 0, &out[1], &out[0]);
    work->unk_28 = out[1];
    work->unk_2a = out[0];
    work->unk_58 = 1;
}

/*
 * Copies at most 127 bytes of source into the shared path buffer and makes sure
 * the buffer's last character is a directory separator, appending one after the
 * string when it is not. Evidence: func_020151fc is strncpy and func_02015118 is
 * strlen (libs/NitroSDK/sdk_020118f8.c, libs/CRI/cri_02082788.c).
 */
void func_0205ad2c(const char *source)
{
    u32 length;
    s8 c;
    s8 *p;

    func_020151fc(data_0216a100, source, 127);
    length = func_02015118((const char *)data_0216a100);
    length--;
    c = ((s8 *)data_0216a100)[length];
    p = (s8 *)data_0216a100 + length;
    if (c != '/') {
        p[1] = '/';
    }
}
