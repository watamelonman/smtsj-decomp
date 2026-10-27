# libs/unknown/lib_02029de4

The thirty-eight matched functions below reach 100% with the configured mwccarm
2.0/sp1p5. They are NitroSystem sound system, resource-manager and
sequence-player helpers from `snd_system.c`, `snd_resource_mgr.c` and
`snd_player.c`. Linker names remain neutral because
`config/arm9/symbols.txt` is human-owned; the descriptive NitroSystem names are
used in the source and below.

## Source evidence

The public NitroSystem reconstruction in
[ctrl-cheeb-del/pokeheartgold `lib/NitroSystem/src`](https://github.com/ctrl-cheeb-del/pokeheartgold/tree/master/lib/NitroSystem/src)
contains the exact implementations, and
[`lib/include/nnsys/snd_internal.h`](https://github.com/ctrl-cheeb-del/pokeheartgold/blob/master/lib/include/nnsys/snd_internal.h)
defines the layouts:

- `snd_system.c` — `NNS_SndMain` (`func_02029e6c`), `BeginSleep`
  (`func_02029e9c`), `EndSleep` (`func_02029ed4`) and `NNS_SndInit`
  (`func_02029de4`), whose call sequence (`NNSi_SndInitResourceMgr`,
  `NNSi_SndCaptureInit`, `NNSi_SndPlayerInit`) fixes the identities of the
  other functions in the unit.
- `snd_resource_mgr.c` — `NNS_SndLockChannel`/`NNS_SndUnlockChannel`
  (`func_02029ee0`/`func_02029f28`), `NNS_SndUnlockCapture`
  (`func_02029f58`) above
  `NNS_SndAllocAlarm`/`NNS_SndFreeAlarm`/`NNSi_SndInitResourceMgr`
  (`func_02029f74`/`func_02029fbc`/`func_02029fdc`). `SndResourceMgr` is the
  three-word mask block at `data_0215c0c0`: `lockedCaptures` at +0,
  `allocatedAlarms` at +4, `lockedChannels` at +8.
- `snd_player.c` — `NNS_SndPlayerSetPlayableSeqCount`
  (`func_02029ff8`), `NNS_SndPlayerSetAllocatableChannel` (`func_0202a018`),
  `NNS_SndPlayerStopSeq` (`func_0202a0c4`), `NNS_SndPlayerPause`
  (`func_0202a0d4`), `NNS_SndHandleInit` (`func_0202a0e4`),
  `NNS_SndHandleReleaseSeq` (`func_0202a0f0`),
  `NNS_SndPlayerSetInitialVolume` (`func_0202a170`),
  `NNS_SndPlayerMoveVolume` (`func_0202a184`),
  `NNS_SndPlayerSetChannelPriority` (`func_0202a1b0`),
  `NNS_SndPlayerSetSeqArcNo` (`func_0202a1d0`),
  `NNSi_SndPlayerFreeSeqPlayer` (`func_0202a4ac`),
  `NNSi_SndPlayerStartSeq` (`func_0202a4b8`), `NNSi_SndPlayerStopSeq`
  (`func_0202a508`), `NNSi_SndPlayerPause` (`func_0202a554`),
  `NNSi_SndPlayerAllocHeap` (`func_0202a57c`), `InitPlayer`
  (`func_0202a5d0`), `InsertPlayerList` (`func_0202a618`), `InsertPrioList`
  (`func_0202a668`), `ForceStopSeq` (`func_0202a6bc`), `AllocSeqPlayer`
  (`func_0202a6f4`), `ShutdownPlayer` (`func_0202a75c`), `PlayerHeapDisposeCallback` (`func_0202a7e0`) and
  `SetPlayerPriority` (`func_0202a830`).

`func_0202a110` is not present in the pokeheartgold `snd_player.c`, so its
name is left neutral in the source. Its body is evidence enough for the
behavior: it walks `gSndSeqPlayerPrioList`, counts players whose
`seqType == SND_SEQ_TYPE_SEQARC`, `seqNo == seqArcNo` and
`seqArcIdx == index`, and its only caller (`func_0205e740`) converts the count
to a boolean, i.e. it answers "is this sequence-archive entry still playing?".
The fnd list types and the `SndPlayerInfo`/`SndPlayerHeap` layouts used by the
new helpers come from `nnsys/fnd/list.h` and `snd_internal.h`; every offset is
confirmed by the original loads/stores (+0x00/+0x0c lists, +0x18/+0x1c
count/mask, heap +0x08 +0x0c +0x10).

`NNSSndSeqPlayer` is 68 bytes (`SND_SEQ_PLAYER_NUM` is 16): the fader occupies
+0x1c..+0x2b, `status`/`isStarted`/`isPaused`/`isPrepared` are +0x2c..+0x2f,
`seqType` +0x34, `seqNo` +0x38, `seqArcIdx` +0x3a, `playerNo` +0x3c,
`priority` +0x3d, `volume` +0x3e, `initVolume` +0x40 and `extVolume` +0x41.
`InitPlayer` (`func_0202a5d0`) writing 127 to both +0x40 and +0x41 confirms
that +0x40 is `initVolume`, which fixes `func_0202a170` as the initial-volume
setter and not `NNS_SndPlayerSetVolume` (which would write +0x41).
`SndPlayerInfo` is 36 bytes with `playableSeqCount` at +0x18 and
`allocChBitFlag` at +0x1c, matching the 36-byte `mul` in both
`func_02029ff8` (`data_0215c53c`) and `func_0202a018` (`data_0215c540`).
`NNS_SndPlayerSetSeqArcNo` stores `SND_SEQ_TYPE_SEQARC` (= 2) to +0x34 before
`seqNo` and `seqArcIdx`, which is what identifies `func_0202a1d0`.

## Functions

| Linker name | Size | NitroSystem name and behavior |
| --- | --- | --- |
| `func_02029de4` | 136 | `NNS_SndInit` — guarded SDK initialization; registers pre/post-sleep callbacks, initializes resources/capture/players and resets driver-info flags. |
| `func_0202a030` | 148 | `NNS_SndPlayerCreateHeap` — allocates a heap record plus requested storage in the parent heap, creates its subheap and appends it to the owner's free heap list; returns false on allocation or creation failure. |
| `func_0202a1fc` | 180 | `NNSi_SndPlayerInit` — initializes both global lists, sixteen 68-byte sequence players and thirty-two 36-byte owner records with full volume and one playable sequence. |
| `func_0202a2b0` | 356 | `NNSi_SndPlayerMain` — checks driver status and preparation tags, releases finished sequences, advances fades, combines and clamps decibels, stops completed fade-outs and starts prepared sequences. |
| `func_0202a414` | 152 | `NNSi_SndPlayerAllocSeqPlayer` — releases an existing handle binding, enforces the owner's playable limit with priority-based stealing, and attaches an allocated player to the owner and handle. |
| `func_0202a75c` | 132 | `ShutdownPlayer` — detaches the handle, returns its heap to the owner, removes both active-list links and returns the player to the global free list. |
| `func_02029e6c` | 48 | `NNS_SndMain` — drains driver replies with `SND_RecvCommandReply(0)`, then runs `NNSi_SndPlayerMain`, `NNSi_SndCaptureMain`, `NNSi_SndArcStrmMain` and `SND_FlushCommand(0)`. |
| `func_02029e9c` | 56 | `BeginSleep` — pre-sleep callback; quiesces capture, stops the driver timer, flushes with the block flag and waits for the saved command tag. |
| `func_02029ed4` | 12 | `EndSleep` — post-sleep callback; discards the power manager's opaque argument and resumes capture via `NNSi_SndCaptureEndSleep`. |
| `func_02029ee0` | 72 | `NNS_SndLockChannel` — returns TRUE for an empty mask; returns FALSE if `chBitFlag` overlaps `lockedChannels`; otherwise calls `SND_LockChannel(chBitFlag, 0)` and ORs the mask in. |
| `func_02029f28` | 48 | `NNS_SndUnlockChannel` — no-op for an empty mask; calls `SND_UnlockChannel(chBitFlag, 0)` and clears the mask from `lockedChannels`. |
| `func_02029f58` | 28 | `NNS_SndUnlockCapture` — clears `capBitFlag` in `gSndResourceMgr.lockedCaptures`; the driver's capture state is untouched. |
| `func_02029f74` | 72 | `NNS_SndAllocAlarm` — scans the eight bits of `allocatedAlarms`, sets the first free one and returns its index, or -1 when all eight are taken. |
| `func_02029fbc` | 32 | `NNS_SndFreeAlarm` — clears bit `alarmNo` in `gSndResourceMgr.allocatedAlarms`. |
| `func_02029fdc` | 28 | `NNSi_SndInitResourceMgr` — zeroes the channel, capture and alarm masks (stores +8, +0, +4 in that order). |
| `func_02029ff8` | 32 | `NNS_SndPlayerSetPlayableSeqCount` — stores `(u16)seqCount` into the 36-byte `gSndPlayerInfo[playerNo].playableSeqCount` record. |
| `func_0202a018` | 24 | `NNS_SndPlayerSetAllocatableChannel` — stores the channel mask into the 36-byte `gSndPlayerInfo[playerNo].allocChBitFlag`; `playerNo` is 0..31. |
| `func_0202a0c4` | 16 | `NNS_SndPlayerStopSeq` — forwards `handle->player` and the fade length to `NNSi_SndPlayerStopSeq`; a detached handle forwards a null player, which the callee ignores. |
| `func_0202a0d4` | 16 | `NNS_SndPlayerPause` — forwards `handle->player` and the pause flag to `NNSi_SndPlayerPause`; same null-player contract. |
| `func_0202a0e4` | 12 | `NNS_SndHandleInit` — a fresh handle borrows no player. |
| `func_0202a0f0` | 32 | `NNS_SndHandleReleaseSeq` — if the handle borrows a player, clears `player->handle` and then `handle->player`, detaching both directions. |
| `func_0202a110` | 96 | Counts the allocated players whose `seqType` is `SND_SEQ_TYPE_SEQARC` and whose archive number/index match the two arguments; the only caller treats a nonzero count as "playing". |
| `func_0202a170` | 20 | `NNS_SndPlayerSetInitialVolume` — writes the initial volume byte (0..127) of the handle's player; the handle is re-read through the volatile view because the player clears it on shutdown. |
| `func_0202a184` | 44 | `NNS_SndPlayerMoveVolume` — when the player is not fading out (`status != 2`), starts a fade of `targetVolume << 8` over `frames` at `&player->fader`. |
| `func_0202a1b0` | 32 | `NNS_SndPlayerSetChannelPriority` — forwards the player number (+0x3c) and the unchanged `prio` to `SND_SetPlayerChannelPriority`. |
| `func_0202a1d0` | 44 | `NNS_SndPlayerSetSeqArcNo` — sets `seqType = SND_SEQ_TYPE_SEQARC`, `seqNo = seqArcNo`, `seqArcIdx = index`, re-reading the borrowed player between stores. |
| `func_0202a4ac` | 12 | `NNSi_SndPlayerFreeSeqPlayer` — forwards the borrowed player to `ShutdownPlayer`, which detaches handle/heap, unlinks both lists and marks the player free. |
| `func_0202a4b8` | 80 | `NNSi_SndPlayerStartSeq` — passes `(playerNo, seqBase, seqOffset, bank)` to `SND_PrepareSeq`, applies the owner's `allocChBitFlag` to all tracks when set, calls `InitPlayer`, then stores the command tag and marks the player prepared and playing. |
| `func_0202a508` | 76 | `NNSi_SndPlayerStopSeq` — ignores a null or FREE player; a zero fade calls `ForceStopSeq`, otherwise fades the volume to zero, lowers the priority to 0 and sets `status = FADEOUT`. |
| `func_0202a554` | 40 | `NNSi_SndPlayerPause` — ignores a null player or an unchanged state; otherwise calls the driver's `SND_PauseSeq(playerNo, flag)` and records `flag` in `isPaused`. |
| `func_0202a57c` | 84 | `NNSi_SndPlayerAllocHeap` — removes the first free `SndPlayerHeap` from `gSndPlayerInfo[playerNo].heapList`, attaches it to the player, clears it and returns its heap handle; null when the owner has none free. |
| `func_0202a5d0` | 72 | `InitPlayer` — clears the pause/start/prepare flags, `seqType` and `volume`, sets both volume bytes to 127, then reinits the fader and sets it to `127 << 8` over one frame. |
| `func_0202a618` | 80 | `InsertPlayerList` — walks `info->playerList` until it finds a higher-priority player, inserts the player before it and records `info` in `playerInfo`. |
| `func_0202a668` | 84 | `InsertPrioList` — walks `gSndSeqPlayerPrioList` (lowest priority first) and inserts the player before the first higher-priority entry. |
| `func_0202a6bc` | 56 | `ForceStopSeq` — when `status` is FADEOUT, sets the player volume to `SND_DECIBEL_SILENT` (-723), then calls `SND_StopSeq(playerNo)` and `ShutdownPlayer`. |
| `func_0202a6f4` | 104 | `AllocSeqPlayer` — takes the first free player; if none is free, takes the lowest-priority playing player only when `prio` is not lower, after force-stopping it; then unlinks it from the free list, stores the priority and inserts it in the priority list. |
| `func_0202a7e0` | 80 | `PlayerHeapDisposeCallback` — destroys the player heap, then clears the borrowing player's heap pointer or unlinks the free heap from `gSndPlayerInfo[playerNo].heapList`. |
| `func_0202a830` | 96 | `SetPlayerPriority` — unlinks the player from its owner's list and the priority list, stores the new priority, and reinserts it into both (owner list first) when it still has an owner. |

Statistics: 2732 bytes of code, 38 functions, 38 at 100%. The forwarding
helpers (`func_0202a0c4`, `func_0202a0d4`, `func_0202a4ac`) compile to the
original `ldr ip,[pc]; bx ip` tail-call form. No inline assembly, byte blobs
or special cases are used.

## Validation

`tools/match_gate.py` reports 100% for all thirty-eight functions,
`tools/checksum.py` reports the image byte-identical to the original, the
anticheat gate is clean, and the existing unit tests pass. The TU remains
linked from its delinked original until a human marks it `complete`.

## Hard list

None.

## M2-T534 matching details

All six remaining implementations come directly from the public SDK source
cited above. The original `CombineDecibels` inline helper preserves the final
addition operand order in `NNSi_SndPlayerMain`. The ROM's decibel table is at
0x0212a510; the C declaration names its borrowed signed-halfword view
`data_0212a510`. That address has no entry in the human-owned symbols file;
a human must add the data symbol before enabling C linkage for this TU.
The original delink remains the image provider, as required by the card.
No new behavioral test is required: instruction matching checks these SDK
implementations against the original, including allocation failure paths.
