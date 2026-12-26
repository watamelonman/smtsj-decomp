# libs/unknown/lib_0202b124

The forty matched functions below reach 100% with the configured mwccarm
2.0/sp1p5. They are NitroSystem sound archive, heap, stream-player and fade
helpers from `snd_arc.c`, `snd_heap.c`, `snd_arc_loader.c`, `snd_fader.c` and
`snd_arc_strm.c`. Linker names remain neutral because
`config/arm9/symbols.txt` is human-owned; the descriptive NitroSystem names are
used in the source and below.

## Source evidence

The public NitroSystem reconstruction in
[ctrl-cheeb-del/pokeheartgold `lib/NitroSystem/src`](https://github.com/ctrl-cheeb-del/pokeheartgold/tree/master/lib/NitroSystem/src)
contains the exact implementations, and
[`lib/include/nnsys/snd_arc_internal.h`](https://github.com/ctrl-cheeb-del/pokeheartgold/blob/master/lib/include/nnsys/snd_arc_internal.h)
plus [`lib/include/nnsys/snd/sndarc.h`](https://github.com/ctrl-cheeb-del/pokeheartgold/blob/master/lib/include/nnsys/snd/sndarc.h)
define the layouts:

- `snd_arc.c` — `NNS_SndArcSetCurrent` (`func_0202b37c`),
  `NNS_SndArcGetCurrent` (`func_0202b394`), `InfoDisposeCallback`
  (`func_0202b744`), `FatDisposeCallback` (`func_0202b750`) and
  `SymbolDisposeCallback` (`func_0202b75c`). The archive layout is confirmed by
  `NNS_SndArcInit` (`func_0202b124`, another card): `file_open` at +0x30,
  `FSFile` at +0x34, the 64-bit `fileId` at +0x7c, `fat` at +0x84, `symbol` at
  +0x88, `info` at +0x8c and `loadBlockSize` at +0x90. The info getters in this
  unit read `gSndCurrentArc->info` at +0x8c and the info block's table offsets
  at +0x08..+0x1c, which fixes the three dispose callbacks to the fat/symbol/info
  fields they clear. `func_0202b3a4`..`func_0202b598` are the six info-table
  getters. The reference source defines them with its `DEFINE_ARC_INFO_GETTER`
  macro and rereads `arc->info` through its `ARC_INFO_VOLATILE` macro; both
  names belong to the reference source, not to this unit. This unit factors the
  shared body into the inline `ArcInfoEntry` helper and keeps the six typed
  wrappers as one-liners. Each table offset is relative to the info block, and
  the helper still rereads `arc->info` after fetching the entry offset so the
  original second load is preserved.
- `snd_arc_loader.c` — `NNSi_SndArcLoadSeqArc` (`func_0202bc98`) looks up the
  seq-arc info entry, loads the file through `LoadSeqArc` (`func_0202bfd0`)
  when load flag bit 3 is set, or returns the cached address otherwise. It
  reports 3 for a missing seq-arc entry and 7 when loading fails, then stores
  the result through the optional `pData` out-pointer.
- `snd_arc_strm.c` — `FreeChannel` (`func_0202c930`), `FreePlayer`
  (`func_0202c808`) and `ShutdownPlayer__SndArc` (`func_0202c8cc`).
  `SndArcStrmPlayer` places the signed state bitfield at +0x110, the channel
  reference count at +0x120, the optional handle at +0x14c and `disposeFunc` at
  +0x168. `ShutdownPlayer__SndArc` calls the helper at 0x0202c954 with the
  global command list `data_0215d740` and, when the optional `threadWork`
  pointer at `data_0215d0b0 + 4` is set, with its command list at +0x4e0.
- `snd_heap.c` — `NNS_SndHeapDestroy` (`func_0202b7d8`) and `InitHeapSection`
  (`func_0202ba58`). `NNSSndHeap` is a foundation frame heap at +0x00 followed
  by the section list at +0x04; `SndHeapSection` starts with its block list, so
  `InitHeapSection` is a tail call to `NNS_FndInitList(section, 0)` because
  `offsetof(SndHeapBlock, link)` is zero.

`func_0202b730` is `NNS_SndArcSetLoadBlockSize` (declared in the official
[`nnsys/snd/sndarc.h`](https://github.com/ntrtwl/NitroSystem/blob/master/include/nnsys/snd/sndarc.h)):
it stores its argument at `gSndCurrentArc + 0x90`, the field
`NNS_SndArcReadFile` uses as the read chunk size. The game callers in
`unit_020caea8.c` raise it to 0x400 around a load and restore it to 0, matching
the "0 reads the whole file at once" contract.

## Functions

| Linker name | Size | NitroSystem name and behavior |
| --- | --- | --- |
| `func_0202b37c` | 24 | `NNS_SndArcSetCurrent` — store the argument in `gSndCurrentArc` and return the previous archive. |
| `func_0202b394` | 16 | `NNS_SndArcGetCurrent` — return `gSndCurrentArc`, or null when none is selected. |
| `func_0202b3a4` | 100 | `NNS_SndArcGetSeqInfo` — index the info block's seqOffset (+0x08) table and return the borrowed sequence entry. |
| `func_0202b408` | 100 | `NNS_SndArcGetSeqArcInfo` — index the info block's seqArcOffset (+0x0c) table and return the borrowed sequence-archive entry. |
| `func_0202b46c` | 100 | `NNS_SndArcGetBankInfo` — index the bankOffset (+0x10) table and return the borrowed bank entry. |
| `func_0202b4d0` | 100 | `NNS_SndArcGetWaveArcInfo` — index the waveArcOffset (+0x14) table and return the borrowed wave-archive entry. |
| `func_0202b534` | 100 | Player-info getter — index the playerInfoOffset (+0x18) table and return the borrowed player entry. The reference source names this instantiation `NNS_SndArcGetStrmInfo` even though it reads playerInfoOffset; the separate `strmPlayerInfoOffset` (+0x20) is a different table. |
| `func_0202b598` | 100 | `NNS_SndArcGetGroupInfo` — index the groupInfoOffset (+0x1c) table and return the borrowed group entry. |
| `func_0202bc98` | 96 | `NNSi_SndArcLoadSeqArc` — load or fetch a sequence archive, returning status 0/3/7 and optional data. |
| `func_0202c8cc` | 100 | `ShutdownPlayer__SndArc` — release channel users, call the player's dispose callback, unlink its commands from both lists and reset its state via `func_0202c808`. |
| `func_0202b730` | 20 | `NNS_SndArcSetLoadBlockSize` — store the read chunk size in the current archive's +0x90 field. |
| `func_0202b744` | 12 | `InfoDisposeCallback` — clear the archive's info pointer at +0x8c when its block is freed; returns 0. |
| `func_0202b750` | 12 | `FatDisposeCallback` — clear the archive's FAT pointer at +0x84 when its block is freed; returns 0. |
| `func_0202b75c` | 12 | `SymbolDisposeCallback` — clear the archive's symbol pointer at +0x88 when its block is freed; returns 0. |
| `func_0202b7d8` | 24 | `NNS_SndHeapDestroy` — clear the heap's allocations, then destroy the foundation frame heap at +0x00. |
| `func_0202ba58` | 16 | `InitHeapSection` — initialize the section's block list with link offset zero. |
| `func_0202b714` | 28 | `NNS_SndArcSetFileAddress` stores a borrowed address at FAT +0x14 + 16 × file ID. |
| `func_0202ba34` | 36 | `NNS_SndHeapGetFreeSize` returns zero below 32 bytes, otherwise subtracts the header and rounds down to 32-byte alignment. |
| `func_0202bad8` | 32 | `EraseSync` takes the current sound command tag, flushes in blocking mode and waits for that tag. |
| `func_0202baf8` | 24 | `NNS_SndArcLoadGroup` reports success when the internal loader returns zero. |
| `func_0202c2fc` | 32 | `WaveArcTableDisposeCallback` (loader reference at 0x0202c218) clears the matching cached address through 0x0202c21c and disconnects bank links through 0x0200a094. |
| `func_0202ca30` | 24 | `NNSi_SndFaderInit` zeros the target, origin, duration and elapsed frames. |
| `func_0202caa4` | 24 | `NNSi_SndFaderUpdate` increments elapsed frames only below the signed duration. |
| `func_0202cabc` | 24 | `NNSi_SndFaderIsFinished` returns true once elapsed frames reach or exceed the duration. |
| `func_0202b5fc` | 40 | `NNS_SndArcGetFileSize` returns FAT +0x10 + 16 × file ID, or 0 when the ID is not below the FAT file count. |
| `func_0202b6ec` | 40 | `NNS_SndArcGetFileAddress` returns the cached address at FAT +0x14 + 16 × file ID, or null for an out-of-range ID. |
| `func_0202c274` | 40 | `SeqDisposeCallback` clears the cached address via 0x0202c21c, then sends driver command 30 for `[mem, mem + size)`. |
| `func_0202c29c` | 48 | `BankDisposeCallback` clears the cached address, sends driver command 31 for the freed range and calls 0x02009ffc (`SND_DestroyBank`) on the bank. |
| `func_0202c808` | 44 | `FreePlayer` — clear the player pointer through its optional handle, drop the handle, and clear the active/started/prepared state bits at +0x110. |
| `func_0202c930` | 36 | `FreeChannel` — when the +0x120 channel-user count is non-zero, decrement it; on reaching zero calls `NNS_SndStrmFreeChannel` (0x0202a968) on the embedded stream. |
| `func_0202c9c4` | 44 | Neutral: appends an object to the foundation list at `data_0215d0bc` between `OS_DisableInterrupts` and `OS_RestoreInterrupts`. |
| `func_0202ca48` | 40 | `NNSi_SndFaderSet` sets origin to the current value (0x0202ca70, `NNSi_SndFaderGet`), stores the target and duration, and resets elapsed frames. |
| `func_0202b914` | 76 | `NNS_SndHeapSaveState` saves the section level and rolls back the frame heap if adding a section fails. |
| `func_0202ba68` | 52 | `InitHeap` initializes the list with link offset 12, attaches the frame heap and creates the first section. |
| `func_0202ba9c` | 60 | `NewSection` allocates a 20-byte section aligned to four bytes and appends it after initialization. |
| `func_0202c21c` | 88 | With IRQs masked, temporarily selects the supplied archive and clears the FAT address only if it matches the released block. A null archive requires no work. |
| `func_0202c2cc` | 48 | Clears the archive cache through 0x0202c21c, invalidates the wave range and destroys the wave archive via 0x0200a094. |
| `func_0202c31c` | 72 | Uses 0x0200a2e8 and 0x0200a2b4 to clear a matching wave slot before invalidating the released range. |
| `func_0202c9f0` | 64 | Rejects negative indices, indices at or above the count at +28 and entries beginning with 0xffffffff. Returns a borrowed 12-byte record from the array at +32. |
| `func_0202ca70` | 52 | `NNSi_SndFaderGet` computes the signed linear interpolation and returns the target once the duration elapses. |
| `func_0202b8ac` | 104 | `NNS_SndHeapAlloc` allocates a 32-byte header plus the size rounded up to 32 (alignment 32), records size, callback and two user words, and appends the block to the newest section. Returns the data after the header. |
| `func_0202bf64` | 108 | `LoadFile` variant: returns the cached FAT address, otherwise loads via 0x0202bec4 with callback 0x0202c274; with `setAddress` it passes the current archive and caches the new address. |
| `func_0202bfd0` | 108 | Same as 0x0202bf64 (also callback 0x0202c274); called by the sequence-archive loader. |
| `func_0202c03c` | 108 | Same loader with bank dispose callback 0x0202c29c. |
| `func_0202c0a8` | 108 | Same loader with wave-archive dispose callback 0x0202c2cc. |
| `func_0202b768` | 112 | `NNS_SndHeapCreate` aligns the start to four bytes, rejects storage under 16 bytes, creates a frame heap over the rest and initializes the heap, destroying the frame heap on failure. |
| `func_0202c954` | 112 | With IRQs masked, walks an archive-stream command list and removes and frees (0x0202c9c4) every command whose +8 player matches. Defined before its caller 0x0202c8cc so objdiff scores that caller at 100%. |
| `func_0202b124` | 128 | `NNS_SndArcInit` clears the cached blocks, resolves the path (`FS_ConvertPathToFileID`), opens the file by ID, sets the open flag and loads the header blocks (0x0202b1a4); on success it becomes the current archive. Returns nothing: the original clobbers r0 on the success path. |

All forty-eight functions are at 100%; there is no hard list for this unit.
The borrowed views in the header (`Unk02b124ArcInfo`, `Unk02b124ArcStrmPlayer`,
`Unk02b124ArcStrmWork`, `Unk02b124ArcStrmCommand`, `Unk02b124SndHeapBlock`,
`Unk02b124StrmUser` and `Unk02b124FlagOwner`) only name
the offsets these instructions access; the archive, stream subsystem and callers
retain ownership of all storage.
