# src/game/unit_0204bb9c.c
- `Unk04bb9c_SetCtxUnka14`: hand-matched
- `Unk04bb9c_IsKind02Or32to34`: hand-matched
- `Unk04bb9c_SetCtxUnk0c`: hand-matched
- `Unk04bb9c_IsCtxUnk8Clear`: hand-matched
- `Unk04bb9c_GetCtxUnka20`: hand-matched
- `Unk04bb9c_Unk_04c404`: hand-matched
- `Unk04bb9c_Unk_04c98c`: hand-matched
- `Unk04bb9c_Unk_04cbe8`: hand-matched
- `Unk04bb9c_Unk_04cc4c`: hand-matched
- `func_0204c4cc`: hand-matched
- `func_0204c564`: hand-matched
- `func_0204c780`: hand-matched
- `func_0204c8f4`: hand-matched

## M1-T784 context accessors

The singleton is borrowed from `data_0215eea4`; no accessor owns it.
Names already present in the symbol map are retained. Unknown accessors retain
`func_` names because field meaning is not established by their loads/stores.

| Function | Assembly evidence and contract |
| --- | --- |
| `Unk04bb9c_SetCtxUnka14` | Conditional word store at +0xa14; absent singleton is ignored. |
| `func_0204ca1c` | 0x0204ca1c: word load at +0xa14, returning -1 when absent. |
| `func_0204cb90` | 0x0204cb90: word load at +0xa18, returning 1 when absent. |
| `func_0204cbac` | 0x0204cbac: conditional halfword store at +0xa20. |
| `Unk04bb9c_GetCtxUnka20` | Halfword load at +0xa20, returning zero when absent. |
| `Unk04bb9c_IsKind02Or32to34` | 0x0204c13c: accepts exactly 0, 2, 32, 33, 34, using unsigned range comparison. |
| `Unk04bb9c_IsCtxUnk8Clear` | Absent singleton returns true; otherwise compares word +8 with zero. |
| `Unk04bb9c_SetCtxUnk0c` | 0x0204c464: sets word +8 to 1 and stores three halfwords at +0xc, +0xe, +0x10; absent singleton is ignored. |

## M1-T785 slot and record helpers

The singleton also holds four parallel 32-entry slot arrays at +0x8b4 (signed
halfword state), +0x8f4, +0x934 and +0x974, and three 32-entry byte key arrays at
+0x9b4, +0x9d4 and +0x9f4. The offsets come from the literal/offset addressing in
the routines below; field meaning beyond load/store width is not established.

| Function | Assembly evidence and contract |
| --- | --- |
| `func_0204c4cc` | 0x0204c4cc: scans the 32 signed halfwords at +0x8b4 (ldrsh) for a negative slot, clears it, stores arg0 at +0x8f4, arg1 at +0x934 and the -1 sentinel at +0x974 (mov 0/sub 1), then returns the index; absent singleton or full table returns -1. |
| `func_0204c564` | 0x0204c564: same scan and +0x8f4/+0x934 stores, but the third store at +0x974 is the caller's third argument (strh r2 at +0x974) instead of -1; returns the index or -1. |
| `func_0204c780` | 0x0204c780: walks the 32 byte entries at +0x9b4, and when the entry is non-zero and its +0x9d4/+0x9f4 keys equal the two arguments, clears all three bytes and calls `func_0204b6f4`; absent singleton is ignored and nothing is returned. |
| `func_0204c8f4` | 0x0204c8f4: scans the 96 packed records from `Unk02e000_Unk_02e89c`, requires a non-zero six-bit kind, matches the three byte keys (980 maps to zero) and clears the kind (`and 63`) plus all three keys before calling `func_0204b6f4`. |

## M1-T785 card functions already present

`Unk04bb9c_Unk_04c404`, `Unk04bb9c_Unk_04c98c`, `Unk04bb9c_Unk_04cbe8` and
`Unk04bb9c_Unk_04cc4c` were implemented before this card and remain at 100%
objdiff; their evidence and contracts are unchanged from the file comments.

No new behavioral tests: this card requires binary equivalence, checked by objdiff.
Verification: all 16 C functions in the changed file report 100% in
`build/report.json`, including the four M1-T785 functions above. The full
build/checksum gate reports all artifacts byte-identical to the original;
anticheat and all nine repository unit tests pass.
Hard list: none.

