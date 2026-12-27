# CRI unit 02084384 — M2-T713 / M2-T714 / M2-T715 / M2-T717

A public-source search for CRI/ADX Nintendo DS runtime source found no matching
implementation. The CRI public repository listing
(https://github.com/cri-middleware) exposes C# ADX LE rather than this DS runtime.
The implementations therefore follow the original ARM instructions and retain
configured neutral `func_` symbols; no middleware API identity is inferred.
This partial unit continues linking from the delink until a human marks it complete.

| Function | Evidence and contract |
| --- | --- |
| `func_02084384` | 12-byte `ldr ip; bx ip` thunk to `020821e0`. That target sets r0 to 1 itself and requires no arguments. |
| `func_02084390` | Same thunk to `020821f0`; its target also supplies constant r0 = 1. |
| `func_0208439c` | Same thunk to `02085350`, which stores r0/r1 at `02175238`/+4. The preceding unit's `0208396c` forwards the two words unchanged. Dispatch at `02085360` identifies the pair as a callback and its borrowed context. |
| `func_020847cc` | Sole `bx lr`; caller `02083984` passes its player before calling `02084720`. The borrowed pointer is unused and no side effect occurs. |
| `func_02084a00` | `cmp r0,#0; mvneq r0,#0; ldrbne r0,[r0,#6]; bx lr`: returns -1 for null, otherwise the unsigned state byte. Caller `020805bc` compares the result with 2. |
| `func_0208504c` | Null-guarded `strb r1,[r0,#3]`; stores the low byte only. Caller `02080284` reaches it through `020839e4`. |
| `func_02085238` | Null-guarded `strh r1,[r0,#14]`; stores the low halfword only. Caller `0208026c` forwards the `0207d7b0` result through `02083a14`. |
| `func_020852e4` | `ldr r0,[r0,#12]; strb r1,[r0,#4]; bx lr`: stores the low byte through the channel's child pointer. The channel setup in `cri_02079238.c` passes a channel returned by `0208adc8` and value 1. Both pointers must be valid. |

The field views stay private to the C unit and expose only offsets established
by these loads/stores. No allocation, retention, or ownership transfer occurs.
Tests are not required by this card; objdiff supplies instruction-level validation.

## Hard list

None of the eight assigned functions remains outstanding.

## M2-T714

A further public-source search found the related
[3s-decomp CRI reconstruction](https://github.com/crowded-street/3s-decomp/blob/main/cri-progress.md)
and [CRI's C# ADX LE source](https://github.com/cri-middleware/cri_adx_le_for_csharp),
but no matching Nintendo DS implementation. Original ARM instructions remain the
basis for these neutral symbols. The private player view now includes the flag
byte at +1 and borrowed provider pointer at +0x20; ownership is unchanged.

| Function | Evidence and contract |
| --- | --- |
| `func_020848b8` | Null returns -1; `ldrb +1; tst #1` returns bit zero as 0/1. |
| `func_020849a8` | Null returns -1; `ldrb +1; tst #2` returns bit one as 0/1. |
| `func_020849c8` | Null returns all ones; otherwise loads the borrowed provider at +0x20 and calls `02086b70`, returning its word unchanged. |
| `func_020849e4` | Same null sentinel and pointer offset, forwarding to `02086b84`. |
| `func_02085244` | Null-guarded `ldrb/orr #4/strb` sets bit two at +1 and preserves the remaining bits. |
| `func_02085258` | Requires a valid player; `ldrb +1; and #8; cmp #8` returns bit three as 0/1. |
| `func_020852f0` | Calls the existing fill provider `020119c0` with `02175240`, zero and 256 bytes, then clears the two words at `02175238`/+4. |
| `func_02085350` | `stm r2,{r0,r1}` writes both supplied words to `02175238`/+4 in argument order. No API identity is inferred. |

All eight M2-T714 functions and the eight inherited M2-T713 functions report
100% in objdiff. No new tests are required: the match gate checks the generated
instructions, and the checksum gate checks the complete original image.
The TU continues linking from its delink pending human completion.

### M2-T714 hard list

None.

## M2-T715

The public CRI/ADX source search again found no matching DS runtime. The
[official CRI product page](https://game.criware.jp/) lists modern ADX SDKs;
none supplied matching source for these eight entries. Original ARM instructions
provide the contracts below, and the configured neutral symbols are preserved.

| Function | Evidence and contract |
| --- | --- |
| `func_02085320` | Fills the shared 256-byte buffer at `02175240` with zero and clears the words at `02175238`/+4; identical behavior to `020852f0`. |
| `func_02085014` | Walks four 72-byte slots at `021750f4`, calling `02084fa8` only when signed byte +0 is 1. |
| `func_02085360` | Calls copy provider `020151fc` with a 255-byte bound and shared buffer, then invokes the non-null callback at `02175238` with context +4 and the buffer. Callback and context stay provider-owned. |
| `func_0208449c` | Rejects counts above eight; otherwise stores the signed count at table +300. Positive counts with non-null input copy that many bytes into `02175224` through `020119a0`. Non-positive counts are stored without copying. |
| `func_02084444` | Decrements `021750f0`; only zero triggers release through `02084720` for active slots, followed by `02085bd4` and `02085320`. |
| `func_02084f50` | Selects two children when signed +4 >= 1, +3 == 1 and +2 == 2; otherwise uses signed +3. Calls `02086acc` for each selected child starting at +32. Caller must supply valid child slots. |
| `func_02085144` | Null is ignored. Caps input at zero, converts to signed halfword, then clamps to -999 (literal `fffffc19`); stores at +24 and calls `02086b98` for each child counted by signed byte +2. |
| `func_02084fa8` | Flag-zero query equal to 1 forwards to `02084a10`. Otherwise flag-one query equal to 1 selects `02084a10` for nonzero halfword +44, or `02084f50`; a zero `02086b70` result for child +32 clears state byte +6 and calls `020848d8`. |

All eight entries match 100% in objdiff, alongside the inherited entries.
The private layouts expose only observed offsets, including two child slots and
the 72-byte stride. No allocation or ownership transfer is introduced. The TU
continues linking from its delink pending human completion.

### M2-T715 hard list

None.

## M2-T716

| Function | Evidence and contract |
| --- | --- |
| `func_020843a8` | Writes `0212ecc0` to `021473e0` on every call. The first reference clears 324 bytes at `021750f4`, initializes providers and installs IDs 4 and 5. |
| `func_020844dc` | Validates nonzero entries, finds a free 72-byte slot, obtains IDs through +320 or the pool, and initializes children. Callers must limit the count to two. ID 255 or a failed child request invokes the original release path. |
| `func_02084720` | Disables both flags, matches each signed child ID at +2 against the table at +304, clears its use byte at +312, releases the child and frees the slot. |
| `func_020847d0` | Bit zero activation resets child +20, sets state 2 and clears counters and the optional halfword buffer. Deactivation toggles the active bit off. |
| `func_020848d8` | Bit three blocks bit one activation. Enabling calls `02086058` and clears bit two. Disabling calls `02086070` and clears bit one. |
| `func_02085058` | Maps rates to +7 using the 4091 divisor and special cases 32728 and 21818. Reports unsupported rates via `021473bc`, then forwards the rate to each child. |
| `func_020851a8` | For a nonnegative index below the child count, caps at 15, narrows to signed halfword and floors at -15. Paired mode sends opposite extremes to `02086bc8`. |
| `func_02085270` | Updates bit three between `0207ae14` and `0207ae20`. If the saved state was 2, requests the inverse bit one setting. |

All eight match at 100% in objdiff. The unit remains linked from the delink.

### M2-T716 hard list

None.

## M2-T717

A public-source search for CRI/ADX source again found no matching DS runtime
implementation (the CRI C# ADX LE and 3s-decomp pages do not contain this
decoder). The reconstruction follows the delinked ARM instructions. The
definition is not in C: the TU keeps linking `func_02084a10` from the delink
so the match gate still sees all other C definitions at 100% and the checksum
gate keeps the original image.

| Function | Evidence and contract |
| --- | --- |
| `func_02084a10` | 1344-byte player decode step. Players with one entry (+0x3 == 1) either drain the source at +0x10 through its vtable +0x24/+0x18 entries, or forward from the +0x28 staging buffer once fewer than six halfwords remain; players with two entries drive both sources in parallel. Selected buffers are resampled through `0208d710` into +0x28 using the +0x30/+0x2c counters, then submitted to the +0x10/+0x14 voices through vtable +0x1c/+0x20; the +0x20/+0x24 children supply the per-voice buffer sizes through `02086184`/`0208636c`, and `020820d8` splits a partly consumed buffer. All objects and buffers are borrowed. |

### M2-T717 hard list

`func_02084a10` (1344 bytes) stays on the delink. A C reconstruction of the
same size (340 instructions) reaches 96.80% in objdiff. mwccarm 2.0/sp1p5
colours the first call result (`unk_024` / later `02086184`) in `r4` and the
decode length in `r6`/`r5`; the original keeps length in `r4` and that call
result in `r6`. The same swap shows up at every use, and it also shifts the
scratch register for `unk_032` (`r1` vs `r7`) and the store/load interleave
after resample.

Tried without reaching 100%:

- Declaration order of `length` / `source` / `used` / `consumed` / `half`
  only rotates `r5`/`r6`; the first `blx` return stays in `r4`.
- Reusing `length`/`source` for the two-voice `unk_024` results (so those
  paths share the original `r4`/`r5` homes) and a nested `other` for the
  stereo `02086184` compare.
- `u16` length/consumed/half (352 instructions, extra narrowing).
- Splitting `avail` from `used`; `register` locals; dummy early stores.
- Writing the two-voice arm first (`unk_003 != 1`) does give `length` in
  `r4` there, but flips `bne`/`beq` and still colours the one-entry `unk_024`
  result in `r4`.
- Scoped `opt_propagation off`, `opt_common_subs off`, `opt_lifetimes off`,
  `opt_strength_reduction off` and `opt_rotateloops off` as already used
  elsewhere in this repo. `opt_propagation off` is the best at 96.80%.
- m2c of the delinked body; its `u16 var_r4` length guess does not match the
  original `ldr r4, [sp, #0x24]` 32-bit chunk-size load.

A human can use `tools/decompme.py` (platform `nds_arm9`) to open a scratch.
No assembly replacement or byte blob was added. The unmatched definition was
removed so the gate and image remain correct.
