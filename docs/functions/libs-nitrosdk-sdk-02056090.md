# sdk_02056090

All thirty implemented functions (M2-T585 through M2-T588) match the original ARM instructions and relocations.
The remaining functions in this partial TU stay supplied by the delinked object.

Public-source lookup: inspected the pret/pokediamond NitroSDK tree and
[GX.c](https://github.com/pret/pokediamond/blob/master/arm9/lib/NitroSDK/src/GX.c).
Its graphics-mode routines do not establish identities for these wrappers;
neutral existing symbols are retained. Implementations follow the original
instructions rather than claiming an upstream API identity.

| Function | Bytes | Evidence and contract |
| --- | ---: | --- |
| `func_02056090` | 28 | Reads/writes volatile sub DISPCNT at 0x04001000; clears bits 5..6 then ORs caller-positioned bits. |
| `func_020560ac` | 32 | Reads/writes volatile main DISPCNT at 0x04000000; applies mask 0xffbfff9f then ORs caller-positioned bits. |
| `func_02056110` | 24 | Returns provider-owned base 0x02160f60 plus signed index times 0x3a34. Caller supplies a valid index. Only the queue prefix at +8 is exposed privately. |
| `func_02056420` | 4 | Original is exactly `bx lr`; this hook intentionally performs no work. |
| `func_02056bbc` | 20 | Replaces bits 10..11 of the halfword at +4 with the caller's unshifted two-bit value. Caller owns the attribute record. |
| `func_02056bd0` | 28 | Clears word +0 bits 10..11, setting bit 10 for any nonzero enable argument. Caller owns the attribute record. |
| `func_02056bec` | 24 | ANDs word +0 with 0xc1fffcff. Caller owns the attribute record; meanings of the cleared fields remain unproven. |
| `func_02056c90` | 28 | Calls the indexed work lookup, then passes its borrowed +8 queue and the value unchanged to 0x0205bff4, returning the provider result. |

No new tests are required by either card. Direct comparison of all sixteen compiled
functions against the ROM verifies instruction words, sizes, and relocations;
objdiff is the acceptance oracle. Private layout views add no module boundary
or ownership change.

Hard list: none of the requested functions.

## M2-T586

The public-source search also checked the same pret/pokediamond `GX.c` for
these display setters. No matching wrapper identity was established; the
existing neutral symbols are retained. The remaining routines follow their
instruction-established offsets and provider relocations.

| Function | Bytes | Evidence and contract |
| --- | ---: | --- |
| `func_020560cc` | 36 | Reads/writes volatile sub DISPCNT at 0x04001000, ANDs with 0xffcfffef, ORs caller-positioned bits. |
| `func_020560f0` | 32 | Same mask and update for main DISPCNT at 0x04000000. |
| `func_02056424` | 40 | Calls indexed work lookup; separately stores state 2 for nonzero mode or 1 otherwise at +0, then the supplied value at +4. Volatile access preserves the two ordered provider-work stores. |
| `func_0205665c` | 44 | Calls fill provider 020086a0 with value 0xc0, borrowed destination and size 1024; clears halfwords +0x400 and +0x402. Caller supplies at least 1028 bytes. |
| `func_02056748` | 52 | Looks up work, returns if state +0 is zero; otherwise resets embedded buffers at +0x2e28 and +0x342c. Work remains provider-owned. |
| `func_020569c0` | 36 | Reads denominator at work +0x2020 and numerator from the input pointer; returns the existing `_u32_div_f` result for a nonzero denominator, or the numerator otherwise. The original reads both words before the branch. |
| `func_02056b94` | 40 | Preserves word +0 under 0xfe00ff00, installs y modulo 256 at bits 0..7 and x modulo 512 at bits 16..24. Attribute storage stays caller-owned. |
| `func_02056c54` | 60 | Calls indexed work lookup and forwards its +8 queue with four unchanged words to 0205be68, including the fourth stack argument. No ownership transfer. |


## M2-T587

Public-source lookup rechecked the pret/pokediamond NitroSDK source tree and
[GX.c](https://github.com/pret/pokediamond/blob/master/arm9/lib/NitroSDK/src/GX.c),
including its main/sub graphics-mode routines. No matching upstream identity
was established for these wrappers; existing neutral symbols are retained.
The implementation follows the original ARM instructions and relocations.

| Function | Bytes | Evidence and contract |
| --- | ---: | --- |
| `func_020563dc` | 68 | Returns width times height divided by two for format 3, unchanged for 4, doubled for 7, and zero otherwise. Multiplication and shifts use unsigned 32-bit arithmetic. |
| `func_0205657c` | 72 | Clears both indexed work records' +0/+4 words; calls 02056128(0, 0) each iteration and sets shared 02143b90 +0x10 to all ones. Provider retains storage. |
| `func_02056688` | 76 | For each active work record, resets the buffer at +0x2e28 plus signed byte +0x3a32 times 0x604. Selectors must address valid provider-owned buffers. |
| `func_02056c04` | 80 | Looks up work, flushes the borrowed source through 02006c94, then uploads with 02004810 for index zero or 02004864 otherwise. Offset and count are in eight-byte entries; source must span count entries. |
| `func_02056900` | 84 | Returns for inactive work; otherwise forwards the input, value and mode to 0205677c with buffer +0x2e28 + (1 - signed byte +0x3a30) times 0x604. Work and input remain borrowed. |
| `func_02056128` | 100 | Reads DISPCNT bits 8..12, updates field bit 4 from the enable argument, and writes that field back. Zero selects main 0x04000000; nonzero selects sub 0x04001000. |
| `func_02056954` | 108 | Walks caller-owned eight-byte entries. Word-zero bits 8..9 form flags; unless flags are 0x100 or 0x300, bits 28..29 are included. Flags equal to 0x200 are excluded; other entries pass to 02056900 with value all ones and supplied mode. Zero count does no work. |
| `func_020566d4` | 116 | Brackets a two-record loop with 020059d8(1)/020059a8(1). Active records flush 0x604 bytes from the buffer selected by signed byte +0x3a32; that selector is then copied to +0x3a31. Storage remains provider-owned. |

All eight requested functions match at 100% in objdiff, including relocations.
No new tests are required by this card; compiled object comparison is the
acceptance oracle. No module boundary changes or non-obvious design decisions
were introduced. Hard list for M2-T587: none.


## M2-T588

Public-source lookup inspected the
[pret/pokediamond NitroSDK source tree](https://github.com/pret/pokediamond/tree/master/arm9/lib/NitroSDK/src).
Its GX routines do not establish an upstream identity for these queue and
attribute wrappers. Existing neutral symbols are retained; comments cite the
original instruction constants, offsets and calls instead.

| Function | Bytes | Evidence and contract |
| --- | ---: | --- |
| `func_020565c4` | 152 | For each active record, copies pending selector +0x3a31 to current +0x3a30, sets opposite +0x3a32, and uploads 128 eight-byte entries through 02056c04. Nonzero work +4 invokes the original empty hook with 0x60 and index. Work stays provider-owned. |
| `func_0205633c` | 160 | Unsigned flag switch maps 1, 2, 8, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70 and 0x100 to 0x40; 3 maps to 0x400040; all others map to zero. |
| `func_020569e4` | 176 | Looks up active work and queue entry; state one derives color from entry word-one bits 22..25 (format 3 selects zero, others one), other active states select zero. Calls 020569c0 and forwards the resulting tile plus caller fields to 02056a94. Null lookup leaves output untouched. |
| `func_02056274` | 200 | Unsigned flag switch maps 0x20/0x40/0x60/0x100 to 0x10; 0x10 to 0x100010; 1/2/8/0x30/0x50/0x70 to 0x200010; 3 to 0x300010; others to zero. |
| `func_0205618c` | 232 | Nonzero mode maps configurations 0x40/0x400040 to 128/256. Zero mode maps 0x10/0x100010/0x200010/0x300010 to 32/64/128/256. Other configurations yield zero. |
| `func_02056a94` | 256 | Active work builds caller-owned word zero from positioned bits, state-derived mode (zero for state one, three otherwise), affine flag 0x300 and color shifted 13 where mode permits. Writes tile OR palette shifted 12 to halfword +4. The repeated branches follow the original attribute-building structure. |
| `func_0205644c` | 304 | Unimplemented: active-record initialization uses fixed callback tables 0x0212e330/0x0212e338, queue initializer 0205bcf8, double-buffer reset and display enable. See hard list below. |
| `func_0205677c` | 388 | Unimplemented: appends a six-byte attribute, with 128-entry capacity; searches/adds up to 32 four-word matrices, writes shifted coefficients and installs matrix index. See hard list below. |

The six added functions and all 24 preceding functions report 100% in objdiff.
Corrected earlier queue lookup and arithmetic return types to expose the original
r0 results to 020569e4; those functions still report 100%. The empty hook now
accepts the bits/index observed at its callers. No boundary or ownership changes.
The card requires no new tests; objdiff is the acceptance oracle. Anticheat,
nine existing unit tests, match and checksum gates passed locally.

### Hard list for M2-T588

- `func_0205644c`: reconstructed provider dispatch, configuration switches,
  queue initialization and selector updates. Absolute-address table views
  compiled to folded address arithmetic (76.64%). External table declarations
  reached 98.68%, but introduced relocations absent from the original, so were
  rejected. Inline table accessors and optimization levels two/three did not
  resolve the address generation. Candidate removed; original delink retained.
- `func_0205677c`: reconstructed capacity checks, four-coefficient search,
  matrix insertion, coefficient writes and attribute copy/index update.
  Tested structured eight-byte entries, loop forms, inline comparison and
  optimization levels two/three. Best experiment (level two with volatile
  matrix-count loads) reached 96.91%; register allocation and coefficient
  addressing still differed. Candidate and experimental qualifiers/pragmas
  removed; original delink retained. These two routines need human decomp.me
  scratches via `tools/decompme.py`.
