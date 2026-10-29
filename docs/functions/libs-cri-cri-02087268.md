# CRI unit 02087268 — M2-T609 / M2-T610

M2-T609 implemented the eight small player/frame helpers at the start of the
translation unit that spans 0x02087268..0x02087ef8. M2-T610 adds the three
frame-parsing functions around them, so eleven of the unit's fourteen functions
now live in `libs/CRI/cri_02087268.c`; the three large table/sample decoders
still link from the delinked original and are listed in the hard list below.
The original neutral `func_` symbols are retained because no CRI public API name
is supported by strings or callers. The earlier CRI cards searched the public
CRI/ADX sources used for the surrounding units (vgmstream and FFmpeg contain ADX
format tooling, not this middleware runtime); these functions therefore follow
the delinked ARM instructions.

The private player view in `libs/CRI/cri_02087268.c` exposes only the fields
these instructions establish: the sample table at +0, the coefficient table at
+0x1a4, the values at +0x1a9/+0x1ab/+0x1ac, the handles at +0x1b0/+0x1b4, the
parsed frame descriptor at +0x1b8, the derived playback header at +0x1e8, the
per-channel flag/width/factor tables at +0x224/+0x324/+0x424, and the
eight-byte blob at +0xa24. All storage remains owned by the caller or by the
CRI library. No module boundary changes.

## M2-T609 functions

| Function | Evidence and contract |
| --- | --- |
| `func_0208733c` | Returns one when the signed state word at +0x1ac equals 0xc, zero otherwise. Caller 02089e04 gates the frame path on it. |
| `func_02087350` | Returns 0 when the state is already 0xc without writing the destination. Otherwise calls 020879a0 with the reader handle, the +0x1e8 header, the +0x224/+0x424 areas, `state >> 2`, the +0 table and the +0x1a4 value, then decodes three 0x40-byte frames through 020898d4, advances +0x1ac and returns 0x60. The destination is caller owned. |
| `func_020873f4` | Returns the signed byte at +0x1ab. Wrapper 0208a0a8 forwards it for the surrounding state machine. |
| `func_02087400` | Tail-forwards the constant frame-size query 02087424; wrapper 0208a0b8 adds the player indirection. |
| `func_0208740c` | Returns the signed header word at +0x1f4 (the +0x0c word of the +0x1e8 header) when the +0x1a9 flag is set, otherwise zero. Caller 02089ed4 clamps its output count with the result. |
| `func_02087424` | Returns the fixed 0x60-byte frame size used by 02087350. |
| `func_0208742c` | Copies eight caller bytes to the player's +0xa24 area as four two-byte moves; wrapper 0208a0c8 passes the player and source pointer through. |
| `func_02087550` | Forwards the third argument to the shared word setter 02086c38 with a zero first argument and returns its result (30). The first two parameters are unused by the original; the destination keeps the `u32 *` type documented in `libs/CRI/cri_02086b70.c`. |

## M2-T610 functions

| Function | Evidence and contract |
| --- | --- |
| `func_02087268` | Start-of-frame entry. Returns -1 when player +0x1b0 is null, when the reader check 0208a8d4 fails, when the 20-bit sync 0208a7f4 fails, or when the descriptor parse fails; returns 1 when 0208a8d4 reports the reader is already inside a frame. Otherwise parses the descriptor, derives the header, fills the flag/width/factor tables and clears +0x1ac. |
| `func_0208745c` | Reads twelve one-/two-/four-bit fields in order into the 0x30-byte frame descriptor at player +0x1b8. Returns 0 only when +0x1c is format 3 and +0x20 is 0, otherwise -1. |
| `func_02087564` | Derives the playback header: channel count 1 for format 3 and 2 otherwise, 30 rows for a stereo 02086c38 lookup and 32 otherwise, row count from `data_021477a4` for format 1, and sample rate from `data_0214761c`. Only the channel count at +0x04 and the sample rate at +0x08 are conditional on header +0x00; the row fields at +0x10/+0x14 are always recomputed. |
| `func_02087610` | Hard. Reads per-row coefficient widths into the two 32-word channel blocks at player +0x224; rows below header +0x14 read once per channel, the rest read one shared value, and rows from +0x10 to 31 are zeroed. |
| `func_02087714` | Hard. Reads the packed two-bit slot widths from header +0x34 and then the three six-bit slot numbers per row/channel into player +0x424 (zero flag selects three 63s; four read patterns). |
| `func_020879a0` | Hard. Expands slot numbers into channel-major signed sample blocks using the 24-byte coefficient records: three packed values, three separate values, or base-3/5/9 digits scaled by the record multiplier/bias and the player coefficient table; duplicates channel 0 for stereo rows past header +0x14 and zeroes rows from +0x10. |

## Hard list

`func_02087610`, `func_02087714` and `func_020879a0` are not defined in C. They
still link from the delinked original; the C prototypes remain because the
matched callers (and, for the last two, the matched callees) reference them.
Each was reconstructed from the delinked ARM instructions and compared with
`tools/hand/cmp.py`; each is a candidate for a `tools/decompme.py` scratch
(`nds_arm9`) because the remaining difference is a register-allocation choice
that C source shape could not control.

- `func_02087610`: the loop body, call sequence and size (0x104) are
  reproducible, but mwcc 2.0/sp1p5 assigns the five long-lived locals to a
  different callee-saved register set and spills the row counter `i` where the
  target instead spills `rows` (`dest`/`rows`/`limit`/`channels`/`j` land in
  r9/r8/fp/r6/r5 in the target versus r9/mem/fp/r6/r7 locally). Declaration
  order (all 720 permutations of the six locals), signedness (s32/u32 for every
  local), `for`/`while`/`do` forms, explicit cursor pointers, alias locals,
  flat versus two-dimensional indexing, three-loop versus continuation-loop
  forms and header-field reloads were tried; every variant keeps the same
  body and size, so the only difference is one spill/register tie-break.
- `func_02087714`: the four switch bodies reproduce the target order (0, 1, 3,
  2), the 63 constant is hoisted, the two-bit unpack loop reproduces the
  `lsl #14`/`asr #16` sign-extending shift and the zero-flag branch is placed
  after the switch. Two differences remain: mwcc here folds the duplicated
  `widths[0][j]` store pair into one store (the target keeps both), and the
  target spills the row counter and uses three stack slots (`sub sp,sp,#12`,
  no r3 pad) where mwcc here uses two slots plus a pad (`sub sp,sp,#8`). Sizes:
  target 0x28c, mwcc 0x264. Local pointer copies, function-scope temporaries
  and reordered declarations did not change either choice.
- `func_020879a0`: the full decode logic is implemented (packed/unpacked and
  base-3/5/9 splits, stereo duplication, tail zeroing) but the target's
  0x558-byte function spills every incoming argument and the loop index, and
  mwcc here keeps more of them live (0x50c bytes). The redundant
  argument-slot reloads in the target prologue could not be reproduced without
  the original local-variable shape.

No `INCLUDE_ASM` or byte blobs were added; the three functions are simply left
undefined so the delink supplies them, exactly as the previous card left them.
