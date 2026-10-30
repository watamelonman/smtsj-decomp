# sdk_020504a4 partial match

The eight functions below retain the original `func_` symbols because their
subsystem identity is not established. A public NitroSDK source search did not
identify this unit; these implementations follow the delinked ARM instructions.
The public pokediamond source-tree lookup was also attempted, but the network
request did not complete. No SDK API identity is claimed.

The state at `data_0215f010` is borrowed: its halfword at +0 is queried, and its
pointer at +4 references a provider block whose +28 pointer is cleared through
the existing memory-fill provider. The views stay private to this C unit.

| Function | Contract and evidence | Result |
| --- | --- | --- |
| `func_020504e8` | Compares a raw word against six entries of `data_021437c0`, returning 1 on the first equality and 0 otherwise; six-iteration CMP/BCC loop. | Exact instruction/relocation comparison passed. |
| `func_020505ac` | Sums `size` signed bytes into a wrapping unsigned word; LDRSB, unsigned index comparison, zero-length guard. Input remains caller-owned. | Exact instruction/relocation comparison passed. |
| `func_020505d8` | Returns whether the state halfword at +0 is nonzero; LDRH followed by conditional boolean moves. | Exact instruction/relocation comparison passed. |
| `func_020506ac` | Gets the byte count from `func_020505f4`, then clears the buffer at state->pointer +28 with `func_02008848`. State and buffer must be valid. | Exact instruction/relocation comparison passed. |
| `func_02050ae0` | Returns 2 if `func_0200fbdc` returns zero; otherwise returns `func_020504a4`'s result. Ordered calls and conditional return establish this contract. | Exact instruction/relocation comparison passed. |
| `func_02051040` | Returns 8 if `func_0205135c` returns zero; otherwise forwards to `func_02050afc`. | Exact instruction/relocation comparison passed. |
| `func_020510f4` | Returns 8 if state is absent; otherwise passes the original word index and mode 0 to `func_02050c40`. | Exact instruction/relocation comparison passed. |
| `func_0205135c` | Returns whether the provider pointer at state +4 is nonnull; no dereference or ownership transfer. | Exact instruction/relocation comparison passed. |

Validation: the build and objdiff match gate passed with all eight requested
functions at 100%. The checksum gate reports all artifacts byte-identical;
anti-cheat and all nine repository unit tests passed. No new tests were required
by this card; the original object is the instruction-level acceptance oracle.

## Hard list

None of the eight requested functions remains unmatched. Other functions in the
translation unit remain supplied by the delinked object, as required by the card.
