# Decision log

One numbered entry per non-obvious choice. Cite from code as `See DEC-00N`.

## DEC-000 — Title
**Date:** · **Status:** Active
**Context.** **Decision.** **Why.** (include the rejected alternative) **Cost accepted.**
**What would make us revisit.**

## DEC-001 — Preserve the record setter's observed word argument
**Date:** 2026-10-21 · **Status:** Active
**Context.** `Unk0bb2b0_Unk_0bb450` passes an untruncated 32-bit sum in r1 to
`Unk02e000_SetRecordUnk1c`. The setter's separate source declares a u16 value,
and its implementation stores that value with a halfword store.
**Decision.** Declare the caller boundary with a u32 value, matching the original
register argument. A u16 caller declaration would add truncation instructions
absent from the original. See `docs/functions/game-unit-020bb2b0.md`.
**Cost accepted.** The local declaration describes the observed machine ABI,
rather than sharing the callee translation unit's narrower C parameter type.
**What would make us revisit.** Evidence of a shared original prototype or a
project-wide convention for reconciling these historical call boundaries.

## DEC-002 — Address the work-area flag array as u32 arithmetic
**Date:** 2026-10-22 · **Status:** Active
**Context.** `func_020c1968` adds an index to the work-area pointer and reads the signed
byte at `+0x348 + index`. Expressing this as `work[idx + 0x348]` makes mwcc use a
register-offset `ldrsb`, while the original adds the index to the base first and then
reads at a small constant offset.
**Decision.** Add the raw addresses (`(u32)GetWorkArea() + (u32)idx + 0x300`) and read
`flags[0x48]`, which reproduces the original `add r0, r4, r0; add #0x300; ldrsb #0x48`.
**Cost accepted.** The expression is less idiomatic than array indexing and needs the
accompanying comment.
**What would make us revisit.** A compiler flag or typed work-area struct that produces
the same addressing without the explicit casts.
## DEC-002 — Preserve argument-free lookup calls
**Date:** 2026-10-22 · **Status:** Active
**Context.** `Unk09a268_Unk_09c498` calls `Unk09a268_Unk_09c484` without
initializing its index register and discards the returned address. Its preceding
`func_0209bb68` call likewise supplies no encoded-cell argument and discards
the kind result.
**Decision.** Keep both lookups' full parameter prototypes, and explicitly cast
their function pointers to no-argument signatures at these exceptional call sites.
Supplying an invented index would change the original instructions.
**Cost accepted.** This compiler-specific call boundary describes the observed ARM
ABI rather than a portable C call; objdiff verifies its instructions at 100%.
**What would make us revisit.** Evidence of an original shared declaration that
explains the incompatible call signatures.

## DEC-003 — Mark the work-area kind field volatile
**Date:** 2026-10-22 · **Status:** Active
**Context.** `func_0209c854` switches on the shared work area's +0x358 kind word
and then passes the same field to `func_02034b7c`. The original reloads the field
for the call; a plain typed read is coalesced by mwccarm and produces one less
instruction.
**Decision.** Declare the +0x358 field `volatile` in the partial work-area layout
so both reads are emitted, matching the original instruction stream.
**Cost accepted.** The qualifier describes the observed reload requirement; the
field is engine-shared, so callers must not assume it is stable across calls.
**What would make us revisit.** Evidence that the original field is not shared, or
a non-volatile formulation that reproduces the same two loads.

## DEC-004 — Model the +0x30 draw resources as 96-byte entries
**Date:** 2026-10-22 · **Status:** Active
**Context.** `src/game/unit_020b28e4.c` accesses the block from +0x30 to +0xc2f
through the offsets +0x30, +0xf0, +0x150, +0x1b0, +0x210, +0x270, +0x2d0,
+0x330, +0x390, +0x7b0 and +0xbd0, and the dispatch routine indexes digit
entries with `(page + 22) * 96`. Every offset is 0x30 modulo 0x60 and the span
is exactly 32 entries, so the block is one array of 96-byte draw resources.
**Decision.** Replace the separate byte arrays with
`Unk0b28e4Entry96 unk_0030[32]` and index it by the observed entry number.
Offsets and generated code are unchanged for the already-matched functions;
only the field names changed. Cited from the layout comment in
`src/game/unit_020b28e4.c`.
**Cost accepted.** Most of the entry's internal layout stays opaque. The
initialization loop reveals three fields at entry +0x5a..+0x5d, which are
modelled in `Unk0b28e4Entry96`. That loop addresses them as
`work + i*96 + 0x8a` (a 0x30-byte header precedes the entry array), and the
cleaner `&work->unk_0030[i] + 0x5a` form changes mwcc's register allocation;
the `Unk0b28e4EntryFlags` overlay therefore documents that anchor explicitly as
a matching constraint.
**What would make us revisit.** A string, caller or data table that identifies
an individual field inside an entry, or a codegen change that lets the loop use
the entry pointer directly.

## DEC-005 — Define same-unit callees before their callers
**Date:** 2026-10-22 · **Status:** Active
**Context.** objdiff's report (`fuzzy_match_percent`, used by `match_gate`)
scores a caller below 100% when it is laid out before a same-unit callee that
this change newly defines, even though `objdiff-cli diff` and a word-by-word
comparison show identical instructions. `func_020b32bc` was 99.94% while it
preceded `func_020b4674` and `func_020b5070` in the object, and 100% after it
was moved after them.
**Decision.** Order definitions so that every same-unit callee precedes its
callers, even when the callee's ROM address is higher. The check uses the
report, not the per-symbol diff.
**Cost accepted.** Source order no longer follows ROM address order at the tail
of this TU; the section order is not part of any gate.
**What would make us revisit.** An objdiff release whose report resolves the
relocations without the ordering constraint.


## DEC-006 — Preserve the visible-count reload order in 020e40a4
**Date:** 2026-10-22 · **Status:** Active
**Context.** The original reloads work +0x6c after the handle callbacks and
before advancing the local slot cursor. Ordinary C reads compile with the
cursor increment scheduled before the reload, leaving two instructions different.
**Decision.** Use a volatile-qualified read of this single typed field at that
point. The loop still uses the callback-updated count; no whole-object volatile
qualification or guessed hardware ownership is implied.
**Cost accepted.** A local code-generation constraint is explicit in the source.
**What would make us revisit.** Compiler or original-type evidence that reproduces
this ordering with an ordinary field read.

## DEC-007 — Preserve the two submission views of work +0xb4

`func_020e2930` passes the word at work `+0xb4` unchanged to both
`func_0205de40` (an integer argument) and `func_0205e048` (a float argument).
Model that field as a union of `u32 bits` and `float scale` so both calls
preserve the original bits without numeric conversion. The initializer clears
its integer view. The instruction evidence establishes the representation;
it does not establish the field's game-level meaning.

## DEC-008 — Preserve direction reads and dispatcher relocations in 020f6250

The original 020f6998 reads the global direction at +358 for its switch and
reloads it for 02034b7c. A volatile-qualified field preserves those two accesses;
this records observed access behavior without asserting hardware ownership.
Ordinary reads cache the direction and change both register allocation and size.
The 020f6ef8 dispatcher follows its C callees because placing it before them
produced a 99.75% objdiff relocation discrepancy despite the standalone byte
comparison passing. With this ordering all seven implemented functions match.
Revisit these constraints if compiler or original-type evidence supplies a
matching ordinary declaration or objdiff resolves forward local calls identically.
## DEC-008 — Preserve work-relative entry flag views in 020fbed4

The initializer and wrapping draw callback address entry flags as
`work + index * 96 + 0x6d`, while entry submissions use a base at work +0x10.
Keep a shifted private work view for the flag accesses and the separately based
entry addresses for submissions. These are views into the same allocated work
block, not separately allocated work objects. Collapsing both expressions into
ordinary entry-array indexing changes multiplication and register allocation;
the separate views reproduce the original instructions at 100% objdiff.
## DEC-008 — Variadic argument cursors in game/unit_020a9a90

The original formatting wrappers align the address of the last named argument
to four bytes and advance one word to obtain the variadic cursor. Express that
32-bit ARM ABI operation directly in C, passing the borrowed cursor to
`func_02013b94`. The compiler distribution has no standard headers in this
project; `__builtin_next_arg` compiled as an external call rather than an
intrinsic. The explicit cursor expression matches all four wrappers exactly.
This is target-specific and should be revisited if standard library headers
become available or the target ABI changes.
## DEC-008 — Preserve the final comparison in 020f4928

The original callback calls two accessors, loads work +8, compares it to 1,
and returns unconditionally. Express the comparison as an early return in C:
MWCC retains the original comparison even though both paths return. Removing
it loses instruction equivalence. No game meaning is inferred from this test.
## DEC-008 — Preserve the selection scan's shared indexed exit

The three functions in `game/unit_020b0e08` branch from a successful inclusive
weight comparison to the same indexed load used after an exhausted scan sets
the index to `count - 1`. Use a local `selected` label to share that return.
A separate return inside the loop duplicates the epilogue; a post-loop bounds
check emits an extra comparison. Preserve the original inclusive comparison
and last-candidate fallback. Revisit if compiler/type evidence reproduces the
same control flow without a label.
## DEC-008 — Preserve VER record-count observations

`func_0206f778` reloads the file header's record count at loop tests and again
when preparing the subsequent copies or installation calls. Ordinary C lets
mwcc retain the final loop-test value and removes two original loads. Qualify
only the typed count field as volatile to preserve these observations and their
instruction order. This is a matching constraint, not evidence of hardware or
concurrent ownership. Revisit if original type or compiler evidence reproduces
the reloads without the qualifier.
## DEC-008 — Model 0206dafc interior symbols as one record array

`func_0206dafc` clears 328 bytes at `data_0216bac8 + index * 328` and
initializes bytes within that same record. The delinker labels those bytes
with individual data symbols. Represent them as fields in one typed record
rather than independent strided arrays: the latter imply unrelated objects
and produce different register allocation. The unified layout matches all
instructions, and objdiff resolves its interior relocations at 100%. Padding
records only observed offsets; the table capacity and field meanings remain
unknown. Revisit if further data-layout evidence changes the record boundary.
## DEC-008 — Preserve the aligned name buffer in 0203812c

The original clears its 16-byte temporary name with four word stores before
copying sixteen signed bytes. A union of four words and sixteen bytes expresses
that alignment and byte access in C; a plain byte array compiles to a byte-clear
loop. Keep dictionary entries 5–7 as separate assignments followed by record
initialization, matching the original unrolled tail and field-read expression.
## DEC-008 — Preserve stack count reloads and size-table ordering in 0205b540

The original push reloads the count between the two size-table writes and on
each diagnostic scan iteration. The pop reads the second size only after
restoring the first cursor. Qualify the count and size-table accesses as
volatile to preserve those observed accesses and ordering. This is a matching
constraint, not evidence of hardware ownership or synchronization. Ordinary
accesses let mwcc cache the count and hoist the second size load; revisit if
original declaration evidence permits reproducing the accesses otherwise.

