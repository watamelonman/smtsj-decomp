# libs/unknown/lib_0202b124

The sixty-five matched functions below reach 100% with the configured mwccarm
2.0/sp1p5. They are NitroSystem sound archive, heap, stream-player, loader and
fade helpers from `snd_arc.c`, `snd_heap.c`, `snd_arc_loader.c`,
`snd_arc_loader_wave.c`, `snd_arc_player.c`, `snd_fader.c` and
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

- `snd_arc.c` — `NNS_SndArcSetup` (`func_0202b1a4`) seeks the open archive file
  to offset 0, reads the 0x30-byte `NNSSndArcHeader` into the archive record,
  and when a heap is supplied allocates and reads the info (+0x18/+0x1c), FAT
  (+0x20/+0x24) and optional symbol (+0x10/+0x14) blocks with
  `InfoDisposeCallback` / `FatDisposeCallback` / `SymbolDisposeCallback`. A
  null heap keeps only the header. The symbol block loads only when
  `symbolLoad` is set and `symbolSize` is non-zero. Declared in
  [`nnsys/snd/sndarc.h`](https://github.com/ntrtwl/NitroSystem/blob/master/include/nnsys/snd/sndarc.h).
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
- `snd_arc_loader.c` — `NNSi_SndArcLoadSeq` (`func_0202bc14`) loads the
  sequence's bank through `func_0202bcf8` before loading the sequence itself
  with `LoadSeq` (`func_0202bf64`) or using the cached address.
  `NNSi_SndArcLoadWaveArc` (`func_0202be38`) indexes the waveArcOffset table;
  the entry packs its 24-bit file id under the 8-bit flags, so flag bit 0
  selects `LoadWaveArcTable` (`func_0202c114`) instead of `LoadWaveArc`
  (`func_0202c0a8`). `LoadWaveArcTable` reads the 0x3c-byte header into
  `data_0215d074`, allocates two offset arrays, copies file offsets into the
  second half and clears the first half; two `extern "C"` namespace
  declarations keep the original pair of header literals (See DEC-545).
  `NNSi_SndArcLoadBank` (`func_0202bcf8`) loads or fetches the bank and each
  of its four wave archives, then links them with `SND_AssignWaveArc`
  (`func_02009f30` in `sdk_020090c4.h`). `NNSi_SndArcLoadGroup`
  (`func_0202bb10`) walks group items by type. `NNSi_SndArcLoadFile` (`func_0202bec4`) allocates
  `size + 32` payload bytes, reads the whole file, stores the
  range and returns it.
- `snd_arc_loader_wave.c` — `LoadSingleWave` (`func_0202c364`) returns true
  for an already cached wave, otherwise reads the wave's start/end offsets from
  the table (the next offset, or the archive file size at +0x08 for the last
  wave), allocates `size + 32` with `SingleWaveDisposeCallback` (`func_0202c31c`),
  reads the wave through `func_0202b624`, flushes it through `func_02006c78`
  and stores it with `func_0200a2b4`. Using
  `(&table->offsets[table->waveCount + index])[1]` makes mwcc reuse the shared
  base register and emit the original paired conditional loads.
  `LoadSingleWaves` (`func_0202c42c`) walks the bank's instruments with
  `SND_GetFirstInstDataPos` (`func_0200a0dc`) and `SND_GetNextInstData`
  (`func_0200a0fc`), loading each PCM wave whose wave-archive slot matches
  through `LoadSingleWave` (`func_0202c364`).
- `snd_arc_player.c` — `NNS_SndArcPlayerSetup` (`func_0202c4ec`) applies the
  player-info entry's seqMax (+0) and allocChBitFlag (+2), then creates one
  sequence heap per sequence when heapSize (+4) and a heap are supplied.
  `NNS_SndArcPlayerStartSeqArcEx` (`func_0202c588`) uses the sequence-archive
  entry's own playerNo, bankNo and playerPrio for negative arguments and calls
  `StartSeqArc` (`func_0202c634`).
- `snd_heap.c` — `NNS_SndHeapClear` (`func_0202b7f0`) releases every block
  newest-first through its disposal callback, removes the sections, frees the
  whole frame heap and starts a fresh section.
- `snd_arc_strm.c` — `NNSi_SndArcStrmMain` (`func_0202c6f8`) loops over the
  four players at `data_0215d74c`: inactive players with `isValid` false are
  force-stopped; prepared ready streams start (`func_0202ab30`) and set the
  started/prepared flags; started streams advance the fader at +0xe8, read the
  initial, extra and fade decibel-table entries at +0x154/+0x158/+0x15c (the
  source keeps `extra + (fade + initial)` operand order via the inline
  `AddDecibels`), submit changed volumes through `func_0202aba0`, and stop a
  completed fade-out. It also contains `FreeChannel` (`func_0202c930`),
  `FreePlayer` (`func_0202c808`), `ForceStopStrm__SndArc` (`func_0202c834`)
  and `ShutdownPlayer__SndArc` (`func_0202c8cc`).
  `SndArcStrmPlayer` places the signed state bitfield at +0x110, the channel
  reference count at +0x120, the optional handle at +0x14c, `disposeFunc` at
  +0x168 and `stopFunc` at +0x170. `ForceStopStrm__SndArc` locks the global
  archive-stream mutex `data_0215d728` and the optional thread-work mutex at
  +0x4c8 before stopping. `ShutdownPlayer__SndArc` calls the helper at
  0x0202c954 with the global command list `data_0215d740` and, when the
  optional `threadWork` pointer at `data_0215d0b0 + 4` is set, with its command
  list at +0x4e0.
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
| `func_0202b1a4` | 472 | `NNS_SndArcSetup` — seek to the start of the open archive file, read the 0x30-byte header into the archive, and load the info, FAT and optional symbol blocks into the sound heap. A null heap skips the block loads. Returns true on success. |
| `func_0202b7f0` | 188 | `NNS_SndHeapClear` releases every block newest-first through its disposal callback, removes each section, frees the whole frame heap, waits for the driver when a callback ran and returns whether a fresh section could be created. |
| `func_0202bc14` | 132 | `NNSi_SndArcLoadSeq` loads the sequence's bank through 0x0202bcf8, then loads the sequence file through 0x0202bf64 when load flag bit 0 is set or uses the cached address. Propagates bank errors and returns 2 for a missing sequence or 6 for a failed sequence file load. |
| `func_0202be38` | 140 | `NNSi_SndArcLoadWaveArc` indexes the wave-archive table, selects the header/table loader 0x0202c114 when entry flag bit 0 is set (otherwise 0x0202c0a8), or uses the cached address. Returns 5 for a missing entry and 9 when loading fails. |
| `func_0202bec4` | 160 | `NNSi_SndArcLoadFile` allocates `size + 32` in the sound heap (the allocator adds its block header separately), reads the whole file through 0x0202b624, stores the range through 0x02006c78 and returns the data pointer. |
| `func_0202c42c` | 192 | `LoadSingleWaves` walks the bank's instruments with 0x0200a0dc/0x0200a0fc and loads every PCM wave whose wave-archive slot matches through 0x0202c364. |
| `func_0202c4ec` | 156 | `NNS_SndArcPlayerSetup` applies each of the 32 player-info entries' seqMax and allocChBitFlag, then creates one sequence heap per sequence when heapSize and a heap are supplied. Returns false if any creation fails. |
| `func_0202c588` | 172 | `NNS_SndArcPlayerStartSeqArcEx` resolves a sequence-archive entry and its sequence info, fills negative player/bank/priority from the sequence settings and calls `StartSeqArc` (0x0202c634). |
| `func_0202c834` | 152 | `ForceStopStrm__SndArc` locks the archive-stream mutex and the optional thread-work mutex at +0x4c8, stops a started stream (0x0202ab84), calls `stopFunc` at +0x170 if active, shuts the player down and unlocks both mutexes. |
| `func_0202b624` | 200 | `NNS_SndArcReadFile` seeks to the FAT entry's offset and reads up to `size` bytes in `loadBlockSize` chunks (whole request when zero), clamped to the file size. Returns the byte count, -1 for a bad file id or failed seek, or the read error. |
| `func_0202b960` | 212 | `NNS_SndHeapLoadState` restores a saved level: level 0 clears the heap; otherwise it disposes the blocks of every newer section newest-first, rolls the frame heap back, waits for the driver if a callback ran and opens a new section. |
| `func_0202bb10` | 260 | `NNSi_SndArcLoadGroup` loads each group item (0 sequence, 1 bank, 2 wave archive, 3 sequence archive) with its own load flags and address caching; returns 1 for a missing group or the first loader error. |
| `func_0202bcf8` | 320 | `NNSi_SndArcLoadBank` loads or fetches the bank, then each of its four wave archives (0xffff = unused), loading single-load archives' waves through 0x0202c42c and linking every archive to the bank via 0x02009f30. |
| `func_0202c634` | 196 | `StartSeqArc` allocates a sequence player, loads its bank without caching (flags 6) and, on failure, frees the player; otherwise starts the archive entry and sets volume, channel priority and archive id/index. |
| `func_0202c364` | 200 | `LoadSingleWave` returns the cached wave or reads one wave with the table's start/end offsets into a `size + 32` heap block using `func_0202c31c`, flushes it and records its address in the wait table. |
| `func_0202c6f8` | 272 | `NNSi_SndArcStrmMain` updates four archive stream players: force-stops invalid players, starts prepared ready streams, combines decibel values for a changed volume and force-stops finished fade-outs. |
| `func_0202c114` | 264 | `LoadWaveArcTable` reads the 60-byte header from `data_0215d074`, allocates room for two offset arrays, copies file offsets into the second half and clears the first half for cached addresses. The original reloads that scratch from two adjacent literal-pool words; two `extern "C"` declarations in distinct C++ namespaces keep both words (See DEC-545). |

### Hard list

None.

The borrowed views in the header (`Unk02b124ArcHeader`, `Unk02b124ArcInfo`,
`Unk02b124SeqInfo`, `Unk02b124SeqArcSeqInfo`, `Unk02b124WaveArcInfo`,
`Unk02b124PlayerInfo`, `Unk02b124ArcStrmPlayer`, `Unk02b124ArcStrmWork`,
`Unk02b124ArcStrmCommand`, `Unk02b124SndHeapBlock`, `Unk02b124StrmUser`,
`Unk02b124FlagOwner`, `Unk02b124Mutex` and `Unk02b124SndHandle`) only name the
offsets these instructions access; the archive, stream subsystem and callers
retain ownership of all storage.
