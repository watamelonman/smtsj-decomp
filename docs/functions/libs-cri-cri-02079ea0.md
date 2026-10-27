# CRI unit 02079ea0

This partial translation unit reconstructs twenty-four small CRI work-area and
registration-block accessors in the CRI translation unit that spans
0x02079ea0..0x0207a8d0. The repository and the known public CRI/ADX Nintendo DS
middleware reconstructions were searched first; no matching public source was
found, so the functions are written from their delinked ARM instruction
evidence. The unit stays linked from the delink until a human marks it
`complete` in `config/arm9/delinks.txt`; the remaining functions of the unit
belong to follow-up cards.

The private work-area view in `libs/CRI/cri_02079ea0.c` exposes only offsets
established by these instructions: the signed bytes at +0x0d/+0x0e, the words
at +0x10/+0x14/+0x18, the query words at +0x28/+0x30/+0x34/+0x3c, the
callback/context pairs at +0x78/+0x7c and +0x80/+0x84, the stream offsets at
+0x88/+0x8c, the state word at +0xc4, the handle at +0xb8, and the signed
halfwords at +0x24/+0x98/+0xd8 plus the indexed halfword array at +0xda. The
same layout matches the neighbouring CRI unit `libs/CRI/cri_0207a8d0.c`, whose
format bytes begin at +0xd and whose work area continues past +0xac, so all
work-area parameters are typed as `Cri02079ea0Work *`. The record extent is
0xf0 bytes, which is the stride used by the neighbouring setup routine
`func_0207a1ac` when it walks four slots at `data_02172550`; that establishes
the eleven signed halfwords from +0xda to +0xf0. No string or caller evidence
names the individual entry points, so the linker-visible names stay neutral.

The module-wide registration block at `data_02172534` is typed through the two
observed words: the counter at +0x8 is incremented by `func_02079f48`, and the
word at +0x18 is stored by `func_0207a0bc` and read back by `func_0207a0cc`,
while the cleanup path in `func_0207a0dc` passes zero to clear it. The four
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
| `func_02079f48` | `ldr r1,=data_02172534; ldr r2,[r1,#8]; add r2,r2,#1; str r2,[r1,#8]; mov r0,#0`: bumps the registration counter and returns zero. It is called from the setup path (`func_02079f64` calls it when the counter is still clear) and again at offset 0x244 of the `func_0207a0dc` reset/teardown path; the meaning of the increment is not established by this TU. | 100% |
| `func_0207a6fc` | `cmp r0,#0; ldrsbne r0,[r0,#14]; popne; ...`: returns the signed byte at +0x0e, or calls `func_0207c1e0(data_02145d48)` and returns -1 for a null work pointer. Callers `func_0207ca2c`/`func_0207ccb0` treat the result as signed. | 100% |
| `func_0207a750` | `cmp r0,#0; moveq r0,#0; ldrne r0,[r0,#44]`: returns the signed word at +0x2c, or zero for a null work pointer; `func_0207d800` declares it `s32` and propagates the result. | 100% |
| `func_0207a150` | `ldr/add/str` for +0x8c then +0x88: advances both stream offsets by r2 (the third argument); installed as the +0x80 callback by `func_0207a1ac`, whose slot is `void (*)(void *, u32, u32)` in `libs/CRI/cri_0207a8d0.c`, and invoked from `func_0207ac9c` as `(context, r1, r2)`. | 100% |
| `func_02079ea0` | `ldr r0,[r0,#184]; cmp r0,#0; popeq; ldr r2,[data_02172524,#8]; blx r2`: forwards the handle at +0xb8 and the caller's r1 value to callback slot +8, whose s32 result is returned by the trailing `pop {r3,pc}` (the zero-handle path returns the already-zero r0). `func_0207c9c0` stores r1 at +0x8 and tail-calls this function; `libs/CRI/cri_0207c82c.c` declares and returns the s32 result. | 100% |
| `func_02079f24` | `ldr r0,[r0,#184]; cmp r0,#0; popeq; ldr r1,[data_02172524]; blx r1`: forwards the handle at +0xb8 to callback slot +0, whose s32 result is returned by the trailing `pop {r3,pc}` (the zero-handle path returns the already-zero r0). `func_0207c9e8` tail-calls it; `libs/CRI/cri_0207c82c.c` declares and returns the s32 result. | 100% |
| `func_02079f0c` | `ldr r1,=data_02172524; ldr r1,[r1,#12]; blx r1`: forwards r0 (the work pointer supplied by caller `func_0207ad3c`) to callback slot +0xc. | 100% |

Every accessor only reads or writes caller-owned storage; no function
allocates memory. `func_0207a0bc` writes the module-owned registration block
without taking ownership of the stored pointer. Unsigned word fields use `u32`,
query words and the byte/halfword fields use signed types, matching the
`ldr`/`ldrsb`/`ldrsh` forms in the original. All twenty-four implementations were
compared against the delinked object instructions and are identical.

## Validation

The build and objdiff match gate passed: all twenty-four reconstructed functions
report 100%. The checksum gate reports all artifacts byte-identical to the
original. Anticheat passed, and the existing unit tests passed. No new
behavioral tests are required by this card: exact instruction matching verifies
each implementation.

No function is deferred to the hard list.
