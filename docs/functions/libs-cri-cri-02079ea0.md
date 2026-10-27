# CRI unit 02079ea0

This partial translation unit reconstructs thirty-six small CRI work-area,
provider and registration-block routines in the CRI translation unit that spans
0x02079ea0..0x0207a8d0. The repository and the known public CRI/ADX Nintendo DS
middleware reconstructions were searched first; no matching public source was
found, so the functions are written from their delinked ARM instruction
evidence. The unit stays linked from the delink until a human marks it
`complete` in `config/arm9/delinks.txt`; the remaining functions of the unit
belong to follow-up cards.

The private work-area view in `libs/CRI/cri_02079ea0.c` exposes only offsets
established by these instructions: the state halfwords at +0x00/+0x02, the
record pointer at +0x08, the signed bytes at +0x0c/+0x0d/+0x0e/+0x0f, the words
at +0x10/+0x14/+0x18, the setup/query words at
+0x1c/+0x20/+0x24/+0x26/+0x28/+0x2c/+0x30/+0x34/+0x38/+0x3c/+0x40/+0x44,
the unsigned word at +0x3c, the position word at +0x40, the format snapshots at
+0x50..+0x64, the callback/context pairs at +0x78/+0x7c and +0x80/+0x84, the
stream offsets at +0x88/+0x8c, the signed halfwords at
+0x24/+0x98/+0x9a/+0x9c/+0x9e/+0xa0/+0xa2/+0xa4/+0xa6/+0xa8/+0xaa/+0xd8, the
interleaved pairs at +0xb0/+0xb4, the handle at +0xb8, the stored value at
+0xbc and its /96 quotient at +0xc0, the state word at +0xc4, the 16-byte block
at +0xc8, and the indexed halfword array at +0xda. The same layout matches the neighbouring CRI unit
`libs/CRI/cri_0207a8d0.c`, whose format bytes begin at +0xd and whose work
area continues past +0xac, so all work-area parameters are typed as
`Cri02079ea0Work *`. The record extent is 0xf0 bytes, which is the stride used
by the neighbouring setup routine `func_0207a1ac` when it walks four slots at
`data_02172550`; that establishes the eleven signed halfwords from +0xda to
+0xf0 and the 0x3c0-byte clear in `func_0207a0dc`. No string or caller evidence
names the individual entry points, so the linker-visible names stay neutral.

The module-wide registration block at `data_02172534` is typed through the two
observed words: the counter at +0x8 is incremented by `func_02079f48`, and the
word at +0x18 is stored by `func_0207a0bc` and read back by `func_0207a0cc`,
while the reset path in `func_0207a0dc` passes zero to clear it. The four
callback slots at `data_02172524` are function pointers, not data words: the
neighbouring unit `libs/CRI/cri_02087ef8.c` assigns the slots in
`func_02087f20`, and `func_02079ea0`/`func_02079f24`/`func_02079f0c` load and
branch through them. Slots +0/+4/+8 are typed as returning `s32`: the
delinked wrappers end in `blx` followed by `pop {r3,pc}`, so the callback's r0
survives as the wrapper result, and the sibling units
`libs/CRI/cri_0207c82c.c` and `libs/CRI/cri_02087ef8.c` declare the same
targets as `s32`.

## Evidence and interpretation

