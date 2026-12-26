# CRI unit 020881d0 — M2-T816, M2-T817

All functions on both cards match the delinked ARM originals at 100% (objdiff
report) with the configured mwccarm 2.0/sp1p5 compiler. The unit is the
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

## Not on this card

`func_020881d0` (0x384 bytes, the 64-sample producer) and the phase 15
window function (`func_0208979c`) are left as delinked code. Phase 15 follows
the same pattern as above.

## Hard list

None.
