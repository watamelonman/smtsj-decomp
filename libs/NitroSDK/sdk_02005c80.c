#include "libs/NitroSDK/sdk_02005c80.h"

/* The public NitroSDK sources for these functions are:
 * - OS_ReadOwnerOfLockWord in libraries/os/src/os_spinLock.c
 * - OS_TryLockCard and OS_UnlockCard in libraries/os/src/os_spinLock.c
 * - OS_GetThreadPriority and OS_SetThreadDestructor in
 *   libraries/os/src/os_thread.c
 * - OSi_GetUnusedThreadId and OS_RescheduleThread in
 *   libraries/os/src/os_thread.c
 * - OS_InitMutex in libraries/os/src/os_mutex.c
 * - OS_IsRunOnEmulator and OS_GetConsoleType (SDK_FINALROM branches) in
 *   libraries/os/src/os_emulator.c
 * - OSi_IdleThreadProc in libraries/os/src/os_thread.c:1163
 * - OS_GetArenaHi, OS_GetArenaLo and OS_SetArenaHi in
 *   libraries/os/src/os_arena.c
 * The remaining card functions are CP15 or hand-written tail-call assembly
 * and stay on the hard list; see docs/functions/libs-nitrosdk-sdk-02005c80.md. */

/* Defined in the following unit (0x02007444): OS_EnableInterrupts (clears the
 * CPSR I bit, returns the previous bit) and OS_Halt (CP15 wait-for-interrupt),
 * both called by OSi_IdleThreadProc. */
extern u32 func_02007a44(void);
extern void func_02007ea4(void);

/* OS_DisableInterrupts, OSi_RescheduleThread and OS_RestoreInterrupts live in
 * this unit but are not part of this card; they still link from the delink. */
extern u32 func_02007a58(void);
extern void func_0200600c(void);
extern void func_02007a6c(u32 state);

/** OSi_ConsoleTypeCache in the public NitroSDK emulator source. */
extern u32 data_0213ce58;

/** Shared OS thread-system block (see Unk05c80_ThreadState). */
extern Unk05c80_ThreadState data_02152260;

/** OSi_AllocateCartridgeBus in the public NitroSDK spin-lock source: clears
 * EXMEMCNT bit 7 so ARM9 owns the cartridge bus. Called with the lock held. */
void func_02005ccc(void)
{
    REG_EXMEMCNT &= ~EXMEMCNT_CARTRIDGE_ARM7;
}

/** OSi_FreeCartridgeBus in the public NitroSDK spin-lock source: sets
 * EXMEMCNT bit 7 to hand the cartridge bus back to ARM7. */
void func_02005ce4(void)
{
    REG_EXMEMCNT |= EXMEMCNT_CARTRIDGE_ARM7;
}

/** OS_TryLockCard in the public NitroSDK spin-lock source: forwards lockID to
 * OS_TryLockByWord (func_02005b80) with the shared card lock word at
 * HW_CARD_LOCK_BUF and OSi_AllocateCardBus (func_02005d34) as the bus
 * callback. The target keeps lockID in r0 across the tail call. */
s32 func_02005cfc(u16 lockID)
{
    return func_02005b80(lockID, HW_CARD_LOCK_BUF, func_02005d34);
}

/** OS_UnlockCard in the public NitroSDK spin-lock source: forwards lockID to
 * OS_UnlockByWord (func_02005c04) with the shared card lock word and
 * OSi_FreeCardBus (func_02005d4c) as the bus callback. */
s32 func_02005d18(u16 lockID)
{
    return func_02005c04(lockID, HW_CARD_LOCK_BUF, func_02005d4c);
}

/** OSi_AllocateCardBus in the public NitroSDK spin-lock source: clears
 * EXMEMCNT bit 11 so ARM9 owns the DS card bus. */
void func_02005d34(void)
{
    REG_EXMEMCNT &= ~EXMEMCNT_CARD_ARM7;
}

/** OSi_FreeCardBus in the public NitroSDK spin-lock source: sets EXMEMCNT
 * bit 11 to hand the DS card bus back to ARM7. */
void func_02005d4c(void)
{
    REG_EXMEMCNT |= EXMEMCNT_CARD_ARM7;
}

/** OS_ReadOwnerOfLockWord in the public NitroSDK spin-lock source: the owner
 * tag is the halfword after the lock flag. Callers own the lock storage. */
u16 func_02005d64(const OSLockWord *lockp)
{
    return lockp->ownerID;
}

/** OSi_GetUnusedThreadId in the public NitroSDK thread source: returns the
 * next thread id by incrementing the counter at data_02152260+0x20. Its caller
 * OS_CreateThread (func_0200621c) stores the result in the new thread's id
 * field at +0x6c, which is why this is the id allocator. */
s32 func_02005e1c(void)
{
    return (s32)++data_02152260.nextThreadId;
}

/** OS_RescheduleThread in the public NitroSDK thread source: masks interrupts,
 * runs OSi_RescheduleThread (func_0200600c) and restores the previous mode.
 * The interrupt state is carried in r4 across the inner call as in the
 * target. */
void func_02006530(void)
{
    u32 state = func_02007a58();

    func_0200600c();
    func_02007a6c(state);
}

/** OS_GetThreadPriority in the public NitroSDK thread source: the priority is
 * field +0x70, confirmed by the adjacent OS_SetThreadPriority body which
 * compares and stores the same offset. The caller owns the thread storage. */
u32 func_020065f4(const Unk05c80_Thread *thread)
{
    return thread->priority;
}

/** OSi_IdleThreadProc in the public NitroSDK thread source
 * (libraries/os/src/os_thread.c:1163): the idle thread body. It enables
 * interrupts once, then halts forever; it never returns. */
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

/** OS_GetConsoleType in the public NitroSDK emulator source: the SDK_FINALROM
 * branch caches and returns OS_CONSOLE_NITRO | OS_CONSOLE_DEV_CARD |
 * OS_CONSOLE_SIZE_4MB (0x82000001) in data_0213ce58. Callers (e.g.
 * func_02006eec) mask the result with 3, matching the console-type flags. */
u32 func_02006888(void)
{
    data_0213ce58 = 0x82000001;
    return data_0213ce58;
}

/** OS_InitMutex in the public NitroSDK mutex source: clears the wait queue,
 * the owner and the recursion count. SND_Init (func_020095bc) passes the sound
 * mutex at data_02152628, so the four cleared words are those fields. */
void func_02006a74(Unk05c80_Mutex *mutex)
{
    mutex->queueHead = mutex->queueTail = 0;
    mutex->thread = 0;
    mutex->count = 0;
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

/** OS_SetArenaLo in the public NitroSDK arena source: stores the new low
 * bound of arena `id`; the OS owns the arena-info block. */
void func_0200708c(u32 id, void *newLo)
{
    OS_ARENA_INFO->lo[id] = newLo;
}
