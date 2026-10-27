# libs/unknown/lib_020b80c8

M2-T511 recreated eight of the functions in the delinked
`libs/unknown/lib_020b80c8.c` range (`0x020b80c8..0x020b8ac8`); M2-T512 adds
six more. Fourteen of the fifteen functions in the unit are now C, all at 100%
in objdiff, and the full-image checksum still matches. `func_020b88ac` is
deferred (see the hard list). The unit is still linked from its delinked
original until a human marks it `complete` in `config/arm9/delinks.txt`.

## Identification and public source

The functions read the game's growth and level tables through the NitroSDK
archive accessors in `libs/NitroSDK/sdk_0204fce8.c`:

| Helper | Role |
| --- | --- |
| `func_020445d0(resource, index)` | resolve a resource handle: `func_0204459c` then `func_0204fdac(handle, index)`; index 1..3 select the record |
| `func_0204fde0(handle)` | data base of the `TBL1` record (`base + [handle + 4]`) |
| `func_0204fe18(handle)` | element count (`[handle + 8] / [handle + 0xc]`, or 0) |
| `func_020a1428(curve)` | load one curve descriptor into a 104-byte stack buffer via `func_02011810`; the growth code reads its +3 byte |

`func_0204fce8` maps resource ids 1..7 to 50-byte `TBL1` entries in
`data_0215eedc`; resource 4 is the level-table group used here. No matching
public NitroSDK/MSL source was found, so the C is written from the delinked ARM
instructions and relocations. Existing `func_` linker names are retained
because the symbol configuration is human-owned.

The callers fix the units: `ExpGauge_GetExpForNextLevel` and `CampStatus`
treat the results as experience/level values, while `func_02111e18` checks a
signed field against `func_020b8144(key, level)`. Level 99 is the cap
throughout; the table entries are 1-based (index `level - 1`).

## Function entries

- `func_020b80c8` (48 B): returns the 32-bit base experience for `level` from
  resource 4/1, or 0 at the level cap. Evidence: the `cmp #99; movge #0`
  guard and the `ldr [table + (level - 1) * 4]` at `0x020b80c8`.
- `func_020b80f8` (76 B): returns the 16-bit experience still needed for the
  next level of `curve` at `level`. The curve descriptor's +3 byte is the
  curve's base level; the index is `level + 1 - base`, clamped to 1..10, with
  100 returned when the curve has no remaining level. Evidence: the
  `ldrb/add/sub` at `0x020b80f8+0x3c..0x44`, the two clamps and the `ldrh` at
  `+0x74`.
- `func_020b8144` (16 B): default-curve thunk that calls
  `func_020b8154(curve, level, level)`. Evidence: `mov r2, r1` followed by the
  interworking `bx` to `func_020b8154` at `0x020b8144`.
- `func_020b8154` (72 B): total experience from `level` to `target_level` on
  `curve`, as `base(level) * next(target_level) / 100`; levels at or above 99
  return 0. Evidence: the #99 guard, the two table calls, the `0x51eb851f`
  reciprocal and the `lsr #5` division by 100 at `0x020b8154`.
- `func_020b819c` (68 B): consumes experience from `*remaining` for
  consecutive levels starting at `start`, stopping when a level costs more
  than is left or at 99, and returns the number of levels paid for. Evidence:
  the `cmp #99` exit, the unsigned `cost > *remaining` test and the loop
  increment at `0x020b819c`.
- `func_020b81e0` (96 B): the same walk as `func_020b819c`, but each level
  costs `base(level) * func_020b80f8(curve, start) / 100`. Evidence: the
  `func_020b80f8` call before the loop and the multiply/reciprocal/`lsr #5`
  inside it at `0x020b81e0`.
- `func_020b8240` (88 B): returns a 16-bit entry from resource 4/3 at
  `index - level + 10`, clamped to `[0, count - 1]`. Evidence: the `+ 10`
  offset, the signed negative clamp, the unsigned count comparison and the
  repeated `func_0204fe18` call at `0x020b8240`.
