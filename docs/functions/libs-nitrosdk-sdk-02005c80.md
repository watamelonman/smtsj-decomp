# NitroSDK thread, emulator and spin-lock helpers (0x02005c80)

Thirteen functions in this unit match the original ARM instructions at **100%**
in objdiff using mwccarm 2.0/sp1p5 (four from M2-T819, four from M2-T820, five
from M2-T821). Six more from M2-T822 (the four bus helpers, the two card-lock
wrappers, the thread-id allocator, the rescheduler, the final-ROM console-type
query and the mutex initialiser) and six from M2-T823 (the two cartridge-lock
wrappers, `OS_ExitThread`, the sleep-alarm callback and the two held-mutex
queue helpers) bring the total to twenty-five. Fifteen functions stay on the
hard list: ten are CP15-only bodies, two more are the cache-range loops, one
is a hand-written tail-call thunk with a fixed scratch register, one is a
hand-written interworking call sequence and one is the hand-written VCOUNT
spin. They continue to link from the delinked object, and the
original `func_` symbols are retained for objdiff and linking. This TU remains
linked from the delink until a human marks it `complete`.

## Public source evidence

The implementations correspond to the public NitroSDK sources at
[ntrtwl/NitroSDK revision eaae40f](https://github.com/ntrtwl/NitroSDK), the
dependency pinned by pret/pokeplatinum:

- `libraries/os/src/os_spinLock.c`: `OS_ReadOwnerOfLockWord`,
  `OS_UnLockCartridge`, the static bus helpers
  `OSi_AllocateCartridgeBus` / `OSi_FreeCartridgeBus` (EXMEMCNT bit 7) and
  `OSi_AllocateCardBus` / `OSi_FreeCardBus` (EXMEMCNT bit 11), and the card-lock
  wrappers `OS_TryLockCard` / `OS_UnlockCard`, all using the literal-pool word
  `0x04000204` (REG_EXMEMCNT) or the card lock word at HW_CARD_LOCK_BUF
  (0x027fffe0).
- `libraries/os/src/os_thread.c`: `OS_GetThreadPriority`,
  `OS_SetThreadDestructor`, `OSi_GetUnusedThreadId`,
  `OS_RescheduleThread`, `OS_ExitThread`, `OSi_SleepAlarmCallback` and
  `OSi_IdleThreadProc` (line 1163:
  `(void)OS_EnableInterrupts(); while (1) OS_Halt();`).
- `libraries/os/src/os_spinLock.c` also has `OS_UnlockCartridge` and
  `OS_TryLockCartridge`, which pass the cartridge lock word at
  HW_CTRDG_LOCK_BUF (0x027fffe8) and `disableFiq = TRUE` to the `OSi_Do*` lock
  primitives.
- `libraries/os/src/os_mutex.c`: `OS_InitMutex` (clears the wait queue, owner
  and count) and the static `OSi_EnqueueTail` / `OSi_DequeueItem` helpers for
  the list of mutexes a thread holds.
- `libraries/os/src/os_reset.c`: `OSi_WaitVCount0` (hard list).
- `libraries/os/src/os_arena.c`: `OS_GetArenaHi`, `OS_GetArenaLo`,
  `OS_SetArenaHi`, `OS_SetArenaLo`.
- `libraries/os/src/os_emulator.c`: `OS_IsRunOnEmulator` (final-ROM branch).
- `libraries/os/src/os_cache.c`: `DC_InvalidateAll`.
- `libraries/os/src/os_protectionRegion.c`: `OS_SetProtectionRegion1` and
  `OS_SetProtectionRegion2`.

The matching bodies also agree with their neighbours: the `OS_SetThreadPriority`
body immediately before `func_020065f4` reads and writes the same +0x70 priority
field, and the exit path at `func_02006394` reads the +0xb4 destructor field that
`func_02006764` stores. The final-ROM `OS_GetConsoleType` next to
`func_02006880` writes `0x82000001`, exactly
`OS_CONSOLE_NITRO | OS_CONSOLE_DEV_CARD | OS_CONSOLE_SIZE_4MB`, which fixes the
`SDK_FINALROM` interpretation of the constant-zero emulator probe.

`OSLockWord` and the borrowed `Unk05c80_Thread` prefix view live in
`include/libs/NitroSDK/sdk_02005c80.h`; the same header adds the borrowed
`Unk05c80_ThreadState` view for data_02152260+0x20 and the `Unk05c80_Mutex`
prefix used by OS_InitMutex. The thread, mutex and lock words are owned by the
OS subsystem; these helpers only read or write the observed fields.

## Function entries

| Original symbol | SDK equivalent | Contract and behavior | Match |
| --- | --- | --- | --- |
| `func_02005d64` | `OS_ReadOwnerOfLockWord` | Returns the halfword owner tag at lock word +4. Callers own the lock storage. | 100% (8 bytes) |
| `func_02005e1c` | `OSi_GetUnusedThreadId` | Increments and returns the next thread id at data_02152260+0x20; `OS_CreateThread` (`func_0200621c`) stores the result at thread +0x6c. | 100% (24 bytes) |
| `func_02006530` | `OS_RescheduleThread` | Masks interrupts (`func_02007a58`), calls `OSi_RescheduleThread` (`func_0200600c`) and restores them (`func_02007a6c`). | 100% (28 bytes) |
| `func_020065f4` | `OS_GetThreadPriority` | Returns the 32-bit priority field at thread +0x70. | 100% (8 bytes) |
| `func_02006764` | `OS_SetThreadDestructor` | Stores the optional destructor callback at thread +0xb4; the callback later receives the thread argument. | 100% (8 bytes) |
| `func_02006880` | `OS_IsRunOnEmulator` | Final-ROM variant: returns FALSE without probing hardware. | 100% (8 bytes) |
| `func_02006888` | `OS_GetConsoleType` | Final-ROM variant: caches 0x82000001 (NITRO + DEV_CARD + SIZE_4MB) in data_0213ce58 and returns it. | 100% (24 bytes) |
| `func_02006a74` | `OS_InitMutex` | Clears the mutex wait queue (+0/+4), owner (+8) and recursion count (+0xc); `SND_Init` (`func_020095bc`) passes the sound mutex at data_02152628. | 100% (24 bytes) |
| `func_020066ec` | `OSi_IdleThreadProc` | Idle thread body: enables interrupts once (`func_02007a44`, OS_EnableInterrupts), then halts forever (`func_02007ea4`, OS_Halt). Never returns. | 100% (16 bytes) |
| `func_02006ec4` | `OS_GetArenaHi` | Returns `hi[id]` of the arena-info block at HW_ARENA_INFO_BUF 0x027ffda0 (+0x24 + 4*id). | 100% (20 bytes) |
| `func_02006ed8` | `OS_GetArenaLo` | Returns `lo[id]` of the same block (+0x00 + 4*id). | 100% (20 bytes) |
| `func_02007078` | `OS_SetArenaHi` | Stores the new high bound into `hi[id]`; the OS owns the block. | 100% (20 bytes) |
| `func_02005ccc` | `OSi_AllocateCartridgeBus` | Clears EXMEMCNT bit 7 so ARM9 owns the cartridge bus. | 100% (24 bytes) |
| `func_02005ce4` | `OSi_FreeCartridgeBus` | Sets EXMEMCNT bit 7 so the cartridge bus returns to ARM7. | 100% (24 bytes) |
| `func_02005d34` | `OSi_AllocateCardBus` | Clears EXMEMCNT bit 11 so ARM9 owns the DS card bus. | 100% (24 bytes) |
| `func_02005d4c` | `OSi_FreeCardBus` | Sets EXMEMCNT bit 11 so the card bus returns to ARM7. | 100% (24 bytes) |
| `func_02005cfc` | `OS_TryLockCard` | Tail-calls `OS_TryLockByWord` (`func_02005b80`) with lockId, HW_CARD_LOCK_BUF (0x027fffe0) and `OSi_AllocateCardBus` (`func_02005d34`). | 100% (28 bytes) |
| `func_02005d18` | `OS_UnlockCard` | Tail-calls `OS_UnlockByWord` (`func_02005c04`) with lockId, HW_CARD_LOCK_BUF and `OSi_FreeCardBus` (`func_02005d4c`). | 100% (28 bytes) |
| `func_0200708c` | `OS_SetArenaLo` | Stores the new low bound into `lo[id]` (0x027ffda0 + 4*id). | 100% (20 bytes) |
| `func_02005c80` | `OS_UnlockCartridge` | Tail-calls `OSi_DoUnlockByWord` (`func_02005b90`) with lockID, HW_CTRDG_LOCK_BUF (0x027fffe8), `OSi_FreeCartridgeBus` (`func_02005ce4`) and disableFiq = TRUE. | 100% (32 bytes) |
| `func_02005cac` | `OS_TryLockCartridge` | Tail-calls `OSi_DoTryLockByWord` (`func_02005c14`) with lockID, HW_CTRDG_LOCK_BUF, `OSi_AllocateCartridgeBus` (`func_02005ccc`) and disableFiq = TRUE. | 100% (32 bytes) |
| `func_02006318` | `OS_ExitThread` | Disables interrupts for good (`func_02007a58`) and passes the running thread (data_02152260+0x28) and a NULL argument to `OSi_ExitThread_ArgSpecified` (`func_02006338`). | 100% (32 bytes) |
| `func_020066a4` | `OSi_SleepAlarmCallback` | Takes the thread out of the alarm's slot, clears the slot and the thread's sleep alarm (+0xb0), then tail-calls `OS_WakeupThreadDirect` (`func_020064e0`). | 100% (32 bytes) |
| `func_02006ba8` | `OSi_EnqueueTail` | Appends a mutex to the thread's held-mutex list (head +0x88, tail +0x8c) through the mutex links at +0x10/+0x14. | 100% (36 bytes) |
| `func_02006bcc` | `OSi_DequeueItem` | Unlinks a mutex from the thread's held-mutex list and patches the head/tail at the ends. | 100% (36 bytes) |
| `func_02006cd0` | `IC_InvalidateRange` | Aligns the start down to a cache line, then writes CP15 c7,c5,1 per 0x20-byte line until the range end. | hard list |
| `func_02006cec` | `OSi_WaitVCount0` | With IME masked (it stores 0x04000000, bit 0 clear), spins until VCOUNT reads 0, then restores IME. | hard list |
| `func_020071d8` | `OS_GetDTCMAddress` | Reads CP15 c9,c1,0 (DTCM region) and masks it with a literal-pool base mask. | hard list |
| `func_0200720c` | CP15 c5 permission update | Reads CP15 c5,c0,2, clears the `mask` bits, ORs in `value` and writes it back (caller in `sdk_02010f98.c`). | hard list |
| `func_02007324` | (unnamed) | Saves r0/lr, calls `func_02007338` then `func_020073c8`, restores r0/lr and returns with `bx lr`. | hard list |
| `func_02006cb8` | `DC_WaitWriteBufferEmpty` | Zeroes r0 and writes CP15 c7,c10,4 (drain write buffer). | hard list |
| `func_02006cc4` | `IC_InvalidateAll` | Zeroes r0 and writes CP15 c7,c5,0 (invalidate instruction cache). | hard list |
| `func_020071ec` | `OS_EnableProtectionUnit` | Reads CP15 c1,c0,0, sets bit 0, writes it back. | hard list |
| `func_020071fc` | `OS_DisableProtectionUnit` | Reads CP15 c1,c0,0, clears bit 0, writes it back. | hard list |
| `func_02005ca0` | `OS_UnLockCartridge` | Tail thunk to `OS_UnlockCartridge` (the public source spells the deprecated symbol with a capital L). | hard list |
| `func_02006bf0` | `DC_InvalidateAll` | Zeroes r0, writes CP15 c7,c6,0 to invalidate the entire data cache, then returns. | hard list |
| `func_02006c5c` | `DC_InvalidateRange` | Aligns the start down to a cache line, then writes CP15 c7,c6,1 per 0x20-byte line until the range end. | hard list |
| `func_02006c78` | `DC_StoreRange` | Aligns the start down to a cache line, then writes CP15 c7,c10,1 per 0x20-byte line until the range end. | hard list |
| `func_02007220` | `OS_SetProtectionRegion1` | Writes the argument to CP15 c6,c1,0. | hard list |
| `func_02007228` | `OS_SetProtectionRegion2` | Writes the argument to CP15 c6,c2,0. | hard list |

## Validation

The card sets `tests_required = false`; the original object is the executable
reference. The match gate verifies the twenty-five compiled bodies, the checksum gate
verifies the linked image, and the anticheat and unit-test gates pass.

## Hard list

- `func_02006bf0` (`DC_InvalidateAll`): the target is `mov r0, #0 ; mcr p15, 0,
  r0, c7, c6, 0 ; bx lr`. The public source is an `asm void` body. mwccarm has
  no C-level CP15 write intrinsic, and inline assembly is forbidden, so no C
  body can emit the `mcr`.
- `func_02006c5c` (`DC_InvalidateRange`) and `func_02006c78` (`DC_StoreRange`):
  the public source writes `mcr p15, 0, r0, c7, c6, 1` or `c7, c10, 1` inside a
  line loop and is an `asm` body. The same missing CP15 write intrinsic rules
  out a C body; the loops and their two relocatable constants cannot be
  reproduced without inline assembly, so both stay linked from the delink.
- `func_02006cd0` (`IC_InvalidateRange`): same shape as `DC_InvalidateRange`
  but with `mcr p15, 0, r0, c7, c5, 1`; it is an `asm` body in the public
  source and cannot be written in C without inline assembly.
- `func_02006cec` (`OSi_WaitVCount0`): an `asm` body in the public source
  (os_reset.c) that keeps the register base in **ip**:
  `mov ip, #0x4000000 ; ldr r1, [ip, #0x208] ; str ip, [ip, #0x208] ;
  ldrh r0, [ip, #6] ; cmp ; bne ; str r1, [ip, #0x208] ; bx lr`. Tried:
  separate volatile IME/VCOUNT macros (52 bytes, two literal-pool words), a
  typed register-block pointer with `regs->ime = (u32)regs` (36 bytes: base in
  r0 plus an extra `mov r1, r0`), integer-base casts, `do`/`while`/`for`/`goto`
  loops, a `u16`/`u32` VCOUNT local, a pointer to the VCOUNT field, `register`
  locals and a literal 0x04000000 store. The best form gets within one
  instruction, but mwccarm never allocates `ip` for the base, so the function
  stays linked from the delink.
- `func_02007220` (`OS_SetProtectionRegion1`) and `func_02007228`
  (`OS_SetProtectionRegion2`): both are single `mcr p15, 0, r0, c6, cN, 0`
  bodies plus `bx lr` and are `asm void` in the public source. Same limitation
  as above.
- `func_02006cb8` (`DC_WaitWriteBufferEmpty`, `mcr p15, 0, r0, c7, c10, 4`),
  `func_02006cc4` (`IC_InvalidateAll`, `mcr p15, 0, r0, c7, c5, 0`),
  `func_020071ec` (`OS_EnableProtectionUnit`) and `func_020071fc`
  (`OS_DisableProtectionUnit`, both `mrc`/`orr|bic #1`/`mcr` on CP15 c1,c0,0):
  all are `asm` bodies in the public source and consist only of coprocessor
  transfers. mwccarm has no C-level CP15 intrinsic and inline assembly is
  forbidden, so none can be expressed in C. They stay linked from the delink.
- `func_020071d8` (`mrc p15, 0, r0, c9, c1, 0 ; ldr r1, [pc] ; and ; bx lr`)
  and `func_0200720c` (`mrc p15, 0, r2, c5, c0, 2 ; bic ; orr ; mcr ; bx lr`):
  both need CP15 transfers that mwccarm cannot emit from C without inline
  assembly, so they stay linked from the delink.
- `func_02007324`: the target is `stmfd sp!, {r0, lr} ; bl func_02007338 ;
  bl func_020073c8 ; ldmfd sp!, {r0, lr} ; bx lr`. For a pair of void calls
  mwccarm saves `{r3, lr}` and returns with `ldmfd sp!, {r3, pc}`; it never
  preserves the incoming r0 across the calls nor splits the return into
  `ldmfd` plus `bx lr`. This is a hand-written asm body with no C equivalent.
- `func_02005ca0` (`OS_UnLockCartridge`): the public source is a hand-written
  `asm s32` thunk that loads the target address into **r1** and branches through
  it (`ldr r1, [pc] ; bx r1`). A C tail call compiles to `ldr ip, [pc] ; bx ip`
  (`e59fc000` / `e12fff1c`) on this toolchain; the target uses
  `e59f1000` / `e12fff11`. No C construct changed the scratch register, and the
  original assembly cannot be reproduced without inline assembly. The function
  remains linked from the delink.
