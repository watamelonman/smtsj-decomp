# CRI unit 020815b0 — M2-T698 / M2-T699 / M2-T700 / M2-T701 / M2-T702 / M2-T703 / M2-T704

Public-source search for Nintendo DS CRI middleware found no matching source.
The official [CRI repository listing](https://github.com/cri-middleware) and
[libadx](https://github.com/sega-dreamcast/libadx) search results did not supply
these entry points. Reconstruction follows the original ARM instructions.
Names remain neutral because tag meanings and API identities are unproven.
The partial unit remains linked from its delink pending human completion.

| Function | Size | Observed contract | objdiff |
| --- | ---: | --- | --- |
| `func_02081718` | 12 | Tail-forwards a borrowed message pointer to `func_0208228c`. | 100% |
| `func_02081724` | 20 | Supplies provider-owned `data_0214681c` to `func_02081718`. | 100% |
| `func_02081fec` | 12 | Tail-forwards to `func_020821e0` without arguments. | 100% |
| `func_02081ff8` | 12 | Tail-forwards to `func_020821f0` without arguments. | 100% |
| `func_020821e0` | 16 | Supplies numeric tag 1 to `func_0208211c`. | 100% |
| `func_020821f0` | 16 | Supplies numeric tag 1 to `func_02082168`. | 100% |
| `func_02082200` | 16 | Supplies numeric tag 3 to `func_0208211c`. | 100% |
| `func_02082210` | 16 | Supplies numeric tag 3 to `func_02082168`. | 100% |

The 0208211c provider invokes a registered callback, saves the initial tag and
increments its nesting count; 02082168 decrements that count and checks the tag
when it reaches zero. This supports the entry/exit terminology without naming
the tag values. The 0208228c provider formats the message and invokes a callback;
it does not retain caller message storage. All eight implementations match with
the configured compiler and interworking tail-call generation. No inline assembly
or code blobs are used. No new module boundary or ownership contract is introduced.

## M2-T699 wrappers

A renewed public-source search found CRI's current error-callback documentation,
but no matching Nintendo DS implementation. These wrappers are reconstructed from
ARM call relocations, preserving the existing neutral linker names. The opaque
`Cri020815b0Object` pointer is borrowed; no layout or ownership is introduced.

| Function | Size | Observed contract | objdiff |
| --- | ---: | --- | --- |
| `func_020815b0` | 36 | Entry, query 020815d4 with borrowed object, exit, return saved word. Query validates the object before reading +0x1c. | 100% |
| `func_02081628` | 36 | Entry, query 0208164c with borrowed object, exit, return saved word. Query validates the object before reading +0x20. | 100% |
| `func_02081774` | 24 | Increment outer nesting through 02081f9c, entry, 0208178c, exit. | 100% |
| `func_020817ec` | 24 | Entry, 02081804, exit, decrement outer nesting through 02081fc4. | 100% |
| `func_02081914` | 28 | Entry, forward borrowed object to 02081930, exit. | 100% |
| `func_02081a84` | 28 | Entry, forward borrowed object to 02081aa0, exit. | 100% |
| `func_02082004` | 24 | Increment outer nesting through 02081f9c, entry, 0208201c, exit. | 100% |
| `func_02082074` | 24 | Entry, 0208208c, exit, decrement outer nesting through 02081fc4. | 100% |

The original instructions save each object in r4 across entry and, for the
queries, reuse r4 to save the result across exit. The four parameterless wrappers
retain all four calls in order. No semantic API names are inferred from these
sequences. The existing providers remain responsible for shared state.

## M2-T700 wrappers and shared state

A public-source search again found current [CRI error documentation](https://game.criware.jp/manual/native/adx2_en/latest/criatom_library_basic_error.html)
but no matching DS implementation. Reconstruction uses the delinked ARM code;
API identities remain unproven, so existing neutral linker names are retained.

| Function | Size | Observed contract | objdiff |
| --- | ---: | --- | --- |
| `func_020816a0` | 36 | Entry, borrowed-object query 020816c4 (+0x24 after validation), exit, return saved word. | 100% |
| `func_02081990` | 36 | Entry, borrowed-object query 020819b4 (+8 after validation), exit, return saved word. | 100% |
| `func_020823b4` | 36 | Tag-one entry, forward two signed indices to 020823d8, exit. Provider checks ranges [0,8) and [0,6). | 100% |
| `func_02081f9c` | 40 | Increment 02173d84 +8; clear +4 when reread count equals one. | 100% |
| `func_02081fc4` | 40 | Decrement 02173d84 +8; clear +4 when reread count equals zero. | 100% |
| `func_02082544` | 40 | Tag-one entry, store arguments to provider-owned 02173ff4/+4, exit. | 100% |
| `func_02081858` | 44 | Entry, pass two setup words to 02081884, exit, return borrowed slot. | 100% |
| `func_02081a08` | 44 | Entry, pass object and replacement +0x1c/+0x20 words to validating provider 02081a34, exit. | 100% |

The private nesting view marks only the count volatile to preserve the explicit
post-store load present in both original functions. Counter storage and the
word pair remain provider-owned; these helpers allocate and retain no storage.
All 24 C definitions in this partial TU match at 100%; the remaining functions
continue linking from the delinked original. No additional tests are required
by this card: objdiff checks the actual generated instructions and relocations.

## M2-T701 protected forwarding and message composition

A renewed search of [CRI's public repositories](https://github.com/cri-middleware)
found no matching DS implementation. These eight functions follow the delinked
ARM calls; neutral linker names remain because API identities are unproven.

| Function | Size | Observed contract | objdiff |
| --- | ---: | --- | --- |
| `func_02081afc` | 44 | Entry, pass borrowed object and mode to 02081b28, exit, return saved result. | 100% |
| `func_02081cb8` | 44 | Entry, pass object, mode and borrowed buffer descriptor to 02081ce4, exit. | 100% |
| `func_02081d78` | 44 | Entry, pass object, mode and borrowed buffer descriptor to 02081da4, exit. | 100% |
| `func_02081bb0` | 52 | Entry, pass object, mode, signed size and output descriptor to 02081be4, exit. | 100% |
| `func_02081738` | 60 | Copy first string and append second into a 64-byte stack buffer, forward to 02081718. | 100% |
| `func_02081eb4` | 60 | Entry, pass object, mode, signed size and output word to 02081ef0, exit, return saved status. | 100% |
| `func_020822e8` | 60 | Tag-one entry, pass index, two words and borrowed label to 02082324, exit, return slot. | 100% |
| `func_02082464` | 60 | Tag-one entry, forward index, slot, two words and borrowed label to 020824a0, exit. | 100% |

The private descriptor exposes only the pointer at +0 and signed size at +4
observed in providers 02081be4/02081ce4/02081da4. Descriptor storage remains
caller-owned. Registration providers retain the supplied words and label, so
any referenced storage must outlive registration. The message helpers discard
the nominal capacity argument and tail-call MSL string copy (02015134) and
append (0201524c); the combined message including its terminator must fit 64
bytes. The forwarding consumer does not retain this stack buffer.
No tests are added because the card exempts them; instruction and relocation
matching provides the direct acceptance check.

## M2-T702 validated access, splitting and lifecycle

A renewed search of [CRI's public repositories](https://github.com/cri-middleware)
found no matching DS implementation. Reconstruction follows the original ARM
instructions and relocations, retaining neutral names.

| Function | Size | Observed contract | objdiff |
| --- | ---: | --- | --- |
| `func_020820d8` | 68 | Copy a two-word buffer descriptor, clamp its signed size to the maximum, and output the remaining size and pointer (null for zero remainder). | 100% |
| `func_0208208c` | 76 | Decrement 02173d90; clear the 576-byte table at 02173d94 on final exit. | 100% |
| `func_0208211c` | 76 | If registered, invoke 021742c4 callback with its context, save the tag on first entry, then increment 02173fd4 +8. | 100% |
| `func_02081a34` | 80 | Reject null/inactive objects through 02081738; otherwise replace +0x1c/+0x20. | 100% |
| `func_020815d4` | 84 | Reject null/inactive objects through 02080ac0 and return zero; otherwise read +0x1c. | 100% |
| `func_0208164c` | 84 | Reject null/inactive objects through 02080ac0 and return zero; otherwise read +0x20. | 100% |
| `func_020816c4` | 84 | Reject null/inactive objects through 02080ac0 and return zero; otherwise read +0x24. | 100% |
| `func_02081804` | 84 | Decrement 02173ca8; clear the 216-byte table at 02173cac on final exit. | 100% |

The private object view exposes only the active word and queried/replaced words.
The clear intrinsic uses word-aligned table declarations to reproduce the original
block stores. Callback/context and tables remain provider-owned; buffer outputs
remain caller-owned. Descriptor splitting preserves the original ordered accesses,
including rereads after output stores. No extra aliasing restrictions are imposed.
Tests are exempt for this card; objdiff verifies generated instructions and relocations.

## M2-T703 validation, initialization and callback messages

A renewed search of [CRI's public repositories](https://github.com/cri-middleware)
found no matching DS implementation. These implementations follow original ARM
instructions and relocations; existing neutral linker names remain.

| Function | Size | Observed contract | objdiff |
| --- | ---: | --- | --- |
| `func_020819b4` | 84 | Validate a borrowed object and return its +8 word, or report null/inactive input and return zero. | 100% |
| `func_0208201c` | 88 | Clear the 576-byte provider table on first acquisition, then increment 02173d90. | 100% |
| `func_02081aa0` | 92 | Validate the object, copy +0x18 to +0x0c, then clear +0x10. | 100% |
| `func_0208228c` | 92 | Copy at most 127 bytes to shared 128-byte message storage and notify a registered callback; null input directly invokes the callback with null. | 100% |
| `func_0208178c` | 96 | Clear the 216-byte provider table on first acquisition, then increment 02173ca8. | 100% |
| `func_02081930` | 96 | Validate the object, fill its first 36 bytes with zero, then explicitly clear +4. | 100% |
| `func_02082220` | 108 | Clear shared 128-byte storage, format variadic arguments through 0208d6fc, and invoke a registered callback. | 100% |
| `func_02082168` | 120 | With an exit callback registered, decrement nesting, report outermost tag mismatch, clear the outermost tag, then invoke the callback. | 100% |

The tag and count use volatile accesses to preserve the original post-store
and post-comparison rereads. The variadic list uses the target ARM word alignment
and saved fixed-argument address; see DEC-542. Callback message storage remains
provider-owned and is borrowed synchronously. The null-message path requires a
registered callback, exactly as the unconditional original call does.
Tests are exempt for this card; objdiff verifies instructions and relocations.

## Hard list

M2-T698 through M2-T703: none of the forty-eight requested functions remains unmatched.

M2-T704: none of the eight requested functions remains unmatched. For
`func_020823d8`, the delink's `data_02174040`/`data_02174044` symbols are just
`data_0217403c` +4/+8 field relocations. Declaring them as separate column
arrays changes mwcc's store scheduling. Plain `.first/.second/.label` stores
on the single registration array match under objdiff.

M2-T703 retry: message registration now uses a typed callback/context pair,
including the registration parameters. Direct member calls preserve the ARM ABI
and avoid integer-to-function-pointer casts flagged by anticheat.

## M2-T704 mode operations and registration

A renewed public-source search found [CRI error handling documentation](https://game.criware.jp/manual/native/adx2_en/latest/criatom_tutorials_prog_error.html),
but no matching DS source. Reconstruction follows the delinked ARM instructions.
Existing neutral linker names remain; API identities and mode names are unproven.

| Function | Size | Observed contract | objdiff |
| --- | ---: | --- | --- |
| `func_02081b28` | 136 | Validate object; mode 1 returns remaining size, mode 0 returns zero; other modes report callback error -3. | 100% |
| `func_020823d8` | 140 | Validate slot [0,6) and category [0,8), then clear the registration's two words and label; invalid indices report through 0208228c. | 100% |
| `func_02081884` | 144 | Acquire first inactive 36-byte pool record, initialize its fields and reset its cursor; return null if all six are active. | 100% |
| `func_02082324` | 144 | Validate category, fill first free registration with borrowed words/label; return slot or -1 on invalid/full row. | 100% |
| `func_02081ce4` | 148 | Validate object and descriptor; ignore empty/null buffers and modes 0/1; otherwise clear descriptor and report error -3. | 100% |
| `func_020824a0` | 164 | Validate category/slot, report existing registration, then replace words/label using provider default for null label. | 100% |
| `func_02081ef0` | 172 | Validate object, compute zero or signed clamped remaining size by mode, write output, and return whether requested size was met. | 100% |
| `func_02081be4` | 212 | Validate object; mode 1 extracts a clamped buffer and advances cursor, mode 0 clears output; other modes clear output and report -3. | 100% |

The shared pool/mode layout is one typed 36-byte object record (`+0x0c`
remaining size, `+0x10` position, `+0x14` base, `+0x18` initial size, `+0x1c`
error callback, `+0x20` context); the +0x24 query uses an extending prefix view
because the original pool stride is 36 bytes. Pool storage remains provider-owned;
descriptors and output words remain caller-owned. Registration words and labels
are borrowed and must outlive registration. The pool marker is copied through
`CRI020815B0_POOL_MARKER` as the original opaque data word, without inferring a
name. Separate scan/result locals preserve the allocator's original register
lifetimes. The signed/unsigned mode comparison preserves the original separate
equality checks. No new module boundary is introduced. Tests are exempt; objdiff
directly checks instructions and relocations.

## M2-T705 descriptor return

| Function | Size | Observed contract | objdiff |
| --- | ---: | --- | --- |
| `func_02081da4` | 272 | Validate object and descriptor (empty/null ignored); mode 1 moves position back by the descriptor size (clamped at 0), grows remaining up to the +0x18 initial size and reports -3 if the descriptor did not start at the new position; mode 0 reports -3; other modes clear the descriptor and report -3. | 100% |

It is the inverse of `func_02081be4`'s split and is reached through the protected
wrapper `func_02081d78`. The descriptor size is read once for the position update
and reread for the remaining update, as in the original. The neutral linker name
stays because no API identity is proven. M2-T705 hard list: none.
