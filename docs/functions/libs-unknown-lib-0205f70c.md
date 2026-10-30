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

Matched (220 bytes). Copies nonzero glyph pixels from caller-supplied bounds
through `func_0205a18c` and `func_02056008`; source coordinates narrow to unsigned
halfwords, and destination coordinates remain signed words. Evidence: rectangle
loads and the conditional provider calls at 0x0205f794–0x0205f7c4.
The bounds aggregate spans r3 and the incoming stack. A scoped color local after
the empty-height check preserves the original spill and prologue. The incoming
source and destination remain provider-owned. Direct instruction comparison and
objdiff both verify the complete function.

## func_0205f7f4 (792 bytes)

Not emitted; retained in the delinked object. Parses 16-bit text, dispatching
0x8001–0x8004 controls, drawing ordinary glyphs, and unpacking two byte-sized
glyphs per unit between 0xffff and 0xfffe. Calls the pixel copier three times
in the original; updates +0x40 after drawing and checks signed limits +0x37/+0x38.
The reconstruction reproduced the size and dispatch prefix. An explicit packed
loop exit and separate row-offset calculation reproduced the inner loop shape
and multiply/add sequence, but the packed code used r0 rather than r1, with
remaining instruction differences. Tried local types, declaration/expression
ordering and scoped optimization options. This attempt also tried reversed and negated exit conditions, signed/unsigned
packed-code locals, explicit low-byte locals, extraction order, and assignment
in a while condition. The original loads the packed unit into r1; the closest
reconstruction loads it into r0 (first mismatch at function offset 0x110).
Attempt 2 rebuilt the full renderer as typed C and reproduced all 792 bytes
in size, with 188 of 198 instruction words equal after ignoring call relocation
encodings. The ten differences remain confined to the packed-unit load,
sentinel comparison, byte extraction and flags test: the candidate allocates
the packed unit to r0 while the original allocates it to r1. Tried signed and
unsigned word/halfword locals, byte-sized upper locals, declaration scopes,
separate low-byte and flag locals, direct indexed expressions, explicit
sentinel locals, and loop guards instead of explicit exits. None eliminated
those register differences. The unmatching candidate was removed; the hard-list
status is preserved. No approximate implementation remains.

## func_0205fb0c (64 bytes)

Matched. Saves the state word at +0x44, calls `func_02062948`, then checks the
saved and current values. If either is nonzero, obtains text through the slot
at +0x14 with `Unk0d297c_Unk_0d32f8` and calls `func_0205f7f4` at `(0, 0)`.
Evidence: loads, slot address calculation and argument registers in the original
0x0205fb0c–0x0205fb48 instructions. Both checks are required because polling can
change the flag. The callback uses only those two observed state words. The public state view
now pads every other offset; renderer-only fields are not exposed by emitted C.

## Hard list

- `func_0205f7f4`: packed-code scratch register allocation and instruction mismatch.

A human can use `tools/decompme.py` to open scratches for these functions.
No scratch was published. No new assembly or INCLUDE_ASM is necessary: this
repository keeps unmatched code in the original delinked object.

Public-source search references: [pret/pokeplatinum](https://github.com/pret/pokeplatinum) and its [text implementation](https://github.com/pret/pokeplatinum/blob/main/src/text.c). No matching implementation was identified.
