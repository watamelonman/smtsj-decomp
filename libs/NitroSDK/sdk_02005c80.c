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
 * - OSi_RemoveThreadFromList, OSi_ExitThread, OS_DisableScheduler and
 *   OS_EnableScheduler in libraries/os/src/os_thread.c
 * - OSi_UnlockAllMutex in libraries/os/src/os_mutex.c
 * - OS_ReleaseLockID in libraries/os/src/os_spinLock.c
 * - OS_LoadContext and OS_SaveContext in libraries/os/src/os_context.c
 * - DC_FlushAll in libraries/os/src/os_cache.c
 * - OS_Init in libraries/os/src/os_init.c
 * - OSi_RemoveSpecifiedLinkFromQueue, OSi_InsertThreadToList, OS_SleepThread
 *   and OSi_ExitThread_Destroy in libraries/os/src/os_thread.c
 * - OS_UnlockMutex in libraries/os/src/os_mutex.c
 * - OS_WakeupThread and OSi_InsertLinkToQueue in libraries/os/src/os_thread.c
 * - OS_FreeToHeap in libraries/os/src/os_alloc.c
 * - OS_InitArenaEx in libraries/os/src/os_arena.c
 * - OS_InitException in libraries/os/src/os_exception.c
 * - OS_SetThreadPriority and OS_Sleep in libraries/os/src/os_thread.c
 * - OS_SendMessage, OS_ReceiveMessage and OS_JamMessage in
 *   libraries/os/src/os_message.c
 * - OS_LockMutex in libraries/os/src/os_mutex.c
 * OS_DisableScheduler, OS_ReleaseLockID and OS_SaveContext remain delinked, as
 * do OS_LoadContext, OS_GetLockID, OS_InitContext, the OSi_DisplayExContext
 * final-ROM body (See DEC-556), OSi_ExceptionHandler and OSi_SetExContext
 * (See DEC-557) and the CP15 cache bodies (See DEC-547 for
 * DC_FlushRange and DC_StoreAll). See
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

/* OS_Terminate (func_02007e94) lives in the following unit. */
extern void func_02007e94(void);

/* OS_Init (func_02006d0c) calls each subsystem initializer in the public
 * NitroSDK order. All of them are still supplied by their own delink units. */
extern void func_02006d54(void);
extern void func_0200a324(void);
extern void func_020057c0(void);
extern void func_02009230(void);
extern void func_020079fc(void);
extern void func_02007d08(void);
extern void func_020060d4(void);
extern void func_02007af0(void);
extern void func_020112b0(void);
extern void func_02010260(void);
extern void func_0200db08(void);
extern void func_02006cec(void);

/* Arena and exception helpers in this unit that are still supplied by the
 * delink: OS_GetInitArenaHi/Lo, OS_SetProtectionRegion1/2 and the exception
 * handler entry point OSi_ExceptionHandler. */
extern void *func_02006eec(u32 id);
extern void *func_02006fd0(u32 id);
extern void func_02007220(void *param);
extern void func_02007228(void *param);
extern void func_020072a0(u32 exinfo, void *stack);

/* DLInsert in os_alloc.c (OS_FreeToHeap inserts the freed cell into free). */
extern Unk05c80_Cell *func_020070c8(Unk05c80_Cell *list, Unk05c80_Cell *cell);

/* OS_CreateAlarm and OS_SetAlarm live in the following unit (0x02007444). */
extern void func_020076cc(Unk05c80_Alarm *alarm);
extern void func_02007808(Unk05c80_Alarm *alarm, u64 tick, void (*handler)(void *),
                          void *arg);

/** OSi_IdleThread: OS_SetThreadPriority refuses to retarget this member. */
extern Unk05c80_Thread data_02152294;

/* Arena initialization flags and heap-info table at data_021524dc/e4. */
extern Unk05c80_ArenaState data_021524dc;
extern Unk05c80_HeapInfo *data_021524e4[9];

/* Exception subsystem globals at data_02152508. */
extern Unk05c80_ExceptionState data_02152508;


/** OSi_ConsoleTypeCache in the public NitroSDK emulator source. */
extern u32 data_0213ce58;

/** Shared OS thread-system block (see Unk05c80_ThreadState). */
extern Unk05c80_ThreadState data_02152260;

/** OSi_ThreadInfo core view used by the mutex helpers (see
 * Unk05c80_ThreadInfoCore); the original loads use this base plus offset 4. */
