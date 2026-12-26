#ifndef SDK_0205C3FC_H
#define SDK_0205C3FC_H

#include "types.h"
#include "libs/NitroSDK/sdk_0205de1c.h"

/** Borrowed 40-byte record; only the fields read by the helpers are named. */
typedef struct {
    u32 unk_00;
    s32 unk_04; /* compared signed against the work's +0x3c position */
    u32 unk_08;
    u32 unk_0c;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1c;
    u32 unk_20;
    u32 unk_24_kind : 3;  /* kind 3 is skipped by the record search */
    u32 unk_24_mask : 8;  /* tested against the search mask */
    u32 unk_24_flag : 1;  /* copied as a boolean into the work */
    u32 unk_24_rest : 20;
} Unk05c3fc_Entry;

/** Borrowed selection with a resource-relative byte offset and a record count. */
typedef struct {
    u32 unk_00_flag : 1;  /* selects whether a finished work reconfigures itself */
    u32 unk_00_rest : 31;
    u32 recordOffset;
    s32 unk_08;
} Unk05c3fc_Prefix;

/**
 * One interpolation track. The record pointer selects a 40-byte entry; the
 * bound/payload pair brackets the work's +0x3c position. The provider owns the
 * table and the work area, so the pointer is borrowed.
 */
typedef struct {
    s32 prevBound;             /* +0x00 */
    s32 curBound;              /* +0x04 */
    u32 prevPayload;           /* +0x08 */
    u32 curPayload;            /* +0x0c */
    u32 flag;                  /* +0x10 */
    u32 status;                /* +0x14 */
    Unk05c3fc_Entry *record;   /* +0x18 */
} Unk05c3fc_Channel;

/** Two-word point used by the rotation helper; x/y are provider units. */
typedef struct {
    s32 x;
    s32 y;
} Unk05c3fc_Pair;

/** Borrowed work view; only the fields touched by the helpers are named. */
typedef struct {
    u32 unk_00;
    Unk05c3fc_Prefix *unk_04;
    Unk05c3fc_Entry *unk_08;
    u32 unk_0c;
    u32 unk_10;
    s32 unk_14;
    s32 unk_18;
    u32 unk_1c, unk_20, unk_24, unk_28;
    u32 unk_2c;
    u32 unk_30;
    u32 unk_34;
    u32 pad_38;
    s32 unk_3c;
    Unk05c3fc_Channel ch[8];   /* +0x40 .. +0x11f */
    Unk05c3fc_Pair unk_120[4]; /* +0x120 .. +0x13f */
} Unk05c3fc_Work;

/**
 * Borrowed sprite handle used by the three submission wrappers. The raw scale
 * and alpha words are fixed-point values divided by 4096.0f; the table pointer
 * at +0x30 is owned by the provider.
 */
typedef struct {
    u8 pad_00[0x10];
    u32 index;                 /* +0x10 */
    s32 x;                     /* +0x14 */
    s32 y;                     /* +0x18 */
    s32 scaleX;                /* +0x1c */
    s32 scaleY;                /* +0x20 */
    s32 angle;                 /* +0x24 */
    s32 alpha;                 /* +0x28 */
    u32 depth;                 /* +0x2c */
    Unk05de1cTable *table;     /* +0x30 */
} Unk05c3fc_Sprite;

