# lib_0204f064 — record submission helpers

These seventeen functions retain their existing `func_` symbols because symbol renames
require edits to human-owned configuration. The instructions establish record
construction and queue submission, but do not establish higher-level command names.

A first-pass public-source search of pret/pokeplatinum and NitroSDK-related code
found no matching implementation. Reconstruction therefore uses the original ARM
instructions and the already matched provider at `func_0204951c`, which copies a
56-byte record and rejects appends when its 256-entry array is full. This is not
sufficient evidence to assign the unit to a particular public SDK.

The caller-owned `Unk04f064Record` is 56 bytes, with words at +0, +4, +8, +c and
an enabled byte at +0x10. Submission copies the record before returning. The
payload starts at +0x14 and occupies 36 bytes; +0x11 is an optional flag. All
bytes are zeroed by the initializer before command-specific stores.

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

## M2-T334 additions

A further public-source search for the unit address and NitroSDK queue records
found no corresponding public implementation. The delinked ARM instructions
remain the evidence for these neutral names and typed payload views.

| Function | Instruction-established behavior | Match |
| --- | --- | --- |
| `func_0204f108` | Type 4; zero base arguments, entry pointer at +0x14, argument at +0x18, extra at +0x1c. | 100% |
| `func_0204f188` | Type 2; duplicated ID, bounded 32-byte formatting through 02013c14 and format 02143474, code halfword at +0x34, boolean byte at +0x10. | 100% |
| `func_0204f1f8` | Type 13; copies two halfword pairs from caller storage into +0x14..+0x1a. | 100% |
| `func_0204f304` | Type 3; base arguments 65536, low payload nibble 8, three payload argument words. | 100% |
| `func_0204f364` | Type 5; duplicates ID, explicitly stores it again at +8, and writes argument at +0x14. | 100% |
| `func_0204f3a4` | Type 6; conditionally clears +0x10 and sets +0x11, submits then applies ID through 0204f064. | 100% |
| `func_0204f400` | Type 10; nonzero payload follows submission with 0204f24c(value, id, payload, 1, 0, 1). | 100% |
| `func_0204f4d0` | Type 15; base arguments 65536, payload word and low bytes at +0x18/+0x19. | 100% |

Pair assignment in 0204f1f8 preserves the original paired halfword loads and
stores. The payload view in 0204f108 preserves its multi-register store.
These are storage views within the existing queue boundary, with no new provider
or ownership contract. No M2-T334 functions remain on the hard list.

## M2-T335 addition

A public-source search for the address and NitroSDK record helpers found no
matching source. The original ARM instructions establish the behavior below;
the existing neutral symbol is retained.

| Function | Instruction-established behavior | Match |
| --- | --- | --- |
| `func_0204f24c` | Returns if ID lookup 02044ec4 fails; repeats the lookup and rejects category 2 (ID bits 16..23) when 0204a9ec succeeds. Otherwise constructs type 3 with duplicated ID, argument at +0x18, selector in bits 0..3, flags in bits 4..7 and enabled in bit 8 of +0x14, then submits. | 100% |

The repeated lookup and narrowing of the three packed fields preserve the
original calls and stores. The typed payload view stays within the existing
56-byte record boundary and changes no ownership contract. All seventeen
functions in the unit score 100% in objdiff. No M2-T335 hard functions remain.
