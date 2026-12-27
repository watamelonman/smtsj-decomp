# CRI unit 020881d0 — M2-T816, M2-T817, M2-T818, M2-T1118

Every function written in C here matches the delinked ARM originals at 100%
(objdiff report) with the configured mwccarm 2.0/sp1p5 compiler. The exception
is `func_020881d0`, the assembly-style 32x64 matrixing kernel, which is still
linked from the delink (see the hard list). The unit is the
polyphase synthesis-window stage of a subband audio decoder: a 1024-sample ring
per channel, 16 rotated window functions selected through `data_021488ec`, and
Q11 output clamped to s16. That is the MPEG audio synthesis-window shape and
fits the AHX/NITRO middleware named in `config/target.toml`. No public source
was found, so the configured `func_` symbols are kept.

The synthesis state (`Cri020881d0Synth`, local to the unit) is read through r0
of `func_020898d4`: ring positions per channel at +0x04/+0x08 (`add r4,r7,r6,lsl #2;
ldr r2,[r4,#4]`), a 32-byte-aligned work pointer at +0x0c, the coefficient table
at +0x10 and two 0x800-byte histories at +0x14 (`add r0,r7,#20; add r4,r0,r6,lsl #11`).
Two positions sit before +0x0c, so the history array has two channels.

## Functions

| Function | Contract and instruction evidence |
| --- | --- |
| `func_020881d0` | 32x64 matrixing kernel (not matched; still delinked). Computes one 64-sample V vector from 32 subband samples and the 64x32 cosine table at work. First loop: rows 0..15 (`coef += 32` per row, 32 products per row) produce `dst[i] = sum >> 12` and `dst[32-i] = -(sum >> 12)`. Then `dst[16] = 0`. Second loop: rows 33..47 (`coef + 0x840` then `+= 32`) produce `dst[33+j] = dst[63-j] = sum >> 12` (sign-extended by `lsl #4; asr #16`). Finally `dst[48] = -sum(src[0..31])`. The mirror relations follow the cosine symmetries C[32-i] = -C[i], C[63-j] = C[33+j], C[16] = 0, C[48] = -1. |
| `func_02088554` | Window phase 0 (ring position 0). For 32 outputs: 16 `smlabb` products of coefficients (read in order, `add r1,r1,#32` per output) with history samples at +128k and +128k+96 (k = 0..7, `ldrsh` at 0x100-byte steps and `#192`). Saturation: `cmp` with 0x03fff800 stores 0x7fff, below -0x4000000 stores -0x8000, else `asr #11`. |
| `func_0208868c` | Phase 1 (position 64): as phase 0, but the last tap reads at -32 instead of +992, because position + tap would reach past the 1024-sample ring. |
| `func_020887c4` | Phase 2 (position 128): the last 2 taps wrap back by 1024 (-128, -32). |
| `func_020888fc` | Phase 3 (position 192): the last 3 taps wrap (-160, -128, -32). |
| `func_02088a34` | Phase 4 (position 256): the last 4 taps wrap (-256 onward). |
| `func_02088b6c` | Phase 5 (position 320): the last 5 taps wrap (-288 onward). |
| `func_02088ca4` | Phase 6 (position 384): the last 6 taps wrap (-384 onward). |
| `func_02088ddc` | Phase 7 (position 448): the last 7 taps wrap back by 1024 (-416 onward); body as phase 0 (M2-T817). |
| `func_02088f14` | Phase 8 (position 512): the last 8 taps wrap back by 1024 (-512 onward); body as phase 0 (M2-T817). |
| `func_0208904c` | Phase 9 (position 576): the last 9 taps wrap back by 1024 (-544 onward); body as phase 0 (M2-T817). |
| `func_02089184` | Phase 10 (position 640): the last 10 taps wrap back by 1024 (-640 onward); body as phase 0 (M2-T817). |
| `func_020892bc` | Phase 11 (position 704): the last 11 taps wrap back by 1024 (-672 onward); body as phase 0 (M2-T817). |
| `func_020893f4` | Phase 12 (position 768): the last 12 taps wrap back by 1024 (-768 onward); body as phase 0 (M2-T817). |
| `func_0208952c` | Phase 13 (position 832): the last 13 taps wrap back by 1024 (-800 onward); body as phase 0 (M2-T817). |
| `func_02089664` | Phase 14 (position 896): the last 14 taps wrap back by 1024 (-896 onward); body as phase 0 (M2-T817). |
| `func_0208979c` | Phase 15 (position 960): the last 15 taps wrap back by 1024 (-928 onward), i.e. taps 0, -928, -896, -800, ... -32; body as phase 0 (M2-T818). |
| `func_020898d4` | One synthesis step for channel `ch`: `pos = (pos - 64) & 0x3ff` (literal 0x3ff), calls `func_020881d0(source, synth->unk_0c, history + pos)`, then calls `data_021488ec[pos >> 6](history + pos, synth->window, dest)` (`asr r2,r6,#6; ldr r3,[r0,r2,lsl #2]; blx r3`). If `source` or `unk_0c` is not 32-byte aligned it spins forever (`b .` at 0208991c). Caller `func_02087350` passes channel 0 (see DEC-043). |

