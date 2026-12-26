# CRI unit 0207ca2c

This translation unit reconstructs twenty-four CRI work-area accessor, setter,
forwarding, stream/header and player-update entry points in the CRI unit that
spans 0x0207ca2c..0x0207d7e0. The repository and the known public CRI/ADX
Nintendo DS middleware reconstructions were searched first; no matching public
source was found, so the functions are written from their delinked ARM
instruction evidence. The unit stays linked from the delink until a human marks
it `complete` in `config/arm9/delinks.txt`.

The private work-area view in `libs/CRI/cri_0207ca2c.c` exposes only offsets
established by these instructions: the words at
+0x2c/+0x30/+0x34/+0x38/+0x3c/+0x40/+0x44, the callback/context pair at
+0x48/+0x4c, the state halfword at +0x98 and the flag halfword at +0x9a. The same offsets match the
neighbouring unit `libs/CRI/cri_02079ea0.c`, where +0x2c/+0x30/+0x34 and
+0x3c/+0x40/+0x44 are the provider query words and position/setup words; the
+0x98 halfword there is the signed state read by `func_0207a6ec`. The player
view adds the borrowed +4 work pointer, the stream and channel pointers, the
input/channel byte ranges, the player position words at +0x2c..+0x44, the
callback/context pairs at +0x48/+0x50/+0x58, the 64-byte header buffer at
+0x60 and the counters at +0xa0..+0xb0. No string or caller evidence names the
individual entry points, so the linker-visible names stay neutral.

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
| `func_0207ca2c` | Reads a 0xc800-byte stream block through vtable slot +0x18 (mode 1) and splits off leading zero padding with `func_020820d8` before submitting it (mode 0). Blocks shorter than 16 are released; otherwise `func_0207a690(work, ptr, size)` parses the header (status 0 or larger than the block releases; a negative status is cleared with `func_0207a5ec` when work flag +0x9a is set, otherwise releases, reports through `func_0207c23c` when `func_0207a0cc()` is 0 and sets player +1 byte to 4). A valid status is stored in player +0xa0, optional +0x50 callback receives work state/count/format/length queries, state 4 marks byte +3, state 2 copies up to 64 header bytes to player +0x60, then stream states 10/11/12/15/20 release the block while other states split at status, submit the head and release the tail; player byte +1 becomes 2. | 100% |
| `func_0207ccb0` | Reads up to `func_0207a6fc(work)` channel blocks at mode 0 with size 0x4000, then fills the three caller pointers: `first` is `(channel_block[0].ptr - func_020815b0(channel0)) / 2`, `second` is `channel_block[0].size / 2` clamped to player +0x38, and `third` is player +0x3c minus +0x40 when +0x3c is non-negative, else 0x1fffffff. Ends by calling `func_0207a6e4(work)`. | 100% |
| `func_0207cd80` | Runs the stream header/status machine: calls the +0x48 completion callback when +0x3c >= 0 and +0x40 >= +0x3c; when player +3 is 1, polls stream vtable slot +0x3c (mode 1) and sets byte +1 to 3 on zero. Reads a block through vtable +0x18; in work state 0 with at least four bytes, byte-swaps the first halfword looking for 0x8001, sets byte +1 to 3, calls `func_0207b70c`, splits at the decoded header length, and (when player +0xa4 is nonzero) loops reading and skipping all-zero padding blocks. Then compares player +0x34 against `func_0207d7d0(self)` to decide completion (including the state-10 0x240-byte threshold), checks `func_0207d7c0` against half the first channel's status, trims the block to the remaining stream length in state 1 unless `func_0207d8fc(self)` is 1, and finally releases state 10 or calls `func_0207a8ec`/`func_0207a958`. | 100% |
| `func_0207d190` | Reads stream total, decoder result and step via `func_0207a738`/`func_0207a9b4`/`func_0207a9bc`; unless work state is 1 and `func_0207d8fc` is 1, clamps step to total minus player +0x34. Splits the input block at the decoder result, submits the head and releases the tail, then for each channel splits its block at `step * 2`, invokes optional callback +0x58 on the head, submits the head and releases the tail. Adds step to +0x2c/+0x34/+0x40 and the decoder result to +0x30/+0x44 before `func_0207a988(work)`. | 100% |
| `func_0207d40c` | One player frame: if +0xa8 is positive, runs `func_0207d478` inside the `func_0207ae14`/`func_0207ae20` critical section; dispatches byte +1 state 2 to `func_0207d3a0(self)` and state 1 to `func_0207ca2c(self)`; then if +0xac is positive runs `func_0207d5a8` inside the same critical section. | 100% |
| `func_0207d478` | Calls each channel's vtable +0x18 (mode 0, size 0x7fffffff) and immediately releases it (mode 0) while clamping `limit` (initially player +0xa8 * 2) to each block's size. The rounded accepted span (`limit / 2 * 2`) is then read back, zeroed with `func_020119c0` and submitted (mode 1) on every channel, and +0xa8 is reduced by `limit / 2`. | 100% |
| `func_0207d5a8` | Same drain shape as `func_0207d478` but uses mode 1 reads and mode 0 submits, clamping against player +0xac * 2 and reducing +0xac by half the accepted span. | 100% |
| `func_0207d6c4` | Module frame driver at `data_02172d98`: calls the +8 begin hook with the +4 context, loops the four `data_02172dac` player records (stride 0xb4) and runs `func_0207d40c` on each when byte +0 is 1, then calls the +0 end hook with the +0x10 context. | 100% |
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

Every function only reads or writes caller-owned storage; none allocates
memory or retains a pointer. All twenty-four implementations were compared
against the delinked object instructions and are identical.

## Validation

The build and objdiff match gate passed: all twenty-four reconstructed functions
report 100%. The checksum gate reports all artifacts byte-identical to the
original, anticheat passed, and the existing unit tests passed. No new
behavioral tests are required by this card: exact instruction matching verifies
each implementation.

## Hard list

None.