extern Unk05c80_ThreadInfoCore data_02152284;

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

/** OSi_RemoveSpecifiedLinkFromQueue in the public NitroSDK thread source:
 * unlinks `thread` from a caller-owned queue, fixing the head, tail and the
 * neighbour links, and returns the removed thread (NULL if it was not queued).
 * The thread's link prev/next fields are +0x7c/+0x80. */
Unk05c80_Thread *func_02005ee0(Unk05c80_ThreadQueue *queue, Unk05c80_Thread *thread)
{
    Unk05c80_Thread *t = queue->head;
    Unk05c80_Thread *next;
    Unk05c80_Thread *prev;

    while (t != 0) {
        next = t->linkNext;
        if (t == thread) {
            prev = t->linkPrev;
            if (queue->head == t) {
                queue->head = next;
            } else {
                prev->linkNext = next;
            }
            if (queue->tail == t) {
                queue->tail = prev;
            } else {
                next->linkPrev = prev;
            }
            break;
        }
        t = next;
    }
    return t;
}

/** OSi_InsertThreadToList in the public NitroSDK thread source: walks the
 * priority-ordered scheduler list (head at data_02152260+0x2c) while entries
 * have strictly lower priority, so `thread` is linked before the first entry
 * of equal or higher priority; new threads precede existing equal-priority
 * threads. The thread's next field is +0x68. */
