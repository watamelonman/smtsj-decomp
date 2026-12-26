# game/unit_02118b04 — M1-T563, M1-T564

All eight requested functions match at 100% in the local objdiff report.
Evidence below is from the delinked original object's instructions and relocations;
unknown work-area fields retain neutral names. Work-area and entry pointers are
borrowed, and callers are responsible for valid table indices.

| Function | Size | Contract and original evidence |
| --- | --- | --- |
| `Unk118b04_Nop_118b20` | 4 B | No side effects: the original contains only a return. |
| `Unk118b04_Thunk_02118974` | 12 B | Forward the callback; the literal relocation names `func_02118974`, followed by an indirect branch. |
| `Unk118b04_Thunk_0206146c` | 12 B | Forward the callback; the literal relocation names `func_0206146c`, followed by an indirect branch. |
| `Unk118b04_Set_data_02151b28` | 16 B | Store the supplied word in `data_02151b28`; the original loads that symbol's address and stores r0 at offset zero. |
| `Unk118b04_Unk_118b78` | 24 B | Fetch the work address through `Unk02e000_Unk_02e228` and pass it with the saved index to `Unk118b04_Unk_118b90`; both calls have original relocations. |
| `Unk118b04_Unk_118b90` | 24 B | Return 0 or 1 for bit 0 of byte `work + index + 0x94`; original byte load, bit test and conditional moves establish the offset and normalization. |
| `Unk118b04_Unk_118e74` | 24 B | Fetch the work address and read the indexed 32-bit word at +0x14; original scaled index and word load establish the layout. |
| `Unk118b04_GetEntryKey` | 24 B | Call `func_02118f30(id)` and return its first unsigned 16-bit field, or -1 for null; original `ldrhne` and `mvneq` establish the key width and missing-entry result. |

## M1-T564 functions

All eight verify at 100% (`tools/match_gate.py`: 17/17 C functions in the TU).

| Function | Size | Contract and original evidence |
| --- | --- | --- |
| `Unk118b04_ClearFlag2` | 32 B | Clear bit 1 of byte `work + i + 0x94`; original `bic` with #2 after the work-area call. |
| `Unk118b04_Unk_118ba8` | 36 B | Return 0 or 1 for bit 1 of byte `work + i + 0x94`; byte load, `tst #2`, conditional moves. |
| `Unk118b04_Unk_118e50` | 36 B | Add `delta` to the signed word at `work + 0x14 + index * 4`; scaled load/add/store. |
| `Unk118b04_Unk_119434` | 44 B | Copy 0x170 bytes (`func_02008904(src, dst, size)`) then zero the first 0xf bytes (`func_02008848`). |
| `Unk118b04_Unk_119358` | 56 B | Return 1 if `Unk118b04_Unk_118b78(id)` is set; else look up `func_02118f30(id)` and pass its first u16 to `func_02036654`, or 0 for null. |
| `Unk118b04_GetEntry` | 60 B | Resource 45 (`func_020445d0(45, 0)`) holds 12-byte entries; return entry i, or null when i reaches `func_0204fe18` count. |
| `Unk118b04_SetFlag` | 72 B | Nonzero f: set bit 0 and, on a 0->1 transition, bit 1 of byte `+0x94 + i`; zero f clears the byte. |
| `func_02118da0` | 76 B | Map id via `func_02118cd8`; negative fails with 0. Otherwise test bit `n % 8` of byte `work + 0x0f + n / 8` (signed div/mod sequence, `ldrb [r3, #15]`). Uses the borrowed prefix view `Unk118b04Bits`; the bitset length is unknown. Name kept neutral (symbol name from symbols.txt). |

## Existing additional C bodies

These bodies were already present in the inherited partial work and are retained.
All also verify at 100%: `Unk118b04_SetFlag`, `Unk118b04_Unk_118ba8`,
`Unk118b04_ClearFlag2`, `Unk118b04_Unk_118e50`, `Unk118b04_GetEntry`,
`Unk118b04_Unk_118f88`, `Unk118b04_Unk_119358`, and
`Unk118b04_Unk_119434`. Their source comments record the observed table, entry,
and copy contracts. Their presence does not mark the whole TU complete.

## Hard list

None for M1-T563 or M1-T564. The unit still links from the delink until a human marks it complete.
