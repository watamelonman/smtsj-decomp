# ScanVisor

## M1-T983: small ARM helpers

Names retain the configured symbols. Evidence below comes from the delinked
`src/ScanVisor.o`; field descriptions do not imply established gameplay meaning.
The source and the eight implementations already existed when this card began.

- `ScanVisor_Nop_0a34a4` (0x020a34a4, 4 bytes): only `bx lr`.
  `ScanVisor_Draw` passes its visor pointer; this callback intentionally does nothing.
- `ScanVisor_Nop_0a34a8` (0x020a34a8, 4 bytes): only `bx lr`.
  The second empty callback also receives the pointer from `ScanVisor_Draw`.
- `ScanVisor_GetConst20` (0x020a2bb0, 8 bytes): `mov r0, #20; bx lr`.
  No parameters; the query returns 20 without accessing state.
- `ScanVisor_Unk_0a45f8` (0x020a45f8, 8 bytes): `ldr r0, [r0, #0x14]; bx lr`.
  Requires a valid object and returns its unsigned word at +0x14; semantic name unknown.
- `ScanVisor_GetConst6` (0x020a4e40, 8 bytes): `mov r0, #6; bx lr`.
  No parameters; the query returns 6 without accessing state.
- `ScanVisor_Thunk_020fc6b8` (0x020a28e8, 12 bytes): loads `ip` from a
  literal with an ABS32 relocation to `Unk0fc584_SetDir`, then `bx ip`.
  The C no-argument forwarding call preserves this tail-call implementation.
- `ScanVisor_GetSlot` (0x020a42b8, 12 bytes): adds `index << 2` to the
  object pointer and loads the word at +0x1c0. Caller supplies a valid table
  index and object; no check exists in the original. The declaration's 16-word
  extent is inherited and is not established by this accessor alone.
- `ScanVisor_SetRange` (0x020a43dc, 12 bytes): stores r1 at +0x1c and r2
  at +0x20, then returns. Requires a valid writable record. The existing range
  symbol is retained; units and ordering constraints are unknown.

Validation: all eight functions report 100% in `build/report.json`; the match
gate, anticheat gate, nine unittest tests, and original-image checksum gate pass.
No new tests were required by this card; objdiff checks the instruction behavior.

No hard functions for M1-T983.

## M1-T984: setters, thunks and work-object getter

Names retain the configured symbols. Field stores and call shapes come from the
delinked `src/ScanVisor.o`; they do not establish further gameplay meaning.

- `ScanVisor_SetUnkFields24_28` (0x020a43e8, 12 bytes): `str r1,[r0,#36];
  str r2,[r0,#40]; bx lr`. Stores the caller's pair in a slot record at
  +0x24/+0x28. `ScanVisor_Unk_0a4864` passes (8, 0) and `ScanVisor_Unk_0a42f0`
  passes (0, 0); the value units remain unknown.
- `ScanVisor_Unk_0a4904` (0x020a4904, 12 bytes): `mov r1,#1;
  str r1,[r0,#444]; bx lr`. Sets the word at +0x1bc to 1 on the list object;
  `ScanVisor_Unk_0a2920` passes base+0x24c.
- `ScanVisor_ClearUnkField198` (0x020a4988, 12 bytes): `mov r1,#0;
  str r1,[r0,#408]; bx lr`. Clears +0x198 on the list object passed at
  base+0x24c by `ScanVisor_Unk_0a2acc` and `ScanVisor_Unk_0a2b7c`.
- `ScanVisor_Thunk_020a4600` (0x020a49cc, 12 bytes): `ldr ip,[pc]; bx ip`
  with an ABS32 relocation to `ScanVisor_AnySlotField14` (0x020a4600). The
  typed `u8 *` parameter explicitly forwards the borrowed list pointer and
  the thunk returns the callee's integer 0/1 result. The caller at 0x020a35bc
  passes base+0x24c, calls at 0x020a35c0, and compares r0 with zero at
  0x020a35c4, establishing that the return value must be preserved.
- `ScanVisor_Get_data_02176b04` (0x020a2cfc, 16 bytes): `ldr r0, literal;
  ldr r0,[r0]; bx lr`, returning the bss word at 0x02176b04. Callers
  null-check it before using the result as the work-object base.
- `ScanVisor_Unk_0a3620` (0x020a3620, 16 bytes): `ldr ip,[pc,#4];
  add r0,r0,#588; bx ip` to `ScanVisor_Unk_0a4a44`. Forwards the list object
  at base+0x24c; `ScanVisor_Draw` supplies the visor pointer.
- `ScanVisor_Unk_0a465c` (0x020a465c, 16 bytes): `mov r1,#0;
  str r1,[r0,#16]; str r1,[r0,#20]; bx lr`. Clears the two words at
  +0x10/+0x14 on the idle slot returned by `ScanVisor_FindSlotByKey`.
- `ScanVisor_Unk_0a4a30` (0x020a4a30, 20 bytes): `ldr ip,[pc,#8];
  mov r1,#1; mov r2,r1; bx ip` to `ScanVisor_Unk_0a4950`. Forwards the list
  object at base+0x24c with arguments (1, 1); the callee owns all stores.

Validation: all eight functions report 100% in `build/report.json` after
re-typing their parameters; the match gate, anticheat gate and original-image
checksum gate pass. No new tests were required by this card.