| Function | Original evidence and behavior | Match |
| --- | --- | --- |
| `func_0207a0bc` | `ldr r1,=data_02172534; str r0,[r1,#24]`: stores its argument as the registration-block word at +0x18. | 100% |
| `func_0207a0cc` | `ldr r0,=data_02172534; ldr r0,[r0,#24]`: returns the registration word written by `func_0207a0bc`; caller `func_0207ca2c` tests it for null. | 100% |
| `func_0207a0dc` | `bl 0208073c; bl 02079f48`, then a `stmia` loop clearing 30 × 32 bytes at `data_02172550`, then `bl 0207a0bc` with zero: resets the four audio records, increments the registration counter, clears the four 0xf0-byte work slots, and clears the module registration word. Caller `func_0207c774` (call site 0207c788) invokes it when the word at `data_02172d98+0xc` is zero, then clears the four records at `data_02172dac` and increments that word: first-use reset, not teardown. | 100% |
| `func_0207a120` | Reads +0x8c into the first output, +0x40 − +0x8c into the second, +0x18 − +0x88 into the third, and returns +0x3c: reports the current position triple. Installed as the +0x78 callback by `func_0207a1ac`; the invoke site at `0207ac9c` passes the three output pointers at +0x68/+0x6c/+0x70. | 100% |
| `func_0207a16c` | `str r2,[r0,#0xc4]; strh r2,[r0,#0xd8]; mov r1,#-128; strh r1,[r0,#0xda]; strh r1,[r0,#0xdc`, then a four-iteration four-byte store loop over +0xc8: resets the status/position fields and the 16-byte block. Called by `func_0207a1ac` after setup and by `func_0207a690` before header parsing. | 100% |
| `func_0207a278` | Null accepts; loads +0x08, stores zero there, calls `func_020808ac` on the detached record, fills 0xf0 bytes with zero through `func_020119c0`, then `strh r0,[r4]`: releases the owned record and clears the work area. Called on `func_0207a1ac` failure and from `func_0207c978` after detaching the handle. | 100% |
| `func_0207a690` | Calls `func_0207a16c`, combines header bytes `[0]`/`[1]` big-endian into a `u16`, and rejects anything other than 0x8000 with -1; on success forwards `(work, data, third argument)` to `func_0207a2b0`. Caller `func_0207ca2c` passes the received header and its third word. | 100% |
| `func_0207a78c` | Loads the record at +0x08 and calls `func_0208085c` with +0xb0/+0xb4, then `func_02080890` with +0xa6/+0xa8/+0xaa: copies the record's interleaved pairs and three values into the provider. Caller `func_0207d8dc` forwards the borrowed provider. | 100% |
| `func_0207a7bc` | Loads the record at +0x08 and calls `func_02080838` with +0xb0/+0xb4, then reads the signed halfwords at +0xa6/+0xa8/+0xaa and calls `func_02080880`: submits the provider's pairs and three values to the record. Caller `func_0207d8ec` forwards the borrowed provider. | 100% |
| `func_02079ec4` | Loads the +0xb8 handle; when non-null calls callback slot +4 with the handle and value, then stores the value at +0xbc and its signed /96 quotient at +0xc0 (the `smull` by 0x2aaaaaab and four-bit shift). Reached through `func_0207c9d4`, which supplies the handle and value. | 100% |
| `func_0207a6d8` | `str r1,[r0,#120]; str r2,[r0,#124]`: installs the callback at +0x78 and its context at +0x7c. Caller `func_0207c868` passes `func_0207ccb0` and the record pointer. | 100% |
| `func_0207a6e4` | `ldr r0,[r0,#60]`: returns the borrowed word at +0x3c. | 100% |
| `func_0207a6ec` | `ldrsh r0,[r0,#152]`: returns the signed halfword at +0x98. | 100% |
| `func_0207a6f4` | `ldr r0,[r0,#20]`: returns the borrowed word at +0x14. | 100% |
| `func_0207a720` | `ldrsb r0,[r0,#13]`: returns the signed byte at +0x0d, the first format byte after the state word. | 100% |
| `func_0207a728` | `mov r0,#16; bx lr`: returns the constant 16 without reading any work area. | 100% |
| `func_0207a730` | `ldr r0,[r0,#16]`: returns the borrowed word at +0x10. | 100% |
| `func_0207a738` | `ldr r0,[r0,#24]`: returns the borrowed word at +0x18. | 100% |
| `func_0207a740` | `ldrsh r0,[r0,#36]`: returns the signed halfword at +0x24. | 100% |
| `func_0207a748` | `ldr r0,[r0,#40]`: returns the signed query word at +0x28; caller `func_0207d7f0` forwards the borrowed provider. | 100% |
| `func_0207a760` | `ldr r0,[r0,#48]`: returns the signed query word at +0x30; caller `func_0207d81c` forwards the borrowed provider. | 100% |
| `func_0207a768` | `ldr r0,[r0,#52]`: returns the signed query word at +0x34; caller `func_0207d82c` forwards the borrowed provider. | 100% |
| `func_0207a770` | `ldr r0,[r0,#196]`: returns the signed word at +0xc4; caller `func_0207d83c` tests it for a positive value. | 100% |
| `func_0207a778` | `ldrsh r0,[r0,#216]`: returns the signed halfword at +0xd8 after the `0207a770` guard. | 100% |
| `func_0207a780` | `add r0,r0,r1,lsl #1; ldrsh r0,[r0,#218]`: returns the signed halfword at +0xda indexed by two-byte steps. Caller `func_0207d884` forwards the index under the same guard. Valid indices are 0..10; there is no bounds check. | 100% |
| `func_02079f48` | `ldr r1,=data_02172534; ldr r2,[r1,#8]; add r2,r2,#1; str r2,[r1,#8]; mov r0,#0`: bumps the registration counter and returns zero. It is called from the setup path (`func_02079f64` calls it when the counter is still clear) and again at offset 0x244 of the `func_0207a0dc` reset path; the meaning of the increment is not established by this TU. | 100% |
| `func_0207a6fc` | `cmp r0,#0; ldrsbne r0,[r0,#14]; popne; ...`: returns the signed byte at +0x0e, or calls `func_0207c1e0(data_02145d48)` and returns -1 for a null work pointer. Callers `func_0207ca2c`/`func_0207ccb0` treat the result as signed. | 100% |
| `func_0207a750` | `cmp r0,#0; moveq r0,#0; ldrne r0,[r0,#44]`: returns the signed word at +0x2c, or zero for a null work pointer; `func_0207d800` declares it `s32` and propagates the result. | 100% |
| `func_0207a150` | `ldr/add/str` for +0x8c then +0x88: advances both stream offsets by r2 (the third argument); installed as the +0x80 callback by `func_0207a1ac`, whose slot is `void (*)(void *, u32, u32)` in `libs/CRI/cri_0207a8d0.c`, and invoked from `func_0207ac9c` as `(context, r1, r2)`. | 100% |
| `func_02079ea0` | `ldr r0,[r0,#184]; cmp r0,#0; popeq; ldr r2,[data_02172524,#8]; blx r2`: forwards the handle at +0xb8 and the caller's r1 value to callback slot +8, whose s32 result is returned by the trailing `pop {r3,pc}` (the zero-handle path returns the already-zero r0). `func_0207c9c0` stores r1 at +0x8 and tail-calls this function; `libs/CRI/cri_0207c82c.c` declares and returns the s32 result. | 100% |
| `func_02079f24` | `ldr r0,[r0,#184]; cmp r0,#0; popeq; ldr r1,[data_02172524]; blx r1`: forwards the handle at +0xb8 to callback slot +0, whose s32 result is returned by the trailing `pop {r3,pc}` (the zero-handle path returns the already-zero r0). `func_0207c9e8` tail-calls it; `libs/CRI/cri_0207c82c.c` declares and returns the s32 result. | 100% |
| `func_02079f0c` | `ldr r1,=data_02172524; ldr r1,[r1,#12]; blx r1`: forwards r0 (the work pointer supplied by caller `func_0207ad3c`) to callback slot +0xc. | 100% |
| `func_0207a5ec` | Reinitialises the work area for a fresh stream: stores 1 at +0x02, 0xbb80 at +0x14, 16/2/127 at +0x0d/+0x0e/+0x0f, 1024 at +0x10, 0x7fffffff at +0x18 (the `sub r1,r1,#0x80000011` form after loading 16), copies +0x9a into +0x98, snapshots +0x0e/+0x0f/+0x10/+0x3c/+0x40/+0x44 into +0x50..+0x64, and clears +0x1c/+0x24/+0x26/+0x20/+0x28..+0x34/+0x88/+0x8c. Caller `func_0207ca2c` invokes it when +0x9a is nonzero. | 100% |
| `func_0207a1ac` | Walks `data_02172550[0..3]` (0xf0 stride) for a zero state halfword, returns null when all four are taken, clears the chosen slot with `func_020119c0`, sets its state to 1 and claims a record through `func_02080774`; a null record releases the slot with `func_0207a278`. On success it stores the four setup words at +0x38..+0x44 (caller `func_0207c868` passes count/first/half/half+total), installs `func_0207a120` and `func_0207a150` with the slot as context at +0x78/+0x80, calls `func_0207a16c`, and returns the slot. | 100% |
| `func_0207a7ec` | Three-way output helper: `type < 4` zeroes all three outputs; `size >= 16` formats the value as eight hex digits into a 16-byte buffer and decodes it through `func_02079f64`; `size >= 8` copies the pan/sample triple at +0xa0/+0xa2/+0xa4, first seeding it from `data_02172534`+0x10/+0x12/+0x14 when all three are zero; anything smaller zeroes the outputs. Always returns 0. | 100% |
| `func_0207a2b0` | Header parser. Rejects an odd data pointer unless `func_0207a0cc` is non-null (logging data_02145cc4/data_02145ce4), then `func_0207afe0` copies the header into +0x0c/+0x0d/+0x0f/+0x0e/+0x14/+0x18/+0x10 and returns the +0x20 halfword. A type above 4 is the AHX path: it requires +0xb8 (else logs data_02145d04/data_02145d24), fills 8/0xc0*+0x0e/0x60/10 and the zeroed query fields, probes with `func_0207b160`, decodes with `func_0207a7ec`, and reports the value through `data_02172534`+0xc. Types at or below 4 are the ADX path: the probe/decode pair feeds `func_02080880`, then `func_0207b0d0`, `func_0207b1e4`, `func_0208081c`, `func_02080838`, `func_0207b318` and `func_0207b510` fill the record, the stream fields and +0xc4/+0xc8/+0xd8/+0xda. Both paths snapshot +0x0e/+0x0f/+0x10/+0x3c/+0x40/+0x44 into +0x50..+0x64 and clear +0x8c. | 100% |

