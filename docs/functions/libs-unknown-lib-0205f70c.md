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

Matched (792 bytes). Parses 16-bit text into provider calls at 0x0205f83c:
0x8001 resets column/x and advances the row, 0x8002 clears +0x3c and sets mode 2,
0x8003 changes the color (falling back to the default), and 0x8004 skips its
argument. Ordinary glyphs call `func_02061ae4`, `func_02061970` and
`func_0205f718`; units between 0xffff and 0xfffe unpack a low byte then an
optional high byte. Drawing updates +0x40 and stops when the signed row/column
limits at +0x37/+0x38 are reached. The packed loop reuses one local first for
the low-byte code and then for the row offset; that reuse is what places the
loaded packed unit in r1 and yields byte-identical instructions. Direct
instruction comparison and objdiff both verify the complete function.

## func_0205fb0c (64 bytes)

Matched. Saves the state word at +0x44, calls `func_02062948`, then checks the
saved and current values. If either is nonzero, obtains text through the slot
at +0x14 with `Unk0d297c_Unk_0d32f8` and calls `func_0205f7f4` at `(0, 0)`.
Evidence: loads, slot address calculation and argument registers in the original
0x0205fb0c–0x0205fb48 instructions. Both checks are required because polling can
change the flag. The callback uses only those two observed state words. The
public state view covers every borrowed field used by the renderer and callback.

## Hard list

None.

Public-source search references: [pret/pokeplatinum](https://github.com/pret/pokeplatinum) and its [text implementation](https://github.com/pret/pokeplatinum/blob/main/src/text.c). No matching implementation was identified.
