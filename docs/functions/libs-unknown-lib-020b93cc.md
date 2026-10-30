# lib_020b93cc — script command wrappers

## Evidence and provenance

Public-source searches for this address and NitroSDK script wrappers, repeated
for M2-T092, found no
matching implementation. The original ARM calls game-local `func_0203ac00`,
`func_020b8b38`, and `Unk03aae8_Unk_03acf4`; no SDK identity is established.
The reconstruction therefore uses direct instruction and relocation evidence from
`build/delinks/libs/unknown/lib_020b93cc.o`, retaining neutral `func_` symbols.

All thirteen functions take no caller arguments and return integer 1 after writing
the dispatch result to the active script. `Unk03aae8_Unk_03acf4` clears the active
script's byte at offset 0x3b and stores the result word at offset 0xa8 (see
`src/game/unit_0203aae8.c`). Command meanings remain unknown.

## Function entries

| Function | Original bytes | Observed contract |
| --- | ---: | --- |
| `func_020b93cc` | 44 | Read operand index 0; dispatch `(38, operand, 0, 0)`; store result; return 1. |
| `func_020b93f8` | 44 | Read operand index 0; dispatch `(39, operand, 0, 0)`; store result; return 1. |
| `func_020b9424` | 44 | Read operand index 0; dispatch `(40, operand, 0, 0)`; store result; return 1. |
| `func_020b9450` | 44 | Read operand index 0; dispatch `(41, operand, 0, 0)`; store result; return 1. |
| `func_020b947c` | 44 | Read operand index 0; dispatch `(42, operand, 0, 0)`; store result; return 1. |
| `func_020b94a8` | 44 | Read operand index 0; dispatch `(43, operand, 0, 0)`; store result; return 1. |
| `func_020b94d4` | 44 | Read operand index 0; dispatch `(44, operand, 0, 0)`; store result; return 1. |
| `func_020b9500` | 44 | Read operand index 0; dispatch `(45, operand, 0, 0)`; store result; return 1. |
| `func_020b952c` | 44 | Read operand index 0; dispatch `(46, operand, 0, 0)`; store result; return 1. |
| `func_020b9558` | 36 | Dispatch `(47, 0, 0, 0)`; store result; return 1. |
| `func_020b957c` | 36 | Dispatch `(48, 0, 0, 0)`; store result; return 1. |
| `func_020b95a0` | 36 | Dispatch `(49, 0, 0, 0)`; store result; return 1. |
| `func_020b95c4` | 44 | Read operand index 0; dispatch `(50, operand, 0, 0)`; store result; return 1. |

For the operand wrappers, the original first calls `func_0203ac00(0)`, moves its
return to r1, sets r2/r3 to zero and r0 to the command, then calls the dispatcher
and result setter. The zero-argument wrappers instead zero r1/r2/r3 directly.
Both forms finish with `mov r0, #1` and the return.

## Validation

`python3 tools/match_gate.py` reports all thirteen C functions at 100%.
`python3 tools/anticheat.py` passes; the unittest gate passes all tests.
`python3 tools/checksum.py` builds successfully and reports all artifacts
byte-identical to the original. No new tests are required by this card.

## Scope and hard list

No hard functions among the thirteen implemented functions (M2-T091 and M2-T092). Other functions in this delink
are outside this card and remain supplied by the original object. The TU remains
incomplete in the human-owned delink configuration, as required by the card.
