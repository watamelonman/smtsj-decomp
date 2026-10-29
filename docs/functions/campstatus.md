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
- `CampStatus_Unk_0d34e4`: decompiler-derived
- `CampStatus_Unk_0d3510`: decompiler-derived
- `func_020dd0a4`: hand-match attempted in M1-T1130. The body reproduces the
  angle wrap (`x % 0x10000`, then `if (a < 0) a += 0x10000`), the rotation
  vectors, the scale multiply, the movement switch and the 92-byte record
  submission, but the register allocator keeps the work pointer in r7 instead
  of r4 as soon as the wrap branch is present (verified with a helper, a local
  angle, a ternary and several declaration orders). The instruction stream is
  otherwise the same; needs a decomp.me scratch to recover the original local
  shape.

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

Seven of the eight functions in this card already match the original ARM
instructions at 100%; they were re-verified against the delinked object. Names
remain neutral because the observed fields and calls do not establish gameplay
identities. `func_020dd0a4` is on the hard list above.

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
