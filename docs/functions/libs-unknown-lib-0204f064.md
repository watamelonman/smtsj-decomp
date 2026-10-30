# lib_0204f064 — record submission helpers

These eight functions retain their existing `func_` symbols because symbol renames
require edits to human-owned configuration. The instructions establish record
construction and queue submission, but do not establish higher-level command names.

A first-pass public-source search of pret/pokeplatinum and NitroSDK-related code
found no matching implementation. Reconstruction therefore uses the original ARM
instructions and the already matched provider at `func_0204951c`, which copies a
56-byte record and rejects appends when its 256-entry array is full. This is not
sufficient evidence to assign the unit to a particular public SDK.

The caller-owned `Unk04f064Record` is 56 bytes, with words at +0, +4, +8, +c and
an enabled byte at +0x10. Submission copies the record before returning. The
remaining bytes are zeroed by the initializer; their interpretation is unknown.

| Function | Instruction-established behavior | Match |
| --- | --- | --- |
| `func_0204f064` | Obtains the provider at `Unk044904_Unk_04502c`, passes record +8 to `func_020449c4`, and returns 1. | 100% |
| `func_0204f080` | Obtains the queue at `Unk044904_Unk_044ff4` and returns `func_0204951c`'s copy result. | 100% |
| `func_0204f098` | Tail-forwards the record to `func_0204f080`. | 100% |
| `func_0204f0a4` | Clears 56 bytes, stores arguments two/three/four at +c/+8/+4, and sets byte +0x10 to 1. | 100% |
| `func_0204f0d4` | Builds a stack record with zero argument words, sets +0 to 1 and submits it. | 100% |
| `func_0204f158` | Resolves argument three through `func_02049350` and forwards the resulting pointer to `func_0204f108`. | 100% |
| `func_0204f46c` | Builds a type-7 stack record with argument one at +4 and argument two at both +8/+c, then submits it. | 100% |
| `func_0204f49c` | Builds a type-14 stack record with argument one at +4 and 65536 at both +8/+c, then submits it. | 100% |

Definitions place callers before the small callees to avoid compiler inlining;
this preserves the original separate entry points and calls. The independent
provider wrapper separates the constructors from the forwarding entry point;
all eight functions also score 100% in the generated progress report. No command opcode
meaning is inferred from its numeric value.

## Hard list

None of the eight functions on M2-T333. The other functions in the translation
unit remain supplied by the delink and belong to separate task cards.
