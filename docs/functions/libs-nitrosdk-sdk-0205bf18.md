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

### Attempt 2 follow-up

The requested sixth C definition is still unresolved. Reconstructed the chunk
helper again and compared its 34 ARM instructions directly against the delink.
The straightforward candidate still has the exact 136-byte instruction shape,
but the register assignment differs as described above. Additional experiments
covered all declaration permutations, register-qualified local/parameter subsets,
local size/progress snapshots, signed chunk and remaining types, expression and
load ordering, conditional/early-return forms, one-iteration loops, reuse of the
chunk variable for the completion result, and an inlined copy helper. None
produced the required register assignment. The definition remains omitted under
the card's hard-function rule; the six-function acceptance criterion is **not met**.
A successful match gate for the five existing definitions does not establish
completion of this card.

### M2-T224 resumed investigation

The inherited C candidate was present despite the earlier documentation saying
it was omitted. Direct inspection of the objdiff report measured it at
96.32353%; the other five functions were 100%. Its 34 instructions had the
original operations and length, with the register permutation described above.
Additional experiments covered equivalent completion-result control flow,
parameter aliases, integer address types, grouped chunk locals, inline chunk
helpers and compiler optimization settings. None obtained the original register
allocation. The unmatched candidate has now actually been removed, retaining
the original delinked implementation as required by the card's fallback rule.
The sixth-function reviewer request remains unresolved.

## Validation

The five implemented functions compare identically with the original. The
match gate does not independently enforce the card's six-function checklist;
its success must not be interpreted as completion of this card. The local
build, anticheat, all nine unit tests, match gate and original-image checksum
passed after removing the candidate. The TU remains linked from the original
delink pending human completion.
