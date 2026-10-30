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

## M2-T343 additions

A renewed public-source search for the address and NitroSDK/pret script wrappers
found no matching source. The original ARM disassembly shows the same script
argument, command provider and result setter as the preceding wrappers. Existing
neutral symbols are retained; there are no new layout or ownership contracts.

| Function | Evidence and contract |
| --- | --- |
| `func_020b8e2c` | ARM 20b8e2c calls 0203ac00(0), then 020b8b38(3, argument, 0, 0), publishes its Boolean through 0203acf4 and returns completion 1. |
| `func_020b8e58` | ARM 20b8e58 calls 0203ac00(0), then 020b8b38(5, argument, 0, 0), publishes its Boolean through 0203acf4 and returns completion 1. |
| `func_020b8e84` | ARM 20b8e84 calls 0203ac00(0), then 020b8b38(6, argument, 0, 0), publishes its Boolean through 0203acf4 and returns completion 1. |
| `func_020b8eb0` | ARM 20b8eb0 calls 0203ac00(0), then 020b8b38(7, argument, 0, 0), publishes its Boolean through 0203acf4 and returns completion 1. |
| `func_020b8edc` | ARM 20b8edc calls 0203ac00(0), then 020b8b38(8, argument, 0, 0), publishes its Boolean through 0203acf4 and returns completion 1. |
| `func_020b8f08` | ARM 20b8f08 calls 0203ac00(0), then 020b8b38(9, argument, 0, 0), publishes its Boolean through 0203acf4 and returns completion 1. |
| `func_020b8f34` | ARM 20b8f34 calls 0203ac00(0), then 020b8b38(10, argument, 0, 0), publishes its Boolean through 0203acf4 and returns completion 1. |
| `func_020b8f60` | ARM 20b8f60 calls 0203ac00(0), then 020b8b38(11, argument, 0, 0), publishes its Boolean through 0203acf4 and returns completion 1. |

## M2-T344 additions

These five definitions continue the instruction-established script/provider
interface above; no public SDK identity or descriptive symbol name is asserted.
All provider pointers remain borrowed, including the registration table and the
packed-record expansion destination.

| Function | Evidence and contract |
| --- | --- |
| `func_020b8c94` | ARM 020b8c94 reads script arguments 0 and 1 in order, zero-extends each low halfword and calls 020b8bc0 for each; returns completion 1. |
| `func_020b8d10` | ARM 020b8d10 reads arguments 0 and 1 in order, zero-extends their low halfwords and calls 020b8bd8 with flags 0 and 1 respectively; returns completion 1. |
| `func_020b8b38` | ARM 020b8b38 writes four request words at provider +0x20 through +0x2c, then calls 0204e9d8 with the request and provider +0. Returns whether the provider result is nonzero. |
| `func_020b8b78` | ARM 020b8b78 scans six 12-byte slots from 02045010. Writes ID, auxiliary and flag into the first zero-ID slot; leaves a full table unchanged. |
| `func_020b8d6c` | ARM 020b8d6c obtains a packed record through 02049484 using script argument 0. Expands 19 halfwords into destination triples starting at +0x8c: low ten bits, constant 300, then high six bits. Returns completion 1. |

## Validation

The original instruction sequences are the acceptance oracle; the card requires
no new tests. Objdiff checks all eight definitions against the delinked object.
Twenty-eight definitions report 100% in objdiff: the eight functions from each
of M2-T341, M2-T342 and M2-T343, plus four from M2-T344. Direct inspection of
`build/report.json` shows `func_020b8d6c` at 81.15385%, so M2-T344's full match
criterion is not met. Build, anticheat, nine unit tests, the match gate and the
original-image checksum pass; the match gate's current changed-file selection
does not check this inherited TU. This documentation-only retry preserves the
previous implementation as instructed by the feedback. The TU remains delinked.

## Hard list

`func_020b8d6c`: the inherited implementation uses a typed destination prefix
and a loop over rows 8..26, extracting the low ten and high six bits with shifts
and writing the middle word as 300. This produces 81.15385%, not an exact match.
The loop/addressing instruction selection needs further investigation in a
human-created decomp.me scratch using `tools/decompme.py`.