No hard functions for M1-T984.

## M1-T985: work-object wrappers, list updates and slot helpers

Names retain the configured symbols; the wrappers all use the work-object word
returned by `ScanVisor_Get_data_02176b04` and no-op when it is null. Evidence is
from the delinked `src/ScanVisor.o`; none of these functions establishes a
higher-level gameplay meaning.

- `ScanVisor_Unk_0a4644` (0x020a4644, 24 bytes): `cmp r1,#0; movne r1,#13;
  strne r1,[r0,#16]; mov r1,#1; str r1,[r0,#20]; bx lr`. Requires a valid slot
  record and marks it active by storing 1 at +0x14; when the second parameter
  is non-zero it also stores 13 at +0x10. `ScanVisor_SetById` passes the slot
  returned by `ScanVisor_FindSlotByKey` and its own `on` flag.
- `ScanVisor_Unk_0a4a18` (0x020a4a18, 24 bytes): looks up `id` with
  `ScanVisor_FindSlotByKey` on the supplied list and, when found, calls
  `ScanVisor_Unk_0a465c` to clear the slot's +0x10/+0x14 words. A missing slot
  is a no-op. The caller at 0x020a2a8c passes work+0x24c.
- `ScanVisor_Unk_0a2a1c` (0x020a2a1c, 28 bytes): forwards work+0x78 to
  `Unk0c855c_Unk_0c9d8c`; a null work object returns before the call.
- `ScanVisor_Unk_0a2ab0` (0x020a2ab0, 28 bytes): forwards work+0x24c to
  `ScanVisor_Unk_0a4a30`, which applies the fixed (1, 1) list update; null work
  returns early.
- `ScanVisor_Unk_0a2acc` (0x020a2acc, 28 bytes): clears the +0x198 word of the
  list at work+0x24c through `ScanVisor_ClearUnkField198`; null work returns
  early.
- `ScanVisor_Unk_0a27e0` (0x020a27e0, 32 bytes): forwards its argument to
  `Unk0fd268_SetDir` after checking the work object. `ScanVisor_Unk_0a2660`
  passes 0 and `ScanVisor_Unk_0a273c` passes the same value it gives the sibling
  helper at 0x020a2800.
- `ScanVisor_Unk_0a2800` (0x020a2800, 32 bytes): forwards its argument to
  `Unk0fd268_Unk_0fd3f0` after checking the work object; the same caller pair
  supplies the value.
- `ScanVisor_Unk_0a2980` (0x020a2980, 32 bytes): returns 1 when the work object
  is null; otherwise forwards work+0x78 to `Unk0c855c_Unk_0c9bac` and returns
  that callee's integer result (`moveq r0,#1` on the null path).

Validation: all eight functions report 100% in `build/report.json`; the match
gate, anticheat gate, unittest suite and original-image checksum gate pass. No
new tests were required by this card; objdiff checks the instruction behavior.

No hard functions for M1-T985.

## M1-T986: work-object forwarding and threshold helper

The eight implementations already existed when this card began. Names retain
configured symbols; evidence comes from the delinked `src/ScanVisor.o`.
Work-object wrappers borrow the getter result and never free its storage.

- `ScanVisor_Unk_0a2b18` (0x020a2b18, 32 bytes): null-check the work
  pointer, then call `Unk0a7d54_Unk_0a8b44` with work+0x428. The original
  forms the address with adds of 0x28 and 0x400.
- `ScanVisor_Unk_0a2b38` (0x020a2b38, 32 bytes): the same null-guarded
  address calculation, forwarding to `Unk0a7d54_Unk_0a8b70` instead.
- `ScanVisor_Unk_0a3254` (0x020a3254, 32 bytes): requires a valid visor;
  load signed word +0x210, compare against 50, and return on signed greater
  or equal. Otherwise call `Unk0c855c_Unk_0c9890` on visor+0x78 with 12.
  Threshold and argument units remain unknown.
- `ScanVisor_Unk_0a29a0` (0x020a29a0, 36 bytes): preserve the caller's
  unsigned value across the getter in r4, then forward work+0x78 and that
  value to `func_020c9bd8`; null work returns without calling.
- `ScanVisor_Unk_0a29c4` (0x020a29c4, 36 bytes): the same argument and
  null handling, forwarding to `Unk0c855c_Unk_0c9c5c`.
- `ScanVisor_Unk_0a2a8c` (0x020a2a8c, 36 bytes): forward the caller id
  and work+0x24c to `ScanVisor_Unk_0a4a18`, which finds the slot and clears
  +0x10/+0x14; null work returns without calling.
- `ScanVisor_Unk_0a2b58` (0x020a2b58, 36 bytes): return 1 for null work
  (`moveq r0,#1`); otherwise return the integer query result from
  `Unk0a7d54_Unk_0a8c04` on work+0x428. The caller at 0x020a2b7c compares
  the result with zero before performing further updates.
- `ScanVisor_Unk_0a2a38` (0x020a2a38, 40 bytes): forward work+0x24c,
  the caller id, and fixed 1 to `ScanVisor_SetById`, activating the selected
  slot; null work returns without calling.

Validation: all eight functions report 100% in `build/report.json`; the match,
anticheat, unittest and original-image checksum gates pass. This card requires
no new tests; objdiff verifies the compiled instruction behavior.

