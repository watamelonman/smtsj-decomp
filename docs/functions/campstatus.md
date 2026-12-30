# src/CampStatus.c

- `CampStatus_GetUnkField1c` (8 B): read the work word at +0x1c.
- `CampStatus_GetUnkField7494` (12 B): read the word at +0x7494.
- `CampStatus_GetUnk1a8` (20 B): read the shared-work word at +0x1a8.
- `CampStatus_SetUnk1a8` (20 B): write the shared-work word at +0x1a8.
- `CampStatus_GetUnk258` (20 B): read the shared-work word at +0x258.
- `CampStatus_SetUnk260` (24 B): set the flag at +0x260 to 1.
- `CampStatus_GetTableByte` (24 B): read `data_0213c60c[i]`, index 0 when `i >= 49`.
- `func_020dcb44` (24 B): set the flag at +0x250 to 1; name kept neutral because no
  caller or string evidence describes it.

## Hard list
- `func_020d80cc`: the 3220-byte combined unit page is still linked from the delink; see
  M1-T1132 for the reconstruction attempt and its remaining instruction differences.
- `func_020d3680`: matched 100% in `src/CampStatus.c`. The TU is compiled with mwccarm
  2.0/sp2p2 (`[tu_mwcc]` in `config/toolchain.toml`); sp2p3 and sp2p4 match too, while the
  default 2.0/sp1p5 places the mid-function literal pool one branch later.
- `CampStatus_Unk_0d34e4`: decompiler-derived
- `CampStatus_Unk_0d3510`: decompiler-derived

## Not done in M1-T1123
- `CampStatus_SetUnk240`
- `CampStatus_GetLinkUnk14`
- `CampStatus_Copy12c`
- `CampStatus_IsUnkF4F8Set`
- `CampStatus_Unk_0dcaac`
- `CampStatus_Unk_0d51cc`
- `CampStatus_Unk_0db338`: decompiler-derived
- `CampStatus_Unk_0db394`: decompiler-derived

## Not done in M1-T1124
- `CampStatus_Copy168`
- `CampStatus_ResetAnim`
- `CampStatus_Copy176`
- `CampStatus_Unk_0dbf24`
- `CampStatus_Unk_0dddf4`
- `CampStatus_Unk_0db288`

## Not done in M1-T1125
- `CampStatus_Unk_0d3624`
- `CampStatus_Unk_0db2dc`
- `CampStatus_Unk_0dca50`
- `CampStatus_Unk_0dd308`
- `CampStatus_Unk_0d35c0`
- `CampStatus_Unk_0dcad4`
- `CampStatus_Unk_0db214`
- `CampStatus_Unk_0dde3c`
- `CampStatus_Unk_0dd88c`: decompiler-derived

## Not done in M1-T1126
- `CampStatus_Unk_0d353c`
- `CampStatus_Unk_0ddb9c`
- `CampStatus_Unk_0db3e0`
- `CampStatus_Unk_0dc4a8`
- `CampStatus_Unk_0dcb68`
- `CampStatus_Unk_0ddb04`
- `CampStatus_Unk_0dc540`
- `CampStatus_Unk_0ddd2c`: decompiler-derived

## Not done in M1-T1127
- `CampStatus_Unk_0da670`
- `CampStatus_Unk_0dbd04`
- `CampStatus_Unk_0dc240`
- `CampStatus_Unk_0da8c4`
- `CampStatus_Unk_0dc184`
- `CampStatus_Unk_0dd910`
- `CampStatus_Unk_0dc2ec`

