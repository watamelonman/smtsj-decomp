# sdk_020572f8

Public-source lookup: checked the reconstructed NitroSDK 4.2 sources
(ntrtwl/NitroSDK, the subproject pinned by pret/pokeplatinum) and the NNS G3D
sources (ntrtwl/NitroSystem) for this record layout - 184-byte records at
0x02168524, a four-word rectangle at +4..+16 of 0x02168b24 and the clamp-to-31
byte at +0x55. The GX/G3X and G3D state files do not contain an implementation
with the same contract, so no public name was adopted. The split's NitroSDK
directory alone does not prove SDK provenance.
Existing `func_` symbols are retained because symbol configuration is human-owned.
All contracts below come from the original ARM instructions.

| Function | Evidence and contract | Result |
| --- | --- | --- |
| `func_02057524` | Loads the 0x0215f05c literal and stores the low byte of the argument at +0x12. Callers pass 0, 4, 6 and 0xff, and the memset-style reset path in func_02057534 passes all ones; there is no range check. | 100% |
| `func_02057534` | Literal-load tail call (`bx ip`) to func_02057524 with r0 = 0xffffffff. Returns nothing. | 100% |
| `func_020575f0` | Multiplies the index by 184 (the record stride), adds 0x02168524, stores the second and third arguments at +0xa4 and +0xa8, then compares the signed byte at +0x11 of 0x0215f05c with the index and clears that selection byte to -1 on equality. The index is not bounded here. Writing the clear through a signed byte makes mwcc emit the original `subeq r0, r3, #0xb9`; an unsigned store gives `moveq r0, #0xff`. See DEC-537. | 100% |
| `func_02057628` | Same record-selection clear as func_020575f0, but writes the second and third arguments to +0xac and +0xb0 of the record. | 100% |
| `func_02057660` | Multiplies the first argument by 184 (the record stride), adds 0x02168524 and stores the second argument at +0x9c. One caller passes the fixed pair (2, 0); the function itself does not bound the index. | 100% |
| `func_02057748` | Calls func_020576e8, adds 0x54 to the returned record and forwards `(record + 0x54, argument)` to func_020087f8, the fixed 48-byte copy. The argument is therefore a caller-owned 48-byte destination. | 100% |
| `func_020577c0` | Packs b, g, r, a as bytes 0..3 of one word and stores it at 0x02168b04[index]. The fifth argument is read with `ldrb`, so it is a byte; the index is not bounded. | 100% |
| `func_02057830` | Returns immediately unless the argument is zero, then calls func_020041b8(0, 0, 3, 0). That neighbour clears the GX fog register fields (see sdk_02003e3c.c), so the zero path disables fog. | 100% |
| `func_0205789c` | Calls func_02057dc0, writes 0x60030000 to 0x040004a8, then writes state word 0 with bits 7-6 set, byte +0x54 in bits 24..31 and byte +0x55 in bits 16..23 to 0x040004a4. The locals are assigned low/high in the original order to keep the r1/r2/r3 split (DEC-537). | 100% |
| `func_02057d94` | Clears state word 0 and byte +0x54, sets byte +0x55 to 31, then calls func_02057df8 (rectangle reset) and func_02058090 (neighbouring display reset in sdk_020580ec.c). | 100% |
| `func_02057dc0` | Literal-load return of 0x02168b24; the neighbouring helpers use that address as the display state block. | 100% |
| `func_02057dcc` | Stores the four arguments with `stmib`, which writes them to +4, +8, +12 and +16 of 0x02168b24. | 100% |
| `func_02057ddc` | Stores one argument to +16, +12, +8 and +4 of 0x02168b24, in that order. Callers use it with 0xff/-1 to reset the rectangle set by func_02057dcc. | 100% |
| `func_02057df8` | Stores 0xffffffff to +16, +12, +8 and +4 of 0x02168b24. It is the fixed-value form of func_02057ddc, but a separate entry point: the original has no call. | 100% |
| `func_02057e18` | Compares the argument with 31, selects 31 with `movhi` when it is larger (unsigned comparison), then stores the byte at +0x55 of 0x02168b24. Callers reset with 31 and pass scaled values 1..30. | 100% |
| `func_02057e30` | Unsigned clamp to 63 (`movhi`), store in state byte +0x54, then set table[value] to 1. The table is the state block's +0x14 byte array, symbolized as 0x02168b38; assigning the table local after the first store keeps the original literal load after the `strb`, and the delinker resolves the +0x14 addend to data_02168b38 (DEC-537). | 100% |

No hard-list entries: all sixteen functions listed above match at 100%.

## Notes

The shared blocks are kept as byte arrays because only individual fields are
touched here and the neighbouring display helpers live in other translation
units. `func_02057ddc` keeps the original descending store order explicitly;
worth noting because writing the fields in ascending order would let mwcc merge
them into `stmib` and change the bytes. `func_02057dcc` relies on mwcc's own
`stmib` merge for four consecutive ascending stores.

The byte table used by `func_02057e30` starts at +0x14 of the display state, so
its first entry overlaps the state block: 0x02168b38 = 0x02168b24 + 0x14. The C
keeps the state base and lets the delinker symbolize the +0x14 literal addend.

No assembly stub is added: incomplete TUs link from their original delinks.

## M2-T637

