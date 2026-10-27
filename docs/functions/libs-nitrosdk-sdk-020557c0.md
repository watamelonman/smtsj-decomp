# sdk_020557c0 — M2-T484 / M2-T485 / M2-T486 / M2-T487

The twenty-seven requested ARM functions are implemented in readable C and each reports
100% in `build/report.json`. Remaining functions stay in the delinked object;
this change does not mark the translation unit complete.

Public-source reconnaissance searched pret/pokeplatinum and NitroSDK/NitroSystem
background/palette APIs before reconstruction. No matching public implementation
was identified for these wrappers. Names remain the original neutral symbols;
the contracts below come from the target instructions and immediate providers,
not an assumed SDK API identity. No allocation or ownership transfer is added.

| Function | Contract and instruction evidence | Match |
| --- | --- | --- |
| `func_020557c0` | Forwards borrowed source pointer, byte offset and byte count unchanged to `func_02004aec`; the original loads that address into IP and tail-calls it. The provider adds the offset to its selected destination base. | 100% |
| `func_02055874` | Looks up the selected record through `0205410c`, obtains its byte count through `020557cc`, then passes index, borrowed source and count to `0205589c`. The helper's size depends on record words +0 and +4. | 100% |
| `func_02055990` | Forwards engine selector, slot and borrowed source to `020559a0` with count one. That provider converts slot/count to bytes by shifting five, flushes the source cache range, and chooses the main/sub palette transfer. | 100% |
| `func_020559e8` | Forwards engine selector, slot and borrowed source to `020559f8` with count one. Its provider shifts slot/count nine and chooses normal or extended palette loading. | 100% |
| `func_02055ab0` | ORs flags into caller-owned byte +0x10. Only the low eight result bits are stored; all other record bytes remain untouched. Evidence: LDRB/ORR/STRB. | 100% |
| `func_02055d2c` | Calls `02055ce4` for indices 0 through 7 in ascending order. That provider checks the pointer at record +0x20 and dispatches using flag bits at +0x10. Evidence: increment, compare with eight, signed less-than loop. | 100% |
| `func_02055d84` | Returns 32768 for selector zero, otherwise 65536. Evidence: CMP and conditional immediate moves. Selector meaning and result units remain unproven. | 100% |
| `func_02055d94` | Returns 32 for selector zero, otherwise 64. Evidence: CMP and conditional immediate moves. Selector meaning and result units remain unproven. | 100% |

## Validation

The card explicitly sets `tests_required = false`; instruction matching is the
acceptance test for these small wrappers. The match gate built the project and
verified all eight implementations at 100%. Anticheat, the repository unit tests
and checksum verification were also run. The checksum uses the existing delink
selection, as required until a human marks this unit complete.

## Hard list

None of the eight requested functions is deferred.

## M2-T485