No hard functions for M1-T986.

Carried forward for later cards: `ScanVisor_Unk_0a28f4`,
`ScanVisor_Unk_0a2a60`, and `ScanVisor_Unk_0a42c4` remain decompiler-derived.

## M1-T987: work-field selectors, slot allocation and list refresh

These eight bodies were already present from the earlier hand-match commits in
`src/ScanVisor.c`; this card re-typed them, replaced the decompiler-style locals
and added the per-function evidence comments below. Names remain the configured
symbols. Field stores and call shapes come from the delinked `src/ScanVisor.o`;
they do not establish higher-level gameplay meaning beyond the cited callers.
All setter helpers borrow the work-object word returned by
`ScanVisor_Get_data_02176b04` and are no-ops when it is null.

- `ScanVisor_SetField34` (0x020a277c, 44 bytes): stores -3 at work+0x34 when
  `on` is non-zero and 3 otherwise. Original uses `mvnne #2` / `moveq #3`.
  `unit_0203c474` calls both arms and names the +0x34 value.
- `ScanVisor_SetRangeA` (0x020a2820, 44 bytes): stores 2 at work+0x1c when
  `on` is non-zero and -2 otherwise. Original uses `movne #2` / `mvneq #1`;
  `unit_0203c474` calls both arms and names the +0x1c range value.
- `ScanVisor_SetField214` (0x020a2884, 44 bytes): stores -3 at work+0x214 when
  `on` is non-zero and 3 otherwise. `unit_0203c474` calls both arms.
- `ScanVisor_Unk_0a28f4` (0x020a28f4, 44 bytes): forwards its argument to
  `Unk0fd9f0_SetDir` only when the work object exists and its +0x00 word is 1.
  Both the null work pointer and a different mode word return without calling.
- `ScanVisor_Unk_0a2920` (0x020a2920, 48 bytes): toggles the list at
  work+0x24c. Non-zero selects `ScanVisor_Unk_0a4904`, which stores 1 at the
  list's +0x1bc; zero selects `ScanVisor_Unk_0a4864`, which writes (8, 0) into
  the +0x24/+0x28 fields of each occupied entry and stores 0 at +0x1bc.
  `CampStatus` and several game units pass 0/1 as an enable flag.
- `ScanVisor_Unk_0a2a60` (0x020a2a60, 44 bytes): forwards `id` and `on` to
  `ScanVisor_SetById` on the list at work+0x24c. `game/unit_0202f2a8` calls it
  with `(i, mode)`, matching the SetById contract.
- `ScanVisor_Unk_0a42c4` (0x020a42c4, 44 bytes): scans seven 52-byte entries
  starting at base+0x20 and returns the first whose leading word is zero, or
  null when all seven are occupied. `ScanVisor_Unk_0a42f0` uses the returned
  pointer to fill a new entry; the allocation meaning comes from that caller.
- `ScanVisor_Unk_0a4a44` (0x020a4a44, 44 bytes): calls
  `ScanVisor_Unk_0a4578` first, then, only when the list's +0x198 word is
  non-zero, calls `func_02057eb8(1)` and `func_020a4a70` on the same list.
  `ScanVisor_Unk_0a3620` passes the visor's list at base+0x24c.

Validation: all eight report 100% in `build/report.json`; the match, anticheat,
unittest and original-image checksum gates pass. No new tests were required by
this card; objdiff checks the compiled instruction behavior.

No hard functions for M1-T987.

Carried forward from the old M1-T987 planning list; not part of this card:
`ScanVisor_Unk_0a2ae8`, `ScanVisor_Unk_0a29e8`, `ScanVisor_Unk_0a2b7c`,
`ScanVisor_Unk_0a4544` and `ScanVisor_Unk_0a27a8` were decompiler-derived
at that point; M1-T988 below now verifies and documents them.

## M1-T988: eight verified helpers

These existing C implementations were checked against the delinked original,
then given typed call declarations, readable locals and instruction evidence.
Names follow the configured symbols; opaque operations retain neutral names.
All object and table pointers are borrowed and retain their provider ownership.

- `ScanVisor_Unk_0a2950` (0x020a2950, 48 bytes): null-checks the work
  getter, then passes work+0x24c to `ScanVisor_Unk_0a4910` for nonzero
  `on`, or `ScanVisor_Unk_0a48b4` for zero. The original branch/call pair
  establishes the selection; higher-level meaning remains unknown.
- `ScanVisor_Unk_0a2ae8` (0x020a2ae8, 48 bytes): preserves two caller
  values across the getter, then forwards them with work+0x428 to
  `Unk0a7d54_Unk_0a8b00`. Null work returns without calling.
- `ScanVisor_Unk_0a29e8` (0x020a29e8, 52 bytes): preserves three caller
  values across the getter and supplies them as r1-r3 to `func_020c9cbc`
  with work+0x78 in r0. Null work returns without calling.
- `ScanVisor_Unk_0a2b7c` (0x020a2b7c, 52 bytes): requires nonnull work
  and a nonzero `ScanVisor_Unk_0a2b58` result, then calls
  `Unk0a7d54_Unk_0a8c40` on work+0x428 before clearing the +0x198
  field on the list at work+0x24c. The assembly establishes call order.
