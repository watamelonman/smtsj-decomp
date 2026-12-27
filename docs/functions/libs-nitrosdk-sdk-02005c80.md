# NitroSDK thread, emulator and spin-lock helpers (0x02005c80)

Thirty-five functions match at 100% in objdiff with mwccarm 2.0/sp1p5.
M2-T826 adds seven more (`OS_Init`, `OS_SleepThread`,
`OSi_RemoveSpecifiedLinkFromQueue`, `OSi_InsertThreadToList`,
`OSi_ExitThread_ArgSpecified`, `OSi_ExitThread_Destroy` and `OS_UnlockMutex`)
for forty-two in total. M2-T827 adds five more (`OS_WakeupThread`,
`OS_FreeToHeap`, `OS_InitArenaEx`, `OS_InitException` and
`OSi_InsertLinkToQueue`) for forty-seven in total; its three remaining targets
join the hard list. M2-T828 adds six more (`OS_SetThreadPriority`, `OS_Sleep`,
`OS_SendMessage`, `OS_ReceiveMessage`, `OS_JamMessage` and `OS_LockMutex`) for
fifty-three in total; its two remaining targets join the hard list. The unit
uses its original symbols and links from the delink until a human marks it
complete. M2-T829 adds seven more (`OSi_RescheduleThread`, `OS_InitThread`,
`OS_CreateThread`, `OS_InitArena`, `OS_GetInitArenaHi`, `OS_GetInitArenaLo`
and `DLInsert`) for sixty in total.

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
- `libraries/os/src/os_thread.c` also supplies `OSi_RemoveSpecifiedLinkFromQueue`
  (the queue search that unlinks one thread), `OSi_InsertThreadToList` (the
  priority-ordered scheduler-list insertion), `OS_SleepThread` (the
  `SDK_THREAD_INFINITY` branch that links the running thread into the wait
  queue) and `OSi_ExitThread_Destroy` (mutex release, queue and list removal,
  join wake-up and reschedule).
