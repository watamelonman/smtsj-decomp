# sdk_0200a528 (M2-T999)

The eight functions reconstructed here are the small file-transfer helpers in the
`0x0200a528..0x0200d084` translation unit. The neutral names from
`config/arm9/symbols.txt` are retained because the library identity is not proven
for this region. Public-source lookups covered the NitroSDK-derived code
reconstructed in [pret/pokeplatinum](https://github.com/pret/pokeplatinum) and
[zeldaret/ph](https://github.com/zeldaret/ph); no matching implementation of
these wrappers was identified, so the C below is reconstructed from the delinked
ARM instructions and the existing callers.

The translation unit is still linked from the delink (`complete: false`), so the
functions not defined in `libs/NitroSDK/sdk_0200a528.c` continue to be supplied
by the original object. The remaining callees (`func_0200bbf4`,
`func_0200c664`, `func_02008904`) live inside or outside this range and keep
their existing prototypes.

| Function | Contract and instruction evidence |
| --- | --- |
| `func_0200b1c4` | Returns 0 without reading any argument (`mov r0, #0; bx lr`). Loaded as a dispatch-table entry from `0x0212af04` (relocation in `src/game/unit_02126178`), so the neutral no-argument form is kept. |
| `func_0200b260` | Ignores the incoming r0, calls the SDK copy helper `func_02008904` and returns 0. The delinked body is `mov r0, r2; mov r2, r3; bl func_02008904`: the third argument becomes the copy source, the second the destination and the fourth the size. |
| `func_0200bef4` | Tail-call forwarder to `func_0200bbf4` with the fourth argument set to 1 (`ldr ip, [pc]; mov r3, #1; bx ip`). Nonzero makes `func_0200bbf4` skip `func_0200bdec` at `0x1720-0x1724`, so flag 1 is non-blocking and the call returns without waiting. Arguments 0..2 are forwarded unchanged. |
| `func_0200bf04` | Tail-call forwarder to `func_0200bbf4` with the fourth argument set to 0 (`ldr ip, [pc]; mov r3, #0; bx ip`). With flag 0 `func_0200bbf4` calls `func_0200bdec` and waits for completion. |
| `func_0200bfec` | Returns 1 (`mov r0, #1; bx lr`). Loaded as a dispatch-table entry from `0x0200c1a8`. |
| `func_0200c060` | Returns 1 (`mov r0, #1; bx lr`). Loaded as a dispatch-table entry from `0x0200c1a4`. |
| `func_0200c068` | Returns 4 (`mov r0, #4; bx lr`). Loaded as a dispatch-table entry from `0x0200c1a0`. |
| `func_0200c754` | Releases a block through `func_0200c664` (the free-list merge rooted at `data_02155d44`) and always returns 1. `func_0200c7b8` tests the result as a success flag. |

The `func_0200bbf4` callee clamps the requested size to the space between its
`+44` and `+40` cursors, stores destination/requested/clamped sizes at
`+48/+52/+56` and returns the transferred count (or -1). This is documented
here only to justify the readable parameter names of the two forwarders; the
function itself is still supplied by the delink.

## Hard list

Nothing from this card remains on the hard list. All eight functions compare
instruction-for-instruction and by relocation against the delinked original and
report 100% in objdiff.

## Validation

`python3 tools/match_gate.py`, `python3 tools/checksum.py`,
`python3 tools/anticheat.py` and the repository unittest suite pass. The
translation unit is still linked from its delink in the human-owned
configuration.
