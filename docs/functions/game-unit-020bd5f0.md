# src/game/unit_020bd5f0.c

## M1-T1134 (all 100% in objdiff)
- `Unk0bd5f0_Unk_0bd5f0` (36 B): predicate over two words of the object in r0; true only when the
  word at +8 is 2 and the word at +4 is >= 2.
- `Unk0bd5f0_Unk_0bd614` (28 B): loads the word at `data_0213c4d4[index]` and forwards it to
  `func_02057ddc`, which stores it into four consecutive words of `data_02168b24`; returns 0.
- `Unk0bd5f0_Unk_0c1ad8` (28 B): tail-calls `func_020c8008(0, 0, 0, 0)`.
- `Unk0bd5f0_IsSpecialId` (28 B): membership test for ids 5, 6, 8 and 22.
- `Unk0bd5f0_Unk_0c20f0` (32 B): calls `func_020c1b94` with the object in `data_02176bb0` when that
  pointer is non-null.
- `Unk0bd5f0_Unk_0c7588` (32 B): lexicographic comparison of two 16-bit key pairs (word at +2 first,
  then word at +0); returns the difference.
- `Unk0bd5f0_SetCtxUnk1b8` (24 B): sets the word at +0x1b8 of the context in `data_02176bb4` to 1.
- `func_020c1968` (40 B): returns whether the signed byte at offset `0x348 + index` of the shared
  work area (`Unk02e000_GetWorkArea`) is non-negative.

## M1-T1135 (all 100% in objdiff)
The eight existing C bodies were verified against the delinked object with the configured
MWCC build and objdiff. Their behavior comments and contracts are now recorded in source.
No assembly or fallback bodies were needed.

- `Unk0bd5f0_IsState22or24` (48 B): returns false for a null global context;
  otherwise tests its first word for 22 or 24. The comparisons and the first-word
  writes in `Unk0bd5f0_Unk_0c7fbc` support the existing state predicate name.
- `Unk0bd5f0_Unk_0c8510` (48 B): takes an `Unk0bd5f0Obj *`; reads `unk_0100`
  and the byte `unk_0110` and passes them with zero to `func_020c72a4`, then writes
  `unk_0000 = 20`, `unk_0004 =` the caller's second argument and `unk_0114 = -110`.
  Kept separate from `Unk0bd5f0Ctx` (its -110 field is at +0x114, not +0x118).
- `Unk0bd5f0_Unk_0c20bc` (52 B): tests group 0 masks 0x40 and 0x80 with
  `func_020537b8`; returns true only if both are clear, short-circuiting the second query.
- `Unk0bd5f0_AnyIdWithFlagsMid` (76 B): scans ids 111 through 210 inclusive;
  returns true at the first id accepted by `Unk09974c_Unk_0998d8` whose record
  from `Unk09974c_Unk_099d78` passes `Unk09974c_HasFlagsMid`.
  The loop bounds and helper calls support the existing descriptive name.
- `Unk0bd5f0_AnyIdWithoutFlagsMid` (76 B): same scan, requiring the record to
  fail `Unk09974c_HasFlagsMid`; the negated helper result supports the name.
- `Unk0bd5f0_Unk_0c7f70` (76 B): no-op for a null global context; otherwise
  forwards `unk_0108` and all four caller arguments to `CampStatus_Unk_0dde3c`.
- `Unk0bd5f0_Unk_0c7fbc` (76 B): no-op for a null global context; otherwise
  writes 20 at +0, 22 at +4, -110 at +0x118, and zero at +0x120 and +0x11c.
- `Unk0bd5f0_Unk_0c842c` (76 B): no-op for a null global context; otherwise
  calls `Unk0ddeb0_Unk_0ddeb0` with the +0x100 word, the +0x114 word plus
  three, and constants -2, 0, 12 and 10.

Hard list for M1-T1135: none.
`Unk0bd5f0_Unk_0c75a8` remains decompiler-derived and outside this card.

## M1-T1136
Seven targets match at 100% with the configured MWCC compiler and objdiff.
Names are retained because the instruction accesses establish behavior but not domain meaning.

- `Unk0bd5f0_Unk_0c1870` (80 B): searches the signed-byte list at work-area
  +0x348 for the signed value at +0x354+i; returns the count at +0x357 on failure.
  The caller must provide a readable mapping index.