Every accessor only reads or writes caller-owned storage; no function
allocates memory. `func_0207a0bc` writes the module-owned registration block
without taking ownership of the stored pointer. Unsigned word fields use `u32`,
query words and the byte/halfword fields use signed types, matching the
`ldr`/`ldrsb`/`ldrsh` forms in the original. All thirty-six implementations were
compared against the delinked object instructions and are identical.

## Validation

The header callback is called directly through its declared
`void (*)(void *, s16 *)` field; no function-pointer cast is needed.

The retry build and objdiff match gate passed: all 34 compiled functions
report 100%. The checksum gate reports all artifacts byte-identical to the
original, and all nine existing unit tests passed. The anticheat scanner passes
on the working-tree source. The gate command scans committed history only, so
it still reports the removed cast until the orchestrator commits the fix. No new
behavioral tests are required by this card: exact instruction matching verifies
each implementation.

## Hard list

`func_02079f64` (0x02079f64, 344 bytes) decodes three channel values from a byte
stream using the tables at 0x0212e5d0, 0x0212e3d0, 0x0212e7d0 and 0x0212e9d0.
None of those addresses has a symbol in `config/arm9/symbols.txt`, so the
delinked target holds raw literal-pool constants while any C reference emits a
relocation. Two source forms were tried:

- Extern arrays `data_0212e5d0[]`, `data_0212e3d0[]`, `data_0212e7d0[]` and
  `data_0212e9d0[]`. This reproduces every instruction exactly (the first loop
  needs `s8` data, a `% 1024` index and the `smulbb`-generated product); the
  only differences are the four literal-pool words, which are relocations in
  our object and raw constants in the target. objdiff scores this form at
  99.95%, the best result obtained.
- Absolute constants, e.g. `((s16 *)0x0212e3d0)[...]`. mwcc recognises the four
  table addresses as one base plus offsets, folds them into `sub`/`add`
  immediates, and produces a different instruction stream.

A human can fix this by adding the four data symbols to the protected
`config/arm9/symbols.txt` (kind `data`, the obvious addresses). With those
symbols the extern-array form matches the delinked instructions and can be
lifted into this file unchanged. Until then the function is left to the delink,
which is what the checksum gate links.

