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

/** Borrowed eight-byte table entry in texels, read by func_02058d04. */
typedef struct Unk058a1cRegion {
    u16 x, y, w, h;
} Unk058a1cRegion;

/** Pool record with optional region count and table at +0x4c and +0x50. */
typedef struct Unk058a1cAC68 {
    u8 pad_00[0x0c];
    u32 unk_0c;      /* +0x0c */
    u32 unk_10;      /* +0x10 */
    u8 unk_14[0x14]; /* +0x14 .. +0x27: receives the 16-byte copy at +0x18 */
    u16 unk_28;      /* +0x28: fourth out value */
    u16 unk_2a;      /* +0x2a: third out value */
    u8 pad_2c[0x20];
    u32 regionCount;
    Unk058a1cRegion *regions;
    u32 unk_54; /* +0x54: source +0x00 word */
    u8 unk_58;  /* +0x58: set to one once bound */
    u8 unk_59;  /* +0x59: cleared on bind */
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
    u8 pad_00[0x18];
    u32 unk_18;       /* +0x18: texel format (parameter block parsed by func_0205aa78) */
    u32 unk_1c;       /* +0x1c: width shift, pixels are 8 << unk_1c */
    u32 unk_20;       /* +0x20: height shift */
    u8 pad_24[0x04];
    void *unk_28;     /* +0x28: allocation for the two data halves */
    u32 unk_2c;       /* +0x2c: first half size in bytes */
    u32 unk_30;       /* +0x30: second half size in bytes */
    u16 unk_34;       /* +0x34: parsed width halfword */
    u16 unk_36;       /* +0x36: parsed height halfword */
    u32 unk_38;       /* +0x38: busy marker */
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
    float unk_0c; /* +0x0c: horizontal scale */
    float unk_10; /* +0x10: vertical scale */
    u32 unk_14;
    u32 unk_18;
    u32 unk_1c;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
    u32 unk_2c;
    u32 unk_30;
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
void func_02058b78(Unk058a1cB78 *object, u32 a1, u32 a2, u32 a3, float a4, u32 a5, u32 a6)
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

/** Texture view read by func_0205a18c: +0x08 texel data, +0x10 parameter block. */
typedef struct Unk058a1cTexParams {
    u8 pad_00[0x0c];
    u32 unk_0c; /* +0x0c: texel format (GX_TEXFMT order: 2/3/4 bits-per-texel) */
    u32 unk_10; /* +0x10: width shift; row width is 8 << unk_10 */
} Unk058a1cTexParams;

typedef struct Unk058a1cTex {
    u8 pad_00[0x08];
    u8 *unk_08;                 /* +0x08 */
    u8 pad_0c[0x04];
    Unk058a1cTexParams *unk_10; /* +0x10 */
} Unk058a1cTex;

/** Caller descriptor read by func_0205adb4 (+0x00, +0x08, +0x0c). */
typedef struct Unk058a1cBindSource {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
} Unk058a1cBindSource;

extern void func_020574d4(void);
void func_02058f84(u32 index, void *packet, void *work);
extern s32 func_0205b36c(u32 handle);
extern void func_020598ac(void *target, u32 mode);
/** Bounds block: +0x00/+0x04 are the vertical bounds, +0x08/+0x0c the horizontal ones. */
typedef struct Unk058a1cRect {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
} Unk058a1cRect;

void func_02059ff0(Unk058a1cCopyState *state, u32 flags, u32 zero, s32 x, s32 y,
                   Unk058a1cRect *rect, s32 a, s32 b);

/*
 * Advances table entry `index`'s state value by one page (4096ths) and clamps it
 * against the halfword bound at state->+0x08 +4, like func_02058b14: a one-shot
 * entry (+0x14 == 1) wraps to zero, otherwise it holds one page under the bound
 * and raises the +0x15 finished flag.
 */
void func_02058a90(Unk058a1cB14Entry *entries, u32 index)
{
    s32 limit;

    if (entries[index].state == 0) return;
    entries[index].state->unk_00 += 0x1000;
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
    object->unk_0c = 1.0f;
    object->unk_10 = 1.0f;
    object->unk_14 = 0;
    object->unk_18 = stride;
    object->unk_1c = w;
    object->unk_20 = h;
    object->unk_34 = 1;
    object->unk_36 = 1;
}

/*
 * Builds a func_02058b78 descriptor on the stack and submits it as `index`
 * through func_02058f84 using the work from func_0205ad8c, bracketed by a
 * geometry matrix push (0x04000444 = 0) and a one-level pop (0x04000448 = 1).
 */
/** 24-byte func_0205ad9c table entry as func_02058f84 reads it: +0x14 is the bound pool record. */
typedef struct Unk058a1cLayer {
    u8 pad_00[0x14];
    Unk058a1cAC68 *unk_14; /* +0x14: provider whose +0x28/+0x2a halfwords give the size */
} Unk058a1cLayer;

/** 20-byte vertex record of the two four-entry tables reset by func_02059804. */
typedef struct Unk058a1cVertex {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    u8 pad_06[0x0a];
    u32 unk_10;
} Unk058a1cVertex;

extern Unk058a1cVertex data_02169918[4];
extern Unk058a1cVertex data_021698c8[4];

/** Texel buffer reached from a canvas: +0x0c is the texel data. */
typedef struct Unk058a1cCanvasBuf {
    u8 pad_00[0x0c];
    u8 *unk_0c; /* +0x0c */
} Unk058a1cCanvasBuf;

/*
 * Canvas view used by the fill helper func_0205a21c: +0x18 starts the parameter
 * block func_0205aa78 parses (its first word is the texel format, same order as
 * Unk058a1cTexParams). The +0x34 halfword is the row width in texels; the
 * still-unmatched plot/blit helpers (func_0205a0d8, func_0205a788) read it.
 */
typedef struct Unk058a1cCanvas {
    u8 pad_00[0x14];
    Unk058a1cCanvasBuf *unk_14; /* +0x14 */
    u32 unk_18;                 /* +0x18: texel format */
    u8 pad_1c[0x18];
    u16 unk_34;                 /* +0x34: row width in texels */
} Unk058a1cCanvas;

/*
 * Builds a descriptor for layer `index` whose size comes from the pool record
 * bound at the layer's +0x14 (+0x28/+0x2a halfwords), with format bits 0x28000
 * and both scale words set to `scale`, and submits it as slot 0 of that layer
 * through func_02058f84, bracketed by the matrix push/pop registers.
 */
void func_02058c3c(u32 format, u32 index, s32 x, s32 y, float scale, s32 a, s32 b)
{
    Unk058a1cB78 object;
    Unk058a1cAC68 *record = ((Unk058a1cLayer *)func_0205ad9c(index))->unk_14;

    object.unk_00 = format | 0x28000;
    object.unk_04 = x;
    object.unk_08 = y;
    object.unk_0c = scale;
    object.unk_10 = scale;
    object.unk_14 = a;
    object.unk_18 = b;
    object.unk_1c = record->unk_28;
    object.unk_20 = record->unk_2a;
    object.unk_34 = 1;
    object.unk_36 = 1;
    {
        u32 w = record->unk_28;
        u32 h = record->unk_2a;

        object.unk_24 = 0;
        object.unk_28 = h;
        object.unk_2c = 0;
        object.unk_30 = w;
    }
    func_020574d4();
    *(volatile u32 *)0x04000444 = 0;
    func_02058f84(index << 7, &object, func_0205ad8c());
    *(volatile u32 *)0x04000448 = 1;
}

void func_02058e9c(u32 mode, u32 index, u32 a2, u32 a3, float a4, u32 a5, u32 a6)
{
    Unk058a1cB78 object;

    func_02058b78(&object, mode, a2, a3, a4, a5, a6);
    func_020574d4();
    *(volatile u32 *)0x04000444 = 0;
    func_02058f84(index, &object, func_0205ad8c());
    *(volatile u32 *)0x04000448 = 1;
}

/*
 * Same submission as func_02058e9c but with the func_02058bf8 descriptor (bit 15
 * format, 1.0f scale words), bracketed by the matrix push/pop registers.
 */
void func_02058f10(u32 format, u32 index, s32 x, s32 y, s32 w, s32 h, s32 stride)
{
    Unk058a1cB78 object;

    func_02058bf8(&object, format, x, y, w, h, stride);
    func_020574d4();
    *(volatile u32 *)0x04000444 = 0;
    func_02058f84(index, &object, func_0205ad8c());
    *(volatile u32 *)0x04000448 = 1;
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
 * Returns halfword `field` (0..5) of the 12-byte record selected by `index`
 * through func_02059c4c; any other field reads as zero.
 */
/*
 * Resets the two four-entry vertex tables to the corners of a +/-2048 square
 * (opposite winding in each); the second table's +0x10 words become -1.
 */
void func_02059804(void)
{
    data_02169918[0].unk_00 = -2048;
    data_02169918[0].unk_02 = -2048;
    data_02169918[0].unk_04 = 0;
    data_02169918[0].unk_10 = 0;
    data_02169918[1].unk_00 = -2048;
    data_02169918[1].unk_02 = 2048;
    data_02169918[1].unk_04 = 0;
    data_02169918[1].unk_10 = 0;
    data_02169918[2].unk_00 = 2048;
    data_02169918[2].unk_02 = 2048;
    data_02169918[2].unk_04 = 0;
    data_02169918[2].unk_10 = 0;
    data_02169918[3].unk_00 = 2048;
    data_02169918[3].unk_02 = -2048;
    data_02169918[3].unk_04 = 0;
    data_02169918[3].unk_10 = 0;
    data_021698c8[0].unk_00 = -2048;
    data_021698c8[0].unk_02 = 2048;
    data_021698c8[0].unk_04 = 0;
    data_021698c8[0].unk_10 = -1;
    data_021698c8[1].unk_00 = -2048;
    data_021698c8[1].unk_02 = -2048;
    data_021698c8[1].unk_04 = 0;
    data_021698c8[1].unk_10 = -1;
    data_021698c8[2].unk_00 = 2048;
    data_021698c8[2].unk_02 = -2048;
    data_021698c8[2].unk_04 = 0;
    data_021698c8[2].unk_10 = -1;
    data_021698c8[3].unk_00 = 2048;
    data_021698c8[3].unk_02 = 2048;
    data_021698c8[3].unk_04 = 0;
    data_021698c8[3].unk_10 = -1;
}

u32 func_02059c70(u32 index, u32 field)
{
    Unk058a1cRecord *record = func_02059c4c(index);

    switch (field) {
    case 0: return record->unk_00;
    case 1: return record->unk_02;
    case 2: return record->unk_04;
    case 3: return record->unk_06;
    case 4: return record->unk_08;
    case 5: return record->unk_0a;
    }
    return 0;
}

/*
 * Looks `value` up in the halfword table at state->+0x14->+0x10 (state->+0x30
 * bytes, entry 0 excluded) and returns its index. When absent, the first slot
 * equal to entry 0 (the empty marker) takes `value` and its index is returned;
 * -1 when the table is full. The second loop has its own counter, as in the
 * original register allocation.
 */
s32 func_02059ee8(Unk058a1cCopyState *state, u16 value)
{
    u16 *table = state->unk_14->unk_10;
    s32 count = (s32)state->unk_30 / 2;
    s32 found = -1;
    s32 i;
    s32 j;

    for (i = 1; i < count; i++) {
        if (value == table[i]) {
            found = i;
            break;
        }
    }
    if (found >= 0) return found;
    for (j = 1; j < count; j++) {
        if (table[0] == table[j]) {
            table[j] = value;
            return j;
        }
    }
    return found;
}

/*
 * Guards on func_0205b36c accepting the state, selects mode 0 for flag bit 19
 * (otherwise 1) on the state's +0x14 buffer through func_020598ac, and then
 * forwards all arguments to func_02059ff0 with a zero third argument.
 */
void func_02059f70(Unk058a1cCopyState *state, u32 flags, s32 x, s32 y, Unk058a1cRect *rect, s32 a,
                   s32 b)
{
    if (func_0205b36c((u32)state) == 0) return;
    if (flags & 0x80000) {
        func_020598ac(state->unk_14, 0);
    } else {
        func_020598ac(state->unk_14, 1);
    }
    func_02059ff0(state, flags, 0, x, y, rect, a, b);
}

/*
 * Reads the texel at (x, y) from texture data whose row width is
 * 8 << params->+0x10. Formats 2/3 are 2- and 4-bit packed (low bits first),
 * formats 1/4/6 are one byte per texel; other formats read as zero. Evidence:
 * the numbering matches the GX_TEXFMT order (A3I5=1, PLTT4=2, PLTT16=3,
 * PLTT256=4, COMP4x4=5, A5I3=6).
 */
/*
 * Builds a descriptor from `rect` (+0x00..+0x0c bounds: size, then the bounds
 * themselves) with scale 2.0f when flag bit 7 is set (otherwise 1.0f) and
 * submits it as slot 0 with no work through func_02058f84, bracketed by the
 * matrix push/pop registers. `state` and `zero` are not read.
 */
void func_02059ff0(Unk058a1cCopyState *state, u32 flags, u32 zero, s32 x, s32 y,
                   Unk058a1cRect *rect, s32 a, s32 b)
{
    Unk058a1cB78 object;

    object.unk_00 = flags | 0x40028001;
    object.unk_04 = x;
    object.unk_08 = y;
    if (flags & 0x80) {
        object.unk_0c = 2.0f;
        object.unk_10 = 2.0f;
    } else {
        object.unk_0c = 1.0f;
        object.unk_10 = 1.0f;
    }
    object.unk_14 = a;
    object.unk_18 = b;
    object.unk_1c = rect->unk_0c - rect->unk_08;
    object.unk_20 = rect->unk_04 - rect->unk_00;
    object.unk_24 = rect->unk_00;
    object.unk_28 = rect->unk_04;
    object.unk_2c = rect->unk_08;
    object.unk_30 = rect->unk_0c;
    object.unk_34 = 1;
    object.unk_36 = 1;
    object.unk_00 |= flags;
    *(volatile u32 *)0x04000444 = 0;
    func_020574d4();
    func_02058f84(0, &object, 0);
    *(volatile u32 *)0x04000448 = 1;
}

u32 func_0205a18c(Unk058a1cTex *tex, u32 x, u32 y)
{
    u32 width = 1 << (tex->unk_10->unk_10 + 3);
    u8 *data = tex->unk_08;
    u32 result = 0;
    s32 texel;

    switch (tex->unk_10->unk_0c) {
    case 2:
        result = (data[(width * y + x) >> 2] >> ((x & 3) * 2)) & 3;
        break;
    case 3:
        texel = data[(width * y + x) >> 1];
        if (x & 1) {
            result = (texel >> 4) & 15;
        } else {
            result = texel & 15;
        }
        break;
    case 1:
    case 4:
    case 6:
        result = data[width * y + x];
        break;
    }
    return result;
}

/*
 * Returns the first pool record whose +0x58 byte is clear, or null when every
 * record is in use. The pool header is at data_0216a0f4 and each record is 92
 * bytes.
 */
/*
 * Fills the whole canvas with `value` replicated for its texel format (2-bit,
 * 4-bit or byte texels; anything else reports through func_02007e94). The byte
 * count comes from func_0205aa78 on the canvas parameter block.
 */
void func_0205a21c(Unk058a1cCanvas *canvas, u8 value)
{
    u8 *data = canvas->unk_14->unk_0c;
    u32 pattern = 0;
    u32 size;
    s32 i;

    switch (canvas->unk_18) {
    case 2:
        for (i = 0; i < 4; i++) {
            pattern = (u8)((pattern | value) << 2);
        }
        break;
    case 3:
        pattern = (u8)(value << 4) | value;
        break;
    case 1:
    case 4:
    case 6:
        pattern = value;
        break;
    default:
        func_02007e94();
        break;
    }
    func_0205aa78(&canvas->unk_18, &size, 0, 0, 0);
    func_02008848(data, pattern, size);
}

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

/*
 * Takes a free pool record from func_0205aa08 (null when the pool is full),
 * parses `data`'s two halfword results into +0x28/+0x2a, copies 16 bytes of it
 * to +0x18, copies the optional source's +0x08/+0x0c/+0x00 words to
 * +0x0c/+0x10/+0x54, marks the record used (+0x58) and clears +0x59.
 */
Unk058a1cAC68 *func_0205adb4(Unk058a1cBindSource *source, void *data)
{
    Unk058a1cAC68 *work = func_0205aa08();
    u16 out[2];

    if (work == 0) return 0;
    func_0205aa78(data, 0, 0, &out[1], &out[0]);
    func_02008904(data, (u8 *)work + 0x18, 16);
    work->unk_28 = out[1];
    work->unk_2a = out[0];
    if (source != 0) {
        work->unk_0c = source->unk_08;
        work->unk_10 = source->unk_0c;
        work->unk_54 = source->unk_00;
    }
    work->unk_58 = 1;
    work->unk_59 = 0;
    return work;
}

/*
 * ---------------------------------------------------------------------------
 * Draw-state and texture-allocation helpers.
 *
 * The borrowed views below follow the offsets used by the original ARM
 * instructions; the providers keep ownership of the state, tables and
 * textures. See docs/functions/libs-nitrosdk-sdk-02058a1c.md.
 * ---------------------------------------------------------------------------
 */

/*
 * Draw state read by func_020598ac: the texture address, two palette addresses
 * and the format/size block at +0x18. The provider owns it.
 */
typedef struct Unk058a1cDraw {
    u32 unk_00; /* +0x00: texture address */
    u32 unk_04; /* +0x04: palette address used by default */
    u32 unk_08; /* +0x08: palette address used with flag bit 22 */
    u8 pad_0c[0x0c];
    u32 unk_18; /* +0x18: texel format */
    u32 unk_1c; /* +0x1c: S size field */
    u32 unk_20; /* +0x20: T size field */
} Unk058a1cDraw;

/** Display state returned by func_02057dc0; its provider owns it. */
typedef struct Unk058a1cDisplay {
    u32 unk_00; /* +0x00: ORed into POLYGON_ATTR */
    u8 pad_04[0x50];
    u8 unk_54; /* +0x54: polygon ID */
    u8 unk_55; /* +0x55: polygon alpha */
} Unk058a1cDisplay;

/** Borrowed view of data_0215f05c; only the scroll value is read here. */
typedef struct Unk058a1cTicker {
    u8 pad_00[0x1c];
    s32 unk_1c; /* +0x1c: scroll value */
} Unk058a1cTicker;

/** One 20-byte corner of the four-corner output written by func_020599c4. */
typedef struct Unk058a1cCorner {
    u8 pad_00[0x08];
    s32 unk_08; /* +0x08: x in 4096ths */
    s32 unk_0c; /* +0x0c: y in 4096ths */
    u8 pad_10[0x04];
} Unk058a1cCorner;

extern Unk058a1cTicker data_0215f05c;
extern char data_02143bbc[]; /* "CreateTex %dx%d" */
extern Unk058a1cDisplay *func_02057dc0(void);
extern s32 func_02013c3c(char *buffer, const char *format, ...);
extern Unk058a1cAC68 *Unk05b82c_CreateNamedEntry(void *desc, void *unused, const char *name);

/*
 * Programs three geometry registers from the draw state at `target` and the
 * display state returned by func_02057dc0:
 * - 0x040004a8 TEXIMAGE_PARAM: texture address, format and sizes. Flag bit 16
 *   sets repeat S/T, bit 19 clears colour-0 transparency, and bit 18 writes the
 *   fixed value 0x60030000 instead.
 * - 0x040004ac PLTT_BASE: unk_04, or unk_08 with flag bit 22; written only when
 *   bit 18 is clear.
 * - 0x040004a4 POLYGON_ATTR: cull field 3, or 2 with flag bit 20; polygon mode
 *   1 with bit 21; plus the display word +0x00, polygon ID (+0x54) and alpha
 *   (+0x55).
 * `target` is void* because func_02059f70 hands it the copy state's +0x14
 * buffer.
 */
void func_020598ac(void *target, u32 flags)
{
    Unk058a1cDraw *draw = target;
    s32 color0Transparent = 1;
    s32 cullMode = 3;
    s32 polygonMode = 0;
    s32 repeat = 0;
    Unk058a1cDisplay *display = func_02057dc0();

    if (flags & 0x80000) color0Transparent = 0;
    if (flags & 0x100000) cullMode = 2;
    if (flags & 0x200000) polygonMode = 1;
    if (flags & 0x10000) repeat = 3;
    if (flags & 0x40000) {
        *(volatile u32 *)0x040004a8 = 0x60030000;
    } else {
        *(volatile u32 *)0x040004a8 = (draw->unk_00 >> 3) | (draw->unk_18 << 26) |
                                      0x40000000 | (draw->unk_1c << 20) |
                                      (draw->unk_20 << 23) | (repeat << 16) |
                                      (color0Transparent << 29);
        if (flags & 0x400000) {
            *(volatile u32 *)0x040004ac = draw->unk_08 >> (4 - (draw->unk_18 == 2));
        } else {
            *(volatile u32 *)0x040004ac = draw->unk_04 >> (4 - (draw->unk_18 == 2));
        }
    }
    *(volatile u32 *)0x040004a4 = ((cullMode << 6) | (polygonMode << 4)) | display->unk_00 |
                                  ((u32)display->unk_54 << 24) | ((u32)display->unk_55 << 16);
}

/*
 * Writes the four 20-byte corners of `dest` for `rect`, shifting each corner by
 * the display scroll value at data_0215f05c+0x1c modulo the rectangle size.
 * Flags bits 8/9 pick the positive/negative horizontal remainder, bits 10/11
 * the vertical one; corners are (x0,y0), (x0,y1), (x1,y1), (x1,y0) and the
 * output is in 4096ths. Evidence: the two `_s32_div_f` remainder paths.
 */
void func_020599c4(u32 flags, Unk058a1cCorner *dest, Unk058a1cRect *rect)
{
    s32 dx = 0;
    s32 dy = 0;
    s32 width = rect->unk_0c - rect->unk_08;
    s32 height = rect->unk_04 - rect->unk_00;

    if (flags & 0x100) dx = data_0215f05c.unk_1c % width;
    if (flags & 0x200) dx = -data_0215f05c.unk_1c % width;
    if (flags & 0x400) dy = data_0215f05c.unk_1c % height;
    if (flags & 0x800) dy = -data_0215f05c.unk_1c % height;
    dest[0].unk_08 = (rect->unk_08 + dx) << 12;
    dest[0].unk_0c = (rect->unk_00 + dy) << 12;
    dest[1].unk_08 = (rect->unk_08 + dx) << 12;
    dest[1].unk_0c = (rect->unk_04 + dy) << 12;
    dest[2].unk_08 = (rect->unk_0c + dx) << 12;
    dest[2].unk_0c = (rect->unk_04 + dy) << 12;
    dest[3].unk_08 = (rect->unk_0c + dx) << 12;
    dest[3].unk_0c = (rect->unk_00 + dy) << 12;
}

/*
 * Allocates a texture into the first free data_02169974 slot: stores the format
 * and the two size shifts, formats the name "CreateTex %dx%d" with the pixel
 * size 8<<shift, creates the named entry, parses the slot's +0x18 parameter
 * block into two byte sizes and two dimension halfwords, allocates and clears
 * the two data halves, and links them into the entry (+0x0c/+0x10/+0x58).
 * Returns the slot, or null after func_02007e94 when no slot is free.
 * Evidence: the "CreateTex %dx%d" string at data_02143bbc.
 */
Unk058a1cSlot *func_02059d5c(u32 widthShift, u32 heightShift, u32 format)
{
    s32 index;
    Unk058a1cSlot *slot;
    Unk058a1cAC68 *entry;
    u32 first;
    u32 second;
    u16 third;
    u16 fourth;
    char name[32];

    index = func_02059d2c();
    if (index == -1) {
        func_02007e94();
        return 0;
    }
    slot = &data_02169974[index];
    slot->unk_18 = format;
    slot->unk_1c = widthShift;
    slot->unk_20 = heightShift;
    func_02013c3c(name, data_02143bbc, 1 << (widthShift + 3), 1 << (heightShift + 3));
    entry = Unk05b82c_CreateNamedEntry(slot, &slot->unk_18, name);
    slot->unk_38 = 1;
    func_0205aa78(&slot->unk_18, &first, &second, &third, &fourth);
    slot->unk_28 = func_02052fe0(first + second);
    func_02008848(slot->unk_28, 0, first + second);
    entry->unk_0c = (u32)slot->unk_28;
    entry->unk_10 = (u32)slot->unk_28 + first;
    entry->unk_58 = 1;
    slot->unk_2c = first;
    slot->unk_30 = second;
    slot->unk_34 = third;
    slot->unk_36 = fourth;
    return slot;
}

/* Packet bounds are stored in row then column order, with exclusive ends. */
static inline void setBounds(Unk058a1cB78 *p, u32 bottom, u32 y, u32 right, u32 x)
{
    p->unk_24 = y;
    p->unk_28 = bottom;
    p->unk_2c = x;
    p->unk_30 = right;
}

/** Submit the indexed region or the whole texture when the table is absent.
 * The caller owns the record and must supply an in-range index for a populated
 * table. A nonzero unk14 sets descriptor flag 0x10. Modes pass these
 * func_020598ac flags: 1 = 0x80000, 2 = 0x400000, 3 = 0x480000, others = 0. */
void func_02058d04(Unk058a1cAC68 *record, u32 index, s32 x, s32 y, float scale, s32 unk14,
                   s32 unk18, u8 mode)
{
    Unk058a1cB78 object;
    object.unk_00 = 0x400a8001;
    object.unk_04 = x;
    object.unk_08 = y;
    object.unk_0c = scale;
    object.unk_10 = scale;
    object.unk_14 = unk14;
    object.unk_18 = unk18;
    object.unk_34 = 1;
    object.unk_36 = 1;
    if (1.0f != scale)
        object.unk_00 |= 0x80;
    if (unk14)
        object.unk_00 |= 0x10;
    if (record->regions) {
        Unk058a1cRegion *r;
        if (index >= record->regionCount)
            func_02007e94();
        r = &record->regions[index];
        setBounds(&object, r->y + r->h, r->y, r->x + r->w, r->x);
        object.unk_1c = r->w;
        object.unk_20 = r->h;
    } else {
        setBounds(&object, record->unk_2a, 0, record->unk_28, 0);
        object.unk_1c = record->unk_28;
        object.unk_20 = record->unk_2a;
    }
    switch (mode) {
    case 1:
        func_020598ac(record, 0x80000);
        break;
    case 2:
        func_020598ac(record, 0x400000);
        break;
    case 3:
        func_020598ac(record, 0x480000);
        break;
    case 0:
    default:
        func_020598ac(record, 0);
        break;
    }
    func_020574d4();
    *(volatile u32 *)0x04000444 = 0;
    func_02058fd0(record, 0, &object);
    *(volatile u32 *)0x04000448 = 1;
}

static inline void swapCorners(Unk058a1cCorner *a, Unk058a1cCorner *b, s32 dx, s32 dy)
{
    s32 x = a->unk_08 - dx;
    s32 y = a->unk_0c - dy;
    a->unk_08 = b->unk_08 - dx;
    a->unk_0c = b->unk_0c - dy;
    b->unk_08 = x;
    b->unk_0c = y;
}

/** Flip four borrowed Q12 corners, correcting the inclusive edge by one texel.
 */
void func_02059ae8(u32 flags, Unk058a1cCorner *c)
{
    if (flags & 0x1000) {
        swapCorners(c, c + 3, 4096, 0);
        swapCorners(c + 1, c + 2, 4096, 0);
    } else if (flags & 0x2000) {
        swapCorners(c, c + 1, 0, 4096);
        swapCorners(c + 3, c + 2, 0, 4096);
    } else if (flags & 0x4000) {
        swapCorners(c, c + 3, 4096, 0);
        swapCorners(c + 1, c + 2, 4096, 0);
        swapCorners(c, c + 1, 0, 4096);
        swapCorners(c + 3, c + 2, 0, 4096);
    }
}

/** Borrowed source bounds in texels, with exclusive bottom and right edges. */
typedef struct Unk058a1cBlitRect {
    u32 top, bottom, left, right;
} Unk058a1cBlitRect;

/** Destination origin in texels. The blits only read offsets zero and eight. */
typedef struct Unk058a1cBlitOrigin {
    u32 y, unk_04, x;
} Unk058a1cBlitOrigin;

/* Packed source rows use the same low-bit-first layout as func_0205a18c. */
static inline u8 readPackedTexel(u32 width, u8 *data, u32 x, u32 y, u32 format)
{
    u32 index = width * y + x;
    u8 value = 0;

    switch (format) {
    case 2:
        value = (data[index >> 2] >> ((x & 3) * 2)) & 3;
        break;
    case 3:
        if (x & 1) {
            value = (data[index >> 1] >> 4) & 15;
        } else {
            value = data[index >> 1] & 15;
        }
        break;
    }
    return value;
}

static inline u32 readCanvas4(Unk058a1cCanvas *canvas, u8 *data, u32 x, u32 y)
{
    u32 index = canvas->unk_34 * y + x;
    u32 value;
    s32 pair = data[index >> 1];

    if (x & 1) {
        value = (pair >> 4) & 15;
    } else {
        value = pair & 15;
    }
    return value;
}

static inline void writeCanvas4(Unk058a1cCanvas *canvas, u8 *data, u32 x, u32 y, u8 value)
{
    u32 index = x + y * canvas->unk_34;
    u32 offset = index >> 1;

    if (x & 1) {
        data[offset] = (data[offset] & 15) | (value << 4);
    } else {
        data[offset] = value | (data[offset] & 0xf0);
    }
}

/** Copy into empty 4-bit texels only. A positive colour replaces nonzero source indices. */
void func_0205a3d8(Unk058a1cCanvas *canvas, Unk058a1cTex *tex, Unk058a1cBlitRect *src,
                   Unk058a1cBlitOrigin *dst, s32 color)
{
    u32 stride;
    u8 *in;
    u8 *out;
    u32 height, row, width, col;

    if (canvas->unk_18 != 3 || tex->unk_10->unk_0c != 3) {
        func_02007e94();
        return;
    }
    out = canvas->unk_14->unk_0c;
    stride = 1 << (tex->unk_10->unk_10 + 3);
    width = src->right - src->left;
    in = tex->unk_08;
    height = src->bottom - src->top;
    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            if (readCanvas4(canvas, out, dst->x + col, dst->y + row) == 0) {
                u8 value = readPackedTexel(stride, in, src->left + col, src->top + row, 3);
                if (value && color > 0) {
                    value = color;
                }
                writeCanvas4(canvas, out, dst->x + col, dst->y + row, value);
            }
        }
    }
}

