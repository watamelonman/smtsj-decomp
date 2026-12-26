# sdk_0200a528

The functions reconstructed here are the small file-transfer and state helpers in
the `0x0200a528..0x0200d084` translation unit. The neutral names from
`config/arm9/symbols.txt` are retained because the library identity is not proven
for this region. Public-source lookups covered the NitroSDK-derived code
reconstructed in [pret/pokeplatinum](https://github.com/pret/pokeplatinum) and
[zeldaret/ph](https://github.com/zeldaret/ph); no matching implementation of
these wrappers was identified, so the C below is reconstructed from the delinked
ARM instructions and the existing callers.

The translation unit is still linked from the delink (`complete: false`), so the
functions not defined in `libs/NitroSDK/sdk_0200a528.c` continue to be supplied
by the original object. The remaining callees (for example `func_0200bbf4`,
`func_0200b898`, `func_0200b9dc`, `func_0200c070`, `func_0200c664` and
`func_02008904`) keep their existing prototypes.

| Function | Contract and instruction evidence |
| --- | --- |
| `func_0200b19c` | Resets four cursor words: +0x24 and +0x2c receive +0x30, +0x28 receives +0x34 and +0x20 receives +0x38, then returns 0. Evidence: the four load/store pairs in the delinked body at 0x0200b19c. |
| `func_0200b1c4` | Returns 0 without reading any argument (`mov r0, #0; bx lr`). Loaded as a dispatch-table entry from `0x0212af04` (relocation in `src/game/unit_02126178`), so the neutral no-argument form is kept. |
| `func_0200b224` | Copies `size` bytes from the pointer at work+0x28 plus `offset` to `destination` and returns 0. Evidence: `ldr r0,[r0,#0x28]; add r0,r0,r2; mov r2,r3; bl func_02008904` at 0x0200b224; `func_02008904` is the source/destination/size copy helper declared in `include/game/unit_020a163c.h`. |
| `func_0200b240` | Copies `size` bytes from `source` to the pointer at work+0x28 plus `offset`, the reverse of `func_0200b224`, and returns 0. Evidence: `ldr ip,[r0,#0x28]; mov r0,r1; add r1,ip,r2; mov r2,r3; bl func_02008904` at 0x0200b240. |
| `func_0200b260` | Ignores the incoming r0, calls the SDK copy helper `func_02008904` and returns 0. The delinked body is `mov r0, r2; mov r2, r3; bl func_02008904`: the third argument becomes the copy source, the second the destination and the fourth the size. |
| `func_0200b9bc` | Stores `first` at +0x54 and `second` at +0x58; when `second` is zero it clears `first`, otherwise when `first` is zero it clears `second`. Evidence: the `cmp r2,#0 / moveq r1,#0 / beq` and `cmp r1,#0 / moveq r2,#0` sequence at 0x0200b9bc. |
| `func_0200ba60` | One-shot filesystem initializer guarded by `data_02154218`; if the guard is already set it returns, otherwise it sets the guard and forwards `mode` to `func_0200c070`. Evidence: the `ldr`/`cmp`/`popne` guard at 0x0200ba60 and the caller `func_02051378(3)` in `sdk_02051378.c`. |
| `func_0200bef4` | Tail-call forwarder to `func_0200bbf4` with the fourth argument set to 1 (`ldr ip, [pc]; mov r3, #1; bx ip`). Nonzero makes `func_0200bbf4` skip `func_0200bdec` at `0x1720-0x1724`, so flag 1 is non-blocking and the call returns without waiting. Arguments 0..2 are forwarded unchanged. |
| `func_0200bf04` | Tail-call forwarder to `func_0200bbf4` with the fourth argument set to 0 (`ldr ip, [pc]; mov r3, #0; bx ip`). With flag 0 `func_0200bbf4` calls `func_0200bdec` and waits for completion. |
| `func_0200bf80` | Queries `func_02010534`; on success it passes mode 5 to `func_0200b9dc` for the work area, otherwise mode 0. Evidence: `bl func_02010534; cmp r0,#0; movne r1,#5; moveq r1,#0; mov r0,r4; bl func_0200b9dc` at 0x0200bf80. |
| `func_0200bfec` | Returns 1 (`mov r0, #1; bx lr`). Loaded as a dispatch-table entry from `0x0200c1a8`. |
| `func_0200c060` | Returns 1 (`mov r0, #1; bx lr`). Loaded as a dispatch-table entry from `0x0200c1a4`. |
| `func_0200c068` | Returns 4 (`mov r0, #4; bx lr`). Loaded as a dispatch-table entry from `0x0200c1a0`. |
| `func_0200c1b8` | Forwards the shared state `data_02154234` and the caller's `buffer`/`size` to `func_0200b898`, returning its result. Evidence: the tail call at 0x0200c1b8 loads `data_02154234` into r0 and moves the original r0/r1 into r1/r2; `func_02051378` uses the result as the required buffer size. |
| `func_0200c1d8` | When bit 24 of the +0x1c word is set, returns its low 24 bits; otherwise returns the word at +0x08. Evidence: `ldr r1,[r0,#0x1c]; lsr r2,r1,#24; tst r2,#1; lslne/lsrne #8; ldreq r0,[r0,#8]` at 0x0200c1d8. |
| `func_0200c754` | Releases a block through `func_0200c664` (the free-list merge rooted at `data_02155d44`) and always returns 1. `func_0200c7b8` tests the result as a success flag. |

The `func_0200bbf4` callee clamps the requested size to the space between its
`+44` and `+40` cursors, stores destination/requested/clamped sizes at
`+48/+52/+56` and returns the transferred count (or -1). This is documented
here only to justify the readable parameter names of the two forwarders; the
function itself is still supplied by the delink.

## Hard list

Nothing from the matching cards for this translation unit remains on the hard
list. All sixteen reconstructed functions compare instruction-for-instruction
and by relocation against the delinked original and report 100% in objdiff.

## Validation

`python3 tools/match_gate.py`, `python3 tools/checksum.py`,
`python3 tools/anticheat.py` and the repository unittest suite pass. The
translation unit is still linked from its delink in the human-owned
configuration.
