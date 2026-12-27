#ifndef SDK_02005C80_H
#define SDK_02005C80_H

#include "libs/NitroSDK/sdk_02005a08.h"

struct Unk05c80_Mutex;
struct Unk05c80_Thread;
struct Unk05c80_Alarm;
/** Borrowed OSMutexQueue: head at +0 and tail at +4. The queue storage is
 *  caller-owned; OSi_RemoveMutexLinkFromQueue (func_02005f34) pops its head. */
typedef struct Unk05c80_MutexQueue {
    struct Unk05c80_Mutex *head;         /* +0x00 */
    struct Unk05c80_Mutex *tail;         /* +0x04 */
} Unk05c80_MutexQueue;
struct Unk05c80_Cell;

/** Borrowed OSContext register frame and coprocessor save area. The original
 *  OS_SaveContext (func_020067f0) stores cpsr at +0, r0..r12 at +4..+0x34,
 *  sp at +0x38, lr at +0x3c, pc_plus4 at +0x40 and the SVC-bank sp at +0x44,
 *  then saves coprocessor state through CP_SaveContext starting at +0x48. The
 *  complete context storage requirement is therefore 0x64 bytes: 0x48 bytes
 *  of core register frame plus 0x1c bytes of opaque coprocessor state, which
 *  is why every OSThread starts with it and thread state follows at +0x64.
 *  The thread being resumed owns the complete frame. */
typedef struct Unk05c80_Context {
    u32 cpsr;                     /* +0x00 */
    u32 r[13];                    /* +0x04: r0..r12 */
    u32 sp;                       /* +0x38 */
    u32 lr;                       /* +0x3c */
    u32 pc_plus4;                 /* +0x40 */
    u32 spSvc;                    /* +0x44: SVC-bank stack pointer */
    u8 coprocessor[0x1c];         /* +0x48: opaque coprocessor state */
} Unk05c80_Context;

/** Borrowed OSThreadQueue: head at +0 and tail at +4. The queue storage is
 *  caller-owned; OSi_RemoveLinkFromQueue (func_02005eac) pops its head. */
typedef struct Unk05c80_ThreadQueue {
    struct Unk05c80_Thread *head; /* +0x00 */
    struct Unk05c80_Thread *tail; /* +0x04 */
} Unk05c80_ThreadQueue;

/** Borrowed OSThread prefix. The state, next, id, priority, profiler, queue and
 *  link fields follow the public OSThread layout; the observed offsets are
 *  state +0x64, next +0x68, id +0x6c, priority +0x70, profiler +0x74, queue
 *  +0x78 and link prev/next +0x7c/+0x80. The mutex the thread is waiting on is
 *  at +0x84 (OS_LockMutex), the held-mutex queue head and tail are at
 *  +0x88/+0x8c, stack top/bottom/warning at +0x90/+0x94/+0x98 (OS_CreateThread),
 *  the join queue at +0x9c (OS_WakeupThread(&thread->joinQueue)
 *  in func_020063cc), specific[3] at +0xa4, the sleep alarm at +0xb0 and the
 *  optional destructor at +0xb4, as established by the original loads/stores
 *  (OS_SetThreadPriority reads and writes the same +0x70 priority field). The
 *  thread storage itself remains owned by the OS thread subsystem. */
typedef struct Unk05c80_Thread {
    Unk05c80_Context context;     /* +0x00: complete 0x64-byte context */
    u32 state;                    /* +0x64 */
    struct Unk05c80_Thread *next; /* +0x68 */
    u32 id;                       /* +0x6c */
    u32 priority;                 /* +0x70 */
    void *profiler;               /* +0x74 */
    Unk05c80_ThreadQueue *queue;  /* +0x78 */
    struct Unk05c80_Thread *linkPrev;   /* +0x7c */
    struct Unk05c80_Thread *linkNext;   /* +0x80 */
    struct Unk05c80_Mutex *mutex;  /* +0x84: mutex this thread is waiting on */
    Unk05c80_MutexQueue mutexQueue; /* +0x88 */
    u32 stackTop;                 /* +0x90 */
    u32 stackBottom;              /* +0x94 */
    u32 stackWarningOffset;       /* +0x98 */
    Unk05c80_ThreadQueue joinQueue; /* +0x9c */
    void *specific[3];            /* +0xa4 */
    struct Unk05c80_Alarm *alarmForSleep; /* +0xb0 */
    void (*destructor)(void *);   /* +0xb4 */
    void *userParameter;          /* +0xb8 */
    s32 systemErrno;              /* +0xbc */
} Unk05c80_Thread;

