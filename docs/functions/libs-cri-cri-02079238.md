# CRI unit 02079238

This unit reconstructs eight CRI/ADX entry points from the delinked ARM code.
A search of this repository and of the known Nintendo DS CRI/ADX public
reconstructions (the pret/pokeplatinum and zeldaret trees) did not locate
matching source, so every function is written from its instruction and
relocation evidence. The surrounding CRI units identify the provider:
`libs/CRI/cri_0208d8e8.c` passes work areas to `func_02079360`/`func_02079374`,
and `libs/NitroSDK/sdk_0208dc78.c` calls `func_020795b8` as the sound-system
register update after `func_0208dad8`. The translation unit stays linked from
`config/arm9/delinks.txt` until a human marks it `complete`.

| Function | Instruction evidence and contract | Match |
| --- | --- | --- |
| `func_02079dd4` | Empty body (`bx lr`, `02079dd4`). `func_02079388` installs this address as the default work-area callback when the caller passes zero in the fourth argument, so the no-op is a contract default, not a stub. | 100% |
| `func_02079350` | Returns 6 (`mov r0,#6; bx lr`, `02079350`). `func_02079300` calls it and compares its own argument against the result before the size arithmetic; no caller establishes a name more specific than this fixed codec size class. | 100% |
| `func_02079358` | Returns 16 (`mov r0,#16; bx lr`, `02079358`). This is the second fixed size class of the same codec; the symbol name stays neutral because no caller establishes a specific meaning. | 100% |
| `func_02079360` | Passes its four arguments unchanged to `func_02079388` and adds zero as the fifth (mode) word: `mov ip,#0; str ip,[sp]; bl func_02079388` (`02079360`). The fourth outgoing word is the callback slot `func_02079388` stores at `data_02172324 + 0x1fc`; `func_0208dad8` passes 0 there, which is why the wrapper keeps the parameter. See DEC-037. | 100% |
| `func_02079374` | Interleaved-mode twin of `func_02079360`: identical four-argument forwarding, but the fifth word handed to `func_02079388` is one (`mov ip,#1; str ip,[sp]`, `02079374`). `func_0208dad8` selects between the two by its mode flag. | 100% |
| `func_020795b8` | CRI sound-system register update gated by the registration byte at `data_02172320`: `ldrb r0,[r0]; cmp r0,#0; popeq` returns when the byte is zero, otherwise `bl func_020832ac` runs the update (`020795b8..020795d8`). The same byte is set to 1 on first registration (and incremented when already nonzero) by `func_02079388`, and decremented by `func_02079530`. | 100% |
| `func_02079db8` | Forwards its second incoming word to the callback installed at `data_02172324 + 0x1fc`: `mov r0,r1; ldr r2,=data_02172324; ldr r1,[r2,#508]; blx r1` (`02079db8..02079dd4`). The first incoming word is overwritten before the call and is therefore ignored. `func_02079388` writes that callback slot. | 100% |
| `func_02079d90` | When bit 4 of the word at object `+0x28` is set, passes the embedded resource at object `+0x1c` to `func_0200bdb0` for reinitialisation; a clear bit returns immediately. Evidence: `ldr r1,[r0,#40]; tst r1,#16; movne/moveq; cmp; popeq; add r0,r0,#28; bl func_0200bdb0` (`02079d90..02079db8`). The callers at `020799a8` and `02079ad4` pass a channel object. | 100% |

`data_02172320` is treated as a byte because the original uses `ldrb` for both
the test in `func_020795b8` and the flag updates in the neighbouring functions.
`data_02172324` is a context block; only the callback slot at `+0x1fc` is
typed here, because the original observes hundreds of other bytes that other
translation units own. The resource at object `+0x1c` is typed only through
`+0x10`, the range written by `func_0200bdb0`; the word at object `+0x28` is
that record's `+0x0c` flag word.

## Match note