- `Unk0bd5f0_Unk_0c1918` (80 B): maps i through the signed byte at +0x348;
  returns false for a negative mapping, otherwise tests the mapped 60-byte record's
  +0xa8 halfword for 1 or its signed +0x92 halfword for a nonpositive value.
- `func_020c84c0` (80 B): calls `func_020c7304`, decrements the byte stack
  count at +0x124, passes the sub-object at +0x44 and the popped +0x128 entry
  to `func_020bcfc4`,
  forwards +0x108, +0x110 and the low byte of (+0x54 + 100) to `func_020c72a4`,
  then calls `Unk0a0ce4_Unk_0a0da4(2)`. Requires a populated selection stack.
- `func_020bd9c4` (84 B): initializes the descriptor size to 352 and kind to 0,
  clears +0x14 and stores five callback addresses; preserves +8.
- `func_020c2578` (88 B): initializes the descriptor size to 448 and kind to 3,
  clears +0x14 and stores its five callback addresses; preserves +8.
- `func_020c72a4` (96 B): looks up group 12 with the caller's selector; rejects
  indices at or above table word +12, otherwise resets conversion state, looks up
  and converts the entry, then forwards it to the borrowed object with (-1, 0, 0).
- `Unk0bd5f0_Unk_0c75a8` (100 B): compares readable halfword pairs, putting
  accepted ids first, then ordering by the second halfword and finally the id.

### Hard list for M1-T1136
- `func_020c18c0` (88 B): remains linked from the original delinked object.
  C trials implemented the signed mapping lookup at +0x348+i, a three-entry
  reverse scan at +0x354 and -1 for a negative or absent mapping. Best measured
  objdiff was 96.59%. MWCC emitted `sublt r0, r2, #1` for the early -1 return
  instead of `mvnlt r0, #0`, and reversed the loop equality operands.
  Tried signed/unsigned counters, signed-byte/int keys, declaration and initializer
  ordering, explicit result locals, conditional returns and integer-address forms.
  No nonmatching body is retained; a human can use `tools/decompme.py` for a scratch.

`Unk0bd5f0_Unk_0c2050` was subsequently verified in M1-T1137.

## M1-T1137 (all eight targets 100% in objdiff)

Names remain neutral: instruction accesses establish behavior, but no strings or
callers establish a more specific domain meaning. Parameters borrow their objects.

- `Unk0bd5f0_Unk_0c2050` (108 B): queries group-zero masks 0x40, 0x80,
  0x20 and 0x10, latching 1 into words +0x150, +0x154, +0x158 and +0x15c
  respectively. Clear queries preserve the previous word.
- `func_020c1f40` (112 B): initializes two descriptor flag bytes and sixteen
  word slots, sets flag bit 1 and slot 1 to 24, submits kind 3 to
  `func_020bcbc4`, then invokes the input latch routine.
- `func_020c7bc8` (124 B): searches an inclusive unsigned range for an accepted
  id. Exactly 411..900 uses `func_0209a158`; other ranges use
  `Unk09974c_Unk_0998d8`. Empty ranges return false.
- `func_020c1c4c` (132 B): zeroes six word slots, scans mappings starting at
  owner +0x44 until six entries or a negative signed mapping, collects halfwords
  at work-area +0xaa with stride 60, then refreshes via `func_020c1cd0`.
- `func_020c83a0` (140 B): returns for a null global context; otherwise calls
  helpers with 31 and no arguments, then configures its +0x108 object with
  `(1, 152, 0, 25, 10)` and `(1, 164, 1, 25, 10)`.
- `func_020c1d88` (144 B): collects the same six mapped ids and forwards them
  with the populated count and constants 18, 1 to the owner's +0xb4 object.
- `func_020c7b30` (152 B): counts accepted ids in an inclusive signed range,
  wrapping the count to sixteen bits. Exactly 111..210 additionally requires
  the id's record to pass `Unk09974c_HasFlagsMid`.
- `func_020c1af4` (160 B): collects and forwards ids as in `func_020c1d88`,
  then refreshes the owner with `func_020c1cd0`.

Collection routines require readable mappings and referenced 60-byte records.
The unsigned range scan requires an upper bound below UINT32_MAX when no match
is found, as in the original incrementing loop.

