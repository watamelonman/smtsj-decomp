# libs/unknown/lib_02049bac

No matching public SDK source was identified. The original ARM loads, address
calculations and absolute call relocations establish the operations below.
The partial layout views are local and borrow caller-owned storage.

| Symbol | Evidence and contract |
| --- | --- |
| `func_02049c0c` | Stores the by-value pair in the +4 slot. BattleTask passes the object's x/y position. |
| `func_02049c3c` | Stores the by-value pair in the +8 slot. BattleTask passes the same x with the bounds-adjusted y. |
| `func_02049c6c` | Stores the by-value pair in the third +0xc slot; the pair getters only read the +4 and +8 slots. |
| `func_02049c88` | Copies a 12-byte by-value vector into the +0x10 position slot. BattleTask passes three fixed-point coordinates. |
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
| `func_0204afe0` | Tail-calls `func_02039bb4` with the inner work at +0x14 and the caller's index unchanged, returning the selection word. |
| `func_0204b044` | Tail-calls `Unk039bb4_Thunk_0203ab84` with the inner work at +0x14 and returns its state. Unit 02095560 switches on the result. |
| `func_0204b404` | Returns zero for null or the work's +0x20 state. Unit 02095560 stops its phase transition when this is zero. |
| `func_0204b66c` | Tail-calls `func_0204bb9c` with the integer ID supplied by unit 0202f2a8. |
| `func_02049c58` | Copies the halfwords at +8 and +10 into the position buffer supplied by unit 020eed24. |
| `func_02049ca4` | Copies three words from +0x10 into the signed position vector used by unit 0209d060. |
| `func_02049cd4` | Copies the alternate three-word position at +0x1c for unit 0209d060. |
| `func_0204a1d0` | Reads the record word at +0x194 (record +0x10) with a 24-byte stride; null returns zero. Units 020aa118 and 020ea208 use it as the mode-indexed first operation query. |
| `func_0204a1e8` | Reads the record word at +0x18c (record +8) with the same stride; null returns zero. Units 020aa118 and 020ea208 use it as the mode-indexed second operation query. |
| `func_0204a200` | Reads the unsigned record byte at +0x18b (record +7) with the same stride; null returns zero. |
| `func_0204a218` | Reads the unsigned record byte at +0x190 (record +0xc) with the same stride; null returns zero. |
| `func_0204a160` | Reads the word at +0x184 with a 24-byte stride. Unit 020ea208 passes indices 0 and 1. Null returns zero. |
| `func_0204a178` | Reads the unsigned byte at +0x18a with the same 24-byte stride. Null returns zero. |
| `func_0204a230` | Returns zero for null or the signed halfword at +0x1b4 extended to a word. |
| `func_0204a870` | Returns 1 if the inner-work pointer at +0x2a8 (resource work +0x294, field +0x14) is nonzero and 0 otherwise. Unit 02044904 checks for null first. |
| `func_0204b504` | Stores 1 at data_0215eea4 +4. The relocation addresses the global storage directly, beside the context pointer used by lib_0204d1bc. |
| `func_02049cb8` | Stores the three incoming vector words at +0x1c, paired with the copy out by func_02049cd4. |
| `func_0204b4c4` | Returns the context pointer at data_0215eea4 unless the flag at +4 equals one, in which case it returns null. |
| `func_0204b6f4` | Writes one to the first word of the context at data_0215eea4 if present, independently of the adjacent flag. |
| `func_0204a120` | Reads the unsigned halfword at entry +0x188 plus 24 bytes per index. Null returns zero. |
| `func_0204a140` | Reads the unsigned halfword at entry +0x192 plus 24 bytes per index. Null returns zero. |
| `func_0204a190` | Reads the unsigned halfword at entry +0x198 plus 24 bytes per index. Null returns zero. |
| `func_0204a1b0` | Reads the unsigned halfword at entry +0x19a plus 24 bytes per index. Null returns zero. |
| `func_0204a850` | Clears bit zero of the byte at +0x282 and returns one. Null returns zero without a write. |
| `func_02049bac` | Tests bit zero at +0x27c before comparing the word at +0x26c with the supplied value. |
| `func_02049d58` | Returns zero for a zero numerator, 1024 for equal nonzero operands, otherwise divides the shifted 32-bit numerator by a nonzero signed denominator. |
| `func_0204a720` | Passes the packed state at +0x17c and update to func_0204980c and returns one. Either null argument returns zero. |
| `func_0204a82c` | Tests bit zero at +0x282, returning zero for a missing entry. |
| `func_0204ac4c` | Copies 48 bytes from +0x1e8 to +0x218 via func_02008904 and returns one, or zero for null. |
| `func_0204b01c` | Forwards the file at +4 and name to the directory scan in func_02039c60. Missing work or file returns -1. |
| `func_0204b4e0` | Stores the allocation for 0xa24 bytes at data_0215eea4 and sets its adjacent flag to one. |
| `func_0204b6d0` | Passes the global context to func_020516d0 and clears only the pointer. |
| `func_0204a74c` | Negates the three signed axis bytes of the packed state at +0x17c and returns one; null returns zero. The local axis pointer keeps the original fixed +0x17c base with an index loop. |
| `func_0204a780` | Sets bit index in the four flag bytes at +0x280, at byte index / 8 and bit index % 8; null is ignored. Callers use indices 5–13. |
| `func_0204a9ec` | Returns one when the entry is null or its +0x170 state is one, otherwise zero. Units 0204d1bc and 020bbd6c exclude entries whose result is nonzero. The two-case switch preserves the original separate zero-return block. |
| `func_0204aa64` | For a non-null entry and nonzero argument, clears the +0x288 mode-one limit, sets flag bit 4 and clears flag bit 3 at +0x282; returns zero. Unit 020aa118 passes 1. The nonzero guard wraps the writes so both exits share the return-zero path. |
| `func_0204aba8` | For a non-null entry, clears the +0x284 and +0x28c mode words, clears flag bits 3 and 4, then clears the +0x288 mode-one limit. Null is ignored. |
| `func_0204ac74` | Clears the state words of the two 24-byte slots at +0x1f0 and +0x208 and returns one; null returns zero. |
| `func_0204aff0` | Looks up a name through `func_0204b01c`; a missing name or failed lookup returns zero, otherwise `func_0204afe0` selects the index and its result is returned. |
| `func_0204b3a0` | Releases the +0x10 allocation through `func_02053000`, clears +0x10 and +0x28, and returns one; null returns zero. |
| `func_02049bd4` | Returns one only when bit zero at +0x27c is set, the +0x26c state equals 6, and the +0x270 word equals the supplied value. The nested guards preserve the original shared zero-return block. |
| `func_02049fb4` | Returns `data_0214343c[clamp(entry[index + 0x1c4], 3)]`; a null entry returns table[0]. The original has two literal-pool relocations to the same table, so the two branches use distinct `extern "C"` declarations in C++ namespaces (see DEC-545). |
| `func_0204a0e8` | Scans the six halfwords at +0x1b8 for the supplied value and returns one on a match, otherwise zero. The list comes from `func_0204a0d8`; the original does not guard a null entry. |
| `func_0204a7f4` | Tests the indexed bit in the four flag bytes at +0x280 at byte index / 8 and bit index % 8; a null entry reads as clear. |
| `func_0204aca4` | Zeroes the two 48-byte blocks at +0x1e8 and +0x218 with `func_02008848` and returns one; a null entry returns zero. |
| `func_0204ab24` | Returns one when `func_02049d80(entry, 1)` is at most the +0x28c mode-one base plus the supplied value; a null entry returns zero. |
| `func_0204add4` | Returns the +5 kind of the CampStatus entry named by the +0x1d8 halfword, or the current tier from `Unk02ee5c_GetTierFromField70` when that id is zero; a null entry returns zero. |
| `func_0204af3c` | Stores the borrowed header at +4 and the mode word at +8, resolves the header's first record into +0x14, and returns one when resolution succeeds; null work or header returns zero. |
| `func_02049f24` | Returns the leading word of the 12-byte record selected by an index in 0..26 at table +0x30; an out-of-range index or null table returns zero. Unit 0204d1bc divides by the result, unit 020ab1b8 multiplies by it. |
| `func_0204a7b4` | Clears the indexed bit in the four flag bytes at +0x280 at byte index / 8 and bit index % 8; a null work is ignored. |
| `func_0204aa28` | Stores the +0x288 mode-one limit, sets flag bit 3 and clears flag bit 4 for a non-null entry and nonzero value; returns one when the value is exactly one. |
| `func_0204aa98` | Resolves the mode-one limit: flag bit 3 returns +0x288, flag bit 4 returns zero, otherwise the +0x170 state; a null entry returns zero. |
| `func_0204aad4` | For a non-null entry, marks flag bit 3 when the value is nonzero, validates through func_0204ab24, adds the value to the +0x28c base and returns the validation result. |
| `func_0204ab58` | For a non-null entry, marks flag bit 2 when the value is nonzero, validates through func_0204abd8, adds the value to the +0x284 limit and returns the validation result. |
| `func_0204b3cc` | Resolves the first MTBL child of the resource at work +0x10 and looks up the supplied key; a null work or resource returns zero. Unit 0203aae8 passes a kind-0 object and a key. |
| `func_0204b710` | Returns one when the global context is absent, zero when its first word is nonzero, otherwise whether its second word is nonzero. Units 02030240 and 0202f2a8 gate transitions on the result. |
| `func_02049f6c` | Returns the +4 word of the 12-byte record selected by an index in 0..26 at table +0x30; an out-of-range index or null table returns zero. Same guards as `func_02049f24`. |
| `func_0204a254` | Returns one when flag 5 (`func_0204a7f4`) is clear and the `func_0204a244` state is 1, 2, 5, 7 or 11 (jump table over 0..11); otherwise zero. |
| `func_0204a884` | Resets an entry: when an inner work is installed, releases and re-initialises the resource work at +0x294, then clears all 0x2e0 bytes and the slots at +0x170/+0x17c through `func_020497ac`/`func_020497fc`. |
| `func_0204ae84` | Clears the 64-byte resource work, sets +8 to -1 and +0x18 to one, clears +0/+0x20/+0x28/+0x2c and calls `func_0204ae74`; null is ignored. |
| `func_0204af80` | Releases an installed inner work through `Unk039774_Unk_039b10`, clears the +0xc halfword, releases the allocation (`func_0204b3a0`) and frees the +4 file when the +0 word is set; returns one, null returns zero. |
| `func_0204b344` | Between `func_02052f58(0)` and `func_02052f68`, frees the +0x10 allocation and replaces it with `func_02095a60(source, +0xc)`; returns one on success, zero for null work or failure. |
| `func_0204b678` | In global context mode 2 with `func_0204ca1c` returning -1, passes the signed halfwords at +0xc/+0xe to `Unk04bb9c_Unk_04c404` when both are non-negative, otherwise sets the mode to zero. |
| `func_0204b74c` | Subtracts the origin bytes (+8/+9 of the GameState body's +0x23c record) from x/y as 16-bit values and calls `func_0204b7a8` when both are non-negative. |
| `func_02049ce8` | Returns zero for a selector outside 0..26 or a null entry, otherwise the `func_02049d58` ratio of `func_02049d80(entry, index)` to `func_02049f24(entry, index)`. |
| `func_0204a3c4` | For a mode in 1..11 that equals the `func_0204a244` state and passes `func_0204a254`, clears the two state slots; always clears the 12-byte slot at +0x170, clears selector 20 when packed field b5 is set, and returns one; a mode outside the range returns zero. |
| `func_0204a538` | Sets the packed field selected by 15..19: b0/b1/b2 to 2 for 15/16/17 and b3/b4 to 3 for 18/19; other selectors are ignored. |
| `func_0204a694` | Clears packed b0/b1/b2 when they equal 2 and b3/b4 when they equal 3, leaving other values alone. |
| `func_0204a968` | Returns one for a null entry, states 1 and 7, states 2/5/11 with a zero value, and otherwise when `func_02049d80(entry, 0)` is nonpositive. |
| `func_0204abd8` | Validates the mode-zero increment: a null entry returns zero; a completed `func_0204a9ec` or mode-one `func_0204aa98` state accepts only a zero value; otherwise `func_02049d80(entry, 0)` must not exceed the +0x284 limit plus the increment. |
| `func_0204ae08` | Scans the six ids at +0x1b8, resolves each through `func_020cb21c`, and returns the record with the highest nonzero two-bit rank at +0x26 (first wins ties); a null result means none ranked. |
| `func_0204aecc` | For a zero mode enters the critical section, releases the work (`func_0204af80`), resolves the source (`func_02051610`) and installs the header/mode through `func_0204af3c`; a null work/source or unresolved header returns zero, and every path calls `func_02052f68`. |
| `func_02049fec` | Adds a signed delta to the count at +0x2c + 12*index (0..26), clamped to 0 and the `func_02049f24` cap; when record 0 reaches zero a fresh state block from `Unk0afc28_Unk_0b0930(0, 0, 1)` is applied through `func_0204a2c0`. |
| `func_0204a2c0` | Installs a state block (state 1..11) at +0x170 when `func_0204a254` and the flag helpers allow it; states 5/11 set the +0x1f0 mode word to 10 and state 1 zeroes the first record count and the packed block. Returns one on success. |
| `func_0204a44c` | Reads the packed block at +0x17c: signed axis for selectors 12..14, field-set predicates for 15..21 (selectors 18/19 accept values 1 and 3, selector 20 accepts 1..3). |
| `func_0204a5c4` | Clears the packed axis byte (12..14) or bit field (15..21, the `bic` masks 3, 0xc, 0x30, 0xc0, 0x300, 0x1c00, 0xe000). |
| `func_0204a8cc` | Clears an entry whose leading byte-2 value is 2 and returns zero; otherwise zeroes the two bytes at +0x280 and, when asked, bumps the +0x1e0 counter and reinitialises the packed/state blocks via `func_02049998`/`func_02049a58`/`func_020497ac`. |
| `func_0204b414` | Sets the bit for cell `x + y * 45` in one of the two 225-byte context bitmaps (+0x6f2 when the id equals the work-area halfword at +0x35c, +0x7d3 otherwise); the `smlabb` shows both coordinates are halfwords. |
| `func_0204b518` | Re-arms the global context: clears the pending flag (calling `func_0204cbac`), resets the counters and 64/32-byte blocks, calls `func_0204b66c`, sets +0xa14 to -1 and +0xa18 to 1 and returns the context. |
| `func_0204ace4` | Maps the +0x1f0 mode word to a result code: 13 for mode 2 with flag 0, 18 when flag 6 is set or flag 4 is clear, then 7/9, 8, 13, 11/12, 10 or the five-bit kind of the record keyed by +0x1f4 per mode, else 18. |
| `func_02049d80` | Returns the running count (+0 of the 12-byte record at +0x2c) for selectors 0..26. Selectors 8..25 are doubled in state 2, scaled by 3/2 in state 4 and divided by 3 in state 7 (`func_0204a244`). For selectors 8..25 only, the result is also halved while `func_0204a7f4(entry, 0)` is set. Selectors 0 and 1 are limited by `func_02049f24`. The 0x55555556 and 0x51eb851f constants are the /3 and /100 divisions. |
| `func_0204b054` | Runs one step of the work's wait state machine. The step word is at +0x18 and drives a 31-entry jump table. Most steps poll one provider and go back to step 1 (or to 10, 21, 23 or 29). Steps 21 and 23 count down the +0x1c timer. Step 7 calls the +0x38 poll and +0x3c hook with the work, then `func_0204ae74`. Step 1 finishes through `func_0204b3a0`, sets +0x20 and returns 0. Step 2 also returns 0, and every other step returns 1. |
| `func_0204b7a8` | If `Unk04bb9c_IsKind02Or32to34` excludes the kind of body-relative cell (x, y), returns at once without touching bitmapA. Otherwise it marks the cell in context bitmapA (+0x6f2, 45 cells per row), then raises flag `func_0204ca38(kind)` through `Unk02f078_SetFlag380`. It then counts matching cells to the left of x, starting from the row count at context +0x12 (ungrouped) or +0x62 `[sub][group-1][row]`. That ordinal is set in the bitmap returned by `Unk02e000_Call_02e4dc` / `func_0202e4dc`, and a new bit is reported to `func_020352f4`. In the ungrouped path, value 980 is mapped to 0 before `func_0202e4dc` (original `cmp #980; moveq #0`); why 980 is special is not established. |

All 99 documented functions match the original instructions. There are no remaining hard-list entries for this card.