- `ScanVisor_Unk_0a379c` (0x020a379c, 52 bytes): calls `func_020c9eb0`
  on work+0x78 with two caller values and submits its result to
  `func_020616ec`. The original reloads the global work pointer after the
  first call; valid work is required, with no null check.
- `ScanVisor_FindEnt20` (0x020a4284, 52 bytes): compares the caller ID
  with the leading word of six 20-byte records at `data_0214ce2c`;
  returns the first matching record address or zero. This table traversal
  supports the configured descriptive name. The returned address is borrowed.
- `ScanVisor_Unk_0a4544` (0x020a4544, 52 bytes): visits seven 52-byte
  entries at list+0x20 and calls `func_020a4370` for each nonzero leading
  word. The caller must supply the full list; no allocation occurs here.
- `ScanVisor_Unk_0a27a8` (0x020a27a8, 56 bytes): null-checks work and
  writes zero to +0x2c for a nonzero argument. Zero instead writes 0x51
  to +0x2c and zero to +0x34. The stores establish behavior, not units.

Validation: all eight functions report 100% objdiff. The full match gate,
anticheat, unittest suite and original-image checksum were run locally.
No new tests are required by this card; objdiff verifies compiled behavior.
No hard functions or omissions for M1-T988.

Earlier planning entries outside this card: `ScanVisor_Unk_0a284c`,
`ScanVisor_Unk_0a28b0`, `ScanVisor_Unk_0a2660`, `ScanVisor_Unk_0a273c`.

## M1-T989: eight verified state and slot helpers

All eight implementations already existed and matched when this card began.
Names retain configured symbols; evidence is from the delinked ScanVisor object.
Pointers are borrowed, and opaque field values have no established units.

- `ScanVisor_Unk_0a284c` (0x020a284c, 56 bytes): null work returns;
  nonzero `on` clears work+0x14, while zero writes -54 there and clears +0x1c.
- `ScanVisor_Unk_0a28b0` (0x020a28b0, 56 bytes): null work returns;
  nonzero `on` clears work+0x210, while zero writes 50 there and clears +0x214.
- `ScanVisor_FindSlotByKey` (0x020a45c0, 56 bytes): scans seven 52-byte
  slots at list+0x20, returning the first with nonzero +0x00 and matching
  +0x04 key, or null. These loads support the configured descriptive name.
- `ScanVisor_Unk_0a4950` (0x020a4950, 56 bytes): writes the caller value
  at list+0x190. Nonzero `on` writes 1 at +0x198 and the GetConst6 result
  at +0x194; zero writes 2 and 4096 respectively. Requires a valid list.
- `ScanVisor_AllSlotsF28Is80` (0x020a4994, 56 bytes): scans seven 52-byte
  slots at list+0x20; returns zero if any occupied slot's +0x1c word differs
  from 80, otherwise one. The configured F28 denotes decimal offset 28.
- `ScanVisor_Unk_0a2660` (0x020a2660, 60 bytes): null work returns;
  calls SetField34, 0a27e0, SetRangeA and SetField214 with zero, in that
  order, then 0a4864 on the saved work+0x24c list.
- `ScanVisor_Unk_0a3760` (0x020a3760, 60 bytes): passes work+0x78 and
  three caller values to func_020c9db4, then submits its result to
  func_020616ec with the reloaded work pointer. Requires valid work;
  the original reload permits the first provider to change the global.
- `ScanVisor_Unk_0a273c` (0x020a273c, 64 bytes): null work returns;
  forwards its value to 0a27a8, 0a2800, 0a284c, 0a28b0 and 0a2950,
  preserving this original call order.

Validation: all eight report 100% objdiff. The full match, anticheat,
unittest and original-image checksum gates were run locally.
No new tests are required by the card; objdiff checks compiled behavior.
No hard functions or omissions for M1-T989.

## M1-T990: eight verified list and record helpers

Seven C bodies were already present and matched when this card began;
`func_020a3ac0` was added from the delinked original. Configured symbols are
retained; unknown semantics are not inferred from the fixed values below.
All pointers borrow provider storage; list operations require seven 52-byte
slots starting at +0x20.

- `ScanVisor_Unk_0a4910` (0x020a4910, 64 bytes): for every occupied slot,
  calls SetRange with (0, 0); leaves list+0x1bc unchanged.
- `ScanVisor_SetById` (0x020a49d8, 64 bytes): FindSlotByKey locates the ID;
  missing slots and slots with nonzero +0x14 return immediately. Otherwise
  nonzero `on` calls Unk0a0ce4_Unk_0a0da4(28), then 0a4644 applies `on`.
  The lookup and accessor calls support the configured descriptive name.
- `func_020a3ac0` (0x020a3ac0, 68 bytes): passes work+0x5508 and signed
  bytes at +0x7482/+0x7483 to Unk0a6174_Unk_0a6a88. If the returned
  record's signed leading byte is not 1, returns zero; otherwise calls
  func_02034dd0, then Unk118b04_Unk_118e50(6, 1), and returns one.
  Work and the provider result must be valid; neither has a null guard.
- `ScanVisor_AnySlotField14` (0x020a4600, 68 bytes): returns one for the
  first occupied slot whose +0x14 accessor returns nonzero, otherwise zero.
  The occupancy load and accessor call establish the query name.
