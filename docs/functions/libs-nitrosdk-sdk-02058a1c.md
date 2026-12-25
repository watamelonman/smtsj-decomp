# libs/NitroSDK/sdk_02058a1c

Public-source lookup: searched the repository's reconstructed NitroSDK/MSL units and the
existing prior-art notes for these global accessors and path/pool helpers. The functions are
tiny and reference unnamed BSS globals, so no matching public implementation was identified.
The split's NitroSDK directory alone does not prove SDK provenance. Existing `func_` symbols
are retained because symbol configuration is human-owned; contracts below come from the
original ARM instructions.

| Function | Evidence and contract | Result |
| --- | --- | --- |
| `func_02059cd8` | Stores three consecutive words at `data_02169968` with one `stm`; callers own the values. | 100% |
| `func_0205a990` | Returns the address of the pool header at `data_0216a0f4` (count at +0, record base at +4). | 100% |
| `func_0205aa54` | Tail-calls `func_02008848(records, 0, 92)`, clearing one 92-byte pool record. | 100% |
| `func_0205aa68` | Calls `func_0205a990` and returns the pool count at offset +0. | 100% |
| `func_0205accc` | Adds 28 to its argument and returns the resulting member address inside the caller's object. | 100% |
| `func_0205ad0c` | Stores its second argument at object +0x50 and its third at +0x4c; the object is caller-owned. | 100% |
| `func_0205ad6c` | Returns the address of the path buffer at `data_0216a100`. | 100% |
| `func_0205ad8c` | Loads the pointer at `data_0216a0fc` and returns its value; the pointed-to storage is provider-owned. | 100% |

No new module boundary was added: the borrowed global and object views live in the source file,
and the original linker symbols keep their relocation targets.

## Hard list

None. All eight functions have C definitions whose instructions are identical to the delinked
original; objdiff reports 100% for each. No tests were added because this card uses instruction
matching and the ROM checksum as its oracle.