## Not done in M1-T1128
- `CampStatus_Unk_0db478`
- `CampStatus_Unk_0d6948`
- `CampStatus_Unk_0d8d60`
- `CampStatus_Unk_0dc5dc`
- `CampStatus_Unk_0db824`
- `CampStatus_Unk_0dc3b8`
- `CampStatus_Unk_0ddc20`
- `CampStatus_Unk_0dd9d8`
- `CampStatus_Unk_0d71bc`: decompiler-derived (struct cleanup)
- `CampStatus_IsUnkF4F8Set`: hand-matched
- `CampStatus_GetUnk1a8`: hand-matched
- `CampStatus_SetUnk1a8`: hand-matched
- `CampStatus_GetUnk258`: hand-matched
- `CampStatus_SetUnk260`: hand-matched
- `CampStatus_ResetAnim`: hand-matched
- `CampStatus_SetUnk240`: hand-matched
- `CampStatus_GetLinkUnk14`: hand-matched
- `CampStatus_GetTableByte`: hand-matched
- `CampStatus_Unk_0d51cc`: hand-matched
- `CampStatus_Copy12c`: hand-matched
- `CampStatus_Unk_0dcaac`: hand-matched
- `CampStatus_Unk_0dd308`: hand-matched
- `CampStatus_Unk_0d3624`: hand-matched
- `CampStatus_Unk_0d35c0`: hand-matched
- `CampStatus_Unk_0d353c`: hand-matched
- `CampStatus_Copy168`: hand-matched
- `CampStatus_Copy176`: hand-matched
- `CampStatus_Unk_0db214`: hand-matched
- `CampStatus_Unk_0db288`: hand-matched
- `CampStatus_Unk_0db2dc`: hand-matched
- `CampStatus_Unk_0dbf24`: hand-matched
- `CampStatus_Unk_0dca50`: hand-matched
- `CampStatus_Unk_0dcad4`: hand-matched
- `CampStatus_Unk_0ddb9c`: hand-matched
- `CampStatus_Unk_0dddf4`: hand-matched
- `CampStatus_Unk_0dde3c`: hand-matched
- `CampStatus_Unk_0db3e0`: hand-matched
- `CampStatus_Unk_0da670`: hand-matched
- `CampStatus_Unk_0dbd04`: hand-matched
- `CampStatus_Unk_0dc240`: hand-matched
- `CampStatus_Unk_0dc4a8`: hand-matched
- `CampStatus_Unk_0dc540`: hand-matched
- `CampStatus_Unk_0dcb68`: hand-matched
- `CampStatus_Unk_0ddb04`: hand-matched
- `CampStatus_Unk_0d6948`: hand-matched
- `CampStatus_Unk_0d8d60`: hand-matched
- `CampStatus_Unk_0da8c4`: hand-matched
- `CampStatus_Unk_0db478`: hand-matched
- `CampStatus_Unk_0db824`: hand-matched
- `CampStatus_Unk_0dc184`: hand-matched
- `CampStatus_Unk_0dc2ec`: hand-matched
- `CampStatus_Unk_0dc5dc`: hand-matched
- `CampStatus_Unk_0dd910`: hand-matched
- `CampStatus_Unk_0db910`: hand-matched
- `CampStatus_Unk_0dba84`: hand-matched
- `CampStatus_Unk_0dbbbc`: hand-matched
- `CampStatus_Unk_0dc3b8`: hand-matched
- `CampStatus_Unk_0dc908`: hand-matched
- `CampStatus_Unk_0dd9d8`: hand-matched
- `CampStatus_Unk_0ddc20`: hand-matched
- `CampStatus_Unk_0dbdac`: hand-matched
- `CampStatus_Unk_0d730c`: hand-matched
- `CampStatus_Unk_0d9d54`: hand-matched
- `CampStatus_Unk_0dd500`: hand-matched
- `CampStatus_Unk_0d6e10`: hand-matched
- `CampStatus_Unk_0d5d44`: hand-matched
- `CampStatus_Unk_0dcc00`: hand-matched
- `CampStatus_Unk_0d9830`: hand-matched
- `CampStatus_Unk_0da710`: hand-matched
- `CampStatus_Unk_0d78bc`: hand-matched
- `CampStatus_Unk_0d6120`: hand-matched
- `CampStatus_Unk_0d8e3c`: hand-matched
- `CampStatus_Unk_0d9388`: hand-matched
- `CampStatus_Unk_0dab5c`: hand-matched
- `CampStatus_Unk_0d5644`: hand-matched

## M1-T1129 verified matches

All eight functions below match the original ARM instructions at 100%. Names
remain neutral because the observed fields and calls do not establish gameplay
identities. Existing implementations were retained where already matching.

- `CampStatus_Unk_0dba84` (312 B): fills text slots from the borrowed entry
  returned by `func_020a1428`; differing packed values select icon 5.
