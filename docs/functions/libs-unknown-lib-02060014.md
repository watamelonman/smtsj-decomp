# lib_02060014

M2-T810, M2-T811 and M2-T812 reconstruct twenty-four ARM helpers in the
object-collection translation unit (`0x02060014`–`0x02061798`). Every function
below reports 100% in objdiff and the full image still matches its checksum. The
remaining functions in the unit are owned by other cards.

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
- M2-T812's release/insert helpers fix the rest of the record prefix: a u16 sort
  key at +0 (`func_02060ff0` reads `ldrh`), the +2 release count, the +4 lookup
  key compared by `func_02061658`, the +0x20 parent and the +0x24/+0x28/+0x2c
  child list used by `func_020610b8` and `func_020610f0`.
- `func_0204f88c` (libs/NitroSDK/sdk_0204f7d4.c) returns a 16-byte record whose
  +2 byte and +4 word are the two fields `func_02060ea8` reads; the source reuses
  that established record layout instead of introducing a new one.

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

## M2-T812 additions

### func_02060a08 (64 bytes)

Ticks a render object: runs `func_02062948`, then drops the signed +0x40 reference
count. The object is left alone when the count is already non-positive, and only a
count that reaches exactly zero is followed by `func_02062a2c` (font data release)
and `func_02062140` (shared render-state release). Evidence: the original's
`ldrsb`/`pople` test (signed `<= 0`), the `strb` followed by a reload, and the two
teardown calls.

### func_02060ea8 (48 bytes)

Looks up a keyed record through `func_0204f88c`, adds its +2 byte into the
caller's accumulator at +4, and returns the record's +4 word. A missing key
contributes nothing and returns 0. Evidence: the byte is loaded before the
accumulator word in the original, and `func_0204f88c` defines the 16-byte record
with byte +2 and word +4.

### func_02060f68 (56 bytes)

Initialises the seven shared slots (`data_0216b440`): clears the record head and
the +4/+8 status words, then sets +0xc to 1. Evidence: the 0x10-byte stride, the
loop bound 7 and the four stores per entry in the original.

### func_020610b8 (56 bytes)

Prepends `child` to the child list headed by `record`. It returns early when the
child already has a parent (+0x20 non-zero), when the parent's +2 release count is
non-zero, or when the child's +2 release count is non-zero. Otherwise it becomes
the parent's +0x24 head and is linked to the old head through +0x2c/+0x28.
Evidence: the three chained `ldrbeq`/`cmpeq` tests and the store order in the
original.

### func_0206135c (60 bytes)

Ticks the shared slots: a zero selector covers slots 0..5, a non-zero selector
ticks only slots 5 and 6 through `func_020612e8`. Evidence: the loop bound 5 and
the two tail calls in the original; its caller in `src/game/unit_0202cad4.c`
passes a state word.

### func_0206143c (48 bytes)

Releases every record in one shared slot through `func_020610f0`, following the
+0x1c next links until the chain ends; a null head does nothing. Evidence: the
0x10-byte table stride, the +0x1c reload after the release call and the loop in
the original.

### func_02061658 (64 bytes)

Returns the first record in `slot` whose +4 word equals `key`, or null when the
key is zero, the slot is empty or the chain ends without a match. Evidence: the
zero-key `moveq`/`bxeq` test and the +4 compare inside the +0x1c loop.

### func_020616c0 (44 bytes)

Resolves a public object pointer for the packed handle at `packed + 0`: the low
four bits select the shared slot, the upper 28 bits are the lookup key passed to
`func_02061658`, and a match is converted to the public pointer with
`func_020611d4` (record + 0x30). Returns null when no record matches. Evidence:
the `lsl #28`/`lsr #28` and `lsr #4` extraction plus the null and `func_020611d4`
tail paths.

## M2-T813 additions

No public source was found for this unit (it is not NitroSDK/NitroSystem code
reconstructed in pret projects), so the C below was written from the original
instructions. All names stay neutral. `func_020611cc` now returns
`Unk060014Record *` and the `func_020610f0`/`func_02061144` prototypes take the
record type; the generated code is unchanged.

### func_02060014 (92 bytes)

Copies the 24-byte constant template `data_0212e3a4` to the stack, creates an
object with `func_02060070(1, arg, &template, 3, 1)` and stores 1/20 into its
signed bytes +0x38/+0x37. Evidence: the `ldm`/`stm` 16+8 byte copy and the two
`strb` after the call.

### func_02060b18 (72 bytes)

Compares a caller (major, minor) word pair with the object's signed bytes
+0x38/+0x37: returns 1 when the pair is smaller, 0 otherwise; an object whose
two bytes are both zero always returns 0. Evidence: the `ldrsb`/`cmpeq` early
exit and the `movlt`/`movgt` lexicographic compare.

