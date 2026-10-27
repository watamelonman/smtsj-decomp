# sdk_02056090

All twenty-four implemented functions (M2-T585 through M2-T587) match the original ARM instructions and relocations.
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
| `func_02056c90` | 28 | Calls the indexed work lookup, then passes its borrowed +8 queue and the value unchanged to 0x0205bff4. |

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
| `func_020569c0` | 36 | Reads denominator at work +0x2020 and numerator from the input pointer; calls the existing `_u32_div_f` relocation only for nonzero denominator and discards the result. The original reads both words before the branch. |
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