/** Callback run around a thread switch; both threads are borrowed and remain
 *  owned by the thread subsystem. */
typedef void (*Unk05c80_SwitchThreadCallback)(Unk05c80_Thread *from, Unk05c80_Thread *to);

/** Borrowed prefix of the OS thread-system block at data_02152260. The word at
 *  +0x00 is OSi_SystemCallbackInSwitchThread (OSi_RescheduleThread). The word at
 *  +0x20 is the next thread id: func_02005e1c increments and returns it, and
 *  its only caller (OS_CreateThread, func_0200621c) stores the result into the
 *  new thread's id field at +0x6c. The destructor stack that
 *  OSi_ExitThread_ArgSpecified (func_02006338) reads is at +0x1c. Initialized
 *  at +0x0c and irqDepth at +0x26 are the OS_InitThread / OSi_RescheduleThread
 *  fields. The running thread is at +0x28, the priority-ordered thread list at
 *  +0x2c and the switch callback at +0x30, as read by func_02006318,
 *  func_02006508 and func_020066c4. Idle and launcher threads occupy +0x34 and
 *  +0xf4 (data_02152294 / data_02152354). The rest of the block is owned by the
 *  OS thread subsystem. */
typedef struct Unk05c80_ThreadState {
    Unk05c80_SwitchThreadCallback systemCallback; /* +0x00 */
    u32 rescheduleCount;          /* +0x04: scheduler disable nesting */
    Unk05c80_Thread **currentSlot; /* +0x08: indirect current thread */
    u32 initialized;              /* +0x0c: OSi_IsThreadInitialized */
    u8 pad_0010[0xc];
    void *stackForDestructor;     /* +0x1c: stack used to run destructors */
    u32 nextThreadId;             /* +0x20 */
    u16 isNeedRescheduling;       /* +0x24 */
    u16 irqDepth;                 /* +0x26 */
    Unk05c80_Thread *current;     /* +0x28: running thread (OS_ExitThread) */
    Unk05c80_Thread *list;        /* +0x2c: priority-ordered thread list */
    Unk05c80_SwitchThreadCallback switchCallback; /* +0x30 */
    Unk05c80_Thread idle;         /* +0x34: OSi_IdleThread (data_02152294) */
    Unk05c80_Thread launcher;     /* +0xf4: OSi_LauncherThread (data_02152354) */
} Unk05c80_ThreadState;

/** Borrowed OSi_ThreadInfo core as the mutex helpers address it: the scheduler
 *  flag at +0, the interrupt nesting depth at +2 and the running thread at +4.
 *  The original OS_UnlockMutex (func_02006b10) and OS_LockMutex
 *  (func_02006a8c) load the running thread with the literal 0x02152284 plus
 *  offset 4, i.e. through this base rather than data_02152260, and the same
 *  slots alias data_02152260+0x24..+0x2c. OSi_RescheduleThread also reads the
 *  list at +8 and the switch callback at +0xc. The OS owns the block; callers
 *  only read the observed fields. */
typedef struct Unk05c80_ThreadInfoCore {
    u16 isNeedRescheduling;       /* +0x00: set when a switch was deferred */
    u16 irqDepth;                 /* +0x02: interrupt nesting depth */
    Unk05c80_Thread *current;     /* +0x04: running thread */
    Unk05c80_Thread *list;        /* +0x08 */
    Unk05c80_SwitchThreadCallback switchCallback; /* +0x0c */
} Unk05c80_ThreadInfoCore;


/** Borrowed OSMutex: head and tail of the wait queue at +0/+4, the owning
 *  thread at +8 and the recursion count at +0xc, as cleared by func_02006a74
 *  and used by the sound mutex at data_02152628. The links at +0x10/+0x14
 *  chain the mutexes a thread holds (func_02006ba8/func_02006bcc) and are also
 *  read by OSi_RemoveMutexLinkFromQueue (func_02005f34). */
