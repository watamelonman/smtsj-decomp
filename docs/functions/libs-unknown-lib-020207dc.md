# lib_020207dc — 2D resource-bank helpers and animation callback functor

This translation unit sits immediately after the ABNK loader in
`sdk_02020744.c` and handles the game's byte-reversed resource tags:
`0x43484152` ("CHAR"), `0x504c5454` ("PLTT") and `0x4345424b` ("CEBK").
The neighboring loaders search those tags and return the bank at block+8; the
functions here index, relocate and reset the resulting banks and animation
state, and wrap the controller tick/bind operations. All thirty-three implemented functions are
100% in objdiff.

## Public source

Checked against [pret/pokediamond at revision
b623abef1b4dfe204ca50aab42447ac00c134290](https://github.com/pret/pokediamond/tree/b623abef1b4dfe204ca50aab42447ac00c134290),
the same revision cited by the neighboring `libs/NitroSDK/sdk_02020744.c`:

- `arm9/asm/NNS_G2D_g2d_ncg_load.s` uses tag `0x43484152` ("CHAR") and defines
  `NNS_G2dUnpackNCG`, byte-identical to `func_02020ab0`.
- `arm9/asm/NNS_G2D_g2d_ncl_load.s` uses tag `0x504C5454` ("PLTT") and defines
  `NNS_G2dUnpackNCL`, byte-identical to `func_02020afc`.
- `arm9/asm/NNS_G2D_g2d_nob_load.s` uses tag `0x4345424B` ("CEBK") and defines
  `UnPackExtendedData_`, which adds 8 and tail-calls; `func_02020964` has the
  same +8 forwarding form.
- `arm9/asm/NNS_G2D_g2d_animation.s` defines `NNS_G2dInitAnimCallBackFunctor`,
  byte-identical to `func_02020f04`.
- The same file defines `NNS_G2dBindAnimCtrl` (store at +0x18 then tail-call
  reset) and `NNS_G2dSetAnimCtrlCurrentFrame` (clear the accumulated time when
  the frame select succeeds). `func_02020f7c` and `func_02020ea8` reproduce
  those schedules; this game's controller places the fields four bytes later
  (+0x1c resource, +0x10 accumulated time).
- The controller tick (`func_02020cf4`, still delinked) matches
  `NNS_G2dTickAnimCtrl` in the same file. `func_0202122c` is the game's
  tick-then-refresh wrapper around it.

The original link symbols are retained because symbols are human-owned; the
comments and type names above follow the cited public semantics.

| Original symbol | Public identity | Contract | Result |
| --- | --- | --- | --- |
| `func_0202092c` | — | Return the 16-byte entry selected by `index`, or null when the u16 limit at +0 is not greater than the index. The entry array at +4 stays provider-owned. | 100% |
| `func_02020964` | `UnPackExtendedData_` (+8 forwarding form) | Relocate the self-relative offset table of the bank embedded at block+8 by forwarding it to `func_02020b54`. Evidence: the CEBK loader `func_02020974` makes the same +8 adjustment before unpacking. | 100% |
| `func_02020ab0` | `NNS_G2dUnpackNCG` | Add the bank address to the self-relative word at +0x14, converting the "CHAR" bank pointer to an absolute address. Evidence: `func_02020a74` returns block+8 and passes it here. | 100% |
| `func_02020afc` | `NNS_G2dUnpackNCL` | Add the bank address to the self-relative word at +0xc, converting the "PLTT" bank pointer to an absolute address. Evidence: `func_02020ac0` returns block+8 and passes it here. | 100% |
| `func_02020f7c` | `NNS_G2dBindAnimCtrl` | Store the new animation resource at +0x1c, then tail-call `func_02020f1c`, which restarts the frame cursor and tail-calls `func_02020cf4`. Return that int status to the caller. | 100% |
| `func_020210b0` | — | Store the active entry at +0, then tail-call `func_020210c0`, which clears the 0x18-byte frame range at +4 and installs two 0x1000 limits. | 100% |
| `func_02020f04` | `NNS_G2dInitAnimCallBackFunctor` | Clear the callback functor: three words at +0/+4/+8 and the u16 state at +0xc. | 100% |
| `func_02020ce8` | — | Read the active animation state through the handle: load the pointer at +4, then its first word. | 100% |
| `func_02020944` | — | Return the address just past the entry table: `entries + count*16` when flag bit 0 at +2 is set, else `entries + count*8`. `func_020209d8` uses this as the per-entry relocation base. | 100% |
| `func_02020ea8` | `NNS_G2dSetAnimCtrlCurrentFrame` | Select animation `index` through `func_02020cb0`; on success clear the accumulated frame time at +0x10 and return the status. | 100% |
| `func_02021070` | — | While the frame state at controller+0x3c has state 1, set the 0x4 flag and store the u16 argument at +0x10. | 100% |
| `func_02021090` | — | While the frame state has state 1, set the 0x2 flag and store the two word arguments at +4/+8 with one `stmib`. | 100% |
| `func_02021214` | `NNS_G2dBindAnimCtrl` wrapper | Bind the resource with `func_02020f7c`, then refresh the controller through `func_020210e8`. | 100% |
| `func_0202122c` | `NNS_G2dTickAnimCtrl` wrapper | Advance the controller by `delta` through `func_02020cf4` and refresh it through `func_020210e8` only when the tick moved. | 100% |
| `func_0202124c` | `NNS_G2dSetAnimCtrlCurrentFrame` wrapper | Select animation `index` through `func_02020ea8` and refresh it through `func_020210e8` only on success. | 100% |
| `func_020215f0` | — | Return the 48-byte callback record selected by `index` from the array at `data_02156d1c+8`; `func_02021608` fills its +0x24/+0x28/+0x2c slots. | 100% |

| `func_0202126c` | — | Restart through `func_02020f1c`, enable the controller at +12, then refresh through `func_020210e8`. | 100% |
| `func_0202104c` | — | In state 1, set flag 8 before writing the two halfwords at +12/+14. Other states leave the borrowed frame state untouched. | 100% |
| `func_02021608` | — | Look up the 48-byte callback record, reset its slot at +36 to -1, and store the two caller-supplied words at +40/+44. | 100% |
| `func_020209b0` | `NNS_G2dGetCellDataByIdx` variant | Reject indices at or above the u16 count; return an entry with stride 16 when flag bit 0 is set, otherwise stride 8. The public nob loader uses the same bank layout. | 100% |
| `func_020210c0` | — | Fill the 24 bytes at frame state +4 with zero through the existing fill provider, then install Q12 identity values (4096) at +4/+8. | 100% |
| `func_02020cb0` | `NNS_G2dSetAnimCtrlCurrentFrame` | Reject indices outside the selected sequence's count at +0; use the frame array at sequence +12 with stride 8. Always update controller +0 on success; update +4 only for a nonzero frame duration at frame +4. Return success independently of duration. | 100% |
| `func_02020974` | `NNS_G2dGetUnpackedCellBank` | Find the CEBK block (0x4345424b), relocate its bank at +8, and return that borrowed bank. Missing blocks clear the output and return zero. | 100% |
| `func_02020a74` | `NNS_G2dGetUnpackedCharacterData` | Find the CHAR block (0x43484152), unpack its bank at +8, and return that borrowed bank. Missing blocks clear the output and return zero. | 100% |

The `Unk02020b54Bank` layout follows the only callee that reads it:
`ldrh [r0]` gives the u16 count at +0 and `ldr [r0,#4]` gives the self-relative
offset table at +4, so the type is `{ u16 count; u16 reserved; u32 offsetTable; }`.
The callback functor keeps reserved field names because only the four cleared
slots are evidenced.

The indexed bank shares its `{ u16 count; u16 flags; void *entries; }` layout
with `func_0202092c`/`func_02020944`; bit 0 of the flag selects the 16-byte or
8-byte entry stride. The frame state at controller+0x3c is typed as
`{ u32 state; u32 limit0; u32 limit1; u16 field0c; u16 field0e; u16 field10;
u16 flags; u32 reserved14[2]; }`, covering every slot the state setters touch
while leaving the reset limits from `func_020210c0` named. The 48-byte callback
record keeps +0x24/+0x28/+0x2c as `slot`/`argument0`/`argument1` because those
are the only slots `func_02021608` writes.

All functions are plain ARM code compiled with the configured MWCC
2.0/sp1p5. The bounds and state-setter idioms needed the original comparison
and store order (`bank->count > index` rather than `index >= bank->count`, and
the flag update before the value store) to reproduce the original instruction
schedule; no inline assembly is used.
The TU remains linked from its delinked object until a human marks it complete.

## Hard list

The four M2-T648 functions listed below remain delinked.

M2-T646 source comparison used the pinned public
[NNS_G2D_g2d_ncg_load.s](https://github.com/pret/pokediamond/blob/b623abef1b4dfe204ca50aab42447ac00c134290/arm9/asm/NNS_G2D_g2d_ncg_load.s)
and
[NNS_G2D_g2d_nob_load.s](https://github.com/pret/pokediamond/blob/b623abef1b4dfe204ca50aab42447ac00c134290/arm9/asm/NNS_G2D_g2d_nob_load.s).
The former has the same CHAR tag, block+8 adjustment, failure output clearing
and unpack call; the latter confirms the CEBK loader and cell bank layout.
The local original instructions establish the exact variable-stride lookup
and frame-controller offsets. All eight M2-T646 functions also pass standalone
instruction/relocation comparison; no additional tests are required by this card.

## M2-T647

Compared the public pokediamond `NNS_G2D_g2d_animation.s` at the pinned
revision above (reset and initialization routines) before reconstruction.
Original instructions establish the additional direction word at +8, Q12
speed at +20, cell-bank extensions at +12/+20 and cache destinations.
All eight functions pass instruction/relocation comparison and objdiff at 100%.

| Original symbol | Behavior and evidence | Result |
| --- | --- | --- |
| `func_02020ac0` | PLTT unpack loader, parallel to public NNS_G2dGetUnpackedPaletteData; tag 0x504c5454 and bank +8. Missing blocks clear output. | 100% |
| `func_020211d8` | Store borrowed cells at +52, reset index +56 to -1, initialize inline state +60 and controller, then bind resource. | 100% |
| `func_02020ec4` | NNS_G2dInitAnimCtrl pattern: clear callback at +32 and controller fields; enable playback and set speed to Q12 one. Caller supplies storage including the callback. | 100% |
| `func_02020b0c` | Walk the binary header's u16 block count from its u16 header size; compare signatures and advance by each block size, returning null if absent. | 100% |
| `func_02020b54` | Relocate +4 table and each table offset relative to bank; u16 loop matches original count width. Must be called exactly once. | 100% |
| `func_02020f1c` | NNS_G2dResetAnimCtrlState pattern: XOR positive speed with reverse flag, select start or last frame, reset time and tick by zero. | 100% |
| `func_020209d8` | Relocate entries, their content relative to the end of the entry table, and optional transfer/extended banks. Original +12/+20 tests preserve absent extensions. | 100% |
| `func_02020f8c` | Fill three provider cache groups: 1024 bytes with word 192, 256 and 64 bytes with word 65535. Destinations and sizes follow original literal loads. | 100% |

At completion of M2-T647 the hard list was empty. No additional tests were required by that card;
matching checks verify exact code generation, and checksum verifies the image.

## M2-T648

Reviewed the pinned public `NNS_G2D_g2d_animation.s` before reconstruction.
Its mode selection, callback functor and reset behavior support the playback
interpretation. The game's extra direction word shifts later controller fields
by four bytes relative to that public version. Original addresses remain the
link names because symbol configuration is human-owned.

| Original symbol | Behavior and evidence | Result |
| --- | --- | --- |
| `func_02020b9c` | Resolve the controller mode override at +24, otherwise use sequence +8. Modes 3/4 toggle direction; at the lower boundary they invoke callback type 1, then restart modes 2/4 or disable other modes. Other modes perform the same callback/restart policy immediately. Finally clamp the cursor to the frame array through its last entry. Original loads establish callback argument +36, function +40 and elapsed time +16. Callback storage is borrowed. | 100% |
| `func_020207dc` | Relocate animation bank arrays at +4/+8/+12, sequence frame pointers and frame content pointers; optionally relocate the extended bank at +20 and its nested arrays. Original loops use u16 sequence/frame indices and word-sized extended indices. | Hard: left delinked |
| `func_02020cf4` | Advance Q12 elapsed time using rounded signed speed multiplication and the absolute-value provider; step frames by speed/direction, handle boundaries, update active nonzero-duration frame and invoke selected-frame/every-frame callbacks. Original reads establish all offsets. | Hard: left delinked |
| `func_020210e8` | Refresh the selected cell and inline transform from active frame content; sequence format byte selects translation versus scale/rotation/translation. Optional transfer entries feed the registered callback record. Original +48/+52/+56/+60 accesses establish the cell-animation layout. | Hard: left delinked |
| `func_0202128c` | Copy six-byte cell OAM entries into eight-byte destination entries, bounded by cell count; optionally transform signed sprite coordinates, update affine mode/index and add translation, rounding Q12 results back into packed coordinates. Original masks, table lookups and signed multiply-accumulate instructions establish this behavior. | Hard: left delinked |

### Hard list and reconstruction notes

- `func_020207dc`: reconstructed both relocation stages. The initial candidate
  compiled to 328 versus 336 bytes. Explicit byte offsets restored the extended
  inner loop's shape, but pointer arithmetic and register allocation still
  differed. Pointer-versus-integer content views and an inline extended helper
  did not produce an exact match.
- `func_02020cf4`: reconstructed signed Q12 ticking, direction and boundary
  checks, callback dispatch and the enabled/time loop condition. The closest
  candidate was 432 versus 436 bytes; inline helper variants still differed in
  boundary-check register allocation and callback-type reload scheduling.
- `func_020210e8`: reconstructed cell lookup, format dispatch, transform setters
  and transfer record update. Candidates compiled to 208–244 bytes depending
  on conditional lowering; materialized boolean checks and the final index
  reload did not simultaneously match. No candidate was retained.
- `func_0202128c`: inspected all original instructions and identified packed OAM
  fields, signed coordinate extraction, shape/size table addressing, affine
  center correction and Q12 rounding. The aliased temporary-vector multiply
  schedule and packed attribute updates still require reconstruction; no C
  implementation is claimed.

These four functions are candidates for human-created decomp.me scratches via
`tools/decompme.py`. They remain supplied by the original delinked object; no
assembly, code bytes, or approximate implementations were added.
