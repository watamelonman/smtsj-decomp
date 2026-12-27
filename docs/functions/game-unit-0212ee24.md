# game/unit_0212ee24

## func_0212ee24 (0x0212ee24, size 0x4): not matched

The function is a single tail branch, `b 0x0212f634`. It passes its registers
through and the target returns directly to the caller. The purpose is unknown.
The recorded caller is the call at 0x0208fed8 (`config/arm9/relocs.txt`).

### Attempts

| C source | Result |
| --- | --- |
| Empty `void` function | 40%: compiles to `bx lr` (`e12fff1e`), original is `ea000202` |
| `void` call to `extern void func_0212f634(void)` | 0%: 12 bytes (`ldr ip, [pc]`, `bx ip`, literal) instead of 4 |

No source file is committed, so the TU stays linked from the delink.

## Hard list

- `func_0212ee24`
  - `config/arm9/symbols.txt` has no symbol at 0x0212f634 and `relocs.txt` has no
    relocation for the branch, so a C call has nothing to match against. A human
    needs to add both.
  - The surrounding code looks like hand-written assembly: the neighbouring
    `func_0212ee34` writes r6-r11 without saving them, reads r3 as input and
    returns with `mov pc, lr`. This suggests the branch is hand-written too, and
    that it may not be expressible in C under the current flags.