## DEC-009 — Anchor 020fd7d8's sine table through the preceding function symbol

The sin/cos table read by `func_020fd7d8` lives at `0x0212629c`, immediately
after `func_021261d8` (whose recorded size is `0xc4`), but `config/arm9` has no
data symbol there. A constant-pointer spelling matches every instruction except
that it emits `ldrsh` with the index as base; an extern array gives the correct
base/offset order but adds a relocation. Express the table as
`(s16 *)((u8 *)func_021261d8 + 0xc4)`: the literal is a relocation resolved to
the target address and objdiff reports 100%. This is a matching anchor, not a
claim that the table is owned by that function. Add a real data symbol and
replace the anchor when the symbol map permits it.
## DEC-009 — Preserve integer address calculation in 02058824

The teardown wrapper computes a 48-byte record offset, then reloads the global
base after its first call. Using typed array indexing for both calls lets mwcc
retain the whole record address and removes two original instructions. Compute
the first address as a 32-bit integer plus the byte offset, then use the typed
record view for the second call. This preserves the original instructions on
the DS's 32-bit address space without changing record layout or call semantics.
Revisit if original SDK declarations explain this distinction.
## DEC-009 — Keep the SDK build record in the startup text section

`BuildInfo` at 0x02000ba0 is data inside the original executable section, not a
function. Define this translation unit's `rodata` section as executable `.text`
with mwcc's `define_section` pragma so its typed constant record stays in the
original section. The ARM `arm section` pragma does not change mwcc's output.
This setting is local to the source file; the public header has no section
side effects. The first four pointers retain the original relocations; the
unrelocated static BSS end remains the literal linker boundary 0x02176ea0.
## DEC-009 — Preserve signed text byte access in 020a9a90

The two glyph loops test signed bytes and separately reload the byte passed to
020a9ac8. Use a signed cursor for termination and space tests, and an unsigned
byte read explicitly converted to s8 for the mapping argument. These equivalent
C byte views reproduce the original loads with mwcc without introducing volatile
semantics. The glyph mapper accepts a signed byte; the resource indices and
coordinates remain signed integers as evidenced by the original arithmetic.

## DEC-010 — Preserve the context reload in 020bc614

The original reloads data_02176ba8 on every slot iteration. An ordinary read
lets mwcc hoist that load, changing the instructions and register allocation.
Use a volatile view for this loop's context pointer read to preserve the observed
accesses. This matching constraint does not establish synchronization or hardware
ownership; the table and object words remain ordinary memory accesses.

## DEC-011 — Preserve local call direction in 020bc1a8

Place 020bc770 before 020bcbc4 and 020bc2fc before 020bc814. With this
compiler, forward and backward local call relocations have different encoded
branch addends; the report's fuzzy comparison distinguishes them even when the
interactive diff resolves both to the same symbol. Callee placement reproduces
the original call direction without changing behavior or tool configuration.


## DEC-012 — Preserve address-based optional-word copies in 020ff140

The original initializer stores constants in two stack words as well as copying
those words into the outgoing presence-tagged message. An inline helper taking
a typed pointer eliminates the separate stores with mwccarm 2.0/sp1p5. Pass the
borrowed source as a 32-bit DS address and dereference it as s32 inside the helper;
this retains the observed copies without volatile access or extra side effects.
The caller owns both source words until the inline copy finishes. The helper is
private to this TU; its index must be in 0..15.
## DEC-012 — Preserve the palette transfer singleton reload

The original 0206f508 reloads buffer state from data_02170ccc +4 after scanning
its dirty bits. An ordinary C read lets mwcc retain the state across the scan,
changing both register allocation and the transfer setup. Use a volatile word
view for this single reload to reproduce the observed access. This matching
constraint does not imply concurrent mutation or hardware ownership. Slot
contents and the scan itself remain ordinary memory accesses.


## DEC-013 — Preserve one-word request records in 020f7188

The four request builders store selected values both in source stack slots and
in outgoing request words. Model each outgoing word as a one-word record and
copy a local record into it. With mwccarm 2.0/sp1p5 this reproduces those stores
without volatile accesses, padding stores or compiler directives. Ordinary scalar
assignments remove the source copies. The two flag bytes and sixteen records
are cleared separately, leaving the two alignment bytes unspecified as in ARM.
These private views describe only the observed request layout, not gameplay meaning.


## DEC-014 — Preserve bounded scan entry checks in 020986ac

The three scans at 02098740, 02098860 and 020988bc compare the initial id
111 to 210 before entering the loop. mwccarm 2.0/sp1p5 normally propagates
that constant and removes the entry comparison and branch. Scope
`opt_propagation off` to these three functions to preserve the observed
control flow without changing their ordinary C behavior. Declaring the result
before the id also reproduces the original register allocation. All three
functions then match at 100%; the pragma is popped before any later code.


## DEC-015 — Preserve StaffRoll image lookup scheduling

In func_02117f94, retain a borrowed pointer to the selected ten-word table row
and add its selected value twice before adding the image record's resource
index. With mwccarm 2.0/sp1p5, spelling this as multiplication by two schedules
the two table lookups differently and changes register allocation. Repeated
addition reproduces the original shifted add and all preceding instructions
without volatile accesses or compiler directives. Table values must keep the
signed index arithmetic in range, and both table indices must be valid.


## DEC-016 — Preserve 02098b9c register allocation

The record/permission dispatcher at 02098b9c assigns its state and coordinate
arguments to r6/r5/r4, with kind and enabled in r7/r8. mwccarm 2.0/sp1p5 lifetime
optimization instead assigns kind/enabled to r4/r5 and shifts the arguments to
r8/r7/r6. Scope `opt_lifetimes off` to this function to retain the original
allocation without volatile accesses or changes to C behavior. Typed borrowed
bitfield views preserve the observed shift pairs for packed permission fields.
All 1104 bytes then match; the pragma is popped immediately after the function.


## DEC-017 — Preserve 0203a0a0 and 0203a1dc propagation boundaries

Scope `opt_propagation off` separately to these two functions and restore
compiler settings immediately afterward. For the saved-value duplicate,
explicit slot/value temporaries retain the original word-copy registers.
For callback dispatch, local typed pointers retain the numeric table-base
literal loads instead of folding the addresses into immediate additions.
Initialize the count view after early callback returns, matching its original
lifetime. Its eight-byte stride exposes the consumed-count word at record +4.
These settings preserve ordinary C behavior without volatile accesses,
assembly, or changes to the human-owned relocation configuration.

## DEC-018 — Type the 0209d42c singleton storage

Declare `data_02176278` as a private struct with 64 observed 32-byte name slots,
count, cursor, and phase words. Retain a byte view for the earlier matched
functions. Direct typed member updates in 0209d44c and 0209d500 preserve the
original load/store ordering and register allocation; casting the byte array
at each update produced different instructions. This changes no ownership or
storage allocation: the singleton remains externally defined. All earlier
functions and the eight M1-T708 additions remain at 100% objdiff.
## DEC-018 — Preserve 02039bb4 stack-handler code generation

For the record initializer, disable strength reduction and common-subexpression
elimination locally: the original indexes both stack arrays independently and
recomputes the selected record address after the name copy. Explicit do/while
loops retain the original first-iteration control flow. For the directory scan,
disable lifetime optimization and reuse the directory count as the record index;
declaration order retains the original registers across string comparisons.
For tagged negation, disable lifetime optimization and common-subexpression
elimination so the float store recomputes its stack address after subtraction.
For binary operations, disable propagation to retain separate global result
stores and reloads. Explicit branches assign boolean results; logical float
operands compare against double zero as established by the conversion calls.
Each setting is restored immediately after its function. These choices preserve
ordinary memory semantics without volatile accesses or assembly.

## DEC-019 — Preserve 0211d884 conditional assignment ordering

Disable conditional rebuilding only for `func_0211d884`, restoring it immediately
afterward. With the default setting, mwcc converts the group-0/group-1 selection
into a boolean and emits the two conditional moves in reverse order. Disabling
this transformation preserves the original `movne 0; moveq 1` sequence while
retaining readable C and ordinary memory semantics. The input handler follows
its local callees in source, as in the delink; this also preserves its 100% score
in the project report. No assembly or volatile accesses are required.

## DEC-020 — Preserve the 0211727c word argument to the byte setter

The call at 0x02117288 forwards the complete result of 0x021171c8 in r0 to
0x0202f20c, without a byte mask, and returns the complete saved result afterward.
Declare the provider argument as a word in this TU to describe that observed ABI.
The provider's byte store at work +0x361 consumes only the low byte (see
`src/game/unit_0202f078.c`); its implementation's byte parameter would cause mwcc
to insert an extra caller-side mask here. No value range for the mapping inputs
is assumed, and no full-result truncation is introduced.

## DEC-021 — Preserve descriptor indexing and local zero-store order

**Date:** 2026-10-26 · **Status:** Active
**Context.** `func_020cc3c0` and `func_020cc5d8` access the 68-byte descriptor
at work +0xdc. Caching an `Unk0cb32cParams *` local makes mwcc keep the
address in a register, changing the original `adds r1,r4,#0xdc` null check and
the `work + i` / `work + i*4` scaled loop stores. In `func_020cccc4`, a scalar
`index = 0` lets mwcc schedule the work-state load before the zero store, while
the original stores zero through a materialized `&index` first.
**Decision.** Access the work descriptor through the typed
`Unk0cb32cWorkParams` view, and declare the event index as a one-element
`u32 index[1] = {0}` in the case block. Both are local code-generation
constraints; the fields remain ordinary borrowed memory.
**Cost accepted.** The source spells two MWCC-specific matching shapes instead
of the cleanest scalar form.
**What would make us revisit.** Compiler or original-type evidence that
reproduces the same accesses with ordinary scalar locals.
## DEC-021 — Preserve the 020a65c4 radius-scan register split

Scope `opt_strength_reduction off` to `func_020a65c4` and restore the setting
immediately afterward. With the default setting, mwccarm 2.0/sp1p5 gives the
outer row counter r7 and the `y - row` absolute-value temporary r6; the original
uses the opposite split and conditional-move schedule. Disabling strength
reduction for this function preserves the original r6/r7 assignment and the
`movge`/`movlt` order while leaving the C semantics ordinary. No assembly,
volatile accesses or byte blobs are involved.

## DEC-022 — Preserve the 02044b84 rank table and 02045138 loop form

The delinked 02044b84 object embeds 0x0212cc24 as a plain literal-pool word
with no relocation; no symbol exists for that byte table in the human-owned
symbol map. Reference the table by its observed address and scope
`opt_propagation off` to the function so mwccarm 2.0/sp1p5 emits the literal
load instead of folding the address into immediate additions. The same scoped
setting on 02045138 keeps mwcc from constant-folding `sizeof(order)-1` and the
descending pointer into an immediate stack offset; explicit do/while loops
retain the original store-before-test shape and avoid loop rotation. Both
pragmas are restored immediately after their functions. No assembly, volatile
accesses, relocation changes or byte blobs are involved.