- `CampStatus_Unk_0dbbbc` (328 B): fills the same slots using the borrowed
  record set from `func_020a1740`, with its own default icon.
- `CampStatus_Unk_0dc908` (328 B): releases both shared bust-up resource sets
  and their objects, then the additional object; clears released handle fields.
- `CampStatus_Unk_0d71bc` (336 B): draws frames 43 through 47 at the shared
  vertical offset. The last frame uses full opacity and layer 3.
- `CampStatus_Unk_0db910` (372 B): publishes record values to slots 1–3 or
  4–6 according to byte +2, publishing both nibbles only when different.
- `CampStatus_Unk_0dbdac` (376 B): composes two icons from the requested and
  player records; other record kinds delegate to `CampStatus_Unk_0db824`.
- `func_020dd364` (412 B): applies six ordered ID overrides to the packed
  state. A null ID list preserves state. Kinds 6 and 7 use fixed ID pairs;
  other kinds use four consecutive IDs derived from the kind. The caller
  supplies six readable halfwords. Separate loop counters for each path
  reproduce the original register allocation.
- `CampStatus_Unk_0da710` (436 B): draws a six-slot grid and optional pulsing
  selection cursor; reference IDs absent from the current list appear orange.
  Arrays contain six halfwords; the current list must exist when a reference
  list is supplied. Drawing borrows the object and arrays without retaining them.

## Layout

Shared types, extern data and prototypes live in `include/CampStatus.h`; the
matched function bodies stay in `src/CampStatus.c`. The split keeps both files
under the policy size limit and does not change the compiled translation unit.

Validation uses instruction comparison and the match/checksum gates; this card
requires no new behavioral tests. No M1-T1129 functions remain on the hard list.

## M1-T1130 verified matches

All eight functions match the original ARM instructions at 100%, verified
against the delinked object. Names remain neutral because the observed fields
and calls do not establish gameplay identities.

- `CampStatus_Unk_0da97c` (480 B): draws value b (mode 1) or a (other modes) in
  a stat slot using the comparison colour, and adds the 24-tick bobbing
  comparison arrow in mode 1.
- `CampStatus_Unk_0da0e0` (492 B): draws the five stat rows from the current,
  next and add values; when all ten shown values first match `unk_0118`, arms
  `unk_0114` and signals `func_020bc9f4` / `func_020bcacc`.
- `CampStatus_Unk_0dbf6c` (536 B): picks the selected list entry's id for the
  current screen mode, shows it (group 10) on `unk_00c8`, or clears it.
- `CampStatus_Unk_0d7680` (572 B): draws frames 5 and 0x41 with the shared
  horizontal offset and frames 0x21–0x27 with the shared vertical offset, then
  sets opacity for the final pass.
- `CampStatus_Unk_0dc6c0` (584 B): builds object [2] and both bust-up resource,
  animation, texture and object sets; objects use mode 0 when `unk_018c` is
  set, else 1. With `unk_00f4` set, object [2] starts on sequence 2.
- `CampStatus_Unk_0d6a24` (612 B): handler 0x1c teardown; releases the screen's
  resources, objects, both bust-ups and text objects and unloads groups 14, 13
  and 10.
- `CampStatus_Unk_0db548` (732 B): refreshes the icon line on `unk_00c8` for
  the current screen mode; with `unk_024a < 0` it shows the placeholder icons
  or clears the line, otherwise it calls the per-mode detail helpers.

- `func_020dd0a4` (612 B): handler 4 at `0x0213c1d8`; in states 3/4,
  computes a Q12 position from the object's angle and radius, sets the shared
  transform/projection state, applies the movement-direction matrix, and submits
  the map-selected 92-byte record before restoring rendering state. The typed
  transform prefix is borrowed. Explicit radius/sample/base locals recover the
  target register allocation; initializing the translation at its use and setting
  both direction components in case 2 recover the remaining instructions.
  Attempt 2 verified 100%; removed from the hard list.

## M1-T1131 verified matches

Seven targets verify at 100% against the delinked ARM object. Six already had
matching C bodies at the start of this card; `func_020da2cc` is newly reconstructed.
Names remain neutral; the descriptions below follow calls and field accesses.

- `CampStatus_Unk_0d730c` (884 B): draws the top-panel frames selected by
  `unk_01a0`, then optional frames 26/27 and flag-0x706 frame 67.