typedef struct Unk05c80_Mutex {
    Unk05c80_ThreadQueue queue;   /* +0x00 */
    struct Unk05c80_Thread *thread; /* +0x08 */
    s32 count;                    /* +0x0c */
    struct Unk05c80_Mutex *next;  /* +0x10 */
    struct Unk05c80_Mutex *prev;  /* +0x14 */
} Unk05c80_Mutex;

/** Borrowed OSMessageQueue: send wait queue at +0, receive wait queue at +8,
 *  caller-owned message array at +0x10, capacity at +0x14, first index at +0x18
 *  and used count at +0x1c. The original OS_SendMessage (func_020068a0),
 *  OS_ReceiveMessage (func_02006934) and OS_JamMessage (func_020069d8) read and
 *  write these fields; the queue storage is caller-owned. */
typedef struct Unk05c80_MessageQueue {
    Unk05c80_ThreadQueue queueSend;    /* +0x00 */
    Unk05c80_ThreadQueue queueReceive; /* +0x08 */
    void **msgArray;                   /* +0x10 */
    s32 msgCount;                      /* +0x14 */
    s32 firstIndex;                    /* +0x18 */
    s32 usedCount;                     /* +0x1c */
} Unk05c80_MessageQueue;

/** Borrowed OSAlarm: handler/arg/tag occupy +0/+4/+8, the 64-bit fire tick is
 *  two words at +0xc (kept as u32 so the record stays 44 bytes without u64
 *  padding), prev/next at +0x14/+0x18 and period/start as word pairs at
 *  +0x1c/+0x24. OS_Sleep (func_020065fc) only needs the 44-byte stack slot;
 *  OS_CreateAlarm/OS_SetAlarm own the field writes. */
typedef struct Unk05c80_Alarm {
    void (*handler)(void *);      /* +0x00 */
    void *arg;                    /* +0x04 */
    u32 tag;                      /* +0x08 */
    u32 fireLo;                   /* +0x0c */
    u32 fireHi;                   /* +0x10 */
    struct Unk05c80_Alarm *prev;  /* +0x14 */
    struct Unk05c80_Alarm *next;  /* +0x18 */
    u32 periodLo;                 /* +0x1c */
    u32 periodHi;                 /* +0x20 */
    u32 startLo;                  /* +0x24 */
    u32 startHi;                  /* +0x28 */
} Unk05c80_Alarm;

/** Borrowed os_alloc.c Cell prefix: prev at +0, next at +4 and size at +8.
 *  DLExtract uses the links; DLInsert (func_020070c8) also coalesces through
 *  size. The heap owns the cell storage. */
typedef struct Unk05c80_Cell {
    struct Unk05c80_Cell *prev;   /* +0x00 */
    struct Unk05c80_Cell *next;   /* +0x04 */
    s32 size;                     /* +0x08 */
} Unk05c80_Cell;

/** Borrowed os_alloc.c HeapDesc prefix: size at +0, free-list head at +4 and
 *  allocated-list head at +8. OS_FreeToHeap unlinks the cell from allocated
 *  and inserts it into free; the heap subsystem owns the descriptors. */
typedef struct Unk05c80_HeapDesc {
    s32 size;                     /* +0x00 */
    Unk05c80_Cell *free;          /* +0x04 */
    Unk05c80_Cell *allocated;     /* +0x08 */
} Unk05c80_HeapDesc;

/** Borrowed os_alloc.c OSHeapInfo prefix: current heap handle at +0 and heap
 *  descriptor array at +0x10. The arena allocator owns the storage. */
typedef struct Unk05c80_HeapInfo {
    s32 currentHeap;              /* +0x00 */
    s32 numHeaps;                 /* +0x04 */
    void *arenaStart;             /* +0x08 */
    void *arenaEnd;               /* +0x0c */
    Unk05c80_HeapDesc *heapArray; /* +0x10 */
} Unk05c80_HeapInfo;

/** Borrowed arena initialization flags at data_021524dc: initialized at +0 and
 *  OSi_MainExArenaEnabled at +4 (read by OS_InitArenaEx and the arena getters). */