Hard list for M1-T1137: none. No assembly fallback bodies were added.

## M1-T1138 (all eight targets 100% in objdiff)

The existing TU was extended. Neutral symbols are retained because accesses and
helper calls establish behavior but do not establish domain names. Object and
work-area pointers are borrowed; mapped indices must reference readable records.

Typed layouts (all file-local in the .c; no other TU uses them):
- `Unk0bd5f0List`: the 352-byte object of the kind-0 descriptor (`func_020bd9c4`,
  release callback `func_020c0c5c`). Used by `func_020c0c5c`, `func_020c1fb0`,
  `func_020c1414`, `func_020c1b94`, `func_020c1cd0`, `func_020c1770` and the
  earlier `func_020c1af4`/`c1c4c`/`c1d88`.
- `Unk0bd5f0SelectObj`: the 448-byte object of the kind-3 descriptor
  (`func_020c2578`, release callback `func_020c67a0`). Used by `func_020c67a0`,
  `func_020c7304` and `func_020c84c0`. Kept separate from `Unk0bd5f0List`: the
  descriptor sizes differ and the same offsets hold different data (+0x3c is a
  sub-object in the kind-0 object but a released handle in the kind-3 one).
- `Unk0bd5f0SubObj`: a 28-byte sub-object at +0x20/+0x3c (kind 0) and +0x44
  (kind 3); +8 is the first collected index and +0x10 the selected index.
- `Unk0bd5f0WorkArea`/`Unk0bd5f0Record`: base record fields (+0x12, +0x1c, +0x1e),
  text at +0x48 and record fields +6/+0x1a/+0x1c were added.
`func_020c0c5c` and `func_020c67a0` keep `void *` parameters because they are
stored in the descriptor's `void (*)(void *)` callback slots.

- `func_020c1fb0` (160 B): acts only for kind 37. Mode 25 uses the
  1-based selection `unk_0020.unk_0010` into `unk_0354` (indexed from
  `unk_0354 - 1` so the -1 folds into the load offset, as in the original),
  with a special -1 dispatch for index zero. Mode 26 uses `unk_003c.unk_0010`
  into `unk_0348`; that read adds the index to the typed field's address as u32
  because plain indexing reverses the original add operands (See DEC-002). Negative mappings call
  the clearing helper; other mappings go to `func_020c1990`.
- `func_020c1414` (172 B): resets conversion state, converts work-area
  +0x48, then converts the three +0x354 mappings using group 18, selector 1,
  and mapped halfword ids at +0xaa with stride 60. Negative mappings use an
  empty halfword string. Sends the final conversion result to the supplied
  output, then refreshes via `func_020c1b94`. Pointer-typed conversion
  declarations and the local empty-string initializer reproduce register allocation.
- `func_020c1b94` (184 B): submits the base record at +0x12 with signed
  halfwords +0x1c/+0x1e, then each valid +0x354 mapping's record at +0x7e
  and signed halfwords +0x92/+0x94 (stride 60). Slots are 0 and 1..3.
  Uses object +0x138/+0x13c/+0x140 and sets output byte +0x40 to 2.
- `func_020c1cd0` (184 B): accepts six readable word ids. For each nonzero
  id, scans records up to work-area byte +0x357 for matching halfword +0xaa,
  submits the first matching record with the six-slot index, then sets output
  byte +0x40 to 2. Uses object +0x144/+0x148/+0x14c.
- `func_020c67a0` (232 B): signals 30, conditionally releases handles
  +0x3c/+0x40, releases +0x188, the two +0x18c entries and +0x19c,
  then releases outputs +0x100 through +0x10c. Released handles are cleared;
  output handles are reread and cleared only when still non-null.
- `func_020c0c5c` (236 B): conditionally releases +0x10/+0x14, releases
  outputs +0x144/+0x138, the two +0x18 entries and outputs
  +0xac/+0xb4/+0xb0, then clears global `data_02176bb0`. Output handles
  are reread after their release calls before conditional clearing.
- `func_020c1770` (256 B): recounts nonnegative +0x348 mappings into
  object +0x60, resets the +0x20/+0x3c subobjects, collects up to six ids
  beginning at object +0x44, forwards the populated count to +0xb4, then
  refreshes those ids through `func_020c1cd0`. The collection loop is inlined
  as in `func_020c1af4`.
