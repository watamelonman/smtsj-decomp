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

`func_0204bb9c` and `func_0204ccb0` remain supplied by the delink because the C
attempts below did not reach 100% objdiff; all other functions in the changed
file match. The measured attempts and the exact remaining differences are
recorded here so a human can continue from a decomp.me scratch.

| Function | Status | Contract and evidence |
| --- | --- | --- |
| `func_0204c074` | matched | Per-cell bit test selected by work-area id: index computes `x + y * 45`, splits it into `index >> 3` and `index - byte * 8`, then reads the context byte arrays at +0x6f2 (id == work area +0x35c) or +0x7d3; the row stride and both arrays are read at 0x0204c510..0x0204c590. |
| `func_0204c698` | matched | Inserts a byte-keyed entry into the 32-slot +0x9b4/+0x9d4/+0x9f4 table; an occupied entry with equal keys (b, c) rejects the insert with -1, otherwise the first free slot records (a, b, c), commits through `func_0204b6f4` and sets flag `a`; conditional comparisons at 0x0204c6b0 and flag calls at 0x0204c730. |
| `func_0204c804` | matched | Inserts a packed record into the 96-entry table behind `Unk02e000_Unk_02e89c`; reuses a zero-kind record, stores kind `a`, keys (b, c, d with 980 mapped to 0), clears then conditionally sets the two high bits from `Unk02f2a8_Unk_035c14`, commits and sets flag `a`; bit packing at 0x0204c8a0..0x0204c8f4. |
| `func_0204ca38` | matched | Jump-table mapping from cell kind 1..40 to an interaction slot; the table at 0x0204ca60 and the returned constants at 0x0204cb00..0x0204cb80 establish every case, including the grouped zero cases. |
| `func_0204c164` | matched | Entrance predicate for grid (x, y): allows kinds 0/2/32..34, probes kinds 4..7 with `func_0204c074` on the forward neighbour, checks kind 35 through `Unk1124f0_Unk_1125ac`, kind 40 through the flag table, and kinds 24/25 through bit 24 of the grid cell word; comparisons and calls at 0x0204c164..0x0204c3f8. |
| `func_0204c5f8` | matched | Clears every occupied slot whose +0x8f4/+0x934 keys match (a, b) and whose signed +0x974 halfword is -1. Restores -1/0/0/-1 across the four arrays; returns void. The branch at 0x0204c684 continues the scan after each clear. |
| `func_0204bb9c` | hard | Grid rebuild, described in the hard-list detail below. |
| `func_0204ccb0` | hard | Slot/record rebuild, described in the hard-list detail below. |

## Hard-list detail (M1-T786)

### `func_0204c5f8` correction (attempt 3)

The earlier attempted contract was incorrect: the assembly does not return an
index or stop at the first matching slot. It returns void and continues the
32-entry scan after clearing each match (0x0204c684). Correcting the C signature
and loop control produces 100% objdiff without register-allocation workarounds.

### `func_0204bb9c` (1240 bytes)

Signature: `void func_0204bb9c(int a)`. Stack frame 0x34 with a 21-halfword
zeroed count buffer at sp+8. Exact block order from the delink:

1. `handle = Unk0387bc_Unk_0387bc((u32)data_02143444)`;
   `func_0204fde0(func_0204fdac(handle, 0))`;
   `func_02008644(0, counts, 42)`.
2. If `a == *(u16 *)(Unk02e000_GetWorkArea() + 0x35c)`: clear 0xe1 bytes at
   context +0x6f2 and 0x50 bytes at +0x12, then zero 3*7 blocks of 0x50 bytes
   at +0x62 + i*0x230 + j*0x50. Scan the +0x354 map (height at +0xb, width at
   +0xa): for y > 0 copy the halfword at +0x10+y*2 to +0x12+y*2 and copy
   +0x60 -> +0x62 for all 3*7 blocks; for every non-passable cell call
   `Unk04bb9c_Unk_04cbe8(x, y)`. A nonzero object uses
   `Unk02f2a8_Unk_035c14(a, obj)` and
   `Unk02e000_Call_02e4dc(Unk02f2a8_GetRes36Unk1b(a, obj), group)`, increments
   the halfword at +0x12 + group*0x230 + y*2 + obj*0x50, tests the per-group
   bit `counts[group*7 + obj - 1]` in the returned bitmap and calls
   `func_0204b414(a, x, y)` when set. A zero object uses
   `func_0202e4dc(a == 980 ? 0 : a)`, increments +0x12+y*2 and consumes the
   next bit of a separate u16 counter.
3. Otherwise clear 0xe1 bytes at +0x7d3 and run the same scan through
   `Unk04bb9c_Unk_04cc4c` without the context halfword increments.
4. Epilogue: `Unk0387bc_Unk_038820(handle, data_02143458)`.

Measured attempts (objdiff fuzzy):

- first complete body (flat `u16 counts[21]`, `slot >> 3`/`slot & 7`, raw
  +0x12/+0x62 copy offsets): 74.59%;