typedef struct Unk05c80_ArenaState {
    u32 initialized;              /* +0x00 */
    s32 mainExArenaEnabled;       /* +0x04 */
} Unk05c80_ArenaState;

/** OSExceptionHandler signature for the exception subsystem callbacks. */
typedef void (*Unk05c80_ExceptionHandler)(u32 exinfo, void *stack);

/** Borrowed exception-subsystem globals at data_02152508: debugger hook at +0,
 *  user handler argument at +4 and user handler at +8. The OS exception code
 *  owns these slots; OS_InitException replaces the debugger hook and clears
 *  the user handler. */
typedef struct Unk05c80_ExceptionState {
    Unk05c80_ExceptionHandler debuggerHandler; /* +0x00 */
    void *userExceptionHandlerArg;             /* +0x04 */
    Unk05c80_ExceptionHandler userExceptionHandler; /* +0x08 */
} Unk05c80_ExceptionState;

/** OSThreadState values used by the scheduler helpers. */
#define OS_THREAD_STATE_WAITING 0
#define OS_THREAD_STATE_READY 1
#define OS_THREAD_STATE_TERMINATED 2

/** OS_SendMessage/OS_ReceiveMessage/OS_JamMessage flags. */
#define OS_MESSAGE_NOBLOCK 0
#define OS_MESSAGE_BLOCK 1

/** HW_SYSTEM_CLOCK used by OS_MilliSecondsToTicks in OS_Sleep. */
#define OS_SYSTEM_CLOCK 33514000

/** HW_PSR_IRQ_DISABLE: the CPSR I bit, set on a context that must resume with
 *  interrupts masked (OSi_ExitThread_ArgSpecified ORs it into context.cpsr). */
#define HW_PSR_IRQ_DISABLE 0x80

/** OSArenaInfo at HW_ARENA_INFO_BUF (0x027ffda0): low then high bounds for the
 *  nine NitroSDK arenas (OS_ARENA_MAX), as addressed by the original loads at
 *  +0x00 (lo) and +0x24 (hi). Owned by the OS; callers only borrow it. */
typedef struct Unk05c80_ArenaInfo {
    void *lo[9];                  /* +0x00 */
    void *hi[9];                  /* +0x24 */
} Unk05c80_ArenaInfo;

#define OS_ARENA_INFO ((Unk05c80_ArenaInfo *)0x027ffda0)

/** REG_EXMEMCNT (0x04000204): bit 7 hands the cartridge (GBA slot) bus and
 *  bit 11 the DS card bus to ARM7 when set, ARM9 when clear. */
#define REG_EXMEMCNT (*(volatile u16 *)0x04000204)
#define EXMEMCNT_CARTRIDGE_ARM7 0x0080
#define EXMEMCNT_CARD_ARM7 0x0800

/** HW_CARD_LOCK_BUF: shared lock word used by OS_LockCard/OS_UnlockCard. Its
 *  address is the literal the delink uses for both card-lock wrappers. */
#define HW_CARD_LOCK_BUF ((OSLockWord *)0x027fffe0)

/** HW_CTRDG_LOCK_BUF: shared lock word used by the cartridge-lock wrappers
 *  (literal 0x027fffe8 in both func_02005c80 and func_02005cac). */
#define HW_CTRDG_LOCK_BUF ((OSLockWord *)0x027fffe8)


/** OSi_AllocateCartridgeBus equivalent: gives the cartridge bus to ARM9. */
void func_02005ccc(void);

/** OSi_FreeCartridgeBus equivalent: gives the cartridge bus back to ARM7. */
void func_02005ce4(void);

/** OSi_AllocateCardBus equivalent: gives the card bus to ARM9. */
void func_02005d34(void);

/** OSi_FreeCardBus equivalent: gives the card bus back to ARM7. */
void func_02005d4c(void);

/** OS_SetArenaLo equivalent: stores a new low bound for arena `id`. */
void func_0200708c(u32 id, void *newLo);

/** OS_ReadOwnerOfLockWord equivalent: returns the halfword owner tag at +4. */
u16 func_02005d64(const OSLockWord *lockp);

/** OS_TryLockCard equivalent: forwards lockID to OS_TryLockByWord with the
 *  card lock word and the card-bus allocator. */
