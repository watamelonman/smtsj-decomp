# game/unit_020fd5a4 — M1-T324 / M1-T325

All eight card functions match at 100% with the configured mwccarm toolchain.
The local struct is a borrowed view of the accessed work fields; no allocation
or full object size is inferred. Neutral names are retained because the assembly
establishes operations but does not establish their higher-level purpose.

| Function | Contract and evidence from original ARM code |
| --- | --- |
| `Unk0fd5a4_Unk_0fd5a4` | Accepts a writable resource slot; passes its non-null value to `0205ddb4`, clears it, calls `0205bb68` twice, and clears `data_02176e1c` (020fd5a8–020fd5d4). |
| `func_020fd5e0` | Advances signed coordinates at +8/+12 using deltas at +16/+20. Negative movement clamps to the first two bounds; positive movement clamps to the last two. Reaching a bound clears that delta (020fd5e4–020fd684). |
| `func_020fd68c` | Increments the signed counter at +32 and resets it at 65535; a nonzero `020e666c(0x700)` result latches +40 to one. Calls the movement helper with bounds -81, 0, 0, 0 (020fd698–020fd6dc). |
| `Unk0fd5a4_Unk_0fd6ec` | Calls `020fd71c` unless the state at +44 equals zero (020fd6f0–020fd6fc). |
| `Unk0fd5a4_Unk_0fd704` | Calls `020fd71c` unless the state at +44 equals one (020fd708–020fd714). |
| `func_020fd71c` | Brackets mode dispatch with `0fd9b4`/`0fd9dc`. Mode +28 selects fixed setup triples (1,40,10), (2,48,10), (0,5,10), or the no-argument `02057fd8`; each valid mode invokes `020fd7d8`. Other modes only execute the bracketing calls (020fd724–020fd7d0). |
| `Unk0fd5a4_Unk_0fd9b4` | Establishes settings through `020580ec(0)`, `02057e18(31)`, `02057ddc(-1)`, and `02057524(4)` (020fd9b8–020fd9d4). |
| `Unk0fd5a4_Unk_0fd9dc` | Restores selector -1 with `02057eb8`, then calls `020572d8` (020fd9e0–020fd9e8). |

The dispatcher initially emitted an extra argument load for `02057fd8`.
Its existing declarations/callers in `src/UniteEvent.c` confirm the no-argument
contract; correcting the prototype removes that instruction and matches exactly.

## M1-T325

| Function | Contract and evidence from original ARM code |
| --- | --- |
| `func_020fd7d8` | Borrows the same work view. The low byte returned by `03fa28` is adjusted by eight with byte wrapping; that frame and `24 - abs(8 - frame)` are submitted through `0205de40`. Modes 0/1 also submit frame 25 on layer 12. A nonzero flag at +40 enables frame 0 on layer 14 and the paired frames on layer 15. Coordinates add +8/+48 and +12/+52. The first paired frame's alpha uses the signed counter at +32, fixed-point sine data at `0212629c`, amplitude 40 and baseline 60, divided by 100 (020fd7d8–020fd9b0). No ownership transfer is inferred. |

## Hard list

- `func_020fd7d8` (M1-T325, 476 bytes): left undefined in C so the original
  delinked object remains in use. A readable candidate reproduced every executable
  instruction using a byte-sized seed, a signed frame index, a separate signed
  table index, and an inline absolute-value helper. With an external sine-table
  declaration, objdiff reached 99.9916%; the sole difference was a relocation on
  the table literal, which the original stores as raw `0x0212629c`. Using that
  literal as a typed pointer removed the relocation but swapped the base/index
  operands of one `ldrsh`, yielding 99.91597%. Tested expression forms, temporary
  types, declaration/computation order, and inline table-access helpers did not
  remove this difference. The unmatched candidate was removed, as required by
  the card. A human can open a scratch with `tools/decompme.py` to investigate
  the original table declaration and address-generation pattern.

## M1-T325 attempt 2 — unresolved

The review's blocking issue remains unresolved; this card is **not complete**.
A rebuilt candidate reaches 99.91597%, with exactly one executable instruction
mismatch: the original uses `ldrsh r1, [r0, r1]`, while the candidate uses
`ldrsh r1, [r1, r0]`. Both compute the same effective address, but instruction
identity is required. All other instructions and literal values match.

