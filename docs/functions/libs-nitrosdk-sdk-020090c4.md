# libs/NitroSDK/sdk_020090c4 — M2-T753, M2-T754, M2-T755, M2-T756, M2-T757, M2-T758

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
+0 player status and +4 channel status are invalidated before each read.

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
| `func_02009df0` | `SND_GetChannelStatus` in SND_work.c: invalidates the shared channel status before reading it; this build reads the word at +4. | 100% |
| `func_02009e1c` | `SND_GetPlayerStatus` in SND_work.c: invalidates the shared player status before reading it; this build reads the word at +0. | 100% |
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

The build compares 40 C functions. The ROM still links the original unit until a human marks it complete.

## Validation

- `python3 tools/match_gate.py`: all 40 functions are 100% in objdiff.
- `python3 tools/checksum.py`: all artifacts byte-identical to the original.
- `python3 tools/anticheat.py`: passed.
- `python3 -m unittest discover -s tests -t . -q`: nine tests passed.

No new tests were required by this card; the original instruction streams and objdiff
provide the acceptance oracle.

## Hard list

None. All functions from all cards are implemented and match.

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
