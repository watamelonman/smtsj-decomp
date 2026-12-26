# NitroSDK matrix helpers (0x02000d60)

Six of the twelve requested functions match the original ARM/Thumb
instructions at **100%** in objdiff using mwccarm 2.0/sp1p5. Six functions are
on the hard list below and continue to link from the delinked object. The
original `func_` linker names are retained for objdiff and linking. This TU
stays linked from the delink until a human marks it `complete`.

## Public source evidence

The routines are transcribed in pret/pokediamond:

- [FX_mtx22.c](https://github.com/pret/pokediamond/blob/master/arm9/lib/NitroSDK/src/FX_mtx22.c)
- [FX_mtx33.c](https://github.com/pret/pokediamond/blob/master/arm9/lib/NitroSDK/src/FX_mtx33.c)
- [FX_mtx43.c](https://github.com/pret/pokediamond/blob/master/arm9/lib/NitroSDK/src/FX_mtx43.c)

Those references declare the rotation and identity helpers as `asm void`; they
give the exact instruction sequence and the matrix layout but no portable C
source. The public references also contain portable C for the scale-apply
and vector-multiply helpers, which compile unchanged to the original
instructions here. The Q12 unit is 4096. Matrix storage is caller-owned and
word-aligned; all helpers take caller-supplied Q12 values and allocate nothing.
The symbols at 0x02000d78, 0x02000ec0, 0x02000edc and 0x02000ef8 are Thumb;
the others are ARM, as recorded in `config/arm9/symbols.txt`.

## Function entries

| Original symbol | SDK identity and contract | Match |
| --- | --- | --- |
| `func_02000d60` | `MTX_Identity22_`: write the four Q12 entries of a 2x2 identity (`4096, 0, 0, 4096`). | hard list |
| `func_02000d78` | `MTX_Rot22_`: write `{cos, sin, -sin, cos}` to four entries. | 100% (12 bytes) |
| `func_02000d84` | `MTX_ScaleApply22`: scale source row 0 by `x` and row 1 by `y`, truncating each signed 64-bit Q12 product. Source and destination may alias. | 100% (88 bytes) |
| `func_02000ddc` | `MTX_Identity33_`: write the nine Q12 entries of a 3x3 identity, with entry 8 stored first. | hard list |
| `func_02000e00` | `MTX_ScaleApply33`: scale source rows 0/1/2 by `x`/`y`/`z`, truncating each signed 64-bit Q12 product. Source and destination may alias. | 100% (192 bytes) |
| `func_02000ec0` | `MTX_RotX33_`: 3x3 X-axis rotation; sine at entry 5, negative sine at entry 7 and unit at entry 0. | 100% (28 bytes) |
| `func_02000edc` | `MTX_RotY33_`: 3x3 Y-axis rotation; cosine at entries 0 and 8, sine at entry 6, negative sine at entry 2 and unit at entry 4. | hard list |
| `func_02000ef8` | `MTX_RotZ33_`: 3x3 Z-axis rotation; cosine at entries 0 and 4, sine at entry 1, negative sine at entry 3 and unit at entry 8. | hard list |
| `func_02000f10` | `MTX_MultVec33`: multiply a Q12 vector by a 3x3 matrix, truncating each three-term 64-bit sum by 12. Input and output may alias. | 100% (124 bytes) |
| `func_02000f8c` | `MTX_Identity43_`: write the twelve Q12 entries of a 4x3 identity (three columns per row). | hard list |
| `func_02000fb4` | `MTX_Copy43To44_`: expand four three-entry rows into four four-entry rows, appending `0, 0, 0, 4096`; `src` is the first argument and `dst` the second. | hard list |
| `func_02000fe8` | `MTX_ScaleApply43`: scale the upper 3x3 block through `func_02000e00` and copy entries 9..11 unchanged. Source and destination may alias. | 100% (52 bytes) |

## Hard list

| Function | Best result | What was tried |
| --- | --- | --- |
| `func_02000d60` | No matching C body; the delink supplies it. | The target needs two `stmia r0!` stores of register pairs built from immediates. Scalar assignments, pair locals, compound literals, `u64` stores, local aggregates and static-const copies all produced scalar `str`, a pool load plus `ldm/stm`, or stack copies. The pair compound literals compiled to 44 bytes instead of 24 with mwccarm 2.0/sp1p5. |
| `func_02000ddc` | No matching C body; the delink supplies it. | Same paired-writeback issue as `func_02000d60`, plus the original stores entry 8 before the four pairs. Scalar and pair-aggregate attempts changed the store order and used scalar stores or stack temporaries. |
| `func_02000edc` | Closest C body has the same operations but differs in register colouring and schedule. | The original keeps sine in r1, negates it into r2 after the cosine stores, uses r3 for zero and the unit, and stores sine after materialising the unit. Store-order permutations, local variables and register hints were tried; all compiler 2.0 service packs produce the same two alternative schedules, neither byte-identical. |
| `func_02000ef8` | No matching C body; the delink supplies it. | The target mixes a one-register `stmia r0!` with two-register `stmia` pairs and a scalar tail. C scalar stores never merge into Thumb writeback stores; pair-struct copies added stack temporaries and scalar stores. |
| `func_02000f8c` | No matching C body; the delink supplies it. | Six two-register `stmia` pairs from immediates. Scalar stores, pair aggregates and local copies did not reproduce the writeback pairs and introduced pool loads or stack frames. |
| `func_02000fb4` | No matching C body; the delink supplies it. | The target copies each three-word row with `ldm r0!` and stores four words with `stmia r1!`, using r12 for the homogeneous column. Row structs, pointer-increment loops and a 4x3-to-4x4 aggregate produced non-writeback `ldm/stm` plus separate stores and extra address arithmetic. |

The six hard-list functions are handwritten assembly in the public reference;
the delinked object is the instruction oracle. A decomp.me scratch
(`tools/decompme.py`, platform `nds_arm9`) can focus on the exact register
allocation and writeback-store selection for these entries.

### Additional compiler checks

With the project flags, two and three iterations of a loop assigning pairs
of Q12 entries produced 96 and 88 bytes for the 3x3 and 4x3 identities,
respectively. A loop assigning widened rows with a separate final row
produced 124 bytes for the copy. For the Z rotation, incrementing the
destination after each of the first five assignments still produced
offset stores (28 bytes). The Y rotation reached 28 bytes, but the compiler
reused the cosine register for zero and negated sine in place. Varying
which stores used volatile access did not recover the target sequence.

## Validation

The original object provides the executable reference in place of new unit
tests (the card sets `tests_required = false`). The match gate verifies the six
compiled bodies at 100%; the checksum gate verifies that the linked image is
still byte-identical, and the anticheat and unit-test gates pass. No assembly,
asm includes, byte blobs or optimizer pragmas are used in the retained C.
