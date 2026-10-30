# libs/NitroSDK/sdk_02000d60

## Source evidence and contract

The target routines are the matrix helpers in pret/pokediamond:

- [FX_mtx22.c](https://github.com/pret/pokediamond/blob/master/arm9/lib/NitroSDK/src/FX_mtx22.c)
- [FX_mtx33.c](https://github.com/pret/pokediamond/blob/master/arm9/lib/NitroSDK/src/FX_mtx33.c)
- [FX_mtx43.c](https://github.com/pret/pokediamond/blob/master/arm9/lib/NitroSDK/src/FX_mtx43.c)

The reference implements all eight requested routines in assembly. Their
instruction sequences establish their identities, including the Q12 unit
constant 4096, rotation sign conventions and matrix dimensions. Existing linker
names are retained. The C implementations use caller-owned, word-aligned s32
matrix storage and caller-supplied Q12 sine/cosine; they allocate nothing.
Rotation callers must supply a sine whose negation is representable in s32.
The two retained functions are Thumb, as marked in the symbol configuration.

| Function | Known SDK identity and behavior | Result |
| --- | --- | --- |
| `func_02000d60` | `MTX_Identity22_`: write four Q12 entries forming a 2x2 identity. | Delink; hard list |
| `func_02000d78` | `MTX_Rot22_`: write `{cos, sin, -sin, cos}` to four entries. | 100% |
| `func_02000ddc` | `MTX_Identity33_`: write a nine-entry Q12 identity. | Delink; hard list |
| `func_02000ec0` | `MTX_RotX33_`: write a nine-entry Q12 X-axis rotation, with sine at entry 5 and negative sine at entry 7. | 100% |
| `func_02000edc` | `MTX_RotY33_`: write a nine-entry Q12 Y-axis rotation, with sine at entry 6 and negative sine at entry 2. | Delink; hard list |
| `func_02000ef8` | `MTX_RotZ33_`: write a nine-entry Q12 Z-axis rotation, with sine at entry 1 and negative sine at entry 3. | Delink; hard list |
| `func_02000f8c` | `MTX_Identity43_`: write a twelve-entry Q12 affine identity, including zero translation. | Delink; hard list |
| `func_02000fb4` | `MTX_Copy43To44_`: expand four three-entry rows into four four-entry rows, appending 0, 0, 0, 4096. | Delink; hard list |

## Matching attempts and hard list

The original object is the instruction oracle; this card requires no new tests.
Direct scalar assignments reproduced `func_02000d78`. Splitting chained zero
assignments into ascending stores made `func_02000ec0` identical as well.
No assembly from the reference is included in C.

The six functions below remain available for human decomp.me investigation via
`tools/decompme.py`; their attempted nonmatching definitions were removed.
Incomplete TUs already link from the original delink, so no assembly stubs or
configuration changes are needed.

- `func_02000d60`: scalar identity stores reached 51.33%; pair-struct copies
  introduced constant-pool loads instead of the original two writeback stores.
- `func_02000ddc`: scalar identity stores reached 32.78%; pair-struct copies
  introduced stack temporaries and constant-pool loads instead of paired stores.
- `func_02000edc`: ascending stores reached 68.50%. Reordering the negative
  sine and diagonal assignments still reused r2 for zero instead of r3 and
  scheduled the negation/diagonal differently from the original.
- `func_02000ef8`: scalar stores reached 17.83%. Pair-struct row copies
  introduced temporaries rather than the target's Thumb writeback stores.
- `func_02000f8c`: scalar stores reached 8%; pair-struct copies did not reproduce
  the six paired writeback stores and introduced constant-pool materialization.
- `func_02000fb4`: scalar row expansion and triple-to-quadruple struct copies
  both reached 0%; neither reproduced the repeated three-register loads and
  four-register stores with r12 holding the homogeneous column value.

## Attempt 2: unresolved reviewer requirement

**This task remains incomplete: only two of the eight functions match.** The
reviewer requires all eight matches or explicit task-owner acceptance of partial
completion. No such acceptance has been obtained. The passing match gate checks
retained C definitions only; it cannot establish completion of this card.

The public references above were checked again against the delinked object.
They implement the requested helpers as assembly, including the exact multiple
register transfers, rather than providing matching portable C.

Additional C-only experiments with the configured mwccarm 2.0/sp1p5 compiler:

- `func_02000d60`, `func_02000ddc`, `func_02000f8c`: packed `u64` writes,
  incrementing the destination after each pair, still produced individual word
  stores. Pair aggregates with scalarization/decomposition disabled and aggregate
  recomposition enabled added stack storage rather than matching writeback stores.
- `func_02000edc`: tested 1,260 dependency-valid orderings of the cosine stores,
  zero stores, negative-sine calculation, unit calculation and final three
  stores; repeated with propagation disabled. Also tested combinations of
  scheduling, propagation, lifetime, common-subexpression, dead-assignment and
  aggregate optimization settings. None matched. The target keeps zero in r3,
  negates sine into r2 and materializes the unit before its final three stores;
  the tested C forms changed register allocation and instruction order.
- `func_02000ef8`: incrementing scalar destination writes still produced fixed
  offset stores instead of the original three Thumb writeback instructions.
- `func_02000fb4`: a reused four-word row aggregate populated from successive
  three-word source rows generated stack temporaries, individual source loads
  and stack-to-destination copies, rather than direct three-register loads and
  four-register stores with the last column in r12.

Nonmatching candidates were removed. All six entries remain on the hard list
above; this records investigation, not resolution of the review rejection.

## Local validation

`python3 tools/match_gate.py` passes, including both retained definitions at
100%. Its Ninja build succeeds. `python3 tools/anticheat.py` passes; the
unittest suite passes all nine tests; `python3 tools/checksum.py` reports all
artifacts byte-identical to the original. The checksum validates the existing
delink linkage; it does not claim the six omitted definitions were matched.

## Attempt 3: blocking requirement remains unresolved

No additional matching definitions were found. The six missing definitions still
block the eight-function acceptance criterion; no task-owner approval for partial
completion has been received.

Two additional C formulations were compiled in temporary files with the configured
compiler and inspected against the original object:

- A volatile destination for `MTX_RotY33_` preserved the requested store order,
  but still assigned zero to r2 instead of r3 and deferred negation and unit
  materialization until after the sine store. It did not match. Volatile was
  only an experiment; ordinary matrix storage has no volatile contract.
- For `MTX_Copy43To44_`, copying each three-word row directly through a nested
  row structure avoided the earlier stack aggregate. It produced three-register
  loads and stores, but separate homogeneous-column stores, extra pointer
  arithmetic, and a different prologue. It still did not produce the target's
  four-register stores. A two-word identity aggregate initialization also
  continued to load constants from a pool instead of immediate registers.

These experiments were not retained in production. The handwritten assembly
reference is evidence for behavior, not a permitted implementation under the
card's C-only rules. The six hard-list entries above remain unresolved, and a
passing retained-definition match gate must not be interpreted as eight matches.

## Follow-up investigation for the missing-definition rejection

Rechecked `pret/pokediamond`'s `FX_mtx33.c` and disassembled the local
delinked object. The reference explicitly declares the identity and rotation
helpers as `asm void`; it supplies behavioral evidence but no permitted matching
C implementation.

Compiled additional temporary C candidates using the configured build flags:

- Returning two-word aggregates from an inline constructor for the three
  identity helpers produced individual stores and 16-, 32-, and 48-byte stack
  frames respectively, rather than the original paired writeback stores.
- Returning an expanded four-word row from an inline helper for the 43-to-44
  conversion produced a 112-byte stack frame and aggregate copies through stack
  memory rather than direct source-to-destination register transfers.
- Unsigned sine/cosine and unsigned negation for the Y rotation still reused
  r2 for zero and negated sine in r1; the target uses r3 and r2 respectively.
- Using the inline pair constructor for the Z rotation produced a 16-byte
  stack frame and scalar stores rather than its three writeback instructions.

None of these candidates was retained. The six hard-list entries remain
unresolved; this follow-up does not satisfy the reviewer requirement.
Local validation was rerun: the match gate's Ninja build succeeds, both retained
target definitions report 100%, anticheat passes, all nine unit tests pass, and
checksum reports all artifacts byte-identical. The report has no match percentage
for each of the six missing target definitions, so those gate results do not
establish task completion.

## Final-attempt register-hint investigation

Re-fetched the public `FX_mtx33.c` reference and compared the local original
object again. Tested 128 temporary C variants of the missing Y rotation:
all combinations of `register` on the three parameters and the zero,
negative-sine and Q12-unit locals, with two final sine-store orderings.
The configured compiler reduced these to two distinct 14-instruction
sequences. Neither was byte-identical to `func_02000edc`; register hints
did not resolve the allocation and scheduling difference. No experimental
code was retained.

The reviewer blocker remains open for all six hard-list functions. No scope
revision has been granted, and this task must not be marked complete.