- `func_020b8628` (56 B): returns the 14-byte record for `index` from resource
  4/0, falling back to record 0 when `index` is out of range. Evidence: the
  14-byte `mla` at `0x020b8628+0x30` and the unsigned count test that clears
  the index.
- `func_020b875c` (168 B): expands curve record `index` into the 12-byte
  `GrowthBase` (two rate bytes, five weights, two base offsets). The record
  bytes are 10/11 (rates), 5..9 (weights) and 12/13 (bases, zero-extended).
  Evidence: the `ldrb`/`strb` sequence and the two `strh` at
  `0x020b875c+0x18..0x50`.
- `func_020b8804` (168 B): the same 12-byte expansion for unit resource `id`,
  whose rates are at +0x18/+0x19, weights at +0x1f..+0x23 and 16-bit bases at
  +0x14/+0x16. Evidence: the `ldrb`/`ldrh` offsets at `0x020b8804+0x28..0x78`.
- `func_020b88ac` (280 B): deferred, see the hard list.
- `func_020b89c4` (260 B): writes the block's max HP/MP as
  `hpBase + level*6 + hpRate*(Vi*3)/100` and
  `mpBase + level*3 + mpRate*(Ma*2)/100`, both capped at 999. The HP result is
  stored before the MP formula, and the MP copy of the incoming base is made
  after that store. Evidence: the two `0x51eb851f` divisions by 100, the 6/3
  level terms, the two 999 clamps and the early `strh [r1]` at `0x020b89c4`.
  (`Vi` is stats[1], `Ma` is stats[4]; see `CampStatus_CalcMaxHp/Mp`.)
- `func_020b8660` (252 B): resets the active area work record to curve
  `index` (values above four fall back to curve 0), seeds the five stats from
  record bytes 0..4, recomputes the derived fields and copies the limits.
  Evidence: the `cmp #5; movcs #0` clamp, the 0x20/0x6e/0x6f stores and the
  struct copy feeding `func_020b89c4` at `0x020b8660`.
- `func_020b8298` (220 B): raises the area work record by up to `levels`
  steps. Each step draws three weighted stats through `func_020b875c` /
  `func_020b88ac`, stops at the 99 counter and then rebuilds and copies the
  limits. Evidence: the 0x6e==99 guard, the three-iteration inner loop and the
  +0x6e increment at `0x020b8298`.
- `func_020b8374` (692 B): applies `levels` level-ups to an Area-layout unit
  record. Each level draws three weighted stats (raising the base and saved
  stat), then gives each of the five ids in `data_0213c4c0` an 11/99 chance to
  raise the matching stat, increments the level and adds 50 to the record's
  `+0x1c` field. It ends with the derived rebuild and limit copy. Evidence:
  the switch over the `func_020b88ac` result, the five-entry skill loop, the
  two counter bytes at +0x38/+0x39 and the `Get/SetRecordUnk1c` pair at
  `0x020b8374`. The third argument to `func_020b88ac` is 1 here (0 in
  `func_020b8298`); the callee does not read it.

## Hard list

- `func_020b88ac` (280 B, weighted stat draw). The body was reconstructed and
  matches every instruction except the final five-byte copy-back into
  `block->stats`: the original materialises the source address in `r3`
  (`add r3, sp, #0`) and then does `ldrb [r3, #n]`, while this mwcc build folds
  the same source to `sp`-relative `ldrb` in every formulation tried
  (explicit `u8 *`/`s8 *` alias, `u8` struct copy, post-increment copy, pointer
  declared before the draw loop, and a `static` inline helper). The result is
  276 bytes instead of 280 (about 84-94% fuzzy depending on the variant), so
  it is left out rather than faked. All earlier parts of the function are
  understood: the >=99 weight zeroing, `func_02050074(1, total-1)` and the
  cumulative-weight walk returning the stat index. A decomp.me scratch should
  focus on the copy-back register allocation. The two callers above are still
  at 100% because they pass the same three arguments (0 and 1 respectively)
  and the missing body links from the delink.
