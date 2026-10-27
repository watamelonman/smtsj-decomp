# CRI unit 02082788 — M2-T541 and M2-T542

The public-source search for Nintendo DS CRI/ADX middleware did not identify
matching source, so these functions are reconstructed from the original ARM
code. The configured `func_` symbols are retained because the middleware API
names are not established. The callback dispatcher establishes a three-word
callback contract (stored context, forwarded value, forwarded flags); the
registry, name buffer and handle storage are borrowed.

M2-T541 covers the dispatch, registry, name-buffer, record-clear and reporting
helpers; M2-T542 adds the acquire, name-lookup, case-conversion,
name-membership, slot search, name-copy, release and command helpers below.

| Function | Instruction evidence and contract |
| --- | --- |
| `func_02082788` | Calls the hook in `data_02173ff0` (literal at 020827d4) with the incoming state pointer, which is still in r0 at the `blx r1` in 020827a0, and returns its result. Without a hook it brackets the `*state = 1` store with func_020821e0/func_020821f0 and returns 1 when the old word was not 1, else 0 (020827b0..020827c8). |
| `func_020827d8` | Loads `data_0217434c` (literal at 020827f8), tests its `+4` callback and, when non-null, calls it with the stored `+8` context plus the two forwarded arguments (020827d8..020827f4). |
| `func_020827fc` | Moves its word argument to the second callback slot and tail-calls `func_020827d8` with the state word at `data_02174354` and a zero flag (020827fc..0208280c; literals 02082810/02082814). |
| `func_0208291c` | Looks up a registered object by name: the length is computed once with func_02015118 (strlen), each of the 32 slots at `data_02174358` is compared with func_020153e0 (strncmp) against the slot's `+4` name field, and the first match returns the slot's `+0` object pointer; otherwise null (02082924..02082968). |
| `func_02082970` | Uppercases the ASCII letters of a NUL-terminated string in place. The bound is strlen+1 (`adds` at 0208297c), bytes are loaded signed (`ldrsb` at 02082988), and only the 97..122 range is shifted by 32 (0208298c..0208299c). |
| `func_02082a2c` | Returns 1 when a name of the caller-supplied length already matches one of the 32 `data_02174358` slots (func_020153e0), else 0. Unlike func_0208291c no strlen call is made (02082a40..02082a70). |
| `func_02082a78` | Returns the address of the provider name buffer `data_021746d4` without copying it (literal at 02082a80). |
| `func_02082c48` | Scans the ten 8-byte entries at `data_02174558` (the next symbol, `data_021745a8`, is 80 bytes later) and returns the first entry whose `+4` word is zero, or null when all ten are occupied (02082c50..02082c78). |
| `func_02082c84` | Clears the two leading words of a caller-owned record, storing `+4` before `+0` (02082c88..02082c8c). |
| `func_02082d70` | Copies the 12-byte `data_021746d4` name buffer (next symbol `data_021746e0`) into `dest`: strlen+1 at 02082d7c..02082d80, a single terminator when the first signed byte is zero (02082d88..02082d94), otherwise a byte copy through func_020119a0 (02082da4). |
| `func_02082db0` | Releases a handle. A null handle forwards `data_02146e10` (bytes `cvFsClose #1:handle error`) to func_020827fc. Otherwise the object's `+0x14` hook is called with the `+4` handle argument and the handle is cleared by func_02082c84; a null hook forwards `data_02146e2c` (bytes `cvFsClose #2:...`) instead (02082db4..02082df4). |
| `func_02082f08` | Iterates all 32 sixteen-byte registry slots at `data_02174358` (literal at 02082f3c); for each non-null object it loads the object's first word and calls it when non-null (02082f14..02082f34). |
| `func_020830a8` | Installs the callback and its context into `data_0217434c+4/+8` when the callback is non-null, otherwise clears both words (020830a8..020830c8; literal 020830cc). |
| `func_020830d0` | Looks the named object up with `func_0208291c`, then invokes the object's `+0x60` hook with 0, 100, 0, 0; returns zero when the object or hook is missing, otherwise the hook result (020830d0..02083104). |
| `func_0208316c` | Commands a handle. A null handle forwards `data_02146fe4` (bytes `cvFsIsAvailableR...`) and returns 0. A missing `+0x60` hook returns 1; otherwise the hook is called with the `+4` argument, the literal 400 from `mov r1, #400` at 020831a8, and two zero words, and its result returned (02083170..020831b0). |
| `func_020831b8` | Moves the second word to the first and tail-calls the provider report routine `func_0207c1e0` (020831b8..020831c4); the first and third words are ignored. |

The callback pair at `data_0217434c` is modelled with a three-argument
callback because the dispatcher leaves the incoming second and third words in
registers while loading the stored context into `r0`. The dispatcher's first
argument is unused by this build but is retained for the caller at 020827fc.
`data_02174354` is declared separately so the literal relocation names the
same symbol as the original. The object at `*handle` is given one layout with
the `+0x14` release hook and `+0x60` command hook read by this unit; the
message strings forwarded by the release/command paths are the only textual
evidence for those operations.

## Validation

No new tests are required by the card. All sixteen C functions match at 100%
in objdiff. The anticheat, unittest, match and checksum gates pass. The unit
remains linked from the delink pending human completion, and only the sixteen
functions assigned by M2-T541/M2-T542 are defined; the remaining functions in
the TU stay in the delinked object until their own cards land.

## Hard functions

None; all functions assigned by M2-T541 and M2-T542 are implemented.
