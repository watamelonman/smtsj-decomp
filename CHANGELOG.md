# Changelog

## Unreleased
- M1-T1133: matched the 6988-byte CampStatus event handler `func_020d3680` in `src/CampStatus.c`, compiled per-TU with mwccarm 2.0/sp2p2 (default remains 2.0/sp1p5).
- M1-T1149: matched `func_0203229c`, the prioritized root-request dispatcher in `game/unit_0202f2a8`.
- Matched `func_02033400`, the seven-phase handler in `game/unit_0202f2a8`.
- M1-T1147: matched `func_020343ec`, the phased map/body loader in `game/unit_0202f2a8`.
- M2-T1121: matched the MSL natural logarithm `func_02017f9c` (`__ieee754_log`) in `libs/MSL/msl_02017850.c` at 100% objdiff.
- M2-T1120: matched the MSL pi/2 argument reduction `func_02019a34` (`__ieee754_rem_pio2`) in `libs/MSL/msl_02017850.c` at 100% objdiff.
- M1-T1146: Match the map recount `func_02030e80` in `src/game/unit_0202f2a8.c` at 100% objdiff.
- M2-T1119: matched the MSL decimal-to-binary64 conversion `func_0201c870` (`__dec2num`) in `libs/MSL/msl_02017850.c` at 100% objdiff.
- M2-T1118: re-verified that the CRI 32x64 matrixing kernel `func_020881d0` in `libs/CRI/cri_020881d0.c` cannot be emitted by mwccarm C (no `smlatt`/`smlatb`/`smlabt` in ~70 probes); it stays delinked on the unit's hard list.
- M2-T1110: matched the caption and choice-row draw routine `func_02065078` in `libs/unknown/lib_02061798.c` at 100% objdiff.
- M1-T1145: matched `func_020c8ce0` in `game/unit_020c855c` (record/effect handle setup, resource attachment and display initialization).
- M2-T1115: Match the CRI ADX AINF header reader `func_0207b510` in `libs/CRI/cri_0207adc4.c`.
- M2-T1114: Match the CRI mono 4-bit ADX decoder `func_0207b784` in `libs/CRI/cri_0207adc4.c`.
- M1-T933: matched `func_020c98ec`, `func_020c9ee0` and `func_020c85c8` in `game/unit_020c855c`; `func_020c92f0` remains original (hard list).
- M2-T1073: matched the text command expander `func_02062a88` in `libs/unknown/lib_02061798.c`.
- M1-T005: matched the tail-branch function `func_0212ee24` in `src/game/unit_0212ee24.c`. Its target has no symbol yet, so the TU cannot be marked complete (see `docs/functions/game-unit-0212ee24.md`).
- M2-T970: Match texture and palette sizing and pixel extent decoding in `func_0205aa78`. The quad draw routine remains delinked.
- M2-T969: match the NitroSDK 02058a1c geometry-register writer, the scroll-shifted four-corner writer and the named texture-slot allocator in `libs/NitroSDK/sdk_02058a1c.c`; the draw-state packet submission and corner flip also match. The 4-bit and 2-bit blits into empty texels and the 2-bit overwrite blit also match.

- Matched five more functions in `libs/NitroSDK/sdk_0200a528` (FS next-command, find-path and get-path commands, SHA-1 finalize, HMAC); the assembly SHA-1 block routine stays delinked.
- M2-T893: matched five more `sdk_0208e1f0` movie player routines (open, playback loop,
  alarm handler, audio start and audio block decode).
- M2-T956: Verify exact matches for the CRI work-size query, playback start and both fade conversions. Keep slot setup (`func_0208b4fc`) in the delink pending a register match.
- M2-T1072 matches text copying, command dispatch, five-line paging, dialog state updates and three sprite drawing routines in `lib_02061798`.
- M2-T892: Match six Mobiclip playback routines covering display reset, fade and buffer switching, PCM refill, frame decode, output and cleanup.
- M2-T891: Match playback timer shutdown, the VCOUNT hand-off, newly pressed input and held L+R+SELECT+START checks, player initialization, slot advance and source binding in `sdk_0208e1f0.c`. `func_0208e574` remains delinked.
- M2-T829: Match NitroSDK thread reschedule, init and create, the arena initialization helpers and the heap `DLInsert` (seven functions) in `libs/NitroSDK/sdk_02005c80.c`.
- M2-T818: match synthesis-window phase 15 `func_0208979c` in `libs/CRI/cri_020881d0.c`; the 32x64 matrixing kernel `func_020881d0` remains delinked on the hard list because mwccarm's C frontend cannot emit its `smlatt` DSP instructions and the no-inline-asm rule excludes the original assembly form.
- M2-T742: match NitroSDK alarm insertion and dispatch, low-entropy sampling, asynchronous DMA fill and chunked GX submission. OS_ResetSystem remains delinked for its stack switch.
- M2-T741: match NitroSDK `OS_GetTick`, `OSi_SetTimer`, `OS_CancelAlarm`, `OSi_UnlockVram`, `MI_DmaCopy32Async`, `MIi_CheckAnotherAutoDMA`, `MIi_FIFOCallback` and `MI_SendGXCommandAsyncFast` in `sdk_02007444.c`.
- M2-T740: match NitroSDK `OS_InitTick`, `OS_SetAlarm`, `OS_GetOwnerInfo`, `MI_DmaFill32`, `MI_DmaCopy32`, `MI_DmaCopy16`, `MI_WaitDma` and `MI_StopDma` in `sdk_02007444.c`.
- M2-T739: match NitroSDK `OSi_CountUpTick`, `OS_InitAlarm`, `OS_InitVAlarm`, `OS_InitReset`, `OSi_InitVramExclusive`, `MIi_CheckDma0SourceAddress` and `MIi_DMACallback` in `sdk_02007444.c`; `MIi_CpuCopy16` stays on the hard list as handwritten SP1P3 conditional-asm.
- M2-T1006: match the NitroSDK `sdk_0200a528.c` PXI receive-FIFO handler, command translator, read-dir/find-path/send-command helpers, archive-table loader, ROM initializer and SHA-1 source update (`func_0200a528`, `func_0200a69c`, `func_0200aa60`, `func_0200b564`, `func_0200b898`, `func_0200bab0`, `func_0200c070`, `func_0200c854`).
- M2-T1071: match four `libs/unknown/lib_02061798` text-library helpers (device-poll menu update, singleton advance, three-strip frame draw and idle/active sprite group draw) at 100% objdiff; document the decoder, sprite interpolator, enabled-sprite walker and message-setup routine on the hard list.
- M2-T738: match NitroSDK `OSi_SetTimerReserved`, `OS_WaitVBlankIntr`, `OSi_CommonCallback`, `OSi_SendToPxi`, `OS_GetMacAddress`, the four-channel `MI_StopDma` sequence and `MIi_DMAFastCallback` in `sdk_02007444.c`; `MIi_CpuClear16` stays on the hard list as handwritten SP1P3 conditional-asm.
- M2-T735: match the CRI ADXT trap-entry and decode-info routines (`func_0207fca0`, `func_0207ffb4`) in `libs/CRI/cri_0207f504.c`.
- M2-T717: leave CRI `func_02084a10` on the delink (r4/r6 length vs call-result colouring); keep the player voice/stage views used by the matched slot helpers.
- M2-T1005: match the NitroSDK `sdk_0200a528.c` table-read, seek-dir, archive-register, wait-async, overlay-info and overlay-end helpers; `func_0200c570` (`FS_StartOverlay`) stays on the hard list for its duplicate same-symbol digest literal.

- M2-T1105: document NitroSDK `OS_DisableInterrupts`, `OS_RestoreInterrupts` and the IRQ+FIQ pair (`func_02007a58`/`func_02007a6c`/`func_02007a84`/`func_02007a98`) on the `sdk_02007444` hard list as handwritten `mrs`/`msr` bodies (See DEC-559).
- M1-T1144: document the kind-3 select input callback `func_020c25d0` on the hard list in `game/unit_020bd5f0` (best compiled draft 11228/10948 bytes, frame 0x270 vs 0x278); it stays linked from the delink.

- M1-T993: match all eight ScanVisor drawing, refresh and interaction functions in `src/ScanVisor.c`, including `func_020a4a70` at 100% via typed integer-to-float conversion helpers.
- M2-T1104: match NitroSDK `OS_Terminate` and `MI_SetWramBank` in `sdk_02007444.c`; `OSi_AlarmHandler` and `OS_EnableInterrupts` stay on the hard list as assembly-only bodies (See DEC-558).
- M1-T1143: document the kind-0 list input callback `func_020bda18` on the hard list in `game/unit_020bd5f0` (best objdiff 98.87% at 6180/6184 bytes); it stays linked from the delink.
- M2-T856: Match `NNS_SndArcSetup` (`func_0202b1a4`) in `libs/unknown/lib_0202b124.c`, which reads the archive header and loads the info, FAT and optional symbol blocks.
- M1-T1142: document the kind-0 list draw callback `func_020bfddc` on the hard list in `game/unit_020bd5f0` (best objdiff 96.14% at 3704/3712 bytes); it stays linked from the delink.
- M2-T855: Match eight NitroSystem sound helpers in `libs/unknown/lib_0202b124.c` (archive file read, heap load-state, group and bank loaders, StartSeqArc, LoadSingleWave, stream main and LoadWaveArcTable).
- M2-T828 matches `OS_SetThreadPriority`, `OS_Sleep`, `OS_SendMessage`, `OS_ReceiveMessage`, `OS_JamMessage` and `OS_LockMutex` in NitroSDK `sdk_02005c80.c`; `OSi_ExceptionHandler` and `OSi_SetExContext` join the hard list (See DEC-557).
- M2-T827 matches `OS_WakeupThread`, `OS_FreeToHeap`, `OS_InitArenaEx`, `OS_InitException` and `OSi_InsertLinkToQueue` in NitroSDK `sdk_02005c80.c`; `OS_GetLockID`, `OS_InitContext` and the `OSi_DisplayExContext` final-ROM inline-asm body join the hard list.
- M2-T865: Match the CRI ADX coefficient calculator and loop-record header reader in `libs/CRI/cri_0207adc4.c`; four decoder-side functions are on the doc's hard list.
- M2-T847: Match five CRI work-record and slot routines (record creation/teardown, slot update/opening and channel value setter) in `cri_0207dc1c.c`.
- M2-T834: match `func_0204d7d8` in `libs/unknown/lib_0204d1bc.c` (the two-argument-predicate slot scan); the 4256-byte condition evaluator `func_0204d938` is documented on the hard list (literal-pool placement differs).
- Document the ARM9 context-save relocation and clarify that unlocking a mutex wakes waiters without assigning a new owner.
- Correct the return type of the delinked NitroSDK `OS_SaveContext` and document its direct and resumed return values.
- M2-T826 matches `OS_Init`, `OS_SleepThread`, `OSi_RemoveSpecifiedLinkFromQueue`, `OSi_InsertThreadToList`, `OSi_ExitThread_ArgSpecified`, `OSi_ExitThread_Destroy` and `OS_UnlockMutex` in NitroSDK `sdk_02005c80.c`; `OS_SaveContext` joins the hard list as an assembly-only register-frame save.
- M2-T815: Match six text-object helpers in `libs/unknown/lib_02060014.c`, including the page command handler. The page scanner remains on the hard list.
- M2-T760: Match NitroSDK command flushing, wave archive assignment, instrument iteration and PXI FIFO initialization. Keep the typed iterator declaration local for compatibility with the sound bank loader.
- M2-T783: Match five NitroSDK CARD backup identification, stream request, DMA eligibility and request helpers in `libs/NitroSDK/sdk_0200f064.c`.
- MSL: matched the cosine kernel, ldexp, decimal power-of-two and decimal
  subtraction (`__minus_dec`) routines in `libs/MSL/msl_02017850.c` (M2-T1102);
  the sine kernel and three hand-written runtime routines stay delinked.
- M2-T626: match the CRI stream/header, frame, channel-drain and work-area routines `func_0207ca2c`, `func_0207ccb0`, `func_0207cd80`, `func_0207d190`, `func_0207d40c`, `func_0207d478`, `func_0207d5a8` and `func_0207d6c4` in `libs/CRI/cri_0207ca2c.c`.
- M2-T712: match the CRI 02085b80 provider completion callback, sample-rate/format mapper and buffer-space accounting helper; document the deferred 1668-byte decoder.
- M2-T344: match five registration, request and packed-record expansion helpers
  in `libs/unknown/lib_020b8ac8.c` at 100% objdiff.

- M2-T323: match the 0205f70c creation thunk, pixel copier, full 792-byte text renderer and polling callback in `libs/unknown/lib_0205f70c.c`, with the borrowed renderer state view in `include/libs/unknown/lib_0205f70c.h`.
- M2-T1070: match eight more `libs/unknown/lib_02061798` text-library helpers (vector append, buffer append, state switch, text measurement, glyph metrics, object cleanup, formatted glyph conversion and message state) at 100% objdiff.
- M2-T245: record explicit RL/LZ scratch objdiff percentages and selective-store
  compiler probes; the two reader matches remain unresolved.
- M2-T245: document mwccarm's byte-store replacement option and fresh RL/LZ
  reader probes; both readers remain unmatched and delinked.
- Matched eight more `libs/unknown/lib_02061798` functions (text setup, skip and count helpers, transition countdowns; M2-T1068).
- M2-T1069: match the text-library record registration, setup dispatch, packed text counter, render-state reset, strip draw, state update and flag-application helpers at 100% objdiff.
- M2-T1067: match eight text-library registry, update, status, fade-quad and
  message helpers at 100% objdiff.
- M2-T1101: match six MSL functions in `libs/MSL/msl_02017850.c` (cosine, sine, floor, log10, `__timesdec`, `__num2dec_internal`); `func_0201d8c4` (`_dsqrt`) and `_fadd` remain unmatched hand-written runtime assembly on the hard list, with typed prototypes and DEC-552 recording the compiler/config blockers.
- M2-T1066: match seven text-library lookup, letter conversion and state helpers
  at 100% objdiff; verify the full 96-byte `func_02062208` candidate against the
  ROM, and keep the eight-function goal blocked on the documented human-owned
  symbol split that stores its unreachable epilogue as `func_02062264`.
- M2-T1004: match the NitroSDK `sdk_0200a528.c` FS fast-open command/file open, async command walker, archive async-end handler, read-file core and overlay image loader, plus the overlay digest comparison and Hash2 HMAC wrapper.
- M2-T1003: match the NitroSDK `sdk_0200a528.c` release-command/archive/path and ROM-archive helpers, file seek/load-archive/overlay-load helpers, packed-name/string compare and SHA-1 reset; document `func_0200c570` on the hard list for its duplicate same-symbol literal relocation.
- M1-T932 records the ten differing instructions in the resource initializer and confirms the other seven matches.
- M1-T932 follow-up: search scoped optimizer settings, compiler versions, declaration/scope permutations and loop/alias forms for the remaining initializer register permutation; document the closest `opt_lifetimes off` reproducer on the hard list.
- M1-T932 attempt 3: remove the inherited nonmatching initializer candidate and document the unresolved r7/r9 allocation difference after further reconstruction experiments.
- M1-T932 attempt 2: fix the teardown decision reference to DEC-539; recheck initializer variants (best 99.60%, still deferred).
- M1-T932: retain seven exact matches in `game/unit_020c855c`, including the selector callback; document the initializer’s 99.60% scratch candidate and remaining register allocation difference.
- M1-T1121: retain exact matches for `func_02031758` and `func_02032fb8`; `func_02030e80`, `func_020343ec`, `func_02033400` and `func_0203229c` remain omitted on the hard list. Whitespace compaction keeps the TU at 2960 lines, within the 3000-line policy limit.
- M1-T1085: matched 2 of 4 functions in `game/unit_020aa118` (`func_020ae550`
  and `func_020aadcc` at 100% objdiff); `func_020adb30` and `func_020ab97c`
  remain on the hard list pending a compiler service-pack decision (their
  fixed-point codegen needs mwccarm 2.0/sp2p2+ while the build pins sp1p5).
