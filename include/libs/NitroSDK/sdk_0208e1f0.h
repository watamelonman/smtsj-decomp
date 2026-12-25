#ifndef SDK_0208E1F0_H
#define SDK_0208E1F0_H

#include "types.h"

/** Borrowed view of the module work area at data_02175ce8.
 *  Only the members read by this unit are represented; the +0x1e member is a
 *  halfword count, +0x18 and +0x20 are words. The provider owns the storage;
 *  these helpers add no lifetime guarantee. */
typedef struct Sdk0208e1f0Work {
    u8 pad_00[0x18];
    u32 unk_18;
    u16 pad_1c;
    u16 unk_1e;
    u32 unk_20;
} Sdk0208e1f0Work;

extern Sdk0208e1f0Work data_02175ce8;

/** Returns the address of the singleton work area. */
Sdk0208e1f0Work *func_0208e1f0(void);
/** Allocates size bytes through the NitroSDK heap provider func_02052fe0. */
void *func_0208f008(u32 size);
/** Releases an allocation through the NitroSDK heap provider func_02053000. */
void func_0208f014(void *allocation);
/** Forwards to the CRI sound subsystem teardown func_0208dcb0. */
void func_0208f038(void);
/** Empty function; the original contains only a return. */
void func_0208f2b4(void);
/** Returns the word at +0x20 of the work area. */
u32 func_0208fa3c(Sdk0208e1f0Work *work);
/** Returns the halfword count at +0x1e of the work area. */
u16 func_0208fa44(Sdk0208e1f0Work *work);
/** Returns the word at +0x18 of the work area. */
u32 func_0208fa4c(Sdk0208e1f0Work *work);

#endif
