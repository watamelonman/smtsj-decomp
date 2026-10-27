# CRI unit 0208093c — M2-T605

All eight requested functions match the delinked ARM originals at 100% with
the configured mwccarm 2.0/sp1p5 compiler. The existing `func_` symbols are
retained: the unit exposes no strings and the callers only use the functions as
opaque record accessors and sequence wrappers, so no supported middleware API
names were established.

The object operated on by `func_02080988`, `func_0208099c` and
`func_02080ca4` is 0x48 bytes: `func_02080cc0` clears 0x48 bytes at 02080cf8.
Only the state word at +0x0c and the result word at +0x10 are named in this
unit; the remaining bytes stay opaque. Records are caller-owned and merely
borrowed by these helpers.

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

## Source search

The neighbouring CRI units record prior searches of public CRI ADX/ADX2 SDK
documentation, vgmstream's ADX parser and community decompilation projects;
none contained these record accessors or call-sequence wrappers. This unit adds
no strings of its own, and the only identifiers visible in the binary are the
neutral `func_`/`data_` symbols, so no original API names could be recovered.
The implementation therefore follows the delinked instructions and keeps the
neutral names.

## Validation and remaining scope

The card requires no new tests. Objdiff checks all eight C functions against the
original instructions and reports 100% for each. The unit remains linked from
the delink until a human marks it complete in `config/arm9/delinks.txt`; the
full build, anticheat gate, Python test suite and checksum gate pass.

Hard list: none; all functions assigned by M2-T605 are implemented and matching.
