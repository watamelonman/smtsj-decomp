#ifndef SDK_0205C3FC_H
#define SDK_0205C3FC_H

#include "types.h"

/** Borrowed 40-byte record used by the index lookup; only +4 is read here. */
typedef struct {
    u32 unk_00;
    u32 unk_04;
    u8 pad_08[32];
} Unk05c3fc_Entry;

/** Borrowed prefix whose +8 word selects a record; other fields are not read here. */
typedef struct {
    u32 unk_00;
    u32 pad_04;
    u32 unk_08;
} Unk05c3fc_Prefix;

/** Borrowed work view; only the fields touched by the small helpers are named. */
typedef struct {
    u32 unk_00;
    Unk05c3fc_Prefix *unk_04;
    Unk05c3fc_Entry *unk_08;
    u32 unk_0c;
    u32 pad_10[8];
    u32 unk_30;
    u32 unk_34;
    u32 pad_38;
    u32 unk_3c;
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
/** Reads +4 of the record selected by the index word at +8 of the +0x04 pointer. */
u32 func_0205ca88(Unk05c3fc_Work *work);
/** Returns the work word at +0x3c, which func_0205c41c clears during configuration. */
u32 func_0205caa0(Unk05c3fc_Work *work);
/** Calls func_0205c408 with the value, then func_0205c6e0. */
void func_0205caa8(Unk05c3fc_Work *work, u32 value);

#endif