## DEC-022 — Keep the 020cbce4 index reset in the provider argument

The state-3 path clears work +0xd4 and submits a halfword-aligned 114-byte list
by value to 020deaa0. Express the clear as the final index argument assignment.
With a separate preceding statement, mwcc schedules the work store before the
outgoing stack-address calculation; the original calculates that address first.
The argument assignment preserves both the reset-before-call contract and the
original instruction order. The list copy reads +0x20..+0x91, disjoint from the
reset word, so argument evaluation order does not change the submitted data.

## DEC-539 — Use an address-typed record cursor in 020c8f08

The teardown walks four 0x60-byte records while keeping the borrowed work base
live for the display and resource loops. With a typed `UnkRecord *` or a
`u8 *` cursor, mwccarm 2.0/sp1p5 keeps the base in r4, puts the cursor in r8,
and pushes the literal zero registers down to r5/r6; the original keeps the
base in r5 and the cursor in r4. Declaring the cursor as a `u32` address and
casting it at each record access reproduces the original allocation exactly
(100% report match). The address is only used for the four-record walk and
never escapes, so the borrowed-object contract is unchanged.
## DEC-023 — Preserve the 02079044 pairwise id load

The two loading ids read at 0x0212e3c0 + 8/+12 are the low and high halves of
one aligned 64-bit word. Expressing the copy as a `u64` view would normally fold
the +8 offset into a fresh base and allocate the base to r0. Reading
`((u64 *)0x0212e3c0)[1]` keeps the literal at 0212e3c0 with offsets +8/+12, and
assigning the high half first makes mwccarm 2.0/sp1p5 emit `ldr r0,[r1,#8]`,
`ldr r1,[r1,#12]`, matching the original r0/r1 pair and r1 base. The stores and
all later loading-phase instructions are unchanged. The two words are ordinary
u32 ids; no alignment, volatile access or byte blob is introduced.
## DEC-023 — Keep one live range for the 020ecf20 selection index

The mode dispatcher derives a selection index before its switch, and the
original keeps that index in callee-saved `r4` as a single live range. Under
default lifetime splitting, mwccarm 2.0/sp1p5 instead places the post-call zero
initialization in caller-saved `ip`, shifting the parameters to `r5`/`r4` and
changing the instruction schedule. Scope `opt_lifetimes off` to this function
and restore the setting immediately afterward. The pragma changes no C
semantics: the index still defaults to zero, mode 0 overwrites it on both area
paths, and mode 1 only relies on the default when the area exceeds eight.


## DEC-024 — Preserve byte-copy pointer order in 02115498

The original copies two byte-aligned sixteen-byte ID blocks with paired-byte
loops. A byte-array aggregate assignment produces those loops, but default
mwccarm propagation computes the source pointer first and swaps its register
with the destination pointer. Explicit destination/source locals with
`opt_propagation off` reproduce the original destination-first allocation.
Scope this setting to `func_02115498` and restore it immediately afterward.
The C still performs ordinary aggregate copies without assembly or code blobs.


## DEC-026 — Preserve CaveArea render callback expression boundaries

Scope `opt_propagation off` and `opt_common_subs off` to `func_020ec704`,
restoring both immediately afterward. Propagation otherwise hoists the layer
constant across the layout branches; common-subexpression optimization folds
the three byte-state equalities into a range check. The original uses three
conditional compares and separate branch argument setup. Array views preserve
base-plus-index loads, and declaring the pair index before the area index
reproduces the original r4/r5 allocation. These settings leave the draw behavior
unchanged; the individual 1156-byte function verifies at 100% in objdiff.

## DEC-027 — Keep CaveArea background paths duplicated

`func_020ecc24` submits the same two background strips and three frames in
both arms of the `FIELD(u8,p,0xa8)` test, followed by `func_020ed800` or
`func_020ed8f4`. Hoisting the shared sequence above the test is the natural C
form, but the compiler then emits one common path and the branch layout no
longer matches the original; objdiff drops the function from 100% to about
55%. The two paths therefore stay written out in full so each arm reproduces
the original instruction sequence. The duplication is deliberate and must not
be collapsed without rechecking objdiff.

## DEC-025 — Preserve 02113294 branch, list-loop and sentinel behavior

`func_02113974` uses a switch for the word +32 assignment and scopes
`opt_propagation off` to retain the original branch-and-merged-store shape.
`func_021151fc` scopes the same setting to retain the original group/index
register allocation; explicit do loops avoid redundant initial bounds checks.
`func_02115500` scopes `opt_strength_reduction off` to retain the original
halfword-index sum rather than independently incremented byte pointers.
All settings are restored immediately after the relevant function.

The original 02115500 reserves 76 stack bytes (including the outgoing argument),
zeroes 72 bytes at stack +4, and writes sentinel 0x8001 at stack +36, +70 and
+104. The final write exceeds that buffer and the local stack reservation.
The matching implementation retains this original defect as `ids[50]` in a
36-halfword array; extending the array would change the stack frame and fail
instruction matching. This is a reconstruction of observed behavior, not a safe
buffer contract for new callers. The TU continues linking from the delinked
original until a human marks it complete.

## DEC-026 — Keep the 02113bc4 zero stores at their original biased addresses

The original of `func_02113bc4` zeroes `work+214+2*limit` and
`work+214+2*end`, which are the ID slots at index `limit-1` and `end-1`, not
`ids[limit]`/`ids[end]` in the plain `work+216` view. Casting `work-2` before
indexing emits the original `strh ..., [r1, #214]` addressing without a
separate subtraction. The inline comments at each store record that intent so a
future change to the `Unk113294Ids` layout cannot silently move the writes.
Scope `opt_propagation off` separately to `func_02113bc4` and
`func_021153a4` and restore it after each; the split scopes still match.

## DEC-027 — Preserve indexed provider selection in 0211527c

Scope `opt_strength_reduction off` to `func_0211527c` and restore it immediately
afterward. With the default setting, mwccarm keeps a separate provider byte offset
on the stack and increments it each group; the original instead computes
`work + group*4` and loads at +160. Explicit row pointer and base-index locals
preserve the eleven-entry row stride without changing the grid contents.

## DEC-028 — Preserve the absolute CRI argument address in 0208aa8c

The delinked `func_0208aa8c` loads its second argument through the literal
`0x0212ed94` at 0208aaa8. That literal has no relocation and no configured
symbol, unlike the neighboring state and callee literals. Retain a typed
absolute data read rather than invent an unresolved external symbol. The
address is data consumed by the wrapper, not encoded instructions.

## DEC-541 — Keep MSL qsort delinked pending symbol-boundary correction

Seven of the eight M2-T1055 targets have 100% matching C definitions.
Only `func_02013c68` remains omitted: its reconstructed heapsort includes the
frame restore at `func_02013dc4`, which the current symbol configuration splits
into a separate eight-byte function. The reconstruction is byte-identical to
the 348-byte qsort body and adds only that default epilogue, so objdiff scores
85 of 87 instructions (97.70115%): objdiff subtracts insertions from the
matched count, and only an 87-instruction function reaches 100%.

The extra block cannot be removed from C with the pinned toolchain. MWCC
2.0/sp1p5 appends a default epilogue to every framed function whose control
flow ends in a loop, even when all returns already use conditional pops; every
`opt_*` pragma (none yields 348 bytes), all 26 bundled mwccarm versions
(none yields 348 bytes) and `__declspec(noreturn)` were tried. No B/BL in
`extract/arm9/arm9.bin` targets 0x02013dc4, so the block is unreachable and
belongs to qsort.

A human must review the boundary in `config/arm9/symbols.txt`, merge the
348-byte qsort body and its eight-byte restore into one 356-byte function if
confirmed, regenerate the delink, and then revalidate the C reconstruction.
The worker cannot edit this protected configuration. The reconstruction is
not retained as a C definition; its hard-list entry records the prerequisite
and the verified source.

The implemented integer parsers also borrow classification and uppercase
tables at 0x0212b01c and 0x0212af9c. Their external declarations reproduce the
original literal loads, but those addresses currently lack linker symbols.
A human must define the existing table symbols before linking this TU from C.
The matching object alone does not prove that the TU can replace the delink.
Keep the unit incomplete until the boundary, symbols, all eight matches and
checksum have been validated together.

## DEC-029 — Keep the 02061798 registry loop indexed

Scope `opt_strength_reduction off` and `opt_rotateloops off` to
`func_02061798` and restore both afterward. The original walks the four-entry
font registry with `mla r1, ip, r0, r2` and 56 in r0, branches forward to the
`cmp ip,#4` test, and returns with `bcc` (unsigned). At the project's default
`-O4,p`, mwccarm rewrites the same C into a pointer-increment loop without the
`mla`; reducing the two loop transforms reproduces the target's indexed
unsigned loop exactly. The neighbouring matched functions in the same TU are
outside the pragma scope and keep their original code.


## DEC-030 — Preserve the optional font table reload

`func_02061980` reads the optional +0x30 pointer to check for null, then
reads the count at +0x34 and reloads the pointer for indexing. A local volatile
view preserves these observed reads without changing the registry layout or
qualifying every registry access. The ordinary view reuses the first pointer
and produces 52 bytes instead of the original 56.

## DEC-031 — Preserve the font registry lookup address expressions

`func_020618cc` searches by a byte-stride record address, then returns the
matching array element. Keeping those equivalent expressions separate makes
mwccarm allocate the registry base to ip and the current record to r3, as in
the original. Using a single array expression swaps those registers. As with
DEC-029, scope strength reduction and loop rotation off to retain the indexed
`mla` loop and forward condition branch; restore options afterward. The stride
uses `sizeof(Unk061798Font)` so it follows the documented 56-byte layout.

## DEC-541 — Preserve the MSL subtraction relocation name

The current symbol map calls the ARM binary64 subtraction entry `_dadd` at
0x0201da78. Archived HeartGold MSL names the identical entry `_dsub`; the
cosine/sine quadrant negations and log10 domain path also establish subtraction.
Use typed explicit calls to the existing symbol rather than C subtraction,
which emits a relocation to `_dsub` and fails objdiff. Binary64 addition uses
`func_0201cff0`. No aliases or changes to protected symbol configuration are needed.
## DEC-541 — Preserve indexed font search and text advance loop shapes

`func_02061bd4` uses byte-stride indexing in its sentinel test and array
indexing in its comparison, with loop strength reduction and rotation
locally disabled. This retains both observed halfword loads and the original
register assignment; a shared array expression merges the two loads.
`func_02063308` locally disables loop rotation and explicitly tests its
signed threshold before each iteration. This retains the original forward
exit and backward branch without folding the first threshold test into the
preceding setup-result test. Both scopes restore compiler options afterward.
## DEC-032 — Preserve graphics wrapper address and temporary allocation

