# libs/NitroSDK/sdk_020090c4 — M2-T753, M2-T754, M2-T755, M2-T756, M2-T757, M2-T758, M2-T759

Public-source lookup: the sound-command helpers in this range line up with the NitroSDK
`SND_` driver interface already reconstructed in `libs/unknown/lib_02029de4.c` (the
sound-player unit documents `func_020092d0` as `SND_SetPlayerVolume` and
`func_020092e8` as `SND_SetPlayerChannelPriority`). The remaining small helpers were
matched from the original instruction streams; their delink names are retained because
`config/arm9/symbols.txt` is human-owned.

The shared object at `data_02152628` is passed only by address to `func_02006a8c` /
`func_02006b10`, which maintain its +8/+0xc list fields, so it is declared as an opaque
borrowed type. `Unk020090c4_Counted` exposes only the word at +0x38 that the original
getter loads. The command-state block at `data_02152640` holds the free-list head at +0
(counted by `func_02009b64`), the finished tag at +4, the reserve-list head at +8 (counted
by `func_02009ba0`), the free-list end at +0x10 and the current tag at +0x20; `func_02009ca4`
links through +0 and clears +0x10. `data_02154180` is the shared sound-work pointer whose
+0 finished command tag and +4 player status are invalidated before each read.

`func_02009578(command, arg0, arg1, arg2, arg3)` is the shared five-word command push used by
these wrappers (`func_02009550` also forwards to it with command 6). The M2-T754 wrappers below
each pass a fixed command id and zero for the unused trailing words; the command meanings are
not named because no string or caller in this repo fixes them.

| Function | Evidence and contract | Result |
| --- | --- | --- |
| `func_02009230` | Calls `func_02007eb0(3)` (that helper stores its byte argument at `0x04000247`), then `func_020081e0(0)` (whose body touches the DMA channel registers at `0x040000b0 + channel*12`). The original performs exactly these two calls in this order. | 100% |
| `func_02009248` | `func_02009578(1, playerNo, 0, 0, 0)`. The caller in `lib_02029de4.c` passes a player's `playerNo`. | 100% |
| `func_02009290` | `func_02009578(3, playerNo, 0, 0, 0)`. The caller in `lib_02029de4.c` passes a player's `playerNo`. | 100% |
| `func_020092b0` | `func_02009578(4, arg0, arg1, 0, 0)`. | 100% |
| `func_020092d0` | `SND_SetPlayerVolume`: forwards `playerNo` and `volume` to `func_02009550` with request type 6 and mode 2. Evidence: the sound-player caller passes a decibel volume (including `-723`, `SND_DECIBEL_SILENT`) and the ROM moves the second argument into r2 before loading the two constants. | 100% |
| `func_020092e8` | `SND_SetPlayerChannelPriority`: forwards `playerNo` and `priority` to `func_02009550` with request type 4 and mode 1. Evidence: `func_0202a1b0` in `lib_02029de4.c` passes the handle's player number and priority unchanged. | 100% |
| `func_020093f4` | `func_02009578(26, arg0, arg1, 0, 0)`. | 100% |
| `func_02009414` | `func_02009578(27, arg0, arg1, 0, 0)`. | 100% |
| `func_0200945c` | `func_02009578(21, arg0, arg1, 0, 0)`. | 100% |
| `func_020094c8` | `func_02009578(30, arg0, arg1, 0, 0)`. | 100% |
| `func_020094e8` | `func_02009578(31, arg0, arg1, 0, 0)`. | 100% |
| `func_020095f4` | Acquires the shared object at `data_02152628` by passing its address to `func_02006a8c`. `func_0200a2b4` brackets its queue update with this helper and `func_02009608`. | 100% |
| `func_02009608` | Releases the shared object at `data_02152628` through `func_02006b10`, the counterpart of the lock helper above. | 100% |
| `func_02009bdc` | Returns `0x100 - func_02009b64() - func_02009ba0()`: the two helpers count the linked lists at `data_02152640 +0` and `+8`, and `func_02009800` treats a positive result as available entries. The original computes `rsb` before the second count, so the first count is kept in a local. | 100% |
| `func_0200a2ac` | Returns the entry count at object +0x38. The caller at `0202c364` compares an index against this count before indexing the entry array at +0x3c/+0x40. | 100% |
| `func_0200a324` | Bare interworking tail call to `func_0200a330`, the PXI setup helper used by the CTRDG/PXI initialization documented in `docs/functions/libs-nitrosdk-sdk-02010f98.md`. | 100% |
| `func_02009268` | Queue sequence preparation (command 2) with a byte offset from seqBase. | 100% |
| `func_02009300` | Limit the selected player tracks to the given channels (command 9). | 100% |
| `func_02009328` | Start timers for the channel, capture and alarm masks (command 12). | 100% |
| `func_02009508` | Queue wave data invalidation for the supplied address range (command 32). | 100% |
| `func_02009bf8` | Dispatch the sound FIFO payload with IRQs masked, ignoring tag and error. | 100% |
| `func_02009d5c` | Advance the indexed alarm ID modulo 256 to invalidate stale callbacks. | 100% |
| `func_0200a0dc` | Return the initial program and index without reading the bank. | 100% |
| `func_0200a47c` | Test the shared PXI callback bit for tag 0..31 on processor 0 or 1. | 100% |

