# libs/unknown/lib_0204d1bc

The original `func_` symbols remain because the human-owned symbol configuration
requires them. Descriptions are based on the delinked ARM instructions, not on
guessed SDK identities. The TU stays linked from its delinked object until a
human marks it `complete`; this card defines only the eight smallest helpers,
the rest of the unit is still provided by the delink.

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

## Hard list

None from this card.
