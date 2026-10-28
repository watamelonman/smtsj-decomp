# CRI unit 0207ca2c

This partial translation unit reconstructs eight small CRI work-area accessor
and setter entry points in the CRI translation unit that spans
0x0207ca2c..0x0207d7e0. The repository and the known public CRI/ADX Nintendo DS
middleware reconstructions were searched first; no matching public source was
found, so the functions are written from their delinked ARM instruction
evidence. The unit stays linked from the delink until a human marks it
`complete` in `config/arm9/delinks.txt`; the remaining functions of the unit
belong to follow-up cards.

The private work-area view in `libs/CRI/cri_0207ca2c.c` exposes only offsets
established by these instructions: the words at
+0x2c/+0x30/+0x34/+0x38/+0x3c/+0x40/+0x44 and the callback/context pair at
+0x48/+0x4c. The same offsets match the neighbouring unit
`libs/CRI/cri_02079ea0.c`, where +0x2c/+0x30/+0x34 and +0x3c/+0x40/+0x44 are
the provider query words and position/setup words; the +0x48 pair there is
opaque, and `func_0207f9e8` shows it being installed with the address of
`func_0207fa6c` and that function's owning object. No string or caller evidence
names the individual entry points, so the linker-visible names stay neutral.

The seven accessors take the work area itself: every caller loads the borrowed
work pointer from the +4 slot of a player handle first (for example
`func_0207f9e8`: `ldr r7,[r8,#4]`, then `mov r0,r7; bl 0207d770`).
`func_0207d780` is the exception: it takes the handle and forwards its +4 work
area to the signed-halfword reader `func_0207a6ec`, whose target is
`ldrsh r0,[r0,#152]`.

## Evidence and interpretation

| Function | Original evidence and behavior | Match |
| --- | --- | --- |
| `func_0207d730` | `ldr r0,[r0,#48]`: returns the borrowed word at +0x30. Caller `func_0207f488` adds it to a base position. | 100% |
| `func_0207d738` | `ldr r0,[r0,#44]`: returns the borrowed word at +0x2c. Caller `func_0207ff28` uses it in position stride setup. | 100% |
| `func_0207d740` | `str r1,[r0,#52]`: stores the caller's word at +0x34. Callers `func_0207f9e8`/`func_0207fbd0` pass the result of `func_0207d7f0`. | 100% |
| `func_0207d75c` | `str r1,[r0,#72]; str r2,[r0,#76]`: installs the borrowed callback/context pair at +0x48/+0x4c. Caller `func_0207f9e8` passes `func_0207fa6c` and its owning object. | 100% |
| `func_0207d768` | `str r1,[r0,#60]`: stores the caller's word at +0x3c, the current-position word read by `func_0207a6e4`. | 100% |
| `func_0207d770` | `str r1,[r0,#64]`: stores the caller's word at +0x40, the stream position read by `func_0207a120`. | 100% |
| `func_0207d778` | `str r1,[r0,#68]`: stores the caller's word at +0x44, the fourth setup word written by `func_0207a1ac`. | 100% |
| `func_0207d780` | `ldr r0,[r0,#4]; bx ip` to `func_0207a6ec`: returns the signed halfword at work+0x98 for the handle's borrowed work area. | 100% |

Every accessor only reads or writes caller-owned storage; no function
allocates memory or retains a pointer. All eight implementations were compared
against the delinked object instructions and are identical.

## Validation

The build and objdiff match gate passed: all eight reconstructed functions
report 100%. The checksum gate reports all artifacts byte-identical to the
original, anticheat passed, and the existing unit tests passed. No new
behavioral tests are required by this card: exact instruction matching verifies
each implementation.

## Hard list

None.