void func_02005f64(Unk05c80_Thread *thread)
{
    Unk05c80_Thread *t = data_02152260.list;
    Unk05c80_Thread *prev = 0;

    while (t != 0 && t->priority < thread->priority) {
        prev = t;
        t = t->next;
    }
    if (prev == 0) {
        thread->next = data_02152260.list;
        data_02152260.list = thread;
    } else {
        thread->next = prev->next;
        prev->next = thread;
    }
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

/** OSi_ExitThread_ArgSpecified in the public NitroSDK thread source: when the
 * shared destructor stack (data_02152260+0x1c) is set, it reinitializes the
 * thread's context to resume at OSi_ExitThread (func_02006394) on that stack
 * with `arg` in r0, forces IRQs masked and makes the thread READY, then loads
 * the context; otherwise it calls OSi_ExitThread(arg) directly. */
void func_02006338(Unk05c80_Thread *thread, void *arg)
{
    void *stack = data_02152260.stackForDestructor;

    if (stack != 0) {
        func_0200676c(&thread->context, (u32)func_02006394, (u32)stack);
        thread->context.r[0] = (u32)arg;
        thread->context.cpsr |= HW_PSR_IRQ_DISABLE;
        thread->state = OS_THREAD_STATE_READY;
        func_0200683c(&thread->context);
    } else {
        func_02006394(arg);
    }
}

/** OSi_ExitThread_Destroy in the public NitroSDK thread source: disables the
 * scheduler, releases every held mutex, unlinks the running thread from its
 * wait queue (when it has one) and from the scheduler list, marks it
 * TERMINATED, wakes its joiners, re-enables the scheduler, reschedules and
 * terminates. The join queue is at thread+0x9c. */
void func_020063cc(void)
{
    Unk05c80_Thread *currentThread = *data_02152260.currentSlot;

    (void)func_020066fc();
    func_02006b6c(currentThread);
    if (currentThread->queue != 0) {
        (void)func_02005ee0(currentThread->queue, currentThread);
    }
    func_02005fc4(currentThread);
    currentThread->state = OS_THREAD_STATE_TERMINATED;
    func_02006478(&currentThread->joinQueue);
    (void)func_02006730();
    func_02006530();
    func_02007e94();
}

/** OS_SleepThread in the public NitroSDK thread source (SDK_THREAD_INFINITY
 * branch): with interrupts disabled, queues the running thread on `queue` when
 * it is not NULL, marks it WAITING (0), reschedules and restores the incoming
 * interrupt mode. */
void func_02006428(Unk05c80_ThreadQueue *queue)
{
    u32 state = func_02007a58();
    Unk05c80_Thread *currentThread = *data_02152260.currentSlot;

    if (queue != 0) {
        currentThread->queue = queue;
        func_02005e34(queue, currentThread);
    }
    currentThread->state = OS_THREAD_STATE_WAITING;
    func_0200600c();
    func_02007a6c(state);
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

/** OS_SetThreadPriority in the public NitroSDK thread source: unlinks `thread`
 *  from the priority-ordered scheduler list (data_02152260+0x2c), stores the
 *  new priority at +0x70, reinserts it and reschedules. Returns FALSE when the
 *  thread is not on the list or is OSi_IdleThread (data_02152294). */
s32 func_0200654c(Unk05c80_Thread *thread, u32 prio)
{
    Unk05c80_Thread *t = data_02152260.list;
    Unk05c80_Thread *pre = 0;
    u32 enable;

    enable = func_02007a58();

    while (t && t != thread) {
        pre = t;
        t = t->next;
    }

    if (!t || t == &data_02152294) {
        func_02007a6c(enable);
        return 0;
    }

    if (t->priority != prio) {
        if (!pre) {
            data_02152260.list = thread->next;
        } else {
            pre->next = thread->next;
        }

        thread->priority = prio;
        func_02005f64(thread);
        func_0200600c();
    }

    func_02007a6c(enable);
    return 1;
}

/** OS_GetThreadPriority in the public NitroSDK thread source: the priority is
 * field +0x70, confirmed by the adjacent OS_SetThreadPriority body which
 * compares and stores the same offset. The caller owns the thread storage. */
u32 func_020065f4(const Unk05c80_Thread *thread)
{
    return thread->priority;
}

/** OS_Sleep in the public NitroSDK thread source: creates a stack alarm, arms
 *  it for `msec` milliseconds through OS_MilliSecondsToTicks
 *  ((OS_SYSTEM_CLOCK/1000)*(u64)msec/64) and OSi_SleepAlarmCallback
 *  (func_020066a4), then sleeps until the callback clears the volatile thread
 *  slot. The running thread is *data_02152260.currentSlot. */
void func_020065fc(u32 msec)
{
    Unk05c80_Alarm alarm;

    func_020076cc(&alarm);
    {
        Unk05c80_Thread *volatile p_thread = *data_02152260.currentSlot;
        u32 bak_cpsr = func_02007a58();

        p_thread->alarmForSleep = &alarm;
        func_02007808(&alarm,
                      ((OS_SYSTEM_CLOCK / 1000) * (u64)msec) / 64,
                      (void (*)(void *))func_020066a4, (void *)&p_thread);
        while (p_thread != 0) {
            func_02006428(0);
        }
        func_02007a6c(bak_cpsr);
    }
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

/** OS_SendMessage in the public NitroSDK message source: waits on queueSend
 *  while the caller-owned queue is full (unless flags bit 0 is clear), then
 *  stores `msg` at (firstIndex+usedCount)%msgCount, increments usedCount and
 *  wakes queueReceive. */
s32 func_020068a0(Unk05c80_MessageQueue *mq, void *msg, s32 flags)
{
    u32 enabled;
    s32 lastIndex;

    enabled = func_02007a58();

    while (mq->msgCount <= mq->usedCount) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            func_02007a6c(enabled);
            return 0;
        } else {
            func_02006428(&mq->queueSend);
        }
    }

    lastIndex = (mq->firstIndex + mq->usedCount) % mq->msgCount;
    mq->msgArray[lastIndex] = msg;
    mq->usedCount++;
    func_02006478(&mq->queueReceive);
    func_02007a6c(enabled);
    return 1;
}

/** OS_ReceiveMessage in the public NitroSDK message source: waits on
 *  queueReceive while the queue is empty (unless flags bit 0 is clear), copies
 *  the head message when `msg` is not NULL, advances firstIndex and wakes
 *  queueSend. */
s32 func_02006934(Unk05c80_MessageQueue *mq, void **msg, s32 flags)
{
    u32 enabled;

    enabled = func_02007a58();

    while (mq->usedCount == 0) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            func_02007a6c(enabled);
            return 0;
        } else {
            func_02006428(&mq->queueReceive);
        }
    }

    if (msg != 0) {
        *msg = mq->msgArray[mq->firstIndex];
    }

    mq->firstIndex = (mq->firstIndex + 1) % mq->msgCount;
    mq->usedCount--;
    func_02006478(&mq->queueSend);
    func_02007a6c(enabled);
    return 1;
}

/** OS_JamMessage in the public NitroSDK message source: waits on queueSend
 *  while the queue is full (unless flags bit 0 is clear), then inserts `msg`
 *  at the new head (firstIndex+msgCount-1)%msgCount and wakes queueReceive. */