Scope `opt_propagation off` separately to `func_02058420` and `func_020584d4`,
restoring compiler settings after each. Default propagation folds the absolute
bank table pointer into multi-instruction address arithmetic inside the loop.
The original instead loads 0x0212e350 once; this literal has no relocation or
configured symbol. The same setting preserves explicit status, singleton and
GXSTAT pointer temporaries in the geometry initializer, reproducing its register
allocation. Both functions retain ordinary typed C data operations.

## DEC-034 — Leave two OS lock helpers on the delink hard list

`func_02005a34` uses a linker-defined IRQ stack size whose value the delinked
object records as an unrelocated `0x400` literal, while `func_02005a68` has a
function-scope static whose original `data_0215225c` relocation becomes a
`.bss` section relocation when recompiled. The matching source forms are known
from pret/pokediamond's OS_spinLock.c and OS_interrupt.c, but objdiff stops at
99.92% and 99.90% respectively because the target relocations cannot be
reproduced from C alone. The six remaining functions in the TU match at 100%,
and both blocked functions continue to link from the delinked object. See
`docs/functions/libs-nitrosdk-sdk-02005a08.md` for the attempted source forms.

## DEC-033 — Preserve the 02058724 cached-axis store order

`func_02058724` writes three adjacent 12-byte cached axes at
`data_02156f68`, `data_02156f74` and `data_02156f80`. Writing those as three
independent struct assignments makes mwccarm 2.0/sp1p5 hoist the second and
third destination literal loads above the preceding `stmia`, changing the
instruction schedule. Advancing one typed destination pointer between the
stores keeps the original load/store order. The delinked target symbolizes the
resulting literal addends as the three configured symbols, so both spellings
resolve to the same addresses and the linked image is unchanged. The source
records the adjacent cached-axis contract explicitly; no assembly, volatile
accesses or byte blobs are involved.

## DEC-034 — Preserve the 0205811c per-iteration character reads

`func_0205811c` checks the first character for zero, then reloads the character
at the loop head and at the loop tail. mwccarm 2.0/sp1p5 otherwise reuses the
first load for the first switch dispatch and drops the loop-head reload. Walking
the name through a `const volatile s8 *` view keeps the three observed signed
byte reads and reproduces the original 316-byte body; the flag words and marker
pointer are ordinary typed data. The volatile view exists solely to reproduce
the observed load schedule for matching; it does not assert that callers may
mutate the string concurrently.

## DEC-035 — Preserve the 0204f68c stores and 0204f788 payload schedule

`func_0204f68c` compares the signed first payload word against one and writes
command 23 in both branches. Identical unsigned assignments are merged by
mwccarm; using the corresponding signed word view for the second store keeps
the observed conditional stores. Both views represent 23 identically, require
no volatile access and preserve the actual behavior. Payload word copies use
a private twelve-byte view beginning at message +20, within the 56-byte object.

`func_0204f788` reads its first two halfwords before storing either. Explicit
temporaries and reverse source store order reproduce the compiler's original
load/store schedule. The third halfword is then read and stored separately.

## DEC-036 — Keep the CRI bit-reader expression shapes

`func_0208a7b0` writes the empty tail as `rest->size == 0 ? 0 : ...`; the
inverted test is what makes mwccarm 2.0/sp1p5 predicate the pointer add instead
of branching over it, and both forms return the same address. `func_0208a7f4`
ends in `if (bits > stream->count) return 0; return 1;` so the two conditional
moves appear in the original order (`movgt` before `movle`); the boolean form
`bits <= count` compiles the comparison the other way round. Neither change
touches behaviour or adds a volatile access, assembly or byte blob.

The same unit's two still-delinked readers use the 32-entry mask table at
0x0212ed10. The delinked object embeds that address as a plain literal-pool word
with no relocation and the symbol map has no symbol for it (as in DEC-028 and
DEC-022), so a future match must read it through the observed address with a
local pointer and `opt_propagation off`; without the pragma mwccarm folds the
base into two immediate additions that the original does not contain. That
technique was verified while reconstructing `func_0208a824` and `func_0208a8d4`,
but neither is committed because their remaining difference is register
colouring (see `docs/functions/libs-cri-cri-0208a5ac.md`).
## DEC-036 — Preserve the 0208d95c zero-copy and loop rotation

`func_0208d95c` copies samples into a circular buffer and wraps the write index
with an equality test. The literal `for (i = 0; i < count; i++)` form makes
mwccarm 2.0/sp1p5 materialise the wrap constant with `mov r3, #0`, while the
original uses `mov r3, r5` (a copy of the loop counter's initial zero), and a
plain `for` adds a top-of-loop bound test. Declaring `i` without an initialiser,
assigning `i = 0` after the position wrap, and writing the loop as
`do { ... } while (i < count);` under the already-required `count <= 0` guard
reproduces both the zero-copy and the rotated loop exactly. The generated code
is branch-equivalent to the straightforward form; no assembly, volatile access
or byte blob is involved.

## DEC-037 — Preserve the 0208d9bc/0208dad8 register allocation and ABI

`func_0208d9bc` carries four values across its sample loop (two destination
pointers, the circular position and the index). With ordinary settings
mwccarm 2.0/sp1p5 colours them lr/r4/r5/r6; the original uses r4/r5/r6/lr.
Declaring the locals as `i`, `dest0`, `dest1`, `position`, `sample` and
scoping `opt_common_subs off` to the function reproduces the original
allocation and all 228 bytes.

`func_0208dad8` keeps the byte-copy index and the record-clear index in
separate variables. One reused counter lets the compiler swap the record index
with its strength-reduced 0x58 offset (r2/r1 instead of r1/r2). The original
also writes 0 to r3 on the common path before the `func_02079374`/
`func_02079360` choice. Because r3 is an outgoing argument word for both calls
(they ignore it, but the wrapper prototypes still accept it), the matching
source declares a fourth `s32` parameter and passes 0 at both call sites.
Removing that argument drops the function from 100% (one fewer instruction and
shifted literal-pool offsets), so the observed ABI is kept. No assembly,
volatile access or byte blob is involved in either function.


## DEC-038 — Preserve CRI slot scan multiplication

`func_0207db2c` multiplies the slot index by 100 on each scan iteration.
Scope `opt_strength_reduction off` to this function so mwccarm retains that
operation rather than carrying an incremented byte offset. This also preserves
the original register allocation; the source still expresses the bounded scan
and its early exit directly. The pool uses an aligned 250-word declaration
because the original reset writes 1000 bytes with word stores.

## DEC-039 — Preserve the 02090b34 scan index allocation

`func_02090b34` scans 30 requested identifiers against a 28-byte-stride entry
array and then walks a 12-entry window of the selected list. With one shared
loop index mwccarm 2.0/sp1p5 colours the outer cursor, the inner entry index
and the strength-reduced byte offset one way round (r3 for the entry index,
r2 for the offset); the original uses r2 for the index and r3 for the offset.
Giving the entry scan its own block-scoped index reproduces the original
assignment without changing any access.

The window walk needs an absolute slot index and its window-relative form.
Keeping the relative index in its own block-scoped local, initialised before
the absolute index in the `for` header (`i = start, k = start, j = start`)
and reset together in the update (`j = k = ++i`), reproduces the original
r9/sl split and the two-instruction assignment order. The body still reads the
selection with the absolute index and indexes `slots[]` with the relative one;
no assembly, volatile access or byte blob is involved.


## DEC-039 — Preserve CRI request/result temporary lifetimes

The two large helpers in `libs/CRI/cri_0207a8d0.c` keep declarations separate
from assignments so mwccarm 2.0/sp1p5 can reproduce the original saved-register
allocation and three stack slots. The setup helper computes the row span before
its bounds comparison, preserving the original multiply followed by an optional
addition rather than a multiply-add inside the branch. The result helper reuses
its rounded-count temporary for the quotient before comparing the scaled bound.
An inline quotient expression instead changes the product destination and delays
the scale reload. These choices preserve the original arithmetic and yield exact
instruction matches without changing compiler settings or adding storage access.

## DEC-041 — Preserve signed stream status bitfields

The NitroSystem stream helpers extract the active and playing bits with a
left shift followed by an arithmetic right shift. A private signed one-bit
field view reproduces those instructions. Assigning -1 to the playing field
sets its sole bit without relying on conversion of an out-of-range positive
value. The view retains the observed 32-bit flag allocation at stream +0x24;
it does not change stream storage ownership or expose a new module boundary.

## DEC-040 — Preserve the 0208e164 branch blocks and 02079b4c second argument

`func_0208e164` reports one for status one or two, but the original keeps two
separate return-one blocks: the status-two path after the second compare and
the status-one branch target. A plain `if (status == 1) return 1; if (status
== 2) return 1; return 0;` lets mwccarm 2.0/sp1p5 fold both returns into
conditional moves, and a plain switch with two case returns adds a final
branch. Writing the first case as a `goto`, the second as a `return`, and the
default as a `goto` to the zero block reproduces the original `beq`/`bne`
layout exactly. The source is equivalent C and changes no observable
behaviour.

`func_0208e0e8` also shows zero in `r1` at the `func_02079b4c` call, after the
same zero was stored at record `+0x54`. Declaring the callee's second argument
as `s32` and passing zero selects that original register allocation; the
neighbouring `func_0208e084` call passes one in the same register. Omitting
the argument leaves the caller's step in `r1` and drops the function from 100%.
No assembly, volatile access or byte blob is involved.

## DEC-041 — Preserve CRI fade-loop induction and signed counters

The 0208dd68 loop keeps both a record index and a byte offset, initialising
the latter only after the positive-count check. An explicit guarded do/while
retains that instruction order and the original register allocation; array
indexing alone exchanges the offset and interpolation temporary registers.
The duration and elapsed words are signed: the original calls `_fflt`,
not the unsigned conversion provider. These are borrowed record fields; no
ownership or provider boundary changes.

## DEC-042 — Preserve G3D dictionary count reads

The 02021e9c and 02022110 originals reload the dictionary entry count inside
the checked accessor after testing the dictionary pointer. The borrowed layout
marks that byte volatile to preserve these observed reads: ordinary access
allows mwccarm to reuse the loop-bound read and removes one instruction from
each function. This imposes no allocation or ownership change.

## DEC-047 — Preserve the CRI 02082788 three-word callback registers

The dispatcher at 020827d8 calls the installed callback with the stored
context in `r0` while the caller's second and third words stay in `r1`/`r2`.
Declaring the callback with three arguments reproduces the original `r3`
instruction register; one- and two-argument forms move the callback into `r1`
or `r2` and fail the match. The wrapper at 020827fc still passes
`data_02174354` as its unused first word, so that address is declared as its
own symbol to keep the literal relocation name identical to the original.

## DEC-043 — Declare 020898d4's context first and source second

**Date:** 2026-10-27 · **Status:** Active
**Context.** `func_02087350` calls the cross-unit decoder `func_020898d4` with
`player->unk_1b4` in r0 and `player->unk_000 + offset` in r1. The delinked
callee reads its frame table, stream handle and callback table from r0
(+0x4/+0xc/+0x10), so r0 is the context and r1 is the source buffer.
**Decision.** Declare the boundary as `(void *context, void *source, s32 index,
void *dest)` and pass the +0x1b4 slot first. The parameter names follow the
callee's observed use, even though the source buffer lives earlier in the
player record. See the comment in `libs/CRI/cri_02087268.c`.
**Cost accepted.** This local prototype is independent of any future shared
header for the 020881d0 unit.
**What would make us revisit.** Matching `func_020898d4` in C and publishing a
shared prototype, or evidence that the two registers were swapped at the
original call site.

## DEC-044 — Place 02010f50 before 02010cc8 for the report's section merge

**Date:** 2026-10-27 · **Status:** Active
**Context.** `func_02010cc8` passes `func_02010cbc` to `func_02010f50` and
`objdiff-cli diff` shows identical instructions, but the report
(`combineTextSections=true`, the `match_gate` input) scores the forward local
`bl` to `func_02010f50` as an argument mismatch, leaving the function at
99.86%. Moving the callee before the caller reports 100%, the same behaviour
recorded in DEC-011.
**Decision.** Define `func_02010f50` before `func_02010cc8` in
`libs/NitroSDK/sdk_02010680.c` even though the ROM address is higher. Source
order is not part of any gate and the branch resolves to the same symbol.
**Cost accepted.** The tail of this TU is not in ROM address order.
**What would make us revisit.** An objdiff release that resolves the forward
local branch addend without this ordering constraint.

## DEC-045 — Mark the 02010dec queue head volatile

**Date:** 2026-10-27 · **Status:** Active
**Context.** `func_02010dec` tests the list head at `data_02155720+0xc0` for
null, then reloads it before the sentinel test and uses that second read for
all non-empty paths (02010e14, 02010e20, 02010e34, 02010e38). A plain
`Unk02010680Node *head` field lets mwccarm reuse the null-test load and drops
four bytes; the function then reports 96.5%.
**Decision.** Declare the head pointer `volatile` in the private
`Unk02010680Queue` view so both observed loads are emitted. See the struct
comment in `libs/NitroSDK/sdk_02010680.c`.
**Cost accepted.** The qualifier describes the observed reload behaviour of a
list that is already manipulated only under interrupt protection; callers must
not cache the head across other queue operations.
**What would make us revisit.** Evidence that the original field is not shared,
or a non-volatile formulation that reproduces the same two loads.

## DEC-046 — Stage double2hex's argument through a long double and reverse its bytes

**Date:** 2026-10-27 · **Status:** Active
**Context.** `func_020125c8` (`double2hex` in `libs/NitroSDK/sdk_02012080.c`)
matches the delinked original only if it first stores the incoming double to a
`long double` local and reads that local through a `signed short *`, and if it
byte-reverses the local double before walking the mantissa. Neither step is
required by the algorithm: `func_0201c7c8` supplies the decimal form and the
mantissa walk reads the same `double` object. The first reproduces the
original's early argument copies and stack frame (an 8-byte argument copied
through the 16-byte extended slot the ARM EABI uses for `long double`); the
second turns the little-endian in-memory double into the big-endian element
order that the original's nibble indexing assumes.
**Decision.** Keep both forms, with comments explaining that they reproduce the
original code generation rather than behaviour. The staging read through
`sptr` is dead by design: it exists for the argument copy, so removing it as
"unused" would drop instructions and fail the match gate. See the comments at
the `long double ld` and `srev` blocks in that file.
**Cost accepted.** Two apparently redundant operations remain in readable C,
and `sptr`/`ld` are only used for their side effects on the generated frame.
**What would make us revisit.** A formulation that matches without the staging
copy, or a compiler change that makes the byte reversal unnecessary.

