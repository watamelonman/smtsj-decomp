# game/unit_02118b04 — M1-T563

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

## Existing additional C bodies

These bodies were already present in the inherited partial work and are retained.
All also verify at 100%: `Unk118b04_SetFlag`, `Unk118b04_Unk_118ba8`,
`Unk118b04_ClearFlag2`, `Unk118b04_Unk_118e50`, `Unk118b04_GetEntry`,
`Unk118b04_Unk_118f88`, `Unk118b04_Unk_119358`, and
`Unk118b04_Unk_119434`. Their source comments record the observed table, entry,
and copy contracts. Their presence does not mark the whole TU complete.

## Hard list

None for M1-T563. The earlier hard-list entry for `GetEntryKey` was stale:
the inherited null-check/unsigned-halfword-load candidate matches at 100%.
Unimplemented functions outside this card continue to come from the delink;
no completion configuration was changed.

## Validation

- `python3 tools/match_gate.py`: all 16 existing C definitions match at 100%.
- `python3 tools/anticheat.py`: passes.
- `python3 -m unittest discover -s tests -t . -q`: all 9 tests pass.
- `python3 tools/checksum.py`: all artifacts byte-identical to the original.
- No new tests are required by this card; exact objdiff comparison checks the bodies.
- Attempt 2 revalidated all four gates. Ninja removes the tracked empty
  `.ninja_lock` during builds; it was restored afterward to avoid an out-of-scope
  deletion. No C changes were needed.
- This worker revalidated the inherited implementation: all eight requested
  report entries are 100%, anticheat passes, all nine tests pass, and checksum
  confirms identical artifacts. The match gate passes for all 16 C definitions
  with `FORGE_BASE=c220620a` (before the inherited partial-work commits).
  Its default `HEAD~1` base includes only documentation changes and therefore
  reports that no changed C definitions were checked.
