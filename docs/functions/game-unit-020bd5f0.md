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
  Returns the count written. It sits at the end of the file: defined directly
  after its caller `func_020c7428`, objdiff dropped that caller to 99.94%.
  The neutral name stays because the id categories are not identified.

### Hard list for M1-T1140

- `func_020c0d48` (1740 bytes): the kind-0 message callback (descriptor +0x20).
  A full C body built and matched the control flow, but MWCC promoted the
  message value read by the inlined "parameter present" getter to a register.
  The ROM keeps that value in a stack slot at sp+4 (zeroed at entry). Tried:
  a `static inline` getter in early-return, found-flag, ternary and nested forms;
  a non-static `inline` getter; a one-element array for the value; a non-inline
  `static` getter (not inlined at all). None kept the stack slot. The draft was
  removed. Message layout: kind word at +0, then a mask byte at +4 whose bit k
  marks `value[k]` at +8+4k. The final attempt reconstructed the full
  dispatcher again, including its sixteen-slot outgoing descriptors. Making
  the local value volatile preserved the stack slot but generated an 1804-byte
  body with extra reloads; a nonvolatile local passed to a volatile-output
  getter was promoted again (1708 bytes). Neither draft is retained.
  Continuation: grouping `tmp` and the message value in one local struct and
  passing `&tmp` to `Unk0bd5f0_Unk_0c7f70` makes the value's address escape,
  so MWCC keeps it at sp+4; a getter that preloads `value[bit]` and returns
  `(mask & bit) ? (*out = v, 1) : 0` then reproduces every getter and all
  descriptor/table code. Writing the zero initialisation through
  `s32 addr = (s32)&box.value; *(u32 *)addr = 0;` also reproduces the entry
  `add r3, sp, #4; str r2, [r3]`. The resulting 1740-byte body differs from
  the ROM by one scheduler swap in the kind-6 arm: the ROM stores
  `p->unk_000c = 37` before materialising `&tmp`, while MWCC hoists the
  address one instruction earlier. Source orders, temporaries, inline
  helpers, volatile forms and every `opt_*` pragma (on/off) were tried; the
  swap persists, so the draft is not retained.
- `func_020c5dc0` (2528 bytes): kind-3 drawing callback, installed at
  descriptor +0x18 by `func_020c2578`. A complete C draft reached 99.80%
  with the correct 2528-byte size. The remaining 21 instruction differences
  are register choices in the visible-row loop: the ROM uses r7 for the index
  and r4/r5/r6 for the row pointer and text coordinates; MWCC assigns r4 to
  the index and r5/r6/r7 to those derived values. Trials covered signed and
  unsigned counters and coordinates, explicit row pointers and coordinate
  accumulators, loop forms, local scopes and declaration order. A typed
  twelve-byte row array eliminated an extra induction variable; a signed
  visible-count local matched the scrollbar register allocation. Assembly
  review also corrected two boundaries in the inherited draft: the rendering
  reset after the optional selector-22 icons is unconditional, and only the
  brightness call is conditional on the message position being nonnegative.
  The message text itself is still drawn. The nonmatching draft and its unused
  type views were removed; the original delink supplies the callback.
- `func_020bf240` (2972 bytes): a complete C update callback now reaches
  **99.45491%** with the original size and 552-byte stack frame. Explicit
  transition-bank indexing, signed mapping addressing, an unconditional saved-row
  read and ordered pointer additions reproduce all but the state-8 global-load /
  state-store / fade-store sequence. Local pointer/value variants, access-order
  variants, global array types and volatile trials did not reproduce that sequence.
- `func_020c5094` (3372 bytes): a complete C update callback now reaches
  **98.30605%**, compiling to 3328 bytes with a 724-byte local frame instead of
  768 bytes. All state arms, float transitions, descriptor submissions, temporary
  halfword buffers, countdown and final subobject update are implemented. The ROM
  retains eleven four-byte setter temporaries which the candidate eliminates;
  those stores and the consequent stack offsets remain unresolved. A second
  compile using pointer-valued setters and individual initialized locals produced
  the same size and percentage.
- `func_020c6888` (2588 bytes): a complete C message callback now reaches
  **99.659966%**, with the original size and 140-byte local frame. Correcting
  the kind-6 provider to receive its third pointer argument preserves its outgoing
  descriptor. Separate value-1/value-2 arms and unsigned-byte classification
  reproduce all but one adjacent instruction swap at +0x7b8/+0x7bc: selected-id
  address calculation versus output-object load. Pointer expressions, local
  temporaries, signedness, provider types, inline wrappers, volatile loads and
  definition ordering did not remove the swap.

The three complete candidates, shared context, exact comparison commands and
concrete failed experiments are preserved in
[the attempt-2 scratch notes](game-unit-020bd5f0-attempt2.md). They are excluded
from production because none passes exact matching. This supersedes the earlier
assembly-only observations; no additional target is claimed complete.

These five entries are the hard list for a human scratch via
`tools/decompme.py`; no public upload was performed. Only three of the eight
card targets are implemented. Passing the gate below verifies retained C
functions, not completion of the five omitted targets.

Validation: `tools/match_gate.py` rebuilds successfully and passes (217 retained
C functions checked at 100% with the current comparison base). The three
retained card targets are individually confirmed at 100% in the generated
report. Checksum reports all artifacts byte-identical, anticheat passes, and
all nine unit tests pass. No new tests were required by this card.

Continuation verification: the inherited three target bodies still report 100%
individually; the five hard-list targets report 0% and remain original delink
code. Source comments now state the descriptor allocation lifetimes and the
collector's eight-word output capacities. No additional target was matched.
The closest remaining target is `func_020c0d48`: the draft described above has
the ROM's full 435-instruction length and every instruction, with only the
kind-6 store/address pair in the opposite order. Complete attempt-2 bodies for the two state callbacks and kind-3 message
callback are preserved in the linked scratch notes. The drawing callback's
previous full-body experiment remains documented above.

Attempt-2 validation: reconstructed each of the three candidates directly from
its saved Markdown code blocks and reproduced the percentages above. `ninja`
succeeds; anticheat succeeds; all nine unit tests pass; the match gate checks
4473 retained C functions at 100% against the current comparison base; checksum
reports all artifacts byte-identical. The three retained card targets remain
100% individually. The five deferred targets still have no compiled C body;
passing these gates does not satisfy the eight-target acceptance criterion.
