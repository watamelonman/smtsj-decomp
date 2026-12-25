# lib_02060014

M2-T810 reconstructs eight small ARM helpers at the start of the object-collection
translation unit (`0x02060014`–`0x02061798`). All eight report 100% in objdiff and
the full image still matches its checksum. The remaining functions in the unit are
owned by other cards; this file only covers this card's eight.

## Source and naming evidence

No public NitroSDK, MSL or pret/zeldaret source implements these routines; they are
game-side helpers over a shared slot table. The layout used below comes from the
delinked instructions in the same unit:

- `data_0216b440` is a table of 0x10-byte slots; `func_02061404`/`func_0206146c`
  only iterate indices 0..6, and `func_02061398`/`func_0206143c` load the slot's
  record pointer with `ldr [table + index*16]`.
- Records are chained through +0x1c and carry a "destroyed" flag byte at +2
  (`func_020610f0`, `func_02061398`, `func_0206143c`).
- The per-record callback is invoked with `record + 0x30` (`mov`/`add r0, r4, #48`
  before `blx` in `func_02061398`), and `func_02061424` subtracts 0x30 before
  forwarding to `func_020610f0`. That fixes the 0x30 public-object offset used by
  `func_020611cc`/`func_020611d4`.
- `func_02060160` tail-calls `Unk125d84_Unk_125f0c` with `owner + 0xb0`; that callee
  lives in `src/game/unit_02125d84.c` and frees the embedded Unit125d84 resource
  owner (records, buffer). So the +0xb0 member of `func_02060160`'s argument is an
  embedded Unit125d84, not a new type.

Function names stay neutral (`func_0206XXXX`) because `config/arm9/symbols.txt` is
human-owned and no string or caller names these routines.

## func_020611cc (8 bytes)

Recovers the record behind a public object pointer: returns `publicObject - 0x30`.
Evidence: `func_02061398` calls record callbacks with `record + 0x30`, and
`func_02061424` uses this helper before releasing the record through `func_020610f0`.

## func_020611d4 (8 bytes)

Inverse of `func_020611cc`: returns `record + 0x30`, the public object pointer.
Used where an inner helper needs the handle the callbacks receive.

## func_02060160 (16 bytes)

Releases the Unit125d84 resource owner embedded at +0xb0 of the argument. The
original is a tail call (`add r0, r0, #176; bx ip`), so the C forwards directly to
`Unk125d84_Unk_125f0c` (see `src/game/unit_02125d84.c`).

## func_020614c4 (16 bytes)

Returns the difference of the first word of two records. The ROM loads both words and
issues a single `sub`, so the source is `lhs->unk_0000 - rhs->unk_0000`.

## func_020614b0 (20 bytes)

Clears the low nibble of the record's first word. The original emits `bic #15`
followed by `and #15`; keeping the two masks as separate compound assignments
reproduces that dependent pair instead of letting the compiler fold them into a
constant store.

## func_02061424 (24 bytes)

Releases the record behind a public object pointer: a null pointer is ignored,
otherwise it subtracts the 0x30 header (`func_020611cc`) and forwards the record to
`func_020610f0`. Many units call it while tearing down optional objects.

## func_02061404 (32 bytes)

Runs the per-slot callback walker `func_02061398` for slots 0..6 of the shared slot
table `data_0216b440` (the same index range `func_0206146c` uses).

## func_0206146c (32 bytes)

Releases every record in every slot by calling `func_0206143c` for slots 0..6. The
callee walks each slot's +0x1c chain and releases every record through
`func_020610f0`.

## func_02060248 (44 bytes)

Releases the handle in a holder's first word through `func_02059e7c` and clears
the word. Returns 0 when the handle was already null, 1 otherwise. Called from
the object teardown in `libs/unknown/lib_02061798.c`.

## func_02060f40 (40 bytes)

Returns `func_0205b36c(holder->unk_0000)`, or 0 when the holder or its handle is
null (`src/game/unit_020fb634.c` tests the result).

## func_02060fa0 (40 bytes)

Links a record into a sibling list directly before `next`: copies `next`'s +0x18
previous link, sets +0x1c to `next`, then patches whichever neighbours exist.

## func_02060fc8 (40 bytes)

Mirror of `func_02060fa0`: links a record directly after `prev`.

## func_020611a8 (36 bytes)

Recurses into the +0x2c chained record first, then releases `record` through
`func_020610f0`, so a chain is released tail first.

## func_0206148c (36 bytes)

Calls `func_0206146c` (release every record), then `func_020612e8` for slots
0..6. Reached from `Unk02cad4_Thunk_0206148c`.

## func_02061698 (40 bytes)

Reads the first word as a bitfield (low 4 bits, upper 28 bits; the `lsl/lsr`
pair in the original is mwcc's unsigned bitfield extract) and returns whether
`func_02061658(lo, hi)` is non-zero.

## func_02061730 (32 bytes)

Returns 0 for a null public object pointer; otherwise passes the record behind
it (`func_020611cc`) to `func_02061144` and returns 1.

## Validation

`python3 tools/checksum.py` reports all artifacts byte-identical to the original.
`python3 tools/match_gate.py` reports all C functions in the changed file at 100%.
`python3 tools/anticheat.py` and the unit tests pass.

## Hard list

None. All eight functions in this card match, and so do the eight added by
M2-T811.
