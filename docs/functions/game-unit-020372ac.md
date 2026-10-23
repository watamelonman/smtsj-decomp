# game/unit_020372ac (M1-T558)

Names remain neutral because call targets and field offsets establish local
behavior but do not establish the surrounding subsystem purpose. All pointers
are borrowed; the routines do not transfer ownership.

## Implemented candidates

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
- `func_020375c4` (1932 bytes): not defined in C. The prior attempt retained
  the original dependency while recovering the wrapper's five-argument call
  contract; its full implementation was not reconstructed. Keep the original
  delink implementation. Human scratch follow-up: `tools/decompme.py`.

This Nintendo DS project retains unmatched routines through the original delink
object rather than PS2-style `INCLUDE_ASM` stubs. No completion flag is changed.
