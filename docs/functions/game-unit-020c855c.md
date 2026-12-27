# src/game/unit_020c855c.c

## M1-T930

Names remain neutral because the instructions establish field operations, not
higher-level game semantics. Evidence addresses below refer to the original ARM
instructions in `build/delinks/src/game/unit_020c855c.o` (loaded at 0x020c855c).
All seven retained card functions report 100% objdiff.

- `Unk0c855c_Unk_0ca690`: returns the input byte pointer plus 0x6180.
  Evidence: 020ca690 adds 0x2180 then 0x4000. The caller owns the region.
- `Unk0c855c_Unk_0c92dc`: reads the unsigned halfword at offset 0x3a,
  then returns that index from the word table `data_0213c51c`.
  Evidence: 020c92dc–020c92e4. The index must be valid for the table.
- `Unk0c855c_Unk_0ca58c`: clears words at offsets 0, 0x14, 0x18 and
  0x1c; leaves intervening words intact. Evidence: 020ca58c–020ca59c.
  The input must cover at least eight writable words.
- `Unk0c855c_Unk_0c92c0`: dispatches `data_0213c54c[index]` to
  `Unk0ca69c_Unk_0ca6a4`, using the unsigned halfword at offset 0x3a.
  Evidence: 020c92c0–020c92d0, including the indirect tail call.
- `Unk0c855c_Unk_0c9b90`: selects a record using stride 0x60 and forwards
  the supplied value to `func_020c98ec` with a third argument of zero.
  Evidence: 020c9b90–020c9ba4. The integer first parameter represents the
  original 32-bit record-array address; callers must supply a valid index.
- `Unk0c855c_Unk_0c9d8c`: scans four records at stride 0x60; sets word
  0x1c to one where word 0x30 is nonzero. Evidence: 020c9d8c–020c9db0.
  The byte pointer must cover all four records; other fields are preserved.
- `Unk0c855c_Unk_0c9bac`: returns zero upon finding any zero word at
  offset 0x30 in four records, otherwise one. Evidence: 020c9bac–020c9bd4.
  The byte pointer must cover four records at stride 0x60.

### Hard list

- `func_020c9eb0` (48 bytes): left in the delinked original. It creates a
  handle through `CampStatus_Unk_0d353c`, stores it in record[index]+0x5c,
  and passes that field to `func_020616c0`. Scalar temporaries, a volatile
  temporary, single-word aggregate copies, typed 0x60-byte records, explicit
  byte offsets and register locals were tried. Best objdiff was 76.17%:
  aggregate copies reproduce the stack store, but mwcc retains the index
  across the call and emits an MLA afterward. The original multiplies into
  r4 before the call, saves the base in r5, then adds them afterward.
  No mismatching C body is retained. A human can use `tools/decompme.py`
  for a scratch focused on this allocation/order difference.

## M1-T931

All eight requested functions report 100% objdiff. Existing matching bodies
were retained and documented; three missing bodies were added. No new hard
functions remain for this card. Names stay neutral where instruction evidence
does not establish a higher-level purpose.

- `Unk0c855c_InitCallbacks` (020ca550–020ca588): initializes a nine-word
  descriptor with size 32 and callbacks `func_020ca2e4` and `func_020c9ee0`;
  preserves word 2. Evidence: stores and the two pointer relocations.
- `Unk0c855c_Unk_0ca648` (020ca648–020ca68c): calls `func_0205bb68`
  once for selectors 0/1, twelve times for 2, and never otherwise.
  Evidence: three-way branch and counted loop.
- `Unk0c855c_Unk_0c9890` (020c9890–020c98e8): obtains three values
  from `func_02057fd8` after the reset call, forwarding them and the input
  value to `func_020c92f0` for indices 0..3. The caller owns the work area.
- `Unk0c855c_Unk_0c9c5c` (020c9c5c–020c9cb8): scans four 0x60-byte
  records, dispatches value 2 for state 3 at offset 4, then value 3 for
  a nonnegative selected index. That index must be valid for the array.
- `Unk0c855c_Unk_0c855c` (020c855c–020c85c4): latches nonzero
  `func_020537b8` results for masks 0x40/0x80/0x20/0x10 into words
  0x1a8/0x1ac/0x1b0/0x1b4 of borrowed writable work.
- `func_020c9bd8` (020c9bd8–020c9c58): dispatches value 2 to state-2
  records and retains the last result. For a nonnegative selected index,
  a nonzero result becomes the mode passed directly to `func_020c98ec`;
  otherwise the wrapper dispatches value 1 with mode zero. Evidence:
  r2 is assigned the wrapper result and survives the loop exit. The wrapper
  now exposes its forwarded return value without changing its instructions.