s32 func_02005cfc(u16 lockID);

/** OS_UnlockCard equivalent: forwards lockID to OS_UnlockByWord with the card
 *  lock word and the card-bus free helper. */
s32 func_02005d18(u16 lockID);

/** OSi_GetUnusedThreadId equivalent: increments and returns the next thread
 *  id from the shared thread-system block at data_02152260. */
s32 func_02005e1c(void);

/** OS_RescheduleThread equivalent: runs OSi_RescheduleThread with interrupts
 *  disabled and restores the incoming interrupt mode. */
void func_02006530(void);

/** OS_GetConsoleType equivalent for the final-ROM build: caches and returns
 *  OS_CONSOLE_NITRO | OS_CONSOLE_DEV_CARD | OS_CONSOLE_SIZE_4MB. */
u32 func_02006888(void);

/** OS_SendMessage equivalent: enqueues `msg` at the tail of a caller-owned
 *  message queue, blocking on the send wait queue when `flags` has bit 0. */
s32 func_020068a0(Unk05c80_MessageQueue *mq, void *msg, s32 flags);

/** OS_ReceiveMessage equivalent: dequeues the head message, blocking on the
 *  receive wait queue when `flags` has bit 0. */
s32 func_02006934(Unk05c80_MessageQueue *mq, void **msg, s32 flags);

/** OS_JamMessage equivalent: inserts `msg` at the head of a caller-owned
 *  message queue, blocking on the send wait queue when `flags` has bit 0. */
s32 func_020069d8(Unk05c80_MessageQueue *mq, void *msg, s32 flags);

/** OS_InitMutex equivalent: clears the wait queue, owner and recursion count
 *  of a caller-owned mutex. */
void func_02006a74(Unk05c80_Mutex *mutex);

/** OS_LockMutex equivalent: acquires a caller-owned mutex, blocking while
 *  another thread holds it. */
void func_02006a8c(Unk05c80_Mutex *mutex);

/** OS_SetThreadPriority equivalent: moves a scheduler-list thread to `prio`. */
s32 func_0200654c(Unk05c80_Thread *thread, u32 prio);

/** OS_Sleep equivalent: sleeps the running thread for `msec` milliseconds. */
void func_020065fc(u32 msec);

/** OS_GetThreadPriority equivalent: returns the thread priority field. */
u32 func_020065f4(const Unk05c80_Thread *thread);

/** OS_SetThreadDestructor equivalent: stores the destructor callback. */
void func_02006764(Unk05c80_Thread *thread, void (*destructor)(void *));

/** OS_IsRunOnEmulator equivalent for the final-ROM build: always FALSE. */
s32 func_02006880(void);

/** OSi_IdleThreadProc equivalent: enables interrupts once, then halts forever. */
void func_020066ec(void);

/** OS_GetArenaHi equivalent: high bound of arena `id`. */
void *func_02006ec4(u32 id);

/** OS_GetArenaLo equivalent: low bound of arena `id`. */
void *func_02006ed8(u32 id);

/** OS_SetArenaHi equivalent: stores a new high bound for arena `id`. */
void func_02007078(u32 id, void *newHi);

/** OS_UnlockCartridge equivalent: releases the cartridge lock word. */
s32 func_02005c80(u16 lockID);

/** OS_TryLockCartridge equivalent: tries to take the cartridge lock word. */
s32 func_02005cac(u16 lockID);

/** OS_ExitThread equivalent: exits the running thread with a NULL argument. */
void func_02006318(void);

/** OSi_SleepAlarmCallback equivalent: wakes the thread a sleep alarm holds. */
void func_020066a4(Unk05c80_Thread **threadSlot);

/** OSi_EnqueueTail equivalent: appends a mutex to a thread's held queue. */
void func_02006ba8(Unk05c80_Thread *thread, Unk05c80_Mutex *mutex);

/** OSi_DequeueItem equivalent: unlinks a mutex from a thread's held queue. */
void func_02006bcc(Unk05c80_Thread *thread, Unk05c80_Mutex *mutex);

/** OSi_RemoveMutexLinkFromQueue equivalent: pops and returns the head mutex of
 *  a caller-owned mutex queue, updating the head/tail links. */
