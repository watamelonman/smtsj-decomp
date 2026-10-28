# CRI unit 0208093c — M2-T605 / M2-T606 / M2-T607 / M2-T608

All thirty-two implemented functions match the delinked ARM originals at 100%
with the configured mwccarm 2.0/sp1p5 compiler. The existing `func_` symbols are
retained: the unit exposes no strings of its own and the callers only use the
functions as opaque record accessors, validators and sequence wrappers, so no
supported middleware API names were established.

The object operated on by the helpers is 0x48 bytes: `func_02080cc0` clears
0x48 bytes at 02080cf8. The state word at +0x0c, the result word at +0x10, the
eight flag bytes at +0x28, the callback at +0x38 and its context at +0x3c are
named in this unit; M2-T607 additionally names the +4 handle and the +8 value
word because the diagnostics distinguish "NULL pointer" from "Specified handle
is invalid". The remaining bytes stay opaque. Records are caller-owned and
merely borrowed by these helpers.

## M2-T605 functions

| Function | Contract and instruction evidence |
| --- | --- |
| `func_02080988` | Returns the record's state word (+0x0c) to idle (0) when it holds 3; every other value is left unchanged. Evidence: `ldr r1,[r0,#12]`, `cmp r1,#3`, conditional `moveq`/`streq` at 02080988..02080994. |
| `func_0208099c` | Reads the 32-bit result word at +0x10 (`ldr r0, [r0, #16]` at 0208099c). `func_020809b8` produces that value from `func_0207b784`, so the accessor is a pure read. |
| `func_020809a4` | Writes 1 to the bss word `data_021734f0` (literal-pool address load, `mov r1,#1`, `str r1,[r0]` at 020809a4..020809ac). No function in this card reads the word; the adjacent record pool at `data_021734f4` is cleared by `func_0208073c`. |
| `func_02080aac` | Tail-calls `func_02081718` with the address of `data_021463a8` (`ldr ip`, `ldr r0`, `bx ip` at 02080aac..02080ab4). Relocs identify both symbols; 02081718 in turn tail-calls `func_0208228c` with the same pointer, so the data object stays opaque. |
| `func_02080afc` | Runs the observed four-call sequence `func_02081f9c`, `func_02081fec`, `func_02080b14`, `func_02081ff8` (`push {r3,lr}` plus four `bl` at 02080afc..02080b10). No result is consumed. |
| `func_02080b6c` | Runs the observed four-call sequence `func_02081fec`, `func_02080b84`, `func_02081ff8`, `func_02081fc4` (`push {r3,lr}` plus four `bl` at 02080b6c..02080b80). No result is consumed. |
| `func_02080ca4` | Preserves its record argument in r4, calls `func_02081fec`, passes the record to `func_02080cc0`, then calls `func_02081ff8`. Evidence: `mov r4,r0` at 02080ca8, the r4 reload before the middle call at 02080cb4, and `pop {r4,pc}`. `func_02080cc0` validates the 0x48-byte record and clears it. |
| `func_02081124` | Forwards its three arguments unchanged to `func_02081130` by tail call (`ldr ip`, `bx ip` at 02081124..0208112c). `func_02081130` checks the first pointer and its +4 word, then treats the third argument as a two-word offset/length pair (`ldm r4,{r1,r2}`), which fixes the forwarded contract as (object, mode, lengths). Relocs show 02081124 stored as a callback at 0x02146398. |

## M2-T606 functions