/* The destination check samples the byte separately from the later read-modify-write. */
static inline u8 readCanvas2(u32 width, volatile u8 *data, u32 x, u32 y)
{
    u32 index = width * y + x;
    u32 shift = (x & 3) * 2;

    return (data[index >> 2] >> shift) & 3;
}

/* Reload the packed byte at write time to preserve all three neighbouring texels. */
static inline void writeCanvas2(u32 width, u8 *data, u32 x, u32 y, u8 value)
{
    s32 shift = (x & 3) * 2;
    u32 index = width * y + x;
    value <<= shift;
    u8 mask = 3 << shift;
    mask = ~mask;

    data[index >> 2] = (data[index >> 2] & mask) | value;
}

/** Fill only empty 2-bit texels. Positive colour overrides apply to nonzero indices. */
void func_0205a644(Unk058a1cCanvas *canvas, Unk058a1cTex *tex, Unk058a1cBlitRect *src,
                   Unk058a1cBlitOrigin *dst, s32 color)
{
    u8 *out;
    u32 width, stride;
    u32 col, row, height;
    u8 *in;

    if (canvas->unk_18 != 2 || tex->unk_10->unk_0c != 2) {
        func_02007e94();
        return;
    }
    out = canvas->unk_14->unk_0c;
    stride = 1 << (tex->unk_10->unk_10 + 3);
    width = src->right - src->left;
    in = tex->unk_08;
    height = src->bottom - src->top;
    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            if (readCanvas2(canvas->unk_34, out, dst->x + col, dst->y + row) == 0) {
                u8 value = readPackedTexel(stride, in, src->left + col, src->top + row, 2);
                if (value && color > 0) {
                    value = color;
                }
                writeCanvas2(canvas->unk_34, out, dst->x + col, dst->y + row, value);
            }
        }
    }
}

