# CRI unit 02084384 — M2-T713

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
