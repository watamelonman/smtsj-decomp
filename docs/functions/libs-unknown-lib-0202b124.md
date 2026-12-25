# libs/unknown/lib_0202b124

The eight matched functions below reach 100% with the configured mwccarm
2.0/sp1p5. They are NitroSystem sound-archive and sound-heap helpers from
`snd_arc.c` and `snd_heap.c`. Linker names remain neutral because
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
  fields they clear.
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
| `func_0202b730` | 20 | `NNS_SndArcSetLoadBlockSize` — store the read chunk size in the current archive's +0x90 field. |
| `func_0202b744` | 12 | `InfoDisposeCallback` — clear the archive's info pointer at +0x8c when its block is freed; returns 0. |
| `func_0202b750` | 12 | `FatDisposeCallback` — clear the archive's FAT pointer at +0x84 when its block is freed; returns 0. |
| `func_0202b75c` | 12 | `SymbolDisposeCallback` — clear the archive's symbol pointer at +0x88 when its block is freed; returns 0. |
| `func_0202b7d8` | 24 | `NNS_SndHeapDestroy` — clear the heap's allocations, then destroy the foundation frame heap at +0x00. |
| `func_0202ba58` | 16 | `InitHeapSection` — initialize the section's block list with link offset zero. |