Separating the signed brightness calculation from its unsigned float conversion
reproduces the original register allocation. A switch with shared cases 0 and 1
reproduces the mode comparisons. An external array fixes the load operand order
but introduces an ABS32 relocation that the original table literal lacks.
Additional trials covered index widths and signedness, array-of-pair types,
pointer arithmetic, volatile pointees, inline lookup helpers, register hints,
expression and declaration ordering, and compiler optimization levels. None
produced 100%. Metrowerks absolute-address declarations also fold to the same
constant-pointer load; declaring the address after the function leaves an
unresolved external reference and is not a solution.

## M1-T325 attempt 3 — root cause is a missing relocation (infra)

The 32 bytes at `0x0212629c` hold NitroSDK-style sin/cos pairs (0,4096; 6,4096;
13,4096; 19,4096 ...), so the original source almost certainly indexed an
external table symbol. That form compiles to exactly the ROM instruction
`ldrsh r1, [r0, r1]`. But `config/arm9/symbols.txt` has no symbol at that
address, and `config/arm9/relocs.txt` has no relocation for any of the
**28** literal-pool words in ARM9 that equal `0x0212629c` (this function's is
at `0x020fd9ac`; others are in 02035edc, 02036c48, 0205eb78, 020fde4c,
020fe004, 0210bc2c, 02120bd4, ...). None of those functions is matched yet.
With no relocation in the target, only a constant pointer avoids a relocation
diff. mwcc folds every constant-pointer spelling into `index + const` and
emits `ldrsh r1, [r1, r0]`. Attempt 3 tried about 35 more spellings: commuted
subscripts, integer and `u8 *` arithmetic, `u32 *`/pair/array-pointer casts,
an offset base (`0x02126000 + 0x14e`), file-scope `static`/non-static const
pointers, an enum constant, a block-local pointer, and split statements. Each
either kept the swapped operands or changed size.

Fix needed (protected files, human only): add a data symbol at
`0x0212629c` (e.g. `FX_SinCosTable_` or `data_0212629c`) to `symbols.txt` and
`kind:load to:0x0212629c` relocations for the 28 literal words to `relocs.txt`.
After that, the candidate below with `extern const s16 data_0212629c[];` and
`data_0212629c[index * 2]` should reach 100%. The earlier extern-array trial
differed only by that relocation.

The candidate below is retained for a human scratch investigation. It is not
compiled or claimed as matching. The production declaration remains, per the
card's rule to leave out unmatched functions. No acceptance change was obtained.

```c
extern int Unk03e43c_Unk_03fa28(void);
extern void func_0205de40(s32 kind, void *resource, s32 frame, s32 x, s32 y,
                         float scaleX, float scaleY, s32 rotation, float alpha, s32 layer);



/** Absolute distance supports the mirrored frame pair used by 020fd7d8. */
static inline s32 frameAbs(s32 value)
{
    return value < 0 ? -value : value;
}

/** Submit mode and flag-selected frames; original 020fd7d8 uses work offsets
 * +8/+48 and +12/+52 for coordinates and the counter for sine-driven alpha.
 * The sine table is borrowed from the fixed ARM9 address; no ownership changes.
 */
void func_020fd7d8(Unk0fd5a4Obj *o)
{
    u8 seed = Unk03e43c_Unk_03fa28();
    s32 frame, angle, paired, x, y; s32 index;
    float scale, alpha; s32 brightness;
    if (seed < 8) seed += 8;
    else seed -= 8;
    frame = seed;
    angle = (o->counter * 180 / 80) % 180;
    index = (u16)(((s64)(angle << 12) * 0xb60b60b60bLL + (1LL << 43)) >> 44);
    index >>= 4;
    brightness = ((40 * ((s16 *)0x0212629c)[index * 2]) >> 12) + 60;
    paired = 24 - frameAbs(8 - frame);
    scale = 1.0f;
    x = o->x + o->unk30;
    y = o->y + o->unk34;
    alpha = (float)(u32)brightness / 100.0f;
    switch (o->mode) {
    case 0: case 1:
        func_0205de40(2, o->resource, 25, x, y, scale, scale, 0, 1.0f, 12);
    }
    if (o->flag) {
        func_0205de40(2, o->resource, 0, x, y, scale, scale, 0, 1.0f, 14);
        func_0205de40(2, o->resource, frame, x, y, scale, scale, 0, alpha, 15);
        func_0205de40(2, o->resource, paired, x, y, scale, scale, 0, 1.0f, 15);
    }
}


```
