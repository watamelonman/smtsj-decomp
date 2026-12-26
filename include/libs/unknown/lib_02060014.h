#ifndef LIB_02060014_H
#define LIB_02060014_H

#include "types.h"

/* First word of the records this unit handles. func_020614c4 subtracts the two
 * words and func_020614b0 rewrites its low nibble; this unit's matched helpers
 * touch no other field of that record, so the borrowed view stays one word
 * wide. The record itself remains owned by the callers that allocate it. */
typedef struct {
    u32 unk_0000;
} Unk060014Word;

/* Borrowed prefix of the handle func_02059d5c returns to func_020601dc: only
 * the +0x14 pointer forwarded to func_0205b9a0 is read here. */
typedef struct {
    u8 pad_0000[0x14];
    void *unk_0014;
} Unk060014Handle;

/* Borrowed views of the font data func_0206190c returns: func_020601dc reads
 * the +0xc word of the block that +0x10 points at. */
typedef struct {
    u8 pad_0000[0xc];
    u32 unk_000c;
} Unk060014FontInfo;

typedef struct {
    u8 pad_0000[0x10];
    Unk060014FontInfo *unk_0010;
} Unk060014FontData;

/* Borrowed prefix of the owner passed to func_02060160/func_02060170/
 * func_020601dc/func_02060dd4. +0 holds the handle func_020601dc creates,
 * +0x14 the text passed to func_02061a04, +0x28 the font id, +0x35/+0x36 the
 * two signed spacing bytes copied into an Unk060014Cell, and the embedded
 * Unit125d84 resource owner (src/game/unit_02125d84.c) begins at +0xb0. The
 * embedded owner's size is not observed here, so one byte stands for it. */
typedef struct {
    Unk060014Handle *unk_0000;
    u8 pad_0004[0x10];
    const u16 *unk_0014; /* text */
    u8 pad_0018[0x10];
    u32 unk_0028; /* font id */
    u8 pad_002c[9];
    s8 unk_0035;
    s8 unk_0036;
    u8 pad_0037[0x79];
    u8 unk_00b0[1]; /* embedded Unit125d84 owner, size unknown */
} Unk060014Owner;

/* Records live in the slot table data_0216b440 (stride 0x10). Their public
 * object pointer is the record address plus the 0x30-byte header that
 * func_020614b0's callers pass around: func_02061398 invokes the record's
 * callbacks with `record + 0x30`, and func_020611cc/func_02061424 subtract
 * 0x30 to get back to the record func_020610f0 releases. */
#define UNK060014_PUBLIC_OFFSET 0x30

/* Slots iterated by func_02061404 and func_0206146c; both loops stop before 7. */
#define UNK060014_SLOT_COUNT 7

/* Record callback, called with the record's public object (record + 0x30). */
typedef void (*Unk060014Callback)(u8 *publicObject);

/* Borrowed view of a record. The fields below are the ones the original
 * instructions in this unit touch: +0 is the u16 sort key used by the list
 * insert, +2 is the release reference count (zero means live, func_020610f0
 * skips a record whose count is already non-zero), +3 is the slot index
 * stored by func_020611dc, +4 is the key matched by func_02061658, and
 * +0x18/+0x1c are the sibling links spliced by func_02060fa0/func_02060fc8.
 * +0x20 points at the parent, +0x24 at the first child, and +0x28/+0x2c at
 * the child siblings; func_020610b8 prepends a child and func_020611a8
 * recurses through the child chain. The four callbacks at +8/+0xc/+0x10/
 * +0x14 are set by func_020611dc and called with the public object: +8 by
 * the slot tick func_020612e8, +0xc/+0x10 by func_02061398 and +0x14 on
 * release by func_02061280. The public object at +0x30 follows the header
 * and stays out of this view. The record remains owned by the allocator in
 * this unit. */
typedef struct Unk060014Record {
    u16 unk_0000; /* 0x00: u16 sort key */
    u8 unk_0002;  /* 0x02: release count, 0 = live */
    u8 unk_0003;  /* 0x03: slot index */
    u32 unk_0004; /* 0x04: lookup key */
    Unk060014Callback unk_0008; /* 0x08: per-tick callback (func_020612e8) */
    Unk060014Callback unk_000c; /* 0x0c: func_02061398, func_020523a8 == 0 */
    Unk060014Callback unk_0010; /* 0x10: func_02061398, func_020523a8 != 0 */
    Unk060014Callback unk_0014; /* 0x14: release callback (func_02061280) */
    struct Unk060014Record *unk_0018; /* 0x18: previous sibling */
    struct Unk060014Record *unk_001c; /* 0x1c: next sibling */
    struct Unk060014Record *unk_0020; /* 0x20: parent */
    struct Unk060014Record *unk_0024; /* 0x24: first child */
    struct Unk060014Record *unk_0028; /* 0x28: previous child sibling */
    struct Unk060014Record *unk_002c; /* 0x2c: next child sibling */
} Unk060014Record;

