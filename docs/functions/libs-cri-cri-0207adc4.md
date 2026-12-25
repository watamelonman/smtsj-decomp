# CRI unit 0207adc4

No matching public source was located. The entries keep their linker names
because the ARM instructions show what each one does but give no API names.
All sixteen match at 100% in objdiff. The unit is still linked from the delink.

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

The message type comes from calls in `libs/CRI/cri_02087ef8.c` that pass
string data to 0207c1e0. The unused first argument is modeled as an opaque
context. None of the zero-returning adapters reads its arguments. The struct
layouts in the C file cover only the offsets these instructions touch.

## Hard list

None.
