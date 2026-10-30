# CRI unit 02084384 — M2-T713 / M2-T714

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
| `func_0208439c` | Same thunk to `02085350`, which stores r0/r1 at `02175238`/+4. The preceding unit's `0208396c` forwards the two words unchanged. Their semantic types remain unknown. |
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
