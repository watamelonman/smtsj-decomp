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
 * - OS_UnlockCartridge and OS_TryLockCartridge in libraries/os/src/os_spinLock.c
 * - OS_ExitThread and OSi_SleepAlarmCallback in libraries/os/src/os_thread.c
 * - OSi_EnqueueTail and OSi_DequeueItem in libraries/os/src/os_mutex.c
 * - OSi_RemoveLinkFromQueue, OSi_RemoveMutexLinkFromQueue, OS_WakeupThreadDirect,
 *   OS_SelectThread, OS_SetSwitchThreadCallback in libraries/os/src/os_thread.c
 * - DLExtract in libraries/os/src/os_alloc.c
 * The remaining card functions are CP15 cache-maintenance bodies
 * (DC_FlushRange and DC_StoreAll) and stay on the hard list (See DEC-547); see
 * docs/functions/libs-nitrosdk-sdk-02005c80.md. */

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

/** OSi_ExitThread_ArgSpecified lives in this unit but is not part of this card;
 * it still links from the delink. */
extern void func_02006338(Unk05c80_Thread *thread, void *arg);

/** OSi_ConsoleTypeCache in the public NitroSDK emulator source. */
extern u32 data_0213ce58;

/** Shared OS thread-system block (see Unk05c80_ThreadState). */
extern Unk05c80_ThreadState data_02152260;

/** OS_UnlockCartridge in the public NitroSDK spin-lock source: releases the
 * cartridge lock word at HW_CTRDG_LOCK_BUF through OSi_DoUnlockByWord
 * (func_02005b90), handing the bus back with OSi_FreeCartridgeBus
 * (func_02005ce4) while FIQs are also disabled (disableFiq = TRUE). */
s32 func_02005c80(u16 lockID)
{
    return func_02005b90(lockID, HW_CTRDG_LOCK_BUF, func_02005ce4, 1);
}

/** OS_TryLockCartridge in the public NitroSDK spin-lock source: tries the
 * cartridge lock word through OSi_DoTryLockByWord (func_02005c14) with
 * OSi_AllocateCartridgeBus (func_02005ccc) and FIQs disabled. */
s32 func_02005cac(u16 lockID)
{
    return func_02005c14(lockID, HW_CTRDG_LOCK_BUF, func_02005ccc, 1);
}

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

/** OSi_RemoveLinkFromQueue in the public NitroSDK thread source: pops the head
 * thread of a caller-owned OSThreadQueue (head +0, tail +4). The thread's queue
 * pointer (+0x78) is cleared and the tail reset when the queue becomes empty;
 * its link prev/next fields are +0x7c/+0x80. */
Unk05c80_Thread *func_02005eac(Unk05c80_ThreadQueue *queue)
{
    Unk05c80_Thread *thread = queue->head;

    if (thread != 0) {
        Unk05c80_Thread *next = thread->linkNext;

        queue->head = next;
        if (next != 0) {
            next->linkPrev = 0;
        } else {
            queue->tail = 0;
            thread->queue = 0;
        }
    }
    return thread;
}

/** OSi_RemoveMutexLinkFromQueue in the public NitroSDK thread source: pops the
 * head mutex of a caller-owned OSMutexQueue (head +0, tail +4). The mutex link
 * next/prev fields are +0x10/+0x14, matching Unk05c80_Mutex. */
Unk05c80_Mutex *func_02005f34(Unk05c80_MutexQueue *queue)
{
    Unk05c80_Mutex *mutex = queue->head;

    if (mutex != 0) {
        Unk05c80_Mutex *next = mutex->next;

        queue->head = next;
        if (next != 0) {
            next->prev = 0;
        } else {
            queue->tail = 0;
        }
    }
    return mutex;
}

/** OS_ExitThread in the public NitroSDK thread source: disables interrupts for
 * good and hands the running thread (thread-system block +0x28) to
 * OSi_ExitThread_ArgSpecified (func_02006338) with a NULL exit argument. */
void func_02006318(void)
{
    (void)func_02007a58();
    func_02006338(data_02152260.current, 0);
}

/** OS_WakeupThreadDirect in the public NitroSDK thread source: disables
 * interrupts, marks the caller-owned thread READY at +0x64, reschedules through
 * OSi_RescheduleThread (func_0200600c) and restores the interrupt mode. */
void func_020064e0(Unk05c80_Thread *thread)
{
    u32 state = func_02007a58();

    thread->state = OS_THREAD_STATE_READY;
    func_0200600c();
    func_02007a6c(state);
}

/** OS_SelectThread in the public NitroSDK thread source: walks the
 * priority-ordered thread list (+0x2c) through thread->next (+0x68) and
 * returns the first thread whose state (+0x64) is READY, or NULL. */
