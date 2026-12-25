# sdk_020519e8

Status of the sixteen state and forwarding helpers in M2-T723 and M2-T724. The translation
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

## M2-T724 additions

A public-source search of NitroSDK/pret-related sources and the literal
`WH_SYSSTATE_IDLE` found no matching implementation for these wrappers.
The existing neutral linker symbols are retained; the delinked ARM instructions
are the evidence for the contracts below. These helpers appear alongside game
state and display logic, so the TU's SDK path alone does not establish an SDK API
identity. No descriptive API identities are inferred.

| Symbol | Size | Instruction evidence and behavior | Match |
| --- | ---: | --- | ---: |
| `func_02051bb4` | 28 | LDRB at global +0x34, CMP and conditional MOV normalize any nonzero byte to 1. | 100% |
| `func_02052510` | 24 | STR to global +0x40 then tail-call `func_02052494`, which converts the stored color word. | 100% |
| `func_02052528` | 28 | STR to global +0x40 then tail-call the existing byte setter `func_020524f0(1)`. | 100% |
| `func_0205257c` | 20 | Preserves r0, supplies r1=0 and r2=3, tail-calls `func_02052590`. | 100% |
| `func_020525cc` | 20 | Preserves r0, supplies r1=0 and r2=3, tail-calls `func_020525e0`. | 100% |
| `func_02052634` | 24 | Preserves r0..r2, supplies r3=0 and fifth argument=3 to `func_0205264c`. | 100% |
| `func_02052728` | 16 | LDR returns the word at `data_0215f48c +4`. | 100% |
| `func_02052b2c` | 44 | LDRSB at block +0x0c, sign correction and ASR divide by two toward zero; tail-call `func_02003e58(0x04000050, 1, result)`. | 100% |

The private global view now includes byte +0x34 and word +0x40; the private
secondary block view includes word +4. Both remain provider-owned and no module
boundary changes. The third parameter of `func_02052634` is a byte: the provider
stores it with STRB and compares it unsigned against 31. The brightness provider's
existing typed contract is in `include/libs/NitroSDK/sdk_02003e3c.h`.

Validation: the build and match gate pass, with all eight additions individually
at 100% in `build/report.json`. Anticheat, all nine unit tests, and checksum pass;
all checked artifacts are byte-identical to the original. No new runtime tests
are required by the card; objdiff verifies the exact compiled implementations.
The hard list remains empty.


## M2-T725 additions

The public NitroSDK source search did not establish an identity for these
state/display wrappers. Existing neutral linker names are retained. Contracts
below follow the delinked ARM loads, stores and calls; no SDK identity is inferred.

| Symbol | Size | Instruction evidence and behavior | Match |
| --- | ---: | --- | ---: |
| `func_02052afc` | 48 | LDRSB +12, signed divide by two, RSB; calls brightness provider with register 04000050 and plane one. | 100% |
| `func_02052544` | 56 | Clears three words and six bytes separately, except byte +15 receives default three. | 100% |
| `func_02051d4c` | 60 | Calls four providers, clears global +0, calls 02051bd0, then calls 02055058 only for zero mode. | 100% |
| `func_02051eb4` | 60 | Zero mode clears mask 1f00 in DISPCNT and sub DISPCNT before three ordered providers. | 100% |
| `func_02052590` | 60 | Idle (+4 zero) guard; sets operation +8 to one, mode +0, active +4 and byte +13 to one, resets +16/+17 and sets delay/step. | 100% |
| `func_020528a8` | 60 | Signed byte +13 gates mode dispatch: three calls 02052afc; four calls 02052b2c. | 100% |
| `func_02052158` | 64 | Calls two providers, stores 02007550's r0/r1 tick pair at global +16/+20, then calls eight ordered update providers. | 100% |
| `func_020525e0` | 68 | Idle guard and signed byte +13 equal to one; operation +8 becomes two, mode/active are stored, counters reset and delay/step set. | 100% |

The existing private views now expose global +0 and the tick pair +16/+20,
and the secondary block's signed flag +13 and bytes +14..+17. All storage
remains provider-owned. The reset's individual byte writes preserve the original
access widths. There is no module boundary or ownership change.

Validation: all eight additions and all existing definitions in this unit match
100% under objdiff. Build, anticheat, unit tests and checksum pass. No new runtime
tests are required by the card; object comparison checks the exact instructions
and relocations. Hard list: none.


## M2-T726 additions

The public source search (including the ntrtwl/NitroSDK repository listing)
did not establish a matching source identity. Neutral linker names remain;
contracts come from the original ARM instructions, not inferred SDK names.

| Symbol | Size | Instruction evidence and behavior | Match |
| --- | ---: | --- | ---: |
| `func_020519fc` | 72 | Initializes file +44, obtains an eight-byte locator on stack, forwards it by value, clears words +116/+120. | 100% |
| `func_02051d88` | 72 | Zero engine calls 020028a8 with mode zero for global +36 equal to three, otherwise mode one; other engines call 02002910. | 100% |
| `func_02051bd0` | 92 | Resets global words +32/+44, halfwords +40/+42, bytes +51/+52 and words +56/+76/+72 around ordered provider calls. | 100% |
| `func_02052494` | 92 | Extracts upper three color bytes, shifts unsigned to RGB555 and calls 02004284 with 1,32767,63,1. | 100% |
| `func_02052970` | 108 | Nonzero signed intensity +12 gates drawing with four 255 values, rectangle 0,0,256,192 and mode 22; restores intensity 31. | 100% |
| `func_02052a90` | 108 | Same drawing sequence using four signed minus-one values. | 100% |
| `func_02052828` | 128 | Signed latch +13 gates mode 0/1/2 dispatch; calls setup 7 and finalizer, then clears negative latch. | 100% |
| `func_02051b18` | 140 | Advances signed caller-owned value; signed bounds select clamp, opposite edge or overflow carry; reports bound crossing. | 100% |

The private context exposes the embedded file prefix and progress words; the
private shared-state view exposes only the reset fields. Provider ownership and
module boundaries remain unchanged. The file locator is a two-word structure
passed by value, as established by the original LDM into r1/r2.

Validation: objdiff reports all eight functions at 100%. The full build,
anticheat, Python unit tests and image checksum pass. No new runtime tests are
required by this card; exact object comparison covers instructions and relocations.
Hard list: none.
