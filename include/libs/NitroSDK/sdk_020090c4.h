#ifndef SDK_020090C4_H
#define SDK_020090C4_H

#include "types.h"

/** Opaque borrowed object at data_02152628; the lock/unlock helpers only pass
 *  its address, so its layout is owned by the provider. */
typedef struct Unk020090c4_Object Unk020090c4_Object;

/** Borrowed entry table prefix; the word at +0x38 is the entry count that
 *  func_0200a2ac returns and the caller at 0202c364 uses as a bound. */
typedef struct {
    u8 pad_0000[0x38];
    u32 count;
} Unk020090c4_Counted;

/** Sends the two fixed setup commands through the SDK hardware helpers. */
void func_02009230(void);
/** Forwards playerNo and volume to func_02009550 with type 6 and mode 2. */
void func_020092d0(u32 playerNo, s32 volume);
/** Forwards playerNo and priority to func_02009550 with type 4 and mode 1. */
void func_020092e8(u32 playerNo, s32 priority);
/** Locks the shared object at data_02152628. */
void func_020095f4(void);
/** Unlocks the shared object at data_02152628. */
void func_02009608(void);
/** Returns 0x100 minus the two list counts reported by func_02009b64 and func_02009ba0. */
s32 func_02009bdc(void);
/** Returns the entry count stored at object +0x38. */
u32 func_0200a2ac(Unk020090c4_Counted *object);
/** Tail-calls the PXI setup helper func_0200a330. */
void func_0200a324(void);

#endif
