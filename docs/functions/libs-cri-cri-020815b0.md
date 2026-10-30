# CRI unit 020815b0 — M2-T698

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

## Hard list

None of the eight requested functions remains unmatched.
