# CRI unit 02083954 — M2-T519, M2-T520

This translation unit implements the sixteen functions assigned by M2-T519 and
M2-T520. A public-source search for Nintendo DS CRI/ADX middleware found format
tooling (including https://github.com/Youjose/CriCodecs) but no matching runtime
source, so the implementation follows the original ARM instructions. The
configured `func_` symbols are retained because the middleware API names are not
established. The remainder of the unit stays linked from the delinked original.

## M2-T519 accessors and helpers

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

## M2-T520 ADX player forwarders

All eight are 12-byte interworking tail thunks: `ldr ip, [pc]`, `bx ip`, then
the target word. The parameter lists come from the registers each target reads
and from the argument setup at the recorded call sites; the player object layout
is not yet recovered, so those parameters stay `void *object`.

| Function | Target and evidence |
| --- | --- |
| `func_02083978` | Tail thunk to `020844dc`. Target reads r0 as a word array (`ldr r1, [r0, r2, lsl #2]`), r1 as the entry count and r2 as a value; caller 0207ea10 passes `record+24`, the count and an `mla`-computed word, and 0207ea18 stores the result, so it returns `s32`. |
| `func_0208399c` | Tail thunk to `020847d0`, a player start/state switch that returns void. Callers 0207ef34, 02080318 and 02080588 load the player object from record+12 and pass command 0 or 1. |
| `func_020839a8` | Tail thunk to `020848d8`, the matching player stop/pause switch (void). Callers 0207ef40 and 020803f8 use the same object/command contract as `func_0208399c`. |
| `func_020839b4` | Tail thunk to `020849c8`, which queries the stream object at player+32. Callers 02080390 and 020805ac pass only the object; 020805b4 stores the result, so it returns `s32`. |
| `func_020839c0` | Tail thunk to `020849e4`, the second stream-object query. Caller 0208039c passes only the object and 020803a8 compares the result, so it returns `s32`. |
| `func_020839cc` | Tail thunk to `02084a00`, which returns the player state byte at +6 (or -1 for null). Caller 020805bc compares the result with 2, so it returns `s32`. |
| `func_020839d8` | Tail thunk to `02085014`, which walks the four 72-byte rows at 021750f4 and releases state-1 rows. Caller 0207f3bc passes nothing; target returns void. |
| `func_020839e4` | Tail thunk to `0208504c`, which stores the low byte of r1 at object+3 when the object is non-null. Caller 02080284 passes the object from 02080270 and the value in r1; target returns void. |

## Validation

All eight definitions match their delinked targets at 100% in objdiff, and the
checksum gate verifies the image built with this partial TU still delinked, as
required by the card. The anticheat and unittest gates pass. No new behavioral
tests are required by the card: instruction matching is the acceptance check for
these forwarding and field-read operations.

## Hard functions

None; all functions assigned by M2-T519 and M2-T520 are implemented.
