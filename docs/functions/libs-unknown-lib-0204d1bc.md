# libs/unknown/lib_0204d1bc

The original `func_` symbols remain because the human-owned symbol configuration
requires them. Descriptions are based on the delinked ARM instructions, not on
guessed SDK identities. The TU stays linked from its delinked object until a
human marks it `complete`; the smallest helpers are defined in C, the rest of
the unit is still provided by the delink.

## Source search

No NitroSDK, MSL or CRI source matches these routines. The unit reads the
game-owned singleton `data_0215eea4` (the context declared by
`include/game/unit_0204bb9c.h`, whose +0xa1c word is only used here), forwards
object predicates to the 0204d2f0 selector and forwards work pointers to the
02049998 record helpers. That makes it game-side selection glue rather than a
standalone SDK routine, so no public-source attribution is claimed.

## func_0204d200 — 20 bytes — 100%

Stores the caller's word at singleton +0xa1c. The delinked sequence is
`ldr`/`ldr`/`str r0,[r1,#0xa1c]`/`bx lr` plus the pool word, with no null check
on the singleton. The context storage stays provider-owned; the helper retains
no pointer.

## func_0204d214 — 20 bytes — 100%

Reads back the word at singleton +0xa1c
(`ldr`/`ldr`/`ldr r0,[r0,#0xa1c]`). It is the getter matching
`func_0204d200`; the value is returned unchanged as an unsigned word.

## func_0204d2d8 — 24 bytes — 100%

Maps the second argument through the 8-byte table at `data_0214346c`, then
tail-calls `func_0204a67c` with the borrowed object unchanged and the mapped
entry selector. The delink is `ldr r2,=data_0214346c; ldr ip,=func_0204a67c;
ldrb r1,[r2,r1]; bx ip`. The table bytes are 0c 0d 0e 15 ff ff ff ff (selectors
12, 13, 14, 21, then invalid 0xff), and it sits immediately before the "%s"
literal at `data_02143474`.

## func_0204d350 — 16 bytes — 100%

Tail-calls `func_0204d2f0` with the untouched object and id arguments and the
constant type 1 (`ldr ip, =func_0204d2f0; mov r2,#1; bx ip`). The 0204e9d8
dispatch table uses this symbol as an `(object, id)` predicate, which fixes the
forwarded argument order.

## func_0204d360 — 16 bytes — 100%

Same forwarding thunk with type 2 (`mov r2,#2`). Same evidence as
`func_0204d350`.

## func_0204d370 — 16 bytes — 100%

Same forwarding thunk with type 3 (`mov r2,#3`). Same evidence as
`func_0204d350`.

## func_0204d380 — 16 bytes — 100%

Same forwarding thunk with type 4 (`mov r2,#4`). Same evidence as
`func_0204d350`.

## func_0204d3cc — 24 bytes — 100%

Returns whether the mapped entry selector evaluates positive: `bl
func_0204d2d8; cmp r0,#0; movgt r0,#1; movle r0,#0`. The 0204e9d8 dispatch
table uses this symbol as an `(object, argument)` selection predicate (mode 21).

## func_0204d3e4 — 24 bytes — 100%

Same predicate with the opposite sign test (`movlt r0,#1; movge r0,#0`); mode
22 of the 0204e9d8 dispatch table uses it. Same evidence as `func_0204d3cc`.

## func_0204d3fc — 24 bytes — 100%

Compares the borrowed object's halfword at +0x1d8 with the supplied value. The
delink is `add r0,r0,#256; ldrh r0,[r0,#216]` (0x100 + 0xd8 = 0x1d8) followed by
`cmp r0,r1; moveq r0,#1; movne r0,#0`. Modes 9 and 10 of the 0204e9d8 dispatch
table use it as a selection predicate.

## func_0204d414 — 12 bytes — 100%

Forwards the borrowed work pointer unchanged to `func_02049b24`, the 02049998
test of a tagged 0xfffe record. Evidence: the delink is a bare
`ldr ip, =func_02049b24; bx ip` interworking branch, and the callee takes the
same single pointer in r0.