s32 func_020069d8(Unk05c80_MessageQueue *mq, void *msg, s32 flags)
{
    u32 enabled;

    enabled = func_02007a58();

    while (mq->msgCount <= mq->usedCount) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            func_02007a6c(enabled);
            return 0;
        } else {
            func_02006428(&mq->queueSend);
        }
    }

    mq->firstIndex = (mq->firstIndex + mq->msgCount - 1) % mq->msgCount;
    mq->msgArray[mq->firstIndex] = msg;
    mq->usedCount++;
    func_02006478(&mq->queueReceive);
    func_02007a6c(enabled);
    return 1;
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

/** OS_LockMutex in the public NitroSDK mutex source: with interrupts disabled,
 *  takes an unowned mutex, increments the recursion count when the running
 *  thread already owns it, or sleeps on the wait queue (recording the mutex at
 *  thread+0x84) until it is released. The running thread is read through the
 *  data_02152284 base (offset 4), as the original load does. */
void func_02006a8c(Unk05c80_Mutex *mutex)
{
    u32 saved;
    Unk05c80_Thread *currentThread;
    Unk05c80_Thread *ownerThread;

    saved = func_02007a58();
    currentThread = data_02152284.current;

    for (;;) {
        ownerThread = ((volatile Unk05c80_Mutex *)mutex)->thread;

        if (ownerThread == 0) {
            mutex->thread = currentThread;
            mutex->count++;
            func_02006ba8(currentThread, mutex);
            break;
        } else if (ownerThread == currentThread) {
            mutex->count++;
            break;
        } else {
            currentThread->mutex = mutex;
            func_02006428(&mutex->queue);
            currentThread->mutex = 0;
        }
    }

    func_02007a6c(saved);
}

/** OS_UnlockMutex in the public NitroSDK mutex source: with interrupts
 * disabled, releases one recursion level when the running thread owns the
 * mutex; at zero it unlinks the mutex from the thread's held list, clears the
 * owner and wakes the wait queue. The running thread is read through the
 * data_02152284 base (offset 4), as the original load does. */
