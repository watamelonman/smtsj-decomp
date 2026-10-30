# src/game/unit_0206fb70.c

## M1-T934 — verified against original ARM

All eight functions match at 100% in objdiff. Parameters use signed words for
arithmetic, a typed animation view for channel updates, and object pointers for
field forwarding. Names retain their configured neutral meanings.

- `Unk06fb70_Unk_0717c0` (0x020717c0, 36 bytes): adds the result of
  `func_0206d68c(2, value, 100)` to the signed word at object +0x120.
- `Unk06fb70_Unk_06fb70` (0x0206fb70, 44 bytes): calls 0x02007e94 on a
  zero time delta, then divides the value delta shifted by 12 by the time delta
  shifted by 12 using 0x0200219c. Arithmetic follows the original ARM word operations.
- `Unk06fb70_AddClamped` (0x020713fc, 48 bytes): adds a signed delta to a
  writable accumulator and clamps above the limit for nonnegative deltas or
  below it for negative deltas. The name is supported by the compare/store sequence.
- `Unk06fb70_Call_07142c` (0x02071508, 52 bytes): forwards seven word
  arguments to 0x0207142c, inserting zero as the sixth argument.
- `Unk06fb70_Call_071898` (0x02071974, 52 bytes): the same argument
  contract for target 0x02071898. Both names follow their observed BL targets.
- `Unk06fb70_Call_0703b4` (0x02071d28, 68 bytes): forwards object views at
  +0x16c, +0x2c, +0x28, +0x30, +0, +0xc, +0x18, +0x34 to 0x020703b4.
  The caller supplies a live object covering those offsets.
- `Unk06fb70_Unk_070114` (0x02070114, 84 bytes): advances channel 1 only
  when its signed state is below four. Expired ticks reset tick and velocity
  before calling 0x02070758; otherwise it clamps the position increment.
- `Unk06fb70_Unk_070168` (0x02070168, 84 bytes): channel 2 counterpart,
  selecting the next key through 0x02070834 on expiry.

Evidence: original instructions at each address, including field offsets,
signed comparisons, constants and BL targets. No higher-level effect semantics
are inferred. Existing C bodies were already present when this card started.

### Hard list for M1-T934

None.

## M1-T935 — verified against original ARM

All eight functions match at 100% in objdiff. The six per-channel advances reuse
the `Unk06fb70Anim` view: each returns when its signed key state is at least 4,
otherwise increments its tick, and either selects the next key on expiry or
clamps the channel position. The two manager teardowns use the same
`Unk06fb70Mgr` layout. Evidence is the original instruction sequence at each
address (field offsets, signed compares, loop bound 50 and BL targets).

- `Unk06fb70_Unk_0701bc` (0x020701bc, 84 bytes): advances channel 3. It exits
  when `state[3] >= 4`; when `tick[3]` exceeds `limit[3]` it resets the tick and
  velocity and calls 0x02070950 to pick the next key, otherwise it clamps
  `pos[5]` by `vel[5]` within `max[5]`.
- `Unk06fb70_Unk_070210` (0x02070210, 84 bytes): channel 4 counterpart using
  `state[4]`, `tick[4]`, `limit[4]`, `pos[6]`, `vel[6]`, `max[6]` and selecting
  the next key through 0x02070a6c.
- `Unk06fb70_Unk_070264` (0x02070264, 84 bytes): channel 5 counterpart using
  `state[5]`, `tick[5]`, `limit[5]`, `pos[7]`, `vel[7]`, `max[7]` and selecting
  the next key through 0x02070b88.
- `Unk06fb70_Unk_0702b8` (0x020702b8, 84 bytes): channel 6 counterpart using
  `state[6]`, `tick[6]`, `limit[6]`, `pos[8]`, `vel[8]`, `max[8]` and selecting
  the next key through 0x02070cc0.
- `Unk06fb70_Unk_07030c` (0x0207030c, 84 bytes): channel 7 counterpart using
  `state[7]`, `tick[7]`, `limit[7]`, `pos[9]`, `vel[9]`, `max[9]` and selecting
  the next key through 0x02070df8.