The reconstructed NitroSDK [matrix routines](https://github.com/ntrtwl/NitroSDK/blob/main/libraries/fx/src/fx_mtx43.c)
and [G3X fog controls](https://github.com/ntrtwl/NitroSDK/blob/main/libraries/gx/src/g3x.c)
support the primitive operations. The wrappers also use local display state.
The calls in `src/game/unit_020372ac.c` establish the color packing and rectangle arguments.

| Function | Observed contract | Project objdiff |
| --- | --- | --- |
| `func_020572f8` | Uses position, target and up at words 0, 3 and 6. Loads the look-at matrix at word 9 and writes its inverse at word 21, using identity on failure. | 100% |
| `func_02057494` | Clears the cache flag, copies two three-word vectors to 0x021683dc and 0x021683e8, then calls 0x02057408. The second address is the array base plus 12. | 100% |
| `func_020574d4` | Dispatches a signed override other than -1. Otherwise loads 0x0216846c only when the flag differs from one. | 100% |
| `func_020575ac` | Writes four words at +0x84 through +0x90 of an unchecked 184-byte record and clears a matching selection. | 100% |
| `func_02057764` | Enables fog with slope 3 and the supplied offset. Mode one generates the linear table, other modes use the table populated by 0x020577c0. Applies color last. See DEC-011 for callee order. | 100% |
| `func_020577e0` | Fills eight words at 0x02168ae4 with successive density bytes spaced four apart. | 100% |
| `func_02057854` | Truncates each of the top three color bytes to five bits and writes RGB555 with alpha at bit 16 to 0x04000358. | 100% |
| `func_02057d54` | Sets four equal values around a call to 0x02057b50 and resets them to all ones afterwards. | 100% |

## M2-T638

Public-source lookup: the reconstructed NitroSDK matrix/projection providers already
used by this tree (`sdk_02003e3c.c`, `sdk_02052b58.c`) establish the callee contracts,
but no public NitroSDK, NitroSystem or MSL source was found for these wrappers. The
contracts below come from the original ARM instructions and the existing callers
(`src/CaveArea.c`, `libs/unknown/lib_0204915c.c`, `src/game/unit_020946e0.c`).

| Function | Observed contract | Project objdiff |
| --- | --- | --- |
| `func_02057354` | Builds an orthographic projection from the record's +0x84..+0x90 offsets and +0xa4..+0xb0 rectangle words, using 0x64000 as the fixed Q12 depth scale, then selects the record as the view matrix and writes its +0x9c/+0xa0 word pair through func_02052b7c. | 100% |
| `func_02057408` | Returns when the display state is already mode two. Otherwise rebuilds the default perspective projection from data_021683c8, selects data_021683dc as the view matrix and sets mode two. | 100% |
| `func_02057544` | Returns early only when mode three already selects the same index. Applies the record's projection, optionally copies the 48 bytes at +0x24 to the caller's destination and records mode three with the index. | 100% |
| `func_02057678` | Reads the signed scales at +0xb4/+0xb6 of the selected record, flips x/y for a negative scale, converts them to Q12 and right-shifts by the scale magnitude before storing them through func_020575f0. | 100% |
| `func_020576e8` | Selects the default record in mode one, the vector block in mode two or the fallback, and the indexed 184-byte record in mode three. | 100% |
| `func_020578d8` | Derives the display-control mode from the entry count (four selects one, larger counts select three, otherwise zero), writes each twenty-byte entry's RGB555 color and three halfword endpoint values, then clears the second control word. | 100% |
| `func_02058090` | Clears the 64-byte flag table at +0x14, the words at +0x58/+0xfc and the eight twelve-byte entries at +0x5c, moving each entry's +0x5f byte to +0x60 before clearing it. | 100% |
| `func_02057e58` | Stores `first` and the inclusive end `first + count - 1` in the start/end bytes of the indexed twelve-byte entry at data_02168b80 (+0x5c of the display state), then sets `count` bytes of the +0x14 flag table to one starting at `first`. No bounds checks. | 100% |

No new optimizer pragmas were needed for this group.

`func_02057e58` note: the entries are typed as a `DisplayRange` array at
data_02168b80. Indexing a global struct array makes mwcc fold the `.end` offset
into its own literal (the delinker names it data_02168b81). Both stores then
target one object, so mwcc keeps them in source order. Two separate `u8` arrays
(data_02168b80/data_02168b81) let the scheduler hoist the end store and only
reached 88.96%.

No hard-list entries for this group.

## M2-T639

The public [NitroSDK immediate geometry commands](https://github.com/ntrtwl/NitroSDK/blob/main/include/nitro/gx/g3imm.h)
identify the geometry ports. The surrounding color, layer and range policies
come from the original instructions and adjacent functions in this unit.

| Symbol | Evidence and contract | Match |
| --- | --- | --- |
| `func_0205798c` | Starts quads at 0x04000500. Each 20-byte vertex supplies RGB555 from its upper color bytes, a packed texture pair at 0x04000488 and three signed ten-bit coordinates at 0x04000490. A zero third argument sends only the first color. | 100% |
| `func_02057b50` | Uses the four colors at +4 through +16, constructs a centered Q12 unit quad and translates and scales it to pixel bounds. The layer providers supply integer depth and an optional rounded 0.05-unit increment per step. Calls `func_020578d8` before popping the matrix. | 100% |
| `func_02057eb8` | Selects an inclusive range from the table written by `func_02057e58`, ignoring entries with a zero end. Saves the 64 flags on first selection. A negative index records peak demand and restores the saved flags if active. | 100% |
| `func_02057fd8` | Scans the 64 flags and marks the first free ID, also writing +0x54. Exhaustion increments the global or range overflow word and returns 63. The caller in `src/game/unit_020c855c.c` consumes three return values. | 100% |
