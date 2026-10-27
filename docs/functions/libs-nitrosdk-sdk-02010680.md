# sdk_02010680

This partial C unit implements the sixteen reconstructed functions below. The
remaining routines and the linked image still come from the delink; completion
configuration is human-owned. Every entry reports 100% in `build/report.json`.

Public-source search: searched for NitroSDK WM accessor/callback implementations
in pret/pokeheartgold and pret/pokeplatinum. Network retrieval did not provide a
usable source during this task. The implementation therefore follows the local
delinked instructions; original `func_` symbols are retained without speculative
SDK API names.

| Function | Instruction evidence and contract | Match |
| --- | --- | --- |
| `func_02010680` | Loads global `data_02154c40` +4, stores a callback at work +0x18 + index*4. Caller supplies a valid index and borrowed callback. | 100% |
| `func_0201079c` | Returns the provider-owned pointer at global +4; no allocation. | 100% |
| `func_020107ac` | Reads the unsigned halfword at global +0; returns 0 when nonzero, otherwise 3. | 100% |
| `func_020107c8` | Validates readiness through `func_020107ac`, refreshes the two-byte status block through `func_02006c5c`, and reports 3 for status values 0/1 or 0 otherwise (020107dc..02010804). | 100% |
| `func_020108a4` | Saves interrupt state through `func_02007a58`, reads work +0x150 as an unsigned halfword (zero if work is absent), restores state through `func_02007a6c`. Returns a 32-bit zero-extended value. | 100% |
| `func_020108d4` | Uses the same interrupt protection, reads a full word at work +0x14c (zero if absent), truncates to 16 bits after restoring state. | 100% |
| `func_020109dc` | Validates readiness, registers the borrowed callback for command 1, submits that command with a zero count, and maps submission success to status 2 (020109f4..02010a0c). | 100% |
| `func_02010a14` | Requires provider state 2 through `func_02010810`, registers the callback for command 2, submits it, and maps success to status 2 (02010a1c..02010a4c). | 100% |
| `func_02010a54` | Requires provider state 7, registers the callback for command 9, submits it, and maps success to status 2 (02010a5c..02010a8c). | 100% |
| `func_02010c34` | Literal indirect tail call to `func_02010bec`, forwarding caller-owned work and returning the signed status. | 100% |
| `func_02010c40` | Clears the provider work flag at +0x50d and the state halfword at +0x1316, then dispatches event 17 through the optional +0x51c callback (02010c44..02010c78). | 100% |
| `func_02010c84` | Invokes `func_020109dc` with the stored +0x508 callback, reports the result through `func_02010d98(1, result)`, and maps asynchronous status 2 back to 0 (02010c8c..02010cb0). | 100% |
| `func_02010cbc` | Literal indirect tail call to argument-free `func_02010c84`, returning its signed status. | 100% |
| `func_02010d5c` | Under interrupt protection, wakes the optional state thread at +0x1320, runs `func_02010cc8`, and restores the saved interrupt state (02010d60..02010d8c). | 100% |
| `func_02010d98` | Returns immediately for results 0/2; otherwise reports event 255 with a four-byte stack packet holding command and result. The two halfwords are declared volatile so the compiler keeps the original `strh` order and the callback's borrowed view at sp+0/sp+2 (02010db8..02010dd0). | 100% |
| `func_02010dd0` | Reads the provider pointer at `data_02155720` and returns its nonzero test as 0 or 1. | 100% |

The work/global layout views remain private to the C unit. The callback table's
17-entry extent follows the neighboring command-index stores (including index
16 at 02010bd0). No ownership changes.

Validation: the match gate reports all C functions in this unit at 100%, the
anticheat gate passes, the nine existing unit tests pass, and the checksum gate
reports the linked image byte-identical to the original. `func_02010d98` needed
the packet ordering work described above: a plain struct let the compiler emit
the second halfword first, which left the function at 84.07% until the packet
was expressed as the two volatile halfwords the original stores.

Hard list: none of the sixteen reconstructed functions.
