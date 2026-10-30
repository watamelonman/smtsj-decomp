# sdk_020504a4 partial match

The sixteen functions below retain the original `func_` symbols because their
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
functions on each card at 100%. The checksum gate reports all artifacts byte-identical;
anti-cheat and all nine repository unit tests passed. No new tests were required
by this card; the original object is the instruction-level acceptance oracle.

## M2-T671 additions

Public-source search included [NitroSDK](https://github.com/ntrtwl/NitroSDK)
and CARD/FS documentation. No corresponding API was identified; the neutral
symbols and instruction-derived contracts are retained.

The private block view now exposes the record array at +0, size halfword at +8,
and enable word at +24. Each 20-byte record borrows a buffer and two synchronous
copy callbacks. Index-taking functions require caller-validated indices.

| Function | Contract and evidence | Result |
| --- | --- | --- |
| `func_020504a4` | Eight-entry switch at 020504b8 maps provider status 0 to 1 and all other statuses to 3. | 100% match. |
| `func_020505f4` | Missing state returns 8; otherwise rounds size +8 to a word boundary using the +11, shift-right, shift-left sequence. The signed multiplication preserves the original compiler expression shape. | 100% match. |
| `func_02050628` | Tests whether buffer byte +8+index equals 1; missing state returns 0. | 100% match. |
| `func_02050668` | Conditionally stores normalized 0/1 at buffer +8+index; missing state does nothing. | 100% match. |
| `func_0205081c` | Writes record callback +16, selecting provider 02008904 when null; MLA establishes the 20-byte stride. | 100% match. |
| `func_02050bb4` | Enabled and marked indices return 1; other indices are marked before forwarding 0205105c. | 100% match. |
| `func_02050bfc` | Checks payload signed-byte sum against packet prefix, returning 6 on mismatch; otherwise invokes record callback +12 and returns 1. | 100% match. |
| `func_02050ce4` | Callback +16 fills the packet payload, then its signed-byte sum is stored in the prefix; returns 1. | 100% match. |

## Hard list

None of the sixteen implemented functions remains unmatched. Other functions in the
translation unit remain supplied by the delinked object, as required by the card.
