# CRI unit 02079ea0

This partial translation unit reconstructs eight small work-area accessors in the
CRI translation unit that spans 0x02079ea0..0x0207a8d0. The repository and the
known public CRI/ADX Nintendo DS middleware reconstructions were searched first;
no matching public source was found, so the functions are written from their
delinked ARM instruction evidence. The unit stays linked from the delink until a
human marks it `complete` in `config/arm9/delinks.txt`; the remaining functions of
the unit belong to follow-up cards.

The private work-area view in `libs/CRI/cri_02079ea0.c` exposes only offsets
established by these instructions: the signed format byte at +0x0d, the words at
+0x10/+0x14/+0x18/+0x3c, the signed halfwords at +0x24/+0x98 and the constant
entry point returning 16. The same layout matches the neighbouring CRI unit
`libs/CRI/cri_0207a8d0.c`, whose format bytes begin at +0xd and whose work area
continues past +0xac, so all parameters are typed as `Cri02079ea0Work *`. No
string or caller evidence names the individual entry points, so the
linker-visible names stay neutral.

## Evidence and interpretation

| Function | Original evidence and behavior | Match |
| --- | --- | --- |
| `func_0207a6e4` | `ldr r0,[r0,#60]`: returns the borrowed word at offset 0x3c. | 100% |
| `func_0207a6ec` | `ldrsh r0,[r0,#152]`: returns the signed halfword at offset 0x98. | 100% |
| `func_0207a6f4` | `ldr r0,[r0,#20]`: returns the borrowed word at offset 0x14. | 100% |
| `func_0207a720` | `ldrsb r0,[r0,#13]`: returns the signed byte at offset 0x0d, the first format byte after the state word. | 100% |
| `func_0207a728` | `mov r0,#16; bx lr`: returns the constant 16 without reading any work area. | 100% |
| `func_0207a730` | `ldr r0,[r0,#16]`: returns the borrowed word at offset 0x10. | 100% |
| `func_0207a738` | `ldr r0,[r0,#24]`: returns the borrowed word at offset 0x18. | 100% |
| `func_0207a740` | `ldrsh r0,[r0,#36]`: returns the signed halfword at offset 0x24. | 100% |

Every accessor only reads caller-owned storage; no function writes a field,
allocates memory or transfers ownership. Unsigned word fields use `u32` and the
byte/halfword fields use signed types, matching the `ldrsb`/`ldrsh` forms in the
original. All eight implementations were compared against the delinked object
instructions and are identical.

## Validation

The build and objdiff match gate passed: all eight reconstructed functions report
100%. The checksum gate reports all artifacts byte-identical to the original.
Anticheat passed, and the existing unit tests passed. No new behavioral tests are
required by this card: exact instruction matching verifies each implementation.

No function is deferred to the hard list.
