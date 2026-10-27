# libs/unknown/lib_0205f70c

The existing `func_` symbols are retained to agree with the protected symbol
configuration. Names do not assert an SDK identity. A public-source search for
NitroSDK text/font control codes and pokeplatinum glyph drawing found no matching
implementation. The observed 0x8001–0x8004 and 0xffff/0xfffe parser conventions
provide evidence of a custom text layer, but do not identify its vendor.

## func_0205f70c (12 bytes)

Matched. Tail-forwards three word arguments to `func_0205fb4c` and returns its
pointer result. Evidence: literal-load/interworking thunk at 0x0205f70c and the
two creation calls in `src/game/unit_020b28e4.c` with `(6, 0, 1/0)`.
Provider ownership and release rules remain external.

## func_0205f718 (220 bytes)

Not emitted; retained in the delinked object. Copies nonzero glyph pixels from
a rectangle to a destination via `func_0205a18c` and `func_02056008`.
The reconstruction used signed nested row/column loops, halfword coordinate
casts and a four-word bounds aggregate. Loop instructions matched, but the
compiler reused the incoming color stack slot and chose a different prologue
and register allocation. Tried declaration ordering, signed/unsigned extents,
scoped optimization options and aggregate argument layouts; none matched.
Speculative aggregate color layouts were discarded.

## func_0205f7f4 (792 bytes)

Not emitted; retained in the delinked object. Parses 16-bit text, dispatching
0x8001–0x8004 controls, drawing ordinary glyphs, and unpacking two byte-sized
glyphs per unit between 0xffff and 0xfffe. Calls the pixel copier three times
in the original; updates +0x40 after drawing and checks signed limits +0x37/+0x38.
The reconstruction reproduced the size and dispatch prefix. An explicit packed
loop exit and separate row-offset calculation reproduced the inner loop shape
and multiply/add sequence, but the packed code used r0 rather than r1, with
remaining instruction differences. Tried local types, declaration/expression
ordering and scoped optimization options. No approximate implementation remains.

## func_0205fb0c (64 bytes)

Matched. Saves the state word at +0x44, calls `func_02062948`, then checks the
saved and current values. If either is nonzero, obtains text through the slot
at +0x14 with `Unk0d297c_Unk_0d32f8` and calls `func_0205f7f4` at `(0, 0)`.
Evidence: loads, slot address calculation and argument registers in the original
0x0205fb0c–0x0205fb48 instructions. Both checks are required because polling can
change the flag. The state view exposes only those two observed words.

## Hard list

- `func_0205f718`: argument spilling, register allocation and prologue mismatch.
- `func_0205f7f4`: packed-code scratch register allocation and instruction mismatch.

A human can use `tools/decompme.py` to open scratches for these functions.
No scratch was published. No new assembly or INCLUDE_ASM is necessary: this
repository keeps unmatched code in the original delinked object.
