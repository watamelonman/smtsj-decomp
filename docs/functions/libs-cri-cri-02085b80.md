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
| `func_020863f0` | Not implemented: snapshots counters and splits available bytes at the 0x1800 boundary into two caller halfword outputs; returns available bytes. See hard list. |
| `func_02085c48` | Not implemented: scans eight records, initializes the first free embedded provider using the incoming argument words, and installs channel-adjusted buffer, size, setting and active flag. Returns null on exhaustion/provider failure. See hard list. |

All six retained additions compare at 100% in objdiff, as do the eight existing
functions. Local validation: match gate (including build), anticheat, nine Python
unit tests and original-image checksum. No behavioral tests were added because
this card uses the original object as its acceptance oracle.

## Hard list

- `func_020863f0` (88 bytes): ordinary typed C reproduced the counter snapshot
  and split behavior, but the compiler predicates both branches into 84 bytes.
  A halfword temporary forces the original branch shape but adds two conversion
  instructions (96 bytes). Tried signed/unsigned total types, halfword and word
  temporaries, output qualifiers, store order and early returns. No body is
  retained; original delink remains authoritative. Suitable for a human
  `tools/decompme.py` scratch.
- `func_02085c48` (228 bytes): reconstructed the pool scan, provider initialization,
  incoming argument-word address, aliases and buffer setup. A variadic prototype
  with an addressable third word reproduces the saved argument area. Returning
  the indexed pool entry gives the correct size, but instruction scheduling
  hoists alias-base loads and uses r8 where the original reuses r5. Tried typed
  record aliases, scalar and pointer buffer types, array extents and qualifier
  variants. No body is retained; original delink remains authoritative. Suitable
  for a human `tools/decompme.py` scratch.

Other untranslated functions remain supplied by the delinked object. A human
must mark the TU complete before compiled C becomes the linked implementation.
