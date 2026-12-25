# CRI unit 0207f504

M2-T731 implements the eight selected ARM functions in
`libs/CRI/cri_0207f504.c`. A public-source search for the CRI ADX/NITROCI
Nintendo DS middleware found no matching implementation: the
[CRI ADX2 manuals](https://game.criware.jp/en/learn/manual/) document the
public API but not these internal record helpers, and no reconstruction of
this unit exists in the public decompilation projects checked. The code
follows the delinked instructions and keeps neutral `func_` symbols because
no API name is established.

The functions operate on a caller-owned CRI player record. This unit touches
only three fields: the provider pointer at +0x04, the player object at +0x0c
and the state byte at +0x98. The higher offsets used by the callees
(`func_0207f774` reads the buffer pointer at +0xac, then +0xb0, and writes
+0xb8/+0xbc) stay outside the local view. No allocation, ownership transfer
or lifetime extension happens here: every callee receives a borrowed pointer
and retains its own contract. The two wrappers `func_0207f504` and
`func_020806a0` use the `func_0207ae2c`/`func_0207ae30` enter/leave pair, which
are themselves verified no-ops (`bx lr`) in the retail image, so they only
preserve the original call sequence.

| Function | Bytes | Instruction evidence and contract |
| --- | ---: | --- |
| `func_0207f504` | 36 | Saves both arguments, calls `func_0207ae2c`, forwards the record and state to `func_0207f528`, then calls `func_0207ae30`. Evidence: 0207f504..0207f524. |
| `func_0207f528` | 16 | Loads the player object from record +0x0c (`ldr r0, [r0, #12]`) and tail-calls `func_02083a38` with the unchanged state word in r1. `cri_02083954.c` documents that callee as rewriting bit 3 of the player's +1 byte. |
| `func_0207f5e0` | 4 | Verified no-op, a lone `bx lr`. The only call site (0207f5a8) populates r0 with the record and r1/r2 with output pointers, but the body reads no register; the declaration keeps those three positions only to describe the call contract. |
| `func_0207f5e4` | 4 | Verified no-op, a lone `bx lr`, the twin of `func_0207f5e0` reached from the 0207f5d4 call site with the same three-register setup. |
| `func_0207f60c` | 28 | Stores the low byte of the state argument at +0x98 (`strb r1, [r0, #152]`), then loads the provider from +0x04 and, only when it is non-null, passes it and the same state word to `func_0207d748` (which forwards to `func_0207a8d0`). |
| `func_0207f80c` | 24 | Tail-calls `func_0207f774` with the incoming record in r0, the incoming source-string pointer in r1, r2 = 0 and r3 = 0xfffff (`ldr` from the literal at 0207f820). |
| `func_020805d4` | 4 | Verified no-op, a lone `bx lr`. The state dispatcher at 02080720 leaves the record in r0 and the state byte in r1, but the body reads neither, so no parameter contract can be established. |
| `func_020806a0` | 28 | Saves the record, calls `func_0207ae2c`, forwards the record to the 020806bc state dispatcher, then calls `func_0207ae30`. Evidence: 020806a0..020806b8. |

All eight targets match at 100% objdiff. No tests are required by the card;
instruction matching verifies the generated code. There are no hard-list
functions among these targets. The unit remains delinked until a human marks
it complete.

## M2-T732

All eight routines match at 100% in objdiff. The seven wrappers preserve
the enter/leave calls described above. No hard-list entries remain for this card.

| Function | Bytes | Evidence and contract |
| --- | ---: | --- |
| `func_0207f538` | 36 | Saves the result of 0207f55c in r4 across the leave call and returns it. |
| `func_0207f55c` | 44 | On a null record, reports data_0214617c through 0207c1e0 and returns zero. Otherwise queries the player at +0x0c through 02083a2c. |
| `func_0207f588` | 44 | Restores all three arguments for 0207f5e0, which leaves both outputs untouched. |
| `func_0207f5b4` | 44 | Passes the same three argument positions to the separate no-op hook 0207f5e4. |
| `func_0207f5e8` | 36 | Forwards the full state word to 0207f60c, where the record store narrows it to a byte. |
| `func_0207f628` | 44 | Forwards the record and two arguments to 0207f654. That callee passes the pair to 0207c360. The source type is opaque and the last word has no established units. |
| `func_0207f7e8` | 36 | Passes the record and path to 0207f80c for default-range setup. |
| `func_0207f824` | 44 | Forwards three arguments to 0207f850, which checks both pointers and rejects a negative third argument before calling 02081858. |

## M2-T733

All eight routines match at 100% in objdiff. The record view now also exposes
the path buffer pointer at +0xac, the read cursor at +0xb0, the range words at
+0xb8/+0xbc, the dispatch state at +0x01 and the stage at +0x02. No hard-list
entries remain for this card.

| Function | Bytes | Evidence and contract |
| --- | ---: | --- |
| `func_0207f8d4` | 44 | Wraps the 0207f900 table lookup in the `func_0207ae2c`/`func_0207ae30` pair; all three arguments pass through unchanged. |
| `func_0207f740` | 52 | Wraps the 0207f774 path setup in the same enter/leave pair, preserving the record, source pointer and two range words. |
| `func_0207f774` | 116 | Rejects a null record or source with data_021461fc, then copies at most 256 bytes into the +0xac buffer through 0208d68c, stores the buffer at +0xb0, clears +0xb4, keeps the range at +0xb8/+0xbc, sets +0x01 and +0xa8 to 1, clears +0x02 and notifies through 0207f5e8. |
| `func_0207fc5c` | 68 | Calls 0207d7a0 on the provider; format 1 forwards only the +0x42 halfword to 0207f0c8, any other format forwards +0x42 then +0x44 with index 1. |
| `func_020805a0` | 52 | Stores the player query 020839b4 into data_021734e4 and sets the +0x01 dispatch state to 5 unless 020839cc reports state 2. |
| `func_020805d8` | 92 | Sets +0x60 to -1 and the +0x01 state to 6 when the +0x08 object reports state 4 through 0207dddc or the +0x94 object reports state 3 through 0208d664; both objects are optional. |
| `func_02080634` | 108 | Requires the +0x08 object and a non-zero 0207f020 result, then switches on the +0x02 stage: stages 0/1 release the +0x04 provider when 0207dddc reports 3, stage 2 always releases it through 0207c9e8. |
| `func_020806bc` | 128 | Reports data_0214634c for a null record, otherwise dispatches the +0x01 state 3/1/2/4/5 to 020804cc/0207ffb4/02080378/020805a0/020805d4 and finishes with 02080634 and 020805d8. |
