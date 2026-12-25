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

/* Slots iterated by func_02061404 and func_0206146c; both loops stop before 7. */
#define UNK060014_SLOT_COUNT 7

#endif
