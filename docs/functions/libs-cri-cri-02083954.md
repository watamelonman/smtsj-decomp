# CRI unit 02083954 — M2-T519

This translation unit implements the eight functions assigned by M2-T519.
A public-source search for Nintendo DS CRI/ADX middleware found format tooling
(including https://github.com/Youjose/CriCodecs) but no matching runtime source,
so the implementation follows the original ARM instructions. The configured
`func_` symbols are retained because the middleware API names are not
established. The remainder of the unit stays linked from the delinked original.

| Function | Instruction evidence and contract |
| --- | --- |
| `func_02083954` | `ldr ip; bx ip; .word 020843a8`: tail thunk to the setup routine that initializes the `021750f0` state, clears a 324-byte block at `021750f4` and calls `02085b80`. Caller 0207c544 passes no arguments. |
| `func_02083960` | `ldr ip; bx ip; .word 02084444`: tail thunk to the teardown routine that decrements the `021750f0` reference count and releases four 72-byte rows when it reaches zero. Caller 0207c674 passes no arguments. |
| `func_0208396c` | `ldr ip; bx ip; .word 0208439c`, whose own thunk targets `02085350`; that function stores r0/r1 at `02175238`/+4. Caller 0207c558 loads a pointer into r0 and zero into r1, so the two words are declared by their forwarding role only. |
| `func_02083a44` | `bx lr` only: a verified no-op. Caller 02080290 leaves r0/r1 populated but the body reads neither. The two parameters describe that call contract and are explicitly discarded. |
| `func_02083a48` | `mov r0, #0; bx lr`: returns zero unconditionally. Caller 0208030c passes the same two words as `func_02083a44` and stores the result. |
| `func_02083d9c` | `ldr r0, [r0, #92]; bx lr`: reads and returns the state word at +0x5c. The 02083d38 dispatcher calls it for command 300 with its caller word in r0. |
| `func_02084308` | `mov r0, #0; bx lr`: returns zero for dispatcher command 200 (02083d7c) without reading state. |
| `func_02084310` | `ldr r0, [r0, #104]; bx lr`: reads and returns the state word at +0x68. The same 02083d38 dispatcher calls it for command 201. |

The private state prefix exposes only the two observed read offsets, +0x5c and
+0x68; the words between them remain opaque padding. No allocation or ownership
transfer occurs in these accessors; the two thunks forward the caller's words
unchanged.

## Validation

All eight definitions match their delinked targets at 100% in objdiff, and the
checksum gate verifies the image built with this partial TU still delinked, as
required by the card. The anticheat and unittest gates pass. No new behavioral
tests are required by the card: instruction matching is the acceptance check for
these forwarding and field-read operations.

## Hard functions

None; all functions assigned by M2-T519 are implemented.