- same body with raw byte-pointer grid copy: 76.22%;
- `((u32)slot << 13) >> 16` byte extraction plus `counts[3][7]`: 85.84%;
- final body (u32 byte, u16 bit, `pair[9] = pair[8]` plus a per-row pointer
  for the 0x60/0x62 copy): 91.07%, 308 instructions vs 310.

Remaining diff: register allocation (target keeps `a` in sl, `n` in r5,
`x` in r6, `y` in r7, `obj` in r8, the count base in r9 and the context
address in fp; the attempt rotates those) and the copy-block induction (the
target recomputes `y << 1` inside the row loop, while the attempt keeps it in a
register). Tried `FIELD`-based and `u16`-subscript pair forms, field/pointer
mix, flat vs [3][7] counts, and signed/unsigned loop counters; none changed the
allocation while keeping the rest of the body identical. Left in the delink.

### `func_0204ccb0` (1292 bytes)

Signature: `void func_0204ccb0(void)`. Stack frame 0x6f0: 8 owner records of
0x8c bytes at sp+0x68, three int[8] arrays at sp+0x08/+0x28/+0x48 and the
0x228-byte reload output at sp+0x4c8. Exact block order:

1. Fill the four 32-entry context arrays with -1/0:
   `func_020119c0(+0x8b4, -1, 0x40)`, `func_02008644(0, +0x8f4, 0x40)`,
   `func_02008644(0, +0x934, 0x40)`, `func_020119c0(+0x974, -1, 0x40)`;
   clear 0x20 bytes at each of +0x9b4/+0x9d4/+0x9f4 with
   `func_02008848`.
2. `id = ctx->unk_0a20`; if it equals `Unk02e000_GetWorkArea()->0x35c`,
   `area = Unk02e000_Unk_02e8b8()`, else `func_02035234(id)` and
   `area = GetGameState() + 0x7130` when the state is non-null.
3. When `area != 0`: for i in 0..15, if bytes +0xc/+0xd are nonzero and word
   +0 is 2, map byte +9 (1 -> 2, 3 -> 21, 5 -> 22, default 2) and call
   `func_0204c698(kind, byte +0xa, byte +0xb)`. Then for i in 0..15, if
   +0x10d/+0x10e are nonzero and word +0x100 is 2, call
   `func_0204c698(19, +0x10b, +0x10c)`.
4. Zero the output and owners/arrays, then
   `status[0] = func_02038888(&work, ctx->unk_0a20, 1)`; return unless 1.
   For i in 1..7, `keys[i] = (s8)work.second[0x1b + i]`; if non-negative,
   `counts[i] = Unk0e5fb8_Unk_0e63c8(keys[i])` and, when positive,
   `status[i] = func_02038ff8(&owners[i], work.second, i, counts[i])`.
5. Read `owners[0].header` bytes +8/+9/+0xa/+0xb as start x, start y, width
   and height; walk [startX, startX+width) x [startY, startY+height). For each
   cell, take bits 28..31 of word +4, resolve the owner index through
   `status` (fallback 0), and compute the two-bit field id as
   `ctx->unk_0a20` for index 0, else
   `(counts[idx] - 1) + keys[idx]*2 + 0x5a`. Fetch the owner's cell kind:
   kinds 24/25 use `Unk038fbc_GetElement(&owners[idx], 7, cell[1])`, extract
   bits 8..15 of its first word and insert kind 24 when
   `Unk0e651c_Get2Bits(id, value) - 1 <= 1`; kinds 26/27 use element table 8,
   byte 0, and insert kind 23 under the same test.
6. Release every owner whose status is 1 with `Unk038fbc_Unk_039138`.

Measured attempts:

- first body with byte-array owners, compound-literal output and u16
  ids/values: 67.21%;
- output/owners/arrays declared with aggregate zero initialisers at the point
  of use (frame drops from 0x914 to 0x6f0): 73.67%;
- typed owner records, single `GetGameState()` call, switch for 1/3/5 and int
  ids: 82.00%;
- final body (s32 loop counters, switch case 1, `u32` value/bit compare and
  counts/keys/status in stack order +0x08/+0x28/+0x48): 91.46%, 319
  instructions vs 323.

Remaining diff: register allocation and instruction scheduling only; the
first 16-entry loop also keeps an induction offset in the attempt while the
target recomputes `area + i*16` with `lsl #4`. Tried inline `FIELD` accesses,
struct-array and pointer induction for that loop, array declaration orders,
and short vs int loop counters; none produced the target allocation without
regressing other blocks. Left in the delink.

Verification: all C functions defined in the changed file report 100% in
`build/report.json` (the 16 earlier matches plus six M1-T786 matches). The full
build/checksum gate reports all artifacts byte-identical to the original;
anticheat and all repository unit tests pass.
Hard list: `func_0204bb9c`, `func_0204ccb0`.

Attempt 3 reconstructed `func_0204bb9c` directly from the delink with typed
parameters, `u16 counts[3][7]`, signed halfword loop counters, and the explicit
16-bit byte/bit extraction. This measured 86.92%, so the nonmatching body was
removed as required by the card. The two large functions remain deferred;
this does not satisfy the eight-function acceptance scope. No acceptance scope
or protected task file was changed. `func_0204ccb0` retains the prior measured
91.46% attempt described above; no new match is claimed.
