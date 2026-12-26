# sdk_020504a4 partial match

The sixteen functions below retain the original `func_` symbols because their
subsystem identity is not established. A public NitroSDK source search did not
identify this unit; these implementations follow the delinked ARM instructions.
The public pokediamond source-tree lookup was also attempted, but the network
request did not complete. No SDK API identity is claimed.

The state at `data_0215f010` is borrowed: its halfword at +0 is queried, and its
pointer at +4 references a provider block whose +28 pointer is cleared through
the existing memory-fill provider. The views stay private to this C unit.

| Function | Contract and evidence | Result |
| --- | --- | --- |
| `func_020504e8` | Compares a raw word against six entries of `data_021437c0`, returning 1 on the first equality and 0 otherwise; six-iteration CMP/BCC loop. | Exact instruction/relocation comparison passed. |
| `func_020505ac` | Sums `size` signed bytes into a wrapping unsigned word; LDRSB, unsigned index comparison, zero-length guard. Input remains caller-owned. | Exact instruction/relocation comparison passed. |
| `func_020505d8` | Returns whether the state halfword at +0 is nonzero; LDRH followed by conditional boolean moves. | Exact instruction/relocation comparison passed. |
| `func_020506ac` | Gets the byte count from `func_020505f4`, then clears the buffer at state->pointer +28 with `func_02008848`. State and buffer must be valid. | Exact instruction/relocation comparison passed. |
| `func_02050ae0` | Returns 2 if `func_0200fbdc` returns zero; otherwise returns `func_020504a4`'s result. Ordered calls and conditional return establish this contract. | Exact instruction/relocation comparison passed. |
| `func_02051040` | Returns 8 if `func_0205135c` returns zero; otherwise forwards to `func_02050afc`. | Exact instruction/relocation comparison passed. |
| `func_020510f4` | Returns 8 if state is absent; otherwise passes the original word index and mode 0 to `func_02050c40`. | Exact instruction/relocation comparison passed. |
| `func_0205135c` | Returns whether the provider pointer at state +4 is nonnull; no dereference or ownership transfer. | Exact instruction/relocation comparison passed. |

Validation: the build and objdiff match gate passed with all eight requested
functions on each card at 100%. The checksum gate reports all artifacts byte-identical;
anti-cheat and all nine repository unit tests passed. No new tests were required
by this card; the original object is the instruction-level acceptance oracle.

## M2-T671 additions

