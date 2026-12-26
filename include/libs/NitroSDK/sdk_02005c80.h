#ifndef SDK_02005C80_H
#define SDK_02005C80_H

#include "libs/NitroSDK/sdk_02005a08.h"

struct Unk05c80_Mutex;

/** Borrowed OSThread prefix: priority is at +0x70, the held-mutex queue head
 *  and tail at +0x88/+0x8c, the sleep alarm at +0xb0 and the optional
 *  destructor at +0xb4, as established by the original loads/stores and by
 *  the matching OS_SetThreadPriority body immediately before priority in this
 *  unit. The thread storage itself remains owned by the OS thread subsystem. */
typedef struct Unk05c80_Thread {
    u8 pad_0000[0x70];
    u32 priority;                 /* +0x70 */
    u8 pad_0074[0x14];
    struct Unk05c80_Mutex *mutexHead; /* +0x88 */
    struct Unk05c80_Mutex *mutexTail; /* +0x8c */
    u8 pad_0090[0x20];
    void *alarmForSleep;          /* +0xb0 */
    void (*destructor)(void *);   /* +0xb4 */
} Unk05c80_Thread;

/** Borrowed prefix of the OS thread-system block at data_02152260. The word at
 *  +0x20 is the next thread id: func_02005e1c increments and returns it, and
 *  its only caller (OS_CreateThread, func_0200621c) stores the result into the
 *  new thread's id field at +0x6c. The rest of the block is owned by the OS
 *  thread subsystem. */
typedef struct Unk05c80_ThreadState {
    u8 pad_0000[0x20];
    u32 nextThreadId;             /* +0x20 */
    u8 pad_0024[0x4];
    Unk05c80_Thread *current;     /* +0x28: running thread (OS_ExitThread) */
} Unk05c80_ThreadState;

/** Borrowed OSMutex: head and tail of the wait queue at +0/+4, the owning
 *  thread at +8 and the recursion count at +0xc, as cleared by func_02006a74
 *  and used by the sound mutex at data_02152628. The links at +0x10/+0x14
 *  chain the mutexes a thread holds (func_02006ba8/func_02006bcc). */
typedef struct Unk05c80_Mutex {
    void *queueHead;              /* +0x00 */
    void *queueTail;              /* +0x04 */
    void *thread;                 /* +0x08 */
    s32 count;                    /* +0x0c */
    struct Unk05c80_Mutex *next;  /* +0x10 */
    struct Unk05c80_Mutex *prev;  /* +0x14 */
} Unk05c80_Mutex;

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

/** OS_InitMutex equivalent: clears the wait queue, owner and recursion count
 *  of a caller-owned mutex. */
void func_02006a74(Unk05c80_Mutex *mutex);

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

#endif