/* One 0x10-byte entry of the shared slot table data_0216b440. +0 holds the
 * record chain head, +4 the tail, +8 the record count (func_02061280
 * decrements it on unlink) and +0xc is the state word set to 1 by
 * func_02060f68. The table itself is owned by this unit. */
typedef struct Unk060014Slot {
    Unk060014Record *unk_0000;
    Unk060014Record *unk_0004;
    u32 unk_0008;
    u32 unk_000c;
} Unk060014Slot;

/* Shared slot table indexed by func_02061658/func_0206143c; seven live. */
extern Unk060014Slot data_0216b440[UNK060014_SLOT_COUNT];

/* Borrowed prefix of the record returned by func_0204f88c
 * (libs/NitroSDK/sdk_0204f7d4.c): byte +2 is a count and word +4 is the value
 * func_02060ea8 returns. Only these two fields are read here. */
typedef struct Unk060014KeyedRecord {
    u16 unk_0000;
    u8 unk_0002;
    u8 pad_0003;
    u32 unk_0004;
} Unk060014KeyedRecord;

/* Caller-owned accumulator whose +4 word func_02060ea8 adds the keyed
 * record's +2 count into. */
typedef struct Unk060014Accumulator {
    u32 unk_0000;
    u32 unk_0004;
} Unk060014Accumulator;

/* Borrowed prefix of the render object func_02060a08 ticks: its signed +0x40
 * byte is the outstanding-reference count inspected by the original. */
typedef struct Unk060014TimerObject {
    u8 pad_0000[0x40];
    s8 unk_0040;
} Unk060014TimerObject;

/* Packed first word read by func_02061698 and func_020616c0: the low nibble
 * is the slot index and the remaining 28 bits are the lookup key passed to
 * func_02061658. */
typedef struct {
    u32 unk_0000_lo : 4;
    u32 unk_0000_hi : 28;
} Unk060014Packed;

/* Object whose first word is an optional handle (func_02060f40 and
 * func_02060248 test it for null before forwarding it). */
typedef struct {
    void *unk_0000;
} Unk060014HandleHolder;

/* Borrowed prefix of the object returned by func_02060070: two signed bytes
 * at +0x37/+0x38 form a (minor, major) pair. func_02060014 stores 20/1 there
 * and func_02060b18 compares them lexicographically. */
typedef struct {
    u8 pad_0000[0x37];
    s8 unk_0037; /* minor */
    s8 unk_0038; /* major */
} Unk060014Versioned;

/* Caller-owned (major, minor) pair compared against Unk060014Versioned. */
typedef struct {
    s32 unk_0000; /* major */
    s32 unk_0004; /* minor */
} Unk060014Pair;

/* 24-byte constant block copied to the stack by func_02060014 before it is
 * passed to func_02060070; its fields are not read in this unit. */
typedef struct {
    u32 unk_0000[6];
} Unk060014Template;

/* Four signed words: two (low, high) ranges. func_02060e40 writes one and
 * func_02060ed8 skips drawing when either range is empty. */
typedef struct {
    s32 unk_0000;
    s32 unk_0004;
    s32 unk_0008;
    s32 unk_000c;
} Unk060014Rect;

/* Borrowed prefix of the text canvas object stored at +0 of a text object
 * (the handle func_020601dc creates). func_02060600 reads the two unsigned
 * bounds at +0x34/+0x36 before drawing each glyph, and func_02059ee8 maps a
 * glyph code through the table reached from +0x14. The rest of the canvas is
 * owned by the text provider. */
typedef struct Unk060014Canvas {
    u8 pad_0000[0x34];
    u16 unk_0034;
    u16 unk_0036;
} Unk060014Canvas;

/* Borrowed five-word stream cursor used by Unk0d297c_Unk_0d3250/
 * Unk0d297c_Unk_0d32ac: +0 is the halfword stream, +4 the current index, and
 * +0xc/+0x10 are cleared by the setup helper. */
typedef struct Unk060014Buffer {
    const u16 *data;
    s32 unk_0004;
    s32 unk_0008;
    s32 unk_000c;
    s32 unk_0010;
} Unk060014Buffer;

/* Eight-byte source record consumed by func_02125dcc (packed shape plus its
 * top-left corner). Callers own the array. */
typedef struct Unk060014Source {
    u32 shape;
    u16 x;
    u16 y;
} Unk060014Source;