- M2-T955: match the ACSSVR_Init and ACSSVR_CreatSnd bodies, the entry reset, the slot start and the ACSFDR record step in `libs/CRI/cri_0208aba0.c`.
- M2-T943: match the NitroSystem G3D resource default setup and joint SRT result evaluator plus the whole-frame and fixed-point joint rotation track evaluators in `libs/NitroSDK/sdk_0202546c.c`.
- M2-T942: match seven more NitroSystem G3D routines in `libs/NitroSDK/sdk_0202546c.c`: dictionary lookup by name (data and index), the joint translation/scale track evaluators, the packed rotation-record decoder and the material-color channel evaluator; `getMdlRot_` (`func_02025ea0`) remains on the hard list at 99.23% for a register-allocation permutation.
- M2-T954: match the ACSSVR_Finish, ACSSND_AttachAhx/DetachAhx and ACSSND_ApplyAllVol bodies, the ACSFDR record reset and the five internal start/command/slot dispatch helpers in `libs/CRI/cri_0208aba0.c`.
- M2-T921: Match the last three `libs/unknown/lib_02049bac.c` functions: the state-adjusted record count, the work wait-state machine (with typed +0x1c timer and +0x38/+0x3c callbacks) and the cell-visit recorder (with the context's row-count tables).
- M2-T920: Match eight more `libs/unknown/lib_02049bac.c` helpers: the record-count adjuster, the state-block installer, the packed-field query/clear pair, the entry transient reset, the seen-cell bitmap marker and the context re-arm. The entry now embeds the 27-record count table, the 12-byte state block and 48-byte blocks; the context gained its bitmaps and reset blocks. The mode-to-result mapper `func_0204ace4` also matches (a single `flag6 != 0 || flag4 == 0` test).
- M2-T798: Match the eight-track initializer, transform record search and two interpolation updates in NitroSDK sdk_0205c3fc.
- M2-T797: match all eight NitroSDK 0205c3fc sprite-submission wrappers and interpolation-track helpers (angle/scale forwarding, primary/secondary track publication, kind transitions, mask-selected payload caching) and extend the borrowed work layout to eight tracks plus the +0x120 point pairs.
- M2-T639: match quad submission, rectangle drawing and display ID range selection and allocation in `sdk_020572f8`.
- M2-T638: match eight camera projection, selection, display-reset and range-record helpers in `libs/NitroSDK/sdk_020572f8.c`.
- M2-T234: match the NitroSDK 2x2/3x3/4x3 scale-apply and 3x3 vector-multiply
  helpers in `libs/NitroSDK/sdk_02000d60.c` from the public FX matrix sources.
- M2-T233: match the NitroSDK 2x2 and X-axis 3x3 rotation helpers and document
  the compiled sizes of six unmatched matrix helpers on the hard list.
- M2-T1055: re-verify the qsort candidate at 97.70% (85/87), record the
  toolchain/pragma sweep showing the 356-byte function cannot be reduced to
  the 348-byte symbol, and keep the card incomplete pending the protected
  symbol-boundary and table-symbol handoff.
- M2-T1002: match the NitroSDK `sdk_0200a528.c` synchronous-command dispatcher, archive name lookup, path-to-file-id resolver, direct/fast file open, file cancel, card-read callback and overlay unload helpers.
- Matched both screen initializers, the ID-range collector and the kind-3 message callback in `game/unit_020bd5f0` (M1-T1140). Four callbacks remain on the hard list.
- M2-T968: match the NitroSDK 02058a1c layer-sized and bounds-based descriptor submits, the vertex-table reset and the canvas fill in `libs/NitroSDK/sdk_02058a1c.c`; the plot and three blit helpers are on the doc's hard list.
- M2-T967: match the NitroSDK 02058a1c scaled-value step, the two matrix-bracketed descriptor submits, the record halfword selector, the halfword table lookup/insert, the guarded text forwarder, the packed texel reader and the pool-record binder in `libs/NitroSDK/sdk_02058a1c.c`.
- M2-T953: match the ACSSND Pause/SetOutVol bodies, the provider owner update and per-entry update, the entry teardown, the slot re-arm, the play-slot advance and the ACSFDR record configure in `libs/CRI/cri_0208aba0.c`.
- M2-T966: match the NitroSDK 02058a1c descriptor prefix writers, animation-link release, scaled-value clamp, provider packet submit, free pool-record scan, transfer binder and path-separator append in `libs/NitroSDK/sdk_02058a1c.c`.
- M2-T952: match the ACSSND StartFname/Stop/GetStat/GetAdxt/GetAixp bodies, the all-slots-idle query, ACSFDR_Create and the sample-step helper in `libs/CRI/cri_0208aba0.c`.
- M2-T919: Match eight more `libs/unknown/lib_02049bac.c` helpers: the selector ratio query, the mode-gated state reset, the packed-field setter/clear pair, the mode acceptance predicate, the mode-zero increment validator, the ranked six-id scan and the source-rebuild wrapper.
- M2-T918: Match eight more `libs/unknown/lib_02049bac.c` helpers: the table +4 lookup, the flag-5/state predicate, the entry reset, the resource-work init/release pair, the allocation replacement, the context-mode-2 dispatch and the origin-relative coordinate forwarder. The entry now embeds the 64-byte resource work at +0x294 and the global context has a typed prefix.
- M2-T917: Match eight more `libs/unknown/lib_02049bac.c` helpers: the 27-entry table lookup, the indexed flag-bit clear, the mode-one limit store/resolve pair, the mode-one and mode-zero increment wrappers, the MTBL key lookup and the global-context state predicate.
- M2-T941: match eight more NitroSystem G3D routines in `libs/NitroSDK/sdk_0202546c.c`: resource default release, NSBCA/NSBMA animation-object initialization, the model translation/scale fallbacks, the interpolated joint translation track and the material-color/alpha track evaluators.
- M2-T916: Match eight more `libs/unknown/lib_02049bac.c` helpers: the state-6 value predicate, the clamped table lookup, the six-ID scan, the indexed flag-bit test, the two-block clear, the mode-one bound check, the CampStatus kind/tier fallback and the header installation.
- M2-T890: Match the work-area release wrapper, five guarded predicates, the 0/0x80/0x100 selector and the version-logging builder in `sdk_0208e1f0.c`.
- M2-T864: Match the CRI ADX header readers, decoder dispatcher, decimal formatter, stage runner and ADXT init/finish in `libs/CRI/cri_0207adc4.c`.
- M2-T825 matches scheduler enable, thread removal and exit, and mutex release in NitroSDK. Two assembly-only routines (context restore and cache flush) and two unmatched C routines (lock-ID release and scheduler disable) remain on the hard list.
- M2-T824: match six more NitroSDK `sdk_02005c80.c` thread/heap helpers: `OSi_RemoveLinkFromQueue`, `OSi_RemoveMutexLinkFromQueue`, `OS_WakeupThreadDirect`, `OS_SelectThread`, `OS_SetSwitchThreadCallback` and `DLExtract`; document `DC_FlushRange` and `DC_StoreAll` on the hard list.
- M2-T854: Match NitroSystem sound heap clear, sequence/wave-archive/file loaders, single-wave loading, archive player setup/start and archive-stream force-stop helpers in `libs/unknown/lib_0202b124.c`.
- M2-T789: Match NitroSDK affine inversion, 4x3 and 4x4 matrix multiplication and orthographic projection in `sdk_0200101c.c`.
- M2-T782: Match eight NitroSDK CARD initialization, backup stream, ROM read, DMA and removal routines in `sdk_0200f064.c`.
- M2-T781: match eight NitroSDK CARD lock, ROM command/DMA/ID, init and pull-out helpers in `libs/NitroSDK/sdk_0200f064.c`.
- M2-T759: Match NitroSDK timer stop, command allocation/wait, PXI init/send, shared-work initialization with local and global variables set to -1, channel-volume lookup and bank teardown in `sdk_020090c4.c`.
- M2-T728: match the display-frame helpers `func_02051c2c`, `func_02051fb8`, `func_02052198` and `func_02052738` in `libs/NitroSDK/sdk_020519e8.c` at 100% objdiff.
- M2-T705: match the CRI descriptor-return helper `func_02081da4` in `cri_020815b0.c` at 100% objdiff.
- M2-T704: match all eight CRI pool, mode-buffer, registration and registration-clear helpers in `cri_020815b0.c` at 100% objdiff.
- M2-T637: match eight camera, display-record, fog and rectangle helpers in `libs/NitroSDK/sdk_020572f8.c`.
- M2-T1001: match the NitroSDK `sdk_0200a528.c` FS seek/read/write command helpers, archive and file initializers, file close, region clear after instruction and data cache invalidation and two-word file-id builder.
- M1-T566: Match the remaining seven non-comparator functions in `game/unit_02118b04` (completion percentage, flag re-evaluation, group count/collect) and add typed `Unk118b04Entry`/`Unk118b04Entry2` row views.
- M1-T565: Match seven resource 45 and work-bit functions in `game/unit_02118b04` and document the remaining comparator register mismatch.
- M1-T564: match `func_02118da0` (bitset test at work +0x0f) in `src/game/unit_02118b04.c` and verify the other seven listed functions at 100%; `Unk118b04_Unk_118ba8`/`_118e50` bodies tidied without raw-offset casts.
- Verified all eight M1-T563 game/unit_02118b04 functions at 100% objdiff; documented typed call contracts, table offsets, and the entry-key null result.
- M2-T951: match the provider index-query wrapper, both callback dispatchers, the slot/state reset, the pause/count queries and the slot removal/allocation helpers in `libs/CRI/cri_0208aba0.c`.
- M2-T950: match the five provider setter wrappers, the provider query wrapper, the record re-sample/reset routine and the null-checked per-frame restart callback in `libs/CRI/cri_0208aba0.c`.
- M2-T1000: match the NitroSDK `sdk_0200a528.c` cursor reset, two buffer copy wrappers, paired word setter, one-shot filesystem initializer guard, card-mode dispatch wrapper and the two shared-state accessors.
- M2-T949: match the six provider lock-pair wrappers, the null-checked +0xdc handler dispatch and the voice work-area release helper in `libs/CRI/cri_0208aba0.c`.
- M2-T999: match the NitroSDK copy/release wrappers, blocking and non-blocking read forwarders, and dispatch-table constant entries in `libs/NitroSDK/sdk_0200a528.c`.
- M2-T948: match the provider queue predicate, the entry/record reset wrappers, the playback wrapper, the running-total adder, the record length/sample setter and the second callback-triple setter in `libs/CRI/cri_0208aba0.c`.
- M2-T947: match the provider query thunks, the no-argument lock/unlock thunks, the error-logger thunk, the two-counter clear and the callback-triple setter in `libs/CRI/cri_0208aba0.c`.
- M2-T946: match the eight provider-forwarding interworking tail-call thunks (`func_0208ac4c` through `func_0208ad94`) in `libs/CRI/cri_0208aba0.c`.
- M2-T965: match the NitroSDK 02058a1c free-slot scans, object prefix initializer, table slot clear/scan, allocation release, pool record accessor/resizer and length-offset helper in `libs/NitroSDK/sdk_02058a1c.c`.
- M2-T945: match the two remaining provider word setters, the provider byte-flag setter, the record status-byte/word accessors and the three interworking tail-call thunks in `libs/CRI/cri_0208aba0.c`.
- M2-T964: match the NitroSDK 02058a1c state word copy/store helpers, 24-byte entry indexers, three-word state fill, 12-byte record selector and the two bulk copy/fill tail-calls in `libs/NitroSDK/sdk_02058a1c.c`.
- M2-T963: match the NitroSDK 02058a1c pool header/record accessors, three-word result setter, path-buffer getter and state word stores in `libs/NitroSDK/sdk_02058a1c.c`.
- M2-T944: match the CRI 0208aba0 lock/unlock brackets, process-state voice pointer getter, provider state accessors and three provider word setters.
- M2-T915: Match the axis negation, indexed flag bit, entry-state predicate, mode/flag resets, state-slot clear, named script selection and resource release helpers in `libs/unknown/lib_02049bac.c`.
- M2-T914: Match eight entry, ratio, directory lookup and context helpers in `libs/unknown/lib_02049bac.c`.
- M2-T913: Match the alternate position setter, four record halfword queries, an entry flag clear and two context helpers in `libs/unknown/lib_02049bac.c`.
- M2-T940: match eight NitroSystem G3D resource-block, model, texture/palette-name, track-data and frame-value accessors plus the clamped SRT frame dispatch in `libs/NitroSDK/sdk_0202546c.c`.
- M2-T912: Match three coordinate-pair setters, the position-vector setter and four record field queries in `libs/unknown/lib_02049bac.c`.
- M2-T911: Match three coordinate copies, four entry queries and the global flag setter in `libs/unknown/lib_02049bac.c`.
- M2-T910: match the coordinate-pair copy, three null-safe state accessors, the two inner-work forwarders and the two work initializers in `libs/unknown/lib_02049bac.c`.
- M2-T909: match four entry and resource accessors and four forwarding functions in `libs/unknown/lib_02049bac.c`.
- M2-T889: Match the VRAM selector, five null-safe accessors and two cleanup wrappers in `sdk_0208e1f0.c`.
- M2-T888: Match five forwarding thunks, two release wrappers and the two-slot accessor in `sdk_0208e1f0.c`.
- M2-T887: Match the NitroSDK work-area accessor, heap allocation/release thunks, CRI teardown thunk and empty operation in `libs/NitroSDK/sdk_0208e1f0.c`.
- M2-T863: Match eight CRI routines for header parsing, message reporting, decimal formatting and shared work area management.
- M2-T862: Match the CRI nesting counter, buffer clears, hook wrappers and the dual-callback dispatcher in `libs/CRI/cri_0207adc4.c`.
- M2-T861: Match eight CRI hooks and callback adapters in `libs/CRI/cri_0207adc4.c`.
- M2-T853: Match NitroSystem sound archive init, sound heap create/alloc, the four file loaders and the stream command purge in `libs/unknown/lib_0202b124.c`.
- M2-T852: Match NitroSystem archive info-table getters, sequence-archive loading, and sound archive stream-player shutdown helpers in `libs/unknown/lib_0202b124.c`.
- M2-T851: Match eight NitroSystem sound heap, archive disposal, wave, table lookup and fader routines in `libs/unknown/lib_0202b124.c`.
- M2-T850: Match eight NitroSystem sound archive file-size/address getters, seq/bank dispose callbacks, fader set, stream-user release, flag reset and locked list-append helpers in `libs/unknown/lib_0202b124.c`.
- M2-T849: Match eight NitroSystem sound archive, heap, wave table disposal and fade helpers in `libs/unknown/lib_0202b124.c`.
- M2-T846: Match eight CRI handle routines (block-count setup, slot scan, restart/stop, service pass, resume position) in `cri_0207dc1c.c`.
- M2-T848: match eight NitroSystem sound-archive current/load-block-size, dispose-callback and sound-heap destroy/section-init helpers in `libs/unknown/lib_0202b124.c`.
- M2-T845: Match eight CRI routines for slot setup, state transitions, polling, work dispatch and provider access in `cri_0207dc1c.c`.
- M2-T844: Match eight CRI slot reset/update routines and three-argument lock wrappers in `cri_0207dc1c.c`.
- M2-T843: Match eight CRI lock wrappers and signed-field getters for objects and work state in `cri_0207dc1c.c`.
- M2-T842: Match eight CRI helpers for guarded slot and work operations, buffer setup and callback dispatch in `cri_0207dc1c.c`.
- M2-T840: match eight more CRI slot store/scan, lock-thunk and published-state helpers in `cri_0207dc1c.c`.
- M2-T839: match eight CRI slot access, guard, callback and state helpers in `cri_0207dc1c.c`.
- M2-T823: match six more NitroSDK `sdk_02005c80.c` helpers: `OS_UnlockCartridge`/`OS_TryLockCartridge`, `OS_ExitThread`, `OSi_SleepAlarmCallback` and the held-mutex queue helpers `OSi_EnqueueTail`/`OSi_DequeueItem`; document `IC_InvalidateRange` and `OSi_WaitVCount0` on the hard list.
- M2-T833: match the final eight `libs/unknown/lib_0204d1bc.c` helpers: the ten-slot average/count/ratio scans, the state byte-table compare, the six-id entry flag and five-bit queries, and the filtered predicate/id-group slot scans.
- M2-T832: match the last eight targeted `libs/unknown/lib_0204d1bc.c` helpers: the context state setter, the 20-entry argument-type map, the shared entry-type selector and its 0/2 and not-1/3/4 predicates, two bound comparisons and the CampStatus kind compare.
- M2-T822: match six more NitroSDK `sdk_02005c80.c` helpers: `OS_TryLockCard`/`OS_UnlockCard`, `OSi_GetUnusedThreadId`, `OS_RescheduleThread`, the final-ROM `OS_GetConsoleType` and `OS_InitMutex`; document `DC_InvalidateRange`/`DC_StoreRange` on the hard list.
- M2-T821: match NitroSDK cartridge/card bus allocate/free helpers (EXMEMCNT) and `OS_SetArenaLo` in `libs/NitroSDK/sdk_02005c80.c`; document two CP15 functions and one hand-written call sequence on the hard list.
- M2-T831: match eight more `libs/unknown/lib_0204d1bc.c` selection helpers: the table-mapped entry-selector query and its sign/equality predicates, the +0x1d8 halfword compare, the scaled-bound comparisons and the direct selector predicate.
- M2-T830: match the first eight `libs/unknown/lib_0204d1bc.c` selection helpers: the context +0xa1c word setter/getter, four type-selector tail calls into `func_0204d2f0` and two forwarding thunks into the 02049998 record tests.
- M2-T820: match NitroSDK `OSi_IdleThreadProc`, `OS_GetArenaHi`, `OS_GetArenaLo` and `OS_SetArenaHi` in `libs/NitroSDK/sdk_02005c80.c`; document four CP15-only cache/protection-unit functions on the hard list.
- M2-T819: match four NitroSDK spin-lock owner, thread priority/destructor and final-ROM emulator helpers in `libs/NitroSDK/sdk_02005c80.c`; document the four CP15 and fixed-register thunk functions on the hard list.
- libs/CRI/cri_020881d0: matched synthesis window phases 7-14 (func_02088ddc..func_02089664).
- M2-T816: match the CRI synthesis step `func_020898d4` and synthesis-window phases 0-6 in `libs/CRI/cri_020881d0.c`.
- M2-T814: match eight text-align draw, handle create, cell span, record allocate/unlink, slot tick/callback and packed-key helpers in `libs/unknown/lib_02060014.c`.
- M2-T813: match eight template-create, pair-compare, rect-fill, clipped-text-draw, record release/unlink, child-attach and child-count helpers in `libs/unknown/lib_02060014.c`.
- M2-T796: match six more NitroSDK 0205c3fc helpers (state switches, configuration rerun, record stepping by bound and kind) and extend the borrowed work/record layout. `func_0205cadc` and `func_0205cb38` are on the hard list.
- M2-T812: match eight slot-table reset/lookup, child-insert, record-release and packed-handle resolution helpers in `libs/unknown/lib_02060014.c`.
- M2-T811: match eight handle-release, sibling-list insert, chained-release, slot reset and packed-word helpers in `libs/unknown/lib_02060014.c`.
- M2-T810: match eight object-record header/public-pointer offset, slot-table callback/destroy loop and word-difference helpers in `libs/unknown/lib_02060014.c`.
- M2-T795: match eight small NitroSDK 0205c3fc work-configuration, state-word and indexed-record accessors, with the borrowed work layout documented.
- M2-T780 matches eight NitroSDK CARD routines for task dispatch, waiting, unlocking and FIFO communication.
- M2-T779: match eight CARD-provider status, flag and lock wrappers in `libs/NitroSDK/sdk_0200f064.c`: four shared-record field getters, two flag queries, a null-check termination and a lock-plus-forward routine.
- M2-T787 matches six NitroSDK fixed-point division, reciprocal and square-root helpers in `sdk_0200101c.c`.
- M2-T788 matches eight NitroSDK vector, matrix, perspective and arctangent routines in `sdk_0200101c.c` (`VEC_DotProduct`, `VEC_Mag`, `VEC_CrossProduct`, `VEC_Normalize`, `MTX_LookAt`, perspective builder, `FX_GetDivResult` and `FX_Atan2Idx`).
- M2-T778: match eight CARD-style wrappers in `libs/NitroSDK/sdk_0200f064.c`: two word getters, a setter, a lock-target thunk, three wait/poll tail calls and an accessor-address getter.
- M2-T758 matches eight NitroSDK helpers for PCM setup, sound commands, alarms, wave archive teardown and PXI callback registration.
- M2-T757: Match NitroSDK SND_Init, command-list push/count, wave-data address and alarm setup/handler helpers in `sdk_020090c4.c`.
- M2-T756: Match eight NitroSDK sound channel-volume, output-selector, player-parameter, current-tag, FIFO-retry, alarm-init and shared-work status helpers in `sdk_020090c4.c`.
- M2-T755: Match eight NitroSDK sound command, alarm, instrument cursor and PXI helpers in `sdk_020090c4.c`.
- M2-T754: match eight fixed-command wrappers around `func_02009578` (commands 1, 3, 4, 21, 26, 27, 30, 31) in `libs/NitroSDK/sdk_020090c4.c`.
- M2-T753: match the NitroSDK sound-player volume/channel-priority command wrappers, queue lock/unlock helpers, list-count query, entry-count getter and PXI setup thunk in `libs/NitroSDK/sdk_020090c4.c`.
- M2-T736: Match NitroSDK tick availability, timer-zero reads and alarm initialization in `sdk_02007444.c`.
- M2-T734 matched eight CRI 0207f504 source-open, provider-callback and stream-feed routines in `cri_0207f504.c`.
- M2-T733 matched eight CRI 0207f504 path, format, state-dispatch and completion routines in `cri_0207f504.c`.
- M2-T732 matched eight CRI player routines covering queries, state changes and source setup in `cri_0207f504.c`.

- Match eight sdk_020519e8 display, frame update, fade, OAM and file-load helpers.
- M2-T711: Match eight more CRI 02085b80 helpers for record allocation, playback and circular-buffer accounting.
- Match eight CRI player routines for setup, slot allocation, release, flags, rate and pan.
- Match eight more CRI 02084384 slot, child, callback and lifecycle helpers.
- Match eight more 020519e8 file-context, state, color and drawing helpers.

- Match eight additional sdk_020519e8 state, display and update helpers (M2-T725).
- M2-T714: match eight CRI 02084384 flag, provider-query and global-state helpers at 100% objdiff.
- M2-T703: type CRI message callback registration and calls without function-pointer casts.
- M2-T703: match eight CRI object validation/reset, table initialization, nesting exit and message callback helpers at 100% objdiff.
- M2-T724: match eight state, default-argument, color-update and brightness wrappers in `libs/NitroSDK/sdk_020519e8.c`.
- M2-T713: match eight CRI 02084384 forwarding, no-op, state-query and field-store helpers.

- Match eight CRI 02085b80 pool, lifecycle, setting and IME-protected counter helpers.
- M2-T648: match the G2D playback-boundary handler; document four remaining animation/OAM hard functions.
- M2-T673: match seven packet I/O, initialization and asynchronous record polling functions in `sdk_020504a4.c`.
- M2-T702: match eight CRI validated queries, setter, buffer split and lifecycle helpers at 100% objdiff.

- Match NitroSDK PM multiword transactions, LCD power changes and sleep handling in C.
- M2-T701: match eight CRI protected forwarding and stack-message helpers in `cri_020815b0.c` at 100% objdiff.
- M2-T662: match eight PM initialization, FIFO callback, sleep/command submission, LED/backlight and power-off preparation functions at 100% objdiff.
- M2-T672: match eight record setup, aligned offset, packet I/O and lock lifecycle helpers in `sdk_020504a4.c`.
- M2-T700: match eight CRI query, setup, nesting-counter and protected word-pair helpers in `cri_020815b0.c` at 100% objdiff.
- M2-T647: match eight G2D palette/block loaders, relocation, controller initialization/restart and cache reset helpers at 100% objdiff.
- Matched eight additional sdk_020504a4 status, flag, callback and packet helpers.
- M2-T661: match PM wait policies, synchronous command and power-off helpers; verify append/delete sleep callbacks.
- M2-T699: match eight further CRI object-query and nested provider wrappers in `cri_020815b0.c` at 100% objdiff.
- M2-T698: match eight CRI message-forwarding and numeric-tag entry/exit wrappers in `cri_020815b0.c`.
- M2-T670: match eight SDK 020504a4 state queries, guarded provider wrappers, table membership, signed-byte checksum and buffer-clear helpers.
- M2-T646: match eight G2D cell/character bank, animation frame/reset and callback-record helpers at 100% objdiff.
- M2-T660: match PM synchronous LED/backlight, callback completion, power-off, amplifier, FIFO and LCD-power helpers; verify sleep-list execution.
- M2-T645: match eight animation controller bind/tick/refresh wrappers, frame-state setters, bank end-pointer and callback-record helpers in `libs/unknown/lib_020207dc.c`, with pokediamond G2D identities where the schedules agree.
- M2-T636: match eight record-field setters, a packed-byte store, a fog-disable guard, display-register writers and a clamped flag helper in `libs/NitroSDK/sdk_020572f8.c`.
- M2-T343: match eight script-result wrappers for selectors 3 and 5–11 in
  `libs/unknown/lib_020b8ac8.c` at 100% objdiff.
- M2-T342: match eight further command submission, registration and script-result
  wrappers in `libs/unknown/lib_020b8ac8.c` at 100% objdiff.
- M2-T335: match the guarded type-three queue constructor `func_0204f24c`
  with typed packed fields at 100% objdiff.
- M2-T334: match eight additional typed queue-record constructors in
  `libs/unknown/lib_0204f064.c` at 100% objdiff.
- M2-T092: reconstruct the five remaining script command wrappers for commands
  43–46 and 50 in `libs/unknown/lib_020b93cc.c`.
- M1-T939: verify six animation/key and manager functions at 100% objdiff;
  document the remaining mode-two callback scheduling blocker.
- M1-T938: implement both animation constructors in typed C, resolving the
  argument-load register mismatch; all eight requested functions now match at
  100% in objdiff.
- M1-T929: match both remaining ImageObj loading and layered-drawing functions at 100% objdiff; document their state, resource and fixed-point contracts.
- M1-T786: retain five grid/slot interaction matches; correct the helper provider declaration to `int` and defer `func_0204c804` after its explicit byte conversion reached 98.33%; document all three delink deferrals.
- M1-T928: match all eight ImageObj rectangle, resource-rebuild, draw, transition and singleton-loading functions at 100% objdiff; document typed contracts, instruction evidence and the pairwise id-load decision.
- M1-T1132: verify seven CampStatus page and handler matches, document each in
  `docs/functions/campstatus.md`, and record the `func_020d80cc` reconstruction
  attempt on the hard list; the 3220-byte combined unit page remains in the delink.
- Matched four M1-T558 `game/unit_020372ac` routines at 100% objdiff (including `func_020372ac` and `func_02037d50`), corrected the borrowed-body contract, and documented `func_020375c4` as a retained delink hard-list entry with its 53.66% attempted candidate.
- M1-T1131: match the CampStatus HP/MP display in typed C; verify six existing
  targets and document the initializer scheduling blocker on the hard list.
- M1-T1130: all eight CampStatus functions now match, including typed C for
  `func_020dd0a4`; documented the frame draws and opacity setup in `0d7680`.
- Matched all three M1-T552 `game/unit_020a5680` targets, including the `func_020a59f4` entry search; the TU no longer links that function from the delink.
- Documented the M1-T552 attempt 3 search reconstruction and remaining register-allocation blocker; the three-function card remains incomplete.
- Matched M1-T552 owner initialization and entry positioning (`func_020a587c`, `func_020a5e8c`) in `game/unit_020a5680`; the entry search remains on the documented hard list.

- M2-T224 follow-up: remove the inherited nonmatching chunk-helper candidate and record the unresolved sixth-function investigation.

- M2-T224: match all six stack and scanline-budgeted transfer-ring helpers in `sdk_0205bf18`.
- M2-T1055 review: correct DEC-541 and record the protected configuration handoff; card remains incomplete pending qsort and table-symbol validation.
- M2-T1055: match seven of eight targeted MSL functions, including public-source strcpy and unsigned 32/64-bit scanners; document the qsort split epilogue and character-table symbol prerequisite.
- M2-T341: match eight shared command accessors and script wrappers in `libs/unknown/lib_020b8ac8.c`.

- M2-T333: match eight 56-byte record initialization, submission and provider wrappers in `libs/unknown/lib_0204f064.c`.

- Reconstruct and document the eight M2-T091 script command wrappers in `libs/unknown/lib_020b93cc.c`.
- Correct M1-T1084 validation scope and document request masks, recovery duplication, and the zero-extended word store.

- Match six M1-T1084 request/node handlers in game/unit_020aa118; document two remaining register-allocation mismatches.

- Match five more game/unit_020aa118 request and node handlers; document three remaining hard functions (M1-T1083).
- M1-T1129: verify eight CampStatus matches, including ordered packed-state overrides, status drawing and resource teardown; move shared types/prototypes to `include/CampStatus.h` so each file stays under the size limit.
- Matched six M1-T1082 unit_020aa118 functions, typed the temporary-node helper, and documented two unresolved instruction differences.
- Investigated M1-T110 `func_021229b0` with 720 additional compiled candidates; documented the remaining request-call register mismatch and retained the original delink.

- Match all eight M1-T1081 functions in game/unit_020aa118, including temporary node processing, table selection and record flag handling.
- M2-T659: match the NitroSDK PM command lock, dummy result callback, LCD power query, sleep-callback list primitives and pre/post-sleep registration wrappers in `libs/NitroSDK/sdk_0200d9c0.c`.
- M2-T644: match eight 2D resource-bank index/relocation and animation callback-functor helpers in `libs/unknown/lib_020207dc.c`, with public pokediamond identities and the observed bank layout documented.
- M2-T625: match eight CRI 0207ca2c tail thunks, provider-value setter and player position/state update helpers.
- M2-T635: match eight display-state mode, record-field, rectangle and clamp helpers in `libs/NitroSDK/sdk_020572f8.c`.
- M2-T608: match eight CRI decode, pool-slot construction, record reset, counter query and ring-buffer range helpers in `cri_0208093c.c`.
- M2-T624: match eight CRI work-area accessor and setter helpers in `cri_0207ca2c.c`.
- M2-T594: match the CRI 0208995c state-two frame decode and 0x8000-tagged block parser in `cri_0208995c.c`.
- M2-T723: match eight FS-state getter/setter, path-helper and release-forwarding wrappers in `libs/NitroSDK/sdk_020519e8.c`.
- M2-T610: match the CRI 02087268 frame-start, frame-descriptor and playback-header helpers; document three remaining hard decode functions.
- M2-T731: match eight CRI player-record state, provider, source-path and locked-dispatch helpers in `cri_0207f504.c`.
- M2-T584: match the expanded-heap free-block splitter and region recycler in `libs/NitroSDK/sdk_0201fb28.c`.
- M2-T607: match eight CRI diagnostic reporting, record validation/getter, callback install, pool acquire/release and range-wrapper helpers in `cri_0208093c.c`.
- M2-T583: match eight NitroSystem list insertion/removal, heap registration, expanded-heap init/head/tail allocation and frame-heap head allocation helpers.
- M2-T606: match eight CRI record start/reset, slot-claim, field-read, callback-install and range-advance wrappers in `cri_0208093c.c`.
- M2-T598: match five CRI registration, request creation, release and numeric parameter helpers.
- M2-T588: match six display-configuration, buffer-publication and sprite-attribute helpers; document two remaining hard functions.
- M2-T582: match eight SDK interrupt/input initialization and NitroSystem list, expanded-heap free and frame-heap helpers.
- M2-T581: match eight NitroSystem heap creation/allocation, block insertion, frame reset/capacity and SDK flag/counter helpers.
- M2-T597: match eight CRI mode, size, teardown, slot lookup and guarded provider helpers.
- M2-T593: match eight CRI 0208995c global setup, work-area registration, bit-reader construction and big-endian header/record decoders.
- Match eight more CRI 0208995c reset, setup, release and byte-range helpers (M2-T592).
- M2-T587: match eight display, format-size, double-buffer, attribute-filter and upload helpers in `sdk_02056090.c`.
- M2-T596: match eight CRI channel setup, guarded dispatch, request and callback helpers.
- M2-T591: match eight CRI state dispatch, flag, clearing and field-transfer helpers.
- Match eight startup, list and NitroSystem heap helpers in `sdk_0201fb28`.
- M2-T586: match eight more display, work-record, buffer, arithmetic and attribute helpers in `sdk_02056090.c`.
- M2-T590: match eight CRI global-storage, child-player forwarding and request/parameter setters.
- M2-T574: match five NitroSDK GX setters for main BG/OBJ banks, BG extended palettes, textures and texture palettes.
- Match seven NITROCI path, archive parsing, open, seek and transfer helpers in `cri_02083954.c`.

- M2-T544: match six CRI provider registration, path parsing/resolution, open, query and setup functions in `cri_02082788.c`.
- M2-T585: match eight display-register, attribute, work-lookup and queue helpers in `sdk_02056090.c`.

- M2-T579: match eight NitroSystem list, heap reset/finalization and SDK release helpers.
- M2-T573: match seven NitroSDK GX VRAM bank helpers; document the deferred sub BG setter.

- M2-T534: match the six remaining NitroSystem sound initialization, heap creation, player allocation, frame update and shutdown helpers in `lib_02029de4.c`.
- M2-T518 retry: pass the stream value explicitly to the hexadecimal formatter and correct parser and validation documentation.

- M2-T518 retry: call the typed CRI header callback directly, removing its redundant function-pointer cast.
- M2-T518: match four CRI work-area reinitialisation, slot-claim, decode-output and ADX header-parsing functions in `cri_02079ea0.c`; document `func_02079f64` in the hard list because its table addresses have no symbols.
- M2-T543: match eight CRI registration, default-name, handle-hook and path-formatting wrappers in `cri_02082788.c`.

- M2-T523: match the NITROCI work-area init/clear, request poll, transfer step, operation dispatcher, record close/cancel and NitroFS file-size helpers in `cri_02083954.c`.
- M2-T542: add the CRI acquire, name-lookup, ASCII case-conversion, name-membership, slot search, name-copy, handle release and handle command helpers in `cri_02082788.c`.
- M2-T517: match eight CRI reset, position-report, header-validation and provider field-transfer helpers in `cri_02079ea0.c`.
- M2-T541: match eight CRI callback dispatch, registry, name-buffer, record-clear and reporting helpers in `cri_02082788.c`.

- M2-T522: match the NITROCI request error-callback pair, request-state advance and four null-safe record getters in `cri_02083954.c`.
- M2-T521: match eight CRI ADX player state forwarding thunks and the `data_021470e8` block getter in `cri_02083954.c`.
- M2-T513: match the MSL integer-to-string and hexadecimal-double formatters in `sdk_02012080.c`; document the deferred 64-bit formatter's runtime-symbol mismatch.
- M2-T516: match eight CRI registration-counter, callback-dispatch, null-safe byte/word query and stream-offset helpers in `cri_02079ea0.c`.
- M2-T530: match eight NitroSystem sound system, resource-manager and sequence-player helpers in `lib_02029de4.c`.
- M2-T531: match eight NitroSystem resource-manager alarm init/free, playable-count, handle-release and player volume/pause/priority helpers in `lib_02029de4.c`.
- M2-T532: match eight NitroSystem frame-update, sleep, channel-lock, alarm-alloc, player-stop/init and force-stop helpers in `lib_02029de4.c`.
- M2-T533: match eight NitroSystem sequence start/heap/priority-list helpers, the archive-sequence counting query and the player-heap dispose callback in `lib_02029de4.c`.

- M2-T520: match eight CRI ADX player forwarding thunks in `cri_02083954.c`, with the target call contracts documented.
- M2-T519: match eight CRI forwarding thunks, no-op/zero-return helpers and state word getters in `cri_02083954.c`.
- M2-T515: match eight CRI work-area query, callback-install, indexed-halfword and registration-block helpers in `cri_02079ea0.c`.
- M2-T514: match eight CRI work-area word, byte and halfword accessors in `cri_02079ea0.c`.
- M2-T491: match the two-engine BG setup pass and its per-slot mode/bitmap dispatchers in `sdk_020546d8.c`.
- M2-T511: match eight growth-curve, experience-consumption and level-table helpers in `lib_020b80c8.c`.
- M2-T512: match six growth-base expansion, area reset and level-up helpers in `lib_020b80c8.c`; document the deferred weighted-stat helper.

- M2-T609: match eight CRI player/frame accessor, frame-builder and blob-copy helpers in `cri_02087268.c`.
- M2-T589: match eight CRI 0208995c accessor, setter and setup-forwarding helpers; expose the borrowed handle layout.
- M2-T595: match eight CRI work-area registration, size-constant, register-update and callback-dispatch helpers in `cri_02079238.c`.

- M2-T605: match eight CRI record accessors, state reset, bss flag store and call-sequence wrappers in `cri_0208093c.c`.
- M2-T483: match eight NitroSystem texture upload, material binding and model-set binding/release helpers.

- M2-T490: match four BG control setters, a state initializer and two state comparators; document the deferred size-table helper.
- M2-T495: match eight NitroSDK shared-state, protected-read and forwarding helpers in `sdk_02010680.c`.
- M2-T496: match eight NitroSDK readiness, command-submission, event-callback and error-reporting helpers in `sdk_02010680.c`.
- M2-T497: match eight NitroSDK message-queue, command-packet, callback-table and provider-handshake helpers in `sdk_02010680.c`.
- M2-T498: match the remaining NitroSDK command-13 submission and priority-list insertion helpers in `sdk_02010680.c`.

- M2-T485: match eight background stride, transfer, dirty-buffer, page-selection and bounded pixel-write helpers in `sdk_020557c0.c`.
- M2-T486: match the remaining eight background update dispatch, pixel-write and tile-pointer helpers in `sdk_020557c0.c`.
- M2-T487: match the background size helper and the normal/extended palette upload and map-fill helpers in `sdk_020557c0.c`.

- M2-T489: match five BG control updates and three state initialization wrappers in sdk_020546d8.
- M2-T482: match eight NitroSystem texture/palette key, upload and model-binding release helpers.
- M2-T472: match NitroSDK asynchronous RTC time requests, FIFO completion handling and Gregorian weekday conversion.
- M2-T484: match eight background transfer wrappers, flag/update helpers and selector mappings in `sdk_020557c0.c`.

- M2-T478: match the MSL 16-bit string-length helper; document the deferred acos runtime-symbol mismatch.
- M2-T454: match WiFi state notifications, startup request and finalize dispatcher; reverify the heap initializer at 100%.

- Match CRI 0208539c position-update and selector-query helpers; document the deferred read helper.
- M2-T471: match seven NitroSDK RTC initialization, date, BCD and FIFO helpers; document the deferred assembly busy-wait.

- M2-T466: match the remaining four displacement/intensity task constructors, updater and effect dispatcher in `lib_020b78d8.c`.
- M2-T458: match the MSL printf conversion parser in `sdk_020118f8.c`; document its ASCII-table symbol prerequisite before C linking.
- M2-T453: reconstruct seven WiFi heap and connection callback helpers; document the deferred conditional-move match in `func_02053230`.

- M2-T462: match eight CRI table lookup, hexadecimal parsing, pool allocation and record sizing helpers in `cri_0208539c.c`.

- M2-T465: match eight more task-effect helpers, including float ramps, packed intensity, effect creation and object-ID filtering.
- Match eight more CRI 0208539c callback, record reset and field-access functions (M2-T461).
- M2-T452: match eight WiFi connection request, state-transition and event-callback helpers; document the borrowed event and connection fields.

- M2-T464: match eight task-effect callbacks in `lib_020b78d8.c`, including signed displacement updates and fifteen-step float completion.
- M2-T457: match eight locale wide-character conversion and byte-memory routines in `sdk_020118f8.c`.

- M2-T460: reconstruct eight CRI forwarding, callback registration, parser-result and record-clear helpers in `cri_0208539c.c`.
- M2-T451: correct the WiFi head/tail allocation wrappers and allocator declaration to return storage pointers.

- M2-T451: match the NitroWiFi `wifi_02052e68.c` buffer-group builder, heap-index save/restore pair, head/tail allocation wrappers, connection-state setter, event handler and state getter (nine functions at 100%).
- M2-T450: match six Mobiclip stream wrapper helpers (seek, read, block read, close, vtable dispatch, empty); document the deferred unrolled YUV blit.

- M2-T442: match the NitroSDK cartridge-presence probe (`CTRDG_IsExisting`) in `sdk_02010f98.c`; document the remaining cartridge module-info initializer on the hard list.
- M2-T433: match the CRI 02086b70 player initialiser, reset routine and compressed-header parser (`func_02086ea0`, `func_02086f98`, `func_0208706c`); document `func_02086c6c` and its unnamed tables on the hard list.
- M2-T441: match eight NitroSDK PXI/ARM7 bootstrap, WAITCNT readback, tag-13/17 callback and worker-start helpers in `sdk_02010f98.c`.
- M2-T430: match six CRI worker initialization, polling and shutdown functions; document the deferred mode/setup dispatcher.

- M2-T439: match six NitroSDK 3D init/stack-unwind/table-fill and orthographic matrix helpers; document the assembly-only 128-word FIFO filler.
- M2-T440: match eight NitroSDK boot-status probes, interrupt-state restore, BSS flag stores and WAITCNT update helpers in `sdk_02010f98.c`.
- M2-T413: match the `sdk_02056cac.c` main/sub OBJ palette upload (512-byte offset/count units; allocated bank mask selects extended or standard palettes) and slot-0 geometry reset; document the deferred eight-record initializer.
- M2-T438: match eight NitroSDK fog, clear-color, matrix readback, stack-level and camera/projection helpers.

- M2-T432: match the CRI 02086b70 volume/pan setters, library refcount pair and player reset/store helpers, completing the sixteen registry and player entry points of the unit.
- M2-T437: match eight NitroSDK blend, geometry matrix, FIFO drain and fog-table helpers.
- M2-T429: reconstruct eight CRI counter, callback and interrupt-related dispatch helpers in `cri_0208325c.c`.

- M2-T431: match the CRI 02086b70 halfword accessors, library-word getter/setter and four registry forwarding thunks.
- Match seven file/decompression wrappers in NitroSDK sdk_02051378; document the remaining whole-file loader.
- M2-T428: reconstruct eight CRI provider wrappers and shared-state accessors in `cri_0208325c.c`.
- M2-T422: match the request forwarder, group resolver and mode-based ID selector in `lib_0204e9d8`; document two deferred slot collectors.

- M2-T416: reconstruct eight NitroSDK file-context open/close/seek/read wrappers, the word-read and free thunks, the work byte-span accessor and the lazy read-buffer allocator in `libs/NitroSDK/sdk_02051378.c`.
- M2-T412: match eight transfer-queue, display-control and initialization helpers in `sdk_02056cac.c`.
- M2-T398: match background-record cleanup and dual-engine display/transform reset in `sdk_02054fb8.c`.
- M2-T411: match all eight NitroSDK touch-panel initialization, sampling and calibration functions.

- M2-T400: match six NitroSystem stream initialization, setup, volume, stop and wake helpers; document the deferred buffer callback.
- M2-T379: match five CRI voice assignment, path/timing, start and fade-update helpers; document the deferred teardown helper.

- M2-T409: match three input-mask queries and five state accessors in `sdk_020535cc.c`.
- M2-T410: match the input-record initializer, key updater with auto-repeat, another mask query, the one-hot key mapper and the `data_02160794` state machine in `sdk_020535cc.c`, completing the TU.

- M2-T397: match four background affine wrappers, affine callback dispatch and two mosaic setters; document the deferred display-plane helper.

- M2-T399: match seven NitroSystem stream channel, playback, alarm and sleep helpers; document the deferred volume setter.
- M2-T369: match the NitroSDK IRQ-handler lookup, including DMA and timer callback slots.
- M2-T396: match six background mosaic helpers and two indexed callback dispatchers in `sdk_02054fb8.c`.
- M2-T378: match eight CRI voice-record initialisation, release, query and master-volume helpers in `libs/NitroSDK/sdk_0208dc78.c`, adding `include/libs/NitroSDK/sdk_0208dc78.h`.

- M2-T332: match the IMA ADPCM state setter and nibble decoder plus the shop/menu selection refresh in `libs/unknown/lib_020909c8.c`, completing the translation unit, and document the register-allocation shaping in DEC-039.
- M2-T368: match six NitroSDK cleanup, transfer and IRQ callback registration helpers; document two deferred IRQ routines.
- M2-T395: reconstruct eight main/sub background-priority wrappers in matching C.

- M2-T365: match the FBIN stream copy pair, entry-offset walker and the four locator-based header/entry readers in `libs/unknown/lib_0205f1d8.c`, completing the translation unit.
- M2-T352: match both CRI 0207a8d0 request-bounding and result/row-shift helpers.

- M2-T367: match the eighth NitroSDK IRQ callback wrapper, IRQ queue initializer and three interrupt-mask helpers; document three deferred routines.

- M2-T366: reconstruct the NitroSDK return-only interrupt handler and seven indexed callback dispatcher wrappers in matching C.

- M2-T364: match the FBIN resource count/offset/table/payload accessors and the header/locator file helpers in `libs/unknown/lib_0205f1d8.c`, adding `include/libs/unknown/lib_0205f1d8.h`.
- Reconstructed six more CRI 0207a8d0 row-copy, child-state and callback helpers; documented two remaining instruction-order mismatches.
- M2-T345: match four text-work allocation, device forwarding, glyph copy and rectangle helpers; document the remaining parser on the hard list.

- Reconstructed the seven sdk_0205de1c indexed-object and record submission helpers in matching C.

- M2-T350: match eight CRI work-area accessors, state/release helpers and halfword row-shift copiers in `libs/CRI/cri_0207a8d0.c`.
- M2-T315: match four NitroSystem texture SRT scalar evaluation and material mapping/application functions in `sdk_020276f8.c`.
- M2-T321: match the CRI 100-byte slot initializer and second-range allocator, completing the C implementations in `libs/CRI/cri_0207d7e0.c`.

- M2-T327: match the record registration and selected-slot processing helpers in `libs/NitroSDK/sdk_0205ea18.c` (two functions).

- M2-T326: match five interpolation/state helpers in `libs/NitroSDK/sdk_0205ea18.c`; document three hard functions retained in the delink.
- M2-T320: match eight more CRI provider queries, pool reference/reset and slot-selection functions.

- M2-T319: match eight CRI provider wrappers and storage accessors in `libs/CRI/cri_0207d7e0.c`.

- M2-T305: match the CRI bit-reader refill, buffer-carve, availability, consumed-bits and end-of-stream helpers in `libs/CRI/cri_0208a5ac.c`, add `include/libs/CRI/cri_0208a5ac.h`, and document the two delinked functions (field read and sync scan) left on the hard list.
- M2-T304: match the eight touch-sample record, touch-edge query, rectangle hit-test and integer-distance helpers in `libs/NitroSDK/sdk_02053c08.c`, and add `include/libs/NitroSDK/sdk_02053c08.h`.
- M2-T295: match the stereo sample decoder and the one-shot CRI system initialiser in `libs/CRI/cri_0208d8e8.c`, completing the translation unit.
- M2-T294: match the two CRI work-area accessor pairs, the mixer buffer clear/get, the circular sample writer and the alloc/free/notification wrappers in `libs/CRI/cri_0208d8e8.c`.
- M2-T303: match the six remaining ACSVHL create/init/reset and fade-state entry points in `libs/CRI/cri_0208d1fc.c`, completing the translation unit.
- M2-T298: match the two empty NitroSDK startup hooks in `libs/NitroSDK/sdk_02000800.c` and document the five CP15/stack assembly startup functions left on the hard list.
- M2-T302: match the eight ACSVHL accessor, handle-release and state-byte helpers in `libs/CRI/cri_0208d1fc.c`, add `include/libs/CRI/cri_0208d1fc.h`, and document the remaining delinked functions of the unit.
- M2-T291: match the queue normalizer `func_02049620` and the 3-axis/packed-flag updater `func_0204980c` in `libs/unknown/lib_02049620.c`, completing the translation unit.
- M2-T289: match the six mode-driven navigation-state update helpers (mode initialiser, value clamp, single/step-2 increment and decrement with wrap) in `libs/unknown/lib_020ba90c.c`.
- M2-T286: match the six blocking/queued transfer and command-object helpers in `libs/NitroSDK/sdk_0205bbac.c`.
- M2-T290: match the queue scan, cursor accessors and fixed-stride slot clears in `libs/unknown/lib_02049620.c`, add `include/libs/unknown/lib_02049620.h`, and document the two still-delinked functions of that unit.
- M2-T288: match the eight remaining shared navigation-state helpers (init/reset, limit, saved value, last-entry tests and sound cue) in `libs/unknown/lib_020ba90c.c`, completing the translation unit.
- M2-T287: match the eight shared navigation-state accessors (state reset, flags, current value and provider) in `libs/unknown/lib_020ba90c.c`.
- M2-T275: match the decimal-digit counter, clamped linear interpolation and Q12 interpolator in `sdk_02050160.c`, add `include/libs/NitroSDK/sdk_02050160.h`, and document the still-delinked cubic Bezier evaluator with instruction-level evidence on the hard list.
- M2-T281: complete the NitroSDK GX unit by matching `GX_Init` and `GX_SetGraphicsMode` in `libs/NitroSDK/sdk_020026a0.c`.
- M2-T279: match the provider start-up/state pair and both single-bit cursor helpers in `libs/unknown/lib_0205ee84.c`, completing the translation unit.
- M2-T280: match the NitroSDK GX display helpers (V-blank enable, display on/off, sub BG mode, master brightness and GX state init) in `libs/NitroSDK/sdk_020026a0.c`.
- M2-T278: match the eight bit-stream allocation, copy, bit-write and bit-read helpers in `libs/unknown/lib_0205ee84.c`.
- M2-T272: match the CRI "RIFF" marker scan at 0208d5ac and the 16-bit sample crossfade at 0208d710 in `cri_0208d5ac.c`.
- M2-T277: match the `.cmp` path builder and resource parser in `libs/NitroSDK/sdk_0205dacc.c`.
- M2-T271: match the CRI string/format wrappers at 0208d674–0208d6fc and the zero-returning 0208d648 in `cri_0208d5ac.c`.
- M2-T276: match eight resource-record, entry-table, lookup and wrapper helpers in `libs/NitroSDK/sdk_0205dacc.c`.

- M2-T270: match and document eight more CRI no-op entry points at 0208d654–0208d670.
- M2-T259: match the bounded halfword copier and token-to-slot resolver in `sdk_0204f9d8`.

- M2-T245: cite the pinned public SDK source in the three matched initializers and reverify the remaining two-reader limitation.

- M2-T245 attempt 2: identify the public SDK assembly readers and document failed C swap-intrinsic probes; both readers remain unresolved.

- M2-T245: match the RL, LZ and Huffman streaming-context initializers in `sdk_02008dd4`; document the two delinked readers on the hard list, including compiler intrinsic availability probes.
- M2-T269: match and document eight CRI no-op entry points in `cri_0208d5ac.c`.
- M2-T258: match eight token, area-selector, slot and halfword-buffer helpers in `sdk_0204f9d8`.

- M2-T248: match the touch-panel FIFO callback; document the two math context assembly routines on the hard list.
- M2-T247: match six NitroSystem G3D animation allocation, initialization, chain and render attachment helpers.

- Reconstruct all seven CRI callback/state helpers in `cri_02087ef8.c`.
- M2-T242: match the SI3D texture SRT sender and general 3ds Max texture matrix constructor.

- M2-T240: match all five singleton setup, teardown, resource submission and object update wrappers in `lib_02048e90`.
- M2-T237: match the remaining eight provider, slot-allocation and level wrappers in `sdk_0205e53c`.

- M2-T235: match the NitroSystem frame texture search, initialization and reset routines plus the adjacent failure callback; document the allocator register-allocation mismatch.
- M2-T236: match eight shared-state and provider wrappers in `sdk_0205e53c`.

- M2-T230: match the three command payload wrappers at 0204f68c, 0204f6d8 and 0204f788.

- M2-T231: match seven SDK upload-state and bank-region helpers in `sdk_02053fd0`; the palette transfer dispatcher remains delinked.
- Match two SDK pair-state guard/advance helpers; document the remaining GX helper.
- M2-T229: reconstruct eight message submission wrappers in `libs/NitroSDK/sdk_0204f520.c`.

- M2-T221: match all eight resource-stack transfer, creation and release wrappers in `libs/NitroSDK/sdk_0205b900.c`.

- M2-T215: match eight more SDK table, byte-fill and borrowed-state helpers in `sdk_02052b58`.
- M2-T219: match four NitroSystem 3ds Max texture SRT helpers in `lib_02028d00`.

- M2-T214: match eight small NitroSDK state-block accessors and GX-port writers in `libs/NitroSDK/sdk_02052b58.c`.
- M2-T211: match the Maya texture-matrix identity constructor, the texture-SRT submission wrapper and the joint-SRT sender in `libs/unknown/lib_02028578.c` (`func_02028578`, `func_0202859c`, `func_020286e4`).
- M2-T210: match the NitroSDK sub-engine extended palette end/begin loaders and `GX_BeginLoadTex`/`GX_LoadTex` in `libs/NitroSDK/sdk_02005238.c` (`func_02005238`, `func_02005278`, `func_02005290`, `func_020052f4`, `func_02005334`, `func_02005390`).
- M2-T207: match the five script request wrappers (requests 120-124) and the shared-record ID/command builders `func_020ba73c`, `func_020ba78c` and `func_020ba838` in `lib_020ba678`.
- M2-T206: match the four 3ds Max texture-matrix constructors and submission wrapper in `lib_02028fa8` (`func_02028fa8`, `func_02029080`, `func_020290d0`, `func_020290f4`).
- M2-T204: match the NitroSystem texture/palette animation object init, texture/palette parameter writers and frame sampler in `libs/NitroSDK/sdk_02027b1c.c`.
- M2-T186: match six NitroSDK OS spin-lock/IRQ helpers in `sdk_02005a08`; OS_SetIrqStackChecker and OS_InitLock remain delinked and are documented on the hard list.
- M2-T198: match the 140-byte run-sorting helper `func_02049594` in `lib_02049398`, completing the TU.
- M2-T197: match the eight MTBL/TBL1 record lookup, battle-record forwarding, list reset/append and 56-byte record comparator helpers in `lib_02049398`.
- M2-T196: match the NitroSDK `G2x_SetBGyAffine_` background affine-register writer in `sdk_02003bb4`, completing the TU.
- M2-T195: match the eight NitroSDK main/sub BG0-BG3 character-base pointer helpers in `sdk_02003bb4`.
- M2-T193: match the NNS resource-name `Plt:` flag parser and the four palette-state helpers in `libs/NitroSDK/sdk_020580ec.c`.
- M2-T185: match the five NitroSystem sound capture state helpers in `lib_0202aeb0`.
- M2-T176: match the CRI record creation, handle creation/release and worker-state mapping functions in `libs/CRI/cri_0208cf94.c`.
- M2-T179: match `NNS_GfdAllocFrmPlttVram` (`func_02029c4c`) in `lib_02029b78`, completing the nine-function frame texture/palette VRAM manager TU.
- M2-T163: match the NitroSDK resource dictionary binder and two G3X projection/basis wrappers in `sdk_020585a8`.
- M2-T178: match the eight NitroSystem frame texture/palette VRAM manager functions in `lib_02029b78`.
- M2-T175: match the eight CRI record-reset, clamped-forwarding and handle-forwarding wrappers in `libs/CRI/cri_0208cf94.c`.
- M2-T174: match eight CRI handle-forwarding wrappers in `libs/CRI/cri_0208cf94.c`.
- M2-T161: match the three Maya texture-matrix specializations in `lib_02028100`.
- M2-T160: match the basic and Maya joint-scale/SRT routines in `lib_02027eac` (`func_02027eac`, `func_02027eec`, `func_02027fb0`).
- M2-T158: match the eight message-pump, byte-comparison, absolute-value, sorted-array search and single-byte locale conversion helpers in `sdk_020116a8`.
- M2-T154: match the TBB1 child-offset resolver `func_0204fd4c` in `sdk_0204fce8`.
- M2-T152: match the four XSI texture-matrix specializations in `lib_02029470`.
- M2-T133: match all seven graphics-bank, texture-capacity, geometry initialization and resource-lifetime wrappers.
- M2-T153: match eight TBB1/TBL1/MTBL resource lookup and index helpers in `sdk_0204fce8`.
- M2-T143: reconstruct six NitroSDK main/sub BG screen and character upload wrappers.

- M2-T142: match all six main/sub BG0–BG2 screen loaders in `sdk_0200496c`.
- M2-T140: match all seven setup and resource-table helpers in `lib_0204915c`.

- M2-T128: match compressed/fallback resource path construction and the owned `.gtan` resource wrapper in `sdk_0205c1c8`.
- M2-T132: match NitroSDK card DMA setup in `sdk_02008b9c`; document three hard decompression/unfilter routines.

- M2-T127: match seven resource-table and buffer lifetime helpers in `sdk_0205c1c8`; document the remaining table binder.
- Match NitroSystem joint blending, material SBC, node-description SBC, and cached envelope matrix mixing in sdk_020222d8; document the remaining projection-map mismatch.

- M2-T126: match both XSI texture-matrix constructors in `lib_0202923c`.

- M2-T123: match the remaining script request wrappers for codes 57 and 60 in `lib_020b95f0`.

- M2-T122: reconstruct eight script request wrappers for codes 51–56 and 58–59 in `lib_020b95f0`.
- Match eight more text-library font metric, state, and teardown functions (M2-T1065).

- M2-T121: match the startup wrapper `func_0204ffa8`; document the remaining two-coordinate distance helper as hard.

- M2-T1100: match MSL frexp, decimal equality/ordering and num2dec formatting helpers; document four remaining runtime or symbol-configuration hard cases.
- M2-T1064: match all eight font/text dispatch, lookup, teardown and state helpers, including the four-slot registry lookup.
- M2-T120: match eight MTBL index, random-stream and integer-power helpers in `libs/NitroSDK/sdk_0204ff30.c`.

- M2-T1099: match four MSL decimal and double-classification helpers in `libs/MSL/msl_02017850.c` (`func_0201ba78`, `func_0201bdc4`, `func_0201ce94`, `func_0201cf3c`); document `func_0201d458` and the `_dgeq`/`_dgr`/`_deq` flag-returning comparison primitives as hard hand-written assembly.
- M2-T112: match four NitroSDK sub-engine BG control setters and the free-block sort comparator in `libs/NitroSDK/sdk_02054284.c`; document the `func_02054294` free-block allocator as a hard register-allocation case.
- M2-T1063: match the font-registry reset, text-buffer init, slot release, device-state setter, singleton counter and three singleton state helpers in `libs/unknown/lib_02061798.c` (`func_02061798`, `func_02062a00`, `func_02063920`, `func_02063f54`, `func_020641c4`, `func_02065c80`, `func_02065ca8`, `func_02065cd0`).
- M2-T1028: match eight NitroSDK G3X command submission, state initialisation, render-state, texture, display-list, matrix, material and shape handlers in `libs/NitroSDK/sdk_020222d8.c` (`func_020252fc`, `func_020222d8`, `func_02022b3c`, `func_02022e6c`, `func_02024988`, `func_02024ad4`, `func_02023bc0`, `func_02023ec8`).
- M2-T111: match seven NitroSDK extended palette upload and bank helpers in `libs/NitroSDK/sdk_0200500c.c` (`func_0200500c`, `func_0200507c`, `func_020050c4`, `func_0200510c`, `func_02005178`, `func_020051bc`, `func_020051d4`).
- M2-T1062: match a font-table index, a render-object countdown and six message/release/state helpers in `libs/unknown/lib_02061798.c` (`func_02061928`, `func_020641f0`, `func_020658b4`, `func_0206597c`, `func_02065b74`, `func_02065b98`, `func_02065c30`, `func_02065c58`).
- M2-T1098: match four MSL sign/exponent and decimal-state helpers in `libs/MSL/msl_02017850.c` (`func_0201b3ec`, `func_0201b254`, `func_0201cfac`, `func_0201bb34`); document `func_0201bae4` and the `_dfix`/`_dflt`/`_dfltu` runtime routines as hard hand-written assembly.
- M2-T1061: match eight render-state predicates, a glyph-advance multiply and singleton/state setters in `libs/unknown/lib_02061798.c` (`func_0206232c`, `func_02062a3c`, `func_0206431c`, `func_0206433c`, `func_02065438`, `func_0206557c`, `func_0206567c`, `func_02065c10`).
- M2-T1027: match eight NitroSDK draw/dispatch, callback and display-list transfer helpers in `libs/NitroSDK/sdk_020222d8.c` (`func_02022a6c`, `func_02022d40`, `func_02022fe8`, `func_0202353c`, `func_020235ec`, `func_020236c0`, `func_02025248`, `func_020253e0`).
- M2-T1097: match eight MSL double-math wrappers, a sign-bit helper, a heap-free wrapper and an integer-bound helper in `libs/MSL/msl_02017850.c` (`func_0201ba48`, `func_0201ba54`, `func_0201ba60`, `func_0201ba6c`, `func_0201bb30`, `func_0201cf28`, `func_0201cfd8`, `func_0201e048`).
- M2-T1060: match eight font/text state, bit-mask, singleton and allocation helpers in `libs/unknown/lib_02061798.c` (`func_02061e98`, `func_020629ac`, `func_02062a5c`, `func_0206541c`, `func_0206552c`, `func_0206559c`, `func_02065628`, `func_020658a0`).
- M2-T1059: match eight font-record state predicates, setters and tail wrappers in `libs/unknown/lib_02061798.c` (`func_02061eb4`, `func_02062a74`, `func_02063a30`, `func_020642a8`, `func_0206435c`, `func_02065604`, `func_02065614`, `func_0206569c`).
- M2-T1058: match the remaining eight font-record accessors and render-object reset/copy wrappers in `libs/unknown/lib_02061798.c`; the split four-byte `func_02062264` epilogue stays documented as hard.
- M2-T1026: match eight NitroSDK command-stream, node-callback and packet helpers in `sdk_020222d8.c` (`func_02022498`, `func_02022af4`, `func_020224dc`, `func_020251c8`, `func_02022cd8`, `func_020225a4`, `func_02022610`, `func_02024a64`).
- M2-T1057: match seven font/text forwarding and render-object setter functions in `libs/unknown/lib_02061798.c`; the split four-byte `func_02062264` epilogue is documented as hard.
- M2-T1025: reconstruct seven NitroSDK shared-state, matrix-cache and callback helpers in `sdk_020222d8.c`; document the `func_0202242c` literal-pool hard case.
- M2-T1054: match the MSL bounded output callback, vsnprintf/vsscanf engines, strncpy, strncat, strchr, strrchr and strstr in `libs/MSL/msl_02012aa4.c`.
- M2-T1053: match the MSL formatted-output/input wrappers and strlen, strcat and strncmp in `libs/MSL/msl_02012aa4.c`; document the unreachable qsort epilogue at `func_02013dc4` as a hard case.

- M2-T103: reconstruct the eight lazy resource-cache and arena setters in `libs/unknown/lib_020907a0.c`.
- M2-T097: match four NitroSDK VRAM disable wrappers and three BG screen-address getters.

- Match the four remaining NitroSDK BG0/BG1 and BG3 extended affine control setters in `sdk_020544b0` (M2-T100).
- M2-T102: match five CRI mode dispatch and storage forwarding functions in `cri_0208a978.c`.
- M2-T096: match six NitroSDK VRAM bank disable wrappers and two sub-display extended palette getters.

- M2-T095: reconstruct eight NitroSDK VRAM bank allocation getters in matching C.
- M2-T101: match eight CRI mode and state forwarding wrappers in `cri_0208a978.c`.
- Match eight NitroSDK BG2/BG3 text and affine control setters in `sdk_020544b0` (M2-T099).

- Match the five remaining interpreter submission wrappers (codes 33–37) in `libs/unknown/lib_020b91a8.c`.
- Matched the remaining shared-state initializer `func_0205e348` in `libs/NitroSDK/sdk_0205e318.c` (M2-T087).

- Add matching C for eight submission wrappers in `libs/unknown/lib_020b91a8.c`, with typed contracts and per-function documentation.
- Match the six remaining script command wrappers in `lib_020b9e3c` (M2-T082).
- Matched eight record access and state submission functions in `libs/NitroSDK/sdk_0205e318.c`.
- Verified all four Maya texture matrix specializations in libs/unknown/lib_02028354 at 100% objdiff and documented their fixed-point contracts.
- M2-T072: match the six remaining CRI callback dispatch, row wrapper and reference-counted reset functions in `cri_0208256c`.

- Added matching C for eight `lib_020b9e3c` callbacks submitting IDs 95–102 and forwarding their results.
- Match the four remaining script wrappers in `libs/unknown/lib_020b8f8c.c` (M2-T074), including the ordered two-argument selector 19 command.

- Match all six sdk_020587fc record-pool and resource-slot helpers with typed layouts.
- Match five NitroSDK 2D BG character upload and extended palette setup functions in `sdk_02004dec`.
- Add matching C for the remaining request-67 and request-70 script wrappers in `libs/unknown/lib_020b9820`.
- Match eight script argument/result wrappers in `libs/unknown/lib_020b8f8c.c` (M2-T073), with typed contracts and selector evidence.
- Match the NitroSDK sub-display palette reset wrappers, shared VRAM bank disable helper, and main BG extended palette disable wrapper (M2-T061).
- M2-T057: reconstruct the eight remaining `lib_020ba264` script selector, record, indexed-word, remainder and request handlers with instruction evidence.
- M2-T043: match the two result-publishing request wrappers in `libs/unknown/lib_020ba05c`, completing all eighteen C functions in the unit.
- M2-T021: match the CRI four-record allocation helper `func_0207c868` at 100% objdiff with typed source and callback contracts.
- M2-T042: reconstruct eight operand-supplied selector wrappers in `libs/unknown/lib_020ba05c` with typed contracts and instruction evidence.
- M1-T998: match `game/unit_0206ae94` render constructor `func_0206af04` and axis-angle setter `func_0206b6e0` at 100% objdiff; document the five remaining render/state bodies as hard cases.
- M2-T035: match the five remaining operand-supplied request wrappers (`func_020ba4e8`, `func_020ba55c`, `func_020ba588`, `func_020ba620`, `func_020ba64c`) in `libs/unknown/lib_020ba474` at 100% objdiff; all thirteen C definitions in the TU now match.
- M1-T997: match six `game/unit_0206ae94` updater, ring-walk, angle and random-ratio helpers at 100% objdiff; document the four-instruction vector-copy blocker for `func_0206ba4c` and `func_0206d268`.
- M2-T033: match the three-operand `func_020b9b18` request handler, completing all nine C definitions in `libs/unknown/lib_020b9a38` at 100% objdiff.
- M1-T992: match all eight ScanVisor lifecycle, mode dispatch, coordinate and drawing functions at 100% objdiff; document instruction evidence and ownership contracts.

- Match eight NitroSDK sdk_020555bc scroll, blend, dispatch and transfer wrapper functions in readable C.
- M2-T031: match the seven remaining NitroSDK sdk_020555bc main/sub BG scroll setters and the blend-register dispatcher at 100% objdiff, with register-address evidence.
- Reconstruct seven matching command and record lookup functions in NitroSDK sdk_0204f7d4; document the remaining literal-pool mismatch.
- Matched all six libs/unknown/lib_020296b8 texture-matrix and constant-result functions at 100% objdiff, with typed layouts and per-function evidence.
- Added matching C for script command wrappers 84 and 85 in lib_020b9c3c.
- M1-T991: match all eight ScanVisor scale, flag, counter, list and resource helpers at 100% objdiff; document instruction evidence and borrowed-storage contracts.
- M2-T023: match the CRI four-record pool reset, allocation, and request-2 helpers at 100% objdiff; all eleven functions in the TU now match.
- M1-T990: match all eight ScanVisor list and record helpers at 100% objdiff; add the signed-coordinate record query and document instruction evidence.
- M1-T982: match ID-bank validation and paired-panel drawing at 100% objdiff; document two remaining grid-rendering hard cases.
- M1-T989: verify eight ScanVisor state, slot lookup and provider helpers at 100% objdiff; document typed contracts and original instruction evidence.
- Matched all three `libs/unknown/lib_02065dd8` singleton helpers with typed fields and documented instruction evidence.
- M1-T981: match five grid, cursor and drawing helpers; document three input/drawing instruction-generation hard cases.
- M1-T996: match all eight remaining `game/unit_0206ae94` constructors, scale, bounce, angle and transform helpers at 100% objdiff; document typed contracts and the ARM-to-Thumb call resolved by linked objdiff.
- Matched all three M2-T009 heap-state and animation-bank functions in `libs/NitroSDK/sdk_02020744.c`, with typed contracts and public-source evidence.
- Matched M2-T008 rotation/reciprocal-scale wrapper in C using the public SDK sine/cosine table declaration; documented the table symbol required before linking from C.
- M1-T988: verify eight ScanVisor forwarding, list traversal and work-state helpers at 100% objdiff; document typed contracts and original instruction evidence.
- Matched the NitroSDK no-op and typed 100-byte startup build record in `sdk_02000b9c` at 100% objdiff.
- M1-T975: add the missing `func_020ec704` C definition and individually verify all three CaveArea render/state callbacks (`func_020ecc24`, `func_020ec704`, `func_020ebb14`) at 100% objdiff, with documented work-field offsets and instruction evidence.
- M1-T980: match seven ID cursor, deletion, dispatch, input and drawing helpers; document the remaining message-handler pointer advancement hard case.
- M1-T987: verify and clean up eight ScanVisor work-field selectors, slot allocation and list-refresh helpers at 100% objdiff, with typed parameters and instruction/caller evidence.
- M1-T995: verify seven game/unit_0206ae94 forwarding, transform, scan and release helpers at 100% objdiff; document the cursor helper instruction-order blocker.
- Match all eight M1-T979 selection, ID-list submission and drawing helpers at 100% objdiff; document original stack-overrun behavior and scoped optimization settings.
- M1-T986: verify eight ScanVisor forwarding, query and threshold helpers at 100% objdiff; document typed call contracts and original instruction evidence.
- Verified all eight M1-T994 helpers in `game/unit_0206ae94` against the original ARM code; added typed declarations and per-function evidence contracts.
- M1-T985: verify the eight ScanVisor work-object wrappers, list-update helpers and slot activate/deactivate functions at 100% objdiff; type their parameters and document instruction and caller evidence.
- M1-T908: match all six `game/unit_020e8228` row access, initialization, dispatch and request-builder functions at 100% objdiff; document typed contracts and borrowed layouts.
- M1-T984: explicitly forward the ScanVisor query thunk's typed list pointer and return its boolean integer result, as required by its caller.
- M1-T984: verified the eight ScanVisor setter, thunk, clear and work-object getter helpers at 100% objdiff; typed their parameters and documented instruction and caller evidence.
- Match all eight M1-T978 ID scan, copy, provider and polling helpers at 100% objdiff; document observed contracts and the scoped copy propagation setting.
- M1-T907: match seven `game/unit_020e8228` bank scans, selection-bit, index-advance, request-builder, state teardown and object-state functions at 100% objdiff; add typed contracts and document the remaining literal-pool alias hard case.
- Verified all eight M1-T977 table, resource and state helpers at 100% objdiff; documented their instruction-based contracts.
- Verified the eight M1-T983 ScanVisor helpers against original ARM instructions and documented their typed contracts and evidence.
- Matched and documented the eight M1-T976 helpers in `game/unit_02113294`, with typed parameters and observed field layouts.

- M1-T974: match seven CaveArea initialization, input, message, marker and motion functions; document the remaining list-renderer register allocation blocker.

- M1-T973: match all eight requested CaveArea cleanup, selection, draw and provider helpers at 100% objdiff; document typed contracts and the scoped lifetime pragma that restores `func_020ecf20`'s original register allocation.
- M1-T962: match the 2040-byte `game/unit_020cf5e8` mission-scene state machine `func_020cf9a0` at 100% objdiff; record the measured switch-return layout blocker for `func_020d09b4` on the hard list.
- Match eight more CaveArea helpers, with typed records and instruction-based contracts.
- Verified all eight M1-T971 CaveArea helpers at 100% objdiff and documented typed parameters, field contracts, and ARM evidence.

- M1-T961: match seven `game/unit_020cf5e8` scene/state functions at 100% objdiff, extend the work view with typed record, provider-block and selection sub-objects, and record `func_020d11f0`'s register-allocation blocker on the hard list.
- Match eight more game/unit_020cf5e8 callback, slot, range and state functions in C.
- M1-T937: match all eight requested `game/unit_0206fb70` float-ratio, second-animation channel-advance and key-selection functions at 100% objdiff; add the typed second animation view and document instruction evidence.
- M1-T959: match all eight requested `game/unit_020cf5e8` functions at 100% objdiff, add three missing bodies, and document typed instruction contracts.
- M1-T906: match eight `game/unit_020e8228` bank scans, packed-selector, dispatch and provider-update helpers at 100% objdiff; document typed instruction contracts.
- M1-T958: match all eight requested `game/unit_020cf5e8` functions at 100% objdiff, add the missing state dispatcher, and document typed contracts and instruction evidence.
- M1-T905: match eight `game/unit_020e8228` descriptor, provider, dispatch and state helpers at 100% objdiff; add five missing bodies and document typed instruction contracts.
- Corrected M1-T957 thunk evidence to describe literal-pool tail branches and reconciled historical match documentation.
- Verified all eight M1-T957 functions in `game/unit_020cf5e8` against the original ARM code; documented typed contracts and cleared the stale predicate hard-list entry.
- M1-T936: match seven `game/unit_0206fb70` cursor-advance, dispatcher, channel-update and value-add functions at 100% objdiff; document `func_020717e4`'s measured 97.5% zero-block register-allocation blocker on the hard list.
- M1-T904: match all eight requested `game/unit_020e8228` table lookups, selector dispatch, selection reset and slot-scan helpers at 100% objdiff; add the two missing definitions and document instruction contracts.
- M1-T903: match all eight requested `game/unit_020e8228` dispatch, state, lookup and initialization helpers at 100% objdiff; add the state callback and document instruction contracts.
- M1-T927: match all eight ImageObj allocation, deferred cleanup, restart and display setup functions, with typed layouts and instruction evidence.
- M1-T902: verify eight `game/unit_020e8228` dispatch, row initialization and field helpers at 100% objdiff; document instruction contracts and explicitly forward the resolved entry.
- M1-T935: verified all eight requested `game/unit_0206fb70` channel-advance and manager-teardown functions at 100% objdiff, adding the missing `func_02071d6c` manager cleanup with typed fields and instruction evidence.
- M1-T901: verify eight `game/unit_020e8228` flag, forwarding and lifecycle helpers at 100% objdiff; replace decompiler-derived bodies with typed C and document instruction-based contracts.
- M1-T926: match all eight ImageObj initialization, descriptor, pair-update and cleanup helpers at 100% objdiff; document typed contracts and instruction evidence.
- Verified all eight M1-T934 arithmetic, forwarding and channel-update helpers in `game/unit_0206fb70` at 100% objdiff, with typed callee contracts and instruction evidence.
- M1-T886: match the 768-byte slot-selection and tone-transition helper `func_02046148` at 100% objdiff.
- M1-T925: verify all eight ImageObj slot-get, slot-teardown, work-release and state-mapping helpers at 100% objdiff; add typed slot parameters, per-function behaviour comments and instruction evidence.
- M1-T900: verify eight `game/unit_020e8228` access, comparison and forwarding helpers at 100% objdiff, with typed borrowed views and instruction-based contracts.
- M1-T885: match all eight command/result helpers in `game/unit_02044904` at 100% objdiff, including the corrected `func_020449c4` accumulator.
- M1-T924: verify all eight ImageObj release, predicate and slot-visit helpers at 100% objdiff; add typed node parameters and per-function instruction evidence.
- Match all eight M1-T931 callback, record-dispatch and bounded-update functions in `game/unit_020c855c` at 100% objdiff, with typed contracts and instruction evidence.
- M1-T899: verify eight `game/unit_020e8228` field accessors at 100% objdiff, with typed borrowed layouts and documented null/default contracts.
- Verify all eight M1-T923 ImageObj helpers at 100% objdiff, document instruction contracts, and explicitly forward the indexed handle to its provider.
- Verified seven M1-T930 record/table helpers at 100% objdiff; documented the remaining handle helper and compiler scheduling attempts on its hard list.
- Verified all eight M1-T898 `game/unit_020e8228` accessors, table reset and forwarding helpers at 100% objdiff; added per-function behaviour comments and cited caller evidence in the function doc.
- M1-T896: verify six SaveLoadTask functions at 100% objdiff, adding dispatch, setup and resource lifecycle C; document the two remaining hard functions.
- M1-T884: match all eight `game/unit_02044904` rank-comparator, slot-sweep, AI-script and script-state helpers at 100% objdiff; add typed slot/script-table fields and document the raw rank table plus scoped pragmas (DEC-022).
- Verified all eight M1-T922 ImageObj helpers at 100% objdiff, documented instruction evidence, and typed the release wrapper's forwarded work pointer.
- M1-T875: match both `game/unit_020a6174` second-bank map-rebuild and provider-bank respawn functions at 100% objdiff; document the table-selection and two-bank record contracts.
- Verified all eight M1-T897 wrappers in `game/unit_020e8228` at 100% objdiff, with typed forwarding contracts and instruction evidence.
- M1-T871: match the 1336-byte game/unit_020cb32c state callback at 100% objdiff, with typed work and by-value list contracts.
- M1-T870: match seven game/unit_020cb32c refresh, state, descriptor and input functions at 100% objdiff; document the remaining refresh loop for scratch follow-up.
- Verify all eight M1-T895 SaveLoadTask helpers at 100% objdiff and document their instruction-based contracts.
- M1-T883: match the remaining four `game/unit_02044904` talk-tone lookup, state-reset and script-advance functions in C and document all eight requested functions at 100% objdiff, with typed manager/tone-state views and instruction-based contracts.
- M1-T874: match eight `game/unit_020a6174` provider-update, weighted-selection, grid-rebuild and placement functions at 100% objdiff; document their borrowed record contracts and the scoped 020a65c4 allocation pragma.
- Matched all eight M1-T894 SaveLoadTask helpers at 100% objdiff, with typed parameters and instruction-based contracts.
- M1-T877: match the event callback and state updater in `game/unit_020f1128` at 100%; keep the initializer, input callback and draw callback delinked, with measured best-attempt C (98.73%, 81.02%, 92.32%) and specific remaining blockers documented.
- M1-T882: verify all eight `game/unit_02044904` slot sweep, AI-script path, re-init and readiness functions at 100% objdiff; add typed parameter/local views, name the manager `+0x58` word, and document each instruction contract.
- M1-T881: verify all eight `game/unit_02044904` slot lookup, slot scan and script-state functions at 100% objdiff; add typed contracts, instruction evidence, and clean the remaining decompiler-derived `Unk044904_Unk_046108` locals.
- M1-T880: verify all eight `game/unit_02044904` slot-clearing, flag-query and script-step functions at 100% objdiff; add the typed manager `+0x5c` word and document each instruction contract.
- Verify all eight M1-T879 nullable manager subobject accessors at 100% objdiff; document offsets and borrowed address contracts.
- Verified all eight M1-T878 registration, record-update, and wrapper functions in `game/unit_02044904` at 100% objdiff, with instruction-based contracts.
- Match both M1-T809 unit_02116598 primary callback and coordinate/event predicate functions.
- M1-T869: match seven game/unit_020cb32c dispatch, descriptor, paired drawing and teardown functions; document the remaining setup function for scratch follow-up.
- Matched all eight M1-T876 callback, handle cleanup, row-processing and state helpers in `game/unit_020f1128` at 100% objdiff, with typed layouts and instruction-based contracts.
- Keep the unmatched 0212034c controller in the delink while retaining the matching 0211ff14 and 02120d7c C implementations.
- M1-T838: match both remaining requested game/unit_0211fc20 timed request dispatchers at 100% objdiff; document the existing caller relocation comparison issue.

- Match all eight M1-T808 unit_02116598 cell, coordinate, transition and callback routines.

- Match the eight M1-T807 unit_02116598 provider, initialization and update routines.
- M1-T873: match eight grid insertion, reconstruction, record clearing, weighted selection, and provider-check functions in `game/unit_020a6174`; document caller contracts and instruction evidence.
- M1-T868: match eight game/unit_020cb32c selector, descriptor, handle and state helpers; document typed contracts and instruction evidence.
- Match eight more unit_02116598 allocation, teardown, and state functions (M1-T806).
- M1-T867: verify eight more `game/unit_020cb32c` functions at 100% objdiff; add typed call contracts, explicit work forwarding and per-function instruction evidence.
- Matched M1-T872 record-bank scanning, address, clearing, and insertion helpers; documented their field contracts.
- M1-T860: match record-list navigation, animation-state handling, and layered record/grid drawing; document the remaining initializer in game/unit_021071e4.
- M1-T805: match seven unit_02116598 predicates, state updates and guarded call sequences; document the initializer at 87.65% for human scratch follow-up.
- Matched all eight M1-T866 forwarding and callback helpers in `game/unit_020cb32c`, including the work-word inspection at 020cccb4; documented typed contracts and instruction evidence.
- M1-T837: match all eight requested game/unit_0211fc20 slot, input, drawing and state-update functions at 100% objdiff; document typed layouts and instruction evidence.
- M1-T804: verify and document seven unit_02116598 guards, work initializers and setter at 100% objdiff; record func_02117250 at 98.91% for human scratch follow-up.
- M1-T803: verify eight unit_02116598 work setters, call sequences, mappings and guards at 100% objdiff; add typed work accesses and per-function instruction contracts.
- M1-T836: match six additional game/unit_0211fc20 initialization, allocation and coordinate-forwarding functions; document two remaining hard functions for scratch follow-up.

- Match eight more functions in game/unit_021071e4: record sorting, selected-value calculations, drawing and message/input handling.

- Match eight more functions in game/unit_021071e4: record updates, descriptor setup, color selection, and handle cleanup.
- M1-T802: match and document eight unit_02116598 mapping, work-field setter and call-sequence routines at 100% objdiff, with typed arguments and instruction evidence.
- Added typed, documented C for all eight M1-T857 category, record, and handle helpers in `game/unit_021071e4`.
- Verified the four M1-T794 game/unit_020a7d54 entry state machine, top-level script driver and two work-setup state machines at 100% objdiff; added signed entry/work fields and the motion-object view with instruction evidence.
- Matched and documented the eight M1-T801 unit_02116598 BSS-cell clear/read routines, byte fifth-argument forwarders, three-call wrapper and null-guard (`func_021177b8`); added typed contracts and instruction evidence for all eight at 100% objdiff.
- Matched all eight M1-T835 global-work and countdown helpers in `game/unit_0211fc20` at 100% objdiff, with typed layouts and instruction-based contracts.
- M1-T777: match `game/unit_0210fe28`'s event handler and draw/advance dispatcher in readable C at 100% objdiff; extend the typed work/message/event views, and document the remaining grid-drawing function (`func_02110a24`, measured 92.65%) for scratch follow-up rather than claiming a match.
- Verified the eight M1-T800 unit_02116598 tail-call thunks, BSS work-pointer getters, stack-argument forwarders and small call wrappers at 100% objdiff; documented their instruction evidence and typed contracts.
- Verified all eight M1-T793 game/unit_020a7d54 descriptor-entry setup, state dispatch, work reset/teardown and slot state-machine functions at 100% objdiff; added typed descriptor/slot views and instruction evidence, and cleaned the four remaining decompiler-derived bodies into named work fields.
- Document and verify the eight M1-T799 empty callbacks and argument-preserving forwarders in game/unit_02116598.
- M1-T775: matched game/unit_020ea208 `func_020eaa90`, `func_020eae84` and `func_020eb488` at 100% objdiff; added the +0x1d4 frame counter to the work view and documented the accessor, graphic-creation and state-machine evidence.
- Verified the eight M1-T792 game/unit_020a7d54 slot insert/lookup, entry walk, state-reset and countdown helpers at 100% objdiff; typed the work header (including the +0x1c counter) and entry pointer returns, and documented the instruction evidence for each.
- Verified all eight M1-T774 game/unit_020ea208 table rebuild, display-queue, slot effect, descriptor-stage and work-release routines at 100% objdiff; added typed descriptor/graphic views and documented the instruction evidence.
- Verified all eight M1-T791 game/unit_020a7d54 entry scan, reset, release, predicate, and counter routines at 100% objdiff; added shared typed entry/work views, typed provider arguments, and per-function instruction evidence.
- M1-T785: matched the four game/unit_0204bb9c slot-allocation, key-release and packed-record-clear routines at 100% objdiff, with typed context slot arrays and instruction evidence.
- Verified all eight M1-T773 game/unit_020ea208 table getter/setters, slot dispatch, id translation and jump-table handlers at 100% objdiff; typed the slot handle layout and documented the instruction evidence.
- Verified all eight M1-T790 game/unit_020a7d54 field helpers and lookup wrappers at 100% objdiff; added typed field views, explicit argument forwarding, and per-function contracts.
- M1-T784: added the three missing game/unit_0204bb9c context accessors and documented all eight requested context/kind routines, verified at 100% objdiff with the original image checksum preserved.
- Verified all eight M1-T772 game/unit_020ea208 guarded table getters, teardown, object setters and record/table lookups at 100% objdiff; added typed work/slot parameters and instruction evidence.
- Matched all eight M1-T776 game/unit_0210fe28 resource setup, teardown, entry update and table submission functions at 100% objdiff; documented typed work fields and contracts.
- Verified all eight M1-T771 game/unit_020ea208 guarded-field, slot-walk, table-forwarding and handle routines at 100% objdiff; added typed work/slot views and instruction evidence.
- M1-T744: match all eight unit_02068f18 candidate, eligibility, stat, random-merge, draw, and candidate-combination routines at 100% objdiff.
- Verified all eight M1-T770 game/unit_020ea208 reset, slot-walk, teardown and guarded-field routines at 100% objdiff; documented their typed contracts and instruction evidence.
- Verified all eight M1-T769 game/unit_020ea208 functions at 100% objdiff; documented their contracts and made register-forwarded call arguments explicit.

- Match all eight M1-T765 game/unit_0210a034 slot, state-machine, paging, and initialization functions at 100% objdiff; document their typed borrowed-work contracts.

- Match `func_0209f0d8` descriptor dispatch in game/unit_0209ee4c and record the two remaining large functions as hard.
- Match six additional functions in game/unit_020f90dc; document the remaining drawing function for scratch follow-up.
- Matched eight more game/unit_0209ee4c record and state helpers in readable C.
- Match all eight M1-T764 entry-selection, descriptor-state, and work-allocation helpers at 100% objdiff.

- Match all eight M1-T763 game/unit_0210a034 helpers, including guarded work creation and cached ID updates.
- Verified all eight M1-T766 game/unit_0209ee4c functions at 100% objdiff; documented their contracts and typed the packed-state accessor.
- Match all four M1-T750 game/unit_02122e1c setup, phase, state-update and rendering routines at 100% objdiff, preserving all earlier matches.
- Match all eight M1-T762 global-work wrappers, record-byte scaling, and strided word clearing helpers at 100% objdiff with typed contracts.
- Verified the eight M1-T761 global-word accessors and work setters in `game/unit_0210a034`; documented their typed contracts and original instruction evidence.
- Match all seven M1-T730 game/unit_0211d520 display allocation, list refresh, input, phase, and drawing routines at 100% objdiff.

- Match eight game/unit_020f90dc functions for handle lifecycle and entry selection.
- Match `func_020b6f28` state-dependent drawing and document two remaining unit_020b6570 hard functions.
- Match eight more game/unit_02122e1c resource and state routines, with typed work views and evidence documentation.
- Match all eight M1-T748 slot, flag, and state helper functions in game/unit_02122e1c.
- Verified all eight M1-T747 work-field accessors, byte predicates and call wrappers at 100% objdiff; added typed object parameters and instruction evidence.
- M1-T720: match all four remaining unit_020ce578 setup, state and input handlers at 100% objdiff, with typed work parameters and observed provider contracts.
- Matched the eight M1-T745 game/unit_020b6570 query, status, resource, cleanup, and graphics setup functions with typed contracts.
- Match all four M1-T709 game/unit_0209d42c weighted-selection, cell-update, mode-polling, and record-work routines at 100% objdiff.
- M1-T719: match all eight unit_020ce578 registration, setup, teardown, dispatcher and event functions with typed borrowed work layouts.
- Matched all eight M1-T743 unit_02068f18 record, ID, coordinate and alpha helpers; documented their data contracts.
- Match all eight M1-T722 submission helpers in game/unit_020f51dc at 100% objdiff, with typed arguments and instruction-based contracts.
- Match all eight M1-T708 game/unit_0209d42c request, queue, record-copy, and work-initialization routines; preserve earlier matches and document storage contracts.
- Matched all eight M1-T729 game/unit_0211d520 routines, including resource teardown and selected-entry text setup, at 100% objdiff.
- Match M1-T697 resource path formatting and record loading routines at 100% objdiff, with typed borrowed layouts and instruction evidence.
- Matched all eight M1-T721 forwarding and record/table submission helpers in game/unit_020f51dc, with typed contracts and per-function evidence.
- Match all four M1-T679 record selection, name search, tagged negation and binary operator functions at 100% objdiff.
- Match all eight M1-T707 game/unit_0209d42c routines, including phase dispatch; document table strides, ID mapping, and state/root updates.
- Match all eight M1-T696 manager dispatch, phase, record-work and EventMessage path routines with typed inputs and documented ARM evidence.
- M1-T718: verified six game/unit_020ce578 callbacks and state helpers at 100% objdiff, added typed helper contracts, and documented two deferred compare-and-return accessors.
- Match M1-T683 selector-factor chance routine 020b0310; document 020afe64 and 020b04b4 on the hard list.
- Verified all eight M1-T706 game/unit_0209d42c functions at 100% objdiff; added typed helper declarations and documented singleton, table, cell, and callback contracts.
- M1-T690: match seven game/unit_020de678 transition, record selection, and callback state handlers with typed arguments.
- Match and document all eight M1-T695 manager reset, record search and ID predicate routines at 100% objdiff, with typed borrowed record access.
- Match all eight M1-T678 game/unit_02039bb4 handlers, including saved-value duplication and callback dispatch; resolve both hard-function deferrals.
- Matched seven M1-T682 game/unit_020afc28 fixed-point, packed-result and slot-count routines; documented 020b0234 on the hard list.
- Match seven M1-T689 state, iterator, callback, and palette routines; document the remaining pair updater.
- Verify all eight M1-T694 resource dispatch, byte assembly and manager-state routines at 100% objdiff; document typed parameters and instruction evidence.
- Verify all eight M1-T693 forwarding, manager-word and initialization routines at 100% objdiff; document typed parameters and provider call sequences.
- M1-T688: match and document eight game/unit_020de678 resource searches, state updates, and helper dispatch routines.
- Verify all eight M1-T692 manager-field and forwarding routines at 100% objdiff; document typed views, call order and the resource pointer result.
- M1-T687: match and document eight game/unit_020de678 state setters, record counter, and helper dispatch routines.
- Verify M1-T691 manager accessors and forwarding wrappers; preserve typed arguments and predicate results.
- Match all four M1-T656 slot, record-field, work-transfer and record-initialization functions at 100% objdiff; document instruction evidence and borrowed storage contracts.

- Match eight more unit_02039bb4 entry/table handlers with typed work parameters and documented contracts.
- M1-T686: documented and typed eight game/unit_020de678 no-op, forwarding, selector, and global-word helpers.
- Verified the two M1-T685 game/unit_020f2e78 selection and relocation handlers at 100% objdiff; documented their phase contracts and instruction evidence.
- Matched all eight M1-T681 game/unit_020afc28 slot, selector, predicate and scaling routines with typed borrowed layouts.
- M1-T676: clarify eight game/unit_02039bb4 record, tagged append, and entry handlers with typed work views and behavior contracts.
- Matched the eight M1-T684 game/unit_020f2e78 transition, cell-reset and dispatcher functions with typed layouts and per-function documentation.
- Match all eight M1-T655 record setters, bit update, resource search, record copy and tier-size helper functions at 100% objdiff; document typed contracts and instruction evidence.
- Matched all eight M1-T680 game/unit_020afc28 routines; documented record layouts, signed-byte lookups, coordinate checks and spread arithmetic.
- M1-T675: document and type seven selector handlers and the indexed record-word transfer in game/unit_02039bb4.
- Match all four M1-T667 script provider dispatchers in game/unit_0203aae8 at 100% objdiff, with typed record and borrowed object views.
- Matched five M1-T669 packing, validation, and table encoding functions in game/unit_02111400; documented two remaining hard functions.
- Corrected M1-T654 resource-provider declarations to use 16-bit IDs and the provider record pointer type, preserving all eight instruction matches.
- Verified all eight M1-T654 record, flag, entry search and slot-copy functions at 100% objdiff; documented instruction evidence and typed contracts.
- M1-T674: verified eight game/unit_02039bb4 routines and documented typed work parameters, field increments, selector calls, and the forwarding thunk.
- M1-T634: matched all eight selector, coordinate-probe, initialization, record-search, and permission-dispatch functions at 100% objdiff.
- Match all eight M1-T666 game/unit_0203aae8 targets at 100% objdiff, including argument decoding, opcode dispatch, bit operations, and record initialization.
- Verified seven M1-T653 slot, record, flag and initialization helpers at 100% objdiff; documented the remaining settings-table helper on the hard list.
- Match all eight M1-T665 game/unit_0203aae8 functions at 100% objdiff; document typed helper contracts, kind dispatch, slot access, and scaled query arithmetic.
- Matched all eight M1-T668 functions in game/unit_02111400 with typed C and documented assembly evidence.
- Matched all six M1-T658 game/unit_020cd6ec state, input, message, and item-rebuild handlers at 100% objdiff; preserved the eight earlier matches.
- Verified all eight M1-T664 game/unit_0203aae8 functions at 100% objdiff; typed helper calls, made query-result forwarding explicit, and documented assembly evidence.
- Match all four M1-T643 StaffRoll viewport, script-layout, owner-initialization, and asynchronous image-loader functions at 100% objdiff.
- Verified all eight M1-T652 manager, tier, allocation and initialization helpers at 100% objdiff; documented instruction evidence and typed callee parameters.
- Matched all eight M1-T657 game/unit_020cd6ec callbacks, cleanup routines, state transitions, and handle flag updates; documented typed state offsets and instruction evidence.
- Matched all five M1-T630 resource sorting, list cleanup, output setup and loading-state routines in game/unit_020a163c at 100% objdiff.
- Verified all eight M1-T651 manager, record and allocation-view helpers at 100% objdiff; clarified typed access and instruction contracts.
- Matched all eight M1-T633 game/unit_020986ac flag, selector, and bounded record scan functions at 100% objdiff; documented typed contracts and compiler propagation control.
- Verified all eight M1-T650 initialization, work-view and record-call helpers at 100% objdiff; clarified typed calls and borrowed-address contracts.
- Match all eight M1-T642 StaffRoll state, resource, drawing, and teardown functions at 100% objdiff with typed borrowed views.
- Verified all eight M1-T649 global-word and work-area helpers at 100% objdiff; documented instruction evidence and borrowed-view contracts.
- M1-T623: matched all five remaining game/unit_020f7188 progression, event and selector handlers at 100% objdiff.
- Matched all eight M1-T629 list allocation, resource resolution, selector and output routines in game/unit_020a163c at 100% objdiff.
- Corrected M1-T632 id lookup and borrowed record arguments in `Unk0986ac_Unk_098918`, preserving original instructions.
- Verified all eight M1-T632 game/unit_020986ac targets at 100% objdiff; documented typed calls, borrowed field contracts, and instruction evidence.
- Match eight StaffRoll state, text-slot, spacing, and drawing functions to the original ARM code (M1-T641).
- Matched all eight M1-T628 resource, list, selector and output routines in game/unit_020a163c at 100% objdiff with typed field views.
- Matched all eight M1-T640 StaffRoll helpers at 100% objdiff, including the free-record search; added typed contracts and original-instruction evidence.
- Verified the eight M1-T631 game/unit_020986ac flag-storage helpers and no-op callback; documented typed contracts and instruction evidence.
- M1-T622: matched all eight game/unit_020f7188 targets; documented callback descriptors, state setters and typed request builders.
- Matched all eight M1-T627 game/unit_020a163c comparison, resource lookup, ID conversion and state callback functions at 100% objdiff.
- Matched all five M1-T616 game/unit_021218d0 field and slot initialization functions with typed record views and documented contracts.

- Match all three M1-T619 game/unit_020939f0 state, setup and duration functions at 100% objdiff.

- Match all eight M1-T618 work-record functions in game/unit_020939f0 with typed C contracts.
- Matched all eight M1-T621 `game/unit_020f7188` functions at 100% objdiff; documented their field contracts and added a typed state layout.
- M1-T620: matched seven game/unit_020f6250 scene transition and resource-selection functions; documented the remaining sine-alpha function on the hard list.
- Verified all eight M1-T617 game/unit_020939f0 helpers at 100% objdiff; added typed work fields, helper contracts and per-function evidence.
- Matched five M1-T604 palette transition and dirty-buffer transfer functions at 100% objdiff; documented the remaining RGB555 blend on the hard list.
- Matched all eight M1-T615 game/unit_021218d0 slot initialization, flag, counter and saved-area routines with typed layouts and per-function contracts.

- M1-T614: match four additional game/unit_020ff030 functions; document the remaining message callback on the hard list.

- Match the 0x020d33cc halfword-stream copier; document 0x020d2c44 matching blockers.
- Match all eight M1-T613 callbacks in game/unit_020ff030 with typed C and documented field contracts.
- M1-T612: matched the 1924-byte BattleTask initialization routine at 100% objdiff with typed request, output, work, and packed-ID views.
- Matched all eight M1-T571 file-entry, record lookup, selector and buffer-allocation functions at 100% objdiff; documented original contracts.
- Matched seven M1-T603 table/resource and buffer initialization functions; documented the remaining slot-claim function for scratch investigation.
- M1-T611: matched seven BattleTask routines with typed layouts and per-function contracts; documented the remaining registration routine on the hard list.
- Matched all six M1-T601 request, slot-refresh and selection-input functions in game/unit_0206a224 at 100% objdiff; documented typed contracts and original instruction evidence.
- Matched all eight M1-T570 buffer initialization, halfword append, record query and lookup helpers at 100% objdiff; documented typed contracts and instruction evidence.
- Verified all eight M1-T602 table, buffer-slot and mask helpers in `game/unit_0206ea70` at 100% objdiff; documented their offset evidence and caller contracts.
- Match four remaining game/unit_0202d15c cursor, request and entry-validation functions.
- Verified all eight M1-T600 selection, request, and flag-latch functions at 100% objdiff; documented borrowed layouts and call contracts.
- Verified all eight M1-T569 lookup, slot release, setup and next-halfword helpers at 100% objdiff; made register-carried arguments explicit and documented typed contracts.
- Verified all eight M1-T599 game/unit_0206a224 functions at 100% objdiff; corrected wrapper argument/result contracts and documented field and slot evidence.
- Matched all eight M1-T577 request, record lookup, condition and kind mapping functions at 100% objdiff; documented typed request contracts and instruction evidence.
- Verified all eight M1-T568 buffer, release, mode and mission-log helpers at 100% objdiff; documented instruction evidence and typed buffer contracts.
- Matched all eight M1-T576 manager predicates, image release, setup, record reset and constant mapping helpers at 100% objdiff; documented typed contracts and instruction evidence.

- Match both M1-T562 area initialization and derived-field refresh functions in game/unit_02096754 at 100% objdiff.

- Match seven M1-T561 area/list functions in game/unit_02096754; document the remaining initialization function on the hard list.
- Verified all eight M1-T575 manager-pair, record-address and status helpers at 100% objdiff; added typed declarations and evidence-based contracts.
- Corrected the M1-T567 low-pair wrapper to forward its typed table index and describe its two-bit return value.
- Verified all eight M1-T567 wrappers and buffer accessors in `game/unit_020d297c` at 100% objdiff, with typed arguments, return values, and documented assembly evidence.
- Matched all seven M1-T548 object creation, slot dispatch, request update and record predicate functions in game/unit_020bc1a8 at 100% objdiff.

- Match six more game/unit_0209974c functions, including mode-based storage updates and packed record adjustments.
- Verified all eight M1-T556 resource searches and conditional record helpers at 100% objdiff; documented instruction evidence and caller contracts.
- Verified all eight M1-T560 entry scans, predicates and area field clamps at 100% objdiff; documented instruction evidence and typed helper contracts.
- Matched all eight M1-T547 state, callback and request functions in game/unit_020bc1a8 at 100% objdiff, with instruction evidence and typed contracts.
- Matched all eight M1-T551 entry refresh, cleanup, selection and binding helpers in `game/unit_020a5680` at 100% objdiff; documented typed layouts and instruction contracts.
- Matched all eight M1-T555 range, record, percentage and subblock-bit helpers in `game/unit_0209974c`; documented instruction evidence and the setter symbol-name discrepancy.
- Verified all eight M1-T559 area access, copy, reset, forwarding and count-limit functions at 100% objdiff; documented signed fields and call contracts.
- Matched all four M1-T540 ImageBgDual3D resource initialization and state callbacks; documented borrowed layouts and original instruction evidence.
- Matched all eight M1-T550 table lookup, selector refresh, insertion, and resolved-object helpers at 100% objdiff; documented typed layouts and instruction contracts.
- Matched all eight M1-T554 resource, cleanup, record-kind and flag helpers in `game/unit_0209974c`, with typed parameters and per-function evidence.
- Matched all eight M1-T546 slot, flag, context and request helpers in game/unit_020bc1a8; documented instruction evidence and contracts.
- Matched all eight M1-T539 ImageBgDual3D callback, work creation, cleanup and initialization functions at 100% objdiff; documented typed contracts and instruction evidence.
- Matched all eight M1-T553 record subtraction, entry-byte lookup and predicate functions in `game/unit_0209974c` with typed record views and per-function evidence.

- Match all six M1-T510 game/unit_020fd9f0 helpers, including both resource-layer rendering functions and their fixed-point opacity pulse.
- Verified all eight M1-T549 game/unit_020a5680 entry and state helpers at 100% objdiff; added typed ID contracts and per-function assembly evidence.
- Verified all eight M1-T538 ImageBgDual3D record checks, buffer operations and dispatch helpers at 100% objdiff; documented typed contracts and explicit forwarded arguments.
- Verified the eight M1-T545 object-header, callback and context helpers against the original instructions; documented their contracts.
- Matched all three M1-T506 record-query, table-percentage, and six-table scanner functions in `game/unit_020f3db4` at 100% objdiff.
- Matched all three M1-T528 state-update and drawing callbacks at 100% objdiff, with typed floating state and documented instruction evidence.
- Verified all eight M1-T537 ImageBgDual3D predicates, field updates and helper sequences at 100% objdiff; added typed contracts and instruction evidence.
- Matched all eight M1-T527 context, money-window lifecycle, state initialization and numeric-output functions at 100% objdiff; documented instruction evidence and typed contracts.
- Verified all eight M1-T536 ImageBgDual3D forwarders, global accessors and helper sequences at 100% objdiff; documented instruction evidence and typed helper contracts.
- Matched eight more game/unit_020f3db4 functions: table selection, record lookup, state scans, and list insertion.
- Verified all eight M1-T526 singleton predicates, field updates, creation and dispatch helpers at 100% objdiff; documented original instruction evidence and contracts.
- Verified the six ImageBgDual3D no-op callbacks and two forwarding thunks for M1-T535; documented each instruction-level contract.
- Matched all five M1-T529 cell interaction and state-machine functions in `game/unit_020d1ee8` at 100% objdiff, with typed owner views and per-function evidence.
- M1-T509: matched seven battle help/talk initialization, resource cleanup and state helpers; documented 020fdaa8 on the hard list.
- Added C for M1-T501 message dispatch wrappers and work-state/event handlers in `game/unit_020fa7e8`, with typed message and callback contracts.
- Matched all eight M1-T504 table, record-query, and packed-state functions in `game/unit_020f3db4`, with typed contracts and instruction evidence.
- Verified all eight M1-T525 singleton, context-field, and helper-sequence functions at 100% objdiff; added typed field views and documented original instruction evidence.
- Verified all eight M1-T508 singleton, direction, handle-cleanup and color helpers at 100% objdiff; added explicit call arguments, typed work parameters and evidence documentation.
- M1-T507: matched four game/unit_020469d8 setup, phase, and queue callbacks; documented the remaining dispatcher on the hard list.
- Verified all eight M1-T503 packed-state and work-access helpers at 100% objdiff; documented contracts and made table-selector forwarding explicit.
- Matched all eight M1-T502 game/unit_0210947c callbacks, constructor, snapshot refresh and field helpers with typed layouts and documented contracts.
- Matched all eight M1-T500 work reset, callback descriptor, empty callback and lookup helpers in `game/unit_020fa7e8`; documented typed contracts and original instruction evidence.

- Matched all eight M1-T494 rectangle, displacement, interpolation task, and command dispatch functions at 100% objdiff; documented original record contracts.

- Matched all three M1-T476 weighted record, packed-pair builder and floating average functions at 100% objdiff with typed parameters and documented contracts.

- Verified eight M1-T493 shared-record and task wrapper matches; documented their contracts and explicit task-update arguments.
- Matched all seven M1-T499 game/unit_020a03cc record queries, state-machine updates, table reset and mode dispatcher in readable typed C.
- Matched all eight M1-T475 pair, bulk record, weighted query and byte-sum helpers with typed parameters and documented ARM evidence.
- Matched both M1-T470 game/unit_020387bc resource record and bounded-list copy functions at 100% objdiff with typed storage views.
- Verified all eight M1-T492 game/unit_020946e0 functions at 100% objdiff; documented address, signed-output, allocation, and clearing contracts and typed their helper calls.
- Added matching C for M1-T481 `func_020e6ebc`, with typed record views and documented state and value-update rules.
- Verified all eight M1-T474 record clamp, ID, reset and work-field helpers at 100% objdiff; made global clamp argument forwarding explicit and documented original instruction evidence.
- Added matching C for all eight M1-T480 game/unit_020e6a0c resource, record-update, scaling, filtering and entry-test functions.
- Matched all eight M1-T469 game/unit_020387bc descriptor and initialization functions at 100% objdiff; documented instruction evidence and typed helper arguments.
- Matched all seven M1-T479 game/unit_020fe360 state, recovery, and selected-element handlers with typed work views.
- Matched all seven M1-T477 game/unit_020ca69c offset, cell-state and sequence functions with typed field views.
- Matched all six M1-T449 game/unit_020a0ce4 state, drawing, and singleton routines at 100% objdiff, with typed work fields and per-function instruction evidence.
- Verified all eight M1-T473 area-record reset and indexed access wrappers at 100% objdiff; added explicit argument forwarding and documented ARM evidence and null contracts.
- Verified all eight M1-T468 handle cleanup and bounded entry lookup functions at 100% objdiff; documented their contracts and typed helper calls.
- Matched all six M1-T456 game/unit_020e7ac4 state, submission, and selection functions at 100% objdiff with typed parameters and instruction evidence.
- Matched all seven M1-T467 game/unit_02112aa0 state handlers and resource cleanup functions at 100% objdiff, with typed work storage and per-function evidence.
- Matched all four M1-T459 resource cleanup, offset update and drawing callbacks in game/unit_0212449c at 100% objdiff.
- Matched the three remaining M1-T427 resource lookup and transfer-queue functions in `game/unit_0205ae50`, with typed parameters and instruction evidence.
- Verified all eight M1-T448 game/unit_020a0ce4 functions at 100% objdiff; added typed helper declarations and per-function instruction evidence.
- Matched all eight M1-T455 game/unit_020e7ac4 callbacks and work-field helpers at 100% objdiff, with typed parameters and per-function evidence.
- Matched M1-T445 `func_020ef578`, the remaining game/unit_020ef248 entry submission callback, with typed work fields and documented instruction evidence.
- Verified all eight M1-T447 game/unit_020a0ce4 functions at 100% objdiff; documented instruction evidence and typed their helper calls.
- Matched all seven M1-T436 selection and record functions in `game/unit_020bcef4`, with typed parameters and instruction evidence.
- Matched all eight M1-T444 game/unit_020ef248 descriptor, ramp, state, initialization and entry callbacks at 100% objdiff.
- Matched the eight M1-T426 VCOUNT, queue-drain and descriptor-submission functions in `game/unit_0205ae50`, with typed private queue/request layouts and instruction evidence.
- Matched all eight M1-T435 selection, initialization, and record update functions in `game/unit_020bcef4` at 100% objdiff.
- Matched all eight M1-T443 game/unit_020ef248 callbacks and work helpers at 100% objdiff, with typed arguments and per-function evidence.
- Matched all three M1-T421 glyph mapping, width/draw, and target rectangle functions in game/unit_020a9a90 at 100% objdiff.
- Matched all eight M1-T434 game/unit_020bcef4 wrappers, state helpers, and signed modulo update; documented their argument contracts and instruction evidence.
- Matched all eight M1-T425 singleton wrappers, byte predicates, limit setter and work cleanup functions in `game/unit_0205ae50`, with typed work links and documented assembly evidence.
- Matched all eight M1-T424 game/unit_020fbed4 initialization, callback, cleanup, and drawing functions at 100% objdiff with typed private layouts.
- M1-T423: added matching C for six game/unit_020a93e8 drawing routines; documented two remaining hard functions.

- Matched the remaining main-loop dispatcher, startup, and frame helpers in `unit_0202cad4`; all twelve functions now match at 100%.
- M1-T406: matched five game/unit_020bac80 state and command handlers with typed borrowed layouts and instruction evidence.
- M1-T1120: matched five `game/unit_0202f2a8` input, reload and position animation handlers at 100% objdiff; documented three remaining functions on the hard list.
- Matched all eight M1-T420 font metric, formatted text, and alignment functions in game/unit_020a9a90 at 100% objdiff.
- Matched M1-T415 `func_02108ca4` (940 bytes) at 100% with typed saved-record and slot layouts and documented growth formulas.
- Matched all eight M1-T418 state, forwarding and input-latch functions in game/unit_0202cad4; documented typed contracts and original-code evidence.
- M1-T405: matched eight game/unit_020bac80 query, halfword update, and command handlers at 100% objdiff with typed arguments and per-function evidence.
- M1-T408: matched the initializer and both state callbacks in game/unit_020cce38 at 100% objdiff, with per-function contracts and instruction evidence.
- Matched seven M1-T414 singleton and selective-record-copy functions in game/unit_02108bc8 with typed layouts; documented the remaining restore routine on the hard list.
- Matched all five M1-T402 game/unit_020e7290 callbacks and resource setup functions at 100% objdiff; documented typed layouts and contracts.
- M1-T404: matched eight game/unit_020bac80 query wrappers with explicit result forwarding, typed query arguments, and per-function evidence.
- Matched all eight M1-T407 game/unit_020cce38 entry, descriptor, teardown, state and empty callback functions at 100% objdiff; added typed contracts and per-function evidence.
- M1-T388: matched the 348-byte slot-driven singleton transition setup `func_0206e8b0` in readable C.
- Verified all eight M1-T403 game/unit_020bac80 helpers at 100% objdiff; added typed work views, explicit tier-result forwarding, and per-function evidence.
- Matched all eight M1-T401 game/unit_020e7290 functions, with typed work/resource views and documented state, flag, and formatting contracts.
- M1-T383: matched all three remaining requested game/unit_02094fe0 functions, including the selected-bit merge routine; documented contracts and typed callee parameters.
- Matched all eight M1-T394 game/unit_0211f2d0 functions, including allocation, resource setup, slot creation, teardown and timed state updates.
- M1-T387: verified eight game/unit_0206e4d8 state and channel helpers at 100% objdiff with byte-identical image artifacts.
- Verified all eight M1-T393 game/unit_0211f2d0 helpers at 100% objdiff; added typed record views, explicit helper contracts and per-function evidence.
- Matched M1-T392 `func_0211e6b8`, the state-dependent list rendering callback, with typed work-area and image/text layouts.
- M1-T382: documented and typed six game/unit_02094fe0 functions verified at 100% objdiff (TestBit, GetSlot, TestBit990, TestFlag18, Unk_095258, Unk_0952ac). `func_020950e4` and `func_0209512c` are on the hard list.
- Matched all seven M1-T391 game/unit_020a50d4 global access, brightness, map-entry setup and sequence update functions at 100% objdiff.
- M1-T1119: matched all eight listed `game/unit_0202f2a8` functions (task update callback, transition setup, actor callbacks, string join, map search and corner sampling) at 100% objdiff, with typed state fields.
- Verified all eight M1-T386 game/unit_0206e4d8 table and work-state helpers at 100% objdiff; documented their contracts and instruction evidence.
- M1-T390: matched four game/unit_020e5710 record eligibility and weighted selection helpers; documented the remaining selector on the hard list.

- M1-T385: matched the game/unit_020f4c50 message handler `func_020f4d64` (1100 bytes) at 100% objdiff, with a typed flag-qualified message payload.
- M1-T377: matched `func_020e5fb8` (random-start slot id picker in `game/unit_020e5fb8`) and documented it.
- Match all eight M1-T384 callbacks and initializers in game/unit_020f4c50.
- M1-T381: matched `func_020953c4` and verified seven more game/unit_02094fe0 bit-array/slot helpers at 100% objdiff; typed the +0x200 bit array and the 28-byte slot record, and documented their contracts.

- M1-T325: matched `func_020fd7d8` at 100% objdiff, anchoring the sine table at 0x0212629c through the preceding `func_021261d8` symbol and documenting the draw contract.
- Match and document eight unit_020e5fb8 bit access wrappers and setters with explicit pair indices.
- Verified all eight M1-T380 work accessors and forwarding helpers at 100% objdiff; corrected address-helper pointer types and documented original instruction evidence.
- M1-T372: matched the final two `game/unit_020f470c` initialization and state callbacks and documented their contracts.
- M1-T374: verified eight game/unit_020e5fb8 wrappers and offset helpers at 100% objdiff; documented their contracts and typed their callee declarations.
- M1-T371: matched eight more `game/unit_020f470c` callbacks and documented their descriptor, flag, and input handling contracts.
- M1-T373: verified eight game/unit_020e5fb8 helpers at 100% objdiff and documented their bit-index contracts and assembly evidence.

- Match the four remaining game/unit_020efff4 state, initialization, float-slot update, and entry submission functions.
- M1-T1118: matched five grid/action, selector, reload, teardown and counter functions in `game/unit_0202f2a8`; documented three hard functions, including two verified matches with mwccarm 2.0/sp2p4.
- Matched all eight M1-T370 functions in `game/unit_020f470c`, including the missing accessor callback; documented typed work views and instruction evidence.
- M1-T363: added matching C for `func_020b12c8`, the ten-slot filtered and sorted ID selection routine; documented `func_020b1488` on the hard list.
- M1-T362: matched `func_020b23bc` with typed work/cell views; documented `func_020b2410` on the hard list after a 98.71% candidate.

- Match the two-pass object update handler `func_020479b8` in game/unit_02047788.
- Matched all eight M1-T360 functions in `game/unit_020efff4`, including descriptor setup, embedded-object initialization, and percentage clamping, with typed work fields and per-function evidence.
- Matched all six M1-T359 entry application, status filtering, amount calculation and cost deduction functions in `game/unit_020f8bc8` at 100% objdiff, with typed record views and per-function documentation.
- Matched all seven M1-T358 game/unit_020fb128 callbacks at 100% objdiff, with typed record/work views and documented phase and threshold behavior.
- Matched M1-T354 `func_020ffd48`, the CaveNpc resource initializer, at 100% objdiff with typed kind and request fields.
- Matched all eight M1-T356 functions in `game/unit_02047788`, with typed work fields and per-function behavior documentation.
- Matched the four remaining M1-T349 work-construction functions in `game/unit_020b1ab8`, including allocation failure and conditional coordinate offsets.
- Matched all eight M1-T353 CaveNpc callbacks at 100% objdiff, with typed work and record layouts and documented behavior.
- Matched all seven M1-T339 table operations in `game/unit_0206dddc`, with typed record layouts and per-function contracts.
- Matched all eight M1-T348 coordinate-offset and work-construction functions in `game/unit_020b1ab8` at 100% objdiff, with typed coordinate and work layouts.
- Matched all three M1-T347 record/metadata calculations in `game/unit_020ddeb0`, including six-entry exclusion scans, unsigned arithmetic, and result caps.
- Matched all eight M1-T346 resource access, descriptor forwarding, and phase helpers in `game/unit_020ddeb0`, with typed call contracts and per-function evidence.
- M1-T340: matched three area-record initialization and adjustment functions in game/unit_02097514; documented the remaining slot wrapper on the hard list.
- Matched M1-T329 `func_02071efc` (find-or-add named record) and `func_02072068` (dynamic-record mode step) in `game/unit_02071dc0`; the unit is now fully in C, with `Unk071dc0Store` typing the 0x1608-byte record store.
- M1-T338: verified eight table accessors in `game/unit_0206dddc` at 100% objdiff, with typed borrowed pointers and documented record offsets.
- Matched all three M1-T337 object selection functions in `game/unit_020b0e08` at 100% objdiff, with typed object views and documented weighting rules.
- Matched all eight M1-T336 functions in `game/unit_0210b4d0`, including cell state updates and paired map-code copying, with typed field views.
- Matched all eight M1-T1117 unit_0202f2a8 functions (game-state task mode latch/dispatch, visor refresh, map reload sequence, sorted-list range marking, fixed-point lerp) at 100% objdiff.
- Matched both game/unit_0206f6e4 VER resource loading and legacy record conversion functions at 100%, with typed layouts and format contracts.
- Matched all five M1-T330 slot-bank and record initialization functions in `game/unit_0206d950`, with typed layouts and per-function contracts.
- Matched the remaining five M1-T317 functions in `game/unit_0211ec7c` (descriptor fill, work init, label formatting, scale update, state-1 tick) at 100% objdiff; the TU is now fully C, with the work struct extended to its 0x31c size.
- Matched all eight M1-T328 record setup, lookup, clearing, and mode helpers in `game/unit_02071dc0` at 100% objdiff.
- Matched all eight M1-T324 game/unit_020fd5a4 resource, coordinate, and mode-dispatch functions with typed contracts and assembly evidence.
- Matched all seven M1-T322 functions in `game/unit_02039774` at 100% objdiff; added typed FLW0 section parsing, work allocation, list operations and cleanup contracts.
- M1-T318: matched the graphics reset and sort comparator in `game/unit_020ee01c`; documented the remaining task callback on its hard list.
- Matched M1-T310 `func_02125dcc` (record/buffer initializer) in `game/unit_02125d84` at 100% objdiff.
- Matched M1-T307 `func_0209d1cc` (effect spawn with kind-based placement and name-suffix modes) in `src/game/unit_0209d060.c` at 100% objdiff.
- Verified all eight M1-T316 state callbacks in `game/unit_0211ec7c` at 100% objdiff; added typed work pointers, state fields, and per-function contracts and evidence.
- Matched `func_020fb858` (M1-T314), the paged-list drawing callback, with typed work and draw-descriptor views.
- Matched all three M1-T313 callback allocation, phase update and nearby-record scan functions in `game/unit_020b1fa0` at 100% objdiff, with typed local views and per-function evidence.
- Matched all seven M1-T312 queue, record-selection, and callback descriptor functions in `game/unit_0211d120` with typed field views and per-function documentation.
- M1-T311: verified the typed record comparator in `game/unit_02100414` at 100% objdiff; documented the initializer’s remaining scheduling mismatch on the hard list.
- Matched all eight M1-T309 packed-shape, record lookup, cleanup, fill, and tile-write helpers at 100% objdiff.
- Matched all three M1-T299 work-area sequence functions in `game/unit_020edc78` at 100% objdiff, with typed parameters and documented state transitions.
- Matched M1-T308 cell-check and three-slot lookup functions in `game/unit_021214e0`; documented the remaining rendering function on its hard list.
- Matched all eight M1-T306 singleton work helpers in `src/game/unit_0209d060.c`, including allocation and optional parent linking, with typed contracts and instruction evidence.
- Matched all three M1-T301 functions in `game/unit_02122a78`, with typed callback state and documented resource/handle initialization.
- Matched seven M1-T1116 unit_0202f2a8 functions (direction tables, counter targets, game-state start-up, fixed-point helpers) at 100% objdiff; func_0202fc50 is on the hard list.
- Matched all seven M1-T300 functions in `game/unit_02115fbc` at 100% objdiff, with typed resource/state/record views and per-function contracts.

- Reconstruct all four NitroSystem G3D animation unlink and texture-size routines in libs/unknown/lib_02021920.

- Add matching C for all three sdk_02027dac NitroSystem visibility and basic joint-transform routines.

- Match all eight requested CRI `cri_0207c82c` record helpers with typed fields and instruction-based contracts.

- Matched all eight M2-T022 CRI record helpers with typed fields and documented instruction evidence.

- Added C for eight lib_020b9c3c script command wrappers with operand and result contracts.

- Add matching C for the eight M2-T032 script request handlers in `libs/unknown/lib_020b9a38.c`.

- Add matching C for the eight M2-T034 script request wrappers in `libs/unknown/lib_020ba474.c`.

- Add matching C for eight fixed-selector wrappers in `libs/unknown/lib_020ba05c`, with instruction-based contracts.

- Match all six NitroSDK sdk_02004760 OBJ palette, OAM and character transfer functions at 100% objdiff.

- Match all five NitroSDK screen-base pointer helpers in sdk_020039a4 with typed C and register contracts.

- Match eight NitroSDK VRAM reset/disable wrappers in `libs/NitroSDK/sdk_02003568.c`, with typed bank helpers and known-source evidence.
- Added matching C for eight `libs/unknown/lib_020ba264` script wrappers, with typed declarations and instruction-based contracts.

- Match all six NitroSDK sdk_0200454c geometry matrix and palette transfer helpers, with typed contracts and source evidence.

- Match all four `libs/NitroSDK/sdk_0205e800` routines, including bounded input adjustment and global setters.
- Match all eight `libs/unknown/lib_02049998` packed-status and paired-record helpers with typed layouts and per-function contracts.

- Reconstruct the NitroSystem Si3D joint-scale routine in `libs/unknown/lib_02028810.c`.
- Add matching C for eight script request/result wrappers in `libs/unknown/lib_020b9820`.

- Added matching C for the eight M2-T071 CRI word-pair setters and indexed worker wrappers, with instruction evidence and typed contracts.

- Match all four game/unit_02112714 functions, including descriptor and work record initialization.
- Match all four remaining game/unit_0203c6a4 handlers, including the shared worker dispatcher.
- Verified all eight M1-T296 handlers in `game/unit_0203c6a4` at 100% objdiff, with typed forwarding declarations and instruction-based contracts.
- Matched four M1-T293 callbacks/submission helpers in `game/unit_0211f894` at 100%; documented the remaining six-strip helper on its hard list.
- Added matching C for both M1-T282 request state machines in `game/unit_02037dd4`, with typed parameters and per-function contracts.
- Matched all eight M1-T285 handle and row-transition functions in `src/game/unit_0204459c.c`, with typed work/table layouts and per-function contracts.
- Matched all four M1-T283 functions in `game/unit_0203845c`, including scanline synchronization, relative-entry resolution, and three-channel pool submissions.
- Matched the remaining seven M1-T274 functions in `src/game/unit_020fd268.c` (state stepper, draw pass, work creation and init) at 100% objdiff; the TU is now fully C.
- Verified seven M1-T268 resource/grid helpers at 100% objdiff, added behavior contracts, and documented the resource loader store-scheduling mismatch on the hard list.
- Verified all eight M1-T273 singleton accessors and setters at 100% objdiff, with typed work fields and per-function behavior evidence.
- Matched both M1-T267 current-item handlers in `src/game/unit_020466a4.c`, with typed record views and documented status/update behavior.
- Matched M1-T266 `func_0203812c` at 100% objdiff with typed record, input, and resource dictionary views.
- Verified the two M1-T265 callback wrappers at 100% objdiff with typed declarations; documented the remaining command handler on the hard list.
- Matched all three M1-T264 functions in `src/game/unit_02047c8c.c` at 100% objdiff, with typed partial layouts and per-function evidence.
- Verified `Unk0202dcfc_InitWorker` (M1-T256) at 100% objdiff and documented its field resets and callers.

- Match both game/unit_02115ca0 sequence and drawing functions to the original ARM code.
- Matched six M1-T261 functions in `game/unit_020eef2c`, including the timed transition handler; documented the remaining message dispatcher on the hard list.
- Matched all four M1-T260 state-transition and linked-cell functions in `src/game/unit_0209e418.c`, with typed temporary contexts and grid records.
- Verified the eight M1-T255 functions in `game/unit_0202dcfc` at 100% objdiff. They now take typed pointers instead of raw offsets and have per-function evidence comments.
- Matched both M1-T257 functions in `game/unit_020f868c` with typed work views and documented state-sequence behavior.
- Gave the five M1-T251 handlers in `game/unit_0203ce68` a typed work struct, real callee prototypes and comments, still 100% objdiff; added `include/game/unit_0203ce68.h`.
- Verified all eight M1-T253 worker helpers at 100% objdiff; typed direct worker parameters and documented instruction evidence and absent-manager defaults.
- Matched all four M1-T252 trial and weighted-selection functions in `src/game/unit_020e5cb8.c` at 100% objdiff with typed data views.
- Verified all eight M1-T250 handlers in `game/unit_0203ce68` at 100% objdiff, with explicit result forwarding, typed operand contracts, and per-function instruction evidence.
- Matched both M1-T249 entry-submission and segmented-bar functions in `src/game/unit_020de37c.c`; documented record layout and integer rounding contracts.
- Matched all five M1-T246 battle event resource and record-selection functions at 100% objdiff, with typed layouts and behavior documentation.
- Matched all eight M1-T244 stack-state functions at 100% objdiff, with typed entry/state layouts and documented mode-dependent push/pop behavior.
- Matched both option-check and selection-dispatch functions in `src/game/unit_020f0be0.c`; documented their typed views and observed behavior.
- Matched all three M1-T239 functions in `src/game/unit_020fa520.c` at 100% objdiff, with typed descriptor, record and work views and per-function contracts.
- Matched `func_02124338` (work-block setup in `game/unit_021241ec`) at 100% objdiff and typed the full 0x40-byte work struct; the other three M1-T228 functions are confirmed at 100%.
- Matched both callbacks in `game/unit_020b17f4`: frame-state progression and interpolated entry drawing, with typed work fields and per-function contracts.
- Matched `func_02099494` (696-byte centered strip drawing callback) at 100% objdiff with typed work fields and per-function documentation.
- Matched all eight M1-T1115 action-flag, descriptor-transition and map-work functions at 100% objdiff, with typed contracts and per-function evidence.
- Verified all eight M1-T227 initialization, forwarding, teardown and optional-work setters at 100% objdiff; added typed callee declarations and corrected the unit hard list.
- Matched seven M1-T1139 numeric-output and selection routines at 100% objdiff; documented the remaining record collector on the hard list.
- Matched all eight M1-T225 functions in `game/unit_020e675c` at 100% objdiff, including the byte/halfword table searches; documented typed contracts and instruction evidence.
- Matched eight more `src/game/unit_0202f2a8.c` functions (M1-T1114): two grid-cell handler dispatchers, a heading-step probe, a task creator, a cell sound-id latch, a tally counter, a resource-36 u16 copy and a record insertion sort.
- Matched all eight M1-T1138 game/unit_020bd5f0 cleanup, mapping, record refresh and selection setup routines at 100% objdiff.
- Matched M1-T223 `func_020b0d48` at 100% objdiff; documented its ten-entry filtering, fallback, and random-selection contract.
- Verified the four M1-T181 game/unit_0203bba4 callbacks at 100% objdiff; added typed helper declarations and documented argument conversions, substate updates and readiness checks.
- Matched all eight M1-T1113 resource, action, state-reset and grid helpers at 100% objdiff, with typed contracts and per-function documentation.
- Matched `func_020f82e0` (M1-T218), the per-frame state update in `src/game/unit_020f81a4.c`, at 100% objdiff; the callback fields at +0x8c..+0xa0 are now typed.
- M1-T203: `src/ImageBg.c` now has matching C for `func_020e5580` (work-task creation) and `func_020e5664` (mode-dispatch update callback); all 13 ImageBg functions are at 100%.
- Matched all eight M1-T190 callbacks and state initialization functions in `src/game/unit_020cd470.c` at 100% objdiff, with typed layouts and per-function evidence.
- Matched `func_020a25e0` and the seven M1-T183 work-field predicates in `game/unit_020a23f4` at 100% objdiff; replaced raw offsets with a typed `Unk0a23f4Work` struct and documented each contract.
- Verified all eight M1-T180 callbacks in `src/game/unit_0203bba4.c` at 100% objdiff, with typed work-area/context struct views (`include/game/unit_0203bba4.h`), consistent prototypes, behavior contracts, and per-function documentation.
- Matched eight additional game/unit_020bd5f0 input, list, range and setup routines.
- Matched `func_02036068` and rewrote the seven other M1-T1112 functions in `src/game/unit_0202f2a8.c` on typed struct views with contract comments, replacing their raw `FIELD` offsets. All eight are at 100% objdiff.
- Matched seven M1-T222 arithmetic, query-limit, and comparison functions in `src/game/unit_020b0b5c.c`; documented the remaining fixed-point function and its 99.33% candidate on the hard list.
- Matched all six M1-T220 area-query and cell-update functions in `src/game/unit_021159f8.c`; added typed field views and per-function contracts.
- Matched all eight M1-T217 functions in `src/game/unit_020f81a4.c` at 100% objdiff, with typed object fields and callbacks and per-function evidence.
- Matched all eight work-area and packed-pair functions in `src/game/unit_0209727c.c` at 100% objdiff; added typed contracts and per-function evidence.
- Matched all four M1-T212 script handlers in `game/unit_0203d494` at 100% objdiff; documented query counting, numeric conversion, and state-setting argument forwarding.
- Matched all four game/unit_021225bc predicates and cell update functions with typed local views and per-function evidence.
- Matched all six M1-T205 area-byte, resource-entry and pair-scaling functions in `src/game/unit_020981dc.c` at 100% objdiff, with typed records and per-function contracts.
- Verified all eight M1-T202 ImageBg helpers at 100% objdiff; added typed work fields, explicit call contracts, and per-function assembly evidence.
- Matched all five `game/unit_020a4e48` brightness-state functions at 100% objdiff, with typed parameters and per-function evidence.
- Matched all seven M1-T200 functions in `game/unit_0203d930`, with typed borrowed work views and per-function evidence documentation.
- Matched all six M1-T199 work initialization, descriptor and state callback functions in `game/unit_020ee454` at 100% objdiff with typed local layouts.
- Matched all four M1-T194 singleton callback-task and packed-color functions in `src/game/unit_020fcfe4.c` at 100% objdiff, with typed work fields and per-function documentation.
- Matched all four M1-T192 option setup, phase update and resource submission functions in `src/game/unit_020d1a18.c` at 100% objdiff; added typed layouts and per-function documentation.
- Match all eight M1-T191 context, dispatch, and record-comparison functions in `game/unit_020f0eac` at 100% objdiff with typed views and per-function evidence.

- Matched both game/unit_0209ebd0 cell-update and coordinate-work functions.
- Matched all six M1-T188 bounded selection movement and dispatch functions at 100% objdiff, with typed state fields and per-function contracts.
- Match all five M1-T184 game/unit_020f0510 functions with typed borrowed state and record views; document each function and its input contracts.
- Verified all eight M1-T182 scan-visor work wrappers at 100% objdiff; added typed declarations, preserved predicate return values, and documented call and offset evidence.
- Matched all four M1-T177 work callbacks and constructor in `game/unit_02109dcc` at 100% objdiff with typed layouts and documented contracts.
- Verified all eight M1-T1111 counter, pending-action, buffer and resource helpers at 100% objdiff; documented their contracts and replaced integer context addresses with typed pointers.
- Matched all three M1-T172 mode-transition functions in `src/game/unit_0209e96c.c` at 100% objdiff, with typed cell/record views and per-function contracts.
- Matched `func_020fef0c` (singleton task creation) in `src/game/unit_020fedd4.c` and typed the TU's 36-byte task object; all 16 functions there are at 100% objdiff.
- Matched M1-T166's `func_020cb0d0` and `func_020cb12c` (group-14 table index lookups) in `src/game/unit_020cb0d0.c` at 100% objdiff.
- Matched Unk0f8448_GetEntry, func_020f84f4 and func_020f8558 in game/unit_020f8448 (M1-T151) at 100%, with typed entry, state, context and work-area structs.
- Matched `func_020e6708` (5-entry ring buffer of recent bit writes) in `src/game/unit_020e651c.c` and documented all eight M1-T147 functions.
- Matched all eight M1-T141 handlers in `src/game/unit_020bb908.c` at 100% objdiff with typed entry/work struct layouts.
- Matched all five M1-T139 functions in `src/game/unit_02116360.c` at 100% objdiff, with typed entry/cell fields and per-function documentation.
- Matched M1-T136 `func_020bbed4` in `src/game/unit_020bbd6c.c` at 100% objdiff; every function in that TU is now C.
- Matched the M1-T130 record factory `func_020fec84` and per-frame step `func_020fecfc` in `src/game/unit_020feba0.c` at 100% objdiff (with `Unk0feba0_Unk_0fed7c`, all three task functions now in C).
- Verified the three M1-T118 handlers in `src/game/unit_0203c474.c` at 100% objdiff: replaced raw offsets with typed owner/worker views, gave their callees real prototypes, and documented each function.
- Matched seven M1-T1136 lookup, descriptor and selection helpers at 100% objdiff; documented the reverse-lookup compiler differences on the unit hard list.
- Verified all eight M1-T1110 state, grid and dispatch helpers at 100% objdiff; added typed work-area/action/state views and per-function behavior documentation.
- Matched all seven M1-T173 functions in `src/game/unit_020efb90.c` at 100% objdiff, including the row submission loop and event/mode filters; added typed contracts and per-function documentation.
- Matched all six M1-T169 work-block functions in `src/game/unit_020fbc74.c` at 100% objdiff, with typed fields and per-function contracts.
- Verified all eight M1-T167 singleton accessors and forwarding helpers at 100% objdiff; added typed callee parameters, contracts, and instruction evidence.
- Matched all eight M1-T165 record lookup, comparison and packed-field helpers in `src/game/unit_020cb0d0.c` at 100% objdiff with typed contracts and per-function documentation.
- Matched all three game/unit_020964f8 functions, including the six-ID packed-record selector, with typed views and per-function documentation.
- Matched all three M1-T162 state-sequence and cleanup functions in `src/game/unit_02039520.c`; documented typed work-block boundaries and null-input contracts.
- Matched all six functions in `src/game/unit_020d1c98.c`, with typed partial work/resource layouts and per-function documentation.
- Matched all eight M1-T157 functions in `src/game/unit_02109230.c`, with typed record/work layouts and per-function documentation.
- Matched all seven M1-T156 operand handlers in `src/game/unit_0203dbbc.c` at 100% objdiff, with typed field layouts, callee parameters and per-function evidence.
- Matched all seven M1-T155 functions in `src/game/unit_0203be10.c` at 100% objdiff, with typed callback prototypes and documented mode dispatch, polling, and slot transitions.
- Verified all eight M1-T150 work accessors, thunks, subtraction helper and initializer at 100% objdiff; typed initializer storage, callees and callback, and documented original-instruction evidence.

- Matched all seven functions in game/unit_02124e68, including callback initialization and interval updates.
- Matched both M1-T148 functions in `src/game/unit_020f6f48.c` at 100% objdiff, with typed reset-state and record layouts and per-function documentation.
- Matched all eight M1-T146 bit-field wrappers and flag helpers in `src/game/unit_020e651c.c` at 100% objdiff, with typed target signatures and per-function evidence.
- Matched five M1-T145 transition helpers in `src/game/unit_0209e72c.c`; documented the remaining conditional-move ordering mismatch in the unit hard list.
- Matched both M1-T144 functions in `src/game/unit_0209846c.c`, with typed layouts and documentation of record collection and weighted field aggregation.
- Matched all five M1-T138 functions in `src/game/unit_020f077c.c` at 100% objdiff, with typed work/descriptor layouts and per-function behavior documentation.
- Matched all five M1-T137 functions in `src/game/unit_020ef958.c` at 100% objdiff, with typed work/descriptor layouts and per-function documentation.
- Matched all eight M1-T135 handlers in `src/game/unit_020bbd6c.c` at 100% objdiff, with typed work/record layouts and per-function evidence.
- Matched all eight M1-T134 entry access, key search, and block copy functions in `src/game/unit_0206e2a0.c`, with typed layouts and per-function contracts.
- Matched all seven M1-T131 functions in `src/game/unit_021122bc.c` at 100% objdiff, with typed cell/work/resource layouts and per-function documentation.
- Matched all eight M1-T129 shared-work functions in `src/game/unit_020feba0.c` at 100% objdiff, including the completion predicate, with typed parameters and per-function documentation.
- Verified all eight M1-T117 handlers at 100% objdiff; typed their callee declarations, made the argument flow into `func_0205e590` explicit, and documented their observed behavior.
- Verified all eight M1-T1135 context and id-query functions in `src/game/unit_020bd5f0.c` at 100% objdiff; added behavior contracts and per-function documentation.
- Verified the eight M1-T1109 functions in `src/game/unit_0202f2a8.c` at 100% objdiff: replaced raw offsets with typed GameState-tail, action and slot-block views, gave `Unk02f2a8_Unk_02f8ac` and `Unk02f2a8_DirToAngle` real prototypes, commented each function and added a per-function doc entry.
- Verified all five M1-T115 table, flag, and pair helpers at 100% objdiff; documented index contracts and instruction evidence.
- Verified the eight M1-T1108 decompiler-derived functions in `src/game/unit_0202f2a8.c` at 100% objdiff: typed the work-area meter/direction members and the action/count/GameState-tail views, gave every target a behaviour comment, and added a per-function doc entry.
- Verified the eight M1-T1107 functions in `src/game/unit_0202f2a8.c` at 100% objdiff: added typed local views for the borrowed work area and the GameState sub-blocks, gave `Unk02e000_GetWorkArea` and the other borrowed accessors real prototypes, added behaviour comments to the flag clear, optional-block getters, the 0x24-scoped selector call, grid forwarding call, root setter and 45x40 bounds test, and gave each a per-function doc entry.
- Verified the eight M1-T1106 grid/cell functions in `src/game/unit_0202f2a8.c` at 100% objdiff; replaced the last raw-offset bodies (`Unk_033ac8`, `Unk_034a8c`) with typed game-state/object accesses and gave every target a per-function doc entry.
- Matched `func_021059ec` in `src/game/unit_02100810.c` (saved-record comparison) at 100% objdiff, using typed saved-id list access; documented the six remaining M1-T1096 functions and their trials on the unit hard list.

- Matched `func_0204372c` (the 1916-byte 7x7 map-icon dispatcher) in `src/game/unit_0203e43c.c` at 100% objdiff; documented the four remaining M1-T1092 large update/draw functions and their measured candidates on the unit hard list.
- Matched two of the eight M1-T1091 targets in `src/game/unit_0203e43c.c` at 100% objdiff: the 392-byte context-checked icon drawer and the 620-byte icon-id dispatcher. Added typed prototypes for the two blit helpers and documented the six remaining hard targets.
- Match three more game/unit_0203e43c functions: coordinate clamping, clipped byte-surface fill, and draw-entry selection; document five remaining hard targets.
- Verified the eight M1-T1105 functions in `src/game/unit_0202f2a8.c` at 100% objdiff. The four decompiler-derived ones (035ec4, 030478, 030578, 033890) now have typed parameters with small local structs and per-function comments.
- Corrected the M1-T1095 record window layout to hold its tenth populated id while preserving the nine-row drawing limit and +0x2000 flag offset.
- Matched all eight M1-T1095 functions in `src/game/unit_02100810.c` at 100% objdiff (work release, list rebuilds, two record-save paths, the metadata row drawer, record sorting, and the nine-row window), with typed parameters and per-function documentation.
- Matched both functions in `src/game/unit_020f8998.c` (empty callback and the 556-byte grid-interaction state machine) at 100% objdiff, with typed work/cell layouts and per-function documentation.
- Matched all five M1-T119 functions in `src/game/unit_02047338.c` at 100% objdiff, including the 312-byte `func_02047338` state dispatcher, with typed parameters and per-function documentation.
- Verified the eight M1-T116 scan-visor action handlers in `src/game/unit_0203c474.c` at 100% objdiff; added typed callee prototypes and behavior comments, with per-function evidence in `docs/functions/game-unit-0203c474.md`.
- Verified and documented the eight M1-T114 accessors in `src/game/unit_0202f078.c` at 100% objdiff, replacing raw offsets with typed work-block fields in `docs/functions/game-unit-0202f078.md`.
- `src/game/unit_020bd5f0.c`: M1-T1134 functions at 100% objdiff, including the work-area flag test `func_020c1968`; all eight have typed parameters, behaviour comments and doc entries.
- Matched all seven M1-T113 functions in `src/game/unit_020f09b4.c` (empty callback, interworking thunk, two work-object callbacks, index mapping, per-entry list walk, and mode-filtered helper call) at 100% objdiff, with typed work fields and per-function documentation.
- Matched `func_0203e684` and `func_0203fa84` in `src/game/unit_0203e43c.c` (100% objdiff), documented three already-matched M1-T1089 functions; `func_02044114`, `func_02044264`, `func_020442fc` are on the hard list in the unit doc.
- Replaced M1-T1080 raw node, work and global field accesses with typed layouts and made the fallback table resolver return a pointer.
- Matched seven M1-T1080 unit_020aa118 dispatch, table and temporary-list functions at 100% objdiff; documented the remaining descriptor submission function and its measured trials on the hard list.
- Matched seven of the eight M1-T1079 unit_020aa118 functions at 100% objdiff (node append/free, unique-id insert, record forwarding, group flag clear, list insert) and documented `func_020aa298` with its measured matching trials on the hard list.
- Verified all eight M1-T1122 functions in `src/CampStatus.c` at 100% objdiff, adding the missing `func_020dcb44` flag setter, typed struct fields, and per-function doc entries.
- Verified the eight M1-T1104 functions in `src/game/unit_0202f2a8.c` at 100% objdiff (three empty callbacks, two thunks, the game-state getter, the SDK range callback and the +0x74F4 field getter), with typed signatures and per-function comments.
- Verified all eight M1-T1088 table, entry, coordinate, and flag-count functions in `src/game/unit_0203e43c.c` at 100% objdiff; documented their contracts and typed the draw-entry setup parameters.
- Verified all eight M1-T1087 functions in `src/game/unit_0203e43c.c` at 100% objdiff; documented mode/counter/table operations and acquisition validation helpers, and typed the paired-byte copy.
- Verified all eight M1-T1078 table, record, and item helpers at 100% objdiff; documented their contracts and corrected stale task status.
- Verified all eight M1-T1077 list/table/work helpers at 100% objdiff and documented their parameter contracts and observed behavior.
- Matched M1-T1075 `func_02072374` at 100% objdiff with typed pair-matrix and display state; documented failed compiled C trials for all four deferred targets in the unit hard list (including three new decompiler-assisted trials).
- Matched M1-T107 `func_020caea8`, including position-record path formatting, loading, and selector restoration.
- Matched six M1-T1052 UniteEvent functions at 100% objdiff (initialization, input transition, two draw callbacks, teardown and coordinate layout); documented the remaining update state machine in the hard list.
- Matched all eight M1-T1094 functions in `src/game/unit_02100810.c` at 100% objdiff, including record conversions, percentage counters, drawing callback and wrappers.
- Matched all eight M1-T1093 functions in `src/game/unit_02100810.c` at 100% objdiff, with typed work/table layouts and per-function documentation.
- `src/game/unit_02122850.c`: completed the eight M1-T109 functions — the callback-table initializer, state dispatch, Camp/camp_BG setup, release path and four callbacks now all match at 100% objdiff, with typed work layout and per-function docs.
- Typed and documented the eight M1-T1086 functions in `src/game/unit_0203e43c.c` (all 100% in objdiff), including the `/10` clamp helper, the counter setter/getter pair, and the table-registration thunk.
- Matched all seven M1-T108 callbacks in `src/game/unit_020ee6dc.c` at 100% objdiff, including the 300-byte list drawing callback, with typed work fields and per-function documentation.
- `src/game/unit_020aa118.c`: added the matching `func_020ab4d4` record bit-set helper and completed the M1-T1076 eight-function set; documented every function in `docs/functions/game-unit-020aa118.md`.
- Matched all eight M1-T1074 functions in `src/game/unit_02072238.c` (three empty callbacks, the VLA id-list builder and the panel/list drawing helpers) at 100% objdiff, with typed work/panel layouts and per-function documentation.
- Finished `src/game/unit_020caea8.c`: added the `func_020cafbc` pair search and documented/types the seven other M1-T106 functions, all at 100% objdiff.
- Matched all eight M1-T1051 functions in `src/UniteEvent.c` (fusion event descriptor, message handler, id/state setters, effect loader and slot loader) at 100% objdiff, with typed work layouts and per-function documentation.
- Matched `func_020e1b10` and `func_020e2190` in `src/game/unit_020e1648.c` at 100% objdiff (work state machine and action state machine); documented `func_020e33b8`/`func_020e4344` and their register-allocation trials in the hard list.
- Matched all seven script-command handlers in `src/game/unit_020bbb44.c` at 100% objdiff, with neutral symbol names and per-function documentation in `docs/functions/game-unit-020bbb44.md`.
- Matched all eight M1-T1049 unit_020e1648 functions at 100% objdiff, including initialization, event handling, slot refresh, quantity input, sprite scaling and property/resource checks.
- Typed M1-T1048 shared handle/key views, sprite records and float scales; corrected animation-mode and teardown documentation.
- Matched six M1-T1048 unit_020e1648 functions at 100% objdiff (action step, range request, animation mode, resource teardown, sprite-slot setup and slot-list restart); `func_020e32e8` and `func_020e4e28` remain on the hard list with their matching trials documented.
- Matched all eight M1-T1047 unit_020e1648 functions, including slot append/advance, request submission and visible-handle refresh.
- Matched all eight M1-T1046 unit_020e1648 functions at 100% objdiff, with typed slot appending, state checks, request construction and capped shared-state updates.
- Matched all eight M1-T1045 functions in `src/game/unit_020e1648.c` at 100% objdiff: the handler-table initialiser, slot rank/lookup helpers, cursor-driven table walk, entry dispatch, and appended-range sort; typed the work fields and documented each function.
- Matched all eight M1-T1044 functions at 100% objdiff, including six-argument conditional forwarding and the work-kind predicate; made handle forwarding and work fields explicit.
- Verified all eight M1-T1043 functions at 100% objdiff; made lookup argument forwarding explicit, typed slot/global accesses, and documented each function’s instruction evidence.
- Verified all eight M1-T1042 functions in `src/game/unit_020e1648.c` at 100% objdiff and documented each one, including the slot accessor, state-word accessors, boolean toggle, and two-key comparator.
- Documented the three M1-T1041 callback functions `func_020b28e8`, `func_020b2dd0` and `func_020b363c`, verified at 100% objdiff, and the remaining rebuild function `func_020b4040` in the hard list with its measured matching trials.
- Matched four more M1-T1040 status-icon list functions in `src/game/unit_020b28e4.c` (state dispatch, record-row drawing, type-1 roster paging and the reserved first row) at 100% objdiff; typed the 96-byte draw-resource array and documented the four remaining hard functions and their matching trials.
- Matched all seven M1-T104 script handlers in `src/game/unit_020bb4c0.c` at 100% objdiff, including the 216-byte entry/weight selector, with typed record layouts and instruction-based documentation.

- Match seven game/unit_020b28e4 resource conversion, digit drawing, and roster functions; document the remaining cache function.
- Matched all eight M1-T1038 targets in `src/game/unit_020b28e4.c`, including resource cleanup, input dispatch, roster paging, and resource upload; documented typed layouts and instruction evidence.
- Matched all eight M1-T1037 functions in `src/game/unit_020b28e4.c` (100% objdiff), adding the entry-table lookup, two setters and their typed contracts.
- Matched three M1-T1036 battle-showing functions (entry drawing, EXP-gauge drawing and record-screen update); documented four unresolved targets and matching trials.
- Replaced M1-T1035 rank and draw offsets with typed layouts and structured draw dispatch; corrected EXP parameter documentation and reused message initialization while preserving matches.
- Matched all eight M1-T1035 battle-showing functions at 100% objdiff (task setup machine, EXP award/gauge calculation, rank publication, screen dispatch, selectable-entry sort, render path and EXP-gauge update); documented each function and the `data_0213cce0` rank table.
- Matched four M1-T1034 battle-showing functions (EXP-gauge creation, cleanup, entry thresholds and slot comparison) at 100% objdiff; documented matching trials and four remaining hard functions.
- Replaced M1-T1033 raw area/category offsets with typed fields and the fade alpha with a float, preserving all instruction matches.
- Matched all eight M1-T1033 battle-showing functions at 100% objdiff: EXP-gauge state switch, party-slot EXP step, entry append, even/odd animation set starts, entry-category lookup, resource dispatch and fade-in display submission.
- Matched all eight M1-T1032 battle-showing record dispatch, entry flag, task allocation and EXP threshold/increment functions at 100% objdiff, with typed contracts and assembly evidence.
- Verified all eight M1-T1031 battle-showing cleanup/resource callbacks and EXP gauge helpers at 100% objdiff; added typed cleanup contracts and per-function evidence.
- Documented and typed the eight M1-T1030 functions in `src/BattleShowingTask.c` (four empty task hooks, the `+0x28` state getter, task creation/initialization, and the bounds-checked record lookup), all verified at 100% objdiff; doc entries in `docs/functions/battleshowingtask.md`.
- Matched M1-T1024 staged initialization and chance/rank selection at 100% objdiff; documented the remaining pair-selection routine and matching trials.
- Added four M1-T1023 callback cleanup, object dispatch and resource-selection implementations; documented four remaining hard functions and matching trials.
- Matched all eight M1-T1022 owner initialization/cleanup, record-search and dispatch functions at 100% objdiff, with typed layouts and per-function contracts.
- Replaced M1-T1021 allocation, selection-work and dispatch-owner offsets with typed fields; documented the address-valued coordinate call while preserving all instruction matches.
- Matched all eight M1-T1021 resource-selection, handle initialization and dispatch functions at 100% objdiff, with typed parameters and instruction-based contracts.
- Matched all eight M1-T1020 callback, allocation, resource conversion and record predicate functions at 100% objdiff, with typed helper arguments and instruction-based contracts.
- Verified all eight M1-T1019 functions at 100% objdiff, made handle/resource arguments explicit, and documented table indexing, mode dispatch and record predicate contracts.
- Verified all eight M1-T1018 functions at 100% objdiff, with typed object fields, explicit lookup-result forwarding and table-selector fallback, and instruction-based contracts.
- Re-verified the eight `src/game/unit_02065e88.c` object accessors (field setters and the empty `066c90` callback) at 100% objdiff and documented each function's stored offset and contract.
- Matched all three M1-T1016 transition, neighborhood update and cell-kind dispatcher functions at 100% objdiff, with typed layouts and per-function documentation.
- Matched seven M1-T1015 cell-kind, directional map, slot setup and resource callback functions at 100% objdiff; documented the remaining area update routine and its register-allocation mismatch in the hard list.
- Matched six M1-T1014 functions in `src/game/unit_0209a268.c` at 100% objdiff (work-array add/copy, variant re-insertion, callback teardown, the 41-kind mask jump table, and the kind-1/kind-2 transition handlers); documented the two remaining map-test functions with their single register-allocation mismatch in the hard list.
- Matched seven M1-T1013 entry, transition, map-test and message functions at 100% objdiff; documented the remaining grid initializer in the hard list.
- Corrected M1-T1012 work-area and record accesses to typed fields and clarified record-value and state-update documentation.
- `src/game/unit_0209a268.c`: matched all eight M1-T1012 functions at 100% objdiff (entry allocation, entry lookup, position classification, handler-table setup, and the kind-specific record byte readers), with typed prototypes and per-function documentation.
- Verified seven M1-T1011 functions at 100% objdiff, added the nullable record classifier, and documented the remaining entry-scan register-allocation mismatch.
- Corrected M1-T1010 body-field access and bit-setter/record-lookup prototypes while preserving 100% instruction matches.
- `src/game/unit_0209a268.c`: matched all eight M1-T1010 functions at 100% objdiff, including `func_0209b720`, with typed context fields and per-function documentation.
- `src/game/unit_0209a268.c`: added the missing `func_0209a48c` bit test (typed, documented), so all eight M1-T1009 functions now match at 100% in objdiff.
- Replaced unit_02090e60 refresh offsets with typed fields and pointer parameters, corrected the +0x3e0 helper flag description, and documented disassembly-led trials of the two large state functions.
- `src/game/unit_02090e60.c`: matched `func_020934c8` (list refresh, 100% objdiff); documented `func_020935b8`, `func_020937a0`, `func_02092624` and `func_02090e60` as hard functions in `docs/functions/game-unit-02090e60.md`.
- Corrected the YDM release function to accept its typed owner and added explicit helper prototypes.
- Verified all five YDM loader/section accessors in `src/game/unit_020392f8.c` at 100% objdiff, with typed `YdmFile`/`YdmHeader` layouts, cited path format strings, and per-function documentation.
- Matched all eight M1-T094 functions in `src/game/unit_021124f0.c` at 100% objdiff, including the event-flag position gate and the request-39 sender, with typed work/object/request layouts and per-function documentation.
- Matched and documented all five `unit_020a1418` resource-19 lookups at 100% objdiff: binary search by id, scan by packed value, record validity predicate, and the kind-filtered id collector.
- Matched all six functions in `src/game/unit_0203de08.c` at 100% objdiff, including the five- and four-selection `func_0204c804`/`func_0204c8f4` handlers, with per-function documentation.
- Matched all eight M1-T083 functions in `src/game/unit_020bb6e8.c`, including the `func_020bb7e4` flag handler, with typed work/flag layouts and per-function documentation.
- Matched and documented all five functions in `src/game/unit_02047fb4.c` (talk-tone and effect work handlers) at 100% objdiff, with typed work layouts and the effect spawn/teardown flow.
- Matched all five functions in `src/game/unit_02047568.c` at 100% objdiff, with instruction-based comments and per-function documentation.
- Matched all six functions in `src/game/unit_0203ca38.c` at 100% objdiff, including the 136-byte `func_0203cb7c` mode dispatcher, with per-function documentation.
- Matched `func_0211f0a0` in `src/game/unit_0211f0a0.c` (three-entry gauge draw) at 100% objdiff, with a typed work layout and per-function documentation.
- Matched all six functions in `src/game/unit_0203b988.c` at 100% objdiff, including the 216-byte `func_0203b9dc` mode dispatcher, with per-function documentation.
- Verified six `unit_0202ee5c` accessors at 100% objdiff, added typed contracts, and documented the remaining list assembly function in the hard list.
- Matched all seven M1-T064 handlers in `src/game/unit_0203c05c.c`, including mode dispatch, with typed work fields and documented argument contracts.
- Verified all six M1-T059 handlers at 100% objdiff, with typed lookup fields, explicit setter arguments, and instruction-based documentation.
- Matched and documented all eight M1-T058 functions in `src/game/unit_020bb2b0.c`, with typed lookup fields and explicit record-result forwarding.
- Corrected the M1-T055 slot request prototype and documented its null request block.
- Matched all six M1-T055 handlers in `src/game/unit_0203e02c.c`, with typed arguments and documented mode dispatch and worker control.
- Matched five M1-T054 argument handlers in `src/game/unit_0203cc58.c`; documented the remaining shared helper in the hard list.
- Completed M1-T051: all four task functions in `src/game/unit_02124c5c.c` match at 100%, including predicate-based argument selection and typed stack payload construction.
- Verified all eight M1-T050 functions in `src/game/unit_02124c5c.c` at 100%, with typed work fields, explicit callee parameters, and instruction-based documentation.
- Matched all seven functions in `src/game/unit_02100208.c`, with typed comparator records and documented ordering.
- Matched all four functions in `src/game/unit_020e78b8.c`, with typed work, message, and descriptor layouts.
- `src/game/unit_020df5b8.c`: all seven functions now have matching C, including entry checks, overlay thunks, and six-descriptor initialization.
- Match all six functions in `src/game/unit_020eed24.c`, with typed work layouts and documented callback/array operations.
- Represented the talk-tone work state's +0x40 owner id with a typed field and removed unsupported timing claims from its comments.
- `src/game/unit_020bbfa4.c`: finished the enemy talk tone TU — `func_020bc0b4` (TalkTone/Tone set selection, named from the `Data/Enemy/Talk/*` format strings) matched at 100%, the eight M1-T036 handlers and the release/selector helpers documented with typed structs; doc entries in `docs/functions/game-unit-020bbfa4.md`.
- Matched all five functions in `src/game/unit_02044394.c`, including shuffled entry initialization, with typed records and external call prototypes.
- Matched all eight functions in `src/game/unit_020eeb20.c`, with typed work layouts, callback setup, initialization, and state dispatch.
- Matched all five functions in `src/game/unit_020efdf4.c`, with typed parameters, partial object layouts, and per-function documentation.
- `src/game/unit_0203e23c.c`: matched `func_0203e2f8` (free-slot entry operation plus battle delta forwarding) at 100% in objdiff, completing the TU; declaration and doc entry added.
- Documented and typed the eight M1-T036 handlers in `src/game/unit_020bbfa4.c`, retaining their 100% objdiff matches.
- Documented and typed all eight matching argument-forwarding handlers in `src/game/unit_0203d72c.c`, including partial context and work-area layouts.
- Added documented, typed declarations and eight behaviour-based `ScriptCmd_*` aliases in `include/game/unit_0203e23c.h`, preserving the matching linker symbols.
- `src/game/unit_0203e23c.c`: the eight script command handlers `Unk03e23c_Unk_03e23c`…`Unk03e23c_Unk_03e3e4` cleaned up with real callee prototypes, address order and per-function comments (still 100% in objdiff); doc entries in `docs/functions/game-unit-0203e23c.md`.
- `src/game/unit_0203c274.c`: all four script command handlers (`func_0203c274` BGR555→RGBA colour command, `func_0203c320` mode switch, `Unk03c274_Unk_03c434`, `Unk03c274_Unk_03c45c`) in matching C with real prototypes (100% in objdiff); descriptive `ScriptCmd_*` aliases in `include/game/unit_0203c274.h`; doc entries in `docs/functions/game-unit-0203c274.md`.
- `src/game/unit_020b7898.c`: `Unk0b7898_Call_02052634` and `Unk0b7898_Unk_0b78b0` (callbacks in the function table at 0x0213d6f8) in matching C (100% in objdiff), with the real `Unk02cad4_Unk_02cbdc(u32)` prototype; doc entries in `docs/functions/game-unit-020b7898.md`.
- `src/game/unit_0212f7e4.c`: `func_0212f7e4` (forwarding thunk to `func_021301f0`, plain `b` via `#pragma interworking off`) in matching C (100% in objdiff).
- `src/game/unit_020fb634.c`: `func_020fb634` (paged list screen update state machine) in matching C with a typed `Unk0fb634Work` struct (100% in objdiff); proposed name `Unk0fb634_UpdateListScreen` as an alias in `include/game/unit_020fb634.h`.
- `src/game/unit_020ee904.c`: `func_020ee904`, `func_020ee958`, `Unk0ee904_Unk_0eeadc` in matching C with typed work structs (100% in objdiff); descriptive aliases `Unk0ee904_IsModeAvailable`, `Unk0ee904_SetupForState`, `Unk0ee904_ResetWork` in `include/game/unit_020ee904.h`.
- `src/game/unit_021250a8.c`: `func_021250a8`, `func_02125104`, `func_0212528c` (ImageBgDual3D task setup, message handler, activation) in matching C.
- `src/game/unit_02000c04.c`: `main` (ARM9 entry point and frame loop) in matching C.
- Matched `func_02126178` and `func_021261d8` in `src/game/unit_02126178.c` (100% in objdiff).
- Documented the two unmatched CRI `adxt_trap_entry`/`adxt_stat_decinfo` candidates and their hard-list status in `docs/functions/libs-cri-cri-0207f504.md`; both remain in the delink.