`func_02079d90` must keep the bit test in a `u32` local. Writing the condition
directly inside the `if` lets mwccarm 2.0/sp1p5 fold it into `tst`/`popeq`,
dropping the original's `movne/moveq/cmp` 0/1 materialisation and shrinking the
function from 40 to 28 bytes. A signed 32-bit or `u8` local also fails (the
former folds, the latter adds `and #0xff`). The `u32` local reproduces all 40
bytes.

## Validation

The build and objdiff match gate report all twenty-four C functions in
`libs/CRI/cri_02079238.c` at 100%. The checksum gate reports all artifacts
byte-identical to the original, and anticheat passes. This card requires no new
behavioural tests: exact instruction matching verifies each implementation.

## Hard list

None. All twenty-four implemented functions in the delinked range match at 100%.

## M2-T596 additions

Public-source search found CRI's modern C# library and file-format tools, but
no matching Nintendo DS middleware implementation. These eight additions use
original ARM instructions and relocations; existing linker names remain neutral.
No behavioral tests are required by this card; objdiff checks exact code generation.

| Function | Instruction evidence and contract | Match |
| --- | --- | --- |
| `func_02079238` | Looks up a channel through `ImageObj_Unk_0778e8`; null returns. Writes 1/-1 at +0x48/+0x54 and forwards mode to `func_020792bc`. | 100% |
| `func_020792bc` | Four-entry jump table maps indices 0,1,2,3 to 2,4,8,6; default passes through to `func_02077f8c`. | 100% |
| `func_020795d8` | Tests registration with `ldrb`, context +0 with `ldrsb`; calls `func_02083898(0)` when both are nonzero. | 100% |
| `func_0207960c` | Same two-byte guard, followed by `func_0208325c()`. | 100% |
| `func_0207963c` | Five stack words contain argument 0, zero, argument 1, argument 2, one; passes their address to `func_02079670`. | 100% |
| `func_02079dd8` | Formats two borrowed strings through `func_02013c3c` using format `data_02145cbc` (`%s:%s`) and buffer `data_021724e0`, then invokes context +0x1fc with the buffer. | 100% |
| `func_02079e10` | Registration guard; reads `func_0208d94c`, clears via `func_0208d938`, and delivers a nonzero result through context +0x1ac. | 100% |
| `func_02079e54` | Registration guard; nonnull context +0x1a4 passes to dispatch `data_021724cc` +4, then clears the slot. | 100% |

The private context prefix now includes its signed byte at +0, owned work
slot +0x1a4 and callback +0x1ac. The channel prefix exposes only +0x48 and
+0x54. Provider ownership is unchanged; the request record is stack-owned.
The dispatch address is materialized before the null work test in
`func_02079e54`, preserving the original load ordering and separate guards.

## M2-T597 additions