The M2-T756 helpers map directly to the public NitroSDK sound sources:

| Function | Evidence and contract | Result |
| --- | --- | --- |
| `func_02009434` | `SND_SetChannelVolume` in SND_interface.c: command 20 with the channel mask, volume and shift. | 100% |
| `func_02009528` | `SND_SetOutputSelector` in SND_interface.c: command 25 with the four selector words unchanged. | 100% |
| `func_02009550` | `SNDi_SetPlayerParam` in SND_interface.c: command 6 with player, offset, value and size; the existing `func_020092d0`/`func_020092e8` callers pass volume and priority. | 100% |
| `func_02009ae8` | `SND_GetCurrentCommandTag` in SND_command.c: returns the finished tag when the reserve list is empty, otherwise the current tag, with IRQs masked. | 100% |
| `func_02009c7c` | `RequestCommandProc` in SND_command.c: retries the tag-7 FIFO request while `func_0200a4a0` returns a negative (busy) result. | 100% |
| `func_02009d2c` | `SND_AlarmInit` in SND_alarm.c: clears the callback, argument and id of all eight twelve-byte records at `data_02154120`. | 100% |
| `func_02009df0` | `SND_GetPlayerStatus` in SND_work.c: invalidates the shared player status before reading it; this build reads the word at +4 (SND_work_shared.h) and returns it as u32. | 100% |
| `func_02009e1c` | `SNDi_GetFinishedCommandTag` in SND_work.c: invalidates the shared finished-command tag before reading it; this build reads the word at +0. The channel-status getter is not present in this build. | 100% |
| `func_020095bc` | `SND_Init` in SND_main.c: guarded by the flag at `data_02152624`, initialises the mutex at `data_02152628` (`func_02006a74`), the command queue (`func_0200961c`) and the alarm table (`func_02009d2c`). | 100% |
| `func_02009888` | `SND_PushCommand` step in SND_command.c: appends a command to the reserve list (head +8, tail +0xc of `data_02152640`) with IRQs masked and clears its link. | 100% |
| `func_02009b64` | `SND_CountFreeCommand` in SND_command.c: counts the free list at `data_02152640` +0 with IRQs masked. | 100% |
| `func_02009ba0` | `SND_CountReservedCommand` in SND_command.c: counts the reserve list at `data_02152640` +8 with IRQs masked. | 100% |
| `func_0200a2b4` | `SND_SetWaveDataAddress` in SND_bank.c: stores the word at table +0x3c + index*4 under the sound mutex and flushes it (`func_02006c78`). | 100% |
| `func_0200a2e8` | `SND_GetWaveDataAddress` in SND_bank.c: reads the same word under the mutex; values below 0x02000000 are offsets from the table, 0 stays 0. The `(const u8 *)table + address` form gives the ROM's operand order. | 100% |
| `func_020093b4` | `SND_SetupAlarm` in SND_alarm.c: registers the handler via `func_02009d7c`, then sends command 18 with alarm, tick, period and the returned ID. Defined after `func_02009d7c` so objdiff scores the call at 100%. | 100% |
| `func_02009d7c` | `SNDi_SetAlarmHandler` in SND_alarm.c: stores callback and argument in the twelve-byte record and returns its incremented ID byte. | 100% |