- `func_020c7304` (292 B): derives a row count from group 12 and the
  object's selector, allowing a positive helper result to override it. Rebuilds
  selection subobjects and eight row values from +0xe0 flags, updates the
  three output objects, then sets state 20, next state 24, both transition
  words to -110 and the remaining two transition words to zero. Requires a
  valid selected index for its +0xe0 array and valid output objects.

Validation: `ninja`, anticheat, all nine unit tests, match and checksum gates pass.
No new tests were required by the card; objdiff checks exact generated code.
Hard list for M1-T1138: none. Original delink configuration remains human-owned.

### Earlier hand-matched functions
- `Unk0bd5f0_SetCtxUnk1b8`: hand-matched
- `Unk0bd5f0_IsSpecialId`: hand-matched
- `Unk0bd5f0_Unk_0bd5f0`: hand-matched
- `Unk0bd5f0_Unk_0c1870`: hand-matched
- `Unk0bd5f0_Unk_0c1918`: hand-matched
- `Unk0bd5f0_Unk_0c20bc`: hand-matched
- `Unk0bd5f0_AnyIdWithFlagsMid`: hand-matched
- `Unk0bd5f0_AnyIdWithoutFlagsMid`: hand-matched
- `Unk0bd5f0_Unk_0c7f70`: hand-matched
- `Unk0bd5f0_Unk_0c7fbc`: hand-matched
- `Unk0bd5f0_Unk_0c842c`: hand-matched
- `Unk0bd5f0_IsState22or24`: hand-matched
- `Unk0bd5f0_Unk_0c8510`: hand-matched

## M1-T1139

Seven targets match at 100% in objdiff. Existing neutral symbols are retained:
accesses and helper calls establish behavior, but do not establish domain names.
The original delink continues to supply the remaining target; no assembly was added.

The kind-3 `Unk0bd5f0SelectObj` view now includes eight collected ids at +0x148,
a range byte at +0x17c, a signed index halfword at +0x17e, and the existing
context marker at +0x1b8. The global context uses this view because the new
selection routines access these fields and the already-established +0x44/+0x60
subobjects. `Unk0bd5f0IdInfo` exposes only the metadata flag word at +0x24.
These layouts remain local to the TU. The text-output helper's final argument
is now a borrowed pointer; existing integer conversion results are explicitly cast.

- `func_020c1e18` (296 B): reads two signed halfwords from the borrowed
  record and formats four values through the output's first word. The slot selects
  a ten-unit row; the first value uses color d below one fifth of the first
  record value, otherwise c. Other values use c. The output and record must be readable.
- `func_020c1990` (328 B): remains original; see hard list below. Collects
  nonzero halfword ids from either the base selection or an indexed 60-byte record,
  derives a flag from statuses 1/7/6/2 or a nonpositive signed value, then forwards
  the index, collected ids, count and flag to `func_020c8008`.
- `func_020c14c0` (344 B): configures data `data_02150558`, then draws up to
  two bars for positive input values. Width is the low byte of
  `(114688 / ((maximum << 12) / value)) % 29`, replacing zero with one.
  Uses ids 0x1d09/0x1d07 for the first bar according to its one-fifth threshold,
  and 0x1d08 for the second. Borrows two signed maxima; slot uses thirteen-unit
  rows. The caller must supply ratios with nonzero divisors.
- `func_020c1618` (344 B): same arithmetic and contracts, configuring
  `data_0215055c` and using ids 0x1d1c/0x1d1a/0x1d1b.
- `func_020c7428` (352 B): clears eight collected ids, counts an inclusive
  range, populates ids and row flags when nonempty, and updates output +0x104.
  A nonzero fifth argument also updates +0x108. Empty ranges submit an empty
  halfword string. Rebuilds the eight-row subobjects, then writes global state 20,
  next state 24, transition -110 and two zero transition fields. Requires a live
  kind-3 object and global context.
- `func_020c8210` (400 B): stores the range selector byte at +0x17c and
  dispatches selectors 0..3 to ranges 211..260, 261..310, 311..360 and 361..410.
  Empty ranges fill the eight flags with word value 1. All selectors then set
  global state 22, transition fields 0 and 0x3f800000, and duration 10.
  Requires a live global context; other selectors skip range setup.
