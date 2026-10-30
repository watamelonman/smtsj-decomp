# lib_020b8ac8

The task labels this as SDK/middleware. Initial public-source searches for the
address and NitroSDK/pret sources found no matching implementation. The actual
instruction evidence instead shows shared command storage and script argument
calls (0203ac00), also used by adjacent game-specific script wrappers in
`lib_020ba05c.c` and `lib_020ba264.c`. No SDK identity is asserted.
Existing `func_` symbols are retained because the symbol configuration is
human-owned; no speculative descriptive names are introduced.

All pointers are borrowed. The prefix layouts expose only observed fields;
selector conversion preserves the original halfword store. The command accessor is defined
after its callers to preserve the original calls. Registration precedes its
script wrapper, preserving the original callee order for objdiff symbol matching.

| Function | Evidence and contract |
| --- | --- |
| `func_020b8ac8` | Calls 02045064 and adds 4; returns the borrowed command prefix. |
| `func_020b8ad8` | Loads the provider's first word and passes it to 02044ec4; returns its word result. |
| `func_020b8b18` | Stores selector as a halfword at command +12, then value as a word at +16. Reacquires the command before each store. |
| `func_020b8bc0` | Tail-calls 020b8b78 with the input ID, 65535, and 1. The callee stores triples in a six-entry table. |
| `func_020b8bfc` | Calls 020b8aec with (1, 0, 0) and returns script completion 1. |
| `func_020b8c3c` | Calls 020b8aec with (3, 0, 0) and returns script completion 1. |
| `func_020b8c58` | Calls 020b8aec with (4, 0, 0) and returns script completion 1. |
| `func_020b8c74` | Reads script argument 0, truncates to an unsigned halfword, calls 020b8bc0 and returns completion 1. |

## M2-T342 additions

The public-source lookup for `020b8ac8` and NitroSDK/pret script wrappers did
not identify a matching implementation. The [pret script interface](https://github.com/pret/pokeplatinum/blob/main/include/battle/battle_script.h)
provides no identity evidence for these game-specific provider calls. The
original ARM instructions remain the matching oracle; existing neutral symbols
are retained. No new layout or module boundary is needed.

| Function | Evidence and contract |
| --- | --- |
| `func_020b8aec` | Stores the three input words at command +0/+4/+8, reacquiring the borrowed command before each store. |
| `func_020b8bd8` | Reads provider +0 and forwards it as the auxiliary word to 020b8b78, alongside the caller's ID and flag. |
| `func_020b8c18` | Reads script argument zero, publishes command (2, argument, 0), and returns completion 1. |
| `func_020b8cc8` | Zero-extends the low halfword of argument zero and registers it through 020b8bd8 with flag 0; returns 1. |
| `func_020b8cec` | The same halfword registration with flag 1; returns 1. |
| `func_020b8d4c` | Zero-extends the low halfword of argument zero for 020ba78c; returns completion 1. The callee accepts a full signed word, so truncation belongs to this wrapper. |
| `func_020b8dd4` | Calls 020b8b38 with (1, argument zero, 0, 0), passes its Boolean result to script-result setter 0203acf4, and returns completion 1. |
| `func_020b8e00` | The same command/result sequence with selector 2; returns completion 1. |

Definitions of 020b8bd8 and 020b8aec follow their callers to preserve call
relocations in objdiff, as with the existing accessor. No script or provider
storage is retained by these wrappers.

## Validation

The original instruction sequences are the acceptance oracle; the card requires
no new tests. Objdiff checks all eight definitions against the delinked object.
All sixteen definitions (the eight M2-T341 functions and eight M2-T342 additions)
report 100% in objdiff. Build, anticheat, unit tests and the original-image
checksum pass. The remaining functions in this TU stay delinked.

## Hard list

None of the sixteen implemented functions.
