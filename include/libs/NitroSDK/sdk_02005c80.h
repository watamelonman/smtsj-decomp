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

#endif
