#ifndef CRI_02084384_H
#define CRI_02084384_H

#include "types.h"

/** Borrowed sample chunk exchanged with a voice; size is in bytes. */
typedef struct Unk02084384Chunk {
    s16 *data;
    s32 size;
} Unk02084384Chunk;

typedef struct Unk02084384Voice Unk02084384Voice;

/** Voice method slots called by 02084a10; earlier slots are not used here. */
typedef struct Unk02084384VoiceVtable {
    u8 pad_000[0x18];
    void (*unk_018)(Unk02084384Voice *voice, s32 id, s32 bytes, Unk02084384Chunk *chunk);
    void (*unk_01c)(Unk02084384Voice *voice, s32 id, Unk02084384Chunk *chunk);
    void (*unk_020)(Unk02084384Voice *voice, s32 id, Unk02084384Chunk *chunk);
    s32 (*unk_024)(Unk02084384Voice *voice, s32 id);
} Unk02084384VoiceVtable;

/** Borrowed voice object; only its vtable pointer is exposed. */
struct Unk02084384Voice {
    const Unk02084384VoiceVtable *vtable;
};

/** Borrowed 72-byte player slot; only instruction-established
 * offsets are exposed. All storage remains owned by the caller/provider. */
typedef struct Unk02084384Player {
    s8 unk_000;
    u8 unk_001;
    s8 unk_002;
    s8 unk_003;
    s8 unk_004;
    u8 unk_005;
    u8 unk_006;
    u8 unk_007;
    u8 pad_008[4];
    u16 unk_00c;
    u16 unk_00e;
    Unk02084384Voice *voices[2];
    s16 unk_018;
    s16 pan[2];
    u8 pad_01e[2];
    struct Cri02086b70Object *unk_020[2];
    s16 *stage;
    u16 unk_02c;
    u16 unk_02e;
    u16 unk_030;
    u16 unk_032;
    u16 length;
    u16 pad_036;
    s16 *buffer;
    u8 pad_03c[8];
    u16 unk_044;
    u16 pad_046;
} Unk02084384Player;

/** Borrowed child prefix; the flag at +4 is written through the channel. */
typedef struct Unk02084384Child {
    u8 pad_000[4];
    u8 unk_004;
} Unk02084384Child;

/** Borrowed channel prefix; +0x0c references provider-owned child storage. */
typedef struct Unk02084384Channel {
    u8 pad_000[0x0c];
    Unk02084384Child *unk_00c;
} Unk02084384Channel;

/** Provider-owned callback registration; dispatch at 02085360 establishes
 * the argument order. The context remains borrowed until registration changes. */
typedef struct Unk02084384Callback {
    void (*callback)(void *context, const char *message);
    void *context;
} Unk02084384Callback;

/** Provider-owned four-slot table; the count at +300 bounds the eight IDs.
 * The optional selector writes an ID through a temporary caller-owned byte. */
typedef struct Unk02084384Table {
    Unk02084384Player players[4];
    s16 *work;
    u32 unk_124;
    u32 pad_128;
    s32 unk_12c;
    u8 ids[8];
    u8 used[8];
    void (*select)(u8 *id);
} Unk02084384Table;

/** Child fields accessed during release (+2) and reset (+20). */
typedef struct Cri02086b70Object {
    u16 pad_000;
    s16 id;
    u8 pad_004[16];
    u32 unk_014;
} Cri02086b70Object;

#endif
