#ifndef SDK_02005C80_H
#define SDK_02005C80_H

#include "libs/NitroSDK/sdk_02005a08.h"

/** Borrowed OSThread prefix: priority is at +0x70 and the optional destructor
 *  at +0xb4, as established by the original loads/stores and by the matching
 *  OS_SetThreadPriority body immediately before priority in this unit. The
 *  thread storage itself remains owned by the OS thread subsystem. */
typedef struct Unk05c80_Thread {
    u8 pad_0000[0x70];
    u32 priority;                 /* +0x70 */
    u8 pad_0074[0x40];
    void (*destructor)(void *);   /* +0xb4 */
} Unk05c80_Thread;

/** OS_ReadOwnerOfLockWord equivalent: returns the halfword owner tag at +4. */
u16 func_02005d64(const OSLockWord *lockp);

/** OS_GetThreadPriority equivalent: returns the thread priority field. */
u32 func_020065f4(const Unk05c80_Thread *thread);

/** OS_SetThreadDestructor equivalent: stores the destructor callback. */
void func_02006764(Unk05c80_Thread *thread, void (*destructor)(void *));

/** OS_IsRunOnEmulator equivalent for the final-ROM build: always FALSE. */
s32 func_02006880(void);

#endif
