# CRI unit 0208aba0

This translation unit reconstructs eight tiny CRI helper entry points from the
delinked ARM instructions in `libs/CRI/cri_0208aba0.c`. The repository and the
known public CRI/ADX Nintendo DS middleware reconstructions were searched first;
no matching public source was established, so the implementations follow the
original instruction evidence and keep the neutral `func_` symbols. The unit
stays linked from the delink until a human marks it `complete` in
`config/arm9/delinks.txt`.

The functions touch two borrowed views, both declared in
`include/libs/CRI/cri_0208aba0.h`:

- `Cri0208aba0State` is the process-wide CRI state at `data_02148da8`. Only the
  pointer at +0x10 is observed here; caller `func_0208ae44` forwards it to the
  voice work-area routines in `cri_0208d1fc.c`.
- `Cri0208aba0Entry` is the 0xe0-byte provider entry allocated by
  `func_0208b4a0`. This unit reads its state flag at +0x58 and signed state byte
  at +0x94, and writes the three words at +0xb0/+0xb4/+0xb8.

| Function | Bytes | Instruction evidence and contract |
| --- | ---: | --- |
| `func_0208ae78` | 4 | `bx lr`: empty lock bracket called before provider work by every wrapper in this unit. It has no state effect in this build. |
| `func_0208ae7c` | 4 | `bx lr`: empty unlock counterpart of `func_0208ae78`, called after the wrapped provider work. |
| `func_0208b418` | 8 | `ldr r0,[r0,#0x10]; bx lr`: returns the voice work-area pointer from the process-wide state. Caller `func_0208ae44` passes the result to `func_0208d2fc`; `func_0208af40` tests the same field before releasing it through `func_0208d2d8`/`func_0208d244`. |
| `func_0208b8ec` | 8 | `ldr r0,[r0,#0x58]; bx lr`: returns the provider ready flag. `func_0208b4fc` sets it to 1 after setup and `func_0208b868` clears it; caller `func_0208d330` treats zero as inactive. |
| `func_0208bac0` | 8 | `ldrsb r0,[r0,#0x94]; bx lr`: returns the signed provider state byte; caller `func_0208d330` compares it with 2. |
| `func_0208bb38` | 8 | `str r1,[r0,#0xb0]; bx lr`: stores the caller's word in the first provider setter field. Wrapper `func_0208ac88` supplies an integer converted from a float. |
| `func_0208bb40` | 8 | `str r1,[r0,#0xb4]; bx lr`: stores the caller's word in the second provider setter field; wrapper `func_0208acb8` supplies the same float-derived integer form. |
| `func_0208bb48` | 8 | `str r1,[r0,#0xb8]; bx lr`: stores the caller's word in the third provider setter field; wrapper `func_0208ace8` supplies the third float-derived integer of the block. |

Every function only reads or writes caller/provider-owned storage; none
allocates memory or takes ownership.

## Validation

All eight compiled functions report 100% in objdiff against the delinked
object. The full build produces the original image under the checksum gate, all
repository tests pass, and the anticheat gate passes. The card does not require
new behavioral tests: exact instruction matching verifies each implementation.

## Hard list

None of the requested functions remain unmatched.