/** Overwrite the full 2-bit rectangle, including zero indices. Only nonzero indices take the override. */
void func_0205a508(Unk058a1cCanvas *canvas, Unk058a1cTex *tex, Unk058a1cBlitRect *src,
                   Unk058a1cBlitOrigin *dst, s32 color)
{
    u32 stride;
    u8 *in;
    u32 height;
    u8 *out;
    u32 width, row, col;

    if (canvas->unk_18 != 2 || tex->unk_10->unk_0c != 2) {
        func_02007e94();
        return;
    }
    in = tex->unk_08;
    out = canvas->unk_14->unk_0c;
    stride = 1 << (tex->unk_10->unk_10 + 3);
    width = src->right - src->left;
    height = src->bottom - src->top;
    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            u8 value = readPackedTexel(stride, in, src->left + col, src->top + row, 2);
            if (value && color > 0) {
                value = color;
            }
            writeCanvas2(canvas->unk_34, out, dst->x + col, dst->y + row, value);
        }
    }
}

/** Decode the two GX texture size fields to pixel counts for storage calculations. */
static inline s32 textureExtent(u32 code)
{
    switch (code) {
    case 0: return 8;
    case 1: return 16;
    case 2: return 32;
    case 3: return 64;
    case 4: return 128;
    case 5: return 256;
    case 6: return 512;
    case 7: return 1024;
    default:
        func_02007e94();
        return 8;
    }
}

/**
 * Report texture and palette byte counts and pixel extents independently.
 * func_0205acd4 advances by the first count and func_0205ac68 stores the extents.
 * The borrowed descriptor holds format, width code and height code in that order.
 */
void func_0205aa78(void *bounds, u32 *bytes, u32 *palette, u16 *width, u16 *height)
{
    u32 *desc = bounds;
    s32 w = textureExtent(desc[1]);
    s32 h = textureExtent(desc[2]);

    switch (desc[0]) {
    case 2:
        if (bytes)
            *bytes = w * h / 4;
        if (palette)
            *palette = 8;
        break;
    case 3:
        if (bytes)
            *bytes = w * h / 2;
        if (palette)
            *palette = 32;
        break;
    case 4:
        if (bytes)
            *bytes = w * h;
        if (palette)
            *palette = 512;
        break;
    case 1:
    case 6:
        if (bytes)
            *bytes = w * h;
        if (palette)
            *palette = 512;
        break;
    default:
        func_02007e94();
        if (bytes)
            *bytes = 32;
        if (palette)
            *palette = 32;
        break;
    }
    if (width)
        *width = w;
    if (height)
        *height = h;
}