- `ScanVisor_ResetBits` (0x020a2bb8, 72 bytes): clears the leading word and
  bits 0..4 and 6..7 of byte +4, preserving bit 5. The original byte
  read/modify/write sequence supports the name and the C bitfield layout.
- `ScanVisor_Unk_0a4578` (0x020a4578, 72 bytes): for each occupied slot,
  calls func_02057eb8(2), reloads the leading list word, then passes the
  slot and that word to func_020a43f4. Call order and reload are preserved.
- `ScanVisor_Unk_0a4864` (0x020a4864, 80 bytes): calls
  SetUnkFields24_28(slot, 8, 0) for every occupied slot, then clears
  list+0x1bc. Field units remain unknown.
- `ScanVisor_Unk_0a48b4` (0x020a48b4, 80 bytes): calls
  SetRange(slot, 80, 0) for every occupied slot, then clears list+0x1bc.
  Range units remain unknown.

Validation: all eight report 100% objdiff; all 73 C definitions in the
changed TU pass the match gate. Anticheat, unittest and original-image
checksum gates were also run locally. No new tests are required by this
card; objdiff verifies the compiled instruction behavior.
No hard functions or omissions for M1-T990.

## M1-T991 — scale, flags, counter and list helpers

All eight functions report 100% objdiff. Existing matching definitions of the
resource loader, signed ratio query and slot allocator were retained and given
instruction-based contract comments; five missing definitions were added.

- `func_020a4df0` (0x020a4df0, 80 bytes): computes an unsigned-byte scale
  `((50 * value / GetConst6() + 50) * 31) / 100`, replacing zero with one.
  Equality with GetConst6 returns 31 directly. Signed arithmetic requires
  inputs that do not overflow; the scale's use remains unknown.
- `ScanVisor_LoadSearchParts` (0x020a370c, 84 bytes): loads the three paths
  at data_0214cddc/cdf0/ce08 (Visor/e_appearance and search_parts01/02),
  stores handles at work+8/+24/+24c, and initializes work+78. The strings
  support the configured descriptive name; work is borrowed writable storage.
- `ScanVisor_Unk_0a3274` (0x020a3274, 88 bytes): returns zero without game
  state or for nonpositive signed work+af4; otherwise divides the signed-16
  truncation of work+af2 times 100 by work+af4, caps at 99, and returns a
  signed byte. Does not assume the work fields are unsigned percentages.
- `func_020a30b4` (0x020a30b4, 96 bytes): calls 020a3008 with (0,-54,0,0),
  increments signed word +4, increments again when 020a3274 is at least 75,
  and resets the counter at 65535. Counter units remain unknown.
- `func_020a466c` (0x020a466c, 100 bytes): initializes list state, clears
  seven words at +19c, and fills seven handles at +1c0 by calling 02098860
  with indices 0..6. A private typed prefix records the observed offsets.
- `func_020a2c90` (0x020a2c90, 108 bytes): tests byte +4 bits 4,1,5,0 in
  order and invokes SetField214, SetField34, 0a27e0 and SetRangeA with 1.
  Each flag is read after the previous call, preserving provider side effects.
- `func_020a4370` (0x020a4370, 108 bytes): decrements positive signed +10,
  adds signed +24 to +1c, and stops at 80 or zero when the corresponding
  bound is reached. The second signed-delta test reloads the field after
  the positive path. Existing callers ignore the return register.
- `ScanVisor_Unk_0a42f0` (0x020a42f0, 128 bytes): returns null when the
  seven-slot list is full; otherwise marks the free slot occupied, copies
  the list byte and key metadata, and initializes the two range pairs.
  The metadata key must exist, as the original dereferences without a guard.

Validation: the match gate passes for all checked C definitions, including all
eight targets. No new tests are required by this card; instruction comparison
checks compiled behavior. No hard functions or omissions for M1-T991.

## Not done in M1-T992
- `func_020a2c00`
- `func_020a269c`
- `func_020a3008`
- `func_020a2f3c`
- `func_020a3630`
- `ScanVisor_Draw`
- `func_020a2d0c`
- `ScanVisor_Unk_0a4a44`: decompiler-derived (plain cleanup)
- `ScanVisor_Unk_0a4950`: verified in M1-T989
- `ScanVisor_Draw`: hand-matched
- `ScanVisor_SetById`: hand-matched
- `ScanVisor_Unk_0a4a18`: hand-matched
- `ScanVisor_SetField34`: hand-matched
- `ScanVisor_SetRangeA`: hand-matched
- `ScanVisor_SetField214`: hand-matched
- `ScanVisor_Unk_0a2920`: hand-matched
- `ScanVisor_Unk_0a2950`: hand-matched
- `ScanVisor_Unk_0a2980`: hand-matched
- `ScanVisor_Unk_0a2b58`: hand-matched
- `ScanVisor_ResetBits`: hand-matched
- `ScanVisor_Unk_0a3254`: hand-matched
- `ScanVisor_Unk_0a3760`: hand-matched
- `ScanVisor_Unk_0a379c`: hand-matched
- `ScanVisor_FindEnt20`: hand-matched
- `ScanVisor_Unk_0a4578`: hand-matched
- `ScanVisor_FindSlotByKey`: hand-matched
- `ScanVisor_AnySlotField14`: hand-matched
- `ScanVisor_AllSlotsF28Is80`: hand-matched

