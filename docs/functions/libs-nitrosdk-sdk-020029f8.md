# NitroSDK GX VRAM bank assignment

Source evidence: [pret/pokediamond GX_vramcnt.c](https://github.com/pret/pokediamond/blob/master/arm9/lib/NitroSDK/src/GX_vramcnt.c).
The hardware addresses, byte values and halfword state offsets agree with the
original instructions. Original symbol names are retained for linking.
Bank arguments are SDK bank masks (A through I occupy bits 0 through 8),
restricted to each provider's supported combinations. The SDK owns the state
at `data_021521a4`; these functions allocate and retain no storage.

| Original function | Known source identity and contract | Result |
| --- | --- | --- |
| `func_020029f8` | `GX_VRAMCNT_SetLCDC_`: write LCDC mode to each selected bank control register. | 100% |
| `func_02002f90` | `GX_SetBankForOBJExtPltt`: assign main OBJ extended palettes to F or G (32 or 64); zero disables display bit 31. | 100% |
| `func_020032fc` | `GX_SetBankForLCDC`: add selected banks to shared LCDC state and map them. | 100% |
| `func_0200331c` | `GX_SetBankForSubBG`: assign C (4), H (128), or H+I (384); return the old assignment to LCDC. | Deferred, best 94.40% |
| `func_020033c4` | `GX_SetBankForSubOBJ`: assign D (8) or I (256), returning the old assignment to LCDC. | 100% |
| `func_02003434` | `GX_SetBankForSubBGExtPltt`: assign H (128); zero disables sub display bit 30. | 100% |
| `func_020034b4` | `GX_SetBankForSubOBJExtPltt`: assign I (256); zero disables sub display bit 31. | 100% |
| `func_02003534` | `resetBankForX_`: borrow a writable SDK halfword slot, clear it, remap its former banks to LCDC, and return the old mask. | 100% |
| `func_02002ab0` | `GX_SetBankForBG`: assign supported main BG bank combinations A–G; remap the former selection to LCDC. | 100% |
| `func_02002d40` | `GX_SetBankForOBJ`: assign supported main OBJ bank combinations A/B or E/F/G; remap the former selection to LCDC. | 100% |
| `func_02002e90` | `GX_SetBankForBGExtPltt`: select E, F, G or F+G; zero clears main display bit 30. | 100% |
| `func_0200303c` | `GX_SetBankForTex`: assign texture banks A–D and update the 3D texturing enable bit; zero disables texturing. | 100% |
| `func_02003214` | `GX_SetBankForTexPltt`: assign supported palette combinations of E/F/G; remap the former selection to LCDC. | 100% |

## Hard list

- `func_0200331c` (168 bytes): the public source emits 160 bytes with the
  configured mwccarm 2.0/sp1p5 compiler. State updates and register writes agree,
  but the original switch first compares against 128, then checks the low
  range using separate comparisons against 4 and 0. Tried case-group ordering,
  explicit default, and equivalent conditional dispatch; best match 94.40%.
  No unmatched implementation is included. This function stays in the delinked
  original (this project uses delink objects rather than INCLUDE_ASM).
  A human can prepare an `nds_arm9` scratch with `tools/decompme.py`.
