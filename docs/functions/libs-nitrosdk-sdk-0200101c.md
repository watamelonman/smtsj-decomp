# NitroSDK fixed-point arithmetic and matrices

The register addresses, operation order and shifts agree with
[pret/pokediamond FX_cp.c](https://github.com/pret/pokediamond/blob/master/arm9/lib/NitroSDK/src/FX_cp.c),
[FX_vec.c](https://github.com/pret/pokediamond/blob/master/arm9/lib/NitroSDK/src/FX_vec.c),
[FX_atan.c](https://github.com/pret/pokediamond/blob/master/arm9/lib/NitroSDK/src/FX_atan.c)
[FX_mtx43.c](https://github.com/pret/pokediamond/blob/master/arm9/lib/NitroSDK/src/FX_mtx43.c),
[FX_mtx44.c](https://github.com/pret/pokediamond/blob/master/arm9/lib/NitroSDK/src/FX_mtx44.c)
and [GX_g3_util.c](https://github.com/pret/pokediamond/blob/master/arm9/lib/NitroSDK/src/GX_g3_util.c).
The C definitions retain the delink symbols, and every reconstructed function
below matches at 100% in objdiff. Other functions in this TU remain delinked for
their own cards.

The 64-bit divider operand and square-root parameter registers use plain typed
views so mwccarm coalesces and orders the stores as in the original; the busy
flags and results remain volatile (see DEC-544).

| Symbol | SDK routine | Contract |
| --- | --- | --- |
| `func_0200101c` | MTX_Inverse43 | Inverts a Q12 affine transform. A zero rounded determinant returns -1 without changing the output. In-place inversion copies back 48 bytes on success. |
| `func_020013a8` | MTX_Concat43 | Composes affine transforms and adds the right translation after truncating each translation dot product to Q12. Either input can hold the result. |
| `func_020017e4` | MTX_Concat44 | Multiplies two Q12 matrices with four-term 64-bit dot products. Cached left rows and a temporary for right-side aliasing permit in-place use. |
| `func_02001f94` | G3i_OrthoW_ body | Builds a scaled Q12 orthographic projection using reciprocals of right minus left, top minus bottom and near minus far. The caller supplies the matrix and there is no GX load. |
| `func_0200219c` | FX_Div | Starts division and calls `func_02002204` for the rounded Q12 quotient. |
| `func_020021ac` | FX_Sqrt | Returns zero for nonpositive Q12 inputs. Otherwise writes the high parameter word and waits for the rounded root. |
| `func_020021e0` | FX_GetDivResultFx64c | Polls DIVCNT bit 15 and reads the stable signed Q32 quotient at 0x040002a0 in one register pair. |
| `func_0200223c` | FX_InvAsync | Starts division with Q12 unity (4096) as the numerator. |
| `func_0200226c` | FX_GetSqrtResult | Polls SQRTCNT bit 15 and adds 512 before dropping ten fractional bits. |
| `func_02002298` | FX_DivAsync | Selects 64/32 division, shifts the dividend into the high word and writes the divisor last. |
| `func_02002204` | FX_GetDivResult | Polls DIVCNT bit 15, then adds 0x80000 to the Q32 quotient and shifts right by 20 to round to Q12. |
| `func_020022c0` | VEC_DotProduct | Computes the Q12 dot product of two Q12 vectors with 0x800 rounding, shifting the 64-bit sum by 12. |
| `func_02002380` | VEC_Mag | Computes the rounded Q12 magnitude by starting the hardware square root on `l2 * 4` and returning `(result + 1) >> 1`. |
| `func_020022fc` | VEC_CrossProduct | Computes the Q12 cross product of two vectors with 0x800 rounding in each 64-bit component. |
| `func_0200167c` | MTX_LookAt (`G3i_LookAt_` body) | Builds the Q12 view matrix from eye, up and target: normalizes `eye - target`, crosses with up, normalizes, crosses for the third axis, and negates the eye dot products for the translation row. The GX load side effect is absent, matching the four-argument delink symbol. |
| `func_020023e0` | VEC_Normalize | Normalizes `src` into `dst` (aliasing allowed) by computing `sqrt(l2) * (1/l2)` through the hardware square root and divider, then scaling each component with Q45 rounding. |
| `func_02001e48` | `G3i_PerspectiveW_` body | Builds the Q12 4x4 perspective matrix from field-of-view sine/cosine, aspect, near/far and scale: uses the divider for `fovcot / aspect` and the far-plane terms, applies the optional scale and writes the matrix. The GX load side effect is absent. |
| `func_020024f8` | FX_Atan2Idx | Takes `(y, x)` in that argument order, as in the SDK. Returns the 16-bit angle index (65536 per turn) for the vector `(x, y)` using octant selection, the divergence ratio and the arctangent table at `data_0212a29c`. |

Card M2-T788 covers `func_02002204`, `func_020022c0`, `func_02002380`,
`func_020022fc`, `func_0200167c`, `func_020023e0`, `func_02001e48` and
`func_020024f8`. The `match` gate reports all eight at 100%, and `checksum`
confirms the rebuilt image is byte-identical. The delink symbol names stay
because each body matches the cited SDK routine.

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
