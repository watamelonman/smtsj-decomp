# sdk_0205c3fc

Public-source lookup: searched the known NitroSDK reconstructions in
pret/pokediamond and pret/pokeplatinum for these small work-state helpers; no
matching implementation or layout was identified. The directory name alone does
not prove SDK provenance, so existing `func_` symbols and neutral field names
are retained. All contracts below come from the original ARM instructions.

| Function | Evidence and contract | Result |
| --- | --- | --- |
| `func_0205c3fc` | Stores the second argument at +0x30 and the third at +0; `game-unit-02065e88.md` records its caller forwarding two configuration values to a newly created handle. Work storage must be writable. | 100% |
| `func_0205c408` | Stores the selection word at +0x0c, clears the value register and tail-calls `func_0205c41c` with zero. The work must be initialized; the callee owns the full configuration rebuild. | 100% |
| `func_0205c6e0` | Stores constant 2 in the work word at +0x34. | 100% |
| `func_0205c6ec` | Stores constant 0 in the work word at +0x34. | 100% |
| `func_0205c6f8` | Stores constant 1 in the work word at +0x34. | 100% |
| `func_0205ca88` | Loads the pointer at +0x04 and the table pointer at +0x08, takes the index word at pointer +8, computes `index * 40 - 36` into the table, and returns that word. The offset addresses field +4 of the preceding 40-byte record; the index must be nonzero. | 100% |
| `func_0205caa0` | Returns the work word at +0x3c, which `func_0205c41c` clears during configuration. | 100% |
| `func_0205caa8` | Calls `func_0205c408` with the supplied value, then `func_0205c6e0`; saves the work pointer across both calls and returns void. | 100% |
| `func_0205c704` | Switch on the +0x34 state: 0 returns 1, 1 returns 0, 2 returns `func_0205d0fc(work)`, any other value returns 0. | 100% |
| `func_0205ca48` | Same switch without the call: states 0 and 2 return 1, state 1 and others return 0. | 100% |
| `func_0205cac0` | Calls `func_0205c41c(work, 0)` then `func_0205c6e0`, i.e. `func_0205caa8` without storing +0x0c. | 100% |
| `func_0205cadc` | Walks the 40-byte table (count at prefix +8) for the given record pointer and returns the next record, or 0 if it is last or absent. | not matched (hard list) |
| `func_0205cb38` | Scans the table past `after` and returns the first record whose 8-bit mask field (+0x24 bits 3..10) shares no bits with `mask` and whose 3-bit kind (+0x24 bits 0..2) is not 3; 0 if none. | not matched (hard list) |
| `func_0205ce88` | If the +0x3c position is before the current +0x58 record's +4 value, sets status +0x54 to 1. Otherwise steps +0x58 with `func_0205cb38(work, 1, prev)` until `prev+4 <= pos <= cur+4`, then caches both +4 bounds (+0x40/+0x44) and +0 payloads (+0x48/+0x4c), clears +0x54, and copies the record's bit-11 flag into +0x50. Status 5 if the table runs out. | 100% |
| `func_0205d218` | Turns status 4 into 5 and returns at 5. When the +0x44 bound is at or before the position, it shifts the cached bound and payload and steps +0x58 (mask 1), setting status 4 if there is no next record. Unless the status is 5, it publishes the +0x48 payload at +0x10. | 100% |
| `func_0205d5c0` | For a +0x90 record of kind 0 or 3 (four-entry jump table), steps +0x90 with mask 4 and caches its +0x0c and +4 words at +0x84/+0x7c, clears +0x8c/+0x88, and sets +0x88 from bit 11. Status 5 at +0x8c if there is no next record. Always returns 1. | 100% |

The header names the work fields the helpers touch (+0x00 to +0x10, +0x30 to
+0x58, +0x7c and +0x84 to +0x90). It also names the 40-byte record's +0, +4
and +0x0c words and its +0x24 bitfield (kind:3, mask:8, flag:1). Everything
else is padding. The provider retains ownership of the work area and of both
referenced tables.

## Hard list

- `func_0205cadc` and `func_0205cb38`: in the ROM, the loop bound
  `prefix->unk_08` is reloaded from memory every iteration (`ldr rX,[prefix,#8]`
  at the loop bottom). In `func_0205cadc` the in-loop `i + 1 == count` test
  still uses the pre-check value. mwcc hoisted the bound in every form tried:
  a for loop with a cached `count`, plain `prefix->unk_08`, `work->unk_04->unk_08`
  with no local, an inline accessor, a while loop, a continue-first body and a
  u8 flag. The `work->unk_08[i]` form does reproduce the per-iteration table
  reload in `func_0205cb38`. A `volatile` read reproduces the bound reload, but
  it breaks the pre-check CSE, so the original source was not volatile and that
  form was not used. These two need a decomp.me scratch.
