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
| `func_0205c064` | 136 | Remains delinked; see hard list. Prepares and copies a budgeted request chunk and reports completion. |
| `func_0205c0ec` | 220 | 100%. Saves interrupt state, drains the ring during scanlines 191–252, sets optional status bit 26, invokes completion callbacks and restores interrupt state. Stops on incomplete work or scanline 252. |

The header describes caller-owned requests, eight-byte records, and the original
work layout: stack count +0x2000, transfer callback +0x2010, ring +0x201c,
head +0x2e1c, tail +0x2e1e. Buffer and callback-context lifetime extends through
completion; enqueuing copies the descriptor rather than the buffer contents.

## Hard list

- `func_0205c064`: a readable candidate produced the exact 136-byte instruction
  sequence but different register allocation. The original uses r6 for the
  request, r5 for the callback, r4 for chunk bytes, r7 for remaining bytes and
  then destination, r8 for source, and r9 for offset. The candidate instead
  used r5/r4/r7/r8/r6/r9 respectively. Tried signedness, declaration order
  and scope, initialized declarations, register qualifiers, conditional
  assignment, early-exit control flow, and helper definition ordering.
  No candidate reached 100%, so its definition is omitted for a human scratch.
  Its algorithm is: return one if progress >= size; save remaining=size-progress;
  obtain signed chunk bytes from `func_0205c00c`; when positive, derive
  offset=size-remaining, call `func_02006c94(source+offset, bytes)`, invoke
  the copy provider with source+offset, destination+offset and bytes, then
  increment progress. Return the unsigned comparison progress >= size.

## Validation

The five implemented functions compare identically with the original and pass
objdiff's match gate. Anticheat, all nine unit tests and the checksum gate pass.
The TU remains linked from the original delink pending human completion.
