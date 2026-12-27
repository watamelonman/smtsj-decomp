# game/unit_0212ee24

## func_0212ee24 (0x0212ee24, size 0x4)

`u32 func_0212ee24(MovieAudioState *state)`: the audio block decoder entry for
codec == 1. It takes the channel's `MovieAudioState` and returns how far to
advance the input cursor. Its only recorded caller, `func_0208fe68`
(`libs/NitroSDK/sdk_0208e1f0.c`), sets `source` and `destination` in the state,
then adds the result to `decoder->cursor`. The name stays neutral.

The body is a single tail branch to 0x0212f634, so that routine receives
`state` and its return value goes directly to the caller.

`#pragma interworking off` is needed. With interworking on, the call compiles to
a 12-byte `ldr ip` / `bx ip` veneer; an empty function compiles to `bx lr`.

objdiff reports 100%, but `tools/hand/cmp.py` still fails on the call target:
ours names `func_0212f634`, while the original branch has no symbol.

## Before marking the TU `complete`

- `config/arm9/symbols.txt` has no `func_0212f634` and `config/arm9/relocs.txt`
  has no relocation for this branch. Linking this source would fail on the
  undefined symbol until a human adds them.
- The source defines only this function. The rest of the TU's range, including
  `func_0212ee34` and the routine at 0x0212f634, is still supplied by the delink.
