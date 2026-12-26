#ifndef SDK_0205C3FC_H
#define SDK_0205C3FC_H

#include "types.h"

/** Borrowed 40-byte record; only the fields read by the helpers are named. */
typedef struct {
    u32 unk_00;
    s32 unk_04; /* compared signed against the work's +0x3c position */
    u32 pad_08;
    u32 unk_0c;
    u8 pad_10[20];
    u32 unk_24_kind : 3;  /* kind 3 is skipped by the record search */
    u32 unk_24_mask : 8;  /* tested against the search mask */
    u32 unk_24_flag : 1;  /* copied as a boolean into the work */
    u32 unk_24_rest : 20;
} Unk05c3fc_Entry;

/** Borrowed prefix whose +8 word is the record count; other fields are not read here. */
typedef struct {
    u32 unk_00;
    u32 pad_04;
    s32 unk_08;
} Unk05c3fc_Prefix;

/** Borrowed work view; only the fields touched by the helpers are named. */
typedef struct {
    u32 unk_00;
    Unk05c3fc_Prefix *unk_04;
    Unk05c3fc_Entry *unk_08;
    u32 unk_0c;
    u32 unk_10;
    u32 pad_14[7];
    u32 unk_30;
    u32 unk_34;
    u32 pad_38;
    s32 unk_3c;
    s32 unk_40;
    s32 unk_44;
    u32 unk_48;
    u32 unk_4c;
    u32 unk_50;
    u32 unk_54;
    Unk05c3fc_Entry *unk_58;
    u32 pad_5c[8];
    s32 unk_7c;
    u32 pad_80;
    u32 unk_84;
    u32 unk_88;
    u32 unk_8c;
    Unk05c3fc_Entry *unk_90;
} Unk05c3fc_Work;

/** Stores the second argument at +0x30 and the third at +0; work must be writable. */
void func_0205c3fc(Unk05c3fc_Work *work, u32 unk_30, u32 unk_00);
/** Stores the value at +0x0c and tail-calls func_0205c41c with zero. */
void func_0205c408(Unk05c3fc_Work *work, u32 value);
/** Configuration routine called by func_0205c408; it receives zero as its value. */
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
/** State-2 handler for func_0205c704; not yet matched. */
s32 func_0205d0fc(Unk05c3fc_Work *work);
/** Steps the +0x58 record once the +0x3c position passes its end; updates +0x10. */
void func_0205d218(Unk05c3fc_Work *work);
/** For kinds 0 and 3, advances the +0x90 record with mask 4 and caches its fields; returns 1. */
s32 func_0205d5c0(Unk05c3fc_Work *work);

#endif