### func_02060e40 (104 bytes)

Fills a four-word rect: two metrics (`func_02061960`, `func_02061970` on the
cell's +0 handle) plus the cell's signed bytes +4/+5 are multiplied by the
cell's +0xc/+8 words and by (+0x14 + 1)/(+0x10 + 1).

### func_02060ed8 (104 bytes)

Forwards to the text draw `func_02059f70` (prototype as in
src/BattleShowingTask.c) with x offset by the rect's +8 word, y offset by the
fifth argument and the last argument incremented; skips the call when either
rect range (+4 - +0, +0xc - +8) is empty.

### func_020610f0 (84 bytes)

Releases a record once: returns if +2 is already set, otherwise releases the
first child's sibling chain (`func_020611a8`), the first child itself
(recursively), clears +0x24, unlinks the record from its parent
(`func_02061144`) and sets +2 to 1.

### func_02061144 (100 bytes)

Unlinks a record from its parent's child list: if it is the parent's first
child the head moves to +0x2c (whose +0x28 is cleared), otherwise the +0x28 and
+0x2c neighbours are joined. Then clears +0x20/+0x28/+0x2c.

### func_020616ec (68 bytes)

Public-pointer wrapper of `func_020610b8`: converts both pointers with
`func_020611cc` and returns 1, or 0 when either is null.

### func_02061750 (72 bytes)

Counts the children of the record behind a public pointer (+0x24 first child,
then +0x2c siblings); null pointer or no children yields 0.

## M2-T814 additions

Again no public source; written from the original instructions with neutral
names. The record view now names the +3 slot byte (stored by `func_020611dc`,
read by `func_020615ec`) and the four callbacks at +8/+0xc/+0x10/+0x14 (each
called with `record + 0x30`). The slot's +4 word is the list tail (written by
`func_02061280` when the last record is unlinked) and +8 the record count. The
owner view gains +0 handle, +0x14 text, +0x28 font id and +0x35/+0x36 spacing
bytes, all seen as loads in `func_02060170`/`func_020601dc`/`func_02060dd4`.

### func_02060170 (108 bytes)

Measures the owner's text with `func_02061a04(font, text, +0x35)` and draws it
through `func_021261d8(owner + 0xb0, x', y, 0, 0)`, where x' is x (align 0),
x - width (1), x - width / 2 (2) or 0 otherwise. Evidence: the `cmp r4,#0/1/2`
chain and the `addeq`/`asr #1` signed halving.

### func_020601dc (108 bytes)

Creates the owner's +0 handle with `func_02059d5c(a, b, font->+0x10->+0xc)`,
passes it the font's first halfword (`func_0206191c`, `ldrh`), then returns 0
after `func_02007e94` if the handle is null, else forwards handle +0x14 to
`func_0205b9a0` and returns 1.

### func_02060dd4 (108 bytes)

Zero-initialises a stack `Unk060014Cell`, fills it with the owner's font id and
spacing bytes and the span x..x+width-1 at row y (both row words = y), and
converts it with `func_02060e40`.

### func_020611dc (164 bytes)

Allocates `size + 0x30` bytes (`func_02052fe0`), stores key (u16, +0), slot
(+3), cleared +2/+4 and four callbacks, links the record into
`data_0216b440[slot]` via `func_02060ff0`, and returns the public object,
zero-filled with `func_02008848` when the last argument is set; null on
allocation failure. Needed the `if (record != 0) { ... }` shape so the failure
return sits at the end like the original.

### func_02061280 (104 bytes)

Calls the +0x14 callback, unlinks the record from its slot's doubly linked
list (+0x18/+0x1c, updating head +0 or tail +4), decrements slot +8, frees the
record with `func_02053000` and returns the next record.

### func_020612e8 (116 bytes)

Per-slot tick: records whose +2 count is non-zero are counted down and freed
through `func_02061280` when it hits zero; live records get their +8 callback.

### func_02061398 (108 bytes)

For each live record (+2 == 0) of the slot, calls +0xc when `func_020523a8()`
is 0, otherwise +0x10.

### func_020615ec (108 bytes)

Lazily assigns the record's +4 key with `func_020614d4(slot)`; returns 0 if it
stays zero, otherwise writes slot (low nibble) and key (upper 28 bits) into the
packed word and returns 1.

## Validation

`python3 tools/checksum.py` reports all artifacts byte-identical to the original.
`python3 tools/match_gate.py` reports all 39 C functions in the changed file at
100%. `python3 tools/anticheat.py` and the unit tests pass.

## Hard list

Through M2-T814 nothing was outstanding: all eight functions in M2-T814 match,
and so do the thirty-two added by M2-T810 through M2-T813. The remaining M2-T815 scanner is described below.

## M2-T815 additions