- `Unk06fb70_Unk_070360` (0x02070360, 84 bytes): channel 8 counterpart using
  `state[8]`, `tick[8]`, `limit[8]`, `pos[10]`, `vel[10]`, `max[10]` and
  selecting the next key through 0x02070f30.
- `Unk06fb70_Unk_071844` (0x02071844, 84 bytes): null-checked manager teardown.
  It calls 0x0206c0b0 for each of the 50 object words at +0x234, zeroes the
  words at +0x24, +0x28, +0x2c and +0x30, clears the word reached through
  +0x224 when non-null, then calls func_02061424 on the manager.
- `func_02071d6c` (0x02071d6c, 84 bytes): the same null-checked manager teardown
  for a second manager instance. The name is neutral because only the address
  identifies it; the caller in `unit_0206ae94.c` iterates `arg0[6]` entries from
  +0x44 and passes each one here. Its instruction sequence is byte-identical to
  0x02071844, but it is a separate original symbol, so it is emitted as its own
  C function rather than an alias.

### Hard list for M1-T935

None.

## M1-T936 — verified against original ARM

Seven of the eight functions match at 100% in objdiff. `func_020717e4` is
left in the delink because its C form could not be made to match exactly; see
the hard list below.

- `func_02071cc8` (0x02071cc8, 96 bytes): adds
  `func_0206d68c(2, delta, 100)` to each of the signed words at +0x120,
  +0x124 and +0x128. Evidence is the three repeated BL/load/add/store groups
  and the three field offsets.
- `func_0207153c` (0x0207153c, 108 bytes): starts at the manager cursor
  +0x22c and advances it while the corresponding `objs` entry at +0x234 is
  null, stopping at the end sentinel +0x230 or at the first non-null entry.
  Evidence is the signed cursor check, the `% 50` magic constant
  (0x51eb851f), the `objs` index scale by four, and the two return paths.
- `func_020719a8` (0x020719a8, 108 bytes): the same cursor-advance loop for
  a second manager instance; its instruction sequence is identical to
  0x0207153c but it is a separate symbol.
- `Unk06fb70_Unk_06feb4` (0x0206feb4, 116 bytes): calls the eight
  per-channel advance functions 0x02070094 through 0x02070360, one per
  channel, with the two animation objects. Evidence is the eight BL targets
  and the matching per-channel bodies.
- `Unk06fb70_Unk_06ff28` (0x0206ff28, 116 bytes): the same dispatcher for
  the second set of channels, calling 0x020705f8 through 0x02070f30.
- `Unk06fb70_Unk_070500` (0x02070500, 124 bytes): advances one animation
  channel described by separate tick/state/limit/pos/vel/max pointers; on
  tick expiry it resets tick and velocity and selects the next key through
  0x0207126c, otherwise it clamps `pos` by `vel` within `max`.
- `Unk06fb70_Unk_07057c` (0x0207057c, 124 bytes): the same channel update
  through 0x02071334.

### Hard list for M1-T936

- `func_020717e4` (0x020717e4, 96 bytes). It forwards the eight object
  views at +0x16c, +0x2c, +0x28, +0x30, +0, +0xc, +0x18 and +0x34 to
  `func_020703b4`, then zeroes five words at `sp+0x10` before the call.
  The surrounding sequence and frame size show a five-word zero-initialised
  local/outgoing argument area. Writing it as `u32 scratch[5] = {0};`
  reproduces every instruction except that mwcc assigns the zero block's
  base to `r2` and the zero to `r1` (target uses `r1`/`r2`), giving 97.5%.
  Tried: unused and used arrays (u32/s32/void*/struct), pointer locals with
  several types and read/write uses, volatile arrays, explicit element
  stores, compound literals, 13-argument call forms, variadic and fixed
  prototypes, empty-init and nested/aggregate array forms, and every bundled
  mwccarm 1.2/2.0/dsi version and target proc. No source form produced the
  retail register assignment without adding instructions, so the original
  body is left to the delink rather than faking a match.