Public-source search included [NitroSDK](https://github.com/ntrtwl/NitroSDK)
and CARD/FS documentation. No corresponding API was identified; the neutral
symbols and instruction-derived contracts are retained.

The private block view now exposes the record array at +0, size halfword at +8,
and enable word at +24. Each 20-byte record borrows a buffer and two synchronous
copy callbacks. Index-taking functions require caller-validated indices.

| Function | Contract and evidence | Result |
| --- | --- | --- |
| `func_020504a4` | Eight-entry switch at 020504b8 maps provider status 0 to 1 and all other statuses to 3. | 100% match. |
| `func_020505f4` | Missing state returns 8; otherwise rounds size +8 to a word boundary using the +11, shift-right, shift-left sequence. The signed multiplication preserves the original compiler expression shape. | 100% match. |
| `func_02050628` | Tests whether buffer byte +8+index equals 1; missing state returns 0. | 100% match. |
| `func_02050668` | Conditionally stores normalized 0/1 at buffer +8+index; missing state does nothing. | 100% match. |
| `func_0205081c` | Writes record callback +16, selecting provider 02008904 when null; MLA establishes the 20-byte stride. | 100% match. |
| `func_02050bb4` | Enabled and marked indices return 1; other indices are marked before forwarding 0205105c. | 100% match. |
| `func_02050bfc` | Checks payload signed-byte sum against packet prefix, returning 6 on mismatch; otherwise invokes record callback +12 and returns 1. | 100% match. |
| `func_02050ce4` | Callback +16 fills the packet payload, then its signed-byte sum is stored in the prefix; returns 1. | 100% match. |

## Hard list

None of the twenty-four implemented functions remains unmatched. Other functions in the
translation unit remain supplied by the delinked object, as required by the card.

## M2-T672 additions

The public-source search for NitroSDK backup/save record checksum code found no
corresponding implementation. No public API identity is claimed. The private
block now exposes alignment +10, packet capacity +12 and temporary packet +20.
The provider lock owns the temporary allocation between acquisition and release;
record buffers and callbacks remain borrowed.

| Function | Contract and evidence | Result |
| --- | --- | --- |
| `func_02050864` | Index zero uses header size; other indices use previous record offset + size +4, rounded to block alignment. Caller provides a valid index and nonzero alignment. | 100% match. |
| `func_02050e80` | Releases the halfword lock and optional packet allocation, clearing both slots; ordered calls at 02050e9c onward. | 100% match. |
| `func_02050df4` | Acquires a lock if provider ready and unlocked; -3 means failure. Allocates packet capacity when present. Halfword stores and provider calls establish the contract. | 100% match. |
| `func_02050518` | Signed switch maps raw tags 0901/0d01/1001 to 16/32/128 and 1202/1302/1402 to 256, otherwise 1. Literal pool and comparison tree establish values. | 100% match. |
| `func_0205105c` | Writes block identity and payload checksum into the header, submits it, then sets enabled only on status 1. Missing state returns 8; failed submission returns 3. | 100% match. |
| `func_020506d4` | Checks index, aligned minimum offset, size and end against provider capacity, reporting invalid ranges via 02007e94. Fourth forwarded buffer argument is unused by the original. | 100% match. |
| `func_02050c40` | Checks record index and status, requires its flag, reads a packet, then validates/copies through 02050bfc. Caller holds valid provider state. | 100% match. |
| `func_02050770` | Validates and installs a record, substitutes default copy callbacks, grows packet capacity and returns next aligned offset. Guard failures forward zero. | 100% match. |

All eight additions passed direct instruction/relocation comparison against the
original object. Tests are not required by this card; objdiff is the acceptance
oracle. No added function remains on the hard list.

## M2-T673 additions

A public-source web search for NitroSDK backup/save-record checksum code did
not identify matching source. The existing neutral symbols remain; no public
SDK identity is asserted. The delinked ARM instructions supply the contracts.
The state word at block +16 is interpreted as signed for polling dispatch.
See DEC-542 for the read poller's dispatch snapshot and block reload.

| Function | Contract and evidence | Result |
| --- | --- | --- |
| `func_02050afc` | Reads the shared header if disabled; verifies its identity and signed-byte sum, setting enabled on success. Read failure clears the header and returns 3; invalid identity/checksum clears it and returns 4. Loads and comparisons at 02050b48..02050ba4. | 100% objdiff. |
| `func_02050d1c` | Validates index, probes one byte, constructs and writes its prefixed packet, then marks the record. Async payloads over 32768 bytes return 9 before construction; 02050d78..02050de4. | 100% objdiff. |
| `func_020508c4` | Requires a held lock and device byte 1 or 2; submits command 6 with borrowed offset/destination/size. Mode zero waits, nonzero returns 2 while pending; 02050900..020509a8. | 100% objdiff. |
| `func_0205111c` | Polls an indexed read through states 0, -1 and -2; payloads over 32768 bytes defer validation/copy by a poll. Nonpending results reset state; 02051160..02051200. Index and buffers must stay valid. | 100% objdiff. |
| `func_020509b4` | Probes a byte before submitting a write; device byte 1 selects command 8, byte 2 command 7, with ten retries and mode 2. Mode selects wait versus polling; 020509e8..02050ad4. | 100% objdiff. |
| `func_02051210` | Polls writes through construction, submission and completion. Status 9 splits large construction/submission into states 1 and 2; pending status uses -1. Nonpending results reset state; 02051254..0205134c. | 100% objdiff. |
| `func_02050ee8` | Rejects existing state/unknown tags; initializes the device under a lock, installs block 0215f018 and allocates records/header. Tags 1202/1302/1402 select alignment. Ordered providers and stores at 02050f10..0205102c establish behavior. | 100% objdiff. |

Validation: all seven additions and existing C definitions pass the objdiff
match gate; the full build and byte-identical checksum pass. Anti-cheat and
all nine repository tests pass. No new tests are required: the original object
is the acceptance oracle. Hard list for M2-T673: none. The remaining functions
in this partial unit continue to link from the delinked object.