No public NitroSDK/MSL/pret source implements these text routines; the code
below was written from the delinked instructions. `include/libs/unknown/lib_02060014.h`
now also carries the borrowed 0xcc-byte `Unk060014TextObj` view (the object both
creators allocate), the five-word `Unk060014Buffer` stream cursor and the
`Unk060014Layout` block embedded at object +0x50. Offsets come from the loads
and stores in `func_02060070`, `func_02060600` and `func_02060b60`: +0x14 is the
halfword stream, +0x20/+0x24 the page range, +0x28 the font id, +0x35/+0x36 the
spacing bytes, +0x50.. the layout state (five column arrays at +0x5c/+0x70/
+0x76, pending characters at +0x93, operand at +0xa0) and +0xb0 the embedded
Unit125d84 bitmap owner (src/game/unit_02125d84.c).

### func_02060ff0 (200 bytes)

Inserts a record into the slot's key-sorted doubly linked list: an empty slot
becomes head and tail, otherwise the record goes before the head, after the
tail, or before the first record whose u16 key at +0 is larger; +8 is the
record count. Evidence: `ldm` of the head/tail pair, the three unsigned `ldrh`
compares, the func_02060fa0/func_02060fc8 inserts and the count increment.

### func_02060a48 (208 bytes)

Creates a text object through func_020611dc (0xcc bytes, slot 5, tick
func_02060a08, release func_020629c4, no zero-fill), stores the font id at
+0x28, builds the +0 handle with func_020601dc and returns the object; a failed
handle creation releases the record through func_02061424 and returns null.
The remaining stores reset the layout state and clear the embedded 0x1c-byte
Unit125d84 owner.

### func_02060070 (240 bytes)

Same 0xcc allocation with a clear, no tick callback; also stores the caller's
`unk0c` at +0xac and 8 at +0xa8, then builds the embedded Unit125d84 bitmap
with func_02125dcc(&object->unk_00b0, resource, unk0c, format 4, src, count) and
clears it with func_02125f60(..., 0). The original looks up and discards the
font record through func_0206190c; the call is kept because the callee is
external. `func_02060014` stamps its (major, minor) version pair on this object.

### func_020614d4 (280 bytes)

Allocates a 28-bit lookup key for a slot. The slot's +0xc counter is handed out
while it is at most 0x0fffffff; otherwise the live record keys are collected,
sorted with func_02013c68/func_020614c4, and the key after the last one, before
the first one, or the first gap is chosen. The 0x0fffffff bound, the count*4
allocation and the three key-selection branches are all in the original. The
counter store keeps the key register by disabling constant propagation locally
(see DEC-544).

### func_02060b60 (628 bytes)

Draws one page of the object's [unk_0020, unk_0024) stream. The line loop stops
at a control token whose func_02060ea8 skip lookup succeeds, accumulates glyph
advances (or the fixed advance when flag 0x20 is set) into the rect width, and
calls func_02060ed8 after func_02060b18 approves the pair. Layout state at +0x50
applies the +0x58 row shift and wraps at five line heights; a 0x8001 token
advances the page pair. Evidence: the flag/0x8001 compares, the *5 wrap and the
two identical func_02060ed8 calls. The page and draw labels are needed to keep
the original branch shape (see DEC-544).

### func_02060274 (908 bytes)

Consumes page commands from the halfword cursor. The 0x8001 line break
records up to ten pending counts and updates a five-entry ring of line starts
and lengths. In mode two an odd segment starts at glyph ten, whose pixel
offset comes from func_0206232c. A full wrapped page checks the following
halfword for 0x8002 before setting the continuation flag. Both stop paths
advance the cursor themselves. Otherwise the scanner advances past the token.
The casts on 0x801e and 0x801f differ because only 0x801e sign-extends the
operand. The inlined predicates preserve the separate Boolean results in
the original branches.

### Hard list

#### func_02060600 (1032 bytes)

Scans a halfword page, calls func_02060274 for commands, accumulates signed
column widths, clips glyphs to the canvas and selects draw callbacks from
the provider format. Flag 0x10 enables a second pass at (+1, +1).

The C reconstruction reached 99.86% in objdiff. A separate inline layout
reset matched the loop registers. The remaining difference follows the
func_02061970 call at 0x02060810. The original computes the line height in
r0 using spacing in r2, then multiplies by the row count in r1 and adds
the rectangle top in r3, leaving the result in r1. MWCC swapped r1 and r2
for the loads and wrote the result to r0. Splitting out the advance,
reordering the product, extracting inline helpers and a bounded permuter
search did not resolve it. Keep the scanner delinked. For a new scratch
use tools/decompme.py with func_02060600 and a signed halfword view of
layout +0x26 (ldrsh).

### Validation

Objdiff reports 100% for the six implemented M2-T815 functions.