## M1-T937 — verified against original ARM

All eight functions match at 100% in objdiff. The two channel helpers
0x02070094 and 0x02070758 were already defined and verified by earlier work in
this TU; they remain the bodies already listed above. The remaining six use the
second animation view (`Unk06fb70Anim2`), whose four 24-byte keys hold three
value/time pairs. Evidence throughout is the original `mla` sequences
(`+0x44 + key * 24 + channel * 8`), signed-byte state loads, four-key bound and
the exact BL targets.

- `Unk06fb70_Unk_070094` (0x02070094, 128 bytes): channel 0 advance for the
  first animation view. Already matched before this card; it gates on state
  four, advances tick, and either resets tick/velocities and selects the next
  key through 0x020705f8 or clamps the three position components.
- `func_0206fb9c` (0x0206fb9c, 136 bytes): converts the float delta
  `f1 - f0` over `(t1 - t0) * 4096` into a 20.12 result via 0x0200219c, rounding
  by half a unit away from zero. A zero time delta calls 0x02007e94. Evidence
  is the `_fsub`/`_fgr`/`_fmul`/`_fadd`/`_ffix` call sequence and shared
  conversion path.
- `func_020703b4` (0x020703b4, 140 bytes): advances the first channel of the
  second animation view. State gates at four; tick expiry clears tick,
  position, velocity and the extra word before calling 0x02071068, otherwise
  the position is clamped by velocity.
- `func_02070440` (0x02070440, 192 bytes): advances the three value channels of
  the second view. A completed state clears four position words; tick expiry
  clears tick and four velocity words before calling 0x0207112c, otherwise each
  of the three positions is clamped by its velocity.
- `func_02071068` (0x02071068, 196 bytes): channel 0 key selector for the second
  view, using the value/time pair at key +0/+4. It sets the time-delta limit and,
  on a positive limit, stores velocity from 0x0206fb70 and maximum from the
  current key's value, then advances state. Evidence is the original load at
  +0x44 where the later channels use the next key.
- `func_0207126c` (0x0207126c, 200 bytes): channel 1 key selector for the second
  view, using the value/time pair at key +8/+12. Velocity uses both endpoints
  through 0x0206fb70 and maximum is the next key's value shifted by 12.
- `func_02071334` (0x02071334, 200 bytes): channel 2 key selector for the second
  view, using the value/time pair at key +16/+20, with the same state and
  four-key bounds as channel 1.
- `Unk06fb70_Unk_070758` (0x02070758, 220 bytes): channel 1 key selector for the
  first animation view. Already matched before this card; it resets state to
  four at the bound and otherwise updates the +4/+12 limit and value pair.

### Hard list for M1-T937

None.

## M1-T938 — verified against original ARM

Six of the eight requested functions match at 100% in objdiff. The five
per-channel key selectors 0x02070834 through 0x02070cc0 were already present in
this file from earlier work and were re-verified against the original; the copy
helper `func_0206ff9c` is new. The two constructors remain on the hard list.

- `func_0206ff9c` (0x0206ff9c, 248 bytes): copies the four 68-byte key records
  at +0x10 of a source animation object into a destination object, one field at
  a time in the original's non-sequential order, then copies the fields at
  +0x130, +4, +8 and +0xc and seeds +0 from key 3's first time word. Evidence is
  the four-iteration loop with stride 68, the field load/store widths
  (ldrb/strb, ldrsh/strh, ldr/str), and the final `ldr [r0,#220]; str [r0]`.
- `Unk06fb70_Unk_070834` (0x02070834, 284 bytes): channel 2 key selector for the
  first animation view. It bounds state[2] at four keys, sets limit[2] from
  key time t[2], and on a positive delta stores velocity[4] through 0x0206fb9c
  and max[4] as the next key's float value f0 rounded to 20.12. Evidence is
  the original mla/load sequence and the BL to 0x0206fb9c.
- `Unk06fb70_Unk_070950` (0x02070950, 284 bytes): channel 3 counterpart using
  state[3], key time t[4], float f1, velocity[5] and max[5], with the same
  four-key bound and float rounding.