/* Borrowed view of the layout state embedded at +0x50 of a text object. The
 * stream handlers address it as one block (base = object + 0x50): the two row
 * bytes at +8/+9 index the five column arrays at +0xc (start indices), +0x20
 * (flags) and +0x26 (widths), +0x3c is the signed line state (negative while a
 * wrapped line is active), +0x40 is the column tick, +0x41 the saved column
 * base, +0x42/+0x43 the ten pending characters, and +0x50 the 0x801e/0x801f
 * operand. The text object owns this block. */
typedef struct Unk060014Layout {
    u32 unk_0000;
    u32 unk_0004;
    u8 unk_0008;
    u8 unk_0009;
    u8 unk_000a;
    u8 pad_000b;
    u32 unk_000c[5];
    u8 unk_0020[5];
    u8 pad_0025;
    u16 unk_0026[5];
    u8 unk_0030;
    u8 pad_0031[3];
    u32 unk_0034;
    u32 unk_0038;
    s32 unk_003c;
    u8 unk_0040;
    s8 unk_0041;
    u8 unk_0042;
    u8 unk_0043[10];
    u8 pad_004d[3];
    s32 unk_0050;
    u32 unk_0054;
} Unk060014Layout;

/* Borrowed view of the 0xcc-byte text object that func_02060070 and
 * func_02060a48 allocate through func_020611dc. The two creators fill the
 * common prefix below; func_02060600 walks a halfword stream and
 * func_02060b60 draws the current page, using +0x50 as the layout state.
 * The trailing 0x1c bytes at +0xb0 hold the embedded Unit125d84 bitmap owner
 * (src/game/unit_02125d84.c). The object is owned by this unit's record
 * allocator; callers only borrow it. */
typedef struct Unk060014TextObj {
    Unk060014Canvas *unk_0000; /* text canvas handle */
    u32 unk_0004;              /* flags: 0x10 second pass, 0x20 odd width */
    u32 unk_0008;
    u32 unk_000c;
    u32 unk_0010;              /* func_02062a74 tests this for zero */
    u16 *unk_0014;             /* text halfword stream */
    u32 unk_0018;
    u32 unk_001c;
    u32 unk_0020;              /* first stream index of the page */
    u32 unk_0024;              /* end stream index */
    u32 unk_0028;              /* font id */
    u32 unk_002c;
    u32 unk_0030;              /* glyph index into the font table */
    u8 unk_0034;
    s8 unk_0035;               /* horizontal glyph spacing */
    s8 unk_0036;               /* vertical glyph spacing */
    s8 unk_0037;               /* (minor, major) render version pair */
    s8 unk_0038;
    u8 pad_0039[3];
    u32 unk_003c;
    u8 unk_0040;               /* set to 2 when the stream ends */
    s8 unk_0041;               /* saved column base, -1 until started */
    u8 pad_0042[6];
    u32 unk_0048;
    u16 unk_004c;
    u16 unk_004e;
    u32 unk_0050;              /* layout state, 0 = unused */
    u32 unk_0054;              /* line-continues flag */
    u8 unk_0058;               /* row base of the column arrays */
    u8 unk_0059;               /* column index, modulo 5 */
    u8 unk_005a;
    u8 pad_005b;
    u32 unk_005c[5];           /* column start stream indices */
    u8 unk_0070[5];            /* column flags */
    u8 pad_0075;
    u16 unk_0076[5];           /* column pixel widths */
    u8 unk_0080;
    u8 pad_0081[3];
    u32 unk_0084;
    u32 unk_0088;
    s32 unk_008c;              /* negative while a wrapped line is active */
    u8 unk_0090;
    s8 unk_0091;               /* saved stream index, -1 until started */
    u8 unk_0092;               /* pending character count */
    u8 unk_0093[10];           /* pending character bytes */
    u8 pad_009d[3];
    s32 unk_00a0;              /* -1 after reset; 0x801e/0x801f operand */
    u32 unk_00a4;
    u32 unk_00a8;
    u32 unk_00ac;
    u8 unk_00b0[0x1c];         /* embedded Unit125d84 owner */
} Unk060014TextObj;

/* Borrowed source of func_02060e40: +0 is the font handle passed to
 * func_02061960/func_02061970, the two signed bytes are added to their
 * results, and the four words scale them into an Unk060014Rect. */
typedef struct {
    u32 unk_0000;
    s8 unk_0004;
    s8 unk_0005;
    u8 pad_0006[2];
    s32 unk_0008;
    s32 unk_000c;
    s32 unk_0010;
    s32 unk_0014;
} Unk060014Cell;

#endif
