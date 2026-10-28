# sdk_020519e8

Status of the eight FS-state and forwarding helpers in M2-T723. The translation
unit is still linked from the delink (`complete: false`), so the remaining
functions in `0x020519e8..0x02052b58` are supplied by the original object until a
human marks the unit complete.

## Evidence and interpretation

The repository has no vendored public NitroSDK FS source for these helpers, so
the neutral `func_` symbols from `config/arm9/symbols.txt` are retained. Their
contracts are established by the delinked instructions and existing callers:

- `data_0215f03c` is the FS global state block. `func_02052198` and
  `func_020523b8` test its `+0x24` member for zero, `func_02051bb4` reads
  `+0x34` as a boolean byte, and `func_020524f0`/`func_02052500` access
  `+0x44` with `strb`/`ldrb`.
- `func_020519e8` reads `+0x48` of the caller's context. `func_0209d500`
  passes the result to `func_02053000` (allocation release), which fixes the
  member as an owned pointer.
- `func_020519f0` forwards its two arguments to `func_0200bc70`, whose body
  parses a path into the SDK file context (it calls `func_0200ba88` and
  `func_0200bab0`) and returns a success flag; `libs/unknown/lib_0205f1d8.c`
  already prototypes it as `(context, path)`. Callers of `func_020519f0`
  (`func_0205ae60`, `func_0205c1c8`, `func_0205dacc`) test the result as a
  success flag.
- `func_02051b0c` forwards one pointer to `func_0200c754`; that helper calls
  `func_0200c664`, which walks the free list rooted at `data_02155d44`, then
  returns 1. Callers pass pointers (`func_0203477c`: `r5 + 0x3080`,
  `func_020e0168`: `r6 + 0x5c`).
- `func_020523a8` loads the word at `data_021437dc`; `func_02053e44` compares
  the result with 1 and `CampStatus_Unk_0d6120` checks it for zero.
- `data_0215f48c` is a separate block whose `+0x0c` member `func_02052624`
  reads signed; `func_0203812c` compares the result with 31 using `bge`.
  `func_02052544` clears `+0x0c`..`+0x11` with individual `strb` stores.

Layouts of the two global blocks and of the opaque context are private to this
translation unit.

## Functions

| Symbol | Size | Observed behavior | Match |
| --- | ---: | --- | ---: |
| `func_020519e8` | 8 | Returns the owned pointer at `+0x48` of the supplied context. | 100% |
| `func_020519f0` | 12 | Tail-call forwarder to the SDK path helper `func_0200bc70`. | 100% |
| `func_02051b0c` | 12 | Tail-call forwarder to the SDK release helper `func_0200c754`. | 100% |
| `func_02051ba4` | 16 | Returns the FS global handle (`data_0215f03c + 0x24`), tested by callers for zero. | 100% |
| `func_020523a8` | 16 | Returns the status word stored at `data_021437dc`. | 100% |
| `func_020524f0` | 16 | Stores a byte into the FS global flag at `data_0215f03c + 0x44`. | 100% |
| `func_02052500` | 16 | Reads the FS global byte flag at `data_0215f03c + 0x44`. | 100% |
| `func_02052624` | 16 | Reads the signed byte at `data_0215f48c + 0x0c`. | 100% |

## Validation

All eight functions match at 100% in objdiff. `python3 tools/match_gate.py`,
`python3 tools/anticheat.py`, `python3 -m unittest discover -s tests -t . -q`
and `python3 tools/checksum.py` pass. The card requires no new runtime tests;
these helpers only forward to existing providers or read fixed state, and object
comparison checks the exact instruction sequence, literal pools and relocations.

## Hard list

None.
