#ifndef LIB_0204F064_H
#define LIB_0204F064_H
#include "types.h"

/* Caller-owned 56-byte queue record; only instruction-observed fields are named.
 * The queue copies the record, so stack storage is valid during submission. */
typedef struct {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
    u8 unk_10;
    u8 pad_11[39];
} Unk04f064Record;

/* Applies the record's +8 identifier to the borrowed provider; returns one. */
s32 func_0204f064(const Unk04f064Record *record);
/* Copies a record into the provider queue; returns zero when full. */
s32 func_0204f080(const Unk04f064Record *record);
/* Forwards a borrowed record to the queue submission helper. */
s32 func_0204f098(const Unk04f064Record *record);
/* Clears caller storage and sets +4/+8/+c and the enabled byte at +0x10. */
void func_0204f0a4(Unk04f064Record *record, u32 value0c, u32 value08, u32 value04);
/* Submits a type-one record with all three argument words zero. */
void func_0204f0d4(void);
/* Resolves a borrowed table entry before forwarding the four arguments. */
void func_0204f158(u32 value, u32 argument, s32 index, u32 extra);
/* Submits type seven with the supplied value in both +8 and +c. */
void func_0204f46c(u32 value04, u32 value);
/* Submits type fourteen with 65536 in both +8 and +c. */
void func_0204f49c(u32 value04);
#endif