## M1-T992: mode dispatch, lifecycle and coordinate updates

Names retain the configured symbols. Evidence is the delinked ARM instructions
at each function's address; no additional gameplay meaning is inferred.
The existing TU and its prior matched functions are preserved.

- `func_020a269c` (160 bytes): null-guard the global work getter and dispatch
  the caller flag by mode. Modes 0/2 call five setters, mode 1 calls four,
  mode 3 calls three; other modes do nothing.
- `func_020a2c00` (144 bytes): snapshot the global work mode into destination
  word +0, then write query results to byte +4 bits 4, 1, 5 and 0 in order.
  Other bits survive; null global work leaves the destination untouched.
  Query returns are truncated to eight bits before bitfield assignment,
  reproducing the original `and #255` instructions.
- `func_020a3008` (172 bytes): add signed velocities +0x10/+0x14 to the
  coordinates +8/+0xc, clamp against four caller bounds and clear a velocity
  when its bound is reached. Negative directions precede positive directions.
  The caller owns writable storage and must avoid signed arithmetic overflow.
- `func_020a2f3c` (204 bytes): increment signed work counter +4 and wrap at
  65535. Modes 0/2 update sub-objects +0x24, +8, +0x78, +0x24c and +0x428;
  modes 1/3 update +0x24 and +0x78. Other modes only advance the counter.
- `func_020a3630` (220 bytes): acquire ten resources using data_0214cda8,
  copy the four-word data_0213c3b8 descriptor to the stack, and allocate four
  handles at +0xd0 with 0x60 stride. The first uses ID 192 unless mode is 3;
  the other path uses data_0214cdd0 and value 0x664. Finally initialize provider
  2 and store ID 194's handle at global provider work +0x1244.
- `ScanVisor_Unk_0a2e5c` (224 bytes): release nonzero handles at +8/+0x24/
  +0x40/+0x24c, clear those fields and +0x5c, tear down the sub-objects and
  resource providers, and clear data_02176b04. The pre-existing body omitted
  the handle arguments to 0205ddb4; these now follow the original loads.
- `ScanVisor_Draw` (320 bytes): existing draw body verified unchanged at
  instruction level. Modes 1/3 submit layer 2 and modes 0/2 layer 1 through
  02057e58, run their drawing callbacks, then restore 020580ec(1).
  These rendering calls support the retained descriptive symbol.
- `func_020a2d0c` (336 bytes): allocate 0x970-byte task work with update,
  draw and release callbacks, publish it globally, and initialize the mode's
  providers and fields. Returns null on allocation failure. Mode 1 falls
  through into mode 3's list setup; mode 2 disables the selected setters.
  The task provider owns the allocation.

Validation: all eight functions are 100% in objdiff; the match gate checks all
88 C definitions in this TU at 100%. Anticheat, all nine unittest tests, build
and original-image checksum pass. No new tests are required by this card;
objdiff checks the complete compiled instruction behavior. The TU continues to
link from the delink pending the human-owned completion flag.

No hard functions for M1-T992.

## M1-T993: drawing, refresh and interaction functions

Names retain the configured symbols. Evidence is the delinked ARM instructions
at each function's address; field meanings beyond the observed stores and
loads are not inferred. New shared layouts: `ScanVisorSlot` now exposes the
+0x08/+0x0c/+0x10/+0x14/+0x18/+0x2c/+0x30 words used by the draw code, and
`ScanVisorList` describes the list at `ScanVisor+0x24c` (52-byte slot records
at +0x20, per-record flags at +0x19c, countdowns at +0x194/+0x1b8, state at
+0x198 and handles at +0x1c0).

- `func_020a43f4` (0x020a43f4, 336 bytes): draw one scan slot's two columns.
  The +0x1c range indexes the eleven-entry `data_0214ce20` scale table through
  `(range * 10) / 80`; +0x10 modulo four selects one of two colours; the
  second column is drawn only while +0x14 is nonzero. The 0x3f800000 and
  0x3f4ccccd stack words are the float bit patterns 1.0 and 0.8. `arg1` is the
  caller's draw handle and `slot` is borrowed.
- `func_020a46d0` (0x020a46d0, 404 bytes): refresh the scan list. A nonzero
  +0x1b8 countdown only decrements; otherwise the six-entry
  `data_0214ce2c` table is scanned for an inactive record that has a nonzero
  `ScanVisor_GetSlot` value, which is activated through
  `ScanVisor_Unk_0a42f0` and counted in byte +0x1c. The +0x1bc refresh pass
  stops the first occupied slot whose +0x1c range is positive and whose +0x24
  step is nonnegative, clearing +0x24 to -8. The +0x198 state machine then
  counts down +0x194 through states 1 -> 2 -> 3 -> 0 (300, `GetConst6()`, 0).
- `func_020a32cc` (0x020a32cc, 472 bytes): draw the percentage gauge. The
  `ScanVisor_Unk_0a3274` percentage picks one of four colours at thresholds
  25/50/75; modes 1/3 stop after the second layer, other modes draw the bar
  layers and an animated marker derived from +0x0c modulo 160. The marker
  offset is `(abs(80 - v % 160) * 42) / 80 - 21` and its alpha is
  `((abs(40 - ((v % 160) + 40) % 80) * 80) / 40 + 20) / 100.0f`; the
  +0x10/+0x14 words are the two coordinates.
