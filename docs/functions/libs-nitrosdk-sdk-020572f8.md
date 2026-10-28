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
| `func_02057660` | Multiplies the first argument by 184 (the record stride), adds 0x02168524 and stores the second argument at +0x9c. One caller passes the fixed pair (2, 0); the function itself does not bound the index. | 100% |
| `func_02057748` | Calls func_020576e8, adds 0x54 to the returned record and forwards `(record + 0x54, argument)` to func_020087f8, the fixed 48-byte copy. The argument is therefore a caller-owned 48-byte destination. | 100% |
| `func_02057dc0` | Literal-load return of 0x02168b24; the neighbouring helpers use that address as the display state block. | 100% |
| `func_02057dcc` | Stores the four arguments with `stmib`, which writes them to +4, +8, +12 and +16 of 0x02168b24. | 100% |
| `func_02057ddc` | Stores one argument to +16, +12, +8 and +4 of 0x02168b24, in that order. Callers use it with 0xff/-1 to reset the rectangle set by func_02057dcc. | 100% |
| `func_02057e18` | Compares the argument with 31, selects 31 with `movhi` when it is larger (unsigned comparison), then stores the byte at +0x55 of 0x02168b24. Callers reset with 31 and pass scaled values 1..30. | 100% |

No hard-list entries: all eight functions match at 100%.

## Notes

The shared blocks are kept as byte arrays because only individual fields are
touched here and the neighbouring display helpers live in other translation
units. `func_02057ddc` keeps the original descending store order explicitly;
worth noting because writing the fields in ascending order would let mwcc merge
them into `stmib` and change the bytes. `func_02057dcc` relies on mwcc's own
`stmib` merge for four consecutive ascending stores.

No assembly stub is added: incomplete TUs link from their original delinks.
