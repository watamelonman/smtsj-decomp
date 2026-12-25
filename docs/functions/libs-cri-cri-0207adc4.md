# CRI unit 0207adc4

No matching public source was located. The entries retain their linker names
because the ARM instructions establish forwarding behavior but no API names.
All eight match at 100% in objdiff. The unit remains linked from the delink.

| Function | Evidence and contract |
| --- | --- |
| `func_0207ae14` | Tail-calls `func_020821e0` via the literal at 0207ae1c. Paired with 0207ae20 by 0207c3cc. |
| `func_0207ae20` | Tail-calls `func_020821f0` via 0207ae28 on both exit paths of 0207c3cc. |
| `func_0207ae2c` | A single `bx lr` before the call to 0207c734 in 0207c720. No side effects. |
| `func_0207ae30` | A separate `bx lr` after that call. The same pair surrounds 0207f31c in 0207f308. |
| `func_0207c4ac` | Callback pointer at 0207c620. Moves the borrowed message from r1 to r0 and tail-calls 0207c1e0. |
| `func_0207c4bc` | Independent pointer at 0207c624 with the same message forwarding and unused first argument. |
| `func_0207c4cc` | Callback pointer at 0207c63c. Calls 0207c720 then sets r0 to zero. |
| `func_0207c4dc` | Callback pointer at 0207c630. Calls 0207f308 then sets r0 to zero. |

The message type follows calls passing string data to 0207c1e0 in
`libs/CRI/cri_02087ef8.c`. The unused first argument is modeled as an opaque
context. Neither zero-returning adapter consumes any arguments.