Public-source reconnaissance checked the related [pret/pokeplatinum background
APIs](https://github.com/pret/pokeplatinum/blob/main/docs/2d_rendering.md).
No identical implementation was identified; these routines were reconstructed
from target instructions. Private record views describe only observed offsets;
records and buffers remain provider-owned. Original neutral symbols are retained.

| Function | Contract and evidence | Match |
| --- | --- | --- |
| `func_020558dc` | Reads stride from 0212e2ec indexed by kind; doubles it for kinds 2/8 when format +0xc equals one. Caller supplies a valid kind/table index. | 100% |
| `func_02055cb0` | If pixels +0x24 exist, fills size +0x20 bytes with zero using 02008848, then sets dirty mask two through 02055ab0. | 100% |
| `func_02055d4c` | Maps unsigned x/y boundaries strictly greater than 32 to pages 0..3; the y-only case returns two for layout three, otherwise one. | 100% |
| `func_02055ac0` | If kind and map +0x1c are nonzero, uploads the map through 02055874 and clears dirty mask one. | 100% |
| `func_02055fcc` | Uses layout +4 to index width/height halfword tables 0212e310/0212e328; stores the low value byte at pixels[y*width+x] only inside bounds. Caller supplies a valid layout and allocated pixels. | 100% |
| `func_0205589c` | Performs record lookup, cache flush 02006c94 and indexed 02143b70 transfer with offset zero. Source remains borrowed; index must be valid for both providers. | 100% |
| `func_02055afc` | If kind and pixels +0x24 are nonzero, uploads size +0x20 at slot zero through 0205590c and clears dirty mask two. | 100% |
| `func_020559a0` | Converts slot/count to bytes with unsigned shifts by five, flushes source, then calls main 020046b4 for engine zero or sub 02004708 otherwise. | 100% |

All eight report 100% in the objdiff match gate; no functions are added to the
hard list. Tests are not required by this card: matching instructions provide
the acceptance check. The full build, checksum, anticheat and repository tests
are run with the TU still linked from the delink.

## M2-T486

The eight remaining requested helpers are implemented in C and all report 100%
in the match gate. They are reached only through the record-based update path;
buffers and records remain provider-owned and no ownership changes.

| Function | Contract and evidence | Match |
| --- | --- | --- |
| `func_02055ce4` | Reads size +0x20 and returns early when zero; otherwise services dirty flag one through 02055ac0 and flag two through 02055afc. Evidence: word load, test, then two independent byte-bit tests. | 100% |
| `func_0205590c` | Flushes the borrowed source with 02006c94, then dispatches through 02143b30 at offset zero for kinds 5/6/7, or through 02143b50 at slot times the 020558dc stride otherwise. A three-case switch reproduces the original cmp/cmpne chain. | 100% |
| `func_02056008` | Requires pixels +0x24; kinds 8, 2 and 5 dispatch to 02055f34, 02055ea8 and 02055fcc respectively, then dirty mask two is set. Unsupported kinds still set the mask. | 100% |
| `func_02055ea8` | Rejects x/y outside the layout tables 0212e320/0212e318, selects the page base through 02055e44 from x/8 and y/8, then calls the 4bpp writer for format zero or the row-major writer for format one. | 100% |
| `func_02055f34` | Rejects x/y outside record width/height, computes tile index `(y/8)*(width/8) + x/8 + 1`, scales it by the 02055d94 stride and dispatches by format. The plus one reserves the first tile. | 100% |
| `func_02055da4` | Writes one 4bpp pixel in column-interleaved storage: x bit two selects the halfword, y selects four halfwords, and the low two x bits select the nibble. Evidence: TST/MOVNE for the halfword select plus per-nibble mask. | 100% |
| `func_02055df8` | Writes one 4bpp pixel in row-major storage: `(y&7)<<2` selects the row of four halfwords and `(x&7)>>1` the halfword; x parity picks the nibble. The separate ty/tx temporaries reproduce the original y-then-shift scheduling. | 100% |
| `func_02055e44` | Returns a borrowed tile pointer: page size from 02055d84 times 02055d4c's page, stride from 02055d94, then the wrapped 32x32 tile index. The result is a provider-owned `u16` pointer. | 100% |

No function from this card is deferred. Tests are not required by the card;
instruction matching is the acceptance check, and the full build, checksum,
anticheat and repository tests pass with the TU still linked from the delink.

### Symbol integration prerequisite

The protected symbol configuration does not currently declare data_0212e2ec,
data_0212e310 or data_0212e328 (nor relocations at 02055908, 02056000 and
02056004). The C declarations name those observed table addresses. A human must
establish those symbols/relocations before marking the whole TU complete; the
current match gate accepts their relocations and checksum uses the delink.

## M2-T487

The three remaining requested helpers are implemented in C and report 100% in
the match gate. They sit on the same record/map path as M2-T484..T486: the
record and map buffer remain provider-owned and no ownership changes. The
public-source reconnaissance recorded in the earlier sections found no matching
implementation of these size/fill routines; the contracts below come from the
target instructions and immediate providers.

| Function | Contract and evidence | Match |
| --- | --- | --- |
| `func_020557cc` | Returns the record's byte size from kind/layout. Kind 8 is the conditional immediate 2048; kinds 2 and 3 dispatch on layout through four-entry jump tables and shift a base of 2 or 1 (2→2048/4096/4096/8192, 3→256/1024/4096/16384). Other kinds return zero. | 100% |
| `func_020559f8` | Uploads `count << 9` bytes. 0200389c/020038fc report whether extended palette loading is available for the engine; 02006c94 flushes the borrowed source, then the normal 020046b4/02004708 or extended 0200500c/020051d4 provider is used, the extended path bracketed by 02004f6c/0200507c or 020051bc/02005238. | 100% |
| `func_02055b40` | Fills the map pointer at record +0x1c, then marks dirty flag one through 02055ab0. Kind 2 writes sequential halfwords, one 32x32 block per 2048 bytes of the 020557cc size. Kind 3 writes sequential bytes for layout 0..3 (16/32/64/128 loops); layouts outside 0..3 leave the original loop counters indeterminate, so callers must pass a valid layout. Kind 8 writes a halfword tile grid: tiles inside the width/height `>> 3` rectangle are numbered sequentially from `(value << 12) + 1`, other tiles store `value << 12`. | 100% |

All three are 100% in the objdiff match gate. The card sets
`tests_required = false`, so instruction matching is the acceptance check; the
full build, checksum, anticheat and repository tests also pass with the TU still
linked from the delink. None of the three is deferred.