Unk05c80_Mutex *func_02005f34(Unk05c80_MutexQueue *queue);

/** OSi_RemoveLinkFromQueue equivalent: pops and returns the head thread of a
 *  caller-owned thread queue, clearing the thread's queue pointer when empty. */
Unk05c80_Thread *func_02005eac(Unk05c80_ThreadQueue *queue);

/** OS_WakeupThreadDirect equivalent: marks a caller-owned thread READY and
 *  reschedules with interrupts disabled. */
void func_020064e0(Unk05c80_Thread *thread);

/** OS_SelectThread equivalent: returns the first READY thread in the
 *  priority-ordered thread list, or NULL. */
Unk05c80_Thread *func_02006508(void);

/** OS_SetSwitchThreadCallback equivalent: swaps the switch callback with
 *  interrupts disabled and returns the previous callback. */
Unk05c80_SwitchThreadCallback func_020066c4(Unk05c80_SwitchThreadCallback callback);

/** DLExtract equivalent: unlinks `cell` from the doubly linked heap list and
 *  returns the new list head (or cell->next when the removed cell was head). */
Unk05c80_Cell *func_020070a0(Unk05c80_Cell *list, Unk05c80_Cell *cell);

/** OS_GetLockID equivalent: allocates the next ARM9 lock id from the shared
 *  lock-id bitmap at 0x027fffb0 and returns it, or OS_LOCK_ID_ERROR. CLZ and
 *  SP1P3 branch pairs keep this delinked (See DEC-556). */
s32 func_02005d6c(void);

/** OSi_InsertLinkToQueue equivalent: inserts `thread` into `queue` ordered by
 *  priority, returning early if it is already queued. */
void func_02005e34(Unk05c80_ThreadQueue *queue, Unk05c80_Thread *thread);

/** OS_WakeupThread equivalent: marks every queued thread READY, clears its
 *  queue and queue links, and reschedules with interrupts disabled. */
void func_02006478(Unk05c80_ThreadQueue *queue);

/** OS_InitContext equivalent: initializes a fresh ARM/Thumb context for
 *  `newpc` with stack pointer derived from `newsp` (reserving the SVC stack),
 *  mode/state bits from the PC low bit, and zeroed general registers. SP1P3
 *  branch pairs keep this delinked (See DEC-556). */
void func_0200676c(Unk05c80_Context *context, u32 newpc, u32 newsp);

/** OS_InitArenaEx equivalent: initializes the MAINEX arena bounds and, for the
 *  4MB console configuration, sets protection regions 1 and 2. */
void func_02006e58(void);

/** OS_FreeToHeap equivalent: unlinks the allocated cell for `ptr` from the
 *  selected heap's allocated list and inserts it into its free list with
 *  interrupts disabled. */
void func_02007170(s32 id, s32 heap, void *ptr);

/** OS_InitException equivalent: installs the exception vectors unless a
 *  debugger hook was supplied, and clears the user exception handler. */
void func_02007230(void);

/** OSi_ExceptionHandler equivalent: the original is an asm body (SP1P3 bne/b
 *  pairs, CPSR mrs, stmdb ip). Stays delinked (See DEC-557). */
void func_020072a0(u32 exinfo, void *stack);

/** OSi_SetExContext equivalent: the original is an asm body (CPSR/SPSR
 *  mrs/msr, reads the exception dump through ip). Stays delinked (See DEC-557). */
void func_02007338(void);

/** OSi_DisplayExContext final-ROM body equivalent: invokes the user exception
 *  handler with the saved exception context if one is installed. The original
 *  CPSR/stack switch stays delinked (See DEC-556). */
void func_020073c8(void);

/** DC_FlushRange equivalent: cleans and invalidates each 0x20-byte cache line
 *  covering [startAddr, startAddr + nBytes). The caller owns the range; the
 *  original body is a CP15 cache-maintenance loop and stays in the delink (See DEC-547). */
void func_02006c94(const void *startAddr, u32 nBytes);

/** DC_StoreAll equivalent: cleans every cache line of the four 0x40000000
 *  regions. It takes no arguments and owns no storage; the original body is a
 *  CP15 cache-maintenance loop and stays in the delink (See DEC-547). */
