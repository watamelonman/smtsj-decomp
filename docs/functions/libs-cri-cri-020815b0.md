# CRI unit 020815b0 — M2-T698 / M2-T699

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

## Hard list

None of the sixteen requested functions remains unmatched.
