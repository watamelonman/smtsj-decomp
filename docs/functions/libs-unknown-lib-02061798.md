# libs/unknown/lib_02061798

`func_02062a88` (M2-T1073) and `func_02065078` (M2-T1110) are also matched.

Fifty-five functions of this TU are reconstructed from the original ARM
instructions and match at 100%: seven from M2-T1057, eight from M2-T1058,
eight from M2-T1059, the eight covered by M2-T1060, the eight covered by
M2-T1061, the eight covered by M2-T1062 and the eight covered by M2-T1063.
`func_02062264` is the exception: it is a four-byte copy of the preceding
function's unreachable epilogue and cannot be expressed as a standalone C
function (see Hard list).

All names remain neutral linker symbols: the surrounding records and the
public SDK sources found below do not establish an application-level API name.
Addresses below are call-site addresses from `config/arm9/relocs.txt` and are
labelled as such; they are not function start addresses.

## Source investigation

Searched the public NitroSystem reconstruction
([ntrtwl/NitroSystem](https://github.com/ntrtwl/NitroSystem)) for the font and
text-canvas code around `g2d_Font.c`, `g2d_TextCanvas.c` and
`g2d_CharCanvas.c`. No implementation with this 56-byte four-entry font
registry, its `+0x28` / `+0x30` / `+0x34` / `+0x48` / `+0x81` render-object
fields, or the `data_0216b5a0` / `data_0216b9a8` text globals was found. The
same source area covers the eight M2-T1060 helpers (singleton state
predicates, allocation wrappers and bit-word updates), the eight M2-T1061
helpers (state predicates, a glyph-advance multiply and singleton/state
setters), and the eight M2-T1062 helpers (a font-table index, a render-object
countdown, message/singleton state setters and release/state helpers); no
public implementation was identified for them either. The code is therefore
reconstructed from the instructions and keeps the neutral symbols.

The C declares only the fields observed in the instructions. Unrelated bytes
in the caller's objects stay in `pad_*` arrays; no SDK struct layout is
claimed. `func_02063a44` and `func_02063a60` return two different globals, so
the header uses two distinct opaque types, `Unk061798ResultA` and
`Unk061798ResultB`. The pointer at font-record `+0x28` is typed as an opaque
`Unk061798FontData *` because callers dereference it (call site `0x020601f4`).
`func_02063584` takes `s8` because `func_0206358c` forwards the signed byte at
`+0x81` and the original emits `ldrsb`. M2-T1059 added the object words at
`+0x4`, `+0x8`, `+0xc`, `+0x10`, the signed byte at `+0x68`, and the word at
`+0x1c` of `Unk061798ResultB`; the padding around them keeps every earlier
offset unchanged. M2-T1061 added the signed byte at `+0x35` and the words at
`+0x38` and `+0x44` of `Unk061798Object`, appended the `+0x58`/`+0x60`/`+0x64`
words to `Unk061798ResultB`, and typed its `+0` word as the render-object
pointer that `func_0206557c` forwards to `func_02062a3c`. M2-T1062 typed the
`+4` word of `Unk061798ResultB` as a second render-object pointer and added
its `+0x50` word, gave `Unk061798Font` the `+0x2c` table pointer and the signed
`+0x34` count, and added byte `+0x90` to `Unk061798Object`. M2-T1063 added the
`+0x14`, `+0x24`, `+0x2c` and `+0x3c` words of `Unk061798Object`, the `+0x28` and
`+0x4c` words of `Unk061798ResultB`, the four-entry `data_0216b4c0` font
registry, and the `data_0216b5a0`/`data_0216b5a8` text-buffer descriptor. The
descriptor is typed as an 8-byte pointer/length pair because `data_0216b5a8`
follows it in bss and the initialiser points the first word at that buffer.

## func_02061798 — 48 bytes

Initialises the four-entry font registry at `data_0216b4c0` by storing -1 in
the id word at `+0x20` of every 56-byte entry, marking all slots free for
`func_020618cc`. The target keeps an indexed `mla` loop (`mla r1, ip, r0, r2`
with 56 in r0) rather than a strength-reduced pointer walk, so
`opt_strength_reduction` and `opt_rotateloops` are scoped off around this
function. Its only direct caller is `0x0202cc0c`. Objdiff: 100%.

## func_0206190c — 16 bytes

Calls `func_020618cc(id)` and returns the pointer at `+0x28` of the selected
font record. Callers dereference the result (call sites `0x0205f810`,
`0x0205fd24`, `0x02060124`, `0x020601f0`; the last reads field `+0x10` of the
result). Objdiff: 100%.

## func_0206191c — 12 bytes

Tail wrapper for `func_020618cc`. Takes the font id passed by callers in r0
(call sites `0x02060210`, `0x020608a0`, `0x02062118`) and returns the selected
56-byte font record; its glyph table starts at +0 and callers read it with
`ldrh` at +0 and at `+2*index`. Objdiff: 100%.

## func_02061928 — 40 bytes

Calls `func_020618cc(id)` and returns a pointer to entry `index-1` of the
4-byte table at `+0x2c` of the selected font record. The signed count at
`+0x34` clamps an index at or above it to entry 0; the original emits
`sub r4, r4, #1; cmp r4, r1; movge r4, #0` and keeps the index in r4 across
the call, which the pre-declared local reproduces. The only caller
`0x02061b3c` reads bytes `+2`/`+3` of the returned entry. Objdiff: 100%.

## func_02061950 — 16 bytes

Calls `func_020618cc(id)` and returns a pointer to the first header byte at
`+0x24` of the selected record. The only direct callers are `func_02061960`
and `func_02061970` (relocations at `0x02061964` and `0x02061974`). Objdiff:
100%.

## func_02061960 — 16 bytes

Returns the first header byte (`+0x24`) of the font record selected by the id
in r0; it forwards through `func_02061950` before the `ldrb`. Call sites
include `0x02060c54` and `0x02060e50`. Objdiff: 100%.

## func_02061970 — 16 bytes

Returns the second header byte (`+0x25`) of the font record selected by the id
in r0; it forwards through `func_02061950` before the `ldrb` at offset 1.
Callers use the byte as part of a glyph advance (call site `0x02061b9c`).
Objdiff: 100%.

## func_020619f8 — 12 bytes

Tail wrapper for `func_02061970`, with the font id passed in r0 (call site
`0x02061b9c`). The declaration keeps a second, unused argument because
`func_02061ae4` sets r1 to the glyph index before calling it, matching the
original call sequence. Objdiff: 100%.

## func_02061e98 — 28 bytes

Sets or clears bits of `mask` in the object's `+0x4` word. The original
compares the third argument with 1 (`cmp r2, #1`), ORs on equality and
otherwise ANDs the loaded word with the complement of `mask`. Call sites
`0x020605c0`/`0x020605cc` pass 0 and 1 in r2; `0x0206699c`, `0x020d5594` and
`0x0211d5d0` are further callers. Objdiff: 100%.

## func_02061eb4 — 20 bytes

Tests whether any bit of the mask in r1 is set in the object's `+0x4` word and
returns 0/1; call sites `0x020605a8`, `0x020625a8` and `0x020632e4` branch on
the result. The original emits `tst; movne #1; moveq #0`. Objdiff: 100%.

## func_0206232c — 36 bytes

Reads the font id at `+0x28`, calls `func_02061960` for that record's first
header byte, adds the signed byte at `+0x35` (`ldrsb`), and multiplies the sum
by the 32-bit second argument. The original saves the multiplier in r4 across
the `func_02061960` call. Call sites `0x020603b8` and `0x02065240`. Objdiff:
100%.

## func_020629ac — 24 bytes

Wrapper around `func_02060a48`. Callers set all four argument registers before
calling it (call sites `0x02065f54`, `0x0206683c`, `0x02066940`, `0x0209938c`,
`0x0211d5c0`), and the original moves r3 into r2 before the call, so the
wrapper forwards its first, second and fourth arguments and drops the third.
It returns the allocated record, or 0 when `func_02060a48` returned 0; the
explicit null test reproduces the original `cmp; moveq r0, #0` rather than a
tail call. Objdiff: 100%.

## func_02062a00 — 44 bytes

Releases the object's `+0x14` slot through `Unk0d297c_FreeSlot`, but only when
the slot pointer is non-null and the state word at `+0xc` is 1 or 3. The
original loads `+0x14` first, then tests `+0xc` with `cmp #1; cmpne #3` and a
`popne`; the address it passes is `object + 0x14`. Call sites include
`0x02061f4c`, `0x020629f0`, `0x020633fc`, the two `func_02065b74` calls at
`0x02065b88`/`0x02065b90` and `0x020d1b44`. Objdiff: 100%.

## func_02062a2c — 16 bytes

Reads the font id at `+0x28` of a render object and tail-calls
`func_0206190c` with it, returning the selected record's `+0x28` pointer. Call
sites `0x02060614`, `0x02060a38` and `0x020620a8` dereference the result.
Objdiff: 100%.

## func_02062a3c — 32 bytes

Returns 0 when the object's `+0x10` word is 0 or 1, and 1 otherwise. The
original tests both values with `cmp #0; cmpne #1` and branches to separate
0/1 return blocks, so the C uses a switch with the two accepted values.
Call sites `0x02063c48`, `0x02063d10`, `0x020651bc` and `0x02065594` (the last
is `func_0206557c`). Objdiff: 100%.

## func_02062a5c — 24 bytes

Loads the object's `+0x10` word and returns 1 when it is 2 or 3, else 0. Call
site `0x02064224` returns early when the result is zero. Writing the test as
`value != 2 && value != 3` keeps the original `cmp #2; cmpne #3` pair with the
predicated `movne r0, #0; moveq r0, #1`; the positive `==` form swapped the
two moves. Objdiff: 100%.

## func_02062a74 — 20 bytes

Returns 1 when the object's `+0x10` word is zero, else 0 (`ldr; cmp #0;
moveq #1; movne #0`). Call site `0x02060b94` returns from its caller when the
result is non-zero; the other call sites are `0x02063c10` and `0x02064128`.
Objdiff: 100%.

## func_02063490 — 16 bytes

Clears the two halfwords at `+0x4e` and `+0x4c` of a render object, in that
store order. Call site `0x02063418` does this while resetting the object's
text state. Objdiff: 100%.

## func_0206357c — 8 bytes

Takes a render-object pointer and a 32-bit value; stores the value at +0x30.
Callers pass a glyph/record value before advancing text (call sites
`0x02060318`, `0x02060550`, `0x02060654`). Objdiff: 100%.

## func_02063584 — 8 bytes

Takes a render-object pointer and a signed byte; stores the byte at +0x34.
Callers use it for a mode 0/1/2 and for the active count (call sites
`0x02062634`, `0x02063640`, `0x020636e4`). Objdiff: 100%.

## func_0206358c — 16 bytes

Loads the signed byte at `+0x81` of a render object and tail-calls
`func_02063584` to store it at `+0x34` (call sites `0x0206255c`,
`0x0206258c`, `0x020636b8`). Objdiff: 100%.

## func_0206359c — 8 bytes

Takes a render-object pointer and a 32-bit value; stores the value at +0x48.
Call site `0x02063e88` uses it to clear the field on the object's first pointer
(also `0x02063ec4`). Objdiff: 100%.

## func_02063920 — 52 bytes

Clears the shared 1024-byte text buffer at `data_0216b5a8` with
`func_02008644(0, data_0216b5a8, 0x400)`, then resets the descriptor at
`data_0216b5a0` so its `+0` word points at that buffer and its `+4` length
word is zero. The two bss objects are adjacent and the literal reload after
the fill proves the pointer store. Call sites include `0x02067310`,
`0x0206737c`, `0x0206a2cc`, `0x02090d4c` and many other text resets.
Objdiff: 100%.

## func_02063a30 — 20 bytes

Tail wrapper for `func_02063954`: forwards the text pointer in r0 and the
constant append code `0x8001` in r1, returning the result object. Call site
`0x0206733c` keeps that pointer across a loop. The pool holds
`func_02063954` followed by `0x00008001`, matching the original literal order.
Objdiff: 100%.

## func_02063a44 — 12 bytes

Tail wrapper for `func_02063954`. Forwards the text pointer in r0 and the
character code in r1 and returns the result object (call sites `0x0211c464`,
`0x0211d8f8`, `0x0211d93c`). Objdiff: 100%.

## func_02063a50 — 16 bytes

Returns word `+4` of the bss object `data_0216b9a8`, the shared result
singleton. Callers test it for null before reading fields (call sites
`0x020654d0`, `0x02065530`, `0x02065548`). Objdiff: 100%.

## func_02063a60 — 12 bytes

No-argument tail wrapper for `func_02063a50`, which returns the singleton from
`data_0216b9a8` +4. Callers test the result for null and read fields through it
(call sites `0x020641c8`, `0x0206545c`). Objdiff: 100%.

## func_02063f54 — 48 bytes

Queries device 0 with mask 1 through `func_02053800`, returning the query
result. When the result is non-zero it stores 1 at the object's `+0x24` word
and 0 at `+0x2c`; when it is zero the object is untouched and the query's zero
result is returned. The target keeps the result in r0 across the stores (so
the constants use r1) and has no `mov r0` on either return path, which
establishes the status return type. Call sites are `0x02064150`,
`0x0206418c` and `0x02064198`. Objdiff: 100%.

## func_020641c4 — 44 bytes

Increments the `+0x28` word of the `func_02063a60` singleton and stores the
new value, wrapping it back to zero once it reaches 0xffff. The literal at
`0x020641ec` is `0x0000ffff`, and the original stores the incremented value
before the conditional `movge`/`strge` reset. Its only caller is
`0x02063b88`, immediately before `func_020641f0`. Objdiff: 100%.

## func_020641f0 — 40 bytes

Returns immediately when `func_0206557c` returns zero; otherwise loads the
signed byte at `+0x68` of the object with `ldrsb` and decrements it only when
it is positive (`subgt`/`strbgt`). Its only caller `0x02063b90` invokes it after
`func_020641c4`. Objdiff: 100%.

## func_020642a8 — 20 bytes

Loads the signed byte at `+0x68` of the object with `ldrsb` and returns 1 when
it is positive, else 0. Call site `0x02064294` selects between a reset and a
field update, and `0x020642e8` is the other caller. Objdiff: 100%.

## func_0206431c — 32 bytes

Returns 0 when the object's `+0x38` word is 1 or 3, and 1 otherwise. The
original tests both values with `cmp #1; cmpne #3` and branches to separate
0/1 return blocks (call site `0x02065518`); the switch keeps that shape.
Objdiff: 100%.

## func_0206433c — 32 bytes

Returns 0 when the object's `+0x44` word is 1 or 3, and 1 otherwise; same
compare and separate-return shape as `func_0206431c`, on the `+0x44` word.
Call sites `0x020653c8` and `0x02065504`. Objdiff: 100%.

## func_0206435c — 20 bytes

Stores 2 at `+0x8` and 5 at `+0xc` of the object, in that order. Call site
`0x02065488` does this before writing bytes at `+0x54`/`+0x55`; further call
sites are `0x02065c04`, `0x02065db0` and `0x02065dc8`. Objdiff: 100%.

## func_0206541c — 28 bytes

Loads the object's `+0x6c` word, returns when it is neither 0 nor 2, and
otherwise calls `func_02065374(object)`. The original keeps the word in r1
across `cmp #0; cmpne #2; popne`, so the early return is written with the
negated conjunction. The function address is loaded at `0x02065f20` for use as
a callback. Objdiff: 100%.

## func_02065438 — 28 bytes

Calls `func_02065374(object)` when the object's `+0x6c` word is 1 or 2, and
returns otherwise. The original keeps the word in r1 across `cmp #1; cmpne
#2; popne`, so the early return is written with the negated conjunction. The
function address is loaded at `0x02065f24` for use as a callback. Objdiff:
100%.

## func_0206552c — 24 bytes

Returns 1 when `func_02063a50` (the shared result singleton from
`data_0216b9a8` +4) is non-null, else 0. Call sites include `0x0203bda4` and
`0x020964b4`; the original emits `cmp; movne #1; moveq #0`. Objdiff: 100%.

## func_0206557c — 32 bytes

Returns 0 when the `func_02063a50` singleton is absent; otherwise loads the
render-object pointer at `+0` of the singleton (`ldr r0, [r0]`) and returns
`func_02062a3c`'s answer for it. The original emits `cmp; moveq r0, #0; popeq`
before the call. Call sites `0x0204b190`, `0x020641f8`, `0x020642d4`,
`0x020f7994`, `0x020f79c4`, `0x020fac78`, `0x020facc4`, `0x02113050` and
`0x02113080`. Objdiff: 100%.

## func_0206559c — 24 bytes

Returns the signed word at `+0x5c` of the `func_02063a50` singleton, or 0 when
the singleton is absent (`cmp; moveq r0, #0; ldrne r0, [r0, #92]`). Call site
`0x0204b1a4` compares the result with 1. Objdiff: 100%.

## func_02065604 — 16 bytes

Stores the value in r0 at `+0` of the bss object `data_0216b9a8`, the object
behind the shared singleton. Call sites `0x020f7b4c`/`0x020f7b58` pass 0/1;
`0x020fa838` and `0x021156f8` also call it. Objdiff: 100%.

## func_02065614 — 20 bytes

Stores the value in r0 at `+0x1c` of the singleton returned by
`func_02063a60`. It keeps the argument in r4 across the call, matching the
original `push {r4, lr}`; call sites `0x020dfe1c`/`0x020dfe28` pass 1/0.
Objdiff: 100%.

## func_02065628 — 20 bytes

Stores the argument at `+0x20` of the `func_02063a60` singleton. The original
keeps the argument in r4 across the call (`push {r4, lr}`), which the local
store reproduces; callers at `0x020dfdfc` and `0x0211c4ac` pass 1. Objdiff:
100%.

## func_0206567c — 32 bytes

Clears the `+0x60` and `+0x64` words of the `func_02063a60` singleton and then
calls `func_0206563c(0)`. The original materialises the zero once in r1, reuses
it for both stores and emits `mov r0, r1` before the call, which the shared
local reproduces. Call sites `0x020f3324` and `0x020f339c`. Objdiff: 100%.

## func_0206569c — 16 bytes

Tail wrapper for `func_020656ac`: passes the object in r0 through and sets the
second argument to `-1` (`mvn r1, #0`). Call sites include `0x0203c690`,
`0x020d20dc` and `0x020dfe5c`; the result is ignored. Objdiff: 100%.

## func_020658a0 — 20 bytes

Tail wrapper for `func_020658b4`: loads its address, sets r1 and r2 both to 1
(`mov r1, #1; mov r2, r1`) and branches. Call site `0x021107fc` passes the
object held in r4. Objdiff: 100%.

## func_020658b4 — 40 bytes

Forwards the object (`r0`) and mode (`r1`) to `func_02065864`, then returns
when mode is -1; otherwise forwards the third argument (`r2`) to
`func_020bac00`. The original loads -1 into r0 with `mvn r0, #0` for the
compare, keeping the mode in r5 across the first call. Call site
`0x020658e4` forwards its own first three arguments, and `func_020658a0`
loads this address at `0x020658b0` for its 1/1 tail call. Objdiff: 100%.

## func_0206597c — 40 bytes

Calls `func_02063a60` with its result unused, then looks up the message object
for `message` with `Unk095560_Unk_095778`. When the lookup returns null
it returns; otherwise it passes the object to `func_020656ac` with mode -1.
Call sites pass small message ids: `0x02065a7c`/`0x02065a88`/`0x02065a94`
pass 13/12/90 and `0x020a07dc` passes 4. Objdiff: 100%.

## func_02065b74 — 40 bytes

Returns when `func_02063a50` (the shared singleton) is null; otherwise calls
`func_02062a00` on both render-object pointers at `+0` and `+4` of the
singleton, releasing the slots they reference. Call sites `0x0204809c` and
`0x0204813c` also call it, and the two state setters below tail-call it.
Objdiff: 100%.

## func_02065b98 — 40 bytes

Gets the `func_02063a60` singleton, stores 2 at `+0x50` and 0 at `+0x5c`, then
loads byte `+0x90` of its render object (`ldrb`) and forwards it to
`func_020babec`. Its only caller `0x02065884` is inside `func_02065864`, after
`func_020656ac` has run. Objdiff: 100%.

## func_02065c10 — 32 bytes

Calls `func_02065bc0` and then sets the `+0x8`, `+0xc` and `+0x58` words of the
`func_02063a50` singleton to 1. The original does not null-check the singleton.
Call sites include `0x0203bc60`, `0x0203cd74`/`0x0203cd7c`,
`0x0203d9cc`/`0x0203da54`, `0x020dfdf4`, `0x020e2e3c`, `0x020fac08` and
`0x0210a26c`/`0x0210a308`. Objdiff: 100%.

## func_02065c30 — 40 bytes

Returns when `func_02063a50` is null; otherwise stores 3 at `+0x8` and 5 at
`+0xc` of the singleton, then calls `func_02065b74` to release its render
objects. Call site `0x020a3ec4` runs it when `func_02065cd0` reports state 1;
other call sites include `0x0203c72c`, `0x020d1fbc` and `0x0211c74c`. Objdiff:
100%.

## func_02065c58 — 40 bytes

Same null-check and release tail as `func_02065c30`, but stores 4 at `+0x8`
and 5 at `+0xc`. Call site `0x020a0804` follows a `func_0206597c(4)` message
reset. Objdiff: 100%.

## func_02065c80 — 40 bytes

Returns when the `func_02063a50` singleton is null; otherwise stores 3 at
`+0x8` and 0 at `+0xc`, then calls `func_02065b74` to release its render
objects. Call sites are `0x0204b148`, `0x0204b180`, `0x0210b324` and
`0x0211c864`. Objdiff: 100%.

## func_02065ca8 — 40 bytes

Returns when the `func_02063a50` singleton is null; otherwise stores 0 at
`+0x8` and at `+0x4c`, then calls `Unk0bc1a8_Unk_0bc9b4` with id 25. The
original keeps 25 in r0 after the two stores. Call sites include
`0x0203be94`, `0x0203bffc`, `0x02048f28`, `0x02063de4` and many text resets.
Objdiff: 100%.

## func_02065cd0 — 44 bytes

Returns 1 when the `func_02063a50` singleton is absent; otherwise loads its
`+0` render-object pointer and returns whether that object's `+0x3c` word
equals 1. The original materialises the boolean with `moveq #1; movne #0`.
Call sites include `0x0204b128`, `0x0204b13c`, `0x0204b16c`, `0x020a07f8`
and `0x020a3e7c`/`0x020a3eb8`. Objdiff: 100%.


## M2-T1064 source search

Searched public NitroSDK/font rendering sources before reconstruction. The
[NNS G2D API list](https://twlsdk.randommeaninglesscharacters.com/docs/twl/TwlSystem/g2d/g2d.html)
did not identify an equivalent four-slot registry or these command wrappers.
No public implementation was reused; field and call contracts below follow
the original instructions, retaining neutral symbol names.

## func_02063b4c — 52 bytes

Five-case dispatch on the second argument's word: only state 1 calls
`Unk0bc1a8_Unk_0bc504(object, 0)`. The jump table at 0x02063b58 establishes
the range, including no-op cases. Objdiff: 100%.

## func_02063f84 — 52 bytes

Queries device 0 for mask 0x400 through `func_02053824`. When nonzero, sets
+0x24 and +0x2c on the supplied object and +0x84 on its first pointer to one.
The stores at 0x02063fa4..0x02063fb0 establish the borrowed child view.
Objdiff: 100%.

## func_02065498 — 52 bytes

Checks `data_0216b9a8` +4 directly. When null, forwards (25, 0xffff, 0) to
`Unk0bc1a8_Unk_0bc928`; returns one in either case. Objdiff: 100%.

## func_02061980 — 56 bytes

Selects the font by id and returns null if its +0x30 halfword table is null.
Otherwise decrements the signed index and clamps it to zero when at or above
the +0x34 count; negative indices are preserved. The returned pointer is
borrowed. See DEC-030 for the observed pointer reload. Objdiff: 100%.

## func_02065544 — 56 bytes

Returns zero if the shared singleton is absent or its +0x4c word is zero;
otherwise tests its +8 word for nonzero. Objdiff: 100%.

## func_020629c4 — 60 bytes

Nullable teardown: calls `func_02060160`, optionally `func_0205bb68` on the
first pointer, then `func_02060248`, `func_02062a00`, and `func_02061424` on
the supplied object. Order follows 0x020629d0..0x020629f8. Objdiff: 100%.

## func_02065864 — 60 bytes

Calls `func_020656ac(object, mode)` and obtains the shared singleton even
when mode is -1. Other modes call `func_02065b98`, forward mode to
`func_020ba964`, and forward the singleton child's +0x90 byte to
`func_020babec`. Objdiff: 100%.

## func_020618cc — 64 bytes

Searches the four 56-byte font records for the first matching unsigned id at
+0x20, returning a borrowed record or null. The registry reset at
`func_02061798` and the accessors `func_0206190c` / `func_0206191c` establish
the layout and use. Byte-stride address calculation for the comparison and
array indexing for the return reproduce the original register allocation;
loop strength reduction and rotation are disabled locally. See DEC-031.
Objdiff: 100%.

## M2-T1067 matches

No matching public SDK/MSL source was identified for these game-text helpers, so they use neutral names.

## func_02062350 — 104 bytes

Returns nonzero only when the slot at +0x14 reads code 0x8001, the signed byte at +0x34 is not -1, the second reader of the slot does not return 0x8002, and the +0x50 word is nonzero.

## func_02062948 — 100 bytes

Per-step update: clears +0x44 and stops if +0x48 is 1. While the signed halfword at +0x4c is below the unsigned one at +0x4e it only increments it; otherwise state 1 at +0x10 runs `func_02063308`, and +0x8 is incremented. The empty cases 0 and 3 keep the original compare sequence. +0x4c is now typed `s16` (`ldrsh`).

## func_02063610 — 104 bytes

With +0x50 nonzero: returns 0 if +0x88 is set, else sets +0x84 to 1 and the threshold to -1 and returns 1. Otherwise state 1 at +0x10 calls `func_020621c0` until it returns nonzero and returns 1; other states return 0.

## func_020642bc — 96 bytes

Status code for +0x50 mode 2 (else 0): 1 if `func_0206557c` is false, 2 while the +0x68 countdown is positive, 4 if +0x8 is 5, else 5 or 3 by whether +0x5c is nonzero.

## func_020643b4 — 92 bytes

Passes `level * 24 / 16` (as u8) to `func_02057e18`, calls `func_02057fd8`, draws through `func_02057d54(0, 0, 0, 256, 192, 17)` and restores 31. The fade/alpha reading rests on those arguments and the other callers passing 31 to `func_02057e18`.

## func_020654cc — 96 bytes

Returns 1 without a singleton and 0 for +0x8 states 3 and 4; otherwise 1 only when both `func_0206433c` and `func_0206431c` hold.

## func_02065b10 — 100 bytes

Passes id 13 to `Unk0a0ce4_Unk_0a0da4`, sets message arguments 6 = `id` and 7 = byte +2 of `func_020a1428(id)`, shows message 0x51 for kind 1 or 0x50 otherwise through `func_0206597c`, and sets singleton +0x24.

## func_020617c8 — 96 bytes

Scans the four 56-byte font records for `id` at +0x20, zeroes the first match
with `func_02008848(entry, 0, 56)` and stores -1 in its id. It uses the DEC-029
loop pragmas and three spellings of the record address (DEC-553).

## Hard list

- `func_02062264` (4 bytes): the original instruction is only
  `pop {r3, r4, r5, r6, r7, pc}` (0xe8bd80f8). It is the unreachable trailing
  epilogue of `func_02062208`; `func_02062208` ends at 0x02062258 with a
  conditional return of the same form, then branches back to its loop, and no
  branch, call or literal anywhere in the ARM9 image targets 0x02062264.
  A standalone C function cannot emit a register pop without a matching push
  (an empty function compiles to `bx lr`), and expressing it would require
  inline asm, which the card forbids. Leave the symbol to the delink object;
  a human should correct the split so the epilogue stays part of
  `func_02062208` before this symbol is considered matchable.

## Validation

`tools/hand/cmp.py` reports OK for `func_020618cc`; all eight M2-T1064
functions now match. The match gate reports all 82 compiled functions in the
changed unit at 100%. `ninja`, `tools/match_gate.py`, `tools/checksum.py`,
`tools/anticheat.py` and the repository unit tests are run before handing the
change back.

## M2-T1065 source search

Searched public NitroSDK/NitroSystem text-rendering references and pret's
[pokeplatinum rendering documentation](https://github.com/pret/pokeplatinum/blob/main/docs/2d_rendering.md).
No equivalent implementation was identified; reconstruction uses the original
instructions and existing neutral symbols. No public source was reused.

## func_020619b8 — 64 bytes

Returns font header byte +0x24 minus the two signed bytes of the optional
+0x30 table entry. A missing table leaves the advance unchanged. The calls
at 0x020619c4 and 0x020619d4 establish the two font accessors. Objdiff: 100%.

## func_02064268 — 64 bytes

Returns zero when func_020bab80 is nonzero or object +0x5c equals one;
otherwise returns whether func_020642a8 differs from one. The latter tests
the signed countdown at +0x68. Objdiff: 100%.

## func_0206563c — 64 bytes

Zero disables singleton +0x70. Nonzero enables it only if currently zero,
clearing byte +0x74 on this first enable. The singleton is required;
loads/stores at 0x02065650..0x02065674 establish the layout. Objdiff: 100%.

## func_02063b08 — 68 bytes

Clears singleton +0x4c, releases both render objects in order through
func_020629c4, and clears their pointers. Finally clears both words of
data_0216b9a8. Provider calls occur at 0x02063b1c and 0x02063b2c. Objdiff: 100%.

## func_02064370 — 68 bytes

Clears singleton +0x58, then returns if its render object's +0x3c is zero.
Otherwise calls func_0205a21c(child, 0), func_02059ec8(child, 0), and
func_02062140(render object), reloading pointers between calls. The zero
second argument is retained in r1 at the first call. Objdiff: 100%.

## func_02065454 — 68 bytes

Clamps unsigned mode to at least three. If it differs from singleton byte
+0x54 and +0x58 is zero, sets state words +8/+0xc through func_0206435c,
then writes the mode to bytes +0x54/+0x55. The first byte is unsigned on
read; the second is only stored here. Objdiff: 100%.

## func_02061ec8 — 72 bytes

Writes metric +0 as count times (font header byte +0x25 plus signed object
byte +0x36), +0xc as existing metric +8 plus offset, then +4 as metric +0
plus the header byte. Output is borrowed writable storage; operation order
and the +8 input follow 0x02061ee8..0x02061f08. Objdiff: 100%.

## func_020621c0 — 72 bytes

Clears object +8 and calls func_02007e94 only when slot +0x14 is null.
Always passes the slot address to Unk0d297c_Unk_0d32ac, then selects
func_02062434 for a nonzero func_0204f9d8 result, else func_020623b8.
The branch at 0x020621d8 skips only the first provider. Objdiff: 100%.

## M2-T1066 source search

Searched public NitroSDK/NitroSystem text/font implementations before writing C.
The [NitroSystem G2D API list](https://twlsdk.randommeaninglesscharacters.com/docs/twl/TwlSystem/g2d/g2d.html)
and [public NitroSDK repository](https://github.com/ntrtwl/NitroSDK) did not
identify equivalents for this singleton and command-slot interface. No public
implementation was reused. Neutral names and contracts follow original loads,
stores and calls.

## func_020632c0 — 72 bytes

Reads the object's +0x14 slot and classifies the returned code with
func_0204f9fc. A nonzero classification sets +0x10 to 2 when flag 1 tests
exactly one, otherwise 3, and returns one; a zero classification returns zero.
Evidence: calls at 0x020632cc/0x020632d0/0x020632e4. Objdiff: 100%.

## func_02064218 — 80 bytes

Returns zero unless the child satisfies func_02062a5c, object +0x50 is not
two, and +0x1c is nonzero. Otherwise returns whether signed +0x18 is nonzero.
The guarded loads at 0x02064220..0x0206425c establish these borrowed fields.
Objdiff: 100%.

## func_020655b4 — 80 bytes

Returns if the singleton is absent. Stores mode at +0x14; mode zero clears
halfwords +0x10/+0x12, mode one sets them to 0/-65, and other modes preserve
them. Evidence: stores at 0x020655c8 and 0x020655e4..0x020655fc.
Objdiff: 100%.

## func_02065bc0 — 80 bytes

Obtains the singleton, invoking func_02065498 and reloading data_0216b9a8 +4
if absent. Sets +0x4c to one only if zero, calls func_02063a6c, and invokes
func_0206435c when +8 is zero. The latter accesses the shared state prefix
through the existing object view. Evidence: 0x02065bcc..0x02065c04.
Objdiff: 100%.

## func_02061bd4 — 84 bytes

Searches four-byte font records by their initial halfword, stopping at the
zero sentinel. Returns a one-based index truncated to u16, or one when no
match exists. Evidence: +0x2c load at 0x02061be0, indexed halfword loads and
return at 0x02061bf8..0x02061c24. See DEC-541 for address expressions and
scoped compiler loop options. Objdiff: 100%.

## func_02061e44 — 84 bytes

Clamps the signed letter selector to 1..26 (out-of-range becomes one), adds
64, and places the resulting low/high bytes in a zero-initialized four-byte
string. Passes that string and the original font id/output to func_02061c28.
Evidence: range tests and byte stores at 0x02061e48..0x02061e90. The output
is caller-owned writable font-index storage. Objdiff: 100%.

## func_02062208 — 92 bytes — hard list (M2-T1066)

Counts halfwords through a zero outside command payloads. Each code is read
before testing the remaining u8 payload count. A nonzero count is decremented;
otherwise func_0204f9d8 classifies the code and func_0204f8c0 supplies its
payload length, or zero terminates and returns the count.

The typed candidate below compiles, with the configured mwccarm 2.0/sp1p5 and
`-O4,p`, to the exact 24-instruction ROM sequence at
0x02062208..0x02062267. Its first 23 instructions are the configured 92-byte
target; the last four bytes are the unreachable register-pop epilogue that the
symbol table splits into `func_02062264` (see the hard list above). Because a
framed C function always receives that trailing epilogue, the base function is
96 bytes against the configured 92 and cannot reach 100% in objdiff. The
implementation therefore remains linked from the delink object; no assembly
workaround was added.

```c
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;
extern s32 func_0204f9d8(u32 code);
extern u8 func_0204f8c0(u32 code);

/* Counts halfwords, including command payloads, until a zero outside a payload.
 * The caller supplies readable text through that terminator; instructions at
 * 0x02062218..0x02062260 establish payload handling and count increments. */
u32 func_02062208(const u16 *text)
{
    u32 count = 0;
    u8 remaining = 0;
    for (;;) {
        u16 code = *text;
        if (remaining != 0) {
            remaining--;
        } else if (func_0204f9d8(code)) {
            remaining = func_0204f8c0(code);
        } else if (code == 0) {
            return count;
        }
        count++;
        text++;
    }
}
```

Human correction: in `config/arm9/symbols.txt` change `func_02062208` from
size 0x5c to 0x60 and remove the four-byte `func_02062264` symbol, then
regenerate the delink/objdiff target. Those files are protected by AGENTS.md,
so this worker cannot apply the correction. After it is applied, move the
candidate above into the owned C file and verify its 100% objdiff match.

Attempt 3 rechecked the protected split: lines 2846-2847 still record
`func_02062208` at 0x5c and `func_02062264` at 0x4. The typed candidate still
compiles to the exact 24-instruction sequence (96 bytes) and fails the
configured 92-byte comparison with `size 96 vs 92`. No owned-file C spelling
can emit only the 23-instruction prefix: the conditional `return` already
produces the target's inline `popeq`, while mwcc 3.0/131 still appends the
general epilogue at function end for any function containing a return;
marking the function `__declspec(noreturn)` suppresses callers' follow-on
code but does not remove that internal epilogue. The typed declaration is now
exposed in `include/libs/unknown/lib_02061798.h`, but the definition remains
on the hard list until the symbol split is corrected.

Attempt 4 re-verified the same boundary and tested whether reordering the
zero test could suppress that epilogue. Testing `code == 0` before
`func_0204f9d8(code)` does compile to 92 bytes with no trailing pop, proving
that mwcc can omit the epilogue for some loop shapes. However, that order
emits the zero compare and `popeq` before the command-classification call,
whereas the ROM calls `func_0204f9d8` first and tests the zero only in its
`beq` target block. Every C form that preserves the ROM's instruction order
(else-if chains, nested blocks, explicit `goto` tails, `for`/`do` variants,
switch wrapping, and post-loop returns) still emits the extra `pop` at +0x5c
and compiles to 96 bytes. Thus the original compiler also placed that `pop`
after the 92-byte symbol boundary; the split, not the C spelling, is the
blocker. The definition remains on the hard list per the card's rule, with
the verified candidate above and the typed prototype in
`include/libs/unknown/lib_02061798.h`.

## func_02063308 — 92 bytes

If signed byte +0x34 is -1, calls func_020621c0 and repeats while that byte
stays -1 and setup returns zero. Otherwise calls setup once when signed
word +8 exceeds the byte. Evidence: 0x02063310..0x0206335c. The original
setup function forwards the selected provider's result: its declaration and
those providers now expose this return contract, with identical instructions.
The slot reader likewise returns the code consumed by func_0204f9d8.
See DEC-541 for the scoped loop option. Objdiff: 100%.

## M2-T1066 validation

No new behavioural tests are required by the card. `tools/hand/cmp.py`
reports all seven retained functions OK against the ROM instructions. The
match gate reports 1703 compiled definitions in the changed files at 100%;
`ninja`, `tools/checksum.py` (all artifacts byte-identical), `tools/anticheat.py`
and the nine repository unit tests also pass. These results exclude
`func_02062208`, which remains omitted under the card's hard-list rule pending
the human-owned split correction above.

Attempt 3 validation after adding the typed header declaration and updating
the hard-list notes: `ninja`, `tools/checksum.py`, `tools/anticheat.py`, the
nine repository unit tests and `tools/match_gate.py` (all 78 selected C
functions in the changed files at 100%) pass. `func_02062208` remains omitted
solely because the protected symbol split has not been corrected; compiling
the candidate still reports 96 bytes against the configured 92-byte target.

## M2-T1068

All eight match at 100%. Names stay neutral linker symbols: no string or public
SDK source identifies them. `func_02062140` follows the descriptor layout of
the transfer wrappers in `libs/NitroSDK/sdk_0205b900.c`.

## func_02061fac — 152 bytes

Sets +0x50 to 1, stores the second argument at +0x81 and the sixth at +0x8c,
clears the mode bytes and the five- and ten-entry arrays, sets +0xa0 to -1 and
forwards the first five arguments to `func_020633e0`. Uses its own view
(`Unk061798Setup`) because the field widths differ from `Unk061798Object`.

## func_02062140 — 128 bytes

Reads the child's bounds sizes (`func_0205aa78`) and queues six source words
through `func_0205b234` with callback `Unk05ae50_Unk_05b228`.

## func_020623b8 — 124 bytes

Unless the cursor at +0x18 already stops the run, advances +0x18 and +0x37,
sets +0x44, and restarts the +0x4c counter (limit 12) when `func_02062350`
accepts the slot. Returns whether `func_020632c0` returned 1.

## func_02063364 — 124 bytes

Skips `count - 1` halfwords. On 0xffff it moves to the next 0xfffe and returns.

## func_020635a4 — 108 bytes

Counts slot codes, including a leading 0x8002, up to a later 0x8002 or a code
accepted by `func_0204f9fc`.

## func_02063e3c — 144 bytes

Counts down +0x40 while +0x38 is 1 or 3. On expiry it sets +0x38/+0x3c to 2,
or copies +0x34 to +0x32 and clears both; then clears the child's +0x48.

## func_02063ecc — 136 bytes

The same countdown for +0x48 and +0x44. State 1 copies +0x55 to +0x54 before
entering state 2. +0x55 is typed `u8` because the original loads it with `ldrb`.

## func_02065aa4 — 108 bytes

Plays sound 19, registers message arguments 8 (id) and 1 (low half of the
value), shows message 13 for entry type 0 or 2 and 12 otherwise, and sets the
singleton's +0x24.

## M2-T1069 source search

Searched the same public NitroSystem font/text-canvas sources and the local
pret/NitroSDK references for the eight functions below. No matching public
implementation of this record registrar, packed-text counter, setup dispatch,
strip draw or flag-application routine was found; the bodies follow the ARM
instructions and keep the neutral linker symbols. The header adds only the
borrowed fields observed in these instructions.

## func_02061828 — 164 bytes

Registers a font record by id in the four-entry `data_0216b4c0` registry. It
returns 0 when the id already exists or no entry has id -1; otherwise it stores
the id at +0x20, copies the caller's 32-byte glyph table to +0 with
`func_02008904`, stores the header bytes at +0x24/+0x25, the `+0x28` data
pointer, the `+0x2c`/`+0x30` table pointers and the signed +0x34 count, then
returns 1. Call site 0x02066384 in `unit_02065e88.c` forwards mode, the 24-byte
work record, `data_02144814/15` header bytes, a handle, two tables and a count.
The local registry base keeps the `mla`/`lr`/`ip` allocation (See DEC-554).
Objdiff: 100%.

## func_02061f10 — 156 bytes

Clears the object's +0x50 word. When the signed +0xb0 state word is positive,
it resets that state through `func_02125f60`, releases the object's slot,
calls `func_0205fd10`, allocates `func_02062268(text) + 1` entries into +0x14
through `Unk0d297c_Unk_0d3200`, calls `func_02063100`, sets +0xc to 3 and
writes the two byte flags at +0x35/+0x36, returning the `func_0205fd10`
result. Otherwise it calls `func_020633e0(object, value, a, b, text)` and
returns that result. Callers pass the text handle, often -1/0/0, and the text
pointer as the fifth argument (call sites include 0x02040028, 0x02065d84,
0x020989d0 and 0x021101a8). Objdiff: 100%.

## func_02062268 — 196 bytes

Counts text halfwords through zero. A leading zero returns 0; otherwise each
code is read before a nonzero command-payload countdown is decremented. A
non-command code classified by `func_0204f9d8` loads its payload count from
`func_0204f8c0`; zero returns the count; 0xffff starts a packed byte run whose
halfwords count two until 0xfffe or zero, with a final zero high byte counting
one. Used to size the text buffer at call sites 0x02061f64/0x02063420 and by
`unit_020d297c.c` (0x020d2c90, 0x020d33dc). The previous-halfword byte-base
expression keeps `index` in r4 (See DEC-555). Objdiff: 100%.

## func_020633e0 — 176 bytes

Resets the object through `func_02062044` and `func_02062a00`, clears +0x3c
and +0x44, stores `a`/`b` in bytes +0x35/+0x36, clears the +0x4c/+0x4e pair,
allocates the text buffer with `func_02062268(text) + 1` and calls
`func_02063100`. It clears +0x18, adds `func_02060600(object, buffer)` when the
child pointer at +0 is non-null or `func_020635a4` otherwise into +0x24, sets
+0xc to 3 and +0x10 to 1, stores `value` at +0x34 and returns 1. Call sites are
0x02061f98 and 0x0206203c (through `func_02061fac`). Objdiff: 100%.

## func_02063a6c — 156 bytes

Resets the shared result singleton's state: clears the signed halfword pair at
+0x10/+0x12, halfwords +0x32/+0x34, words +0x2c/+0x38/+0x3c/+0x44/+0x50/+0x58/
+0x5c/+0x60/+0x64/+0x70 and +0x18/+0x20, sets +0x1c to 1, sets bytes
+0x54/+0x55 to 3 and clears bytes +0x30/+0x40/+0x48/+0x68/+0x74. On the child
at +0 it writes -1 at +0x8c and clears +0x59, copies the word at
`data_0216b9a8` to +0x6c, then tail-calls `func_020ba918(result)`. Call sites
0x02065bf0 and 0x02065f98. Objdiff: 100%.

## func_02064410 — 176 bytes

Takes a signed index, obtains the shared result singleton and selects a strip
offset from `index % 24`: 0 below 4, then 1, 2, 3, 4 and 3 for bands below 8,
12, 16, 20 and 24 (0 otherwise). It calls `func_02058f10(2, 0x5e92,
result->unk_0010, result->unk_0012 + offset, 8, 4, 19)`. Call site 0x02065410
in `func_02065374`. Objdiff: 100%.

## func_02065374 — 168 bytes

Operates on the shared result singleton: returns when +0x8 or the word at
+0x4c is zero; configures the display state with `func_02057e18(31)`,
`func_02057ddc(-1)` and `func_02057524(7)`; applies the +0x74 fade level when
+0x70 is set; calls `func_02064e14`; and when `func_0206433c` accepts it,
runs state 1 only when signed +0xc is non-positive (falling through to state
5) or state 5 directly: `func_02065078` then, when `func_02064218` accepts,
draws the strip selected by +0x28 through `func_02064410`. It finishes with
`func_020572d8`. Call sites 0x02065430/0x0206544c (through `func_0206541c`/
`func_02065438`). Objdiff: 100%.

## func_020658dc — 160 bytes

Calls `func_020658b4(object, mode, value)`, gets the shared result singleton,
then applies flag bits: bit 0 sets +0x60 to 1; bit 1 sets +0x64 to 1, otherwise
bit 8 (0x100) sets +0x64 to 2 and calls `func_020bac48`; bit 2 calls
`func_0206563c(1)`; bit 3 calls `func_020bab90`; bits 4/5/6 call
`func_020bac34` with 0/1/2; bit 9 (0x200) sets the +0x68 byte to 10. Call
sites span the message/task UI (for example 0x0203c840, 0x020d2238 and
0x020f32b8). Objdiff: 100%.


## M2-T1070 source search

Rechecked the public NitroSystem/NitroSDK font and text-canvas sources and the
local pret/pokeplatinum references for the eight helpers below. No matching
public implementation of the vector append, packed-run measurement, metric
layout, object state cleanup, formatted glyph conversion or message state
helper was identified; the bodies follow the ARM instructions and retain the
neutral linker symbols. The header adds only borrowed views observed at the
call sites: `Unk061798U16Vec`, `Unk061798FontInfo`/`Unk061798FontData`, the
object words `+0x54`, `+0xa8`, `+0xac`, and the signed buffer count.

## func_020634a0 — 220 bytes

Appends text to a caller-owned halfword vector (`u16 *buf`, `s32 count`,
`s32 capacity`). A plain string is measured by `func_0201703c`, clamped to
`limit`, copied with `func_02008904` and counted; a `0xffff` stream pushes the
low byte and, when nonzero, the high byte of each packed halfword through
`Unk0d297c_PushU16`, stopping at zero or `0xfffe` and honoring `limit`.
Call sites at report addresses such as `0x02062c14` pass the vector in r0, the
halfword source in r1 and a bound in r2. `u16` high/low temporaries preserve
the original shift/mask and register order. Objdiff: 100%.

## func_02063954 — 220 bytes

Appends `text` and `code` to the global text buffer descriptor at
`data_0216b5a0`. A null text pointer writes the terminator-like code `0x8001`,
advances the descriptor pointer and returns the new pointer; otherwise it
measures the text with `func_0201703c`, clamps the copy length to the
`511 - count` remaining capacity, copies into `data_0216b5a8` with
`func_02008904`, stores `code` when nonzero, advances count and pointer while
below 512, writes a zero terminator and returns `data_0216b5a8`. The signed
buffer count gives the original `ldrlt`/`ldrcc` split. Objdiff: 100%.

## func_02065cfc — 220 bytes

Reads the shared `func_02063a50` singleton's `+0x32` signed halfword and its
incoming `value`, choosing state 1 when the old value is zero and `value > 0`,
state 2 when old is positive and `value == 0`. Positive values install the
text selected by `mode` (0: `Unk095560_Unk_09579c`, 1:
`Unk095560_Call_0a1814`) for the singleton's second render object through
`func_02061f10(object, -1, 0, 0, text)`, set state words to 2 or call
`func_0206435c` for state 1 depending on `+0x58`, and store `value` at
`+0x32`. State 2 on non-positive input calls `func_0206435c` and stores the
value at both `+0x32` and `+0x34`. Call sites pass `(1, s16 id)` or `(1, 0)`;
the second argument is signed because both `movgt` and `ble` test it.
Objdiff: 100%.

## func_02061a04 — 224 bytes

Measures a text run in the selected font, adding `func_020619b8(font, glyph)`
and `mode` per glyph. A `0xffff` halfword starts a packed byte run whose two
bytes are each counted unless high is zero, ending at `0xfffe` or zero; plain
codes accumulate until zero, a `0xffff` switch or a code at or above `0x8000`,
which returns the running total. Each advance is added to the total before
mode, matching `add r0,r8,r0; add r8,r0,r4`, and `u16` high/low temporaries
preserve the shift/mask order. The accumulator's single live range is retained
with `opt_lifetimes off` (See DEC-556). Objdiff: 100%.

## func_02061ae4 — 240 bytes

Writes four glyph metrics at `out`: width (`+8`) and height (`+0`) come from the
font header bytes and either the `+0x2c` record bytes for `index < 2550` or
the fallback `(index - 2550) * header0` and `50 * header1`. With nonzero
`flag`, an optional `func_02061980` bearing adjusts width. The nonzero flag path
stores `width + func_020619b8` at `+0xc`, `height + func_020619f8` at `+4` and
returns the final `func_020619b8`; the zero flag path stores `width + header0`
and `height + header1` and returns `header0`. `func_020619f8` is called with the
index in r1, matching the original call setup. Objdiff: 100%.

## func_02062044 — 252 bytes

Clears byte flags `+0x37` and `+0x38` of the object. When the child pointer at
`+0` is present, it derives `flag = 0`; if `+0x50` is nonzero, `flag` becomes
the boolean of `+0x54` (otherwise zero), then sets `+0x38` to 2 or calls
`func_0205a21c(child, 0)`. It reads the font data through `func_02062a2c` and,
when `data->unk_0010->unk_000c` is 1 or 6, copies `data->unk_000c` into the
child through `func_02059ea8`; otherwise it fills the child with zero through
`func_02059ec8`. With no child, it either resets the `+0xb0` state through
`func_02125f60`/`func_02126178` when positive, or clears and uploads the `+0xa8`
palette record through `func_02055cb0`, `func_02055b40` and `func_02055990`
with the font pointer from `func_0206191c`. Returns 1. Objdiff: 100%.

## func_02061d44 — 256 bytes

Formats `value` with `func_02013c3c` into a zero-initialized 16-byte stack
buffer, measures it with `func_02015118`, and returns the length unchanged
when it reaches 16. Otherwise each character is converted into a halfword-like
byte pair in a zero-initialized 32-byte buffer: decimal digits become their
ASCII code and all other characters become space (`0x20`), with high byte first
and low byte second. The byte string is then decoded into caller-owned `out`
through `func_02061c28`. All locals are declared at function scope so the
compiler emits the original clearing-loop and loop-register allocation.
Objdiff: 100%.

## func_020659a4 — 256 bytes

Plays a state-dependent sound by `Unk09974c_GetEntryUnk08(id)`: kind 7 plays 83
and selects state 2; kind 0 plays 19 and selects state 0; otherwise
`Unk09974c_Unk_09a1e4(id)` decides between the 19/0 fallback and state 1, where
`Unk0a0ce4_Get_data_02176afc() == 5` plays 198 (otherwise `Unk0caea8_Unk_0caf98`
with state 1 followed by sound 83). It registers message arguments 8 = `id`
and 1 = low half of `value` through `func_0204faf0`, then shows message 13,
12 or 90 depending on the state and repeated entry kind through
`func_0206597c`, and sets the singleton's `+0x24` word. Writing the switch
with case 7 before case 0 reproduces the original compare/body layout.
Objdiff: 100%.

## M2-T1071 source search

Rechecked the public NitroSystem G2D font/text-canvas sources, pret/pokeplatinum
and zeldaret/ph references for the eight helpers below. No matching public
implementation of this device-poll menu update, singleton advance, three-strip
frame, sprite interpolation or message-setup routine was identified. Bodies
follow the ARM instructions and keep the neutral linker symbols.

## func_02063fb8 — 264 bytes

Polls device 0 for masks 0x20, 0x40, 0x10 and 0x80 and dispatches to the
menu-move providers (`func_020ba9a4` / `func_020ba9e8` / `func_020baa6c` /
`func_020baab4`). Mask 1 returns without further work. Mask 2 with singleton
`+0x64` equal to 1, or 2 when `func_020bac60` is true, stores 1 at `+0x24` and
calls `func_020bab64`; otherwise a nonzero `+0x60` calls `func_020bab40`.
Objdiff: 100%.

## func_020640c0 — 260 bytes

Returns unless singleton `+8` is 1, `+0x1c` is active and `func_02060f40` on
the `+0` render object succeeds. A positive signed `+0x30` countdown is
decremented and sets `+0x18` when it reaches zero. Mode 1 at `+0x50` polls
device mask 1 then `func_02063f84`. Mode 2 runs `func_020642bc`: status 1
polls mask 1; status 3 runs `func_02063fb8` then mask 1; other statuses clear
`+0x24`, call `func_02065dd8` and clear `+0x18`. Objdiff: 100%.

## func_020644c0 — 300 bytes

Draws a three-strip frame at `(x, y)`. Alpha is
`abs(45 - angle%90) * 12 / 45 + 19` unless `force_alpha` forces 1. The middle
width is `(arg3 - 7) * 11` clamped to `[0, 130]`. Submits textures 0x5F00
(left, width 8), 0x5F01 (right, width 24 at `x+width`) and 0x5F02 (middle,
width `width+58`), height 12, stride 19, then restores alpha 31.
`func_02011804` is the existing signed-magnitude helper. Objdiff: 100%.

## func_02064714 — 284 bytes

When `d` is 0, draws five idle sprites from `data_02143e60 + index*5` and ten
from `data_021443dc + index*10` by interpolating each record with itself at
`t=0`. When `d` is nonzero, `flag = (f > e)` is forwarded to `func_02064978`
and `func_02064830`; `e==3` replaces `d` with `5-d`, and `f==3` replaces
`index` with `(e-3)` as a byte. Objdiff: 100%.

## Hard list (M2-T1071)

- `func_02061c28` (284 bytes): typed candidate compiles to 280 bytes. Control
  flow (prefix decode via `func_0204f914`, 0xFFFF table walk on the font
  `+0x2c` records, three-byte fallback store, terminator) matches the ROM.
  Remaining diffs are callee-saved assignment (`n`/`pos`/`i` in r6/r7/r5 vs
  r7/r5/r6) and a CSE of the post-loop `i*4` halfword reload (`lsl` + `ldrh`
  vs reusing the test's shifted index). Tried goto-shaped loops, DEC-541
  dual spellings of the table load, DEC-029 loop pragmas, `opt_lifetimes
  off`, a 3+4 stack struct for the unused fallback bytes, and `s8 *` text
  for the original `ldrsb`. Permuter import scored 625; its multiprocessing
  queue cannot run in this sandbox. Leave linked from the delink.

- `func_020645ec` (296 bytes): typed candidate compiles to 280 bytes. Signed
  `/5` interpolation of `x0`/`y0` and unsigned `/5` of extents, extra-color
  `func_02057dcc(0, 0x20ACFB00, ...)` and `func_02058f10` of `format|1` all
  match in kind. The original keeps `a` in r8, spills format and a dead
  `smull` low (lr) for a 24-byte frame, and delays `beq` on flags from an
  early `cmp` of `+0x20`. Best draft uses a 16-byte frame and compares
  extra-color late. Leave linked from the delink.

- `func_02064830` (328 bytes): typed candidate compiles to 332 bytes. Flag
  logic (`cmp`/`cmpne` for c in {1,2}), `ldrb` of the stack scale/group, the
  five-sprite loop over `data_02143e60`/`data_02143c44` and the 10/8 second
  table select all match in isolation when the last two parameters are `u8`.
  That prototype makes `func_02064714` truncate before `stm`, so the
  parameters stay `s32` (matching 64714 at 100%). The extra four bytes are
  a predicated second-loop setup (`movgt`/`cmpgt`) vs the original's
  `i=0; mla; cmp; pople`. Leave linked from the delink.

- `func_020656ac` (440 bytes): typed candidate is the same size and matches
  every instruction except one: `ldrsb r6, [r0, r2]` (table in r0, index in
  r2) vs `ldrsb r6, [r2, r0]`. mwcc 2.0/sp1p5 commutes a pool-constant base
  `0x0212e3bc` so the index becomes Rn; `s8 *volatile` produces the original
  encoding but adds a stack round-trip. The address has no reloc in
  `relocs.txt`. The rest of the setup (message-1 concat when mode is 1,
  `+0x8c` fade, `func_0204fb38` 0x801F/0x8066, `func_02065cfc`) matches.
  Leave linked from the delink.

## M2-T1072 — text commands, paging and dialog drawing

The local NitroSDK and PH library sources yielded no matching command
dispatcher or sprite tables. The names retain the original linker symbols.

- `func_02062434` (1300 bytes) dispatches the 0x8001–0x801f control codes.
  It advances the slot index, clamps at +0x24 and returns the stop flag.
  The 0x8001 lookahead reads +0x24 separately from the marker increment.
- `func_02063100` (448 bytes) copies halfwords to the +0x14 slot, expands
  packed 0xffff runs and skips classified command payloads. The skip count
  reaches `func_02063364` as a word and wraps to a byte after decrement.
- `func_02063678` (680 bytes) advances the text endpoint or drains pending
  offsets from the five-slot ring. At 0x0206383c and 0x02063860 the byte
  assignments narrow the sums before the remainder by five.
- `func_02063b80` (700 bytes) updates the dialog state. State 1 consumes
  saved lines or calls `func_02063678`, while states 2–5 tick the timer.
- `func_02064978` (608 bytes) selects the sprite strips by transition and
  applies the five-frame fade to records with the +0x18 flag.
- `func_02064bd8` (572 bytes) draws the idle strips at frame zero and
  otherwise uses +0x1c and the direction to select passes and alpha.
- `func_02064e14` (612 bytes) uses the state timer for alpha and selects
  portrait, text and sprite passes from the dialog mode.

## func_02065078 — 764 bytes (M2-T1110)

No matching public NitroSystem/NitroSDK text-canvas source was identified for
this routine (the M2-T1072 search is recorded above). The definition in
`libs/unknown/lib_02061798.c` draws the shared singleton's caption in mode 1
and, in mode 2, the caption lines, the cursor frame at the row returned by
`func_020babdc` when `func_02064268` accepts, and the `+0x90` choice rows.

The draw routine uses the borrowed `Unk061798Layout` view over the render
object's +0x50 region: the cursor/caption mode at `layout+0x3c` (object +0x8c),
the row count at `layout+0x40` (object +0x90), the first choice line at
`layout+0x41` (object +0x91), and the ten per-row cursor widths at
`layout+0x43` (object +0x93). The cursor mode-2 path computes the two column
offsets (`dx`/`dy`) in the order that reproduces the original `mul` schedule,
and the row loop reloads its own `lineX` origin so the loop's signed x and
row counter occupy the original r5/r10 callee-saved registers; the local
declaration order in the function is also load-bearing. Earlier M2-T1072
attempts reached only the r5/r10 swap described in the prior hard-list note;
the split `lineX` variable and matching declaration order complete the match.
Objdiff: 100%.

## func_02062a88 — 1656 bytes (M2-T1073)

`s32 func_02062a88(s32 code, void *vec, Unk061798Stream *cursor)` expands a
text command code (0x8065..0x8098) by appending the substituted text to `vec`
through `func_020634a0`. When `func_0204f8c0(code)` is nonzero the operand is
the halfword after the cursor. It returns `func_0204f8d8(code)`, or 0 outside
the range. The caller `func_02063100` passes a nonzero result to
`func_02063364` as the skip count. The name stays neutral: the callees do not
establish what every code means.