void func_02006bfc(void);

/** Remove a member of the scheduler list without freeing its storage. */
void func_02005fc4(Unk05c80_Thread *thread);

/** Pass the borrowed exit argument to the current thread's optional destructor. */
void func_02006394(void *arg);

/** Return the previous disable depth. Callers must avoid unsigned overflow. */
u32 func_020066fc(void);

/** Return the prior disable depth, leaving zero unchanged. */
u32 func_02006730(void);

/** Release all held mutexes before destroying the supplied thread. */
void func_02006b6c(Unk05c80_Thread *thread);

/** OS_ReleaseLockID returns an allocated ARM9 ID to the shared bitmap. */
void func_02005dd4(u16 lockID);

/** OSi_RemoveSpecifiedLinkFromQueue equivalent: unlinks `thread` from the
 *  caller-owned queue it is on and returns it, or NULL when it is not queued. */
Unk05c80_Thread *func_02005ee0(Unk05c80_ThreadQueue *queue, Unk05c80_Thread *thread);

/** OSi_InsertThreadToList equivalent: inserts `thread` into the priority-ordered
 *  scheduler list before the first thread of equal or higher priority; new
 *  threads precede existing threads with the same priority. */
void func_02005f64(Unk05c80_Thread *thread);

/** OS_SleepThread equivalent: queues the running thread on `queue` (when not
 *  NULL), marks it WAITING and reschedules. */
void func_02006428(Unk05c80_ThreadQueue *queue);

/** OSi_ExitThread_ArgSpecified equivalent: either resumes the thread through
 *  OSi_ExitThread on the destructor stack with `arg` in r0, or runs
 *  OSi_ExitThread(arg) directly when no destructor stack is set. */
void func_02006338(Unk05c80_Thread *thread, void *arg);

/** OSi_ExitThread_Destroy equivalent: tears the running thread down (unlocks
 *  its mutexes, unlinks it from its queue and the scheduler list), wakes its
 *  joiners, marks it TERMINATED and reschedules; OS_Terminate follows. */
void func_020063cc(void);

/** OS_UnlockMutex equivalent: releases one recursion level of a mutex owned by
 *  the running thread, clearing ownership and waking waiters at count zero. */
void func_02006b10(Unk05c80_Mutex *mutex);

/** OS_Init equivalent: initializes every OS subsystem in the original order. */
void func_02006d0c(void);

/** OSi_RescheduleThread equivalent: switches to the highest-priority READY
 *  thread, or defers the switch while IRQs are nested. */
void func_0200600c(void);

/** OS_InitThread equivalent: one-time thread-system setup, including the
 *  launcher and idle threads. */
void func_020060d4(void);

/** OS_CreateThread equivalent: initializes a caller-owned thread record with
 *  `func`/`arg`/`stack`/`stackSize`/`prio` and inserts it into the scheduler
 *  list as WAITING. */
void func_0200621c(Unk05c80_Thread *thread, void (*func)(void *), void *arg,
                   void *stack, u32 stackSize, u32 prio);

/** OS_InitArena equivalent: one-time ARM9 arena bound setup. */
void func_02006d54(void);

/** OS_GetInitArenaHi equivalent: default high bound for arena `id`. */
void *func_02006eec(u32 id);

/** OS_GetInitArenaLo equivalent: default low bound for arena `id`. */
void *func_02006fd0(u32 id);

/** DLInsert equivalent: inserts `cell` into the address-ordered free list and
 *  coalesces with neighbours. */
Unk05c80_Cell *func_020070c8(Unk05c80_Cell *list, Unk05c80_Cell *cell);

/** OS_SaveContext saves the current 0x64-byte register and coprocessor frame
 *  into `context` for a later OS_LoadContext; the caller must provide complete
 *  Unk05c80_Context storage and owns it. The delinked SDK routine returns
 *  zero directly and saves one in r0 for the resumed thread. */
s32 func_020067f0(Unk05c80_Context *context);

/** OS_LoadContext resumes execution from a saved register frame. */
void func_0200683c(Unk05c80_Context *context);

/** DC_FlushAll cleans and invalidates the whole ARM9 data cache. */
void func_02006c28(void);

#endif
