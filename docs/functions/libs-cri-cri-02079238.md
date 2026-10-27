# CRI unit 02079238

This unit reconstructs eight CRI/ADX entry points from the delinked ARM code.
A search of this repository and of the known Nintendo DS CRI/ADX public
reconstructions (the pret/pokeplatinum and zeldaret trees) did not locate
matching source, so every function is written from its instruction and
relocation evidence. The surrounding CRI units identify the provider:
`libs/CRI/cri_0208d8e8.c` passes work areas to `func_02079360`/`func_02079374`,
and `libs/NitroSDK/sdk_0208dc78.c` calls `func_020795b8` as the sound-system
register update after `func_0208dad8`. The translation unit stays linked from
`config/arm9/delinks.txt` until a human marks it `complete`.

| Function | Instruction evidence and contract | Match |
| --- | --- | --- |
| `func_02079dd4` | Empty body (`bx lr`, `02079dd4`). `func_02079388` installs this address as the default work-area callback when the caller passes zero in the fourth argument, so the no-op is a contract default, not a stub. | 100% |
| `func_02079350` | Returns 6 (`mov r0,#6; bx lr`, `02079350`). `func_02079300` calls it and compares its own argument against the result before the size arithmetic; no caller establishes a name more specific than this fixed codec size class. | 100% |
| `func_02079358` | Returns 16 (`mov r0,#16; bx lr`, `02079358`). This is the second fixed size class of the same codec; the symbol name stays neutral because no caller establishes a specific meaning. | 100% |
| `func_02079360` | Passes its four arguments unchanged to `func_02079388` and adds zero as the fifth (mode) word: `mov ip,#0; str ip,[sp]; bl func_02079388` (`02079360`). The fourth outgoing word is the callback slot `func_02079388` stores at `data_02172324 + 0x1fc`; `func_0208dad8` passes 0 there, which is why the wrapper keeps the parameter. See DEC-037. | 100% |
| `func_02079374` | Interleaved-mode twin of `func_02079360`: identical four-argument forwarding, but the fifth word handed to `func_02079388` is one (`mov ip,#1; str ip,[sp]`, `02079374`). `func_0208dad8` selects between the two by its mode flag. | 100% |
| `func_020795b8` | CRI sound-system register update gated by the registration byte at `data_02172320`: `ldrb r0,[r0]; cmp r0,#0; popeq` returns when the byte is zero, otherwise `bl func_020832ac` runs the update (`020795b8..020795d8`). The same byte is set to 1 on first registration (and incremented when already nonzero) by `func_02079388`, and decremented by `func_02079530`. | 100% |
| `func_02079db8` | Forwards its second incoming word to the callback installed at `data_02172324 + 0x1fc`: `mov r0,r1; ldr r2,=data_02172324; ldr r1,[r2,#508]; blx r1` (`02079db8..02079dd4`). The first incoming word is overwritten before the call and is therefore ignored. `func_02079388` writes that callback slot. | 100% |
| `func_02079d90` | When bit 4 of the word at object `+0x28` is set, passes the embedded resource at object `+0x1c` to `func_0200bdb0` for reinitialisation; a clear bit returns immediately. Evidence: `ldr r1,[r0,#40]; tst r1,#16; movne/moveq; cmp; popeq; add r0,r0,#28; bl func_0200bdb0` (`02079d90..02079db8`). The callers at `020799a8` and `02079ad4` pass a channel object. | 100% |

`data_02172320` is treated as a byte because the original uses `ldrb` for both
the test in `func_020795b8` and the flag updates in the neighbouring functions.
`data_02172324` is a context block; only the callback slot at `+0x1fc` is
typed here, because the original observes hundreds of other bytes that other
translation units own. The resource at object `+0x1c` is typed only through
`+0x10`, the range written by `func_0200bdb0`; the word at object `+0x28` is
that record's `+0x0c` flag word.

## Match note

`func_02079d90` must keep the bit test in a `u32` local. Writing the condition
directly inside the `if` lets mwccarm 2.0/sp1p5 fold it into `tst`/`popeq`,
dropping the original's `movne/moveq/cmp` 0/1 materialisation and shrinking the
function from 40 to 28 bytes. A signed 32-bit or `u8` local also fails (the
former folds, the latter adds `and #0xff`). The `u32` local reproduces all 40
bytes.

## Validation

The build and objdiff match gate report all eight C functions in
`libs/CRI/cri_02079238.c` at 100%. The checksum gate reports all artifacts
byte-identical to the original, and anticheat passes. This card requires no new
behavioural tests: exact instruction matching verifies each implementation.

## Hard list

None. All eight functions in the delinked range match at 100%.