| Function | Contract and instruction evidence |
| --- | --- |
| `func_0208093c` | Moves an idle record to the started state: a nonzero +0x0c word returns immediately, otherwise +0x10 is cleared and +0x0c becomes 1. Evidence: `ldr/cmp/msrne` at 0208093c..02080940, then `mov r1,#0` / `str r1,[r0,#16]` / `mov r1,#1` / `str r1,[r0,#12]` at 02080944..02080958. |
| `func_0208095c` | Resets the state word to 0 and clears the eight bytes at +0x28..+0x2f with eight separate `strb` at 02080960..02080978. The following `func_020809b8` passes the same +0x28 address to `func_0207b784`/`func_0207c0dc`, so the eight bytes are a caller-visible output area. |
| `func_02080bd0` | Preserves `(object, arg1, arg2)` across a `func_02081fec` call, forwards them to `func_02080c04`, calls `func_02081ff8`, and returns the claimed record (or null). Evidence: r6/r5/r4 argument spills at 02080bd8..02080be0, the reloaded r0/r1/r2 at 02080bf0..02080bf8, and the r4 result reload before `pop` at 02080bec. `func_02080c04` scans the 24-slot table at `data_021735e8` and initialises the 0x48-byte slot. |
| `func_02080d20` | Brackets a `func_02080d44(record)` call with `func_02081fec`/`func_02081ff8` and returns its result. Evidence: `mov r4,r0` at 02080d28 and the r4 reload after the second call. `func_02080d44` returns 0 for a null record or a clear +4 flag, otherwise the +8 word (`ldrne r0,[r0,#8]` at 02080d40). |
| `func_02080d98` | Preserves `(record, callback, context)` across `func_02081fec`, forwards them to `func_02080dc4`, then calls `func_02081ff8`. Evidence: r6/r5/r4 spills at 02080d9c..02080da4 and reloads at 02080db0..02080db8. `func_02080dc4` stores the two words at +0x38/+0x3c once the +4 flag is set (`strne r1,[r0,#56]`, `strne r2,[r0,#60]`). |
| `func_02080e14` | Brackets a `func_02080e30(record)` call with `func_02081fec`/`func_02081ff8`; no result is consumed. Evidence: the r4 spill/reload and three `bl` at 02080e14..02080e28. `func_02080e30` resets the record's +0x0c/+0x10/+0x14/+0x18/+0x28..+0x34 words. |
| `func_02080ea4` | Preserves `(record, mode)` across `func_02081fec`, calls `func_02080ed0`, calls `func_02081ff8`, and returns the selected counter. Evidence: r5/r4 spills at 02080eac..02080eb0 and the r4 result reload at 02080ebc. `func_02080ed0` returns +0x0c for mode 1, +0x10 for mode 0, and otherwise tail-calls the +0x38 callback with the +0x3c context and status -3 (`mvn r1,#2`, `bx r2`). |
| `func_020812b0` | Preserves `(record, mode, range)` across `func_02081fec`, forwards them to `func_020812dc`, then calls `func_02081ff8`; no result is consumed. Evidence: r6/r5/r4 spills at 020812b8..020812c0 and reloads at 020812c8..020812d0. `func_020812dc` consumes the range as `{offset,length}` (`ldr r2,[r6,#4]`, `ldr r4,[r6]`) and advances the record counters by that length. |

## M2-T607 functions

| Function | Contract and instruction evidence |
| --- | --- |
| `func_02080ac0` | Reports a diagnostic by copying the `code` argument into a 64-byte stack buffer with `func_0208d68c` (strcpy), appending `message` with `func_0208d6b0` (strcat), and passing the text to `func_02081718`. Evidence: `sub sp,sp,#64` and `mov r1,#64` before both calls at 02080ac0..02080ab8; every caller supplies a "E20040902NN" code (`data_021463b4`, ...) and a " : ..." message (`data_021463c0`, ...). |
| `func_02080b14` | Acquires the 24-slot record pool: when the refcount `data_021735e4` is zero it clears the 0x6c0-byte pool at `data_021735e8` with `__builtin__clear`, then increments the refcount. Evidence: the compare/branch at 02080b18..02080b24 and the clear loop of 54 iterations (`mov ip,#0x36`) of two four-word `stmia` at 02080b40..02080b48; 54 * 8 words = 0x6c0 = 24 * 0x48. |
| `func_02080b84` | Releases the record pool: decrements `data_021735e4`, and when the last reference goes away clears the same 0x6c0 bytes at `data_021735e8` with `__builtin__clear`. Evidence: `subs`/`str` followed by `popne` at 02080b84..02080b9c, then the identical 54-iteration four-word clear loop at 02080bb4..02080bbc. |
| `func_02080cc0` | Validates a record and resets it: a null record reports E2004090201, a zero +4 handle reports E2004090202, otherwise `func_020119c0` clears the 0x48-byte record (memset) and the +4 handle is zeroed again. Evidence: null/`ldr r1,[r4,#4]` tests at 02080cc0..02080cf4, `mov r2,#0x48` at 02080cf8, and `str r0,[r4,#4]` at 02080d04. The two strings are `data_021463b4`/`data_021463c0` and `data_021463dc`/`data_021463e8`. |
| `func_02080d44` | Returns the +8 value word when the record is non-null and its +4 handle is nonzero; a null record reports E2004090203 and a zero handle reports E2004090204, both returning zero. Evidence: `cmp r0,#0` at 02080d44, `ldrne r0,[r0,#8]` at 02080d50, and the two diagnostic string pairs `data_02146408`/`data_02146414` and `data_02146430`/`data_0214643c`. |
| `func_02080dc4` | Installs a callback at +0x38 and its context at +0x3c on a valid record; a null record reports E2004090205 and a zero +4 handle reports E2004090206. Evidence: `strne r1,[r0,#56]` and `strne r2,[r0,#60]` at 02080dc4..02080dc8, and the string pairs `data_0214645c`/`data_02146468` and `data_02146484`/`data_02146490`. |
| `func_02080f58` | Preserves `(record, mode, length, range)` across `func_02081fec`, forwards all four arguments to `func_02080f8c`, then calls `func_02081ff8`. Evidence: r7/r6/r5/r4 spills at 02080f5c..02080f68 and reloads at 02080f74..02080f80. `func_02080f8c` writes its `{offset,length}` result through the fourth argument. |
| `func_02081484` | Preserves `(record, mode, length, out)` across `func_02081fec`, forwards all four arguments to `func_020814c0`, calls `func_02081ff8`, and returns the helper's result (1 when the requested length was satisfied, otherwise 0). Evidence: r7/r6/r5/r4 spills at 02081488..02081494, `mov r4,r0` after the middle call, and `mov r0,r4` before `pop` at 020814b0..020814b4. |

