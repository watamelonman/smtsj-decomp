#include "libs/NitroSDK/sdk_02005c80.h"

/* The public NitroSDK sources for these functions are:
 * - OS_ReadOwnerOfLockWord in libraries/os/src/os_spinLock.c
 * - OS_GetThreadPriority and OS_SetThreadDestructor in
 *   libraries/os/src/os_thread.c
 * - OS_IsRunOnEmulator (SDK_FINALROM branch) in libraries/os/src/os_emulator.c
 * - OS_Terminate in libraries/os/src/os_system.c (this ROM's build hoists the
 *   interrupt switch out of the halt loop)
 * - OS_GetArenaHi, OS_GetArenaLo and OS_SetArenaHi in
 *   libraries/os/src/os_arena.c
 * The remaining card functions are CP15 or hand-written tail-call assembly
 * and stay on the hard list; see docs/functions/libs-nitrosdk-sdk-02005c80.md. */

/* Defined in the following unit (0x02007444): the interrupt-mode switch and
 * the CP15 wait-for-interrupt halt called by OS_Terminate. */
extern u32 func_02007a44(void);
extern void func_02007ea4(void);

/** OS_ReadOwnerOfLockWord in the public NitroSDK spin-lock source: the owner
 * tag is the halfword after the lock flag. Callers own the lock storage. */
u16 func_02005d64(const OSLockWord *lockp)
{
    return lockp->ownerID;
}

/** OS_GetThreadPriority in the public NitroSDK thread source: the priority is
 * field +0x70, confirmed by the adjacent OS_SetThreadPriority body which
 * compares and stores the same offset. The caller owns the thread storage. */
u32 func_020065f4(const Unk05c80_Thread *thread)
{
    return thread->priority;
}

/** OS_Terminate-shaped routine: never returns. It switches the interrupt mode
 * once and then halts the CPU in an endless loop (the branch back targets the
 * halt call only). */
void func_020066ec(void)
{
    (void)func_02007a44();
    while (1) {
        func_02007ea4();
    }
}

/** OS_SetThreadDestructor in the public NitroSDK thread source: the optional
 * destructor lives at +0xb4. The thread subsystem owns the thread storage and
 * later invokes the callback with the thread's argument. */
void func_02006764(Unk05c80_Thread *thread, void (*destructor)(void *))
{
    thread->destructor = destructor;
}

/** OS_IsRunOnEmulator in the public NitroSDK emulator source: in the
 * SDK_FINALROM build the routine is reduced to returning FALSE. */
s32 func_02006880(void)
{
    return 0;
}

/** OS_GetArenaHi in the public NitroSDK arena source: reads the high bound of
 * arena `id` from the shared arena-info block at HW_ARENA_INFO_BUF. */
void *func_02006ec4(u32 id)
{
    return OS_ARENA_INFO->hi[id];
}

/** OS_GetArenaLo in the public NitroSDK arena source: reads the low bound of
 * arena `id` from the shared arena-info block at HW_ARENA_INFO_BUF. */
void *func_02006ed8(u32 id)
{
    return OS_ARENA_INFO->lo[id];
}

/** OS_SetArenaHi in the public NitroSDK arena source: stores the new high
 * bound of arena `id`; the OS owns the arena-info block. */
void func_02007078(u32 id, void *newHi)
{
    OS_ARENA_INFO->hi[id] = newHi;
}
