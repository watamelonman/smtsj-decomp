# libs/unknown/lib_02049bac

No matching public SDK source was identified. The original ARM loads, address
calculations and absolute call relocations establish the operations below.
The partial layout views are local and borrow caller-owned storage.

| Symbol | Evidence and contract |
| --- | --- |
| `func_02049c28` | Copies the two halfwords at entry +4/+6 into the caller's pair. BattleTask and units 020946e0/020bbd6c read the result as signed coordinates. |
| `func_0204a0d8` | Returns null or entry +0x1b8. Unit 02047788 treats the result as a halfword ID list. |
| `func_0204a244` | Returns zero for null or the word at +0x170. Unit 02044904 compares this state with 7. |
| `func_0204a67c` | Tail-calls `func_0204a44c` with the entry and selector. Unit 020afc28 tests the returned value for selector 21. |
| `func_0204a688` | Tail-calls `func_0204a538`, which sets two-bit fields at +0x180 for selectors 15–19. |
| `func_0204a714` | Tail-calls `func_0204a5c4`, which clears selected fields in the block at +0x17c. |
| `func_0204aa18` | Returns zero for null or the word at +0x28 that unit 0209ee4c passes to `func_0204f158`. |
| `func_0204ab14` | Returns zero for null or the word at +0x28c. Units 020b0b5c use it as the mode-one base value. |
| `func_0204ab98` | Returns zero for null or the word at +0x284. Units 020aa118 and 020b0b5c use it as the mode-zero limit. |
| `func_0204acdc` | Adds +0x294 unconditionally. Library 020ba678 uses the result as an embedded state pointer. |
| `func_0204ae74` | Clears the two words at +0x38 and +0x3c that `func_0204ae84` initializes together. |
| `func_0204af70` | For a non-null work, stores the manager alias at +0xe8 of the inner work selected by +0x14. |
| `func_0204afe0` | Tail-calls `func_02039bb4` with the inner work at +0x14 and the caller's index unchanged. |
| `func_0204b044` | Tail-calls `Unk039bb4_Thunk_0203ab84` with the inner work at +0x14 and returns its state. Unit 02095560 switches on the result. |
| `func_0204b404` | Returns zero for null or the work's +0x20 state. Unit 02095560 stops its phase transition when this is zero. |
| `func_0204b66c` | Tail-calls `func_0204bb9c` with the integer ID supplied by unit 0202f2a8. |
| `func_02049c58` | Copies the halfwords at +8 and +10 into the position buffer supplied by unit 020eed24. |
| `func_02049ca4` | Copies three words from +0x10 into the signed position vector used by unit 0209d060. |
| `func_02049cd4` | Copies the alternate three-word position at +0x1c for unit 0209d060. |
| `func_0204a160` | Reads the word at +0x184 with a 24-byte stride. Unit 020ea208 passes indices 0 and 1. Null returns zero. |
| `func_0204a178` | Reads the unsigned byte at +0x18a with the same 24-byte stride. Null returns zero. |
| `func_0204a230` | Returns zero for null or the signed halfword at +0x1b4 extended to a word. |
| `func_0204a870` | Returns 1 if the word at +0x2a8 is nonzero and 0 otherwise. Unit 02044904 checks for null first. |
| `func_0204b504` | Stores 1 at data_0215eea4 +4. The relocation addresses the global storage directly, beside the context pointer used by lib_0204d1bc. |

All 24 documented functions match the original instructions. Hard list: none.