- `func_020c9234` (020c9234–020c92bc): adds signed velocity at 0x19c
  to position at 0x198, clamps at the supplied bounds, and zeroes velocity
  upon reaching a bound. It updates four records and conditionally calls
  `func_020c8a24` when word 0x1a0 is nonzero. Work must cover these fields.
- `func_020ca5a4` (020ca5a4–020ca644): resets the provider then calls
  `Unk05b82c_Unk_05b82c` with ID 195 for selector 0, ID 196 for 1,
  or IDs 197..208 for 2. Other selectors only perform the reset.
  Evidence: immediate ID arguments and explicit branch arms.

## M1-T932

Seven card functions report 100% in `build/report.json` from
`python3 tools/match_gate.py`. The retained callback candidate matches exactly;
the initializer remains original-only after the experiments below. The match
gate checks retained C definitions, so passing it does not establish all eight.
Names remain neutral because the field accesses alone do not establish gameplay
semantics. Evidence addresses refer to the original delinked ARM object.

- `func_020c9cbc` (020c9cbc, 208 bytes): **100%**. Scans four borrowed
  0x60-byte records, dispatches value 2 for state 3, then value 8 for each
  supplied index in 0..3. Emits provider ID 125 if any index was accepted.
  Evidence: state-word loads, index bounds, dispatch calls and immediate 125.
- `func_020c8a24` (020c8a24, 244 bytes): **100%**. Draws signed record
  halfwords 0x36 and 0x38 using `data_0213c514` coordinates and the two
  format relocations. The record word at 0x3c selects the first draw mode
  at threshold 205. Borrows the display, sets its byte 0x40 to 2, and clears
  the work redraw flag after four rows.
- `func_020c9db4` (020c9db4, 252 bytes): **100%**. Selectors 0..3 dispatch
  to four coordinate providers with a by-value halfword pair: x=32+64*index,
  y=`data_0213c50c[3]`. Other selectors return zero. The first parameter
  is unused; provider ownership of the supplied handle is preserved.
- `func_020c8f08` (020c8f08, 296 bytes): **100%**. Releases work handles at
  0x180..0x18c, both pairs in each of four records, the display, and twelve
  resource handles; it clears released slots and `data_02176bbc`. Evidence:
  release-provider relocations and zero stores. The record cursor is a u32
  address rather than a typed pointer: that form makes mwcc keep the borrowed
  base in r5 and the cursor in r4 like the original (See DEC-539).
- `func_020c8b18` (020c8b18, 456 bytes): **100%**. Reads four values from
  battle or area providers, stores provider halfwords at record offset 0x34,
  refreshes the display, and attaches mapped resources to eligible handles.
  Evidence: provider calls, signed slot loads, and resource attachment calls.
  The work area owns its existing display and resource handles.
- `func_020c9030` (020c9030, 516 bytes): **100%**. Advances a selected
  record's tick and signed position, completes timed modes, updates two
  handles, and completes an active effect pair when both provider results are
  zero. Evidence: record field accesses, mode switch and handle-update calls.
  Index must be in 0..3; active modes require a nonzero remaining duration for
  the velocity division. Its definition follows `func_020c8b18` so the report
  resolves the local call direction like the original (See DEC-005).
- `func_020c8ce0` (020c8ce0, 552 bytes): original-only. Instruction analysis
  establishes allocation of the record handle/effect pairs, twelve formatted
  resource paths, and the display. Battle entries use stride 0x2e0, type byte
  1, and resource halfword +0x1d8; area slots use signed bytes at +0x348.
  The best candidate reached **99.60%**; see the hard list.
- `func_020ca2e4` (020ca2e4, 620 bytes): **100%**. Moves the index with
  input masks 0x20/0x10, wrapping through four slots until occupied. Emits
  selection transitions, or confirms/cancels via mask 1/2. For states 1..3,
  confirmation clears a 68-byte request, sets header/state flags, optionally
  copies the selected entity word for state 1, and dispatches request 13.
  Evidence: original input calls, wrap bounds, flag stores and relocations.
  The borrowed selector must contain an occupied slot when movement is enabled.

### Hard list