## DEC-047 — Keep two redundant-but-match-required forms in cri_02079ea0
**Date:** 2026-10-27 · **Status:** Active
**Context.** `func_02079ec4` is declared `s32` by `libs/CRI/cri_0207c82c.c:38`,
which also returns its result at line 140, yet the delinked original leaves only
the sign scratch of the `/96` division (`smull` by 0x2aaaaaab plus a four-bit
shift) in r0 rather than a defined return value. Separately,
`func_0207a278` stores 0 to `+0x00` after `func_020119c0` has already zeroed all
0xf0 bytes, because the original ends with `strh r0,[r4]` where r0 is zero.
**Decision.** Declare `func_02079ec4` as `void` and keep the trailing
`strh r0` store as `self->unk_000 = 0`. Both reproduce the observed code
generation; the callers' `s32` declarations stay as they are because they
describe their own translation units. See the comments on both functions in
`libs/CRI/cri_02079ea0.c`.
**Cost accepted.** One historical prototype mismatch remains across the unit
boundary, and one store that is dead by design stays in readable C; removing
either would drop or change instructions and fail the match gate.
**What would make us revisit.** Evidence that the original `func_02079ec4`
really returns a value, or a formulation that matches without the post-memset
halfword store.


## DEC-048 — Preserve the CRI setup version-pointer read
**Date:** 2026-10-27 · **Status:** Active
**Context.** `func_020831c8` loads a pointer from 0x0212ec74 before checking
its initialization guard. The literal at 02083238 has no configured relocation
or named symbol; the word at 0212ec74 points to `data_02147010`.
**Decision.** Express this as a volatile read of a borrowed string pointer at
the observed absolute data address. Its unused result remains explicit; the
initialization guard is also volatile to preserve the two reads' order.
**Cost accepted.** One absolute data address stays in C until the human-owned
symbol and relocation configuration identifies the table.
**What would make us revisit.** A configured symbol and relocation for this
pointer table, allowing the same read through a named provider-owned object.
## DEC-534 — Preserve the SDK decibel combination helper

The sound-player frame update at 0202a2b0 uses the public NitroSystem
`CombineDecibels` inline helper. An equivalent flattened expression swaps the
last ADD instruction's operands under mwccarm 2.0/sp1p5. Keeping the original
small helper reproduces the ROM's arithmetic order without changing behavior.
The signed-halfword amplitude table at 0212a510 is borrowed original data;
its missing linker symbol must be added by a human before completing the TU.
## DEC-535 — Name the CRI 0208995c setup pointer object
**Date:** 2026-10-27 · **Status:** Active
**Context.** `func_02089ad4` samples the word at 0x0212ed0c twice before its
initialization guard. The relocation table records `from:0x0212ed0c kind:load
to:0x0214892c`, so the object at 0x0212ed0c is a pointer to `data_0214892c`,
but `config/arm9/symbols.txt` has no entry for that pointer object.
**Decision.** Declare it as `extern volatile u32 data_0212ed0c` so the compiler
emits the original's two literal-address loads. Expressing the same read through
the absolute address instead moves the pointer base to r2 and yields 99.52%.
**Cost accepted.** The C object references `data_0212ed0c` until the human-owned
symbol configuration adds `data_0212ed0c kind:data(any) addr:0x0212ed0c` and
the pointer relocation to `data_0214892c`.
**What would make us revisit.** The symbol entry above landing in the human
configuration, after which the declaration resolves without further changes.
## DEC-536 — Express the CRI 0208995c record stride as a long sizeof

**Date:** 2026-10-27 · **Status:** Active
**Context.** `func_0208a2fc` multiplies the decoded record count by the 20-byte
record stride twice: first for the `remaining < count * stride` guard and then
for `remaining -= count * stride`. The delinked instructions use
`smulbb r0, r2, r0` at both sites, with the second-loop guard byte loaded into
r1 before the product. Writing the stride as the plain integer literal `20`
makes mwccarm 2.0/sp1p5 choose `mul r1, r2, r0`, schedule the guard load after
the product and reach only 93.16%; `20u` behaves the same. A long-typed stride
keeps both multiplies narrow and produces the original order at 100%.
**Decision.** Spell the stride as `(long)sizeof(Cri0208995cRecord)` in both
places, and keep the +0x14 caller word typed as the decode source
(`CriBitStreamSource *parameters[2]`) that its first consumer, 02089de0,
calls through the source vtable. The only constructor caller (02087f20)
supplies one such word, so the second array element remains opaque.
**Cost accepted.** The explicit long cast looks unusual but states the record
size rather than a bare 20, and it is the only form that matches. The header
now documents that +0x14 is both the first caller word and the decode source;
+0x10 remains the reader source installed by 0208a520.
**What would make us revisit.** A reformulation that matches with an int-typed
stride, or symbol-level evidence that +0x14 is a different object from the
source interface.

## DEC-537 — Preserve the 020572f8 signed selection, register split and table addend

**Date:** 2026-10-27 · **Status:** Active
**Context.** Three small helpers in `libs/NitroSDK/sdk_020572f8.c` depend on
front-end choices rather than different semantics. `func_020575f0` and
`func_02057628` compare the signed selection byte at +0x11 of 0x0215f05c with
the record index and clear it; storing through an unsigned byte makes mwccarm
2.0/sp1p5 emit `moveq r0, #0xff`, while the original uses
`subeq r0, r3, #0xb9` and keeps the record pointer in `lr`. `func_0205789c`
reads state word 0 followed by bytes +0x55 and +0x54; assigning the two bytes in
that order gives the original r1/r2/r3 split, whereas the natural source order
swaps r2 and r3. `func_02057e30` writes a byte table whose base is the state
block's +0x14 address: mwcc hoists a symbolic table literal above the preceding
`strb`, and an absolute constant keeps the original order but loses the target's
relocation.
**Decision.** Clear the selection through an `s8` view with -1. Scope
`opt_propagation off` to `func_0205789c` and `func_02057e30`, assign the high
byte before the low byte in the former, and derive the latter's table pointer
from `data_02168b24 + 0x14` after the first store. The delinker symbolizes that
literal addend as the configured `data_02168b38`, so the instruction order,
relocation and linked bytes all match.
**Cost accepted.** The two pragmas are local and restored immediately. The
+0x14 spelling records the observed overlap instead of inventing a second
allocation; the byte table's length and meaning remain unknown.
**What would make us revisit.** A source form that matches without the pragmas,
or symbol-level evidence that the byte table is a distinct object rather than
the state block's +0x14 array.

## DEC-537 — Preserve the request dispatcher's conditional-move order

**Date:** 2026-10-29 · **Status:** Active
**Context.** In `func_020aa964`, operation 7 selects mode 1 and every other
operation selects mode 0. The original emits `movne` for zero before `moveq`
for one. An equality expression or if/else emits those two instructions in
the opposite order, giving 99.90% despite equivalent behavior.
**Decision.** Use a two-arm switch with the default arm first. This expresses
the same operation-dependent mode and reproduces the original instruction
order at 100%, without compiler overrides or assembly.
**Cost accepted.** A switch is longer than a boolean expression.
**What would make us revisit.** A shorter readable C expression that also
matches both instruction order and register allocation.