## M2-T608 functions

| Function | Contract and instruction evidence |
| --- | --- |
| `func_020809b8` | Decodes one block when the record is in state 2: state 1 is promoted to 2, other states return. The +0x14 selector picks `func_0207b784` (9 arguments) when it is 1, otherwise `func_0207c0dc` (11 arguments); both receive the +0x18/+0x1c/+0x20 triple, the +0x28 coefficient state and the +0x30/+0x32/+0x34/+0x36/+0x38 halfwords, and their result is stored at +0x10. An odd `func_0207c0dc` result calls `func_020809a4`, and the record ends in state 3. Evidence: state tests at 020809c4..020809e0, selector branch at 020809e4..020809ec, the two stack-argument blocks at 020809f0..02080a28 and 02080a34..02080a7c, the `% 2 == 1` test at 02080a80..02080a98 and the final state store at 02080a9c..02080aa0. |
| `func_02080c04` | Scans the 24 slots at `data_021735e8` for a zero +4 handle and returns null when all are busy. A free slot gets handle 1, the `data_02146378` tag at +0, the three constructor arguments at +0x1c/+0x20/+0x24, the anonymous literal `0x0212ec54` at +0x08, `func_02080aac` and the record itself at +0x38/+0x3c, zero at +0x40/+0x44, then `func_02080e30` reset and the record is returned. Evidence: the loop at 02080c10..02080c34, the literal pool at 02080c94..02080ca0 (`0x212ec54` has no symbol, so it stays a raw value), and the initialisation block at 02080c44..02080c8c. |
| `func_02080e30` | Resets a valid record: state +0x0c becomes 0, the +0x10 result is copied from +0x20, +0x14/+0x18 are cleared and the four words at +0x28/+0x2c/+0x30/+0x34 become zero. A null record reports E2004090207 and a zero +4 handle E2004090208. Evidence: the two diagnostics at 02080e34..02080e64 and the stores at 02080e68..02080e90. |
| `func_02080ed0` | Returns +0x0c for mode 1, +0x10 for mode 0, and for any other mode invokes the +0x38 callback with the +0x3c context and status -3 then returns 0. A null record reports E2004090209 with " : NULL pointer is passed." (`data_02146504`/`data_02146510`) and a zero +4 handle reports E2004090210 with " : Specified handle is invalid." (`data_0214652c`/`data_02146538`). Evidence: the mode compares at 02080f10..02080f24 and the `ldr r2,[r0,#56]`/`blx r2` block at 02080f28..02080f44. |
| `func_02080f8c` | Produces the next readable `{offset,length}` range for the ring buffer. Mode 0 uses +0x14/+0x10, mode 1 +0x18/+0x0c, clamping to `(+0x20 - position) + +0x24` and then to the caller length; the range starts at `+0x1c + position`, the position advances modulo +0x20, and the matching counter pair (+0x10/+0x28 or +0x0c/+0x30) is adjusted. Other modes clear the range and report status -3. A null record reports E2004090211 with " : NULL pointer is passed." (`data_02146558`/`data_02146564`), a zero handle reports E2004090212 with " : Specified handle is invalid." (`data_02146580`/`data_0214658c`), and a zero +0x20 capacity reports E2004090219 with " : Illegal buffer size." (`data_021465ac`/`data_021465b8`). Evidence: 02080fe4..0208105c (mode 0), 02081064..020810dc (mode 1) and 020810e4..02081108 (other). |
| `func_02081130` | Submits a source range to the ring buffer. Mode 1 first calls the +0x40 range callback, then `func_020119a0` (memcpy) copies the pre-wrap part and the wrapped tail back to the buffer start and advances +0x0c/+0x34. Mode 0 advances only +0x10/+0x2c. Other modes clear the range and report status -3. A null record reports E2004090213 with " : NULL pointer is passed." (`data_021465d0`/`data_021465dc`) and a zero handle reports E2004090214 with " : Specified handle is invalid." (`data_021465f8`/`data_02146604`); non-positive lengths and null source addresses are ignored. Evidence: validation at 0208113c..02081180, the two memcpy blocks at 0208118c..0208120c and the counter updates at 02081210..02081298. |
| `func_020812dc` | Validates a decoded range against the ring buffer. Mode 0 compares `(+0x14 + +0x20 - length) % +0x20` with `(+range.offset - +0x1c) % +0x20`; on a match it stores the first remainder at +0x14 and advances +0x10, otherwise the +0x38 callback reports status -3. Mode 1 does the same with +0x18/+0x0c. Both then subtract the length from +0x28 or +0x30. Other modes clear the range and report status -3. A null record reports E2004090215 with " : NULL pointer is passed." (`data_02146624`/`data_02146630`), a zero handle reports E2004090216 with " : Specified handle is invalid." (`data_0214664c`/`data_02146658`), and a zero +0x20 capacity reports E2004090220 with " : Illegal buffer size." (`data_02146678`/`data_02146684`). Evidence: the two `%` paths at 02081334..02081430 and the shared tail at 02081444..02081468. |
| `func_020814c0` | Returns the byte count currently available and stores it through the fourth argument. Mode 0 derives it from +0x10, mode 1 from +0x0c, clamped by `(+0x20 - +0x14/+0x18) + +0x24` and by the requested length. Other modes report status -3 and use 0. The return value is 1 only when the count equals the requested length. A null record reports E2004090217 with " : NULL pointer is passed." (`data_0214669c`/`data_021466a8`) and a zero handle reports E2004090218 with " : Specified handle is invalid." (`data_021466c4`/`data_021466d0`). Evidence: 02081508..0208156c, the shared store/compare at 0208158c..0208159c and the string pairs `data_0214669c`/`data_021466c4`. |

