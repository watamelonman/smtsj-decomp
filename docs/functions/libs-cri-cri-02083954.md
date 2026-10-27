# CRI unit 02083954 — M2-T519, M2-T520, M2-T521

This translation unit implements the twenty-four functions assigned by M2-T519,
M2-T520 and M2-T521. A public-source search for Nintendo DS CRI/ADX middleware
found format tooling (including https://github.com/Youjose/CriCodecs) but no
matching runtime source, so the implementation follows the original ARM
instructions. The configured `func_` symbols are retained because the
middleware API names are not established. The remainder of the unit stays
linked from the delinked original.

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

## M2-T521 ADX player state forwarders and block getter

Seven of the eight are 12-byte interworking tail thunks (`ldr ip`, `bx ip`,
then the target word) to the player state setters/queries at the start of
`cri_02084384`. The parameter lists come from the registers each target reads
and from the argument setup at the recorded call sites. The player object
layout is still not recovered here, so the object stays `void *object`; the
field offsets each target touches are recorded in the table.

| Function | Target and evidence |
| --- | --- |
| `func_020839f0` | Tail thunk to `02085058(void *object, s32 value)`. The target compares the value with `0x7fd8`, `0x2ff1`, `0x4fe7` and neighbours, derives a status byte at object+7 and forwards the value to each child at object+0x20. Caller 02080278 loads the player object from record+12 into r0 and a word into r1; the result is unused. |
| `func_020839fc` | Tail thunk to `02085144(void *object, s32 value)`. The target clamps the value's low halfword to [-999, 0], stores it at object+0x18 and forwards the clamp to each child. Caller 0207f27c passes record+12 in r0 and a signed halfword sum in r1; the result is unused. |
| `func_02083a08` | Tail thunk to `020851a8(void *object, s32 index, s32 value)`. The target bounds-checks the index against the signed byte at object+2, clamps the value to [-15, 15] and stores it at object+0x1a+index*2. Caller 0207f1f0 passes record+12 in r0, an index in r1 and zero in r2; the result is unused. |
| `func_02083a14` | Tail thunk to `02085238(void *object, s32 value)`, which stores the value as a halfword at object+0xe when the object is non-null. Caller 0208026c passes record+12 in r0 and the result of `0207d7b0` in r1; the result is unused. |
| `func_02083a20` | Tail thunk to `02085244(void *object)`, which sets bit 2 of the byte at object+1 when the object is non-null. Caller 02080534 passes only record+12, so the flag update is the whole contract. |
| `func_02083a2c` | Tail thunk to `02085258(void *object)`, which returns whether bit 3 of the byte at object+1 is set. Caller 0207f57c passes only record+12 and discards the result; the wrapper returns it unchanged so the target's query contract is preserved. |
| `func_02083a38` | Tail thunk to `02085270(void *object, s32 value)`. The target rewrites bit 3 of the byte at object+1 under the `0207ae14`/`0207ae20` critical section and calls `020848d8` to switch player start/stop when the state byte at object+6 is 2. Caller 0207f528 loads record+12 in r0 and forwards its own r1. |
| `func_02083a78` | `ldr r0, [pc]; bx lr` returning `data_021470e8`: the first word of that block is the function pointer `02083c9c` (relocation from 0x021470e8). Function 020831c8 registers this provider with `02082818`, which invokes it through a function pointer with the descriptor at `data_02147058` in r0; the body reads no argument, so the wrapper takes none. |

## Validation

All M2-T519, M2-T520 and M2-T521 definitions match their delinked targets at
100% in objdiff, and the checksum gate verifies the image built with this
partial TU still delinked, as required by the card. The anticheat and unittest
gates pass. No new behavioral tests are required by the card: instruction
matching is the acceptance check for these forwarding and field-read
operations.

## Hard functions

None; all functions assigned by M2-T519, M2-T520 and M2-T521 are implemented.
