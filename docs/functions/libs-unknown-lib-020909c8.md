# libs/unknown/lib_020909c8

All three functions match at 100% with the configured mwccarm 2.0/sp1p5.
Existing `func_` linker names are retained because the symbol configuration and
delink ownership are human-owned. No public NitroSDK/MSL or middleware source
was located for this translation unit; the implementations were reconstructed
from the original ARM instructions and the records in
`config/arm9/relocs.txt` and `config/arm9/symbols.txt`. The TU remains linked
from its delinked original until a human marks it `complete` in
`config/arm9/delinks.txt`.

## Evidence used

- `config/arm9/symbols.txt` sizes: 0x14, 0x158 and 0x32c.
- Call relocations from `config/arm9/relocs.txt` (for example the calls at
  0x0208ff74, 0x0208ffa8 and 0x02090e78) fix the callee set and the argument
  setup.
- The IMA ADPCM step table at `data_0213bd08` (89 halfwords, 0x0213bd08) and
  the index-adjust table at `data_0213bcf8` (16 signed bytes end at
  `data_0213bd08`) identify the second routine as the standard IMA subband
  decoder; the clamp to 88 and the nibble masks are read directly from its
  instructions.
- The work-state offsets are not shared with another matched file: the
  structure in this TU is local because no header in `include/**` describes it.

## Work-state layout (as observed)

`Work090b34` is a partial, borrowed view. Only the fields the routine touches
are named; `pad_*` covers the untouched gaps so the offsets stay exact.

| Offset | Meaning |
| --- | --- |
| 0x094 | borrowed 28-byte entry array |
| 0x0b2 | signed availability count built from the provider area |
| 0x0bc | entry count used by the identifier scan |
| 0x150 | text buffer passed to the label setter |
| 0x15c | 24 item pointers (`items[i] == 0` means "unused slot") |
| 0x2f4/0x2f6 | cleared halfword counters |
| 0x2f8 | 30 requested identifiers (`ids[j]`) |
| 0x352/0x353 | saved selector byte and cleared flag |
| 0x354 | 30-byte selected-entry list |
| 0x390 | cleared word followed by the four-word window list |
| 0x3d4 | borrowed display wrapper |
| 0x40c | 12 display slot pointers |

## func_020909c8 — 20 bytes

Copies the packed stream header's step index and signed predictor into the
caller's two-word decoder state. The byte load feeds the index word and the
halfword load feeds the signed sample; no other header field is read. The
header and state are both caller-owned.

## func_020909dc — 344 bytes

IMA ADPCM decoder. For each input byte it decodes the low nibble first and then
the high nibble, packing the two signed PCM16 results into one 32-bit output
word. `DecodeNibble` keeps the predictor clamped to -32768..32767 and the index
clamped to 0..88, and advances the index from the signed nibble table. The
caller supplies `count` input bytes and `count` word-aligned output words.

## func_02090b34 — 812 bytes

Refreshes the selection and display state for the shop/menu window. It:

1. clears the counters and flags observed at 0x02090b3c, resets the 12-word
   window list through `Unk0bcef4_Unk_0bcef4`, and sends the initial pair
   `(17, 6)` to the UI helper;
2. counts the non-negative bytes of the provider area's 12 availability slots
   (`Unk02e000_GetWorkArea`), storing the result in the signed availability
   count;
3. clears `selected[]`, then scans all 30 requested identifiers against the
   entry array and records, in discovery order, the entry index of each match;
4. hands `selected[0]` to `Unk090e60_Unk_0937a0`, clears the 12 display slots
   and re-marks the slots that are inside the active window and whose selection
   flag is set;
5. when the UI provider requests it, resolves the resource/label pair and sets
   the label with the first usable item's text; otherwise it forces the
   provider's zero state;
6. finally updates the highlighted entry and the display wrapper's mode words.

The two scan loops intentionally use separate index locals: the original keeps
the identifier cursor, the entry-scan index and the window list's relative
index in different registers, and the block-scoped `k` reproduces that
allocation. See DEC-039 for the register-allocation evidence. All borrowed
pointers and the display wrapper remain owned by the provider; this routine
does not retain storage.
