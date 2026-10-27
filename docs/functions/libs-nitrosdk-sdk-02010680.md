# sdk_02010680

This partial C unit implements the twenty-six reconstructed functions below.
The linked image still comes from the delink; completion configuration is
human-owned. Every entry reports 100% in `build/report.json`.

Public-source search: searched for NitroSDK WM/PXI queue and callback
implementations in pret/pokeheartgold and pret/pokeplatinum. Network retrieval
did not provide a usable source during this task. The implementation therefore
follows the local delinked instructions; original `func_` symbols are retained
without speculative SDK API names.

| Function | Instruction evidence and contract | Match |
| --- | --- | --- |
| `func_02010680` | Loads global `data_02154c40` +4, stores a callback at work +0x18 + index*4. Caller supplies a valid index and borrowed callback. | 100% |
| `func_02010698` | Dequeues one message from `data_02154c48` through `func_02006934` (020106a8), invalidates its first two bytes (020106c0) and returns it when halfword 0 has bit 15 set (020106c8); otherwise re-queues it through `func_020069d8` and returns null (020106e0). | 100% |
| `func_020106f0` | Builds a 0x100-byte message for `command`, copies `count` variadic words after the command halfword (02010718..0201074c), publishes it through the PXI send `func_0200a4a0(10, ...)` (02010768) and queues it for `func_02010698` (0201077c). Returns 8 when no message was available or the send failed, 2 on success (02010780..02010788). | 100% |
| `func_0201079c` | Returns the provider-owned pointer at global +4; no allocation. | 100% |
| `func_020107ac` | Reads the unsigned halfword at global +0; returns 0 when nonzero, otherwise 3. | 100% |
| `func_020107c8` | Validates readiness through `func_020107ac`, refreshes the two-byte status block through `func_02006c5c`, and reports 3 for status values 0/1 or 0 otherwise (020107dc..02010804). | 100% |
| `func_02010810` | Validates readiness, invalidates the status block (0201082c..0201083c) and returns 0 when the state halfword equals one of the `count` variadic words, otherwise 3 (0201085c..02010890). | 100% |
| `func_020108a4` | Saves interrupt state through `func_02007a58`, reads work +0x150 as an unsigned halfword (zero if work is absent), restores state through `func_02007a6c`. Returns a 32-bit zero-extended value. | 100% |
| `func_020108d4` | Uses the same interrupt protection, reads a full word at work +0x14c (zero if absent), truncates to 16 bits after restoring state. | 100% |
| `func_02010904` | Stores `callback`/`argument` in the +0xcc/+0x10c work tables at `index` (0201099c). When `callback` is non-null it also builds the 68-byte packet at 02010940..02010964, fills it with the saved work values (020109b0..020109b8) and invokes it under interrupt protection (020109c0). Returns the readiness status, else 0. | 100% |
| `func_020109dc` | Validates readiness, registers the borrowed callback for command 1, submits that command with a zero count, and maps submission success to status 2 (020109f4..02010a0c). | 100% |
| `func_02010a14` | Requires provider state 2 through `func_02010810`, registers the callback for command 2, submits it, and maps success to status 2 (02010a1c..02010a4c). | 100% |
| `func_02010a54` | Requires provider state 7, registers the callback for command 9, submits it, and maps success to status 2 (02010a5c..02010a8c). | 100% |
| `func_02010a94` | Requires provider state 7/8/9/10/11 through `func_02010810(5, 7, 9, 8, 10, 11)` (02010aa8..02010ac8). States 7 and 9 accept indices 1..15 and require the cached command mask at status+0x182 to have that index's bit set (02010b0c..02010b30, else 7); any other state accepts only index 0 (else 6). Then registers the callback for command 13 and submits it with a one-word mask `1 << index` (02010b50..02010b78); success maps to 2. | 100% |
| `func_02010b7c` | Requires state 9 or 10 through `func_02010810(2, 9, 10)` (02010b98), checks the ready handle at status+0xc (02010bb8), then registers and submits command 16 with the caller's callback (02010bd0..02010bdc); success maps to 2. | 100% |
| `func_02010bec` | Cancels the request record: returns 6 for a null pointer and 3 when +0x80e is clear, otherwise clears the callback slot for the +0x816 index through `func_02010904` and erases +0x80e/+0x81c (02010bfc..02010c30). | 100% |
| `func_02010c34` | Literal indirect tail call to `func_02010bec`, forwarding caller-owned work and returning the signed status. | 100% |
| `func_02010c40` | Clears the provider work flag at +0x50d and the state halfword at +0x1316, then dispatches event 17 through the optional +0x51c callback (02010c44..02010c78). | 100% |
| `func_02010c84` | Invokes `func_020109dc` with the stored +0x508 callback, reports the result through `func_02010d98(1, result)`, and maps asynchronous status 2 back to 0 (02010c8c..02010cb0). | 100% |
| `func_02010cbc` | Literal indirect tail call to argument-free `func_02010c84`, returning its signed status. | 100% |
| `func_02010cc8` | Provider handshake: with the work flag at +0x50d clear it dispatches event 0 (02010cf0), otherwise raises the +0x526 gate (02010d1c) and either queues `func_02010cbc` through `func_02010f50` returning 0 or runs `func_02010c84` and returns its status (02010d20..02010d40). See DEC-044 for the source order. | 100% |
| `func_02010d5c` | Under interrupt protection, wakes the optional state thread at +0x1320, runs `func_02010cc8`, and restores the saved interrupt state (02010d60..02010d8c). | 100% |
| `func_02010d98` | Returns immediately for results 0/2; otherwise reports event 255 with a four-byte stack packet holding command and result. The two halfwords are declared volatile so the compiler keeps the original `strh` order and the callback's borrowed view at sp+0/sp+2 (02010db8..02010dd0). | 100% |
| `func_02010dd0` | Reads the provider pointer at `data_02155720` and returns its nonzero test as 0 or 1. | 100% |
| `func_02010dec` | Inserts the caller's node into the priority-ordered list at `data_02155720` under interrupt protection. Returns without linking when the provider is absent or the node's bit 0 is already set (02010e14..02010e20); priorities above 31 are remapped from the provider's +0x70 word (32 -> -1 clamped at 0, 33 -> +1 clamped at 31, 34 -> unchanged, other -> 31; 02010e24..02010e70). The +4 word stores bit 0 set plus the priority in bits 1..31 (02010e74..02010e94), and +8/+0xc hold the caller's words. An empty list installs the node and wakes the provider (02010ea8..02010ec4); the embedded sentinel at +0xc4 is appended and clears `data_02155720` (02010ec8..02010f00); other nodes are inserted by descending priority (02010f04..02010f3c). The head is volatile to keep the original reloads; see DEC-045. | 100% |
| `func_02010f50` | Under interrupt protection, forwards `value` to the node list at `data_02155720+0xc4` through `func_02010dec` when the provider pointer exists (02010f74..02010f84), then restores the saved interrupt state. | 100% |

The work/global layout views remain private to the C unit. The callback table's
17-entry extent follows the neighbouring command-index stores (including index
16 at 02010bd0). The two work tables used by `func_02010904` are 16 entries each
(+0xcc callback, +0x10c context); 16 entries is the largest count that ends at
word14c. The 0x5c..0xcb gap keeps them at the original offsets.
`Unk02010680Status`, `Unk02010680Packet` and `Unk02010680Request` document only
the bytes these functions read or write. No ownership changes.

Validation: the match gate reports all C functions in this unit at 100%, the
anticheat gate passes, the existing unit tests pass, and the checksum gate
reports the linked image byte-identical to the original. `func_02010d98` needed
the packet ordering work described above: a plain struct let the compiler emit
the second halfword first, which left the function at 84.07% until the packet
was expressed as the two volatile halfwords the original stores. The variadic
helpers (`func_020106f0`, `func_02010810`) read their arguments through the
aligned home-area pointer because the repo has no `stdarg.h`; the emitted
prologue and argument walk match the original.

Hard list: none of the twenty-six reconstructed functions. `func_02010dec`
needed the volatile head documented in DEC-045 to reproduce the two original
priority-list head reloads; a non-volatile field lets mwccarm coalesce them and
drops four bytes.
