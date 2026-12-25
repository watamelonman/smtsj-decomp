# sdk_0205c3fc

Public-source lookup: searched the known NitroSDK reconstructions in
pret/pokediamond and pret/pokeplatinum for these small work-state helpers; no
matching implementation or layout was identified. The directory name alone does
not prove SDK provenance, so existing `func_` symbols and neutral field names
are retained. All contracts below come from the original ARM instructions.

| Function | Evidence and contract | Result |
| --- | --- | --- |
| `func_0205c3fc` | Stores the second argument at +0x30 and the third at +0; `game-unit-02065e88.md` records its caller forwarding two configuration values to a newly created handle. Work storage must be writable. | 100% |
| `func_0205c408` | Stores the selection word at +0x0c, clears the value register and tail-calls `func_0205c41c` with zero. The work must be initialized; the callee owns the full configuration rebuild. | 100% |
| `func_0205c6e0` | Stores constant 2 in the work word at +0x34. | 100% |
| `func_0205c6ec` | Stores constant 0 in the work word at +0x34. | 100% |
| `func_0205c6f8` | Stores constant 1 in the work word at +0x34. | 100% |
| `func_0205ca88` | Loads the pointer at +0x04 and the table pointer at +0x08, takes the index word at pointer +8, computes `index * 40 - 36` into the table, and returns that word. The offset addresses field +4 of the preceding 40-byte record; the index must be nonzero. | 100% |
| `func_0205caa0` | Returns the work word at +0x3c, which `func_0205c41c` clears during configuration. | 100% |
| `func_0205caa8` | Calls `func_0205c408` with the supplied value, then `func_0205c6e0`; saves the work pointer across both calls and returns void. | 100% |

The header exposes only the fields read or written by these eight helpers:
+0x00, +0x04, +0x08, +0x0c, +0x30, +0x34 and +0x3c. Remaining storage is
padding; the provider retains ownership of the work area and of both referenced
tables.

## Hard list

None. All eight functions match the delinked original at 100%.