## DEC-552 — Read the context +0x34 flags through 1-bit fields

**Date:** 2026-10-29 · **Status:** Active
**Context.** In `func_020aadcc`, the two tests at 0x020aadcc read bits 2 and 3 of
the context word at +0x34. Writing `(word << 29) >> 31` as ordinary shifts makes
mwccarm keep the word in r1 and shift into r0, giving 99.91% and a persistent
one-register mismatch. The original keeps the word in r0 and shifts into r1.
**Decision.** Give `Unk0aa118Context::unk_0034` a union with two 1-bit fields
(`f2`, `f3`) over the raw word and test those fields. Bitfield extraction emits
the original `ldr r0; lsl r1; lsr r1` / `lsl r0` sequence and matches at 100%.
**Cost accepted.** The union makes the flags layout explicit; other users read
`unk_0034.raw` and remain byte-identical.
**What would make us revisit.** A plain shift expression that reproduces the
same source/destination register pairing.

## DEC-538 — Preserve CampStatus previous-value local widths

`func_020da2cc` borrows signed 16-bit HP/MP pairs. Its previous HP local is
signed 16-bit, while previous MP is signed 32-bit. Both hold precisely the
same range (including the null-pair sentinel -1). Using a signed 32-bit HP
local changes the compiler's conditional load/store scheduling and yields
99.09871%; the asymmetric local widths reproduce the original at 100%.
Retain these widths and the nested fixed-point gauge divisions rather than
rewriting them into an algebraically equivalent percentage calculation.


## DEC-539 — Preserve constructor metadata snapshots and chained sentinels

**Context.** The animation constructors at 0x0207142c and 0x02071898 load
argument f into r1 between their +0x21c and +0x220 metadata stores. Direct
assignments schedule that load later; forcing an early volatile load assigns
r0 instead, leaving a register mismatch.
**Decision.** Snapshot f and the -1 sentinel in signed word locals before the
metadata writes, then initialize both sentinel fields with a chained assignment.
This ordinary C form reproduces all 220 bytes of each constructor, including
the original load scheduling and register allocation.
**Cost accepted.** Keep the two locals and chained assignment even though
independent assignments would have the same observable behavior.
**What would make us revisit.** A simpler source form that still matches both
constructors at 100% without assembly or compiler overrides.
## DEC-539 — Preserve ImageObj draw working-value signedness

`func_02078940` uses one unsigned 32-bit working value across reveal timing,
signed-halfword auxiliary offsets and the wrapped angle phase. A signed local
produces the same-sized draw sequence but exchanges r6/r7 and fails objdiff.
Retain the unsigned local and the explicit signed conversion before the Q12
angle shift: the fixed-point degree-to-index multiplication requires sign
extension. The original interpolation providers consume signed integers;
conversion at those calls preserves the original 32-bit argument words.
This form matches at 100% without changing compiler options.


## DEC-540 — Preserve manager ring store before the local pointer assignment

The mode-three callback at 02071a14 stores the created object's pointer into
its ring slot before moving that pointer into the callee-saved local register.
Assigning the local first and then storing it produces 98.82% in objdiff.
Keep the ordinary chained assignment to the ring slot and local pointer; it
reproduces the original scheduling at 100%. The restart fill computes its
byte span by subtracting integer addresses, preserving the original add/sub
sequence that a constant-size expression folds away. These forms may be
simplified only if the replacement still matches the original instructions.

## DEC-541 — Preserve CRI nesting counter rereads

The 02081f9c and 02081fc4 instructions store the changed count at 02173d84 +8,
then load that count again before testing the boundary. The private borrowed
view marks this word volatile so ordinary C preserves both accesses instead
of testing the arithmetic result directly. The +4 word needs no volatile
qualification. This view matches both routines at 100% and introduces no
synchronization or ownership guarantee. Revisit only if an evidenced shared
CRI declaration preserves the same instruction sequence.


## DEC-542 — Preserve CRI callback nesting and ARM variadic layout

The exit path at 02082168 rereads the count after decrementing it and rereads
the saved tag after comparing it. Mark both fields volatile in the private
02173fd4 view to retain these observed accesses; this adds no synchronization
guarantee. The entry path remains instruction-identical with this view.
The formatter at 02082220 saves the four argument registers and obtains its
variadic list from the word-aligned address immediately after its fixed format
argument. Express that target ABI layout in C, since this repository provides
no stdarg header. The pointer is consumed only by the existing synchronous
0208d6fc formatter. This is specific to the configured 32-bit ARM compiler;
revisit if a matching target stdarg header becomes available.
## DEC-542 — Keep the read-poller dispatch snapshot separate

The read poller at 02051134 loads the shared block pointer for its state
switch. Its deferred-copy entry at 020511cc loads the pointer again, including
when reached from the initial state dispatch. A volatile-qualified state view
at the switch preserves this access boundary; subsequent accesses retain the
ordinary private view. Qualifying every block access instead adds loads absent
from the original. This local view reproduces the original instructions and
relocations at 100%; it does not establish an interrupt, threading or memory
ordering contract. The switch interprets the raw state word as signed because
its -2/-1 comparison order and the write poller's -1..2 jump table require it.

## DEC-543 — Use indexed record fields in 02085c48

The five stores share a 0x90-byte record stride. Using the indexed record
keeps the original load order and register allocation. Separate externs for
each field cause mwccarm to hoist the address loads. The compiled literals
use offsets 4, 8, 0x18 and 2 from `data_02175584`, equivalent to the delink's
`data_02175588`, `data_0217558c`, `data_0217559c` and `data_02175586`.
A fresh build and objdiff report confirm 100% for the indexed form.
## DEC-543 — CARD busy wait loop layout

In func_0200f2f8 the original branches directly to the single flag test at
0x0200f314. MWCC at the unit default duplicates the test before the first sleep.
Select optimization level 2 locally to retain the ordinary while loop and
restore the previous settings immediately afterwards.

## DEC-544 — Text-object key allocator folding and page-loop shape

The key allocator `func_020614d4` in `libs/unknown/lib_02060014.c` hands out the
slot's stored counter and then recomputes `counter = key + 1` from the key
register. At the unit default optimization level MWCC folds the constant and
stores an immediate, so the counter store keeps the original key register by
disabling constant propagation locally (`#pragma opt_propagation off` around
that function only). The page scanner `func_02060b60` re-tests its range at the
top of each page and draws from a label reached both by that test and by the
line loop; the source spells those two edges as explicit labels (`page:` /
`draw:`) so MWCC keeps the original compare and branch layout. Neither change
alters behaviour or the linked image; both are required for instruction-level
identity.
## DEC-549 — 0205c3fc track helpers depend on MWCC register and switch lowering

`func_0205cbc0` must address the work tracks through `work->ch[]` directly.
Using local `Unk05c3fc_Channel *` aliases makes MWCC keep the first cached
payload in r1 and hoist the `mov r0,work` call setup; the direct form keeps it
in r0 exactly as the ROM does. `func_0205cce8` must list the no-op mask values
(1, 8, 16, 32, 64) as fallthrough cases to the zero payload. Without those
labels MWCC emits a compare chain; with them it emits the original 0..8 jump
table plus the 16/32/64/128 decision tree. Both forms are ordinary C and match
the original instructions at 100%; they encode compiler behaviour, not a new
runtime contract.

## DEC-547 — Leave the two sdk_02005c80 CP15 cache bodies on the hard list

`func_02006c94` (`DC_FlushRange`) and `func_02006bfc` (`DC_StoreAll`) are
`asm void` bodies in the pinned NitroSDK `os_cache.c`. Their only meaningful
instructions are CP15 `mcr` transfers (`c7,c14,1`, `c7,c10,4` and `c7,c10,2`);
the surrounding add/compare loop is expressible in C but the transfers are not.
An mwccarm 2.0/sp1p5 probe of `__mcr(15, 0, r2, 7, 10, 2)` emits an external
call to `__mcr`, so a C definition can never reach 100% in objdiff. The card
forbids inline assembly and the anticheat gate rejects it, so both functions
remain linked from the delinked object and are declared with typed parameters
in `include/libs/NitroSDK/sdk_02005c80.h`. This follows the card's hard-list
note; the eight-function acceptance bullet conflicts with it and needs the
owner's acceptance or revision. See
`docs/functions/libs-nitrosdk-sdk-02005c80.md`.
## DEC-544 — Keep NitroSDK divider and square-root operand stores coalesced

The 64-bit divider numerator/denominator and square-root parameter registers in
`sdk_0200101c.c` use plain typed views rather than `volatile` views. With
`volatile` 64-bit accesses mwccarm 2.0/sp1p5 splits the adjacent stores and
schedules the square-root high-word shift before the first store, differing
from the delinked `func_02001e48` (332 bytes) and `func_020023e0` (280 bytes).
The busy flags in the wait loops and the results remain volatile, so the writes
stay ordered ahead of polling; the plain operand views reproduce the original
coalesced stores and instruction order at 100%. This is a code-generation
constraint, not a synchronization contract.
## DEC-544 — CARD lock loop rotation and DMA pointer schedule

The original CARDi_LockResource loop at 0200f0a0 tests the owner at the loop
latch, while MWCC rotates the ordinary `while` form into a duplicated first
test. Writing the wait as explicit labels reproduces the target branch layout
without changing behaviour. In CARDi_SetCardDma at 0200fcd4 the provider
pointer must stay live across the DMA setup; a null guard on that global
address, which is always false, keeps MWCC from rematerialising the address
after the call. The lock routine is also defined at the end of the file so the
forward call from 0200f390 keeps the delink's branch placeholder and objdiff
reports the caller at 100%. All three choices are code-generation constraints,
not new runtime contracts.
## DEC-544 — Reference sdk_0208e1f0's work singleton as external storage

**Date:** 2026-12-25 · **Status:** Active
**Context.** `func_0208e1f0` returns `&data_02175ce8`, the BSS work area at
0x02175ce8. The delink for `libs/NitroSDK/sdk_0208e1f0.c` owns only `.text`;
the map attributes the 0x80-byte BSS object to `_dsd_gap@main_3.o`, and
`config/arm9/relocs.txt` shows the accessor's load as an external `data_02175ce8`
relocation. Defining the object in this translation unit would add storage the
original TU does not own and could duplicate or undersize the provider's block.
**Decision.** Keep only the `extern Sdk0208e1f0Work data_02175ce8` declaration in
the header and reference it from the accessor. The accessor still emits the
literal-pool `R_ARM_ABS32 data_02175ce8` relocation and matches the delink.
**Cost accepted.** The C file cannot stand alone without the original image's
gap-filled BSS storage; this mirrors the original unit's own dependency.
**What would make us revisit.** Evidence that this TU owned the singleton in the
original object, or a delink that assigns the symbol to this unit.