- `CampStatus_Unk_0d9d54` (908 B): draws a record's segmented 60-pixel gauge,
  its two threshold ticks, and the optional 28-tick blinking overlay.
- `CampStatus_Unk_0dd500` (908 B): combines four equipment-record slot values
  and an optional replacement, starting at 100 and merging state codes.
- `func_020da2cc` (932 B): draws current/max HP and MP at y=37, comparison
  colours, and 52-pixel gauges. Callers pass the first two signed stat
  halfwords. Reference/max pairs must exist; the previous pair may be null.
  Mode 4 draws alternate text. The previous HP temporary must be signed
  16-bit to reproduce the original instruction scheduling; previous MP is
  signed 32-bit. The original nested fixed-point divisions and modulo 53
  are retained, including the minimum visible gauge width of one pixel.
- `CampStatus_Unk_0d6e10` (940 B): draws the main panel, eight icons, five
  stat-row frames, and their labels using the shared slide offsets.
- `CampStatus_Unk_0d5d44` (988 B): advances panel transitions, delayed bust-up
  texture loading, paired animation synchronization, and tab visibility input.
- `CampStatus_Unk_0dcc00` (1188 B): steps handler 3 of table `0x0213c1d8`: an
  event state machine at +0x7481, including cancellation state 100, returning
  one when finished.

### Hard list

- `func_020d51fc` (1096 B): original remains linked from the delink; no C body
  is retained. Reconstructed a typed `CampStatusWork *` initializer that binds
  the singleton, loads groups 13/10/14, clears state, acquires the screen
  resources, configures object sequences 11–18/21 and creates six text objects.
  A 12-word struct copy reproduces the label table at `data_0213c5d0`.
  Best candidate reached **99.27007%**. The only instruction difference was
  after `CampStatus_Unk_0dca50`: target places `str r1, [sl, #276]` immediately
  after `mov r1, #0`; compiled C schedules that store after `add r0, sl, #280`
  and `mov r2, #20`. Tried signed/unsigned and narrow loop counters, alternate
  flag/pointer expressions, argument assignments, signed fill-value typing,
  and moving the initializer ahead of its reset helper. None matched fully.
  A human can open a decomp.me scratch with `tools/decompme.py` for scheduling
  investigation. The remaining body must not be counted as matched.

Validation: instruction comparison through objdiff and the match/checksum gates;
no behavioral tests are required by this card. Empty lines were removed from the
existing implementation to keep the expanded TU within the 3000-line policy cap.

## M1-T1132 verified matches

Seven of the eight targets already verified at 100% against the delinked ARM
object when this card started; their descriptions and comments were checked and
the two misplaced/duplicated comments were corrected. Names remain neutral
because the observed fields and calls do not establish gameplay identities.

- `CampStatus_Unk_0d9388` (1192 B): unit compare page (mode 21). Shows the
  unit's stats against its saved record, clamps current HP/MP to the new maxima,
  colours the level and experience lines by the change, and marks changed slot
  states in orange.
- `CampStatus_Unk_0d9830` (1316 B): record page (mode 3). Copies the record
  returned by `func_020a1740` into the stat rows, draws the HP/MP bars and level
  line, shows placeholder slot icons while the gauge is below `unk_005b`, then
  draws either the three record entries with the pulsing cursor, the empty grid,
  or the id grid.
- `CampStatus_Unk_0d8e3c` (1356 B): unit page (mode 20). Uses the unit entry
  returned by `func_020a1428` (or its saved record), computes the maxima with
  `CampStatus_CalcMaxHp` / `CampStatus_CalcMaxMp`, and draws the stat rows,
  HP/MP bars, level line, slot states and id grid.
- `CampStatus_Unk_0dab5c` (1720 B): one stat row. Draws the label frame, the
  value in the comparison colour and the bar, animating the bar toward
  current/next in fifths (minimum step 3), then shows the gain blinking or the
  change arrow according to the page mode.
- `CampStatus_Unk_0d5644` (1792 B): handler 0x0c. Per-frame slide-in and fade,
  bust-up texture loading, paired animation synchronisation, the top-panel
  request, tab toggles and the random idle animation in modes 6/8.
