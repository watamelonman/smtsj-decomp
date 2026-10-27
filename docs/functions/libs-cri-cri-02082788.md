# CRI unit 02082788 — M2-T541

The public-source search for Nintendo DS CRI/ADX middleware did not identify
matching source, so these eight functions are reconstructed from the original
ARM code. The configured `func_` symbols are retained because the middleware
API names are not established. The callback dispatcher establishes a
three-word callback contract (stored context, forwarded value, forwarded
flags); the registry and name-buffer storage is borrowed.

| Function | Instruction evidence and contract |
| --- | --- |
| `func_020827d8` | Loads `data_0217434c` (literal at 020827f8), tests its `+4` callback and, when non-null, calls it with the stored `+8` context plus the two forwarded arguments (020827d8..020827f4). |
| `func_020827fc` | Moves its word argument to the second callback slot and tail-calls `func_020827d8` with the state word at `data_02174354` and a zero flag (020827fc..0208280c; literals 02082810/02082814). |
| `func_02082a78` | Returns the address of the provider name buffer `data_021746d4` without copying it (literal at 02082a80). |
| `func_02082c84` | Clears the two leading words of a caller-owned record, storing `+4` before `+0` (02082c88..02082c8c). |
| `func_02082f08` | Iterates all 32 sixteen-byte registry slots at `data_02174358` (literal at 02082f3c); for each non-null object it loads the object's first word and calls it when non-null (02082f14..02082f34). |
| `func_020830a8` | Installs the callback and its context into `data_0217434c+4/+8` when the callback is non-null, otherwise clears both words (020830a8..020830c8; literal 020830cc). |
| `func_020830d0` | Looks the named object up with `func_0208291c`, then invokes the object's `+0x60` hook with 0, 100, 0, 0; returns zero when the object or hook is missing, otherwise the hook result (020830d0..02083104). |
| `func_020831b8` | Moves the second word to the first and tail-calls the provider report routine `func_0207c1e0` (020831b8..020831c4); the first and third words are ignored. |

The callback pair at `data_0217434c` is modelled with a three-argument
callback because the dispatcher leaves the incoming second and third words in
registers while loading the stored context into `r0`. The dispatcher's first
argument is unused by this build but is retained for the caller at 020827fc.
`data_02174354` is declared separately so the literal relocation names the
same symbol as the original.

## Validation

No new tests are required by the card. All eight C functions match at 100% in
objdiff. The anticheat, unittest and checksum gates pass. The unit remains
linked from the delink pending human completion, and only the eight functions
assigned by M2-T541 are defined; the remaining functions in the TU stay in the
delinked object until their own cards land.

## Hard functions

None; all functions assigned by M2-T541 are implemented.