## DEC-548 — One entry word serves both the ACSVHL work pointer and the play index

**Date:** 2026-12-25 · **Status:** Active
**Context.** In `libs/CRI/cri_0208aba0.c` the word at entry +0x10 is the
play-slot index in the playback code: `func_0208c4c4` increments it, wraps it at
the count in +0xa8, and indexes the +0x18 slot array with it; `func_0208b4fc`
initialises it to 0, and `func_0208b944`, `func_0208ba58` and `func_0208bf54`
scale it by 12 to reach a slot. In the same translation unit `func_0208ae80`
stores the `AcsvhlWork` pointer returned by `func_0208d1fc(entry+0x14, 96)` at
entry +0x10, and `func_0208b31c` loads +0x10 and passes it to
`func_0208d308`/`func_0208d330`, which take an `AcsvhlWork *`. Both instruction
sequences are part of the original image, so the original word genuinely carries
two meanings.
**Decision.** Model the field as the neutral `s32 unk_010` index in
`Cri0208aba0Entry` and comment the overlapping work-pointer use, instead of
splitting it into two fields or an anonymous union. Every matched function keeps
its observed offset, and the two access paths read the same word exactly as the
instructions do.
**Why.** A separate field would change +0x14 and the rest of the entry layout
and break the 100% matches. An anonymous union would still need the same two
names and would not explain which use is live; the plain word plus this note
keeps the instruction-level contract explicit.
**Cost accepted.** The type does not prevent a caller from mixing the two uses;
readers must follow this note. It also means the work pointer is lost when the
playback paths overwrite +0x10, which is what the original instructions do.
**What would make us revisit.** A public CRI/ADX source or a second overlay that
shows two distinct offsets (for example +0x10 work and another word for the
index) would replace this overlap with the real layout.

## DEC-545 — Keep the two data_0214343c literal-pool words separate

**Date:** 2026-12-25 · **Status:** Active
**Context.** `func_02049fb4` in `libs/unknown/lib_02049bac.c` reads the same
halfword table `data_0214343c` from both its null-entry branch and its indexed
branch. The delinked original has two adjacent literal-pool words, both
`R_ARM_ABS32 data_0214343c`; MWCC's C frontend merges the two identical
relocations into one literal, which leaves the function 52 bytes instead of 56
and fails the match gate.
**Decision.** Compile only this function with `#pragma cplusplus on` and declare
`data_0214343c` as `extern "C"` in two distinct namespaces. The C++ frontend
treats the two declarations as different entities, so it emits both literal
words, while `extern "C"` keeps the symbol name and function name unmangled.
`#pragma cplusplus off` restores C parsing for the rest of the translation unit.
**Cost accepted.** One function is parsed as C++ inside an otherwise C file; the
generated object still has the original symbol names and relocations.
**What would make us revisit.** A C-level spelling that produces two identical
relocations without the language switch, or a compiler update that stops
merging the two C references.
## DEC-545 — Keep sdk_0208e1f0's duplicate pointer test and version literal

**Date:** 2026-12-25 · **Status:** Active
**Context.** `func_0208f168` compiles to `movs r4, r0`, a conditional
`cmpne r4, #0` and `popeq` before its cleanup and release calls; a single
`if (work == 0) return;` loses the second comparison. `func_0208f050` loads
the literal `0x02000bdc` into `r0` before calling the empty provider
`func_02000b9c`, and that word has no relocation or configured symbol. The
address is BuildInfo + 0x3c, the Mobiclip identifier string.
**Decision.** Keep an explicit second `work != 0` test in `func_0208f168` so
the original control flow is reproduced, and pass `(const char *)0x02000bdc`
as a typed absolute pointer in `func_0208f050` rather than inventing a symbol
for a string that is a field of `BuildInfo`. The local declaration of
`func_02000b9c` takes the version-string pointer observed at all four call
sites; the provider's empty body is unchanged.
**Cost accepted.** `func_0208f168` reads as a redundant guard and the wrapper
contains one absolute data address until the human-owned symbol map changes.
**What would make us revisit.** A configured symbol for 0x02000bdc, or a source
form that reproduces the double test without the extra condition.
## DEC-545 — Reuse the public NitroSDK FS layouts for 0200a5xx

**Date:** 2026-12-25 · **Status:** Active
**Context.** Six helpers in `libs/NitroSDK/sdk_0200a528.c` reproduce
`FSi_SeekDirDirect`, `FSi_ReadFileCommand`, `FSi_WriteFileCommand`,
`FS_InitArchive`, `FS_InitFile` and `FS_CloseFile` from the public NitroSDK FS
sources in pret/pokediamond. Their instruction selection depends on the public
`FSFile`/`FSArchive` layouts: the command argument unions place the read/write
destination and length at +0x30/+0x38, the archive function slots sit at
+0x48/+0x4c, and the queue heads/tails follow the documented order.
**Decision.** Add borrowed `Unk0200a528File`/`Unk0200a528Archive` views with
those documented fields and write the six routines in the public source form.
Use chained assignments for the queue initializers because mwcc emits the
original tail-before-head stores only from the right-to-left assignment form.
**Cost accepted.** The neutral symbol names stay in `symbols.txt`; the comments
and this entry record the public mapping rather than renaming protected symbols.
**What would make us revisit.** A configured symbol/name table that identifies
the FS library for this unit, allowing the public names to replace the neutral
ones.

## DEC-546 — Preserve CARD lock and page update order

The CARD initializer writes the shared lock owner and reference count in
order before publishing its command. A local volatile view keeps that order
without changing accesses in existing lock helpers. The DMA interrupt and
CPU read loops advance the same three fields by one page. Separate inline
helpers preserve the unsigned pending flag in the interrupt handler and the
direct branch on remaining length in the polling loop. With a single signed
helper MWCC folds the interrupt handler's flag into the branch.

## DEC-547 — Preserve CARD backup, request and DMA code-generation layout

**Date:** 2026-12-25 · **Status:** Active
**Context.** The five CARD routines added to `libs/NitroSDK/sdk_0200f064.c`
follow the public NitroSDK CARD sources, but their bodies depend on several
observable compiler layout constraints. In `func_0200f784` the backup-cache
page address is held in a `u32` local declared between `size` and `reqType`;
a pointer local is rematerialized last and exchanges the original `r6`/`r7`
assignment, while the `goto next_chunk` form keeps the original verification
branch polarity. In `func_0200f400` each capability update is written as an
individual OR statement so MWCC picks the original immediate split and
scheduling (for example `0x40` then `0x4300`). In `func_0200fdf8` the ITCM
base keeps the `func_01ff8000` symbol relocation and the comparison operands
are written in the order that keeps the original branch and conditional-move
sequence. In `func_02010360`, `cardSendPxi` is the public `CARDi_SendPxi`
inline helper and the request loop uses the public `switch` shape; this makes
MWCC spill `retryCount` and keep the interrupt state in `r8`, matching the
target.
**Decision.** Keep these source forms. They preserve the same C behaviour and
produce 100% objdiff for all five routines without assembly or raw byte data.
**Cost accepted.** The locals and comparison order are not the shortest way to
spell the same expressions; they are code-generation constraints.
**What would make us revisit.** A simpler C form that still reproduces every
instruction and register allocation under mwccarm 2.0/sp1p5.
## DEC-552 — Leave the two MSL runtime assembly bodies on the delink hard list

**Date:** 2026-12-26 · **Status:** Active
**Context.** `func_0201d8c4` (`_dsqrt`, 412 bytes) and `_fadd`
(`func_0201de2c`, 540 bytes) in `libs/MSL/msl_02017850.c` are the MSL
precompiled runtime assembly routines reconstructed in pret/pokediamond's
`RUNTIME_d_sqrt.s` and `RUNTIME_f_add.s`. `_dsqrt` contains two CLZ
instructions plus ADCS/SBCS/RRX rounding chains. mwccarm 2.0/sp1p5 exposes no
C intrinsic that emits CLZ: `__has_intrinsic`, `__clz`, `__builtin_clz`,
`__cntlzw`, `_clz` and the other probed spellings all compile to external
calls, and the leading-zero loop idioms compile to shifts and branches.
`_fadd` branches at `0x0201de34` into `_fsub + 12` at `0x0201ed68` in
`libs/NitroSDK/sdk_0201ed5c` (the original `__fsub_start` label), and the
delinked object has no relocation for that cross-unit interior branch. A C
definition cannot emit a branch into another function's interior, and the
protected relocation/symbol configuration has no entry for it.
**Decision.** Both functions remain linked from the delinked object with typed
prototypes and comments in `include/libs/MSL/msl_02017850.h`. The six remaining
card functions match at 100% in objdiff. Following the card's hard-list
fallback rule, both bodies are documented in
`docs/functions/libs-msl-msl-02017850.md` and on the shared hard list in
`docs/hard_functions.md` for a human decomp.me scratch or an acceptance-scope
revision.
**Cost accepted.** The card stays incomplete until the owner either revises the
scope, allows a per-function assembly exception, or adds the missing
`__fsub_start` relocation and a CLZ-capable intrinsic/compiler path.
**What would make us revisit.** A public C source that mwccarm can reproduce,
a compiler intrinsic for CLZ, or a human change to the protected symbol and
relocation configuration.
## DEC-549 — The +0x74/+0x78 word pair serves both the ACSSVR counters and AHX buffer bases

**Date:** 2026-12-25 · **Status:** Active
**Context.** In `libs/CRI/cri_0208aba0.c` the process-wide state
`data_02148da8` uses +0x74 as the ACSSVR reference count: `func_0208ae80`
increments it after setting up the voice work and `func_0208af40` decrements
it, rejects a negative count with "Too many Finish was called." and uses +0x78
as its setup flag. The same translation unit also stores buffer addresses in
those words for a provider entry: `func_0208b4fc` writes `r7+r5` into +0x74
and +0x78 of an entry, `func_0208bb60` advances +0x74 by 0x1800 per slot, and
`func_0208b458` tests +0x74 > 0 on both objects. The delinked instructions
place both uses at the same offsets, so the two objects genuinely share one
layout.
**Decision.** Keep one `Cri0208aba0Entry` view with `s32 unk_074`/`s32
unk_078` and document both meanings on the fields, exactly like the +0x10
overlap recorded in DEC-548, instead of splitting the structs or adding a
union.
**Why.** A second view would have to be threaded through the already matched
accessors and would not change a single instruction; the neutral field names
plus the per-use comments keep every observed offset.
**Cost accepted.** A reader must know whether the pointer is the state or an
entry to interpret +0x74/+0x78. `func_0208bb60` also casts the integer base to
`void *` for `func_02087f20`.
**What would make us revisit.** A public CRI source or a caller that passes
the same object to both the ACSSVR and AHX paths.

