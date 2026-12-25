# CRI unit 0207dc1c

The local public-source check found no matching unit. The delinked ARM
instructions and relocations establish the following contracts. All eight
entries match at 100% in objdiff. The partial unit remains linked from the delink.

| Entry | Evidence and behavior |
| --- | --- |
| `func_0207de00` | Loads the signed byte at slot offset 1 with LDRSB and returns the sign-extended value. |
| `func_0207dfd0` | Stores the two words passed through the guarded caller `func_0207dfa4` at +0x3c and +0x40 in order. |
| `func_0207e75c` | Tail-calls `func_02082f08`, which walks the callback table. |
| `func_0207e768` | The entire routine is BX LR. An explicit return preserves the no-op called at 0x0207c480. |
| `func_0207e7b0` | Forwards to `func_0207ae14` before the slot writes in `func_0207d9ac`. |
| `func_0207e7bc` | Forwards to `func_0207ae20` after the same caller sets the active byte. |
| `func_0207e7c8` | Forwards a state pointer to `func_02082788`. A zero result makes `func_0207e6ec` bypass its ten-slot scan. |
| `func_0207f2d0` | STRB writes the low eight bits of the argument at work offset +0xa9. |