## func_0204d420 — 12 bytes — 100%

Forwards the borrowed work pointer and bit index unchanged to
`func_02049b7c`, the 02049998 packed-bit test. Evidence: the delink is a bare
`ldr ip, =func_02049b7c; bx ip` branch, and the callee takes `(work, bit)` in
r0/r1.

## func_0204d42c — 32 bytes — 100%

Reports whether the object's value from the scaled field query is at most the
supplied bound. Evidence: `mov r4,r1; mov r1,#0; bl func_02049ce8; cmp r0,r4;
movle r0,#1; movgt r0,#0`. The 0204e9d8 selection table loads it alongside the
other `(object, argument)` callbacks.

## func_0204d44c — 32 bytes — 100%

Same query with the opposite comparison (`movge r0,#1; movlt r0,#0`). Same
evidence as `func_0204d42c`.

## func_0204d5e0 — 24 bytes — 100%

Reports whether the entry selector is set on the borrowed object: `bl
func_0204a67c` with r0/r1 untouched, then `cmp r0,#0; movne r0,#1; moveq r0,#0`.
The 0204d1bc unit's own call sites pass selector 18 and 19 (`mov r1,#18/#19`).

## func_0204d5f8 — 28 bytes — 100%

Compares the mapped entry selector of the index with the supplied value.
Evidence: `mov r4,r2; bl func_0204d2d8; cmp r4,r0; moveq r0,#1; movne r0,#0`.
The `cmp r4,r0` operand order (saved value first) requires the comparison to be
written as `value == mapped`, which matches the original.

## func_0204d1bc — 68 bytes — 100%

Forwards its first argument to `Unk09e72c_Unk_09e920`, stores 2 at context
+0x08, calls `Unk04bb9c_SetCtxUnka14(6)` and stores the remaining two arguments
as halfwords at context +0x0c/+0x0e. The context pointer is reloaded from
`data_0215eea4` for each store, which the typed struct pointer reproduces. Its
only caller (`src/game/unit_0203dbbc.c`) passes three words.

## func_0204d228 — 36 bytes — 100%

Maps an argument index 0..19 through a 20-byte table at 0x0212cc3c (read from
the ROM: entries 0..18 are 0x08..0x1a, entry 19 is 0x00); any other index
gives 8. The ROM pool word has
no relocation and no symbol exists for the table, so it is addressed directly,
the same way as the 0x0212cc24 rank table (DEC-022). The scoped
`opt_propagation off` keeps the literal-pool load instead of immediate adds;
the local is declared inside the range branch so the load is not hoisted, and
the `(u32)index <= 19` test reproduces the `ls` predicate after `blt`.

## func_0204d2f0 — 48 bytes — 100%

Returns whether `func_02049f6c(object, func_0204d228(argument))` equals the
given type; this is the shared selector the four type tail calls forward to.
Written `type == ...` to keep `cmp r4,r0`.

## func_0204d320 — 48 bytes — 100%

Returns whether the mapped entry type is 0 or 2 (`cmp #0; cmpne #2`).

## func_0204d390 — 60 bytes — 100%

Returns 1 unless the mapped entry type is 1, 3 or 4. The ROM keeps the chain as
`cmp; cmpne; cmpne; bne` with separate `mov r0,#0`/`mov r0,#1` returns, so it
is written as a fallthrough `switch` returning 0, then `return 1`.

## func_0204d46c — 32 bytes — 100%

Returns whether `func_02049ce8(object, 1)` is at most the bound (`movle`).

## func_0204d48c — 32 bytes — 100%

Returns whether `func_02049d80(object, 2)` is at least the bound (`movge`).

## func_0204d4f0 — 40 bytes — 100%

Looks up the `CampStatusEntry` for the object's +0x1d8 halfword via
`func_020a1428` and returns whether its +0x05 `kind` byte equals the value.
The entry is bound to a local and compared as `entry->kind == (u32)value` to
get `cmp r0,r4`; the direct `value == ...->kind` form gave `cmp r4,r0`.

## Hard list

None from this card.
