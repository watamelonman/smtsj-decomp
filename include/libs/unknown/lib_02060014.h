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

/* Borrowed prefix of the owner passed to func_02060160: the embedded
 * Unit125d84 resource owner (src/game/unit_02125d84.c) begins at +0xb0. Only
 * the offset is observed here; the fields before it belong to other units. */
typedef struct {
    u8 pad_0000[0xb0];
} Unk060014Owner;

/* Records live in the slot table data_0216b440 (stride 0x10). Their public
 * object pointer is the record address plus the 0x30-byte header that
 * func_020614b0's callers pass around: func_02061398 invokes the record's
 * callbacks with `record + 0x30`, and func_020611cc/func_02061424 subtract
 * 0x30 to get back to the record func_020610f0 releases. */
#define UNK060014_PUBLIC_OFFSET 0x30

/* Borrowed view of a record's sibling links and child pointer. The insert
 * helpers func_02060fa0/func_02060fc8 splice a record next to another through
 * +0x18 (previous) and +0x1c (next); func_020611a8 recurses through +0x2c
 * before releasing the record. Other fields belong to func_020610f0's view. */
typedef struct Unk060014Record {
    u8 pad_0000[0x18];
    struct Unk060014Record *unk_0018; /* 0x18: previous sibling */
    struct Unk060014Record *unk_001c; /* 0x1c: next sibling */
    u8 pad_0020[0x0c];
    struct Unk060014Record *unk_002c; /* 0x2c: chained record */
} Unk060014Record;

/* Packed first word read by func_02061698: the low nibble and the remaining
 * 28 bits are passed as two arguments to func_02061658. */
typedef struct {
    u32 unk_0000_lo : 4;
    u32 unk_0000_hi : 28;
} Unk060014Packed;

/* Object whose first word is an optional handle (func_02060f40 and
 * func_02060248 test it for null before forwarding it). */
typedef struct {
    void *unk_0000;
} Unk060014HandleHolder;

/* Slots iterated by func_02061404 and func_0206146c; both loops stop before 7. */
#define UNK060014_SLOT_COUNT 7

#endif