The [pret/pokediamond NitroSDK sources](https://github.com/pret/pokediamond/tree/master/arm9/lib/NitroSDK/src)
provide the M2-T755 and M2-T756 references. The four M2-T755 command layouts follow
SND_interface.c (PrepareSeq, SetTrackAllocatableChannel, StartTimer and InvalidateWaveData).
SND_command.c and SND_alarm.c identify the FIFO callback and alarm ID increment.
SND_bank.c returns the cursor by value, explaining the hidden result pointer.
PXI_fifo.c tests pxiHandleChecker, at system work offset 0x388 here. For M2-T756,
SND_interface.c supplies the channel-volume, output-selector and player-parameter
wrappers, SND_command.c supplies the current-tag getter and FIFO request retry,
SND_alarm.c supplies the alarm-table clear, and SND_work.c supplies the two shared-work
status getters. For M2-T757, SND_main.c, SND_command.c, SND_bank.c and SND_alarm.c
supply SND_Init, the command list helpers, the wave-data address accessors and the alarm setup.

The build compares 55 C functions. The ROM still links the original unit until a human marks it complete.

## Validation

- `python3 tools/match_gate.py`: all 55 C functions are 100% in objdiff.
- `python3 tools/checksum.py`: all artifacts byte-identical to the original.
- `python3 tools/anticheat.py`: passed.
- `python3 -m unittest discover -s tests -t . -q`: nine tests passed.

No new tests were required by this card; the original instruction streams and objdiff
provide the acceptance oracle.

## Hard list

- `func_020090c4` — incremental Huffman decompressor for resource format 0x20 (called from
  `func_020515ac`). The tree/literal/bit-expansion algorithm is reconstructed and the resulting
  C is semantically complete, but mwccarm 2.0/sp1p5 colours and schedules it differently from the
  original: the original keeps all nine context fields in r3-r11 and reaches 364 bytes, while the
  best source form matches about 35%. All 2.0 service packs (base..sp2p4) and 1.2 packs produce
  the same mismatch. Left out of C so the delinked original stays linked.
- `func_0200961c` — `SND_CommandInit` from SND_command.c. Matches the 256-record list build
  (after scoping `opt_strength_reduction off` and `opt_rotateloops off`) and every state store;
  the only remaining difference is that mwccarm emits the `sFreeListEnd` store before the
  last-element `llNext = NULL` store (the original emits them in the opposite order). Tried the
  two statement orders, local pointers, volatile stores, and `opt_*` pragmas. Left out of C.
- `func_020096f0` — `SND_RecvCommandReply` from SND_command.c. Every instruction matches except
  the queue-read sequence, where the original computes `read + 1` before loading
  `sWaitingCommandListQueue[read]` and mwccarm schedules the load first. Tried post-increment,
  pre-increment, split locals, `u32`/`s32` index, local queue pointer and pragmas. Left out of C.
- `func_020098c0` — `SND_FlushCommand` from SND_command.c. The reserve-list drain/retry path is
  reconstructed and reaches about 95%; the original caches the state and command-array addresses
  in r4/r7 across the retry calls, while mwccarm reloads them (or, with local pointer copies,
  allocates the whole body differently). Tried const/non-const local pointers, volatile reload of
  `reserveList`, and the `opt_*`/optimization-level pragmas. Left out of C.

All other functions in this unit remain at 100%.

## M2-T758

The [pret/pokediamond NitroSDK sources](https://github.com/pret/pokediamond/tree/master/arm9/lib/NitroSDK/src)
provide the following identifications, checked against the delinked ARM code.

| Symbol | Source and evidence | Match |
| --- | --- | --- |
| `func_0200947c` | SND_interface.c SetupChannelPcm packs command 14 with the sample address and timer, gain and loop fields. | 100% |
| `func_02009578` | SND_interface.c PushCmd4 allocates with flag 1 and writes the opcode and four words before enqueueing. | 100% |
| `func_02009b14` | SND_command.c IsFinishedCommandTag compares unsigned distances against half the tag range under IRQ masking. | 100% |
| `func_02009ca4` | SND_command.c AllocCommand pops the free head and clears the tail at +0x10 when empty. | 100% |
| `func_02009cec` | SND_command.c IsCommandAvailable writes 16 to the emulator probe at 0x04fff200 and tests the response. | 100% |
| `func_02009dac` | SND_alarm.c checks the second payload byte against the selected alarm ID before invoking its callback. | 100% |
| `func_0200a094` | SND_bank.c DestroyWaveArc follows the head at +0x18 and clears and flushes each eight-byte link under the mutex. | 100% |
| `func_0200a430` | PXI_fifo.c SetFifoRecvCallback updates the callback table and ARM9 readiness bit at system work +0x388. | 100% |

## M2-T759

The [pret/pokediamond NitroSDK sources](https://github.com/pret/pokediamond/tree/master/arm9/lib/NitroSDK/src)
provide the following identifications, checked instruction by instruction against the delinked
ARM code.

| Symbol | Source and evidence | Match |
| --- | --- | --- |
| `func_02009350` | SND_interface.c `SND_StopTimer`: walks the alarm mask up to eight bits, calls `SNDi_IncAlarmId` for each set bit, then sends command 13 with the four arguments. | 100% |
| `func_02009800` | SND_command.c `SND_AllocCommand`: probes command support, allocates a free record, drains replies when the wait-queue count is positive or flushes the reserve list otherwise, then retries via the command-processor request. | 100% |
| `func_02009a7c` | SND_command.c `SND_WaitForCommandProc`: returns when the tag is finished, drains nonblocking replies, requests the command processor and finally blocks on replies until the tag finishes. | 100% |
| `func_02009c1c` | SND_command.c `InitPXI`: registers `PxiFifoCallback` (here `func_02009bf8`) for `PXI_FIFO_TAG_SOUND` (7), returns if commands are unavailable, then spins in 100-tick waits until `PXI_PROC_ARM7` (1) reports ready. | 100% |
| `func_02009e44` | SND_work.c `SNDi_InitSharedWork`: zeros the finished tag, status fields and sixteen tick counters, sets all local and global variables to -1, then flushes the 0x280-byte block. | 100% |
| `func_02009ec0` | SND_util.c `SND_CalcChannelVolume`: clamps to [-723, 0], looks up the low byte in the ROM volume table at 0x0212ac10 and selects the 0..3 high byte from the four decibel ranges. The table word has no relocation in the delinked object, so the function scopes `opt_propagation off` around the literal table pointer (same technique as DEC-022). | 100% |
| `func_02009ffc` | SND_bank.c `SND_DestroyBank`: under the sound mutex, detaches each of the bank's four wave-archive links, either by moving the archive head or by unlinking the predecessor, and publishes the changed 0x3c-byte archive or eight-byte link. | 100% |
| `func_0200a4a0` | PXI_fifo.c `PXI_SendWordByFifo`: packs the 5-bit tag, error bit and 26-bit data, then performs the FIFO error/full checks and writes the send register. This also confirms the ARM9 FIFO control/send registers are 0x04000184/0x04000188. | 100% |

The public `SND_work_shared.h` layout (finished tag +0, player status +4, channel status +8,
capture status +0xa, players at +0x20 and globals at +0x260) is now the shared-work view used by
`func_02009e44`; it also corrects the earlier identification of the two getters above. The PXI
message union and the two hardware registers stay private to the C file.

Hard list: none for this card. All eight functions match and no scratch upload is needed.

## M2-T760

The same [pret/pokediamond NitroSDK sources](https://github.com/pret/pokediamond/tree/master/arm9/lib/NitroSDK/src)
identify the remaining bank and PXI entry points. Three of the seven functions in this card match
byte-for-byte and stay in C.

| Symbol | Source and evidence | Match |
| --- | --- | --- |
| `func_02009f30` | SND_bank.c `SND_AssignWaveArc`: under the sound mutex, unlink the previous archive at the bank index, push the bank link onto the new archive's chain, then publish the bank and archive with `DC_StoreRange`. | 100% |
| `func_0200a0fc` | SND_bank.c `SND_GetNextInstData`: walks `instOffsets[program]`, expands PCM/PSG/noise/direct/dummy entries, drum tables (`maxKey - minKey + 1` entries) and key splits (eight keyed entries) from the caller-owned cursor. | 100% |
| `func_0200a330` | PXI_fifo.c `PXI_InitFifo`: guarded by `data_02154184`, clears the ARM9 PXI handle bits and callback table, writes 0xc408 to `0x04000184`, installs `func_0200a528` for the receive IRQ and drains `0x04000180` with the 1000-iteration timeout loop. | 100% |

The four functions that could not be brought to 100% are listed in the Hard list above. Their
delink symbols remain undefined in C, so the delinked originals are still linked into the image
and the `match` gate only checks the C definitions that do exist.