- `func_020a34ac` (0x020a34ac, 372 bytes): draw the slot list background.
  +0x04 is converted to an angle with `(value * 360) / 100 % 360`; four layers
  are submitted through `func_0205de40`, the third index being 2 for modes 1/3
  and 1 for 0/2. The final layer rotates by the angle. The
  `0x21a5ffff`/`0xffce39ff` colour pair comes from the any-slot +0x14 query.
  +0x2c/+0x30 are the opaque coordinates and +0x24 the image handle.

- `func_020a3b04` (0x020a3b04, 1260 bytes): advance the selected record's
  interaction state. Signed bytes +0x7482/+0x7483 select the provider record;
  +0x7481 selects states 0..6/100, and +0x7484 tracks its animation frame.
  The early states wait for provider completion; states 3/4 select messages
  and update the record's ID/value; state 6 publishes a nonempty 32-byte
  message at +0x7498 and returns 1. State 100 clears the root state and
  returns to state 2. Other states return 1. All work/provider storage is
  borrowed. The internal `ScanVisorWork`/`ScanVisorText` views describe the
  instruction-established offsets, animation stride 24 and text stride 84.
  This attempt implements the entire state machine and matches at 100%.

The duplicate drawing-provider declarations were removed. The refresh function
now uses an if/else countdown branch and correctly typed list-handle and
slot-step helpers, without casting either object to `ScanVisor`.

- `func_020a37d0` (0x020a37d0, 752 bytes): save and clear sixteen
  visibility flags, then scan a Manhattan-radius-three neighborhood bounded
  by 45 columns and 40 rows. Eligible records become visible; newly visible
  records enter state 2 and trigger context-dependent updates and their first
  nonempty 32-byte text field. Returns whether any eligible record was found.
  The work object and all provider records are borrowed.
- `func_020a3ff0` (0x020a3ff0, 660 bytes): draw the selected interaction
  descriptor while the interaction state is nonzero. Camera distance and the
  interleaved SDK sine/cosine table determine its position using rounded
  signed 20.12 multiplication. The direction word selects a one-unit map
  translation; geometry state is configured, the 92-byte descriptor is
  submitted, and drawing state is restored. Camera and provider storage are
  borrowed. Explicit intermediate coordinates preserve the original operand
  evaluation order; the draw-state word at +0xfc has bits 0xa4 cleared.
- `func_020a4a70` (0x020a4a70, 896 bytes): draw the list transition and
  state-2 pulse. Mode +0x190 selects colors and layers 15/16/17. Countdown
  +0x194 controls interpolation, symmetric moving layers, and a sine pulse
  with opacity `(sine * 60 / 4096 + 40) / 100.0f`. The list retains ownership
  of its image handle. The phase uses the original rounded fixed-point
  conversion to the SDK's unsigned full-turn range.

### Hard function for M1-T993

The eight-function acceptance criterion remains unmet: `func_020a4a70` is
**99.90179%**. Seven matching C bodies remain; the nonmatching
`func_020a4a70` body was removed in attempt 2, as required by the card
hard-function fallback. Its existing declaration and original delink linkage
remain. The candidate below is retained for a human scratch.
The remaining difference is argument scheduling for layer 21: original
0x020a4c1c moves r6 into r3 before loading r0/r2 with 2/21; the C compiler
moves r3 after those two constants. No behavior difference is inferred from
this scheduling, but it is not an exact match.

Tried explicit negative-offset locals, reusing the elapsed variable, local
image handles, separate interpolation intermediates, scoped alpha/offset
variables, float-one locals, typed/raw field accesses, and inline drawing
helpers. None resolved the ordering. Compiler 2.0/sp1p6 through sp2p4 also
produced that order. This body remains a hard-function candidate for a human
scratch with `tools/decompme.py`; it is not represented as a completed match.

The earlier missing-body report is superseded: `func_020a37d0` now matches,
and `func_020a3ff0` matches after making its coordinate intermediates explicit,
using the SDK table symbol, and declaring the external draw-state layout.
The original table literal is correctly reconciled with the SDK symbol by
objdiff; the older assumption that this relocation prevented matching was
incorrect.

Attempt 1 validation: `ninja`, anticheat, all nine unittest tests and checksum
passed. The match gate failed only on `func_020a4a70` at 99.90179%.

Attempt 2 also tried signed/unsigned and long negative-offset locals,
assignment expressions, reordered inline helper parameters, scalar arrays,
declaration order, comma sequencing and equivalent negation forms. None
produced the missing argument ordering without other differences. No compiler
output was patched. Removing this candidate permits the match gate to verify
the remaining definitions, but does **not** complete the eight-function goal.

Candidate for `tools/decompme.py` (requires the existing TU declarations):

