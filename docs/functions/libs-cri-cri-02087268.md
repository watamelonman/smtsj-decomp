# CRI unit 02087268

M2-T609 implements the eight small player/frame helpers at the start of the
translation unit that spans 0x02087268..0x02087ef8. The original neutral
`func_` symbols are retained because no CRI public API name is supported by
strings or callers. The earlier CRI cards searched the public CRI/ADX sources
used for the surrounding units (vgmstream and FFmpeg contain ADX format
tooling, not this middleware runtime); these functions therefore follow the
delinked ARM instructions. The larger frame builder and parser functions of the
unit belong to the follow-up card and still link from the delinked original.

The private player view in `libs/CRI/cri_02087268.c` exposes only the fields
these instructions establish: the table base at +0, the values at +0x1a4,
+0x1a9, +0x1ab and +0x1ac, the handles at +0x1b0/+0x1b4, the parsed header at
+0x1e8, the channel/device areas at +0x224 and +0x424, and the eight-byte blob
at +0xa24. All storage remains owned by the caller or by the CRI library. No
module boundary changes.

| Function | Evidence and contract |
| --- | --- |
| `func_0208733c` | Returns one when the signed state word at +0x1ac equals 0xc, zero otherwise. Caller 02089e04 gates the frame path on it. |
| `func_02087350` | Returns 0 when the state is already 0xc without writing the destination. Otherwise calls 020879a0 with the reader handle, the +0x1e8 header, the +0x224/+0x424 areas, `state >> 2`, the +0 table and the +0x1a4 value, then decodes three 0x40-byte frames through 020898d4, advances +0x1ac and returns 0x60. The destination is caller owned. |
| `func_020873f4` | Returns the signed byte at +0x1ab. Wrapper 0208a0a8 forwards it for the surrounding state machine. |
| `func_02087400` | Tail-forwards the constant frame-size query 02087424; wrapper 0208a0b8 adds the player indirection. |
| `func_0208740c` | Returns the signed header word at +0x1f4 when the +0x1a9 flag is set, otherwise zero. Caller 02089ed4 clamps its output count with the result. |
| `func_02087424` | Returns the fixed 0x60-byte frame size used by 02087350. |
| `func_0208742c` | Copies eight caller bytes to the player's +0xa24 area as four two-byte moves; wrapper 0208a0c8 passes the player and source pointer through. |
| `func_02087550` | Forwards the third argument to the shared word setter 02086c38 with a zero first argument and returns its result (30). The first two parameters are unused by the original. |

## Hard list

None.
