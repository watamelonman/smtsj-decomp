# CRI unit 0207ca2c

This partial translation unit reconstructs sixteen small CRI work-area accessor,
setter, forwarding and player-update entry points in the CRI translation unit
that spans 0x0207ca2c..0x0207d7e0. The repository and the known public CRI/ADX
Nintendo DS middleware reconstructions were searched first; no matching public
source was found, so the functions are written from their delinked ARM
instruction evidence. The unit stays linked from the delink until a human marks
it `complete` in `config/arm9/delinks.txt`; the remaining functions of the unit
belong to follow-up cards.

The private work-area view in `libs/CRI/cri_0207ca2c.c` exposes only offsets
established by these instructions: the words at
+0x2c/+0x30/+0x34/+0x38/+0x3c/+0x40/+0x44, the callback/context pair at
+0x48/+0x4c and the state halfword at +0x98. The same offsets match the
neighbouring unit `libs/CRI/cri_02079ea0.c`, where +0x2c/+0x30/+0x34 and
+0x3c/+0x40/+0x44 are the provider query words and position/setup words; the
+0x98 halfword there is the signed state read by `func_0207a6ec`. The provider
view adds only the +4 borrowed work pointer, the player position words at
+0x2c/+0x30/+0x34 and the +0xa4 raw-value word. No string or caller evidence
names the individual entry points, so the linker-visible names stay neutral.

The seven accessors (`func_0207d730`..`func_0207d778`) take the work area
itself: every caller loads the borrowed work pointer from the +4 slot of a
player handle first (for example `func_0207f9e8`: `ldr r7,[r8,#4]`, then
`mov r0,r7; bl 0207d770`). The six tail thunks
(`func_0207d780`..`func_0207d7d0`) and `func_0207d748` take the player/provider
object instead and read the borrowed work pointer from its +4 slot
(`ldr r0,[r0,#4]; bx ip`). The update helpers
`func_0207d33c`/`func_0207d3a0` also take the player/provider object, because
they touch both its +4 work pointer and its own position words.

## Evidence and interpretation

| Function | Original evidence and behavior | Match |
| --- | --- | --- |
| `func_0207d730` | `ldr r0,[r0,#48]`: returns the borrowed word at +0x30. Caller `func_0207f488` adds it to a base position. | 100% |
| `func_0207d738` | `ldr r0,[r0,#44]`: returns the borrowed word at +0x2c. Caller `func_0207ff28` uses it in position stride setup. | 100% |
| `func_0207d740` | `str r1,[r0,#52]`: stores the caller's word at +0x34. Callers `func_0207f9e8`/`func_0207fbd0` pass the result of `func_0207d7f0`. | 100% |
| `func_0207d75c` | `str r1,[r0,#72]; str r2,[r0,#76]`: installs the borrowed callback/context pair at +0x48/+0x4c. Caller `func_0207f9e8` passes `func_0207fa6c` and its owning object. | 100% |
| `func_0207d768` | `str r1,[r0,#60]`: stores the caller's word at +0x3c, the current-position word read by `func_0207a6e4`. | 100% |
| `func_0207d770` | `str r1,[r0,#64]`: stores the caller's word at +0x40, the stream position read by `func_0207a120`. | 100% |
| `func_0207d778` | `str r1,[r0,#68]`: stores the caller's word at +0x44, the fourth setup word written by `func_0207a1ac`. | 100% |
| `func_0207d780` | `ldr r0,[r0,#4]; bx ip` to `func_0207a6ec`: returns the signed halfword at work+0x98. | 100% |
| `func_0207d790` | `ldr r0,[r0,#4]; bx ip` to `func_0207a6f4`: returns the word at work+0x14. | 100% |
| `func_0207d7a0` | `ldr r0,[r0,#4]; bx ip` to `func_0207a6fc`: returns the signed byte at work+0x0e (or -1 with an error report for a null work pointer). | 100% |
| `func_0207d7b0` | `ldr r0,[r0,#4]; bx ip` to `func_0207a728`: that entry returns the constant 16 and reads no field, but the thunk still loads and passes the work pointer, so the extern declaration uses a `void *` parameter solely to preserve the register contract. | 100% |
| `func_0207d7c0` | `ldr r0,[r0,#4]; bx ip` to `func_0207a730`: returns the word at work+0x10. | 100% |
| `func_0207d7d0` | `ldr r0,[r0,#4]; bx ip` to `func_0207a738`: returns the word at work+0x18. | 100% |
| `func_0207d748` | `str r1,[r0,#164]; ldr r0,[r0,#4]; bx ip`: mirrors the value into the player's +0xa4 word and forwards it with the work pointer to `func_0207a8d0`, which stores the 0/1 flag at work+0xac. Caller `func_0207f60c` passes the provider from its own +4 slot. | 100% |
| `func_0207d33c` | Reads work+0x18 and the codec result words work+0x94/work+0x90 through `func_0207a738`/`func_0207a9b4`/`func_0207a9bc`, clamps the +0x90 step to work+0x18 minus the player's +0x34 word (`cmp; movge`), then adds the step to player +0x2c and +0x34 and the +0x94 word to player +0x30. | 100% |
| `func_0207d3a0` | Runs one player update: work state 0 runs `func_0207cd80`; `func_0207ad3c` always runs; state 3 runs `func_0207d190`; then, only when the signed work halfword at +0x98 is 10/20/11/12/15 (one `cmpne` chain), it commits `func_0207d33c`. | 100% |

Every accessor only reads or writes caller-owned storage; no function
allocates memory or retains a pointer. All sixteen implementations were
compared against the delinked object instructions and are identical.

## Validation

The build and objdiff match gate passed: all sixteen reconstructed functions
report 100%. The checksum gate reports all artifacts byte-identical to the
original, anticheat passed, and the existing unit tests passed. No new
behavioral tests are required by this card: exact instruction matching verifies
each implementation.

## Hard list

None.
