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
| `func_0205c748` | Converts the Q12 angle to the provider's 16-bit turn unless bit 23 of `flags` is set, scales the handle's fixed-point +0x1c/+0x20/+0x28 words by 1/4096, and forwards the handle's +0x10 index, +0x14/+0x18 offsets, +0x24 angle and +0x2c depth to `func_0205de40`. Evidence: the 0xb60b60b60b multiply, three 4096.0f divisions and the 0205de40 call at 0205c834. | 100% |
| `func_0205c848` | Same conversion and scaling as `func_0205c748`, forwarded to `func_0205dee8` (ascending range without a state reset). | 100% |
| `func_0205c948` | Same conversion and scaling as `func_0205c748`, forwarded to `func_0205df90` (descending range). | 100% |
| `func_0205cbc0` | Advances the primary track (mask 2) until the +0x3c position is bracketed, then, for a kind-0 or kind-3 record, advances the secondary track (mask 4); kinds 1 and 2 skip the second step. The kind is captured before the first advance. Evidence: the mask-2/mask-4 calls and the kind test at 0205cc7c. | 100% |
| `func_0205cce8` | Advances one track by `mask` until the +0x3c position is bracketed, caches the previous/current payloads selected by the mask (2 -> +8, 4 -> +0xc, 128 -> +0x20), clears status, and copies bit 11. Evidence: the two mask dispatches at 0205cd50/0205cdd4. | 100% |
| `func_0205d0fc` | Runs `func_0205d218`, `func_0205d2b0`, the five secondary tracks (masks 8/16/32/64/128), publishes +0x110 at +0x2c, and when all six checked tracks have status 5 either reconfigures via `func_0205c41c` or enters the done state. Otherwise increments +0x3c. Evidence: the six status tests and the +0x04 bit-0 branch at 0205d1cc..0205d214. | 100% |
| `func_0205d2b0` | Publishes the interpolated value for the two primary tracks. Each track advances when its current bound is reached, then either copies the cached payload (flag set) or interpolates/rotates by status (0 linear, 3 rotation through `func_02050224`). Evidence: the paired status/flag blocks and the 02050190/0200219c/02050224 calls. | 100% |
| `func_0205d46c` | Applies the kind-specific transition for the current primary record: kind 0/3 advances the primary track with mask 2, kind 2 seeds the four +0x120 point pairs, advances both tracks and copies the new record's payloads, kind 1 is a no-op. Evidence: the four-entry jump table at 0205d484 and the 0205cadc/0205cb38 calls. | 100% |
| `func_0205cadc` | Walks the 40-byte table (count at prefix +8) for the given record pointer and returns the next record, or 0 if it is last or absent. | not matched (hard list) |
| `func_0205cb38` | Scans the table past `after` and returns the first record whose 8-bit mask field (+0x24 bits 3..10) shares no bits with `mask` and whose 3-bit kind (+0x24 bits 0..2) is not 3; 0 if none. | not matched (hard list) |
| `func_0205ce88` | If the +0x3c position is before the current +0x58 record's +4 value, sets status +0x54 to 1. Otherwise steps +0x58 with `func_0205cb38(work, 1, prev)` until `prev+4 <= pos <= cur+4`, then caches both +4 bounds (+0x40/+0x44) and +0 payloads (+0x48/+0x4c), clears +0x54, and copies the record's bit-11 flag into +0x50. Status 5 if the table runs out. | 100% |
| `func_0205d218` | Turns status 4 into 5 and returns at 5. When the +0x44 bound is at or before the position, it shifts the cached bound and payload and steps +0x58 (mask 1), setting status 4 if there is no next record. Unless the status is 5, it publishes the +0x48 payload at +0x10. | 100% |
| `func_0205d5c0` | For a +0x90 record of kind 0 or 3 (four-entry jump table), steps +0x90 with mask 4 and caches its +0x0c and +4 words at +0x84/+0x7c, clears +0x8c/+0x88, and sets +0x88 from bit 11. Status 5 at +0x8c if there is no next record. Always returns 1. | 100% |
| `func_0205c41c` | Dereferences the handle at +0, selects a 12-byte prefix at resource +0x14 by index +0xc and resolves its +4 byte offset. Seeds all eight tracks from record zero, clears track 6's previous payload, seeks and samples, then restores the requested position after the update. | 100% |
| `func_0205cf3c` | Searches for enclosing bounds with `func_0205cb38`. Masks 8/16/32/64 select record offsets +0x10/+0x14/+0x1c/+0x18. Status 1 precedes the first bound, 0 indicates a cached pair, and 5 indicates exhaustion. | 100% |
| `func_0205d654` | Steps once at the current bound. Publishes the previous payload when held, otherwise the result of `func_02050190`, at work +0x14/+0x18/+0x2c for masks 2/4/128. Exhaustion sets status 4 for a final sample before retirement at 5. | 100% |
| `func_0205d880` | Uses the same end-of-track transition with `func_020501d0` for interpolation. The two store dispatches map masks 8/16/32/64 to work +0x1c/+0x20/+0x28/+0x24 for both held and interpolated values. | 100% |

The header names the work fields the helpers touch (+0x00 to +0x34 and
+0x3c), the eight 28-byte interpolation tracks at +0x40..+0x11f, and the four
+0x120 point pairs. It also names the 40-byte record's +0, +4, +8, +0xc and
+0x10..+0x20 words and its +0x24 bitfield (kind:3, mask:8, flag:1). Everything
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

The two codegen-sensitive forms that now match are recorded in DEC-549:
`func_0205cbc0` uses direct
`work->ch[]` field access (a local channel pointer changes the first payload
register), and `func_0205cce8` lists the no-op mask values as fallthrough cases
so mwcc emits the original 0..8 jump table instead of a compare chain.
