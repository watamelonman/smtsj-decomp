# libs/unknown/lib_020b80c8

This card recreates eight of the functions in the delinked
`libs/unknown/lib_020b80c8.c` range (`0x020b80c8..0x020b8ac8`). The unit is
still linked from its delinked original until a human marks it `complete` in
`config/arm9/delinks.txt`. All eight targets are 100% in objdiff and the
full-image checksum still matches.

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

## Hard list

None; every target matched.