Unk05c80_Thread *func_02006508(void)
{
    Unk05c80_Thread *thread = data_02152260.list;

    while (thread != 0 && thread->state != OS_THREAD_STATE_READY) {
        thread = thread->next;
    }
    return thread;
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

/** OSi_SleepAlarmCallback in the public NitroSDK thread source: the sleep
 * alarm's argument is a slot holding the sleeping thread. The slot and the
 * thread's alarm pointer (+0xb0) are cleared before OS_WakeupThreadDirect
 * (func_020064e0) makes the thread runnable again. */
void func_020066a4(Unk05c80_Thread **threadSlot)
{
    Unk05c80_Thread *thread = *threadSlot;

    *threadSlot = 0;
    thread->alarmForSleep = 0;
    func_020064e0(thread);
}

/** OS_SetSwitchThreadCallback in the public NitroSDK thread source: swaps the
 * switch callback at data_02152260+0x30 with interrupts disabled and returns
 * the previous callback, which the caller owns. */
Unk05c80_SwitchThreadCallback func_020066c4(Unk05c80_SwitchThreadCallback callback)
{
    u32 state = func_02007a58();
    Unk05c80_SwitchThreadCallback previous = data_02152260.switchCallback;

    data_02152260.switchCallback = callback;
    func_02007a6c(state);
    return previous;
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
    mutex->queue.head = mutex->queue.tail = 0;
    mutex->thread = 0;
    mutex->count = 0;
}

/** OSi_EnqueueTail in the public NitroSDK mutex source: appends `mutex` to the
 * list of mutexes `thread` holds (head +0x88, tail +0x8c), linked through the
 * mutex's next/prev fields. Both objects stay owned by their callers. */
void func_02006ba8(Unk05c80_Thread *thread, Unk05c80_Mutex *mutex)
{
    Unk05c80_Mutex *prev = thread->mutexQueue.tail;

    if (prev == 0) {
        thread->mutexQueue.head = mutex;
    } else {
        prev->next = mutex;
    }
    mutex->prev = prev;
    mutex->next = 0;
    thread->mutexQueue.tail = mutex;
}

/** OSi_DequeueItem in the public NitroSDK mutex source: unlinks `mutex` from
 * the list of mutexes `thread` holds, fixing up the head or tail at the ends. */
void func_02006bcc(Unk05c80_Thread *thread, Unk05c80_Mutex *mutex)
{
    Unk05c80_Mutex *next = mutex->next;
    Unk05c80_Mutex *prev = mutex->prev;

    if (next == 0) {
        thread->mutexQueue.tail = prev;
    } else {
        next->prev = prev;
    }
    if (prev == 0) {
        thread->mutexQueue.head = next;
    } else {
        prev->next = next;
    }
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

/** DLExtract in the public NitroSDK heap allocator source: unlinks `cell` from
 * the doubly linked heap list (prev +0, next +4). When the removed cell was the
 * head (prev is NULL) the new head is cell->next; otherwise the incoming list
 * pointer is returned unchanged. The heap owns both links. */
Unk05c80_Cell *func_020070a0(Unk05c80_Cell *list, Unk05c80_Cell *cell)
{
    if (cell->next != 0) {
        cell->next->prev = cell->prev;
    }
    if (cell->prev == 0) {
        return cell->next;
    } else {
        cell->prev->next = cell->next;
        return list;
    }
}

extern void func_020063cc(void);
extern void func_02006478(Unk05c80_ThreadQueue *queue);

/** os_thread.c OSi_RemoveThreadFromList requires a member of the OS list.
 * The predecessor's +0x68 link or the global head bypasses that member. */
void func_02005fc4(Unk05c80_Thread *thread)
{
    Unk05c80_Thread *cursor = data_02152260.list;
    Unk05c80_Thread *previous = 0;

    while (cursor && cursor != thread) {
        previous = cursor;
        cursor = cursor->next;
    }
    if (!previous) {
        data_02152260.list = thread->next;
    } else {
        previous->next = thread->next;
    }
}

/** os_thread.c OSi_ExitThread clears the +0xb4 destructor before calling it
 * with the exit argument, preventing a second invocation during teardown. */
void func_02006394(void *arg)
{
    Unk05c80_Thread *thread = *data_02152260.currentSlot;
    void (*destructor)(void *) = thread->destructor;

    if (destructor) {
        thread->destructor = 0;
        destructor(arg);
        func_02007a58();
    }
    func_020063cc();
}

/** os_thread.c OS_DisableScheduler increments the nesting count at +4.
 * As in the SDK, the previous count is defined only below saturation. */
u32 func_020066fc(void)
{
    u32 state = func_02007a58();
    u32 count;

    if (data_02152260.rescheduleCount < 0xffffffffU) {
        count = data_02152260.rescheduleCount++;
    }
    func_02007a6c(state);
    return count;
}

/** os_thread.c OS_EnableScheduler releases one disable level at +4 and
 * returns the prior depth, including zero if already enabled. */
u32 func_02006730(void)
{
    u32 state = func_02007a58();
    u32 count = 0;

    if (data_02152260.rescheduleCount > 0) {
        count = data_02152260.rescheduleCount--;
    }
    func_02007a6c(state);
    return count;
}

/** os_mutex.c OSi_UnlockAllMutex drains the held queue at +0x88 during
 * thread destruction, clearing ownership before waking each wait queue. */
void func_02006b6c(Unk05c80_Thread *thread)
{
    while (thread->mutexQueue.head) {
        Unk05c80_Mutex *mutex = func_02005f34(&thread->mutexQueue);
        mutex->count = 0;
        mutex->thread = 0;
        func_02006478(&mutex->queue);
    }
}
