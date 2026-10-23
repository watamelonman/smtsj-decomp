# game/unit_020372ac (M1-T558)

Names remain neutral because call targets and field offsets establish local
behavior but do not establish the surrounding subsystem purpose. All pointers
are borrowed; the routines do not transfer ownership.

## Verified implementations

The local objdiff report verifies each of the following three definitions at
100%. The two hard-list functions below remain undefined in this C file.

- `Unk0372ac_Unk_03759c` (40 bytes): visits indices 0 through 127,
  calling `func_02058a90` with the work subobject at +0x24a4. Evidence:
  the original loop bound and address calculation. Requires a valid work area.
- `func_02037514` (136 bytes): submits eight four-byte configuration entries,
  packs three channel bytes into a word, submits the alpha and configuration
  word, and enables the following stage. Evidence: byte loads at +8 onward,
  channel shifts, and calls to 020577c0/02057764/02057830. Requires a valid
  40-byte configuration. No external channel naming is asserted.
- `func_02037d50` (132 bytes): guards view, work, list, and the work resource
  at +0x3e0, then performs the setup and submission call sequence. Evidence:
  original conditional loads and ordered calls. The cells pointer is forwarded
  without its own guard; its validity is the caller's responsibility.

## Hard list / retained delink implementations

- `func_020372ac` (616 bytes): not defined in C. The prior attempt retained
  this dependency while reconstructing the smaller configuration and submission
  wrappers; a matching typed reconstruction was not completed. Keep the original
  delink implementation. Human scratch follow-up: `tools/decompme.py`.
  Reinspection in attempt 2 identified the mode-1 four-entry color loop at
  work +0x68, three 256-by-64 submissions, and a later resource-dependent
  submission using dimensions at resource +0x28/+0x2a (resource pointer at
  work +0x408). The remaining reconstruction needs the stack descriptor's
  layout, the signed angle arithmetic, and the quotient/remainder call
  contract. No new C candidate was retained without a verified match.
- `func_020375c4` (1932 bytes): not defined in C. The prior attempt retained
  the original dependency while recovering the wrapper's five-argument call
  contract; its full implementation was not reconstructed. Keep the original
  delink implementation. Human scratch follow-up: `tools/decompme.py`.
  Reinspection in attempt 2 identified rounded fixed-point products (64-bit
  multiply, add 0x800, shift 12), angle-table indexing, a 16-byte-stride
  list traversal, and an inner three-entry loop. Calls to
  `Unk02f2a8_GridIndex45` and `Unk0392f8_GetEntry` support grid/entry use,
  but do not establish complete cell, entry, or matrix layouts. Those layouts
  and the signed arithmetic must be recovered before a typed matching
  implementation can replace the original.

This Nintendo DS project retains unmatched routines through the original delink
object rather than PS2-style `INCLUDE_ASM` stubs. No completion flag is changed.
