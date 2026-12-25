# libs/NitroSDK/sdk_020090c4 — M2-T753, M2-T754, M2-T755

Public-source lookup: the sound-command helpers in this range line up with the NitroSDK
`SND_` driver interface already reconstructed in `libs/unknown/lib_02029de4.c` (the
sound-player unit documents `func_020092d0` as `SND_SetPlayerVolume` and
`func_020092e8` as `SND_SetPlayerChannelPriority`). The remaining small helpers were
matched from the original instruction streams; their delink names are retained because
`config/arm9/symbols.txt` is human-owned.

The shared object at `data_02152628` is passed only by address to `func_02006a8c` /
`func_02006b10`, which maintain its +8/+0xc list fields, so it is declared as an opaque
borrowed type. `Unk020090c4_Counted` exposes only the word at +0x38 that the original
getter loads. The list object at `data_02152640` is owned by the two counting helpers
`func_02009b64` (head at +0) and `func_02009ba0` (head at +8).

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

The [pret/pokediamond NitroSDK sources](https://github.com/pret/pokediamond/tree/master/arm9/lib/NitroSDK/src)
provide the M2-T755 references. The four command layouts follow SND_interface.c
(PrepareSeq, SetTrackAllocatableChannel, StartTimer and InvalidateWaveData).
SND_command.c and SND_alarm.c identify the FIFO callback and alarm ID increment.
SND_bank.c returns the cursor by value, explaining the hidden result pointer.
PXI_fifo.c tests pxiHandleChecker, at system work offset 0x388 here.

The build compares 24 C functions. The ROM still links the original unit until a human marks it complete.

## Validation

- `python3 tools/match_gate.py`: all 24 functions are 100% in objdiff.
- `python3 tools/checksum.py`: all artifacts byte-identical to the original.
- `python3 tools/anticheat.py`: passed.
- `python3 -m unittest discover -s tests -t . -q`: nine tests passed.

No new tests were required by this card; the original instruction streams and objdiff
provide the acceptance oracle.

## Hard list

None. All functions from all three cards are implemented and match.
