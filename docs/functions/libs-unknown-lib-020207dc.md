# lib_020207dc — 2D resource-bank and animation-cursor helpers

This translation unit sits immediately after the ABNK loader in
`sdk_02020744.c` and handles the game's byte-reversed resource tags:
`0x43484152` ("CHAR"), `0x504c5454` ("PLTT") and `0x4345424b` ("CEBK").
The neighboring loaders search those tags and return the bank at block+8; the
functions here index, relocate and reset the resulting banks and animation
cursors. No public NitroSDK/NNS source uses these tags, so the original link
symbols and neutral structural names are retained. All eight functions are
100% in objdiff.

| Original symbol | Contract | Result |
| --- | --- | --- |
| `func_0202092c` | Return the 16-byte entry selected by `index`, or null when the u16 limit at +0 is not greater than the index. The entry array at +4 stays provider-owned. | 100% |
| `func_02020964` | Relocate the self-relative offset table of the bank embedded at block+8 by forwarding it to `func_02020b54`. Evidence: the CEBK loader `func_02020974` makes the same +8 adjustment before unpacking. | 100% |
| `func_02020ab0` | Add the bank address to the self-relative word at +0x14, converting the "CHAR" bank pointer to an absolute address. Evidence: `func_02020a74` returns block+8 and passes it here. | 100% |
| `func_02020afc` | Add the bank address to the self-relative word at +0xc, converting the "PLTT" bank pointer to an absolute address. Evidence: `func_02020ac0` returns block+8 and passes it here. | 100% |
| `func_02020f7c` | Store the new animation resource at +0x1c, then tail-call `func_02020f1c`, which reads +0x1c and restarts the frame cursor from that resource. | 100% |
| `func_020210b0` | Store the active entry at +0, then tail-call `func_020210c0`, which clears the 0x18-byte frame range at +4 and installs two 0x1000 limits. | 100% |
| `func_02020f04` | Clear the animation cursor block: three words at +0/+4/+8 and the u16 state at +0xc. | 100% |
| `func_02020ce8` | Read the active animation state through the handle: load the pointer at +4, then its first word. | 100% |

All functions are plain ARM code compiled with the configured MWCC
2.0/sp1p5. The two bounds/relocation idioms needed the original comparison and
store order (`bank->count > index` rather than `index >= bank->count`) to
reproduce the original instruction schedule; no inline assembly is used.
The TU remains linked from its delinked object until a human marks it complete.

## Hard list

None. No functions omitted.