- `CampStatus_Unk_0d78bc` (2064 B): player page (modes 1, 14 and 18). Draws the
  stats and HP/MP against the compared values, level and experience lines with
  item bonuses, the eight slot states and the id grid.
- `CampStatus_Unk_0d6120` (2088 B): handler 0x14. Draws the common frame, the
  two optional tabs, the page selected by `unk_0000`, and the centred title.

### Hard list

- `func_020d80cc` (3220 B): combined unit page for the mode 2/11/15 family. The
  retained delink still supplies it; no C body is in `src/CampStatus.c`, so the
  match gate does not count it as matched. A Ghidra reconstruction was written
  against the typed `CampStatusUnit` / `CampStatusWork` views: it loads the saved
  record, selects entry or record stats (with the area-record variant when
  `unk_0174 >= 0`), draws stats, HP/MP and level/experience lines, the eight slot
  states and the id grid, then the overlay animation and the two text slots.
  Best candidate compiled to 3224 bytes (target 3220) with matching call
  sequence and structure, but differed in stack-slot placement (the compiler
  chose a 156-byte frame instead of 168) and in the order of the mode-11
  area/stat branches and loop counters. Reordering the locals, swapping the
  `unk_0174` tests and writing the loops with separate slot counters reduced but
  did not eliminate the differences; the candidate was not committed because
  the gate requires exact 100%. A human can open a decomp.me scratch with
  `tools/decompme.py` for the remaining register/stack allocation work.

## M1-T1133 — func_020d3680 (matched)

`func_020d3680(CampStatusWork *work, CampStatusEvent *event)` is the handler
stored at table `0x0213c1d8` offset +0x20. It initializes the work flags, then
switches on `event->kind`: kind 0 loads the shared resources and payload
fields, kind 3 updates the mode-3 transition state, kind 2 processes the
mode-2/11/15 records, kind 1 delegates to `Unk0bc1a8_Unk_0bc504`, and kind 4
reads payload field 1 and runs the large value dispatcher (values 1..26) for
mode changes, growth bonuses, icons, slots, tabs, and the title request; when
`event->kind` is 4 it finishes with `CampStatus_Unk_0db548`. The typed
`CampStatusEvent`, `CampStatusGrowth`, `CampStatusWorkArea.records`/`indices`
and `CampStatusEntry::unk_0060` views in `include/CampStatus.h` were added for
this reconstruction.

The full reconstructed body compiled to the exact target size (6988 bytes),
frame (`0x184`, `{r4-r11, lr}`), instruction sequence, register allocation and
literal pool words. With mwccarm 2.0/sp2p2, sp2p3 or sp2p4, `hl.compare`
reports every word identical (`ok`) with only the expected relocations. With
the pinned 2.0/sp1p5 (and base/sp1/sp1p2/sp1p6/sp1p7/sp2), all 1741 words
match except the six-word mid-function literal pool: target places it at
`+0xff4` between the value-10 update branch and its equal branch, while sp1p5
places the same pool at `+0x1050` after the equal branch. The code emitted
before and after is identical except for the 13 PC-relative literal-load
offsets, which are 0x5c bytes farther in sp1p5.

Tried source shapes that did not move the sp1p5 pool: if/else-if/else versus
sequential `if` plus `break`/`goto`, nested braces, flipped conditions,
condition variables, `do` blocks, empty statements, static-inline helper
splitting of the update and equal branches, and alternate spellings of the
first/global literal loads (local pointer, helper, casts, array decay, ternary
and call arguments). The body remains out of `src/CampStatus.c`; a human can
open a decomp.me scratch or use the sp2p2 service pack to verify the candidate,
but the pinned sp1p5 pool placement blocks 100% objdiff under the default
compiler.

The body is now in `src/CampStatus.c`. `configure.py` compiles only
`src/CampStatus.c` with mwccarm 2.0/sp2p2, leaving 2.0/sp1p5 as the default for
every other TU. A global switch to sp2p2 regresses library functions, including
`func_020065fc`, `func_020263d4` and `func_02026690`. All 87 C functions in
`src/CampStatus.c`, including `func_020d3680`, are 100% in objdiff with the
per-TU sp2p2 build. The unit is still not marked `complete`, so the linked image
stays the delinked original.
