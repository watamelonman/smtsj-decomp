# CRI 02085b80 helpers

M2-T710 implements eight ARM functions; all eight match at 100% in objdiff.
Names remain neutral because the instructions establish field behavior, but do
not establish the original API names. A public/known-source search for CRI ADX
Nintendo DS code found no matching source; implementation follows the original
ARM9 instructions and symbol relocations instead.

The private borrowed record view has stride 0x90. `data_02175584` contains eight
records. No helper allocates or retains caller storage. No module boundary
changes are introduced.

| Function | Instruction evidence and contract |
| --- | --- |
| `func_02085bd4` | Single `bx lr`: argument-free no-op hook. |
| `func_02085bd8` | Eight `strh` writes at record +0x2c, advancing by 0x90; accepts a halfword setting. |
| `func_02085bfc` | Sets signed halfword +0x26 and resets +0x28 to eight; null selects all eight pool records, otherwise updates one borrowed record. |
| `func_02085c40` | `ldrsh` at +0x26 returns a signed setting from a valid borrowed record. |
| `func_02085d2c` | Null/zero +0 guard returns; otherwise calls 02086070, releases embedded +0x34 through 0202a968, then clears +0x30 and the +0 halfword. |
| `func_02086058` | Calls 02085d5c on the record, then 0202ab30 on its embedded +0x34 context, returning the latter result. |
| `func_020860d4` | Saves halfword IME at 0x04000208, disables it, copies +0x1e/+0x1c to caller-owned halfword outputs, reads IME and restores it. Record and outputs must be valid. |
| `func_02086108` | Saves/disables halfword IME, subtracts the count from +0x1e and adds it to +0x1c with halfword truncation, reads IME and restores it. Record must be valid. |

## Validation

The original-object comparison is the acceptance test for this card; no new
behavioral tests are required. Halfword parameter types avoid compiler-added
loop conversion instructions. Local declaration order reproduces the original
loop register allocation without assembly or special-case behavior.

## M2-T711: additional lifecycle and buffer helpers

The public-source search for Nintendo DS CRI/ADX implementations found no matching
middleware source. These implementations follow ARM9 instructions instead. The
private record view now exposes borrowed buffer +4, setting +8, reset words
+0xc/+0x10, progress +0x14 and halfwords +0x18..+0x24. Ownership and module
boundaries are unchanged. Names stay neutral because original API names remain
unverified.

| Function | Instruction evidence and contract |
| --- | --- |
| `func_02085b80` | Clears the eight 0x90-byte records using the compiler clear intrinsic, resets 02175580, and installs settings one and two through the existing pool setters. No arguments or ownership transfer. |
| `func_02086140` | Saves/disables IME, clears +0x1a/+0x1c/+0xc/+0x10, sets +0x1e to 0x1800 and clears flag two; restores IME after its original readback. Requires a valid borrowed record. |
| `func_02086070` | Returns unless flag eight is set; stops the embedded provider, clears the flag, snapshots counters, adds pending bytes divided by two to +0x14 and clears +0x24. |
| `func_0208636c` | Transfers the unsigned count through 02086108 and 02086448; when flag four is set and count is at least two, sums absolute signed halfwords and divides by count shifted right one into +0x24. Returns count; samples remain caller-owned. |
| `func_02086acc` | Null or zero available count returns zero. Splits available bytes at 0x1800 using +0x1a and clears one or two borrowed buffer spans through 02008848, clears +0x2a and returns the snapshotted count. |
| `func_02085d5c` | Returns zero for active flag eight. Otherwise clears the borrowed buffer, resets counters, configures the +0x34 provider with its callback and record context, applies settings, clears +0x2a and sets flag eight. Returns the setup result. |
| `func_020863f0` | Snapshots the counters through 020860d4 and splits the available bytes at the 0x1800 boundary into two caller halfword outputs; returns the available count. The original predicates the `total > 0x1800` arm and updates both outputs inside each arm; writing the `>` arm first reproduces it exactly. |
| `func_02085c48` | Scans the eight records, initializes the first free embedded +0x34 provider from the incoming argument word, then installs channel-adjusted buffer (channel * 0x1800), size 16, length 0x1800, active flag one and the byte setting. Returns null on pool exhaustion or provider failure. |

All eight additions and all eight existing functions score 100% in a fresh
objdiff report. The indexed field stores in `func_02085c48` preserve the
original instruction order. See DEC-543 for the equivalent pool addresses.
There are no hard functions remaining on this card.

Other untranslated functions remain supplied by the delinked object. A human
must mark the TU complete before compiled C becomes the linked implementation.

## M2-T712: callback, rate mapping and buffer accounting

The public-source search for CRI/ADX Nintendo DS runtime C still found no
matching implementation. These three additions follow the delinked ARM
instructions and relocations. All three match 100% in objdiff. The private
record view keeps its original 0x90-byte stride; `unk_028` is an unsigned
format halfword because the original loads it with `ldrh`. No module boundary
or ownership change is introduced.

| Function | Instruction evidence and contract |
| --- | --- |
| `func_02085e14` | Provider completion callback registered by `func_02085d5c`. Mode 1 advances the write cursor at +0xc, consumes up to the pending count at +0x1c, adds half the consumed count to +0x14, and when flag two is clear compares +0xc with +0x10; a large unsigned difference invokes the hook at `data_02175580` with `data_02147608`, then resynchronises +0x1a modulo 0x1800 and +0x10. Other modes only advance +0xc and resynchronise +0x1a/+0x10. The tail always writes `0x1800 - +0x1c` to +0x1e. The function is `void`; the original leaves the tail result in r0. |
| `func_02085f30` | Maps rates 4091, 8182, 12273, 16364, 20455 and 24546 to formats 1..6 and scales the rate to 0x7fd8; any other rate selects format 8. A zero signed setting at +0x26 also forces format 8. The block size at +8 is `(s32)(0.5f + 523655.0f / rate)`. Active playback is stopped and restarted through 02086070/02085d5c. Returns the scaled rate. Caller 02085058 supplies exactly these rates. |
| `func_02086184` | Snapshots the circular-buffer space through 020863f0, clamps the requested count to 3072 and to the available bytes, rounds the count to the format block size, and writes the resulting sample count through `out`. Returns the adjusted byte count. Caller 02084a10 passes the record, the count and a stack halfword output, then forwards the result to 0208636c. |

## Hard list

`func_02086448` (1668 bytes) remains supplied by the delinked object. The
seven format cases were reconstructed from the instructions: format 8 copies
bytes, formats 5/6/3 use 5:8, 3:4 and 3:8 interpolation, format 4 averages
adjacent samples, and formats 2/1 use two- and three-level midpoint expansion
from the +0x2a history into 8/16 samples. The word-store cases use the
original packed form `(u16)low | ((u16)high << 16)`, and the loop bounds were
traced to `(count / 2) / 8`, `(count / 2) / 4`, `count / 8` and the
`count / 8` step-two form.

A standalone reconstruction of format 5 reproduced the original packing
expressions and the same instruction vocabulary, but the compiler scheduled
the source loads, the two word stores and the history update in a different
order, and the full function stayed well below the original size (about 1300
bytes versus 1668). Reordering declarations, splitting the averages into
signed locals, moving the history load/store and using explicit `u32` stores
did not reproduce the original schedule or the loop-bound division sequence.
The nonmatching definition was removed so the unit keeps the delinked body.
A human can open a scratch with `tools/decompme.py` for this hard-list entry.