- `libraries/os/src/os_mutex.c`: `OS_UnlockMutex` (release one recursion level
  of the running thread's mutex) plus `OS_InitMutex` and the static
  `OSi_EnqueueTail` / `OSi_DequeueItem` helpers for the list of mutexes a
  thread holds.
- `libraries/os/src/os_init.c`: `OS_Init`, whose ARM9 branch calls
  `OS_InitArena`, `PXI_Init`, `OS_InitLock`, `OS_InitArenaEx`,
  `OS_InitIrqTable`, `OS_SetIrqStackChecker`, `OS_InitException`, `MI_Init`,
  `OS_InitVAlarm`, `OSi_InitVramExclusive`, `OS_InitThread`, `OS_InitReset`,
  `CTRDG_Init`, `CARD_Init`, `PM_Init` and `OSi_WaitVCount0` in that order.
  The delinked call targets are func_02006d54, func_0200a324, func_02005a68,
  func_02006e58, func_020057c0, func_02005a34, func_02007230, func_02009230,
  func_020079fc, func_02007d08, func_020060d4, func_02007af0, func_020112b0,
  func_02010260, func_0200db08 and func_02006cec.
- `libraries/os/src/os_spinLock.c` also has `OS_UnlockCartridge` and
  `OS_TryLockCartridge`, which pass the cartridge lock word at
  HW_CTRDG_LOCK_BUF (0x027fffe8) and `disableFiq = TRUE` to the `OSi_Do*` lock
  primitives.
- `libraries/os/src/os_mutex.c`: `OS_InitMutex` (clears the wait queue, owner
  and count) and the static `OSi_EnqueueTail` / `OSi_DequeueItem` helpers for
  the list of mutexes a thread holds.
- `libraries/os/src/os_thread.c`: `OSi_RemoveLinkFromQueue`,
  `OSi_RemoveMutexLinkFromQueue`, `OS_WakeupThreadDirect`, `OS_SelectThread`
  and `OS_SetSwitchThreadCallback`. The observed thread offsets follow the
  public `OSThread` layout: state +0x64, next +0x68, id +0x6c, priority +0x70,
  queue +0x78, link prev/next +0x7c/+0x80. The thread-info block supplies the
  list at +0x2c, the switch callback at +0x30 and the next id at +0x20.
- `libraries/os/src/os_alloc.c`: the static `DLExtract` helper, which unlinks a
  heap `Cell` (prev +0, next +4) from its doubly linked list.
- `libraries/os/src/os_cache.c`: `DC_StoreAll` and `DC_FlushRange` (hard list;
  both are `asm` bodies with CP15 cache maintenance).
- `libraries/os/src/os_reset.c`: `OSi_WaitVCount0` (hard list).
- `libraries/os/src/os_arena.c`: `OS_GetArenaHi`, `OS_GetArenaLo`,
  `OS_SetArenaHi`, `OS_SetArenaLo`.
- `libraries/os/src/os_emulator.c`: `OS_IsRunOnEmulator` (final-ROM branch).
- `libraries/os/src/os_cache.c`: `DC_InvalidateAll`.
- `libraries/os/src/os_protectionRegion.c`: `OS_SetProtectionRegion1` and
  `OS_SetProtectionRegion2`.
- `libraries/os/src/os_thread.c`: `OS_SetThreadPriority` (refuses
  `OSi_IdleThread` at data_02152294) and `OS_Sleep` (stack alarm armed through
  `OS_CreateAlarm`/`OS_SetAlarm` with `OS_MilliSecondsToTicks`).
- `libraries/os/src/os_message.c`: `OS_SendMessage`, `OS_ReceiveMessage` and
  `OS_JamMessage`. The observed message-queue offsets are send wait +0, receive
  wait +8, array +0x10, count +0x14, first index +0x18 and used count +0x1c.
- `libraries/os/src/os_mutex.c`: `OS_LockMutex` (volatile owner load, waiting
  mutex at thread +0x84).
- `libraries/os/src/os_exception.c`: `OSi_ExceptionHandler` and
  `OSi_SetExContext` (hard list; both are `asm` bodies).

The M2-T829 bodies follow `libraries/os/src/os_thread.c`
(`OSi_RescheduleThread`, `OS_InitThread`, `OS_CreateThread`),
`libraries/os/src/os_arena.c` (`OS_InitArena`, `OS_GetInitArenaHi`,
`OS_GetInitArenaLo`) and `libraries/os/src/os_alloc.c` (`DLInsert`). Their
definitions sit at the end of the unit, with `OS_InitArena` after the two bound
getters it calls (See DEC-005).

The matching bodies also agree with their neighbours: the `OS_SetThreadPriority`
body immediately before `func_020065f4` reads and writes the same +0x70 priority
field, and the exit path at `func_02006394` reads the +0xb4 destructor field that
`func_02006764` stores. The final-ROM `OS_GetConsoleType` next to
`func_02006880` writes `0x82000001`, exactly
`OS_CONSOLE_NITRO | OS_CONSOLE_DEV_CARD | OS_CONSOLE_SIZE_4MB`, which fixes the
`SDK_FINALROM` interpretation of the constant-zero emulator probe.

`OSLockWord` and the borrowed `Unk05c80_Thread` prefix view live in
`include/libs/NitroSDK/sdk_02005c80.h`; the same header adds the borrowed
`Unk05c80_ThreadState` view for data_02152260 (next id, current thread, list
and switch callback), the `Unk05c80_Mutex` prefix, the thread/mutex queue heads
and tails, and the `Unk05c80_Cell` heap link prefix. The thread, mutex, queue,
heap-cell and lock storage are owned by the OS subsystem; these helpers only
read or write the observed fields.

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
| `func_02005eac` | `OSi_RemoveLinkFromQueue` | Pops the head thread of a queue (head +0, tail +4); clears the tail and the thread's queue pointer (+0x78) when empty, else fixes next->link.prev (+0x7c). | 100% (52 bytes) |
| `func_02005f34` | `OSi_RemoveMutexLinkFromQueue` | Pops the head mutex of a mutex queue (head +0, tail +4); clears the tail when empty, else fixes next->prev (+0x14) through the mutex link next (+0x10). | 100% (48 bytes) |
| `func_020064e0` | `OS_WakeupThreadDirect` | Disables interrupts, sets thread state (+0x64) to READY, reschedules (`func_0200600c`) and restores the interrupt mode. | 100% (40 bytes) |
| `func_02006508` | `OS_SelectThread` | Walks the thread list (+0x2c) through thread->next (+0x68), returning the first thread whose state (+0x64) is READY. | 100% (40 bytes) |
| `func_020066c4` | `OS_SetSwitchThreadCallback` | Swaps the switch callback at data_02152260+0x30 with interrupts disabled and returns the previous callback. | 100% (40 bytes) |
| `func_020070a0` | `DLExtract` | Unlinks a heap cell (prev +0, next +4); returns cell->next when it was the head, otherwise the incoming list pointer. | 100% (40 bytes) |
| `func_02005ee0` | `OSi_RemoveSpecifiedLinkFromQueue` | Searches a caller-owned queue for `thread`, fixes head (+0), tail (+4) and the neighbours' +0x7c/+0x80 links, and returns the removed thread (NULL if absent). Caller in `OSi_ExitThread_Destroy`. | 100% (84 bytes) |
| `func_02005f64` | `OSi_InsertThreadToList` | Inserts a thread into the priority-ordered scheduler list at data_02152260+0x2c before the first entry of equal or higher priority; new threads precede existing equal-priority threads. | 100% (96 bytes) |
| `func_02006338` | `OSi_ExitThread_ArgSpecified` | With the destructor stack (data_02152260+0x1c) set, reinitializes the context to resume at `OSi_ExitThread` on that stack with `arg` in r0, ORs HW_PSR_IRQ_DISABLE, marks the thread READY and loads the context; otherwise calls `OSi_ExitThread(arg)`. | 100% (92 bytes) |
| `func_020063cc` | `OSi_ExitThread_Destroy` | Disables the scheduler, unlocks all held mutexes, unlinks the running thread from its wait queue and the scheduler list, marks it TERMINATED, wakes its join queue, re-enables the scheduler, reschedules and terminates. | 100% (92 bytes) |
| `func_02006428` | `OS_SleepThread` | `SDK_THREAD_INFINITY` branch: links the running thread into `queue` when non-NULL (setting thread->queue at +0x78), marks it WAITING, reschedules and restores the interrupt mode. | 100% (80 bytes) |
| `func_020067f0` | `OS_SaveContext` | Saves the banked SVC stack pointer and live registers. The literal at +0x48 relocates to `func_0200d084` (CP_SaveContext). | hard list (76 bytes) |
| `func_02006b10` | `OS_UnlockMutex` | Releases one recursion level when the running thread owns the mutex; at count zero it unlinks the mutex from the held list, clears the owner and wakes the wait queue. Reads the running thread through the data_02152284 base (offset 4). | 100% (92 bytes) |
| `func_02006d0c` | `OS_Init` | ARM9 initialization order: arena, PXI, locks, arena extension, IRQ table/stack checker, exceptions, MI, VAlarm, VRAM exclusivity, thread system, reset, cartridge, card, PM, then waits for VCOUNT 0. | 100% (72 bytes) |
| `func_02006c94` | `DC_FlushRange` | `asm` body: drains the write buffer and writes CP15 c7,c14,1 per 0x20-byte cache line over the range. | hard list |
| `func_02006bfc` | `DC_StoreAll` | `asm` body: writes CP15 c7,c10,2 over every cache line for the four 0x40000000 regions. | hard list |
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
| `func_02005d6c` | `OS_GetLockID` | Scans the two lock-id bitmap words at 0x027fffb0/0x027fffb4 (CLZ), claims the first free bit (ids 0x40..0x7f) and returns it, or 0xfffffffd when both words are full. | hard list (104 bytes) |
| `func_02006478` | `OS_WakeupThread` | With interrupts disabled, drains a caller-owned thread queue via `func_02005eac`, marks each thread READY, clears its queue pointer and links, empties the queue and reschedules. | 100% (104 bytes) |
| `func_02007170` | `OS_FreeToHeap` | With interrupts disabled, selects the arena heap (heap < 0 uses the current heap), unlinks the cell at ptr-0x20 from the allocated list (`func_020070a0`) and inserts it into the free list (`func_020070c8`). | 100% (104 bytes) |
| `func_02006e58` | `OS_InitArenaEx` | Initializes the MAINEX arena hi/lo through `func_02006eec`/`func_02006fd0` and, when MAINEX is disabled or the console is 4MB, programs protection regions 1 and 2. | 100% (108 bytes) |
| `func_02007230` | `OS_InitException` | Saves a debugger hook from 0x027ffd9c when it points into main RAM; otherwise clears it and installs `func_020072a0` in the debugger and exception vectors, then clears the user exception handler. | 100% (112 bytes) |
| `func_02005e34` | `OSi_InsertLinkToQueue` | Inserts a thread into a caller-owned queue by descending priority (equal priority stays ahead), ignoring a thread already present, and updates both neighbours' links. | 100% (120 bytes) |
| `func_020073c8` | `OSi_DisplayExContext` final-ROM body | Calls the installed user exception handler with the saved exception context after switching to system mode and enabling the protection unit, then restores the original state. | hard list (124 bytes) |
| `func_0200654c` | `OS_SetThreadPriority` | Unlinks a scheduler-list thread, stores the new +0x70 priority, reinserts and reschedules. Returns FALSE when the thread is missing or is `OSi_IdleThread` (data_02152294). | 100% (168 bytes) |
| `func_020065fc` | `OS_Sleep` | Creates a 44-byte stack alarm, arms it for `msec` ms via `OS_MilliSecondsToTicks` and `OSi_SleepAlarmCallback`, then sleeps until the callback clears the volatile current-thread slot. | 100% (168 bytes) |
| `func_020068a0` | `OS_SendMessage` | Enqueues at (firstIndex+usedCount)%msgCount, blocking on queueSend when flags bit 0 is set and the queue is full, then wakes queueReceive. | 100% (148 bytes) |
| `func_02006934` | `OS_ReceiveMessage` | Dequeues the head message, blocking on queueReceive when flags bit 0 is set and the queue is empty, then wakes queueSend. | 100% (164 bytes) |
| `func_020069d8` | `OS_JamMessage` | Inserts at the new head (firstIndex+msgCount-1)%msgCount, blocking on queueSend when flags bit 0 is set and the queue is full, then wakes queueReceive. | 100% (156 bytes) |
| `func_02006a8c` | `OS_LockMutex` | Takes an unowned mutex, increments the recursion count when the running thread already owns it, or sleeps on the wait queue (recording the mutex at thread +0x84) until it is released. | 100% (132 bytes) |
| `func_020072a0` | `OSi_ExceptionHandler` | `asm` body: optional debugger `bx ip`, `stmdb ip!` of the live frame, CPSR mode test, then `OSi_GetAndDisplayContext`. | hard list (132 bytes) |
| `func_02007338` | `OSi_SetExContext` | `asm` body: copies the exception dump through incoming `ip` into `OSi_ExContext` (data_02152534) and switches CPSR to save sp/lr/SPSR. | hard list (144 bytes) |
| `func_0200676c` | `OS_InitContext` | Initializes a thread context for newpc/newsp: pc_plus4, SVC stack pointer, aligned sp (SVC stack helper), ARM/Thumb CPSR mode bits, and zeroed r0..r12/lr. | hard list (132 bytes) |
| `func_0200600c` | `OSi_RescheduleThread` | Does nothing while the scheduler is disabled. In IRQ context it sets the deferred-switch flag; otherwise it saves the current context, runs the system and user switch callbacks and loads the next READY thread. | 100% (200 bytes) |
| `func_020060d4` | `OS_InitThread` | One-time setup of the launcher thread (priority 16, DTCM system stack), the idle thread at data_02152294 (below priority 31) and the shared thread-info pointer at 0x027fffa0. | 100% (328 bytes) |
| `func_0200621c` | `OS_CreateThread` | Initializes a caller-owned thread for `func(arg)` on the stack `[stack - stackSize, stack)` with check words and `OS_ExitThread` as return address, and inserts it as WAITING at `prio`. | 100% (252 bytes) |
| `func_02006d54` | `OS_InitArena` | One-time setup of the MAIN, ITCM, DTCM, SHARED and WRAM arena bounds; MAINEX is cleared. | 100% (260 bytes) |
| `func_02006eec` | `OS_GetInitArenaHi` | Returns the default high bound of arena `id`, 0 for an unknown id or for MAINEX when disabled or on a 4MB console. | 100% (228 bytes) |
| `func_02006fd0` | `OS_GetInitArenaLo` | Returns the default low bound of arena `id`, with the same zero cases as `OS_GetInitArenaHi`. | 100% (168 bytes) |
| `func_020070c8` | `DLInsert` | Inserts a heap cell into the address-ordered free list, merges it with adjacent neighbours by size (+8) and returns the list head. | 100% (168 bytes) |

## M2-T824 attempt 2: the two CP15 bodies

The two remaining M2-T824 targets, `func_02006c94` (`DC_FlushRange`) and
`func_02006bfc` (`DC_StoreAll`), are still required by the card's acceptance
list but cannot be defined in C under the card's own rules:

- `func_02006c94` at 0x02006c94 is 36 bytes: `mov ip, #0` (`e3a0c000`),
  `add r1, r1, r0`, `bic r0, r0, #31`, then a loop of `mcr p15, 0, ip, c7,
  c10, 4` (`ee07cf9a`), `mcr p15, 0, r0, c7, c14, 1` (`ee070f3e`), `add r0,
  r0, #32`, `cmp`, `blt`, and `bx lr`.
- `func_02006bfc` at 0x02006bfc is 44 bytes: two nested loops whose only
  meaningful operation is `mcr p15, 0, r2, c7, c10, 2` (`ee072f5a`), with the
  outer address accumulator stepping by 0x40000000 and the inner by 32.

The public NitroSDK revision pinned by pret/pokeplatinum spells both as
`asm void` bodies in `libraries/os/src/os_cache.c`, and the delinked object
contains the same instructions. mwccarm 2.0/sp1p5 has no C-level CP15
intrinsic: a probe of `__mcr(15, 0, r2, 7, 10, 2)` compiles to an external call
to `__mcr`, not to an `mcr` instruction (the same probe result is recorded for
`func_02007ea4` in `docs/functions/libs-nitrosdk-sdk-02007444.md`). Inline
assembly and `asm` function bodies are rejected by the anticheat gate, so a C
definition can only produce a call sequence and objdiff would report it below
100%. There is therefore no compliant matching C implementation; the two
functions remain supplied by the delinked object and are declared with their
observed typed parameters in `include/libs/NitroSDK/sdk_02005c80.h`.

With `-proc arm946e -lang c99`, mwccarm 2.0/sp1p5 reports false for
`__has_intrinsic` on `__mcr`, `__MCR`, `_mcr`, `__arm_mcr` and
`__builtin_arm_mcr`. The same check returns true for the positive control
`__builtin_constant_p`.

In `build/report.json`, the six other M2-T824 functions have
`fuzzy_match_percent` equal to 100. Neither cache function has a match
score. The match gate checks only compiled definitions, and the checksum
uses the delinked unit. Passing both gates leaves the eight-function
requirement unmet unless the task owner approves the hard-list exception.

## M2-T825

The following entries use the same NitroSDK revision under `libraries/os/src`.

- `func_02005fc4` matches `os_thread.c` OSi_RemoveThreadFromList. The caller
  guarantees membership. Removal updates the preceding link or the list head.
- `func_02006394` matches OSi_ExitThread in the same file. It clears the
  current thread's destructor before calling it and disables interrupts again
  after the callback, then enters the destruction routine.
- `func_02006730` matches OS_EnableScheduler. It returns the prior depth
  and avoids decrementing zero with interrupts masked.
- `func_02006b6c` matches `os_mutex.c` OSi_UnlockAllMutex. For each held
  mutex it clears recursion and ownership before waking the embedded queue.

## M2-T826

The seven new bodies use the same revision and were matched directly from the
public functions:

- `func_02006d0c` is `os_init.c` OS_Init. The sixteen calls are the ARM9
  initialization sequence; each target was identified by the subsystem it
  initializes (for example func_02005a68 is OS_InitLock and func_02009230 is
  MI_Init) and by the surrounding TUs they live in.
- `func_02006428` is `os_thread.c` OS_SleepThread. The `SDK_THREAD_INFINITY`
  branch is visible in the `thread->queue = queue` store at +0x78 and the call
  to `OSi_InsertLinkToQueue` (func_02005e34), which only that branch makes.
- `func_02005ee0` is `OSi_RemoveSpecifiedLinkFromQueue`. The loop returns the
  matching thread and fixes both ends of the caller-owned queue.
- `func_02005f64` is `OSi_InsertThreadToList`. It reads the scheduler list at
  data_02152260+0x2c and compares the +0x70 priority. The strict less-than scan
  stops at the first equal-or-higher priority thread, so new threads precede
  existing equal-priority threads.
- `func_02006338` is `OSi_ExitThread_ArgSpecified`. The +0x1c destructor-stack
  read selects the context-resume branch over the direct `OSi_ExitThread` call.
- `Unk05c80_Context` in the header models the complete 0x64-byte storage that
  OS_SaveContext/OS_LoadContext require: the 0x48-byte core register frame plus
  the 0x1c bytes of opaque coprocessor state starting at +0x48 (written by
  CP_SaveContext and restored by OS_LoadContext). Thread state follows at
  +0x64.
- `func_020063cc` is `OSi_ExitThread_Destroy`, confirmed by the sequence
  `OS_DisableScheduler` → `OSi_UnlockAllMutex` → queue/list removal →
  TERMINATED → join wake-up → `OS_EnableScheduler` → `OS_RescheduleThread` →
  `OS_Terminate`.
- `func_02006b10` is `os_mutex.c` OS_UnlockMutex. The original loads the running
  thread with the literal `0x02152284` plus offset 4, so the header exposes the
  `Unk05c80_ThreadInfoCore` view at that base; the same slot is
  data_02152260+0x28.

## M2-T827

The five new matching bodies use the same NitroSDK revision under
`libraries/os/src`:

- `func_02006478` is `os_thread.c` OS_WakeupThread (`SDK_THREAD_INFINITY`
  branch). The loop pops through `OSi_RemoveLinkFromQueue` (`func_02005eac`),
  marks each thread READY, clears +0x78/+0x7c/+0x80, empties the queue and
  calls OSi_RescheduleThread.
- `func_02005e34` is `os_thread.c` OSi_InsertLinkToQueue. The priority scan
  returns early when it finds the thread itself; the tail and front insertion
  paths match the public source exactly.
- `func_02007170` is `os_alloc.c` OS_FreeToHeap. The header exposes borrowed
  `Unk05c80_HeapInfo` / `Unk05c80_HeapDesc` views over data_021524e4 and the
  heap descriptor array; the cell header size is 0x20 from HEADERSIZE.
- `func_02006e58` is `os_arena.c` OS_InitArenaEx. It reads
  `data_021524dc.mainExArenaEnabled` at +4 and calls OS_GetConsoleType; the
  protection-region arguments are the public 0x0200002b / 0x023e0021 values.
  The arena state view is in the header.
- `func_02007230` is `os_exception.c` OS_InitException. The debugger-vector
  store at 0x027e3fdc compiles to base 0x027e3000 plus displacement 0xfdc when
  written through a local volatile word pointer indexed by 0x3f7; the header
  documents the borrowed `Unk05c80_ExceptionState` view at data_02152508.

The three remaining targets are on the M2-T827 hard list below (See DEC-556).

## M2-T828

The six new matching bodies use the same NitroSDK revision under
`libraries/os/src`:

- `func_0200654c` is `os_thread.c` OS_SetThreadPriority. The scheduler list is
  loaded from data_02152260+0x2c before interrupts are masked; the idle-thread
  comparison uses the BSS object at data_02152294.
- `func_020065fc` is `os_thread.c` OS_Sleep. The 64-bit tick is
  `(OS_SYSTEM_CLOCK/1000)*(u64)msec/64` with OS_SYSTEM_CLOCK 33514000; the
  current thread is `*data_02152260.currentSlot`, stored in a volatile slot the
  alarm callback (func_020066a4) clears. OS_CreateAlarm is func_020076cc and
  OS_SetAlarm is func_02007808.
- `func_020068a0` / `func_02006934` / `func_020069d8` are `os_message.c`
  OS_SendMessage, OS_ReceiveMessage and OS_JamMessage. Signed `%` lowers to
  `_s32_div_f`; queueSend is at +0 and queueReceive at +8.
- `func_02006a8c` is `os_mutex.c` OS_LockMutex. The original loads the running
  thread through data_02152284+4 (same base as OS_UnlockMutex) and records the
  waited-on mutex at thread +0x84. The owner load uses a volatile mutex view as
  in the public source.

The two remaining targets are on the M2-T828 hard list below (See DEC-557).

## Validation

The card sets `tests_required = false`; the original object is the executable
reference. The match gate verifies the fifty-three compiled bodies, the
checksum gate verifies the linked image, and the anticheat and unit-test gates
pass.

## Hard list

### C matching work for M2-T825

- `func_020066fc` is OS_DisableScheduler in `os_thread.c`. The target
  loads the depth at +4 into r3 and only copies it to r4 with `movlo r4,r3`.
  At UINT32_MAX the return comes from incoming r4. The SDK's uninitialized
  local matched but reading it on saturation is undefined in C. Initializing
  from the field and storing count + 1 below saturation scored 91.07692%
  (unconditional load into r4). Initializing to UINT32_MAX before the guarded
  postincrement scored 97.30769% (unconditional `mvn r4,#0`). Neither
  preserves incoming r4, so the original stays linked.
- `func_02005dd4` is OS_ReleaseLockID in `os_spinLock.c`. The SDK's
  SP1P3 workaround uses three branch pairs (`bpl/b`, `bpl/b`, `bmi/b`)
  after one `cmp r0,#0x60`. It selects 0x027fffb0 or the next word and
  subtracts 0x40 or 0x60 from the ID. The tail is `lsr r1,r1,r0`,
  `ldr r2,[r3]`, `orr r2,r2,r1`, `str r2,[r3]`. It sets a free bit,
  most significant first, without interrupt calls. All trials used a
  volatile word pointer and preserved that operation.

  | ID | C variant | objdiff |
  | --- | --- | ---: |
  | u16 | if/else adjusting pointer and ID, high bit shifted right | 21.38889% |
  | s32 | same, avoiding halfword narrowing | 53.27778% |
  | u16 | index (id - 64) >> 5, 1U << (31 - (id & 31)) | 2.3333333% |
  | u16 | same index, 1U << (31 - id % 32) | 0% (score omitted) |
  | u16 | precompute high bit shifted by id & 31, then select word | 44.666668% |
  | s32 | three independent guards with signed bit index | 57.444443% |
  | u16 | three independent guards with u32 bit index | 57.444443% |

  The last trial emitted `cmp/addhs`, `cmp/subhs`, `cmp/ldr/sublo`
  and `orr r0,r1,r0,lsr r3`. MWCC repeated the comparison, predicated
  the arithmetic and folded the shift into OR. Rebuild the checked local
  scratch with `python3 tools/decompme.py --dry-run scratch func_02005dd4 --check --write build/scratch825`.
  Public upload requires maintainer opt-in.

### M2-T827 hard list

- `func_02005d6c` is `os_spinLock.c` OS_GetLockID. The target is the public
  `asm s32` body: `clz` twice on the bitmap words at 0x027fffb0/0x027fffb4,
  SP1P3 `bne/b` around `mov r0, #0x40` and `beq/b` around `bx lr`, then
  `add r0, r0, r2` / `lsr r1, #0x80000000, r2` / `bic` to claim the bit.
  Size is 104 bytes, which is exactly the non-workaround ARM9 sequence plus
  those two branch pairs. mwccarm 2.0/sp1p5 has no CLZ intrinsic:
  `__has_intrinsic` is false for `__builtin_clz`, `__builtin___count_leading_zero32`,
  `__clz`, `__CLZ`, `__cntlzw` and `__cntlz` (true for the control
  `__builtin_constant_p`). `__builtin_clz` and `__clz` compile to `bl`/`bx`
  external calls. A software leading-zero loop compiled to 168 bytes of
  `tst`/`lsr` and never emitted `clz`. See DEC-556.
- `func_0200676c` is `os_context.c` OS_InitContext, an `asm void` body. The
  target is 132 bytes: `add`/`str` pc_plus4 and spSvc, `sub #0x40`, then
  SP1P3 `bne/b` around `sub #4`, `ands r1, r1, #1`, `bne/b`/`mov #0x3f` and
  `beq/b`/`mov #0x1f`, then 14 zero stores. Unrolled C matching those
  operations compiled to 112 bytes of predicated `subne`/`movne`/`moveq`
  and `tst` rather than `ands`; a tighter form was 108 bytes and scored
  71.030304%. The compiler never emits the `bne; b` workaround pairs, so
  this stays linked from the delink. See DEC-556.
- `func_020073c8` is the final-ROM body of `os_exception.c`
  OSi_DisplayExContext (the debug-print block is compiled out, leaving the
  `OSi_UserExceptionHandler` inline-asm block). The target is 124 bytes:
  `push {r3, lr}`, load user handler at data_02152508+8, `popeq {r3, pc}`
  when NULL, then `mrs r2, cpsr`, switch to system mode 0x9f (`msr cpsr_fsxc`),
  swap stacks, `bl OS_EnableProtectionUnit` (`func_020071ec`), `bx` the
  handler with lr = 0x02007418, then `bl OS_DisableProtectionUnit`
  (`func_020071fc`) and restore CPSR/stack. mwccarm exposes no CPSR
  intrinsic (probes of `__mrs`/`__get_CPSR` lower to external calls), and
  inline assembly is forbidden, so it stays linked from the delink. See
  DEC-556.

### M2-T828 hard list

- `func_020072a0` is `os_exception.c` OSi_ExceptionHandler, an `asm void` body.
  The target is 132 bytes: load `OSi_DebuggerHandler` (data_02152508) into **ip**,
  SP1P3 `bne/b` around `mov lr, pc` and `bx ip`, `ldr ip, =HW_ITCM_END`
  (0x02000000), `stmdb ip!, {r0-r3, sp, lr}`, `and r0, sp, #1`, `mrs`/`and`/`teq`
  for abort (0x17) and undefined (0x1b) modes, `bl OSi_GetAndDisplayContext`
  (func_02007324), then an infinite `beq`/`nop; b` spin if a debugger hook is
  installed. mwccarm never emits the workaround pairs, has no CPSR intrinsic,
  and a C function cannot `stmdb` through **ip** or `bx` an optional hook.
  Inline assembly is forbidden, so this stays linked from the delink. See
  DEC-557.
- `func_02007338` is `os_exception.c` OSi_SetExContext, an `asm void` body. The
  target is 144 bytes: `ldr r1, =OSi_ExContext` (data_02152534), `mrs` CPSR into
  debug[1] at +0x74, store the incoming exinfo at +0x6c, copy r0..r3 from the
  **ip** dump, `stmia` r4..r11, then `mrs`/`msr` to the exception CPSR to save
  sp/lr and SPSR. The dump pointer arrives in **ip**, which is not a C argument.
  mwccarm has no CPSR/SPSR intrinsic, and inline assembly is forbidden, so this
  stays linked from the delink. See DEC-557.

### Assembly-only routines

- `func_0200683c` is OS_LoadContext from `os_context.c`. After restoring
  coprocessor state from +0x48 it writes CPSR and SPSR, loads banked registers
  and returns with `subs pc, lr, #4`. An ordinary C return cannot restore
  the processor mode and register bank.
- `func_020067f0` is OS_SaveContext from the same file, the only M2-T826 target
  left on the hard list. The [SDK definition](https://github.com/ntrtwl/NitroSDK/blob/eaae40f/libraries/os/src/os_context.c)
  uses `asm BOOL`. The target saves one in the r0 slot for resumption and
  returns zero directly. Objdiff reports 0% for this missing C definition
  even when the match gate passes for all defined functions. The target
  is instruction-for-instruction that body: save `{r0, lr}`, call
  `CP_SaveContext` with context+0x48, `mrs r2, CPSR`, `str r2, [r1], #4`,
  switch to SVC mode (`mov r0, #211 ; msr CPSR_c, r0`), store the banked sp at
  context+0x44, restore CPSR, then `mov r0, #1 ; stm r1, {r0-r14}` and store
  `pc+8` at context+0x40. A C body cannot read CPSR, switch the register bank
  or store the live r0..r14 frame, and mwccarm exposes no CPSR intrinsic (the
  same limitation already recorded for OS_LoadContext above). Probes of
  `__get_CPSR()`, `__mrs(0)` and `__mcr` lowered to external helper calls rather
  than `mrs`/`msr`/`mcr` instructions, so no C spelling can produce the required
  sequence; it therefore stays supplied by the delinked object.
- `func_02006c28` is DC_FlushAll from `os_cache.c`. The four-way loop
  drains the write buffer and cleans and invalidates each indexed cache line.
  Both CP15 transfers require assembly on this compiler (see DEC-547).

- `func_02006bf0` (`DC_InvalidateAll`): the target is `mov r0, #0 ; mcr p15, 0,
  r0, c7, c6, 0 ; bx lr`. The public source is an `asm void` body. mwccarm has
  no C-level CP15 write intrinsic, and inline assembly is forbidden, so no C
  body can emit the `mcr`.
- `func_02006c94` (`DC_FlushRange`): the target is the public `asm void` body
  `mov ip, #0 ; add r1, r1, r0 ; bic r0, r0, #31 ; @1 mcr c7,c10,4 ;
  mcr c7,c14,1 ; add r0,#32 ; cmp ; blt @1 ; bx lr`. Both cache operations are
  CP15 transfers with no C intrinsic, so this stays linked from the delink.
- `func_02006bfc` (`DC_StoreAll`): the target is the public `asm void` body
  that loops `mcr c7,c10,2` over every 0x20-byte cache line for the four
  0x40000000 regions. It contains only a CP15 transfer and cannot be written
  in C without inline assembly, so it stays linked from the delink.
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
