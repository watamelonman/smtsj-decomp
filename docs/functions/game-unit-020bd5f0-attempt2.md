# M1-T1140 attempt 2: measured scratch results

These are experiments, **not matched production implementations**. The original
delink remains active for all five functions. Each body was reconstructed from
the ARM instructions, compiled with MWCC 2.0/sp1p5 using the project flags, and
compared against `build/delinks/src/game/unit_020bd5f0.o`. No assembly or
instruction data is embedded in the candidates.

The complete candidate bodies and the shared context live in the dedicated
scratch artifact
[game-unit-020bd5f0-candidates.md](game-unit-020bd5f0-candidates.md). This page
keeps only the measured differences and the source-level experiments that were
tried, so the evidence stays reviewable without a second copy of every body.

Compare a reconstructed temporary file with:

```sh
python3 tools/hand/cmp.py func_020c6888 /tmp/candidate.c
./objdiff-cli diff -1 build/delinks/src/game/unit_020bd5f0.o -2 /tmp/handwork/c/t.o func_020c6888 -o /tmp/candidate-diff.json
```

Substitute the selected function name for each command. `cmp.py` tests exact
instructions and relocation targets; the objdiff percentage alone does not
prove equality.

## func_020c6888: 2,588 bytes, objdiff 99.659966%

The initial complete candidate was 2,532 bytes. Splitting message-4 values 1
and 2 into separate arms gave 2,576 bytes. The outgoing kind-6 provider actually
receives a third pointer argument in r2; supplying `&next` preserved its mask
stores and restored the original 2,588-byte size. Explicit selector branches
and the unsigned-byte `+253` classification then matched all but two words.

The best candidate differs only at offsets +0x7b8/+0x7bc: the ROM computes its
selected-id address before loading the output object, whereas MWCC loads the
output object first. Both orders produce the same arguments, but they fail exact
matching. Trials using an explicit selected-id pointer, pointer addition,
byte-offset address arithmetic, signed/unsigned index fields and casts,
volatile output loads, borrowed text/byte/word pointer types, scalar provider
parameter types, inline submission wrappers with reordered parameters, and
moving the collector definition after the dispatcher retained this swap or
introduced further differences. Nothing from those trials is installed.

## func_020bf240: 2,972 bytes, objdiff 99.45491%

The first complete body was 3,028 bytes (95.55855%). Accessing the transition
banks at +0x70/+0x84 before indexing removed twelve unnecessary index additions;
indexing the signed mapping at +0x353 avoided two further subtractions. Moving
the selected-row read before the state-7 test and preserving the pointer
addition order in the state-12 lookup reproduced those instruction sequences.
The resulting body has the original 552-byte stack frame and 2,972-byte size.

Remaining differences are in the state-8 arm near +0x440: the global-pointer
load, global-word load, state store and fade-byte store are scheduled/allocated
differently. Trials covered local global pointers versus local saved words,
initialization before/between/after the state/fade assignments, array globals of
byte/word/signed-word/pointer types, and volatile combinations for those three
accesses. None reproduced the original sequence. The descriptor branches,
selection restoration and final twelve-record cache loop otherwise compare
instruction-for-instruction, including their relocation targets.

## func_020c5094: 3,328 bytes, objdiff 98.30605%

The complete switch covers states 1..5, 8..12 and 14..20 plus the unconditional
countdown and subobject update. The float division, inclusive 64-entry search,
resource-slot operations, temporary halfword buffers, selection restoration and
fade saturation are implemented. It compiles with a 724-byte local stack frame;
the ROM reserves 768 bytes and also pushes r3 for alignment.

The original keeps eleven four-byte setter temporaries at sp+0..40; the value
setter used here eliminates them. For example, state 2's slot-7 values 2 and 4
are separately stored at sp+40 and sp+36 in the original, then copied into the
outgoing descriptor. The candidate only writes the descriptor. A second full
compile replaced each constant-valued setter with a typed `const u32 *` setter
fed by its own initialized local; MWCC still eliminated the locals and produced
the same 3,328-byte body and 98.30605% result. This accounts for the 44-byte
frame and body-size differences and shifts every descriptor and halfword-buffer
offset. The float-transition and restoration instruction sequences agree after
accounting for offsets. A human scratch should first recover the setter's
address-escape contract; adding unused padding or stores would conceal rather
than resolve that missing source-level contract.

## func_020c0d48: 1,740 bytes, one scheduler swap

A full body with the local value slot at sp+4, the preload getter and all
sixteen-slot outgoing descriptors matches the ROM's 435 instructions except for
one adjacent pair in the kind-6 arm. The ROM stores `p->unk_000c = 37` before
materialising `&tmp`; MWCC emits the address first. Tried: a `static inline`
getter in early-return, found-flag, ternary and nested forms; a non-static
`inline` getter; a one-element array for the value; a non-inline `static` getter;
grouping the value in a local struct; explicit address locals, pointer and
comma-expression forms, statement blocks and labels; volatile loads/stores; and
every `opt_*` pragma in both on/off states. The swap persists, so the draft is
not installed. The near body is in the candidates artifact.

## func_020c5dc0: 2,528 bytes, objdiff 99.80%

The kind-3 drawing callback draft reached the correct size with 21 register
differences in the visible-row loop: the ROM uses r7 for the index and r4/r5/r6
for the row pointer and text coordinates; MWCC assigns r4 to the index and
r5/r6/r7 to those derived values. Trials covered signed and unsigned counters
and coordinates, explicit row pointers and coordinate accumulators, loop forms,
local scopes and declaration order. A typed twelve-byte row array eliminated an
extra induction variable; a signed visible-count local matched the scrollbar
register allocation. Assembly review also corrected two boundaries in the
inherited draft: the rendering reset after the optional selector-22 icons is
unconditional, and only the brightness call is conditional on the message
position being nonnegative. The message text itself is still drawn. The first
complete draft is in the candidates artifact; the later loop-form trial output
was not retained.
