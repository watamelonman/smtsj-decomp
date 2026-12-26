# CRI 02085b80 helpers

M2-T710 implements eight ARM functions; all eight match at 100% in objdiff.
Names remain neutral because the instructions establish field behavior, but do
not establish the original API names. A public/known-source search for CRI ADX
Nintendo DS code found no matching source; implementation follows the original
ARM9 instructions and symbol relocations instead.

The private borrowed record view has stride 0x90. `data_02175584` contains eight
records. No helper allocates or retains caller storage. No module boundary
changes are introduced.

| Function | Instruction evidence and contract |
| --- | --- |
| `func_02085bd4` | Single `bx lr`: argument-free no-op hook. |
| `func_02085bd8` | Eight `strh` writes at record +0x2c, advancing by 0x90; accepts a halfword setting. |
| `func_02085bfc` | Sets signed halfword +0x26 and resets +0x28 to eight; null selects all eight pool records, otherwise updates one borrowed record. |
| `func_02085c40` | `ldrsh` at +0x26 returns a signed setting from a valid borrowed record. |
| `func_02085d2c` | Null/zero +0 guard returns; otherwise calls 02086070, releases embedded +0x34 through 0202a968, then clears +0x30 and the +0 halfword. |
| `func_02086058` | Calls 02085d5c on the record, then 0202ab30 on its embedded +0x34 context, returning the latter result. |
| `func_020860d4` | Saves halfword IME at 0x04000208, disables it, copies +0x1e/+0x1c to caller-owned halfword outputs, reads IME and restores it. Record and outputs must be valid. |
| `func_02086108` | Saves/disables halfword IME, subtracts the count from +0x1e and adds it to +0x1c with halfword truncation, reads IME and restores it. Record must be valid. |

## Validation

The original-object comparison is the acceptance test for this card; no new
behavioral tests are required. Halfword parameter types avoid compiler-added
loop conversion instructions. Local declaration order reproduces the original
loop register allocation without assembly or special-case behavior.

## Hard list

None of the eight requested functions remain unmatched. Other functions in this
translation unit stay supplied by the delinked object, as specified by the card.