## DEC-550 — Keep the discarded AHX query result in AttachAhx/DetachAhx

**Date:** 2026-12-25 · **Status:** Active
**Context.** `func_0208bb60` (ACSSND_AttachAhx) and `func_0208bc08`
(ACSSND_DetachAhx) choose between `func_0208bd34` (AHX mode, +0x9c == 1) and
`func_0208bc98` (otherwise) and then pass the object to `func_02087f20` or
`func_02088040`. The delinked instructions call the AHX query and jump straight
to the shared call, while only the non-AHX path stores the result:
`bl func_0208bd34; b join; bl func_0208bc98; mov r5,r0; join: mov r0,r5`.
Writing the natural `object = cond ? query(...) : query(...)` makes mwcc
duplicate the shared call (and gives 136/140 bytes instead of the original
144/168), so the original source cannot have been that form.
**Decision.** Write the two bodies with the AHX query as a discarded call and
the non-AHX query assigned to the local, which reproduces the original bytes
exactly. The comments state that the AHX path therefore passes the
uninitialized local, which is what the original instructions do.
**Why.** The card requires byte-identical functions and forbids faking a
match; every alternative source form tested (assignment in both branches,
ternary, pre-initialised local, `switch`, `continue`, both-calls-in-branches)
produced a different instruction sequence on mwccarm 2.0/sp1p5 and on every
other installed 2.0 build.
**Cost accepted.** The code reads like a missing assignment. It is the
original's behaviour, not a new defect: the AHX branch never writes the object
register in the ROM either.
**What would make us revisit.** A public CRI source showing the intended
`object = func_0208bd34(...)` form together with a compiler build that folds it
into the original sequence.

## DEC-551 — Clear the ACSFDR callback area with explicit byte stores

**Date:** 2026-12-25 · **Status:** Active
**Context.** `func_0208ca20` returns an ACSFDR record to its empty state. The
delinked instructions zero the scalar fields with word/byte stores and then
emit 24 consecutive `strb` instructions for the callback area at +0x2c..+0x43.
A loop over a byte pointer compiles to a loop (80 bytes) and a memset call adds
a `bl`, so neither reproduces the original.
**Decision.** Clear the callback area with 24 explicit `callbacks[i] = 0;`
statements through a `u8 *` view of the record. The surrounding word/byte
stores are ordinary field assignments.
**Why.** This is the only form tested that emits the original's 24 `strb`
instructions and reaches 100% in objdiff.
**Cost accepted.** The function is 24 lines longer than a loop would be. The
comment names the original byte-store form so a reader knows why.
**What would make us revisit.** A struct layout in which the callback area is a
`u8` array field, which would let one `memset`-shaped assignment produce the
same stores.
## DEC-547 — Preserve the two active range reads in the display allocator

In `func_02057fd8` the original reads the signed index at +0xfc before
counting requests and again after exhausting the 64 flags. MWCC reuses
the first load when both expressions name the same struct member. Reading
the initial index through the byte offset preserves the second load and
matches the original without making all state accesses volatile.

## DEC-553 — Spell 020617c8's record address three ways

The original computes the matched record's address with one `mla` before the
`func_02008848` call and another after it. With a single spelling, mwcc
2.0/sp1p5 saves the offset across the call. Comparing through a byte-stride
pointer, filling through the array index and storing through integer address
arithmetic reproduces the target under the DEC-029 pragmas; no other pragma is
needed.


## DEC-554 — Keep 02061828's registry base in lr

`func_02061828` walks the four-entry font registry with `mla` and keeps the
base pointer in `lr` while the computed record address lives in `ip`. Naming
the base through a local `Unk061798Font *base = data_0216b4c0` before indexing
`base[i]` under the DEC-029 scoped loop options reproduces that assignment.
Indexing the global directly swaps `lr`/`ip` even though the loop shape is the
same.

## DEC-555 — Preserve 02062268's packed-text register assignment

The packed 0xffff branch in `func_02062268` reads the final halfword through
`((const u16 *)((const u8 *)text + index * 2))[-1]`. This is the same address
as `text[index - 1]`, but the explicit byte-base expression matches the
original `ldrh [text + index*2 - 2]` address and keeps `index` in `r4`; the
plain subscript form makes mwcc swap the register assignment of `index`,
`count` and `remaining`. The remaining initial state is assigned after the
initial zero-code guard to match the target's delayed `r6` clear.

## DEC-556 — Leave the three sdk_02005c80 asm-only M2-T827 bodies on the hard list

`func_02005d6c` (`OS_GetLockID`), `func_0200676c` (`OS_InitContext`) and
`func_020073c8` (`OSi_DisplayExContext` final-ROM) are `asm` bodies in the
pinned NitroSDK sources. The delinked originals contain CLZ, SP1P3 `bne/b`
workaround pairs, and CPSR `mrs`/`msr` plus a `bx` into the user handler.
mwccarm 2.0/sp1p5 has no CLZ or CPSR intrinsic (`__has_intrinsic` is false
for the probed CLZ spellings; `__clz`/`__builtin_clz`/`__mrs` compile to
external calls) and C for OS_InitContext emits predicated `subne`/`movne`/
`moveq` (108–112 bytes) instead of the 132-byte branch-pair target. Inline
assembly is forbidden, so all three stay linked from the delinked object
with typed prototypes in `include/libs/NitroSDK/sdk_02005c80.h`. See
`docs/functions/libs-nitrosdk-sdk-02005c80.md`.

## DEC-557 — Leave the two sdk_02005c80 exception asm bodies on the hard list

`func_020072a0` (`OSi_ExceptionHandler`) and `func_02007338` (`OSi_SetExContext`)
are `asm` bodies in the pinned NitroSDK `os_exception.c`. The delinked
originals contain SP1P3 `bne/b` pairs, `mrs`/`msr` of CPSR and SPSR, `stmdb ip!`
of the live exception frame, and a `bx ip` into an optional debugger hook.
`OSi_SetExContext` also reads that frame through incoming `ip`, which is not a
C argument. mwccarm 2.0/sp1p5 has no CPSR intrinsic (the same `__mrs`/`__get_CPSR`
probes recorded in DEC-556 lower to external calls) and never emits the
workaround branch pairs. Inline assembly is forbidden, so both stay linked from
the delinked object with typed prototypes in
`include/libs/NitroSDK/sdk_02005c80.h`. See
`docs/functions/libs-nitrosdk-sdk-02005c80.md`.

## DEC-558 — Leave OSi_AlarmHandler and OS_EnableInterrupts on the hard list

`func_020078fc` (`OSi_AlarmHandler`) and `func_02007a44` (`OS_EnableInterrupts`)
are `asm` bodies in the pinned NitroSDK `os_alarm.c` and `os_system.c`. The
alarm wrapper is `stmfd {r0, lr} / bl OSi_ArrangeTimer / ldmfd {r0, lr} / bx lr`;
a C void call becomes a 12-byte `ldr ip / bx ip` tail, and returning the unused
argument is a 20-byte `{r4, lr}` save. `OS_EnableInterrupts` is `mrs`/`bic`/`msr`
of CPSR bit 7; mwccarm 2.0/sp1p5 has no CPSR intrinsic (the `__get_CPSR`/`__mrs`
probes in DEC-556 emit external calls). Inline assembly is forbidden, so both
stay linked from the delink. See `docs/functions/libs-nitrosdk-sdk-02007444.md`.

## DEC-559 — Leave the four OS_system.c interrupt-mask helpers on the hard list

`func_02007a58` (`OS_DisableInterrupts`), `func_02007a6c` (`OS_RestoreInterrupts`),
`func_02007a84` (`OS_DisableInterrupts_IrqAndFiq`) and `func_02007a98`
(`OS_RestoreInterrupts_IrqAndFiq`) are `asm OSIntrMode` bodies in the pinned
NitroSDK `os_system.c`, the same file as `OS_EnableInterrupts` (`func_02007a44`,
DEC-558). The delinked originals are the SDK instruction sequences: disable
pairs `mrs`/`orr`/`msr`/`and`/`bx lr` (I bit 0x80 or I+F bits 0xc0, 20 bytes);
restore pairs `mrs`/`bic`/`orr`/`msr`/`and`/`bx lr` (24 bytes). mwccarm
2.0/sp1p5 has no CPSR intrinsic (the `__get_CPSR`/`__mrs` probes in DEC-556
emit external calls). Inline assembly is forbidden, so all four stay linked
from the delink with typed prototypes in
`include/libs/NitroSDK/sdk_02007444.h`. See
`docs/functions/libs-nitrosdk-sdk-02007444.md`.

## DEC-556 — Keep 02061a04's accumulator in one live range

`func_02061a04` accumulates one running total in `r8` while keeping `mode`,
`text` and `font` in `r4`/`r5`/`r6`, the `0xffff` constant in `r7` and the
packed high byte in `r9`. Under default lifetime splitting mwcc 2.0/sp1p5
splits the accumulator's live range and moves it to `r4`, shifting every
parameter and the constant register; scoping `opt_lifetimes off` to this
function keeps the single live range and reproduces the original allocation.
Each glyph advance is also held in a short local and added as
`total = total + advance; total = total + mode;` (selecting the target's
`add r0,r8,r0; add r8,r0,r4` operand order), with `u16` high/low temporaries
that preserve the `asr`/`and` sequence. The scope is restored immediately
after the function with `#pragma pop`, and no behavior changes.

## DEC-560 — Compile the movie open routine as C++ inside sdk_0208e1f0

`func_0208f328` calls the stream through slots +8 and +0xc with a vtable layout
(two destructor slots first). C function-pointer calls, in several shapes, left
register allocation different; a C++ class with virtual `seek`/`load` and an
inline `tell()` matches. The function sits between `#pragma cplusplus on` and
`reset` (the documented language switch, not an optimizer pragma); its earlier C
declaration keeps the unmangled symbol. Other routines keep the C method table.

Also required for matching: `unk_58`, `unk_5c` and `unk_60` in the work area are
volatile (spin waits and re-reads), `func_0208e9cc` sets +0x31 with a `switch`,
and `func_0208e1fc` holds 127.0f in a local so it is loaded before the call.

## DEC-561 — Use a void out-parameter slot helper in func_020c8ce0

`func_020c8ce0` maps a 16-bit battle slot ID with the signed rules
`id >= 100 ? id - 100 : id - 1` while keeping the slot in r7, the resource
index in r8 and the battle byte offset in r9. A value-returning inline helper
rotates those three registers, and a plain `(u16)` comparison against 100 is
unsigned. `static inline void Unk0c855cSetSlot(s32 *out, int id)` assigns
`id = (u16)id` and writes the result through `out`; calling it with
`(u16)((word << 16) >> 16)` emits the two 16-bit extractions, the signed
`subge`/`sublt` pair and the original register allocation. See
`docs/functions/game-unit-020c855c.md`.