## Matching notes

- The window sums only match as `acc = 0; acc += *coef++ * p[off];` (16
  statements). Indexed `coef[k]`, a single sum expression, an inner loop, or a
  separate coefficient pointer all give the same instructions in a different
  register allocation and schedule.
- In `func_020898d4` the new position must be stored to the field and then read
  back for `history + pos` before the alignment check. With a local `pos`
  variable the compiler either reloads it after the check or re-extracts 10 bits
  (`lsl #22; lsr #21`).

## Not matched on this card

`func_020881d0` (0x384 bytes, the 64-sample producer) is still linked from the
delinked original. Phase 15 (`func_0208979c`) is implemented above and matches.

## Hard list

### `func_020881d0`

The kernel is byte-identical only as the original code. The ROM's matrixing
uses packed halfword DSP multiplies: 16 `smulbb`/`smlatt` word-pair products per
row, `ldr` word loads, and an unusual split 17+15 unrolled final sum. The
configured mwccarm 2.0/sp1p5 C frontend does not select `smlatt` for any C
expression: its `s16` multiply pattern always lowers to `smulbb`/`smlabb` on the
low halves, and high-half extraction is materialised first with `asr #16` or
`lsr #16` (or `ldrsh`/`ldrh` for array fields). This was verified systematically
with the project's exact flags (`-O4,p -proc arm946e ...`) over explicit 32-term
s16 sums, `s32` word views with masked/casted halves, arithmetic/logical shifts
of signed and unsigned words, unions/structs/bit-field pairs of two `s16`,
struct-by-value copies, pointer-to-array types, inline helpers/macros, 64-bit
accumulators, and full two-loop kernel translations; none emitted a single
`smlatt` (the full translation emitted 34 `smlabb` and no `smlatt`). mwccarm
exposes no ARM DSP intrinsic (no `__builtin_*` entry is recognised by
`__has_intrinsic`, and there is no `__smlatt`-style name in the compiler), and
the GCC vector-size attribute is accepted but ignored. mwccarm 1.2,
2.0/base..sp2p4 and dsi 1.1..1.6sp2 behave the same. The kernel's instruction
mix and deliberate 17+15 split therefore come from hand-written assembly (or
inline asm macros), which is not expressible as plain C under the no-inline-asm
rule and cannot be matched with `mwccarm` C code. A human must either add an
assembly source for this one function (outside this card's C/header scope) or
grant a match exception; a decomp.me C scratch will hit the same compiler
limitation. `func_0208979c` is a plain window phase and does match.

Re-check after the M2-T818 review (the reviewer asked for a C kernel): small
probes of the `(x >> 16) * (y >> 16) + acc` forms (plain, `(s16)`-cast,
unsigned, `long`, union/struct halves, pointer loads, inline helper) on mwccarm
2.0/sp1p5, 2.0/sp2p4 and dsi/1.6sp2 again produced only `smlabb`, `smulbb`,
`mla` or `mul` after a shift or `ldrsh`, never `smlatt`. So no C body is added:
it could not reach 100%, and a partial one would only fail the `match` gate.
"Hand-written or inline assembly" above is an inference from this, not proven.
The acceptance criterion for `func_020881d0` is therefore **unmet** and needs a
human decision.

M2-T1118 re-check: another batch of C-only probes on mwccarm 2.0/sp1p5 with
the exact build flags covered natural adjacent `s16` pair sums (`a[0]*b[0] +
a[1]*b[1]`, with and without `aligned(4)`), mixed low/high products
(`a[0]*b[1] + a[1]*b[0]`), `s32` word loads with every signed/unsigned shift or
mask extraction, packed structs/unions and signed/unsigned bit-field pairs
(by value and through pointers), mixed `s16`/`int` temporaries, and full loop
forms. Across those ~70 bodies the compiler emitted 0 `smlatt`, 0 `smlatb` and
0 `smlabt`; every 16x16 multiply became `smulbb`/`smlabb` (or `mul` after
`ldrsh`/`asr`). The compiler binary has a generic `smlatt%s` assembler
descriptor in its `PCodeInfo` table, but no intrinsic or C construct selects
it. No C body is added because any faithful translation stays below 100% and
would fail `match`; `func_020881d0` remains the hard-list item above.