- `func_020c8008` (520 B): returns for a null context; otherwise clears
  collected ids and stores the index halfword. Zero count creates a one-row empty
  output. Nonzero count copies caller ids and keeps rows available only when flag
  is clear, metadata exists, metadata bits 9..10 are 1 or 3, and the index/id
  helper accepts the pair. Refreshes subobjects and output, then sets state 22.
  The caller owns the ids and must keep count within the eight-slot capacity.
- `func_020c7cdc` (660 B): fills both eight-word availability banks with 1,
  then clears selector-specific rows using prerequisite queries, inclusive id
  searches, or the shared signed mappings. Selector 16 also queries and resets
  another subsystem and returns 2; other selectors return 0. Requires a borrowed
  live kind-3 object and readable shared mappings. Explicit case 0 preserves the
  original switch table; paired stores follow the original bank order.

### Hard list for M1-T1139

- `func_020c1990`: best measured objdiff 98.48%, with the correct 328-byte
  body. MWCC swapped the count and flag registers and the source/destination
  scratch registers in the collection loops. Trials covered signed and unsigned
  flag/count types, initialization and declaration order, inner/outer loop locals,
  explicit output pointers, helper prototypes, register hints, equivalent conditional
  forms. A narrow index parameter also changed an
  existing caller, so its original word-sized declaration is preserved. The record
  multiply can match with a signed-halfword cast of that word-sized index.
  The nonmatching C body and its unused record views were removed. A human can
  create a scratch with `tools/decompme.py`; no public upload was performed.

Validation: the build through `tools/match_gate.py` passes (all 46 defined C
functions in the TU at 100%), anticheat passes, all nine unit tests pass, and
checksum reports all artifacts byte-identical. No new tests were required by
the card. Seven of eight card targets are implemented; `func_020c1990` remains
unmatched in the original delink.

## M1-T1140

Four functions match at 100%. The four callbacks on the hard list still link from the delinked object.

- `func_020bd630` (100%): init callback of the kind-0 list screen (installed by
  `func_020bd9c4`). Publishes the object in `data_02176bb0`, loads its resources,
  clears the state, creates the text objects, counts the valid work-area mappings
  and fills the two lists with the mapped record ids.
- `func_020c2110` (100%): init callback of the kind-3 select screen (installed by
  `func_020c2578`). Publishes the object in `data_02176bb4`, creates the text and
  animation objects, sizes the cursor from `func_020c7cdc` (or the group-12 table
  count minus 99) and passes `Unk0986ac_Unk_098990` a value chosen by the first
  set flag among 0x712..0x70e.
- `func_020c760c` (100%): collects the listed ids in `[first, last]` into a temporary
  `{id, key}` row array (key taken from the per-category record of the
  `Unk09974c` lookups by id range: 51..110, 111..210, 211..410, 411..900,
  901..1120, 1121..1340, 1341..1460), sorts it with `Unk0bd5f0_Unk_0c75a8` when
  the whole range is 411..900 and `Unk0bd5f0_Unk_0c7588` otherwise, then skips
  `skip` rows and writes up to 8 ids, clearing `flags[k]` for rejected rows.
  Returns the count written. The collector follows the `func_020c7b30` and
  `func_020c7bc8` helpers, before the message callback block. Its caller
  `func_020c7428` also matches at 100%.
  The neutral name stays because the id categories are not identified. Its
  `(last - first) * 4` allocation is one row short for the inclusive loop; that
  is the original behaviour and is documented at the allocation.
