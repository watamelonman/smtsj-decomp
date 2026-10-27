# CRI unit 02083954 — M2-T519, M2-T520, M2-T521, M2-T522, M2-T523

This translation unit implements the forty functions assigned by M2-T519,
M2-T520, M2-T521, M2-T522 and M2-T523. A public-source search for Nintendo DS
CRI/ADX middleware found format tooling (including
https://github.com/Youjose/CriCodecs) but no matching runtime source, so the
implementation follows the original ARM instructions. The configured `func_`
symbols are retained because the middleware API names are not established. The
remainder of the unit stays linked from the delinked original.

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

## M2-T522 NITROCI request error, state and query helpers

These eight functions operate on the request record published through the
operation table at `data_021470e8` (entries `0x21470ec` through `0x2147120`).
The error strings in `data_02147260`..`data_02147380` are NITROCI messages
(for example `E0092912:handl is null.`), so the record is the NITROCI request
object already seen by the `02083d38` dispatcher.

| Function | Instruction evidence and contract |
| --- | --- |
| `func_02083984` | `push {r4,lr}; mov r4,r0; bl 020847cc; mov r0,r4; bl 02084720`. Target 020847cc is a lone `bx lr` no-op; 02084720 stops the player and clears its state. Caller 0207ebcc loads the player from record+12 into r0 and clears that slot first, so the object is forwarded to both operations. |
| `func_02083a50` | Reads the callback pair at `data_021749b8`+0x728/+0x72c, returns when the callback is null, and otherwise calls it with r0 = the +0x72c user word, r1 = the caller's message and r2 = the caller's code. Error sites pass a literal message; the read-validation paths preserve the non-null handle word as their code. |
| `func_02083c6c` | Loads the record state at +0x50; when it is 1 calls `02083b70(object)`, then reloads +0x50 and when it is 2 calls `02083be8(object)`. The reload matters because the first step can change the state. Caller 02083cb8 walks the ten 132-byte entries at `data_021749b8`. |
| `func_02083cd4` | `ldr r2, =data_021749b8; str r0, [r2, #0x728]; str r1, [r2, #0x72c]`: installs the error callback and its user word read by `func_02083a50`. The `0x21470ec` table entry points here. |
| `func_02084098` | Null-safe getter for the +0x64 transfer position. A null record reports `data_02147260` (`E0092912:handl is null.`) through `func_02083a50` and returns 0. The `0x2147104` table entry points here. |
| `func_020841e8` | Null-safe `ldrsb` getter for the signed state byte at +1. A null record reports `data_0214731c` (`E0092912:handl is null.`) and returns 0. The `0x2147114` table entry points here. |
| `func_02084210` | Null-safe getter for the +0x58 block size. A null record reports the distinct `data_02147334` (`E0040301:handl is null.`) and returns 0. The `0x2147118` table entry points here. |
| `func_020842e0` | Null-safe getter for the +0x68 block boundary. A null record reports `data_02147380` (`E0092912:handl is null.`) and returns 0. The `0x2147120` table entry points here. |

The record struct now exposes the observed offsets +0x01, +0x50, +0x58, +0x5c,
+0x64 and +0x68; the bytes between them stay opaque padding. `data_021749b8`
keeps its first 0x728 bytes opaque and exposes only the callback pair.

## M2-T523 NITROCI init, transfer, dispatch and file-size helpers

The startup routine clears the `data_021749b8` block and the remaining
functions drive one request record (132 bytes, `Unk02083954State`) or size a
NitroFS file. The record's embedded 72-byte file context at +4 and the pointer
at +0x4c are the only file fields these functions observe; the loader struct
itself stays opaque.

| Function | Instruction evidence and contract |
| --- | --- |
| `func_02083a84` | `str r4,[ip]` with r4 = the absolute `0x0212ec7c` (the NITROCI build string) stores into `data_02147150`, then a 57-iteration `stmia` loop plus 4-word and 2-word tails clears 0x738 bytes at `data_021749b8`. The clear is the `__builtin__clear` intrinsic expansion, not a call. |
| `func_02083b70` | Reads the transfer mode words `data_021749b8`+0x730/+0x734; when +0x734 is clear it calls `0200bf04` (mode word set) or `0200bef4` with the record's +0x4c file, +0x54 buffer and +0x74 length. A non-negative +0x74 clamps a negative result to 0 and otherwise stores the result at +0x74 and sets +0x50 = 2. Returns `(result + +0x58 - 1) / +0x58` through `_s32_div_f`. |
| `func_02083c9c` | Walks the ten records with `ldr r5,=data_021749b8; add r5,#132` and calls `func_02083c6c` when the signed state byte at +0 is 1. This is the per-frame poll over the request array. |
| `func_02083ce8` | Reserves a 512-byte path buffer and calls `func_02083ad4(path, name)` then `func_02084318(path)`. A null name reports `data_02147154` (`E0092901:fname is null.(nitroCiGetFileSize)`) and returns 0; a negative size becomes `0x7ffff800`. The literal constant is loaded with `ldrlt`, not `mvn`, so the source value is the positive word `0x7ffff800`. |
| `func_02083d38` | Switch on the second word: 300 tail-calls `02083d9c`, 200 calls `02084308`, 201 calls `02084310`, 400 returns 1, anything else returns -1. The code blocks are emitted in source case order 300, 200, 201, 400; the comparisons form the same 300/201/200/400 binary tree as the target. |
| `func_02083fc4` | Null-safe close: when the +0x4c file pointer equals the embedded context at +4, calls `0200bdb0` to close it, then stores 0 at +0 and clears the full 132-byte record through `func_020119c0`. |
| `func_0208419c` | Saves the signed +1 state byte, clears +1 and +0x50 inside the `020821e0`/`020821f0` critical section, then calls `0200beac` on the +0x4c file only when the saved state was 2. A null record reports `data_02147304` (`E0092912:handl is null.`). |
| `func_02084318` | Calls `func_02083da4(path, &a, &b, &size)`; an archive member returns the parser's third word directly. Otherwise it initializes and opens a 72-byte NitroFS context, returns 0 when the open fails, and returns the span between the context words at +0x28 and +0x24 before closing it. |

The global struct now has the ten records followed by the callback pair and the
two transfer-mode words, so its size is exactly the 0x738 bytes cleared by
`func_02083a84`.

## M2-T524 NITROCI path, open, seek and transfer operations

A public-source search for CRI ADX middleware implementations found
[crowded-street/3s-decomp](https://github.com/crowded-street/3s-decomp/blob/main/cri-progress.md),
but did not establish a matching NITROCI implementation. These bodies were
reconstructed from the original ARM instructions and existing SDK providers.
Neutral function symbols are retained because the original API names are unknown.

| Function | Instruction evidence and contract |
| --- | --- |
| `func_02083da4` | Compares seven bytes with `02147180`, then scans using `02147188` into three caller-owned words. Three conversions return 1; zero size becomes INT_MAX. Failure clears all outputs and returns 0. |
| `func_02083be8` | Tests file +0x0c bit zero unless global +0x730 is set. Once idle, clears request +0x50, marks +1 ready, advances +0x64 by transferred bytes / block size, publishes +0x68 and clears +0x6c under the existing critical section. |
| `func_02083ad4` | Uses prefix `02174ee0`, also global +0x528. Null or empty names copy the prefix; a leading backslash copies its two drive bytes; a colon at name +1 suppresses the prefix. Non-null names are appended. Caller supplies adequate output capacity. |
| `func_02083ffc` | Origins 0/2/1 select start/end/current block position. Clamps to [0, +0x60], stores +0x64 under the critical section, then seeks the file to +0x80 + position * block size. Null reports `02147248`. |
| `func_02084238` | Requires a signed multiple of 32, reporting `02147364` otherwise. Preserves byte position while changing block size, rounds file span up only for a positive remainder, and updates +0x68 from queued blocks. Zero is accepted by the original validation; division behavior stays with the existing provider. |
| `func_020840c0` | Rejects null handles/buffers and counts outside [0, 0x100000). Rejects transfer state 2; zero count marks ready. Otherwise stores queued blocks, byte length, borrowed buffer and pending state under the critical section. The three non-null validation errors pass the handle word as the error code, as observed in r0 at 020840f4/0208410c/02084124. |
| `func_02083e24` | Requires a name and zero third argument; second argument is unused. Selects the first free of ten 132-byte records, builds the path, then borrows a parsed archive file/offset or opens its embedded NitroFS context. Initializes a 2048-byte block size and rounded-up span, clears transfer bookkeeping and marks the record active. Errors use literals `021471a0` through `02147224`. |

The path builder has a void contract: callers ignore its result and the original
null-name branch returns without defining a result. All new views remain private
and reuse the existing borrowed request/file layouts. The TU remains delinked.

## Validation

All M2-T519, M2-T520, M2-T521, M2-T522, M2-T523 and M2-T524 definitions match their
delinked targets at 100% in objdiff, and the checksum gate verifies the image
built with this partial TU still delinked, as required by the card. The
anticheat and unittest gates pass. No new behavioral tests are required by the
card: instruction matching is the acceptance check for these forwarding,
register, field-read, transfer and error-report operations.

## Hard functions

None; all functions assigned by M2-T519, M2-T520, M2-T521, M2-T522, M2-T523 and M2-T524
are implemented.