- `Unk06fb70_Unk_070a6c` (0x02070a6c, 284 bytes): channel 4 counterpart using
  state[4], key time t[5], float f2, velocity[6] and max[6].
- `Unk06fb70_Unk_070b88` (0x02070b88, 312 bytes): channel 5 counterpart using
  state[5], key time t[3], signed halfword h0, velocity[7] and max[7]. When the
  next key's h0 is nonzero and delay word +0x40 is positive it refreshes h0 from
  0x0206d68c before computing the velocity.
- `Unk06fb70_Unk_070cc0` (0x02070cc0, 312 bytes): channel 6 counterpart using
  state[6], key time t[6], signed halfword h1, velocity[8] and max[8], with the
  same h1 refresh through 0x0206d68c.

### Hard list for M1-T938

- `func_0207142c` (0x0207142c, 220 bytes): allocates 0x300 bytes through
  0x020611dc with callback 0x020715a8, zeroes them, copies 308 bytes from arg1
  to +0x38 and 176 bytes from arg2 to +0x16c, stores arg3/arg0/arg6/arg4 at
  +0x21c/+0x220/+0x228/+0x224, writes two -1 words at +0x230/+0x22c, calls
  0x02071068 and stores the halfword count at +0x2fc/+0x2fe. The original
  schedules the load of arg6 from [sp+0x30] between the +0x21c store and the
  +0x220 store. The best C body reproduces all 55 instruction words and the
  whole prologue; the residual is one register in that load and its store
  (`ldr r1`/`str r1` in the original versus `ldr r0`/`str r0`, 99.82% fuzzy).
  The original therefore materialises the arg6 load into r1 while keeping it
  ahead of the volatile +0x220 store; the bundled compilers only produce that
  combination when the load is coalesced into a later store, or keep the load
  early but allocate r0. Every source shape tried (all 360 statement orders of
  the +0x21c/+0x220/+0x228 stores, the temporary and the two -1 stores in a
  generated sweep; local/cast/register/const/volatile temporaries; pointer,
  array, `u32*`, `volatile u32*` and struct views; inline setter helpers with
  and without their own temporary; `#pragma` matrices over `opt_*`,
  `optimization_level 0..4`, `optimize_for_size/speed` and `peephole`) leaves
  either the load after the +0x220 store or moves the first parameter out of
  r8. `*(u32 *)&a6`, `*(volatile int *)&f`, ternary and comma forms force the
  early load but change the prologue or add instructions. All bundled mwccarm
  1.2/2.0/dsi versions and -O2/-O3/-O4/-O4,s reproduce the same mismatch, so
  this stays in the delink rather than being faked.
- `func_02071898` (0x02071898, 220 bytes): byte-identical to 0x0207142c except
  that the allocator callback is 0x02071a14. It has the same one-register
  residual and was tried with the same source forms.
- Both constructors' declarations remain in the source so the two forwarding
  callers still link; the bodies come from `build/delinks/src/game/unit_0206fb70.o`.

### M1-T938 worker verification

The inherited six bodies were retained. Explicit typed forward declarations and
instruction-based contract comments now cover all five requested key selectors.
The constructor blocker was reproduced independently with ordinary C: a local
argument copy schedules the load too late; a volatile read of the stack argument
plus volatile +0x220 store places it correctly but allocates r0 instead of r1.
Additional single-word struct/union argument views (signed, unsigned, pointer,
float and volatile members) retained the late load and did not resolve the
blocker. The constructors remain on the hard list above; no approximate C body
is included in the production unit.

Validation: `python3 tools/anticheat.py`, all nine discovered unit tests,
`python3 tools/match_gate.py`, and `python3 tools/checksum.py` pass. The report
explicitly shows 100% for the six retained card bodies. The two constructor
symbols have no candidate bodies in that report, so the passing match gate does
not establish the card's eight-function acceptance criterion. Checksum confirms
all built artifacts remain byte-identical to the original.
