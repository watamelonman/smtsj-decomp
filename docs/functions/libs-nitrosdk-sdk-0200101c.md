# NitroSDK fixed-point arithmetic and matrices

The register addresses, operation order and shifts agree with
[pret/pokediamond FX_cp.c](https://github.com/pret/pokediamond/blob/master/arm9/lib/NitroSDK/src/FX_cp.c).
The C definitions retain the delink symbols. All six match at 100%.

| Symbol | SDK routine | Contract |
| --- | --- | --- |
| `func_0200219c` | FX_Div | Starts division and calls `func_02002204` for the rounded Q12 quotient. |
| `func_020021ac` | FX_Sqrt | Returns zero for nonpositive Q12 inputs. Otherwise writes the high parameter word and waits for the rounded root. |
| `func_020021e0` | FX_GetDivResultFx64c | Polls DIVCNT bit 15 and reads the stable signed Q32 quotient at 0x040002a0 in one register pair. |
| `func_0200223c` | FX_InvAsync | Starts division with Q12 unity (4096) as the numerator. |
| `func_0200226c` | FX_GetSqrtResult | Polls SQRTCNT bit 15 and adds 512 before dropping ten fractional bits. |
| `func_02002298` | FX_DivAsync | Selects 64/32 division, shifts the dividend into the high word and writes the divisor last. |

## Hard list

[pret/pokediamond FX_mtx44.c](https://github.com/pret/pokediamond/blob/master/arm9/lib/NitroSDK/src/FX_mtx44.c)
uses handwritten assembly for both routines. Their instruction sequences agree
with the delink. Both remain in the original object.

- `func_02001784` (MTX_Identity44_, 44 bytes) writes Q12 unity along the
  diagonal and zero elsewhere. A diagonal loop retained control flow.
  Unrolled scalar and paired 64-bit writes both produced individual stores
  instead of seven post-incrementing multiple stores sharing two zero registers.
- `func_020017b0` (MTX_Copy44To43_, 52 bytes) copies three words per row,
  skipping the fourth. Unrolled row assignments generated fixed offsets and
  saved registers. A loop retained its branch, and a builtin copy attempt
  emitted calls. None reproduced the four load, skip and store groups with
  writeback on both pointers.
