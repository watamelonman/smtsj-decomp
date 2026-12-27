# sdk_0200a528

The functions reconstructed here are the small file-transfer, FS command and
state helpers in the `0x0200a528..0x0200d084` translation unit. The neutral
names from `config/arm9/symbols.txt` are retained because the symbol table does
not identify the library for this region. Most wrappers were reconstructed from
the delinked ARM instructions and the existing callers; the FS command,
file-lifecycle, archive and card-read bodies (`func_0200a640`,
`func_0200a82c`, `func_0200a87c`, `func_0200a93c`, `func_0200a970`,
`func_0200a99c`, `func_0200a9c8`, `func_0200b11c`, `func_0200b1cc`,
`func_0200b48c`, `func_0200b520`, `func_0200b708`, `func_0200b734`,
`func_0200b774`, `func_0200b828`, `func_0200b9dc`, `func_0200ba88`,
`func_0200bbf4`, `func_0200bc70`, `func_0200bcb0`, `func_0200bcf8`,
`func_0200bd68`, `func_0200bdb0`, `func_0200bdec`, `func_0200beac`,
`func_0200bf14`, `func_0200bfa4`, `func_0200bff4`, `func_0200c258`,
`func_0200c350`, `func_0200c44c`, `func_0200c4dc`, `func_0200c664`,
`func_0200c764` and `func_0200c7b8`) also match the public
NitroSDK FS sources in
[pret/pokediamond](https://github.com/pret/pokediamond/tree/master/arm9/lib/NitroSDK/src)
(`FS_command.c`, `FS_command_default.c`, `FS_archive.c`, `FS_file.c`,
`FS_rom.c` and `FS_overlay.c`). `func_0200c804` resets the SHA-1 (DGT_Hash2)
context used by the neighboring update/finalize helpers (`func_0200c854`,
`func_0200c9a8`), and `func_0200cba4` reproduces the public `DGT_Hash2CalcHmac`
wrapper from the NitroSDK DGT Hash2 module, delegating the HMAC rounds to
`func_0200cc38` (`HmacCalc`).

The translation unit is still linked from the delink (`complete: false`), so the
functions not defined in `libs/NitroSDK/sdk_0200a528.c` continue to be supplied
by the original object. The remaining callees (for example `func_0200c570` and
`func_02008904`) keep their existing prototypes.

| Function | Contract and instruction evidence |
| --- | --- |
| `func_0200a528` | `PXIi_HandlerRecvFifoNotEmpty`: drains the PXI receive FIFO, dispatches each tagged word through `data_02154188`, and bounces unhandled non-error messages back with the error bit set. Inlines `PXIi_GetFromFifo` / `PXIi_SetToFifo` from `PXI_fifo.c`. This ROM was built without `SDK_CW_WA_OPT_BLX`, so the handler stays at the TU default `-O4,p`. Evidence: the 0x04000184 / 0x04100000 register pair, the tag/err/data bit split and the callback-table load at 0x0200a528. |
| `func_0200a69c` | `FSi_TranslateCommand`: marks the archive sync or async, runs the archive proc when its `proc_flag` bit is set, falls back to the default-command table at `0x0212aee4`, then waits for a sync-mode `PROC_ASYNC` or releases an async command. Evidence: the proc_flag bit test, the 0..8 result jump table, the `0x0212aee4` table walk and the IS_SYNC sleep on +0x0c at 0x0200a69c, matching `FS_command.c`. |
| `func_0200aa60` | `FSi_ReadDirCommand`: reads one FNT entry at the directory cursor, fills the caller-owned `FSDirEntry` (name length, directory bit, name or skip, and file/dir id) and advances the cursor. Evidence: the 1-byte length read, `asr #7` directory bit, optional name copy and 12-bit dir id at 0x0200aa60, matching `FS_command_default.c`. |
| `func_0200b564` | `FSi_SendCommand`: queues `command` on the file, appends it to the archive list and either starts it immediately, returns for a later async run, or sleeps until OPERATING and runs it synchronously. `FSi_AppendToList` uses the TU FileLink (next at +0, prev at +4) with `nx` declared first so mwccarm colours `pr`/`nx` into r1/r2. Evidence: the UNLOADING cancel, SYNC-command bit 0x1fc, dummy-head append at archive+0x20 and the ACTIVATE (command 9) call at 0x0200b564, matching `FS_archive.c`. |
| `func_0200b898` | `FS_LoadArchiveTables`: if the caller buffer can hold the 32-byte-aligned FAT+FNT image, copies both tables into it, points fat/fnt at the cache, switches `table_func` to `FSi_ReadMemoryCore` and sets TABLE_LOAD. Always returns the required size. Evidence: the `(fat+fnt+63) & ~31` total, OpenFileDirect/ReadFile pairs and `func_0200b260` table_func store at 0x0200b898, matching `FS_archive.c`. |
| `func_0200bab0` | `FSi_FindPath`: resolves a path relative to the current directory or an archive-qualified name (`arc:/...`), fills the findpath argument and sends command 4 (FINDPATH). Evidence: the `/` `\\` root test, the colon archive walk through `func_0200b734` and the command 4 send at 0x0200bab0, matching `FS_file.c`. |
| `func_0200c070` | `FSi_InitRom`: stores the default DMA channel and card lock id, initialises CARD, registers the `"rom"` archive, then either attaches dummy callbacks for a multiboot child or loads FAT/FNT from the ROM header. Evidence: the 0x027ffc40 child test, the `data_0213ce60` `"rom"` name, `func_0200bff4` proc flags 0x602 and the 0x027ffe40 FNT/FAT loads at 0x0200c070, matching `FS_rom.c`. |
| `func_0200c854` | `DGT_Hash2SetSource`: adds `len` bytes to the SHA-1 context, updating the 64-bit bit count and running complete 64-byte blocks through the processor at `data_0213ce70`. Unaligned bulk input is copied into the context block first. Evidence: the Nl/Nh shift, the 64-byte remainder fill, the `tst #3` aligned path and the `data_0213ce70` calls at 0x0200c854, matching the NitroSDK DGT Hash2 (non-SAFE) update. |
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
| `func_0200c754` | `FS_UnloadOverlayImage`: runs `func_0200c664` (`FS_EndOverlay`) on the overlay info and always returns 1. `func_0200c7b8` tests the result as a success flag. Evidence: the single call and `mov r0,#1` at 0x0200c754, matching `FS_overlay.c`. |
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
| `func_0200a640` | `FSi_ReleaseCommand`: under an interrupt lock, unlinks `file->link` from the archive list, clears status bits 0x4f (BUSY/CANCEL/SYNC/ASYNC/OPERATING), stores `result` in `file->error`, wakes `file->queue` through `func_02006478` and restores interrupts. Evidence: the +0x00/+0x04 unlink, `bic #0x4f` on +0x0c, +0x14 store and +0x18 wakeup at 0x0200a640, matching `FS_command.c`. |
| `func_0200a82c` | `FSi_StrNICmp`: compares up to `len` bytes case-insensitively, normalizing each byte via `(byte - 'A')` plus 32 when in A-Z; the first mismatch returns the normalized difference and equal prefixes return 0. Evidence: the paired `ldrb`, `sub #65`, `cmp #25`, `addls #32`, `subne` return and loop at 0x0200a82c, matching `FS_command_default.c`. |
| `func_0200b1cc` | `FSi_GetPackedName`: packs up to three non-NUL name bytes into a word, mapping A-Z to a-z while leaving other bytes unchanged, byte `i` at bit `8*i`; lengths above three or an early NUL stop packing. Evidence: the length-3 guard, NUL break and `sub #65; addls #97; addhi #65; orr ... lsl lr` loop at 0x0200b1cc, matching `FS_archive.c`. |
| `func_0200b828` | `FS_LoadArchive`: stores base/FAT/FNT ranges and backups, selects `func_0200b224`/`func_0200b240` when read/write callbacks are null, mirrors read_func into table_func, clears load_mem, sets LOADED (bit 1) and returns 1. Evidence: the +0x28..+0x40 stores, null-default literal loads, +0x48 to +0x50 copy and `orr #2` at 0x0200b828, matching `FS_archive.c`. |
| `func_0200bf14` | `FS_SeekFile`: applies origin 0 (top), 1 (current position) or 2 (bottom) to the signed offset, rejects other origins, clamps to `[top, bottom]`, stores the resulting file position and returns 1. Evidence: the +0x24/+0x2c/+0x28 origin loads, signed `movlt`/`movgt` clamps and +0x2c store at 0x0200bf14, matching `FS_file.c`. |
| `func_0200bff4` | `FSi_RomArchiveProc`: command 9 locks the card through `func_0200f390`, command 10 unlocks through `func_0200f3ac`, both with the low 16 bits of `data_0215421c.card_lock_id` and return 0; command 1 returns 4 (UNSUPPORTED) and other commands return 8 (PROC_UNKNOWN). Evidence: the 1/9/10 compare chain, `lsl #16; lsr #16` lock-id extraction and returns at 0x0200bff4, matching `FS_rom.c`. |
| `func_0200c764` | `FS_LoadOverlay`: loads the 44-byte `FSOverlayInfo` with `func_0200c350` (`FS_LoadOverlayInfo`), loads the image with `func_0200c44c` (`FS_LoadOverlayImage`), starts it with `func_0200c570` (`FS_StartOverlay`) and returns 1; either load failure returns 0. Evidence: the 0x2c stack frame and those three calls at 0x0200c764, matching `FS_overlay.c`. |
| `func_0200c804` | Resets the SHA-1 context in this SDK's DGT_Hash1 layout: writes the standard initial state words (0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476, 0xc3d2e1f0) and zeroes the 64-bit bit count and block index at +0x14/+0x18/+0x1c. Evidence: the five literal stores and three zero stores at 0x0200c804; `func_0200c854` consumes the 64-byte blocks and bit count, `func_0200c9a8` finalizes the digest and the HMAC table `func_0200cba4` references this reset. |
| `func_0200b11c` | `FSi_OpenFileFastCommand`: computes `file_id * sizeof(FSArchiveFAT)` (+52 is the openfilefast id), returns 1 (`FS_RESULT_FAILURE`) when the offset is at or past archive `fat_size`, otherwise reads the 8-byte FAT record with `func_0200a87c` (`FSi_ReadTable`) from `arc->fat + offset`, copies its top/bottom into the openfiledirect argument and translates command 7 (`FS_COMMAND_OPENFILEDIRECT`). Evidence: the `fat_size` compare against `index << 3`, the `func_0200a87c` call and the command 7 `func_0200a69c` call at 0x0200b11c, matching `FS_command_default.c`. |
| `func_0200b48c` | `FSi_ExecuteAsyncCommand`: walks files returned by `func_0200b278` (`FSi_NextCommand`), disables interrupts, marks each operating (+0x40), wakes and stops for sync-mode files (+0x4 status test), otherwise marks async (+0x8), restores interrupts and translates the queued command through `func_0200a69c`; stops on `FS_RESULT_PROC_ASYNC` (6). Evidence: the `+0x40/+0x8` status writes, `+0x4` sync test and translate/next loop at 0x0200b48c, matching `FS_archive.c`. |
| `func_0200b9dc` | `FS_NotifyArchiveAsyncEnd`: when archive flag bit 0x100 (IS_ASYNC) is set, clears it, releases the archive list head through `func_0200a640` with the result and executes the next command through `func_0200b278`/`func_0200b48c`; otherwise stores the result in the head file's error (+0x14), clears flag bit 0x200 (IS_SYNC) under interrupts and wakes `sync_q`. Evidence: the flag tests, +0x24 list-head load, release/next calls and interrupt-protected wakeup at 0x0200b9dc, matching `FS_archive.c`. |
| `func_0200bbf4` | `FSi_ReadFileCore`: clamps the requested length to the remaining file bytes (`bottom - pos`), stores destination/requested/clamped lengths in the readfile argument (+0x30/+0x34/+0x38), sets the sync status bit when `async` is zero, sends command 0 (READFILE) and, for synchronous reads, waits through `func_0200bdec` and returns the advanced byte count or -1. Evidence: the `+0x28/+0x2c` clamp, argument stores, command 0 call and wait/return sequence at 0x0200bbf4, matching `FS_file.c`. |
| `func_0200bcf8` | `FS_OpenFileFast`: rejects a null `file_id.arc`, stores the archive and two-word file id into the file (+0x08/+0x30/+0x34), sends command 6 (`FS_COMMAND_OPENFILEFAST`) and on success sets IS_FILE (0x10) and clears IS_DIR (0x20) in the status word. Evidence: the null-arc early return, paired file-id stores, command 6 call and status updates at 0x0200bcf8, matching `FS_file.c`. |
| `func_0200c44c` | `FS_LoadOverlayImage`: initializes a local `FSFile`, builds its two-word id with `func_0200c230` (`FS_GetOverlayFileID`), opens it with `func_0200bcf8`, computes the image size with `func_0200c1d8`, clears the image with `func_0200c1f4`, reads it into `ram_address` through `func_0200bf04` and closes the file; open or short-read failure returns 0. Evidence: the 0x48-byte file local, id build/open, size/clear/read helpers and close paths at 0x0200c44c, matching `FS_overlay.c`. |
| `func_0200c4dc` | `FSi_CompareDigest`: clears a 20-byte digest, copies the 64-byte SDK HMAC key from the pointer/length pair at `data_0213ce64` with `func_02008904`, computes the HMAC through `func_0200cba4` and compares the 20 bytes word-by-word with the expected digest, returning 1 only when every word matches. Evidence: the 20-byte clear, `data_0213ce64` load/copy, `func_0200cba4` call and 4-byte compare loop at 0x0200c4dc, matching `FS_overlay.c`. |
| `func_0200cba4` | `DGT_Hash2CalcHmac`: initializes a local HMAC descriptor with the 20-byte digest and 64-byte block sizes (the original 28-byte constant template is copied on the stack), points it at a local 104-byte `DGT_Hash2Context` and 20-byte inner-digest buffer, installs `func_0200c804`/`func_0200c854`/`func_0200c9a8` as reset/update/digest callbacks and calls `func_0200cc38` (`HmacCalc`) with the caller's digest, data, key and lengths. Evidence: the 28-byte template copy, callback relocations and `func_0200cc38` call at 0x0200cba4, matching the NitroSDK Hash2 HMAC wrapper. |
| `func_0200a87c` | `FSi_ReadTable`: sets archive IS_SYNC (bit 9 of +0x1c), calls `table_func` (+0x50), then either clears the flag (result 0/1), waits on `sync_q` (+0x0c) for PROC_ASYNC (6), or leaves other results unchanged, and always advances the table cursor by `len`. Evidence: the `orr #512` / `blx` / 0/1/6 switch, sleep on +12 and `list.next->error` reload at 0x0200a87c, matching `FS_command_default.c`. |
| `func_0200a9c8` | `FSi_SeekDirCommand`: reads the 8-byte FNT entry at `fnt + own_id*8`, copies the 12-byte seek `FSDirPos` into `prop.dir.pos`, fills index/pos from the FNT when both are zero, and stores the 12-bit parent. Evidence: the table-read of 8 bytes, `ldm`/`stm` DirPos copy, `strh` at +0x26 and `and #0xfff` parent at 0x0200a9c8, matching `FS_command_default.c`. |
| `func_0200b774` | `FS_RegisterArchiveName`: if `FS_FindArchive` reports the packed name free, appends the archive to `data_02154208` (or becomes the head and current directory at +0/+4/+12/+10/+8), stores the packed name and sets REGISTER. Evidence: the FindArchive guard, first-archive stores, next/prev link and `orr #1` at 0x0200b774, matching `FS_archive.c`. |
| `func_0200bdec` | `FS_WaitAsync`: if the file is busy, either takes ownership (set SYNC, sleep on +0x18 until OPERATING, then `FSi_ExecuteSyncCommand`) or sleeps until idle; a non-owner returns whether `error` is SUCCESS. Evidence: the busy `tst #1` 0/1 flag, `tst #68` owner test and success compare at 0x0200bdec, matching `FS_file.c`. |
| `func_0200c258` | `FSi_LoadOverlayInfoCore`: selects the ARM9 or ARM7 overlay-table range from the stack arguments, rejects an id whose 32-byte slot is past the table, opens that slot directly (index ~0), copies the header and fills `file_pos` from the overlay ROM file. Evidence: the `movs` target select, `id << 5` bound, OpenFileDirect and 32-byte read at 0x0200c258, matching `FS_overlay.c`. |
| `func_0200c350` | `FS_LoadOverlayInfo`: if the attached table at `data_02154224`/`data_0215422c` has a nonzero offset, copies the 32-byte header from it; otherwise calls `func_0200c258` against the ROM header OVT at 0x027ffe50 and the ROM archive at `data_02154234`. Evidence: the ARM9/ARM7 table literals, 0x027ffe50 core call and file_pos fill at 0x0200c350, matching `FS_overlay.c`. |
| `func_0200c664` | `FS_EndOverlay`: walks the C++ global destructor chain at `data_02155d44` and runs every node whose object (or, if the object is null, destructor) lies in `[ram_address, ram_address + ram_size + bss_size)`. Matching nodes are unlinked into a local list, invoked, then the walk repeats until the region contributes no more nodes. Evidence: the region_top/bottom setup, interrupt-locked chain edit and dtor `blx` loop at 0x0200c664, matching `FS_overlay.c`. |
| `func_0200c570` | `FS_StartOverlay` (left in delink; hard list): hashes/clears on multiboot child failure, optionally decompresses when flag bit 0 is set, flushes ram_address/ram_size and invokes the sinit function-pointer range. The instruction stream and all calls match the public `FS_overlay.c` body, but the literal pool has two separate zero-addend `R_ARM_ABS32 data_02152190` relocations for `SDK_OVERLAY_DIGEST` and `SDK_OVERLAY_DIGEST_END` (both resolved to the same address in this ROM). See the hard list. |
| `func_0200b278` | `FSi_NextCommand`: releases canceled files (result 3), then marks the archive list head OPERATING and returns it, or wakes a sync waiter and returns null; with nothing runnable calls the idle proc (command 10) and completes a pending suspend. Evidence: the +0x1c flag bits, +0x24 list head and the callers `func_0200b520`/`func_0200b9dc`, matching `FS_archive.c`. |
| `func_0200ab8c` | `FSi_FindPathCommand`: walks the path one component at a time, handling `.` and `..`, and stores the matching file id or directory position. Returns 0 or 1. Evidence: `/` and `` separator tests, SEEKDIR (2) / READDIR (3) sends and `func_0200a82c` compares, matching `FS_command_default.c`. |
| `func_0200ad70` | `FSi_GetPathCommand`: builds `arc:/dir/name` into the caller buffer back to front, caching the total length and parent directory id in the file. Returns 0, or 1 on failure or a short buffer. Evidence: the `:/` literal `data_0213ce5c`, parent-directory walk and copies, matching `FS_command_default.c`. |
| `func_0200c9a8` | DGT SHA-1 finalize (the HMAC digest callback): pads with 0x80 and the big-endian bit count, runs the block processor `data_0213ce70` and writes the 20-byte big-endian digest. Evidence: installed by `func_0200cba4`; matches the NitroSDK DGT Hash2 digest routine. |
| `func_0200cc38` | `HmacCalc`: HMAC with 0x36/0x5c pads through the reset/update/digest callbacks, hashing over-long keys first; returns without output if any argument is null or zero. Evidence: the pad constants and its caller `func_0200cba4`. |

`func_0200bbf4` (`FSi_ReadFileCore`) is defined above; the `func_0200bef4` and
`func_0200bf04` forwarders pass it async=1 and async=0 respectively. Its size
clamp uses the `+44` position and `+40` bottom cursors and it stores
destination/requested/clamped sizes at `+48/+52/+56`.

## Hard list

- `func_0200ce04` (SHA-1 block processor, 640 bytes, best C attempt
  30.04375% in objdiff): `func_0200ce04(state, data, len)` runs the 80 SHA-1
  rounds over each 64-byte block, using a doubled 16-word schedule on the
  stack. The reconstruction below follows that structure but is not a match,
  so it is not in the `.c` file and the function stays delinked. Discrepancies
  against the original:
  - Rotates: the original has 16 instructions using `ror` (`add r2, r2, r3, ror #27`,
    `ror r9, r9, #2`); the C build has none, only `lsl`/`lsr`/`orr` pairs.
    `__ror`, `_rotr` and `__rotr` all compile to external calls.
  - Prologue: original `push {r4-fp, ip, lr}`, `sub sp, #132` with `len` kept
    at `sp+128`; C gives `push {r3-fp, lr}`, `sub sp, #128`.
  - State load: original `ldm r0, {r3, r9, sl, fp, ip}`; C gives `ldmib`
    of four words plus a separate `ldr`.
  - Constants: the original loads them from words before the entry and keeps
    them in registers; C propagates the `k`/`mask` locals back into literal
    loads inside the loops, from a pool after the code.
  The code below was also built on the host with gcc (address and undefined
  behaviour sanitizers) and agrees with an independent SHA-1 compression on
  2000 random multi-block inputs. Also tried: inline constants in place of the
  `k`/`mask` locals (same score); and, with rotates joined by `+` (25.48125%),
  two other byte-swap expressions, two other declaration orders and state read
  in statements (no change). These differences suggest the
  original is hand-written assembly, but that is an inference: the NitroSDK
  reference copies were not readable from the task sandbox. A human should
  check the SDK source or open a decomp.me scratch (`tools/decompme.py`).

  Best attempt (`u32`/`s32` from `types.h`):

  ```c
  #define ROL(x, n) (((x) << (n)) | ((x) >> (32 - (n))))
  void func_0200ce04(u32 *state, const u32 *data, s32 len)
  {
      u32 a = state[0], b = state[1], c = state[2], d = state[3], e = state[4];
      u32 x[32];
      u32 w, t, k, mask;
      u32 *p;
      int i;

      do {
          mask = 0x00ff00ff;
          k = 0x5a827999;
          p = x;
          for (i = 0; i < 64; i += 4) {
              w = *data++;
              w = ((w >> 24 | w << 8) & mask) | ROL(w & mask, 24);
              p[16] = w;
              *p++ = w;
              t = k + e + ROL(a, 5);
              t += w;
              t += (((c ^ d) & b) ^ d);
              e = d;
              d = c;
              c = ROL(b, 30);
              b = a;
              a = t;
          }
          p = x;
          for (i = 0; i < 16; i += 4) {
              w = p[0] ^ p[2] ^ p[8] ^ p[13];
              w = ROL(w, 1);
              p[16] = w;
              *p++ = w;
              t = k + e + ROL(a, 5);
              t += w;
              t += (((c ^ d) & b) ^ d);
              e = d;
              d = c;
              c = ROL(b, 30);
              b = a;
              a = t;
          }
          k = 0x6ed9eba1;
          for (i = 0; i < 20; i++) {
              w = p[0] ^ p[2] ^ p[8] ^ p[13];
              w = ROL(w, 1);
              p[16] = w;
              *p++ = w;
              t = k + e + ROL(a, 5);
              t += w;
              t += (b ^ c ^ d);
              e = d;
              d = c;
              c = ROL(b, 30);
              b = a;
              a = t;
              if (i == 11)
                  p = x;
          }
          k = 0x8f1bbcdc;
          for (i = 0; i < 20; i++) {
              w = p[0] ^ p[2] ^ p[8] ^ p[13];
              w = ROL(w, 1);
              p[16] = w;
              *p++ = w;
              t = k + e + ROL(a, 5);
              t += w;
              t += (((b | c) & d) | (b & c));
              e = d;
              d = c;
              c = ROL(b, 30);
              b = a;
              a = t;
              if (i == 7)
                  p = x;
          }
          k = 0xca62c1d6;
          for (i = 0; i < 20; i++) {
              w = p[0] ^ p[2] ^ p[8] ^ p[13];
              w = ROL(w, 1);
              p[16] = w;
              *p++ = w;
              t = k + e + ROL(a, 5);
              t += w;
              t += (b ^ c ^ d);
              e = d;
              d = c;
              c = ROL(b, 30);
              b = a;
              a = t;
              if (i == 3)
                  p = x;
          }
          a = state[0] += a;
          b = state[1] += b;
          c = state[2] += c;
          d = state[3] += d;
          e = state[4] += e;
          len -= 64;
      } while (len > 0);
  }
  ```

- `func_0200c570` (`FS_StartOverlay`, 244 bytes, best 99.91803%): the
  reconstructed public body matches every instruction, stack offset, branch and
  call, including the 0x027ffc40 multiboot check, the two auth-bit tests at
  +0x1c and the sinit call loop. The original literal pool contains two
  separate `.word 0` entries that both relocate to `data_02152190` (the
  source's `SDK_OVERLAY_DIGEST_END` and `SDK_OVERLAY_DIGEST` linker symbols
  both land at 0x02152190 in this ROM). Because `config/arm9/symbols.txt` has
  only the single `data_02152190` symbol, mwccarm folds/deduplicates two C
  references to it into one literal; expressing the end as a second existing
  symbol (`data_02152180 + 0x10`) preserves all instructions and final address
  but leaves the second relocation naming `data_02152180`, which objdiff
  rejects at 99.91803%. Tried two local pointer variables, casts through
  `u8 *`/`void *`/`u32`/`s32`, const/volatile and integer address forms,
  inline accessors, a second compatible block-scope declaration, an alias
  declaration and the public source spelling. This attempt also tried two
  `volatile` pointers (272 bytes from extra stack traffic), two ordinary
  locals (CSE back to 140 bytes) and `data_02152180 + 0x10` as END (size 244,
  operand registers of the END-START subtract swapped unless START is
  `data_02152190`, in which case the END reloc names `data_02152180`). None
  emits two relocations to the same symbol without an assembly label, so the
  function remains supplied by the delinked object rather than freezing a
  fake match.

The reconstructed functions defined in `libs/NitroSDK/sdk_0200a528.c` compare
instruction-for-instruction and by relocation against the delinked original and
report 100% in objdiff. `func_0200c570` and `func_0200ce04` are intentionally
omitted and remain on the hard list above.

## Validation

`python3 tools/match_gate.py`, `python3 tools/checksum.py`,
`python3 tools/anticheat.py` and the repository unittest suite pass. The
translation unit is still linked from its delink in the human-owned
configuration.
