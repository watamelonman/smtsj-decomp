# sdk_0205bf18

The TU contains a bounded record stack and a scanline-budgeted transfer ring.
Names remain the original neutral `func_` symbols because no matching public
source or format identity was established. The source search covered the
pret/pokeplatinum SDK integration and public NitroSDK/NitroSystem transfer and
VCOUNT references; no corresponding implementation was identified.

## Functions

| Symbol | Size | Result and observed contract |
| --- | ---: | --- |
| `func_0205bf18` | 184 | 100%. Locks provider 1, copies a 28-byte request into the 128-slot ring, resets progress, clears optional status bit 26, advances tail and unlocks. A full ring invokes the existing termination provider. |
| `func_0205bfd0` | 36 | 100%. Pops the record count at +0x2000 and saves the selected eight-byte record's first word at +0x2004; empty stacks are unchanged. |
| `func_0205bff4` | 24 | 100%. Returns a borrowed record pointer for an unsigned index below count, otherwise null. |
| `func_0205c00c` | 88 | 100%. Reads VCOUNT at 0x04000006. Outside scanlines 191–252 returns zero; inside, clamps signed bytes to `((252 - line) * 1800 / 3) * 4`, then rounds down to four bytes. The unfactored expression preserves the original signed multiply/divide sequence. |
| `func_0205c064` | 136 | 100%. Returns one if the request is already complete. Otherwise, when `func_0205c00c` grants a positive chunk, passes it at offset `size - remaining` to `func_02006c94` and then the transfer provider, advances progress, and reports completion. |
| `func_0205c0ec` | 220 | 100%. Saves interrupt state, drains the ring during scanlines 191–252, sets optional status bit 26, invokes completion callbacks and restores interrupt state. Stops on incomplete work or scanline 252. |

The header describes caller-owned requests, eight-byte records, and the original
work layout: stack count +0x2000, transfer callback +0x2010, ring +0x201c,
head +0x2e1c, tail +0x2e1e. Buffer and callback-context lifetime extends through
completion; enqueuing copies the descriptor rather than the buffer contents.

## Matching note

`func_0205c064` needs the chunk step in a `static inline` helper
(`Unk05bf18_CopyChunk`: destination, source, bytes, provider) with both pointer
expressions passed as arguments, and `s32` locals. With `source`/`destination`
written as ordinary locals the 34 instructions are the same but the registers
for the request, provider and chunk size are permuted.

## Validation

All six functions compare identically with the original. The build, match gate,
original-image checksum, anticheat and unit tests pass. The TU stays linked from
the delink until a human marks it `complete`.