- `func_020c6888` (100%): kind-3 message callback (descriptor +0x20, installed by
  `func_020c2578`). Kinds 0..4 update state, selection and transition words;
  kind 3 dispatches the selected id, restores/pushes the selection stack and
  posts a kind-3 input descriptor. The only remaining scheduling difference was
  the address of the selected id versus the output-object load in the
  `value == 12` non-25 arm; an early `return` after that arm's
  `func_020e7f44(0, 0, 9, 12)` (equivalent to the shared tail return, because
  the arm's `box.value` is not 7) reproduces the original schedule exactly.

### Hard list for M1-T1140

These callbacks remain in the delink for follow-up in a decomp.me scratch.

- `func_020c0d48` (1,740 bytes): kind-0 message callback. The best draft has the
  ROM's size and every instruction except one adjacent kind-6 pair: the ROM
  stores `p->unk_000c = 37` before materialising `&tmp`, while MWCC emits the
  address first. Getter, value-slot, address-expression, volatile, block and
  `opt_*` trials did not change that order.
- `func_020c5dc0` (2,528 bytes): kind-3 drawing callback. The complete draft has
  the correct size and reached 99.80%; the remaining 21 differences are register
  choices in the visible-row loop (ROM: index r7 and row/coordinates r4/r5/r6;
  MWCC: index r4 and r5/r6/r7). Counter, pointer, coordinate, loop-form, scope
  and declaration trials did not remove them.
- `func_020bf240` (2,972 bytes): kind-0 update callback. A complete draft has the
  original size and 552-byte frame and reaches 99.45491%. The remaining
  difference is the state-8 global-load / state-store / fade-store schedule.
  Local pointer/value, access-order, global-array-type and volatile variants
  did not reproduce it.
- `func_020c5094` (3,372 bytes): kind-3 update callback. A complete draft reaches
  98.30605% at 3,328 bytes with a 724-byte local frame. The ROM keeps eleven
  four-byte setter temporaries that the candidate eliminates, shifting the frame
  and descriptor/buffer offsets. Typed pointer setters did not restore them.

## M1-T1142

This card covers only `func_020bfddc`. No C body is retained: the match gate
requires 100% for every defined function, and the best draft did not reach it.

`func_020bfddc` is the kind-0 draw callback installed by `func_020bd9c4` at
descriptor +0x18. It borrows the live 352-byte `Unk0bd5f0List` and the shared
work area. The reconstructed behaviour:

- Sets 2D layers 5 (20 sprites from 20) and 6 (18 sprites from 22), then draws
  the kind-0 frame through `CampStatus_Unk_0ddd2c`.
- Four party rows: empty/highlight sprites 0x13/0x18, overlay 0x14, name via
  `Unk0ddeb0_Unk_0ddeb0`, HP/MP bars via `func_020c14c0`, clipped text, and an
  optional status icon. Slot 0 is the player (`CampStatus_Unk_0dd910`); slots
  1..3 use `unk_0354[i-1]` as a signed record index.
- Mode 25/26 and kind 29/36 cursor overlays, including the blinking bar from
  `func_020ddf38(data_0215f05c.unk_0018)` (ids 0x1d0b / 0x1d1f).
- Six mapped-record rows from `unk_0348[first + i]`, a 0x1d12 scrollbar, party
  membership by comparing record ids at work+index*0x3c+0xaa with the three
  `unk_0354` ids, then either the demon path (`CampStatus_Unk_0dd9d8`,
  `func_020c1618`) or the party-member path (`CampStatus_Unk_0ddb04`).
- State-22 and state-15 fade quads through `func_02057d54`.

The CampStatus unit view used by `CampStatus_Unk_0dd9d8` / `CampStatus_Unk_0ddb04`
starts 4 bytes before each 60-byte `Unk0bd5f0Record` (work-area +0x74 + index*0x3c).

### Hard list for M1-T1142

- `func_020bfddc` (3,712 bytes): kind-0 draw callback. A complete typed C draft
  from m2c plus control-flow cleanup reached **96.14%** at 3,704 bytes (8 bytes
  short of the ROM, same 0x40 local frame and `{r3-r11,lr}` prologue). Remaining
  differences:
  - Second four-row loop: ROM holds the row index in r9 and y in r8; MWCC swaps
    them.
  - Third loop does not spill `work+0x74` to `sp+0x2c` or `i+10` to `sp+0x28`;
    MWCC uses immediates and CSE of the mapping byte, omitting the two extra
    `ldrsb` reloads of `unk_0354[i-1]`.
  - Six-row skip uses predicated `ldrge`/`cmpge` on `&unk_0348[first]` rather
    than the ROM's `blt` plus `(work+first)[0x348]`. Mapping is reloaded from a
    stack first rather than `p->unk_003c.unk_0008 + (work+i) + 0x348`.
  - Six-row loop: ROM holds the row index in r8 and y in r5; MWCC uses r7/r8.

  Trials: combined vs nested conditions (duplicating the sprite-0x13 else grew
  the body to 3,892 bytes and dropped the match to 89%); `y += 13, i++` vs
  `i++, y += 13`; `w->unk_0354[i-1]` vs `(s8 *)((u32)w + i + 0x300)[0x53]`;
  hoisted `units = work+0x74` / `clip_r = i+10`; inverted `&&` skip vs `||`;
  walking pointer as `&unk_0348[first]` vs `work+first`; mapping reloads;
  duplicated cursor y expressions. Adding the draft also dropped
  `func_020c1c4c` to 99.85% and `func_020c6888` to 99.97%, so it is not kept.
  A human can open a scratch with `python3 tools/decompme.py scratch func_020bfddc`.

## M1-T1143

This card covers only `func_020bda18`. No C body is retained: the match gate
requires 100% for every defined function, and the best draft did not reach it.

`func_020bda18` is the kind-0 list input callback installed by `func_020bd9c4` at
descriptor +0x10. It borrows the live 352-byte `Unk0bd5f0List` and the shared
work area. It returns immediately unless state (`unk_0000`) is 17; kind 37 also
requires `Unk0bd5f0_IsState22or24`. The reconstructed behaviour:

- Copies `unk_003c.unk_0008` into `unk_00b8`, then dispatches on mode `unk_0008`.
- Mode 27 (confirm overlay): A-button (`func_02053800(0, 1)`) runs kind 33 through
  `func_020e7194` or kind 35 through `func_020f8ff4`, flashing `unk_0018[1]` with
  color `0x6BFFB5FF` on success.
- Mode 25 (party rows): auto-repeat up/down on relative row
  `unk_0020.unk_0010 - unk_0020.unk_0008`, a six-slot `Unk0bd5f0InputDescriptor`
  submit on release, A-button per kind (29/31/32/34/36/37), then
  `Unk0bcc7c_Unk_0bcdf8` on `unk_0020` with cross-list jumps at relative rows 0
  and 3.
- Mode 26 (mapped-id list): the same cursor-hold pattern on `unk_003c`, A-button
  per kind, and `Unk0bcc7c_Unk_0bcdf8` on `unk_003c` with jumps at the first and
  last visible rows.
- If `unk_003c.unk_0008` moved, rebuilds six mapped ids (`+0x348` / `+0xaa`) into
  `unk_00b4` via `CampStatus_Unk_0dde3c` and `func_020c1cd0`.
- B (`mask 2`) and X (`mask 0x800`) when nothing else handled.

The 0x1bc local frame is six `Unk0bd5f0InputDescriptor` objects plus a six-id
buffer and two `data_0213c4fc` words. `Unk0bd5f0SubObj` now names `unk_000c` /
`unk_0014` / `unk_0018` (previous start, previous selected, wrap) to match
`SelectionState`; the list object names `unk_00c8` / `unk_00d0` / `unk_00d4` /
`unk_00dc` from these accesses. Offsets of existing fields are unchanged.

### Hard list for M1-T1143

- `func_020bda18` (6,184 bytes): kind-0 input callback. A complete typed C draft
  from m2c plus goto-shaped navigation reached **98.87%** at 6,180 bytes (4 bytes
  short of the ROM, same 0x1bc local frame and `{r3-r11,lr}` prologue). Remaining
  differences:
  - Kind reload after `Unk0bcc7c_Unk_0bcdf8` uses r7; the ROM uses r1.
  - Mode-26 cursor tests load `unk_003c.unk_0010` / `unk_0008` into r1; the ROM
    uses r5 (`temp_r5_6` / `temp_r5_7` comma expressions).
  - `data_0213c4fc` address is loaded after the `unk_00c4` stores; the ROM loads
    the literal first.
  - Final `func_020c1968(unk_003c.unk_0010)` CSEs to one `ldr r0`; the ROM does
    `ldr r2, [r4, #0x4c]` / `mov r0, r2` (the missing 4 bytes).

  Trials: m2c control-flow cleanup; six function-scope descriptors for the 0x1bc
  frame; extra `GetWorkArea` removed so the cursor-hold path reuses r0; `unk_00e0
  = 0x19` duplicated in both kind-37 arms; party up-navigation as five
  `cmp`/`beq` gotos into a shared block plus `sel == 1 && (kind == 29 || 31)`;
  list down-navigation as `cmpne`/`beq` then `bhi` to kind 30; swapped
  `kind == 29 || 31` vs else on the relative-row-3 jump so the ROM's `bne` polarity
  matches. Sibling functions (`func_020bd9c4`, `func_020bd630`, `func_020c1f40`,
  `func_020c1c4c`, `func_020c6888`) stayed 100% with the typed draft in the TU.
  The body is not kept. A human can open a scratch with
  `python3 tools/decompme.py scratch func_020bda18`.

## M1-T1144

This card covers only `func_020c25d0`. No C body is retained: the match gate
requires 100% for every defined function, and the best draft did not reach it.

`func_020c25d0` is the kind-3 select-screen input callback installed by
`func_020c2578` at descriptor +0x10. It borrows the live 448-byte
`Unk0bd5f0SelectObj`. Prologue is `{r3-r11,lr}` with a 0x278 local frame
(20-byte prefix plus nine 68-byte `Unk0bd5f0InputDescriptor` objects at
+0x14, +0x58, +0x9c, +0xe0, +0x124, +0x168, +0x1ac, +0x1f0, +0x234). Two
jump tables exist; every other dispatch is an if/else chain.

Reconstructed behaviour:

- State 25 (`unk_0000 == 0x19`): `Unk0bcef4_Unk_0bd368` on +0x60/+0x44 must
  succeed, then state becomes 24. Selector `unk_0110 == 1` plays
  `func_020e7f44(0, 0, 9, 12)` and jump-table-dispatches the selected row
  `unk_0044.unk_0010` (0..7) onto new selectors 2, 9, 15, 10, 24, 16, 14, 26,
  with row-1/row-2 posting kind-1 `func_020bcacc` descriptors. Other
  selectors 2, 3, 4, 9, 10, 14, 16, 18, 24, 25, 26 push, refresh, or pop
  rows (`func_020c7304` / `func_020c7428` / `func_020c84c0`) and post
  descriptors. Selector 18 also counts nonnegative work-area +0x348
  mappings and either posts kind 7 or sets state 2.
- State 24 (`unk_0000 == 0x18`) with `unk_016c == 0`: `unk_0170` pushes
  stack value 6 and sets state 8; `unk_0174` posts a kind-4 confirm overlay
  (`Unk0bc1a8_Unk_0bc928`) and selector 23. Otherwise `Unk0bcc7c_Unk_0bcdf8`
  on +0x44, A-button (`func_02053800(0, 1)`) confirms the row, and the
  remaining selector arms handle L/R/B/X, range fills via `func_020c760c`
  (211..260 / 261..310 / 311..360 / 361..410), and the final jump table on
  `unk_0110` (0..26) which refreshes `unk_0108` through `func_020c72a4`.

Observed padding fields, not named in the TU because no body is kept:
+0x198 (handle from `func_0205ad9c`), +0x1a8..+0x1b4 (cursor-repeat
latches), +0x1bc, and anim +0x3a (`Unk065e88_SetFlag3a` companion).

### Hard list for M1-T1144

- `func_020c25d0` (10,948 bytes): kind-3 input callback. m2c
  (`--void --no-switches --context` with `Unk0bd5f0SelectObj`) plus stack
  overlay of nine `s32[17]` descriptors compiled at **11,228 bytes**
  (280 over), frame **0x270 vs 0x278**. Prologue sequence matches (r9
  object, `cmp #0x19`, `Unk0bcef4_Unk_0bd368`, store 24, selector `cmp #1`,
  first jump table) once irregular switches are if/else. Wrapping locals in
  a struct to force the missing 8 bytes produced 0x27c or 0x280. A typed
  partial of only the selector-1 jump table DCE'd unused descriptors down
  to a 68-byte frame and r4 instead of r9.

  Word-level compare against the ROM was ~1.5% because every `sp` offset
  and branch displacement shifts with the 8-byte frame gap and the extra
  280 bytes (m2c dropped `func_020bcacc`'s reused r1, extra pointer casts,
  and non-CSE'd clear loops). `clearDesc`/`setDesc` as used by
  `func_020c6888` were not enough to recover the frame in isolation.

  Trials: raw m2c; typed `--context`; `--no-switches`; nine `s32[17]`
  overlays vs nine named descriptors; struct-wrapped stack (`pad[2]` /
  `pad[1]`); partial jump-table-only body. No nonmatching body is kept. A
  human can open a scratch with `python3 tools/decompme.py scratch func_020c25d0`.
