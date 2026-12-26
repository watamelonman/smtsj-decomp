# sdk_0200a528

The functions reconstructed here are the small file-transfer, FS command and
state helpers in the `0x0200a528..0x0200d084` translation unit. The neutral
names from `config/arm9/symbols.txt` are retained because the symbol table does
not identify the library for this region. Most wrappers were reconstructed from
the delinked ARM instructions and the existing callers; the FS command,
file-lifecycle, archive and card-read bodies (`func_0200a93c`,
`func_0200a970`, `func_0200a99c`, `func_0200b520`, `func_0200b708`,
`func_0200b734`, `func_0200ba88`, `func_0200bc70`, `func_0200bcb0`,
`func_0200bcf8`, `func_0200bd68`, `func_0200bdb0`, `func_0200beac`,
`func_0200bfa4` and `func_0200c7b8`) also match the public NitroSDK FS sources
in
[pret/pokediamond](https://github.com/pret/pokediamond/tree/master/arm9/lib/NitroSDK/src)
(`FS_command_default.c`, `FS_archive.c`, `FS_file.c`, `FS_rom.c` and
`FS_overlay.c`).

The translation unit is still linked from the delink (`complete: false`), so the
functions not defined in `libs/NitroSDK/sdk_0200a528.c` continue to be supplied
by the original object. The remaining callees (for example `func_0200bbf4`,
`func_0200b898`, `func_0200b9dc`, `func_0200c070`, `func_0200c664` and
`func_02008904`) keep their existing prototypes.

| Function | Contract and instruction evidence |
| --- | --- |
| `func_0200b19c` | Resets four cursor words: +0x24 and +0x2c receive +0x30, +0x28 receives +0x34 and +0x20 receives +0x38, then returns 0. Evidence: the four load/store pairs in the delinked body at 0x0200b19c. |
| `func_0200b1c4` | Returns 0 without reading any argument (`mov r0, #0; bx lr`). Loaded as a dispatch-table entry from `0x0212af04` (relocation in `src/game/unit_02126178`), so the neutral no-argument form is kept. |
| `func_0200b224` | Copies `size` bytes from the pointer at work+0x28 plus `offset` to `destination` and returns 0. Evidence: `ldr r0,[r0,#0x28]; add r0,r0,r2; mov r2,r3; bl func_02008904` at 0x0200b224; `func_02008904` is the source/destination/size copy helper declared in `include/game/unit_020a163c.h`. |
| `func_0200b240` | Copies `size` bytes from `source` to the pointer at work+0x28 plus `offset`, the reverse of `func_0200b224`, and returns 0. Evidence: `ldr ip,[r0,#0x28]; mov r0,r1; add r1,ip,r2; mov r2,r3; bl func_02008904` at 0x0200b240. |
| `func_0200b260` | Ignores the incoming r0, calls the SDK copy helper `func_02008904` and returns 0. The delinked body is `mov r0, r2; mov r2, r3; bl func_02008904`: the third argument becomes the copy source, the second the destination and the fourth the size. |
| `func_0200b9bc` | Stores `first` at +0x54 and `second` at +0x58; when `second` is zero it clears `first`, otherwise when `first` is zero it clears `second`. Evidence: the `cmp r2,#0 / moveq r1,#0 / beq` and `cmp r1,#0 / moveq r2,#0` sequence at 0x0200b9bc. |
| `func_0200ba60` | One-shot filesystem initializer guarded by `data_02154218`; if the guard is already set it returns, otherwise it sets the guard and forwards `mode` to `func_0200c070`. Evidence: the `ldr`/`cmp`/`popne` guard at 0x0200ba60 and the caller `func_02051378(3)` in `sdk_02051378.c`. |
| `func_0200bef4` | Tail-call forwarder to `func_0200bbf4` with the fourth argument set to 1 (`ldr ip, [pc]; mov r3, #1; bx ip`). Nonzero makes `func_0200bbf4` skip `func_0200bdec` at `0x1720-0x1724`, so flag 1 is non-blocking and the call returns without waiting. Arguments 0..2 are forwarded unchanged. |
| `func_0200bf04` | Tail-call forwarder to `func_0200bbf4` with the fourth argument set to 0 (`ldr ip, [pc]; mov r3, #0; bx ip`). With flag 0 `func_0200bbf4` calls `func_0200bdec` and waits for completion. |
| `func_0200bf80` | `FSi_OnRomReadDone`: reports a completed card read through `func_0200b9dc` (`FS_NotifyArchiveAsyncEnd`). `func_02010534` is `CARD_IsPulledOut`, so a pulled card selects result 5 (`FS_RESULT_ERROR`) and a present card selects 0 (`FS_RESULT_SUCCESS`). Evidence: `bl func_02010534; cmp r0,#0; movne r1,#5; moveq r1,#0; mov r0,r4; bl func_0200b9dc` at 0x0200bf80, matching `FS_rom.c`. |
| `func_0200bfec` | Returns 1 (`mov r0, #1; bx lr`). Loaded as a dispatch-table entry from `0x0200c1a8`. |
| `func_0200c060` | Returns 1 (`mov r0, #1; bx lr`). Loaded as a dispatch-table entry from `0x0200c1a4`. |
| `func_0200c068` | Returns 4 (`mov r0, #4; bx lr`). Loaded as a dispatch-table entry from `0x0200c1a0`. |
| `func_0200c1b8` | Forwards the shared state `data_02154234` and the caller's `buffer`/`size` to `func_0200b898`, returning its result. Evidence: the tail call at 0x0200c1b8 loads `data_02154234` into r0 and moves the original r0/r1 into r1/r2; `func_02051378` uses the result as the required buffer size. |
| `func_0200c1d8` | When bit 24 of the +0x1c word is set, returns its low 24 bits; otherwise returns the word at +0x08. Evidence: `ldr r1,[r0,#0x1c]; lsr r2,r1,#24; tst r2,#1; lslne/lsrne #8; ldreq r0,[r0,#8]` at 0x0200c1d8. |
| `func_0200c754` | Releases a block through `func_0200c664` (the free-list merge rooted at `data_02155d44`) and always returns 1. `func_0200c7b8` tests the result as a success flag. |
| `func_0200a93c` | Sets file status bit 2, fills the seek argument (`+0x30` archive, `+0x34` 16-bit id, `+0x36` zero index, `+0x38` zero position) and dispatches command 2. Matches the public NitroSDK `FSi_SeekDirDirect`; evidence: the `orr #4`, `strh +0x34/+0x36` and `mov r1,#2; bx ip` at 0x0200a93c. |
| `func_0200a970` | Runs a queued read: snapshots `prop.file.pos` (+0x2c), `arg.readfile.len` (+0x38) and `arg.readfile.dst` (+0x30), advances the position, then calls the archive `read_func` (+0x48) with `(archive, dst, old pos, len)`. Matches public `FSi_ReadFileCommand`; evidence: the four loads, `add ip,r2,r3; str ip,[r0,#44]` and `ldr ip,[lr,#72]` at 0x0200a970. |
| `func_0200a99c` | The write counterpart of `func_0200a970`: snapshots `prop.file.pos`, `arg.writefile.len` and `arg.writefile.src`, advances the position, then calls archive `write_func` (+0x4c) with `(archive, src, old pos, len)`. Matches public `FSi_WriteFileCommand`; evidence: `ldr ip,[lr,#76]` at 0x0200a99c. |
| `func_0200b708` | Zero-fills the 0x5c-byte archive record and clears both thread-queue heads/tails. The chained assignments preserve the original tail-before-head stores. Matches public `FS_InitArchive`; evidence: the 0x5c fill and `+0x10/+0xc/+0x18/+0x14` stores at 0x0200b708. |
| `func_0200ba88` | Initializes an `FSFile`: clears `link.next/prev`, the queue head/tail, archive pointer and status, and sets command 14 (`FS_COMMAND_INVALID`). Chained queue assignment preserves the `+0x1c`-before-`+0x18` store order. Matches public `FS_InitFile`; evidence: the seven stores and `mov r1,#14` at 0x0200ba88. |
| `func_0200bdb0` | Closes an `FSFile`: sends command 8 through `func_0200b564` (`FSi_SendCommand`) and returns 0 on failure; otherwise clears the archive pointer, resets command to 14 and clears status bits 4/5. Matches public `FS_CloseFile`; evidence: the `mov r1,#8` call and `bic #48` at 0x0200bdb0. |
| `func_0200c1f4` | Invalidates the instruction and data caches over `[base, base+offset+size)` and then zero-fills `[base+offset, base+offset+size)`, reading base/offset/size from `+4/+8/+0xc`. Evidence: the `IC_InvalidateRange`/`DC_InvalidateRange` calls (`func_02006cd0`/`func_02006c5c`) then `add r0,r4,r5; sub r2,r6,r5` before the fill at 0x0200c1f4. |
| `func_0200c230` | Builds a two-word file identifier from the shared archive at `data_02154234` and source+0x18; caller `func_020519fc` forwards it to `func_0200bcf8` as the two-word file-id argument, matching the `FS_OpenFileFast` path. The local copy explains the temporary stack pair. Evidence: the +0x18 load, literal and pair stores at 0x0200c230. |
| `func_0200b520` | `FSi_ExecuteSyncCommand`: translates the file's queued command through `func_0200a69c`, releases it through `func_0200a640`, and starts the archive's next command through `func_0200b278`/`func_0200b48c`. Returns whether `file->error` (+0x14) ended at 0. Evidence: the +0x10 command load, the two calls, the +0x08 archive next-command walk and the +0x14 success test at 0x0200b520, matching `FS_archive.c`. |
| `func_0200b734` | `FS_FindArchive`: packs `name`/`name_len` with `func_0200b1cc` (`FSi_GetPackedName`), disables interrupts, then walks the `data_02154208` archive list comparing `name.pack` and following `next`. Returns the matching archive or null. Evidence: the pack/compare/next-chain loop at 0x0200b734. |
| `func_0200bc70` | `FS_ConvertPathToFileID`: initializes a local 0x48-byte `FSFile`, resolves the path through `func_0200bab0` (`FSi_FindPath`) with a null directory result, and returns success. Evidence: the 72-byte stack reservation, `FS_InitFile` call and four-argument find-path call at 0x0200bc70. |
| `func_0200bcb0` | `FS_OpenFileDirect`: stores the archive at +0x08 and the caller's index/top/bottom at +0x38/+0x30/+0x34, queues command 7 (`FS_COMMAND_OPENFILEDIRECT`) through `func_0200b564`, then sets status bit 4 and clears bit 5. Evidence: the +0x08/+0x38/+0x30/+0x34 stores, `mov r1,#7` and `orr #16`/`bic #32` at 0x0200bcb0. |
| `func_0200bd68` | `FS_OpenFile`: resolves the path with `func_0200bc70` and opens the resulting two-word file identifier with `func_0200bcf8` (`FS_OpenFileFast`); either failure returns 0. Evidence: the find-path call, two-word load and fast-open call at 0x0200bd68. |
| `func_0200beac` | `FS_CancelFile`: under an interrupt lock, tests file status bit 0 (busy) and, if set, marks the file as canceling (bit 1) and sets the archive's canceling flag (bit 5 of +0x1c), so the next command walk drops it. The volatile busy test preserves the inlined `FS_IsBusy` shape. Evidence: the `tst #1`, `orr #2` and archive `orr #32` sequence at 0x0200beac. |
| `func_0200bfa4` | `FSi_ReadRomCallback`: starts an asynchronous card read through `func_02010168` (`CARDi_ReadRom`) with the default DMA channel from `data_0215421c+0x04`, the ROM offset as source, the destination, the archive as user word and `func_0200bf80` (`FSi_OnRomReadDone`) as callback, then returns 6 (`FS_RESULT_PROC_ASYNC`). Evidence: the seven-argument call, callback literal and `mov r0,#6` at 0x0200bfa4, matching `FS_rom.c`. |
| `func_0200c7b8` | `FS_UnloadOverlay`: loads a 0x2c-byte `FSOverlayInfo` with `func_0200c350` (`FS_LoadOverlayInfo`) and, on success, releases the image with `func_0200c754` (`FS_UnloadOverlayImage`); either failure returns 0. Evidence: the stack info local, info-load call and unload call at 0x0200c7b8, matching `FS_overlay.c`. |

The `func_0200bbf4` callee clamps the requested size to the space between its
`+44` and `+40` cursors, stores destination/requested/clamped sizes at
`+48/+52/+56` and returns the transferred count (or -1). This is documented
here only to justify the readable parameter names of the two forwarders; the
function itself is still supplied by the delink.

## Hard list

Nothing from the matching cards for this translation unit remains on the hard
list. All thirty-two reconstructed functions compare instruction-for-instruction
and by relocation against the delinked original and report 100% in objdiff.

## Validation

`python3 tools/match_gate.py`, `python3 tools/checksum.py`,
`python3 tools/anticheat.py` and the repository unittest suite pass. The
translation unit is still linked from its delink in the human-owned
configuration.