## M1-T786 grid, slot-table and interaction routines

Five of the eight card functions now match at 100% objdiff. All use typed
parameters and document their evidence in `src/game/unit_0204bb9c.c`.

| Function | Status | Contract and evidence |
| --- | --- | --- |
| `func_0204c074` | matched | Per-cell bit test selected by work-area id: index computes `x + y * 45`, splits it into `index >> 3` and `index - byte * 8`, then reads the context byte arrays at +0x6f2 (id == work area +0x35c) or +0x7d3; the row stride and both arrays are read at 0x0204c510..0x0204c590. |
| `func_0204c698` | matched | Inserts a byte-keyed entry into the 32-slot +0x9b4/+0x9d4/+0x9f4 table; an occupied entry with equal keys (b, c) rejects the insert with -1, otherwise the first free slot records (a, b, c), commits through `func_0204b6f4` and sets flag `a`; conditional comparisons at 0x0204c6b0 and flag calls at 0x0204c730. |
| `func_0204c804` | matched | Inserts a packed record into the 96-entry table behind `Unk02e000_Unk_02e89c`; reuses a zero-kind record, stores kind `a`, keys (b, c, d with 980 mapped to 0), clears then conditionally sets the two high bits from `Unk02f2a8_Unk_035c14`, commits and sets flag `a`; bit packing at 0x0204c8a0..0x0204c8f4. |
| `func_0204ca38` | matched | Jump-table mapping from cell kind 1..40 to an interaction slot; the table at 0x0204ca60 and the returned constants at 0x0204cb00..0x0204cb80 establish every case, including the grouped zero cases. |
| `func_0204c164` | matched | Entrance predicate for grid (x, y): allows kinds 0/2/32..34, probes kinds 4..7 with `func_0204c074` on the forward neighbour, checks kind 35 through `Unk1124f0_Unk_1125ac`, kind 40 through the flag table, and kinds 24/25 through bit 24 of the grid cell word; comparisons and calls at 0x0204c164..0x0204c3f8. |
| `func_0204c5f8` | hard | Slot release: clear the first occupied +0x8b4 slot whose +0x8f4/+0x934 keys equal (a, b) and whose +0x974 word is -1, restoring -1/0/0/-1. Real effort produced 42 of the target's 40 instructions: the two extra instructions come from register allocation (the compiler caches the context pointer in r5 and rematerialises the literal pool address, while the original keeps `data_0215eea4`'s address in r5 and reloads the context). Tried `&&` and `continue` forms, signed/unsigned/short loop counters, local key and constant variables, a slot pointer, and a volatile access path; none changed the allocation. Left out so the delink keeps linking the original. |
| `func_0204bb9c` | hard | Large grid-rebuild routine (1240 bytes): clears the 3x7 cell grid at +0x12/+0x62, propagates rows, scans both map blocks with `Unk04bb9c_Unk_04cbe8`/`04cc4c`, bumps per-cell counters and tests the resource-36 bitmaps, then tears down `Unk0387bc` work. The instruction-level layout is recorded here; the full body was not completed within this attempt, so the delink still supplies it. |
| `func_0204ccb0` | hard | Large slot-rebuild routine (1292 bytes): resets the +0x8b4/+0x8f4/+0x934/+0x974 and +0x9b4/+0x9d4/+0x9f4 tables, selects the work area via context +0xa20, refills 32 entries from two record groups, then walks an 8-block grid and inserts kinds 19/23/24 through `func_0204c698`. The instruction-level layout is recorded here; the full body was not completed within this attempt, so the delink still supplies it. |

The two large bodies above were delinked and disassembled (build/delinks/src/game/unit_0204bb9c.o);
their control flow and struct offsets are documented above for a decomp.me scratch. They are
kept out of the C file so the match gate only counts real matches.

Verification: all 21 C functions defined in the changed file report 100% in
`build/report.json` (the 16 earlier matches plus the five new ones). The full
build/checksum gate reports all artifacts byte-identical to the original;
anticheat and all nine repository unit tests pass.
Hard list: `func_0204c5f8`, `func_0204bb9c`, `func_0204ccb0`.