A public-source search found [3s-decomp's CRI reconstruction](https://github.com/crowded-street/3s-decomp/blob/main/cri-progress.md),
but did not establish matching Nintendo DS source for this unit. These additions
therefore follow the original ARM instructions and relocations. Existing neutral
linker names are retained. The card explicitly requires no behavioral tests;
objdiff checks exact instruction matching instead.

| Function | Instruction evidence and contract | Match |
| --- | --- | --- |
| `func_02079300` | Calls class getter (6), returns 26 for that class; otherwise computes `((37 * value / 6 + 50) * 31 / 100) & 255`, replacing zero with one. Signed division follows the original provider and signed multiply-high. | 100% |
| `func_02079268` | Jump table maps modes 0..3 to 1,3,7,5; default passes through. Writes 0 at channel +0x48 and 1 at +0x40 before calling `func_02077f8c`. | 100% |
| `func_02079d38` | Nonnull object resolves its +4 pointer. Null scans four 104-byte context records for an empty +4 slot, returning the corresponding address based at `data_02172328`, or null when full. | 100% |
| `func_02079af0` | Registration/object guards report table +8 with error +4/+20; resolves object +4 and forwards its first word to `func_0208abd0`. | 100% |
| `func_02079b4c` | Same guards with table +24; forwards the slot's first word and caller's signed word to `func_0208abf8`. | 100% |
| `func_02079530` | Zero registration returns; final registration releases providers and, if signed context byte is nonzero, calls +0x1ac with +0x1b8/+0x1b4/+0x1b0. Decrements registration byte afterward. | 100% |
| `func_02079a68` | Guards registration, object and value using table +40. Resolves slot, reinitializes its resource via `func_02079d90`, then forwards its first word and value to `func_0208aba0`. | 100% |
| `func_020799d4` | Guards use table +44; forwards slot's first word to `func_0208ac28` and maps states 0..3 to themselves, all others to zero. Explicit comparisons preserve the original branch sequence. | 100% |

All layouts are private borrowed views. The context teardown words are buffers
passed to the existing callback, not independent callback slots. No module
boundary or ownership contract changes. The lookup's declaration order preserves
the original register allocation. All eight additions pass objdiff at 100%; the
build, nine tool tests, anticheat and byte-identical checksum gates pass. Hard
list: none for M2-T597.

## M2-T598 additions

A public-source search found ADX format decoders such as
[libadx](https://github.com/sega-dreamcast/libadx) and
[vgmstream](https://github.com/vgmstream/vgmstream/blob/master/src/meta/adx.c),
but no matching DS middleware implementation. These bodies use the delinked
ARM instructions, relocations and the existing provider contracts instead.
No behavioral tests are required by this card; exact objdiff matching is the
acceptance check. All five functions retain their neutral linker names.

| Function | Instruction evidence and contract | Match |
| --- | --- | --- |
| `func_02079c7c` | Registration/object guards use error table +0. Converts unsigned argument 2, then argument 1, with `(16.6f + value) / 16.7f`, truncates to signed integer and submits through 0208ac88/0208acb8. The slot is borrowed; the argument units are not established. | 100% |
| `func_0207990c` | Guards use table +36 and the null-slot string at 02145cac. Calls 0208ada0 for an active slot, destroys the handle through 0208ab28, clears it, invokes the optional buffer-release callback, reinitializes the embedded resource and decrements context byte +1. | 100% |
| `func_02079bb0` | Guards use table +28. Float values below 0.01 produce -960; values at least 1 produce zero. Intermediate values pass through the double provider 0201ba60, narrow to float, multiply by 20 then 10 and truncate before 0208ac58. The provider's mathematical identity is not inferred. | 100% |
| `func_02079388` | Repeated registration increments the global byte only. First registration clears 512 context bytes, installs the supplied/default callback, validates and copies the allocator pair, then configures mode 1 or three allocated 4096-byte buffers in mode 2. Registers 02079db8, submits the caller buffer/length and sets context +2 to 2 and registration to 1. | 100% |
| `func_02079670` | Validates registration, caller buffer or allocator pair, and unsigned request +8 in 1..2. Resolves a free slot, clears a 40-byte provider packet, derives its limit from `(signed context[2] + 1) * 8182`, allocates or borrows the buffer and creates a handle. Initializes provider parameters/channels, copies or clears both allocator callbacks, initializes the embedded resource, increments context +1 and returns slot +8. Failure reports the existing errors and returns null. | 100% |

The allocator pairs are copied as structures to preserve the original load/store
order. In registration, writing the zero-callback case first preserves the
original branch rather than a predicated default store. In request creation,
writing the nonnull allocator case first preserves the shared release-pointer
store: a null allocator clears both fields. The slot's +8 word is the start of
the returned link, whose +4 word is the slot self pointer at +12.

All views remain private to the TU. Context and slot storage stay provider-owned;
caller-supplied buffers remain borrowed, and allocator callbacks control allocated
buffer lifetime. No module boundary changes or new dependencies are introduced.

Validation: all 29 implemented functions in this TU match at 100%. Build,
anticheat, tool tests and original-image checksum checks pass.
Hard list for M2-T598: none.