void func_02006b10(Unk05c80_Mutex *mutex)
{
    u32 state = func_02007a58();
    Unk05c80_Thread *currentThread = data_02152284.current;

    if (mutex->thread == currentThread && --mutex->count == 0) {
        func_02006bcc(currentThread, mutex);
        mutex->thread = 0;
        func_02006478(&mutex->queue);
    }
    func_02007a6c(state);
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

/** OS_Init in the public NitroSDK init source (SDK_ARM9 branch): initializes
 * the arena, PXI, spin locks, arena extension, IRQ table and stack checker,
 * exceptions, MI, VAlarm, VRAM exclusivity, the thread system, reset support,
 * cartridge access, card access and PM, then waits for VCOUNT 0. Each callee is
 * a separate NitroSDK subsystem; the order is observable and must not change. */
void func_02006d0c(void)
{
    func_02006d54();  /* OS_InitArena */
    func_0200a324();  /* PXI_Init */
    func_02005a68();  /* OS_InitLock */
    func_02006e58();  /* OS_InitArenaEx */
    func_020057c0();  /* OS_InitIrqTable */
    func_02005a34();  /* OS_SetIrqStackChecker */
    func_02007230();  /* OS_InitException */
    func_02009230();  /* MI_Init */
    func_020079fc();  /* OS_InitVAlarm */
    func_02007d08();  /* OSi_InitVramExclusive */
    func_020060d4();  /* OS_InitThread */
    func_02007af0();  /* OS_InitReset */
    func_020112b0();  /* CTRDG_Init */
    func_02010260();  /* CARD_Init */
    func_0200db08();  /* PM_Init */
    func_02006cec();  /* OSi_WaitVCount0 */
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


/** OSi_InsertLinkToQueue in the public NitroSDK thread source: inserts
 *  `thread` into the caller-owned wait queue ordered by descending priority.
 *  The scan advances past entries whose numeric priority is less than or equal
 *  to `thread`'s priority and stops at the first higher-priority entry, so
 *  existing equal-priority threads stay ahead of the new thread; an
 *  already-queued thread is a no-op. The queue owns its links; the thread
 *  fields are +0x70 priority and +0x7c/+0x80 previous/next links. */
void func_02005e34(Unk05c80_ThreadQueue *queue, Unk05c80_Thread *thread)
{
    Unk05c80_Thread *next = queue->head;

    while (next && next->priority <= thread->priority) {
        if (next == thread) {
            return;
        }
        next = next->linkNext;
    }

    if (!next) {
        Unk05c80_Thread *prev = queue->tail;

        if (!prev) {
            queue->head = thread;
        } else {
            prev->linkNext = thread;
        }

        thread->linkPrev = prev;
        thread->linkNext = 0;
        queue->tail = thread;
    } else {
        Unk05c80_Thread *prev = next->linkPrev;

        if (!prev) {
            queue->head = thread;
        } else {
            prev->linkNext = thread;
        }

        thread->linkPrev = prev;
        thread->linkNext = next;
        next->linkPrev = thread;
    }
}

/** OS_WakeupThread in the public NitroSDK thread source (SDK_THREAD_INFINITY
 *  branch): with interrupts disabled, pops every thread from `queue`, marks
 *  it READY, clears its queue pointer and queue links, then empties the queue
 *  and reschedules. `queue` is caller-owned. */
void func_02006478(Unk05c80_ThreadQueue *queue)
{
    u32 state = func_02007a58();

    if (queue->head) {
        while (queue->head) {
            Unk05c80_Thread *thread = func_02005eac(queue);

            thread->state = OS_THREAD_STATE_READY;
            thread->queue = 0;
            thread->linkNext = 0;
            thread->linkPrev = 0;
        }

        queue->tail = 0;
        queue->head = 0;
        func_0200600c();
    }

    func_02007a6c(state);
}

/** OS_InitArenaEx in the public NitroSDK arena source: initializes the MAINEX
 *  arena bounds and, when MAINEX is disabled or the console is the 4MB
 *  configuration, programs protection regions 1 and 2. Arena setters and
 *  protection-region bodies are owned by the OS subsystem. */
void func_02006e58(void)
{
    func_02007078(2, func_02006eec(2));
    func_0200708c(2, func_02006fd0(2));

    if (!data_021524dc.mainExArenaEnabled ||
        ((func_02006888() & 3) == 1)) {
        func_02007220((void *)0x0200002b);
        func_02007228((void *)0x023e0021);
    }
}

/** OS_FreeToHeap in the public NitroSDK allocate source: frees the cell
 *  HEADERSIZE bytes before `ptr` from the selected heap (heap < 0 selects the
 *  arena's current heap), unlinking it from the allocated list and inserting
 *  it into the free list with interrupts disabled. The OS heap owns all
 *  descriptors and cells; `ptr` came from OS_AllocFromHeap. */
void func_02007170(s32 id, s32 heap, void *ptr)
{
    Unk05c80_HeapInfo *heapInfo;
    Unk05c80_HeapDesc *hd;
    Unk05c80_Cell *cell;
    u32 state;

    state = func_02007a58();
    heapInfo = data_021524e4[id];
    if (heap < 0) {
        heap = heapInfo->currentHeap;
    }

    hd = &heapInfo->heapArray[heap];
    cell = (Unk05c80_Cell *)((u8 *)ptr - 0x20);
    hd->allocated = func_020070a0(hd->allocated, cell);
    hd->free = func_020070c8(hd->free, cell);
    func_02007a6c(state);
}

/** OS_InitException in the public NitroSDK exception source: if the debugger
 *  vector holds a pointer into main RAM (0x02600000..0x02800000), save it as
 *  the debugger handler; otherwise clear the handler and install
 *  OSi_ExceptionHandler (func_020072a0) in both exception vectors. Finally
 *  clear the user exception handler. The exception subsystem owns the slots. */
void func_02007230(void)
{
    u32 debuggerVector = *(u32 *)0x027ffd9c;
    volatile u32 *vectorBuf = (volatile u32 *)0x027e3000;

    if (debuggerVector >= 0x02600000 && debuggerVector < 0x02800000) {
        data_02152508.debuggerHandler = (Unk05c80_ExceptionHandler)debuggerVector;
    } else {
        data_02152508.debuggerHandler = 0;
    }

    if (!data_02152508.debuggerHandler) {
        *(u32 *)0x027ffd9c = (u32)func_020072a0;
        vectorBuf[0x3f7] = (u32)func_020072a0;
    }

    data_02152508.userExceptionHandler = 0;
}