- `func_020c8ce0`: best candidate **99.60%**, not retained. Reordering the
  battle/area branches reproduced original control flow (83.62% to 99.53%);
  initializing the index before the byte offset reached 99.60%. Remaining
  differences exchange slot register r7 and byte-offset register r9. Tried
  signed/unsigned offsets, derived induction offsets, reusing prior counters,
  scoped/function-level slot declarations, register qualifiers, integer versus
  pointer address forms, and equivalent ID mapping expressions. These did not
  resolve allocation without changing other instructions. A human can use
  `tools/decompme.py` to open a scratch. This function remains in the delink;
  the all-eight acceptance criterion is unmet for this function only.

### Attempt 2 review follow-up

Reconstructed `func_020c8ce0` from the delinked ARM instructions and tested
loop-counter initialization, separate/reused counters and cursors, integer and
byte-pointer cursors, declaration order, initialization order, equivalent
`for`/`do` loops, signed/unsigned offset and slot types, and reuse of the incoming
value as the battle offset. Initializing both loop counters recovered **99.60%**
(99.60145 in the report); the instruction count, calls, branches and first two
loops match, but resource slot r7 and battle offset r9 are still exchanged.
No candidate reached 100%, so no mismatching body is retained, following the
card's hard-function rule. The review's all-eight blocker remains unresolved;
passing the retained-definition match gate still covers only seven card functions.
The teardown decision and its references now use the unique identifier DEC-539.

### Attempt 3 review follow-up

The inherited worktree contained the 99.60% initializer candidate despite the
attempt-2 text saying it had been removed. Rebuilt it and confirmed the same
remaining difference: the resource loop uses r7 for the battle byte offset and
r9 for the resource slot, whereas the original uses r9 and r7 respectively.
The instruction count, provider calls, and loop control otherwise agree.

Additional experiments covered declaration permutations; aggregate and array
cursor storage; integer and pointer cursors; signed and unsigned slot/offset
representations with explicit signed absence checks; separate and reused loop
counters; loop/update ordering; switch and goto branch layouts; inline resource
and ID-mapping helpers; packed-ID temporaries; and equivalent address expressions.
None reached 100%; the best remains 99.60145%. The resource-loader declaration
was also checked against its existing typed provider header: passing the incoming
mode explicitly to both loads preserves the same best score.

Following the card's hard-function rule, the mismatching C body and its unused
provider declarations were removed. The seven retained card definitions remain
exact matches; `func_020c8ce0` remains on the hard list above and in the delinked
original. The review blocker and all-eight acceptance criterion are unresolved.

### Attempt 4 review follow-up

Rechecked the 99.60145% body and searched for the two-register permutation.
Tested every MWCC option exposed in the binary (`opt_lifetimes`,
`opt_strength_reduction`, `opt_common_subs`, `opt_propagation`,
`optimization_level`, counter-loop, induction and scheduling switches), alone
and in combinations, plus MWCC 2.0 base through sp2p4 and the `-O`/`p` flag
variants. Also tested scoped pragmas, identity inlining, scalar/aggregate
aliases, all local declaration permutations and four declaration scopes,
signed/unsigned/pointer cursor types, separate branch-local temporaries, both
branch orders, all loop forms, duplicated tails, and a struct-indexed battle
array. None produced 100%.

The closest new configuration scopes `opt_lifetimes off` to the function, uses
separate `k`/`m` counters for the first handle loop and `i`/`j` for the second,
and a fresh `n` for the resource loop. It reproduces every target instruction
and register except the same exchange of the byte offset (`r9` in the original)
and the resource slot (`r7` in the original); with default lifetimes the same
source instead matches the first two loops. That configuration is the best
starting point for a `tools/decompme.py` scratch; no mismatching body is kept.
The hard-list entry and the missing eighth 100% match remain.

### Resource loop comparison for the hard list

The inherited initializer compiled at 99.60145% with the default compiler flags.
The ten differing instructions use the following registers in the original.

| Addresses | Operand |
| --- | --- |
| 020c8e04, 020c8e20, 020c8e24, 020c8eb4 | r9 for the battle byte offset |
| 020c8e50, 020c8e58, 020c8e70, 020c8e74, 020c8e7c, 020c8ea4 | r7 for the resource slot |

The candidate assigns r7 to the offset and r9 to the slot. Reusing counters
across loops, deriving the offset from the index, splitting the signed area
slot from the destination index, and changing the packed battle word loads
and resource address expressions all left these differences or introduced
others. The default settings reproduce the closest result with both handle
loops sharing initialized integer counters, then resetting the outer counter
before zeroing the byte offset. The unmatched definition was removed.

### Attempt 5 review follow-up

