# CRI unit 0207adc4

The [3s-decomp ADX error routines](https://github.com/crowded-street/3s-decomp/blob/be9b9bc69dc19822a8eca9ce3e72ba560d5a3835/src/anniversary/cri/libadxe/adx_errs.c),
[ADX decoder](https://github.com/crowded-street/3s-decomp/blob/be9b9bc69dc19822a8eca9ce3e72ba560d5a3835/src/anniversary/cri/libadxe/adx_dcd.c)
and [ADXT init](https://github.com/crowded-street/3s-decomp/blob/be9b9bc69dc19822a8eca9ce3e72ba560d5a3835/src/anniversary/cri/libadxe/adx_inis.c)
provide a parallel for the header readers, the decimal formatter and the
library init/finish pair. The DS reporters also check for null inputs and pass
explicit buffer capacities. Linker names are retained. All 32 functions match
at 100% in objdiff. The unit still links from the delink.

| Function | Evidence and contract |
| --- | --- |
| `func_0207adc4` | Increments the counter at data_02172910+0x08. When the counter becomes 1, it clears +0x04. The ROM reloads the counter after the store, so the field is volatile. |
| `func_0207adec` | Decrements the same counter. When it reaches 0, it clears +0x04. |
| `func_0207ae14` | Tail-calls `func_020821e0` via the literal at 0207ae1c. 0207c3e0 calls it at 0207c3e4. |
| `func_0207ae20` | Tail-calls `func_020821f0` via 0207ae28 on both exit paths of 0207c3e0. |
| `func_0207ae2c` | A single `bx lr`. Called before the work in 0207c3cc and 0207c720. No side effects. |
| `func_0207ae30` | A separate `bx lr`, called after that work. The same pair surrounds 0207f31c in 0207f308. |
| `func_0207c180` | Clears the 0x100 bytes at data_02172948 with `func_020119c0`, then zeroes both words at data_02172920. |
| `func_0207c1b0` | Has the same instructions as 0207c180 and writes the same targets. |
| `func_0207c3cc` | Calls 0207c3e0 between the empty hooks 0207ae2c and 0207ae30. |
| `func_0207c4ac` | Callback pointer at 0207c620. Moves the borrowed message from r1 to r0 and tail-calls 0207c1e0. |
| `func_0207c4bc` | Separate pointer at 0207c624. Forwards the message the same way and ignores the first argument. |
| `func_0207c4cc` | Callback pointer at 0207c63c. Calls 0207c720, then sets r0 to zero. |
| `func_0207c4dc` | Callback pointer at 0207c630. Calls 0207f308, then sets r0 to zero. |
| `func_0207c4ec` | Calls 0207c3cc and returns zero, the same shape as 0207c4cc. |
| `func_0207c720` | Calls 0207c734 between the empty hooks 0207ae2c and 0207ae30. |
| `func_0207c734` | Reads data_02172d88. If the hook at +0x08 is set, it calls it with +0x04. Then it calls 0208d670. If the hook at +0x00 is set, it calls it with +0x0c. |
| `func_0207af80` | Scans complete halfwords at even byte offsets for 0x0080. Stores the first byte offset as a halfword and returns zero, or stores zero and returns -1. |
| `func_0207afe0` | Parallels `ADX_DecodeInfo`. Requires 16 bytes and the 0x8000 marker (-1/-2 otherwise). Reads the header size (+4), signed encoding/block/bitdepth/channel bytes and the 32-bit sample rate and total sample count. Samples per block is `(block_size - 2) * 8 / bitdepth`, or 0 when the depth is 0. |
| `func_0207b0d0` | Parallels `ADX_DecodeInfoExADPCM2`. Requires 18 bytes, the 0x8000 marker and a signed header length of at least 14; stores the byte-swapped halfword at offset 16. |
| `func_0207b160` | Requires 20 bytes, big-endian marker 0x8000 and signed length at least 16. Copies bytes 18 and 19 for the caller in cri_02079ea0. |
| `func_0207b1e4` | Parallels `ADX_DecodeInfoExIdly`. Takes version/flags from 0207b160; version 4 needs 32 bytes and stores the four byte-swapped halfwords at 24, 26, 28 and 30, older versions clear all four outputs. |
| `func_0207b70c` | Requires 16 bytes and big-endian marker 0x8001. Stores the swapped signed length and adds four for the prefix. Both readers return -2 for a wrong marker and -1 for short input. |
| `func_0207c0dc` | Decoder dispatcher for the caller at 02080a7c. Chooses 0207bd48 or 0207b934 by the word at data_02175c38, forwards the first four register arguments unchanged, and passes the seven stack arguments with the four halfword ones sign-extended. Returns the decoder result. |
| `func_0207c1e0` | Copies up to 255 bytes into data_02172948, calls the optional callback with its context, then reports the copy. Null goes straight to the reporter with data_02145d78. |
| `func_0207c23c` | Appends a second part before dispatching the shared message. Either null argument reports data_02145d80 directly. |
| `func_0207c2b4` | Parallels `ADXERR_ItoA`. Stores `value % 10` bytes least-significant first (32 digits max), then copies at most `base - 1` bytes of data_02172928 reversed over the front and terminates. The DS `strlen` is 02015118. |
| `func_0207c360` | Formats two decimal values around data_02145d88. As in ADXERR_ItoA2, the second conversion receives four minus the current length. |
| `func_0207c3e0` | Runs the ADXT work stages on data_02172a48. A nonzero state at +0x10 only calls 0207ae20 and aborts; otherwise it stores stages 1, 3, 4, 5, 6, 7, 9, 0 around 0207e748/0207e6d8/0208d644/0207e768. The optional +0x08 hook takes +0x04, the final +0x00 hook takes +0x14. |
| `func_0207c4fc` | Parallels `ADXT_Init`. Rewrites the build pointer at data_02145d90, then on a zero +0x10 count runs the subsystem init calls, registers callbacks (0208396c/0208d660), clears the 784-byte four-record table at data_02172a78 (`__builtin__clear`, 24 unrolled `stmia`), registers server ids 4 and 5, stores 60 fps and closes the platform hook. Always increments +0x10 afterwards. |
| `func_0207c644` | Parallels `ADXT_Finish`. A nonpositive +0x10 count reports data_02145dc8; otherwise the decrement to zero runs the shutdown calls, unregisters server ids 2, 4 and 5 and calls 0208228c/0207ebb0 for each occupied 0xc4-byte record at data_02172a78. |
| `func_0207c774` | At count zero calls 0207a0dc and clears four 180-byte records at data_02172dac (see cri_0207c82c). Then increments the count at data_02172d98+12. |
| `func_0207c7d4` | Decrements and reloads the count, clearing the same 720 bytes only on transition to zero. |

The message type comes from calls in `libs/CRI/cri_02087ef8.c` that pass
string data to 0207c1e0. The unused first argument is modeled as an opaque
context. None of the zero-returning adapters reads its arguments. The struct
layouts in the C file cover only the offsets these instructions touch.

## Hard list

None.
