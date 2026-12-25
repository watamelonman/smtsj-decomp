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
| `func_0205ad18` | Copies the object words at +0x50 and +0x4c into the caller's two out pointers. | 100% |
| `func_0205ad78` | Stores its first argument at `data_0216a0fc` +0x00 and its second at +0x84. | 100% |
| `func_0205ad9c` | Calls `func_0205ad8c` and returns the 24-byte table entry selected by the index (`mla` by 0x18). | 100% |
| `func_02058af8` | Returns the +0x15 byte of table entry `index` as a 0/1 boolean. | 100% |
| `func_02059ce8` | Fills `data_02143bb0`: +0x08 = first arg, +0x04 = second arg, +0x00 = 16. | 100% |
| `func_02059c4c` | Uses `index >> 7` as the 24-byte table page and returns record `index & 0x7f` of its 12-byte array. | 100% |
| `func_02059ea8` | Tail-calls `func_02008904(src, state->+0x14->+0x10, state->+0x30)`, a bulk copy. | 100% |
| `func_02059ec8` | Tail-calls `func_02008644(value, state->+0x14->+0x10, state->+0x30)`, a bulk fill. | 100% |
| `func_02058a64` | Scans a 128-entry 24-byte table and returns the first index whose +0x00 pointer is null, else -1. | 100% |
| `func_02058b78` | Fills an object prefix from seven arguments: +0x0c/+0x10 both take the fourth, +0x1c/+0x20 clear, halfword flags +0x34/+0x36 become 1 (`stmib` groups +0x04/+0x08). | 100% |
| `func_02059d04` | Clears the +0x38 word of all 32 slots in the 60-byte `data_02169974` table. | 100% |
| `func_02059d2c` | Returns the first index whose `data_02169974` +0x38 word is zero, else -1. | 100% |
| `func_02059e7c` | Null-safe release: frees the object's +0x28 pointer through `func_02053000`, clears +0x28 and +0x38, then returns 1. | 100% |
| `func_0205a99c` | Returns pool record `index` (`records + index*92`); an out-of-range index calls `func_02007e94` (OS_Terminate). | 100% |
| `func_0205a9d0` | Resizes the pool: allocates `count*92` bytes, clears them with `func_02008848`, then stores the count. | 100% |
| `func_0205acd4` | Calls `func_0205aa78` on the object's +0x0c region with a scratch word and returns +0x1c advanced by the reported length. | 100% |

No new module boundary was added: the borrowed global, table and object views live in the source
file, and the original linker symbols keep their relocation targets.

## Hard list

None. All twenty-four functions have C definitions whose instructions are identical to the delinked
original; objdiff reports 100% for each. No tests were added because this card uses instruction
matching and the ROM checksum as its oracle.