Several record fields are deliberately aliased because the record is reused for
different phases. The +0x38 word is the callback pointer for `func_02080ed0`,
`func_02080f8c`, `func_02081130`, `func_020812dc` and `func_020814c0` (paired
with the +0x3c context), while the decoder path in `func_020809b8` reads the
signed halfword at +0x38 as its last coefficient. Likewise +0x18/+0x1c/+0x20
are the decoder's (input pointer, count, output pointer) in `func_020809b8` and
the (position, buffer base, capacity) triple in the ring-buffer helpers
`func_02080f8c`, `func_02081130`, `func_020812dc` and `func_020814c0`. The C
file keeps the callback pair as a named field and reaches the overlapping
halfword through `FIELD(s16, record, 0x38)`; this preserves the delinked
overlaps without inventing a name for a single meaning.

## Source search

The neighbouring CRI units record prior searches of public CRI ADX/ADX2 SDK
documentation, vgmstream's ADX parser and community decompilation projects;
none contained these record accessors or call-sequence wrappers. This unit adds
no strings of its own, and the only identifiers visible in the binary are the
neutral `func_`/`data_` symbols, so no original API names could be recovered.
The implementation therefore follows the delinked instructions and keeps the
neutral names.

## Validation and remaining scope

The card requires no new tests. Objdiff checks all thirty-two C functions
against the original instructions and reports 100% for each. The unit remains
linked from the delink until a human marks it complete in
`config/arm9/delinks.txt`; the full build, anticheat gate, Python test suite and
checksum gate pass.

Hard list: none; all functions assigned by M2-T605, M2-T606, M2-T607 and
M2-T608 are implemented and matching.
