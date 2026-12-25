# CRI 02085b80 helpers

M2-T710 implements eight ARM functions; all eight match at 100% in objdiff.
Names remain neutral because the instructions establish field behavior, but do
not establish the original API names. A public/known-source search for CRI ADX
Nintendo DS code found no matching source; implementation follows the original
ARM9 instructions and symbol relocations instead.

The private borrowed record view has stride 0x90. `data_02175584` contains eight
records. No helper allocates or retains caller storage. No module boundary
changes are introduced.

| Function | Instruction evidence and contract |
| --- | --- |
| `func_02085bd4` | Single `bx lr`: argument-free no-op hook. |
| `func_02085bd8` | Eight `strh` writes at record +0x2c, advancing by 0x90; accepts a halfword setting. |
| `func_02085bfc` | Sets signed halfword +0x26 and resets +0x28 to eight; null selects all eight pool records, otherwise updates one borrowed record. |
| `func_02085c40` | `ldrsh` at +0x26 returns a signed setting from a valid borrowed record. |
| `func_02085d2c` | Null/zero +0 guard returns; otherwise calls 02086070, releases embedded +0x34 through 0202a968, then clears +0x30 and the +0 halfword. |
| `func_02086058` | Calls 02085d5c on the record, then 0202ab30 on its embedded +0x34 context, returning the latter result. |
| `func_020860d4` | Saves halfword IME at 0x04000208, disables it, copies +0x1e/+0x1c to caller-owned halfword outputs, reads IME and restores it. Record and outputs must be valid. |
| `func_02086108` | Saves/disables halfword IME, subtracts the count from +0x1e and adds it to +0x1c with halfword truncation, reads IME and restores it. Record must be valid. |

## Validation

The original-object comparison is the acceptance test for this card; no new
behavioral tests are required. Halfword parameter types avoid compiler-added
loop conversion instructions. Local declaration order reproduces the original
loop register allocation without assembly or special-case behavior.

## M2-T711: additional lifecycle and buffer helpers

The public-source search for Nintendo DS CRI/ADX implementations found no matching
middleware source. These implementations follow ARM9 instructions instead. The
private record view now exposes borrowed buffer +4, setting +8, reset words
+0xc/+0x10, progress +0x14 and halfwords +0x18..+0x24. Ownership and module
boundaries are unchanged. Names stay neutral because original API names remain
unverified.

| Function | Instruction evidence and contract |
| --- | --- |
| `func_02085b80` | Clears the eight 0x90-byte records using the compiler clear intrinsic, resets 02175580, and installs settings one and two through the existing pool setters. No arguments or ownership transfer. |
| `func_02086140` | Saves/disables IME, clears +0x1a/+0x1c/+0xc/+0x10, sets +0x1e to 0x1800 and clears flag two; restores IME after its original readback. Requires a valid borrowed record. |
| `func_02086070` | Returns unless flag eight is set; stops the embedded provider, clears the flag, snapshots counters, adds pending bytes divided by two to +0x14 and clears +0x24. |
| `func_0208636c` | Transfers the unsigned count through 02086108 and 02086448; when flag four is set and count is at least two, sums absolute signed halfwords and divides by count shifted right one into +0x24. Returns count; samples remain caller-owned. |
| `func_02086acc` | Null or zero available count returns zero. Splits available bytes at 0x1800 using +0x1a and clears one or two borrowed buffer spans through 02008848, clears +0x2a and returns the snapshotted count. |
| `func_02085d5c` | Returns zero for active flag eight. Otherwise clears the borrowed buffer, resets counters, configures the +0x34 provider with its callback and record context, applies settings, clears +0x2a and sets flag eight. Returns the setup result. |
| `func_020863f0` | Snapshots the counters through 020860d4 and splits the available bytes at the 0x1800 boundary into two caller halfword outputs; returns the available count. The original predicates the `total > 0x1800` arm and updates both outputs inside each arm; writing the `>` arm first reproduces it exactly. |
| `func_02085c48` | Links from the delinked original; see the hard list for the verified reconstruction and why no C form reaches 100%. Scans the eight records, initializes the first free embedded +0x34 provider from the incoming argument word, then installs channel-adjusted buffer (channel * 0x1800), size 16, length 0x1800, active flag one and the byte setting. Returns null on pool exhaustion or provider failure. |

All seven retained additions compare at 100% in objdiff, as do the eight
existing functions. Local validation: match gate (including build), anticheat,
nine Python unit tests and original-image checksum. No behavioral tests were
added because this card uses the original object as its acceptance oracle.

## Hard list

- `func_02085c48` (228 bytes): the original is fully understood and reproduced
  instruction-for-instruction by ordinary typed C — the record view stores
  `data_02175584[i].buffer`, `.unk_008`, `.unk_018`, `.unk_000` and `.unk_002`
  after the two provider calls — and that body scores 99.65% in objdiff. The
  only difference is the literal pool: mwccarm folds those field offsets into
  the literals (`data_02175584+0x4/+0x8/+0x18/+0x2`), while the delinked
  original spells the same four addresses with the separate `.bss` symbols
  `data_02175588`, `data_0217558c`, `data_0217559c` and `data_02175586` that
  `config/arm9/symbols.txt` defines at those addresses (the weak undefined
  symbols resolve to `address = 0`, so objdiff can only compare names). Both
  spellings resolve to identical addresses, and the linked image is unchanged.
  Naming those four symbols directly in C (struct views with the field at
  offset 0, `&record[i].unk_000` casts, word- or byte-indexed parallel arrays)
  makes mwccarm hoist the four address literals to the top of the block, spend
  r8 on the channel pointer and emit `mov ip/lr` constant setup, which scores
  84.58%; mixing even one such store with the record form scores 95.89% and
  88.75%. Roughly 200 semantically identical variants were compiled (all store
  orders, `u8`/`u32`/struct-by-value parameter forms, fifo expression forms,
  filled and indexed loop scans, `do/while(0)`, `for(;;)`, `switch`, comma
  expression, nested scopes, `opt_lifetimes`/`opt_propagation`/`opt_common_subs`
  pragmas, `volatile` views, 1.2 and every 2.0 service pack, and `-O4,s`,
  `-O3,p`, `-O2,p`): every form either reproduces the target's schedule with
  addend literals or spells the literals correctly with the hoisted schedule.
  The same limitation is recorded for `func_02058724` in DEC-033. No body is
  retained, so the match gate keeps its 100% requirement; a human can paste the
  reconstruction below into a `tools/decompme.py` scratch once objdiff resolves
  literal addends.

```c
Unk02085b80Record *func_02085c48(s32 channel, u8 *buffer, u32 arguments, ...)
{
    s32 i;
    Unk02085b80Record *entry = data_02175584;
    for (i = 0; i < 8; i++, entry++) {
        if (entry->unk_000 == 0) break;
    }
    if (i == 8) return 0;
    entry = &data_02175584[i];
    func_0202a890(entry->unk_034);
    if (func_0202a908(entry->unk_034, 1, &arguments) == 0) return 0;
    data_02175584[i].buffer = buffer + channel * 0x1800;
    data_02175584[i].unk_008 = 16;
    data_02175584[i].unk_018 = 0x1800;
    data_02175584[i].unk_000 = 1;
    data_02175584[i].unk_002 = *(u8 *)&arguments;
    return &data_02175584[i];
}
```

Other untranslated functions remain supplied by the delinked object. A human
must mark the TU complete before compiled C becomes the linked implementation.