```c
/* Draw the transition layers and the state-2 sine pulse.
 * Evidence: 020a4a70 selects colors by +0x190 and uses the +0x194 countdown
 * for interpolation and SDK sine-table opacity. The list owns its image.
 */
void func_020a4a70(ScanVisorList *list)
{
    s32 index;
    float scale, alpha;
    u16 phase;
    s32 elapsed, offset, angle;
    switch (list->unk_0190)
    {
    case 1:
        func_02057ddc(0xfa8d1e00);
        break;
    case 2:
        func_02057ddc(0xff000000);
        break;
    case 3:
        func_02057ddc(0x2ae6b200);
        break;
    }
    if (list->unk_0198 == 2)
    {
        func_0205de40(2, list->image, 14, 0, 0, 1.0f, 1.0f, 0, 1.0f, 13);
    }
    else
    {
        elapsed = list->unk_0194;
        if (list->unk_0198 == 1)
            elapsed = ScanVisor_GetConst6() - elapsed;
        scale =
            (float)Unk_InterpolateLinear(0, 100, ScanVisor_GetConst6(), elapsed) / 100.0f;
        alpha = (float)func_020a4df0(elapsed) / 31.0f;
        func_0205de40(2, list->image, 20, 0, 0, scale, 1.0f, 0, alpha, 13);
        offset =
            ((100 - Unk_InterpolateLinear(0, 100, ScanVisor_GetConst6(), elapsed)) * 40) /
            100;
        func_0205de40(2, list->image, 18, offset, 0, 1.0f, 1.0f, 0, alpha, 12);

        func_0205de40(2, list->image, 21, -offset, 0, 1.0f, 1.0f, 0, alpha, 12);
        if (offset < 32)
        {
            func_0205de40(2, list->image, 19, offset, 0, 1.0f, 1.0f, 0, alpha, 12);
            func_0205de40(2, list->image, 22, -offset, 0, 1.0f, 1.0f, 0, alpha, 12);
        }
    }
    if (list->unk_0198 != 2)
        return;
    angle = ((list->unk_0194 * 9) / 4) % 180;
    phase = (u16)(((s64)(angle << 12) * 0xb60b60b60bLL + 0x80000000000LL) >> 44);
    alpha = (float)(u32)(((SCAN_TRIG_TABLE[(phase >> 4) * 2] * 60) >> 12) + 40) / 100.0f;
    index = 15;
    switch (list->unk_0190)
    {
    case 1:
        func_02057ddc(0xffce4c00);
        index = 15;
        break;
    case 2:
        func_02057ddc(0xfa8d1e00);
        index = 16;
        break;
    case 3:
        func_02057ddc(0x2ae6b200);
        index = 17;
        break;
    }
    func_0205de40(2, list->image, index, 0, 0, 1.0f, 1.0f, 0, alpha, 14);
    func_02057df8();
}
```

Attempt 2 final validation: `ninja`, anticheat, all nine unittest tests,
the match gate and checksum pass. The match gate checks remaining C
definitions; it does not establish a match for the omitted hard function.
All built artifacts remain byte-identical to the original.


Attempt 3 restored and compiled the carried-over transition body, confirming
99.90179% again before further work. Exhaustive permutations of the first
four inline-wrapper arguments and 800 permutations of all ten arguments did
not change the layer-21 ordering. Additional trials covered coordinate pairs
in structs and arrays, moving-layer inline boundaries, pointer-borrowed
coordinates, signed/unsigned negation and equivalent arithmetic, offset
reassignment, volatile image reads, and function-local optimizer settings.
None produced the original ordering without other differences. All trial
forms and optimizer pragmas were removed. The candidate above remains the
hard-list entry; the original delink still supplies this function. The
reviewer's requirement to define and match all eight functions remains
unresolved, regardless of the gate result for the seven retained bodies.

Attempt 3 final validation: `ninja`, anticheat, all nine unittest tests,
match (87 retained C definitions), and checksum pass. This does not satisfy
the eight-function acceptance criterion: the match gate excludes the omitted
`func_020a4a70` definition. Its last tested C candidate was 99.90179%.

Attempt 4 (claude) re-confirmed the candidate (single mismatch at word 107,
`mov r0,#2` vs ROM `mov r3,r6`) and narrowed the cause. In the compiled
output, how an argument-register copy is ordered depends on where its source
value is defined:
- If the value is defined earlier in the same basic block (`offset` for layer 18,
  and `-offset` for layer 21 in every candidate), `mov r3` is emitted after the
  constant moves into r0/r2.
- If the value is defined in an earlier block (`offset`/`-offset` in the
  `offset < 32` block, or `elapsed` substituted experimentally for layer 21),
  `mov r3` comes first, as in the ROM.
- If the call is forced into its own block (`if (elapsed)` guard, extra code),
  the negation is evaluated before the constants.
So the original compiler apparently saw a block boundary between the layer-18
call and the layer-21 setup that emits no code. Forms tried that did not keep
such a boundary or change the order: an unused label, `if (0) goto` to a label,
`do{}while(0)`, `for(;;){...break;}`, single-iteration `for`, `switch(0)`,
`switch(offset){default:}`, `if (offset == offset)`, `if (1)`, inline helpers
(per call, per pair, returning offset, early-return inside the helper),
`neg` locals before/after the layer-18 call (including reused `elapsed`/`index`),
assignment inside arguments, `0 - offset`, `-1 * offset`, `~offset + 1`,
`(s32)(0u - offset)`, int/float locals for priority, scale and y, and 24
equivalent forms of the elapsed/scale/alpha/offset computations. Several of
these change sizes or register allocation; none fix word 107. A human
decomp.me scratch should look for a control-flow shape that leaves no code
between the two calls.
