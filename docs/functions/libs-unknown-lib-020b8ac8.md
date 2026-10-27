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

## Validation

The original instruction sequences are the acceptance oracle; the card requires
no new tests. Objdiff checks all eight definitions against the delinked object.
All eight requested functions report 100%; build, anticheat, nine unit tests
and the original-image checksum pass. The remaining functions in this TU are outside this card and remain delinked.

## Hard list

None of the eight requested functions.