Started from the inherited 99.60% body and scripted more variants. None changed
the r7/r9 exchange, and several made other registers worse:
- reusing `j` as the slot; using `value` as the offset (this moves `work` to r5
  across the whole function); a separate `k` offset in every init order
- `for`/`do`/`while` loops with `continue` or `goto`; an `i * 0x2e0` index; a
  `u32 (*)[0xb8]` row cast; a word-index pointer
- explicit, inline and `u16`-local forms of the slot mapping; a bitfield
  `{id:16, type:8}` view of the battle word; a copied `u32` entry word
- an inline load helper that takes the slot and resource (the tails are not
  merged, so it grows to 584 to 588 bytes)
- indexing `work->records[i]` directly, or setting `record` per iteration in
  the first two loops (this also breaks loop 2 allocation)
- every declaration order and initializer combination of separate
  `slot`/`offset` locals

The permuter could not run in this sandbox. The function stays on the hard list
and in the delink. The eighth 100% match is still missing.

### M1-T1145 follow-up

Not matched; no body is retained. Several thousand generated source variants
(standalone compile with the `tools/hand/hl.py` flags, compared word by word
with the ROM) all stopped at the same 10 differing words as earlier attempts:
the original keeps the resource slot in `r7` and the battle byte offset in `r9`,
the candidate swaps them.

One shape that reaches those 10 words, for a future scratch:

- `static inline` helper for the handle loop (`Rec *record = work->records;
  int j = 0, i = 0;`), taking `work, arg`;
- a second such helper for the effect loop, taking `work`;
- in the main body, the resource loop with an explicit offset:
  `for (i = 0, off = 0; i < 12; i++, off += 0x2e0)`, with `int off = 0;` or
  `int off;`;
- `func_0205c2c4` takes only the path (`r1` is not reloaded before the call).

Also tried without getting past it: other helper groupings and parameter orders,
a helper for one iteration of each loop, sharing `i`/`j`/`mode` as the slot or
offset, `register` and integer types, struct and bitfield views of the battle
entry, and `records[i]` indexing. The permuter needed a command approval this
session did not have; it is the next thing to try.

## M1-T933

Three of four card functions report 100% objdiff; `func_020c92f0` stays in the
delinked original (hard list below). Names stay neutral.

- `func_020c98ec` (020c98ec, 676 bytes): **100%**. Starts a transition on one
  0x60-byte record for commands 0..9 (velocity, duration, mode, state) and
  returns a 10-tick delay for command 2 when the battle value changed. The
  two-step `delta = position; delta = 0x38000 - delta;` is needed for register
  choice around the /50 and /25 divisions.
- `func_020c9ee0` (020c9ee0, 1028 bytes): **100%**. Callback installed by
  `Unk0c855c_InitCallbacks`. Receives a kind word plus the 68-byte flagged-word
  descriptor that `func_020ca2e4` sends; kinds 0/3 apply a reply or rebuild the
  four selectable slots, kind 1 posts the current selection.
- `func_020c85c8` (020c85c8, 1116 bytes): **100%**. Refreshes one record from
  the battle entity, the hero block or the ally area record, and starts
  transition 2, 0 or 9 when the occupant changes.

### Hard list

- `func_020c92f0` (020c92f0, 1440 bytes): draws one record (panel, two gauges
  scaled by the words at 0x3c/0x40 >> 10, status colour chosen from 0x44 and
  0x3a, icon, name, effect sprites). Best candidate: same size, only registers
  in the final two-iteration effect loop differ (14 instructions): the original
  loads the sixth argument into r4 ahead of the other loop values, the
  candidate into r9. Not retained. Recipe to rebuild it for a `tools/decompme.py`
  scratch or the permuter:
  - `(u32 work, u32 depth, int index, u32 a, u8 b, u8 c)`; x/y are s32 locals
    passed by address to `func_02061698`, `CampStatus_Unk_0d35c0` (returns
    int here) and `func_020614b0`.
  - fetch the record through a `static inline` `&work->records[index]` accessor
    (a direct initializer swaps the record and index registers).
  - write the repeated priorities as `(int)depth + 1`, `(int)depth + 2` and
    `(long)depth + 2` at alternate sites, otherwise mwcc shares the additions.
  - index `data_0213c514[index][0/1]` separately for each of the four box
    words (top = [1], bottom = [1] + 14, left = [0], right = [0] + 12).
  - tried on the loop: counter and colour types, declaration orders, inline
    helpers, alternative priority expressions, K&R and struct parameters.
  The permuter needed a command approval this session did not have.