/** Stores the second argument at +0x30 and the third at +0; work must be writable. */
void func_0205c3fc(Unk05c3fc_Work *work, u32 unk_30, u32 unk_00);
/** Stores the value at +0x0c and tail-calls func_0205c41c with zero. */
void func_0205c408(Unk05c3fc_Work *work, u32 value);
/** Seeds eight tracks from a valid selection and seeks to value. */
void func_0205c41c(Unk05c3fc_Work *work, u32 value);
/** Stores two in the work word at +0x34. */
void func_0205c6e0(Unk05c3fc_Work *work);
/** Stores zero in the work word at +0x34. */
void func_0205c6ec(Unk05c3fc_Work *work);
/** Stores one in the work word at +0x34. */
void func_0205c6f8(Unk05c3fc_Work *work);
/** Maps the +0x34 state to a result; state 2 defers to func_0205d0fc. */
s32 func_0205c704(Unk05c3fc_Work *work);
/** Maps the +0x34 state to a boolean: states 0 and 2 give 1, others 0. */
s32 func_0205ca48(Unk05c3fc_Work *work);
/** Reads +4 of the record selected by the index word at +8 of the +0x04 pointer. */
u32 func_0205ca88(Unk05c3fc_Work *work);
/** Returns the work word at +0x3c, which func_0205c41c clears during configuration. */
u32 func_0205caa0(Unk05c3fc_Work *work);
/** Calls func_0205c408 with the value, then func_0205c6e0. */
void func_0205caa8(Unk05c3fc_Work *work, u32 value);
/** Calls func_0205c41c with zero, then func_0205c6e0. */
void func_0205cac0(Unk05c3fc_Work *work);
/** Returns the record after `entry` in the work table, or NULL if it is last or absent. */
Unk05c3fc_Entry *func_0205cadc(Unk05c3fc_Work *work, Unk05c3fc_Entry *entry);
/** Returns the first record after `after` whose mask misses `mask` and kind is not 3, else NULL. */
Unk05c3fc_Entry *func_0205cb38(Unk05c3fc_Work *work, u32 mask, Unk05c3fc_Entry *after);
/** Advances the +0x58 record until it brackets the +0x3c position; sets +0x54 status. */
void func_0205ce88(Unk05c3fc_Work *work);
/** State-2 handler for func_0205c704. */
s32 func_0205d0fc(Unk05c3fc_Work *work);
/** Steps the +0x58 record once the +0x3c position passes its end; updates +0x10. */
void func_0205d218(Unk05c3fc_Work *work);
/** For kinds 0 and 3, advances the +0x90 record with mask 4 and caches its fields; returns 1. */
s32 func_0205d5c0(Unk05c3fc_Work *work);

/**
 * Submits a sprite range in ascending order with a state reset. The angle is
 * converted from Q12 degrees to the provider's 16-bit turn unless bit 23 of
 * `flags` is already set.
 */
void func_0205c748(u32 flags, Unk05c3fc_Sprite *sprite, s32 x, s32 y, float sx, float sy, s32 angle, float alpha, u32 depth);
/** Same as func_0205c748 but without the state reset. */
void func_0205c848(u32 flags, Unk05c3fc_Sprite *sprite, s32 x, s32 y, float sx, float sy, s32 angle, float alpha, u32 depth);
/** Same range as func_0205c748, submitted in descending order. */
void func_0205c948(u32 flags, Unk05c3fc_Sprite *sprite, s32 x, s32 y, float sx, float sy, s32 angle, float alpha, u32 depth);
/** Advances the primary track and, for kinds 0/3, the secondary track. */
void func_0205cbc0(Unk05c3fc_Work *work);
/** Advances one track by `mask`, caches the bracketing payloads, and clears status. */
void func_0205cce8(Unk05c3fc_Work *work, u32 mask, Unk05c3fc_Channel *channel);
/** Runs the two primary tracks and publishes the interpolated +0x14/+0x18 values. */
s32 func_0205d2b0(Unk05c3fc_Work *work);
/** Applies the kind-specific transition for the current +0x74 record; always returns 1. */
s32 func_0205d46c(Unk05c3fc_Work *work);
/** Publishes the held or interpolated transform for masks 8 through 64. */
void func_0205d880(Unk05c3fc_Work *work, u32 mask, Unk05c3fc_Channel *channel);
/** Publishes the held or interpolated word for mask 2, 4 or 128. */
void func_0205d654(Unk05c3fc_Work *work, u32 mask, Unk05c3fc_Channel *channel);

/** Brackets the work position on a transform track with a valid starting record. */
void func_0205cf3c(Unk05c3fc_Work *work, u32 mask, Unk05c3fc_Channel *channel);

#endif
