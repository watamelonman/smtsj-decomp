# game/unit_020372ac (M1-T558)

Names remain neutral because call targets and field offsets establish local
behavior but do not establish the surrounding subsystem purpose. All pointers
are borrowed; the routines do not transfer ownership. The state body passed as
`func_02037d50`'s third argument is borrowed from an `Unk02f2a8State` and is
never standalone storage: the contract is `void func_02037d50(void *cells,
void *work, Unk02f2a8Body *body, void *position, int flag)` at
`include/game/unit_0202f2a8.h:618`, and the caller at
`src/game/unit_0202f2a8.c:1775` passes `&s->body`. This TU reinterprets that
borrowed body through `Unk0372acBodyView` to reach the +0x78 configuration,
the +0x3e0 section map, the +0x3f4 submission work, the +0x408 dimension
resource and the +0x24a4 indexed records; it must not be allocated on its own.

## Verified implementations

The local objdiff report verifies each of the following four definitions at
100%. `func_020375c4` remains undefined in this C file and is listed below.

- `Unk0372ac_Unk_03759c` (40 bytes): visits indices 0 through 127,
  calling `func_02058a90` with the borrowed subobject at +0x24a4. Evidence:
  the original loop bound and address calculation.
- `func_02037514` (136 bytes): submits eight four-byte configuration entries,
  packs three channel bytes into a word, submits the alpha and configuration
  word, and enables the following stage. Evidence: byte loads at +8 onward,
  channel shifts, and calls to 020577c0/02057764/02057830. Requires the
  40-byte configuration at body +0x78. No external channel naming is asserted.
- `func_020372ac` (616 bytes): performs the mode-1 four-band color setup or the
  mode-0 fallback, computes the 20.12 camera scale and resource-relative
  offset, fills the draw packet and submits it. Evidence: the mode tests, the
  four-entry loop at body +0x68 with the same channel shifts as 02037514, the
  256-by-64/128 submissions, and the resource dimensions at +0x28/+0x2a
  reached through body +0x408. The packet is handed to `func_02058f84` with the
  work pointer at body +0x3f4.
- `func_02037d50` (132 bytes): guards position, body, work and the body resource
  at +0x3e0, then performs the setup and submission call sequence. Evidence:
  original conditional loads and ordered calls. The `cells` pointer is
  forwarded without its own guard; its validity is the caller's responsibility.

## Hard list / retained delink implementation

- `func_020375c4` (1932 bytes / 0x78c, 483 ARM instructions): retained from the
  delink object. An attempted typed candidate (rotation by the 0212629c angle
  table, 16-byte list traversal keyed by count at list +0, cell lookup through
  `body +0x3e0`, the three-variant 09a268 state machine, and the per-variant
  draw submission) was discarded: it compiled to 537 instructions, 54 more than
  the target's 483, and measured 53.66% in objdiff. Those figures are from the
  discarded candidate and cannot be regenerated because the candidate was not
  kept. Concrete remaining blockers:
  1. Stack layout: the target frame is 0xd8 bytes with the two vectors at
     +0xc0/+0xcc, the loop matrix at +0x90, the offset vector at +0xb4, the
     final matrix at +0x60 and the final point at +0x84. The candidate compiler
     chose 0xf8 bytes and shifted those slots, which changes hundreds of
     memory operands.
  2. Angle indexing: the target reloads `position +0x18` and recomputes
     `(value % 0x10000) >> 4` for each use. Caching the table index in a local
     shortened the sequence and changed register allocation.
  3. State-machine scheduling: the target's 09a268 per-variant block keeps
     `entry`, `cellrec`, the held value and the variant index in a specific
     register order; the candidate's scoped locals and `s64` rounding
     expressions produced different multiply forms (`smull` vs
     `umull`+correction) and branch layout.
  Per the card's Notes, the function is left out of `src/game/unit_020372ac.c`
  and kept on this hard list so a human can open a `tools/decompme.py` scratch.
  No `complete` flag is changed.

This Nintendo DS project retains unmatched routines through the original delink
object rather than PS2-style `INCLUDE_ASM` stubs.
