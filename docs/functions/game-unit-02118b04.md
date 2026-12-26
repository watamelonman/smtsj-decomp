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

## M1-T565

The following seven functions match at 100%. Table numbers come from the
second argument of `func_020445d0(45, table)`. All table storage is borrowed.

| Symbol | Size | Observed behavior |
| --- | ---: | --- |
| `func_02118c6c` | 108 B | Reject negative indices and indices ≥120 separately, then test the selected bit in the first 15 work bytes. Unsigned boolean temporaries preserve the two comparisons against zero. |
| `func_02118cd8` | 92 B | Scan table 1 for the first matching halfword and return its index or −1. |
| `func_02118d34` | 108 B | Use that index to set or clear one bit at work +0x0f. Leave the work area untouched for an unknown id. |
| `func_02118dec` | 100 B | Scan 12-byte table 0 rows for halfwords 5 at +4 and id at +6. Return the first index or −1. |
| `func_02118e8c` | 104 B | Skip zero ids in table 1 and require each remaining id to pass `func_02118da0`. An empty list succeeds. |
| `func_02118f30` | 88 B | For signed ids 128 through 217, return table 2 row (id − 128) at stride 6 if below count. Otherwise return null. |
| `Unk118b04_Unk_118f88` | 80 B | Reverified the existing scan of indices 0 through 105. Every present table 0 row with matching byte +9 must have flag bit 0 set. |

## M1-T566

All seven match at 100% (`tools/match_gate.py`: 30/30 C functions in the TU).
Table 0 rows are now read through `Unk118b04Entry` (12 bytes: u32 +0, u16 kind +4,
u16 param +6, u8 +8, u8 +9, u16 +10) and table 2 rows through `Unk118b04Entry2`
(6 bytes: three u16). `Unk118b04_GetEntry` returns the typed row; codegen is unchanged.

| Symbol | Size | Observed behavior |
| --- | ---: | --- |
| `func_02118bec` | 128 B | Range-check bit 0..119 like `func_02118c6c`, then set or clear it in the work bytes at +0. |
| `func_02118fd8` | 168 B | Count table 0 rows 0..105 with +8 not 0/7 and +4 nonzero, plus table 2 ids 128..217 with +2 == 2; return `done * 100 / total` via `_u32_div_f`. |
| `func_02119080` | 248 B | For unset rows: kind 3/param 8 sets the flag when the percentage ≥ +0; kind 6/param 5 when every kind-2 table 2 id is set; other kind 6 when `Unk118b04_Unk_118f88(param)`. |
| `func_02119178` | 480 B | Row predicate. Flag set → 1, no row → 0. Kind 1: work word ≥ +0; kind 2: external flag query `Unk0e651c_Unk_0e666c(param)` is nonzero (no threshold); kind 3: one of ten counters (param 8 returns 0, unknown params use 0) ≥ +0; kind 4: ids 33..38 return `func_020988bc(n)`, id 63 uses `func_02118e8c`; kind 6 → 0. Case 9 must follow case 4 in source to match block order. |
| `func_02119390` | 164 B | Set flags for rows satisfying `func_02119178` and ids passing `Unk118b04_Unk_119358`, adding entry 36 around the second pass when absent, then call `func_02119080`. |
| `func_02119460` | 164 B | Count table 0 rows with byte +8 == group plus table 2 rows with +2 == group. |
| `func_0211955c` | 228 B | Collect group ids (table 0 index, table 2 index + 128) and sort them with `func_02013c68(out, n, 4, func_02119504)`. Each pass tests `n >= max` only after a write and the table 2 pass always runs, so a full table 0 pass is followed by one extra write at `out[max]`; `max <= 0` still writes up to 2 ids. Callers must pass `max > 0` and storage for at least `max + 1` ids. `out[n] = i; n++;` is needed (post-increment in the index adds a copy). |

## Hard list

- M1-T565 — `func_02119504` (88 B, 97.50%, omitted). Compare two pointers to
  signed ids by subtracting unsigned halfwords at table 0 offset +10 for ids
  below 128 or table 2 offset +4 otherwise. Break ties by subtracting ids.
  Explicit branches, ternaries, inline key helpers, output parameters and
  alternative local types reproduced the operations but did not match register
  allocation. The original keeps the first key in r4 and ids in r5/r6. The
  closest candidate used r6 for the key and r4/r5 for ids. A narrowed result
  after an inline lookup put the ids in r5/r6 but introduced extra shifts.

None for M1-T563 or M1-T564. The unit still links from the delink until a human marks it complete.
