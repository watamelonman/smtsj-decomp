# sdk_0208e1f0 (M2-T887 through M2-T891)

These cards reconstruct thirty-nine small functions of the delinked
`libs/NitroSDK/sdk_0208e1f0.c` range (`0x0208e1f0..0x02090068`). A search of
this repository and the known public reconstructs (pret/pokeplatinum, zeldaret
NitroSDK) found no matching source for this unit, so the bodies are written
from the delinked ARM instructions and relocations. The translation unit stays
linked from `config/arm9/delinks.txt` until a human marks it `complete`.

The unit operates on the BSS singleton `data_02175ce8`, returned by
`func_0208e1f0`. `include/libs/NitroSDK/sdk_0208e1f0.h` exposes a borrowed
prefix view with only the members read by the singleton accessors: the word at `+0x18`, the
halfword count at `+0x1e`, the words at `+0x20` and `+0x28`, the mode flags at
`+0x32`/`+0x33`, the channel index at `+0x34`, the sequencer words at
`+0x58..+0x78`, and the VRAM selector at `+0x54`. The provider owns the
storage; the accessors add no lifetime guarantee. This delink owns only
`.text`; the 0x80-byte BSS object is gap-filled by `_dsd_gap@main_3.o`, so the
header declares it `extern` and the C file must not define it (See DEC-544).
The C file also defines private borrowed views of the 0xd8-byte player
allocation and its source record; they are not part of the public header.

| Function | Contract and instruction evidence |
| --- | --- |
| `func_0208e1f0` | Returns the address of the work singleton. Evidence: the literal pool word `data_02175ce8` loaded into `r0` at `0208e1f0..0208e1f8`; every unit member obtains the shared state through it. |
| `func_0208f008` | Forwards a byte count to the NitroSDK heap allocator `func_02052fe0` and returns its pointer. Evidence: the `ldr ip`/`bx ip` tail branch through the literal `func_02052fe0` at `0208f008..0208f010`; callers pass a size in `r0` (for example `lsl r0, r0, #2` at `0208f580`). |
| `func_0208f014` | Forwards a pointer to the NitroSDK heap release `func_02053000`. Evidence: the tail branch through the literal `func_02053000` at `0208f014..0208f01c`; the pointer comes from the work's `+0x34` allocation at `0208f910`. |
| `func_0208f038` | Forwards to the CRI sound subsystem teardown `func_0208dcb0`. Evidence: the tail branch through the literal `func_0208dcb0` at `0208f038..0208f040`; its caller in `unit_02111400` passes no arguments. |
| `func_0208f2b4` | Empty function. Evidence: the only instruction is `bx lr` at `0208f2b4..0208f2b8`. |
| `func_0208fa3c` | Returns the word at `+0x20` of the work area. Evidence: `ldr r0, [r0, #0x20]` at `0208fa3c`; `func_0208fa54` tests it against zero and `func_0208e1fc` uses it as the unsigned divisor of `0x00ffb0ff`. |
| `func_0208fa44` | Returns the halfword at `+0x1e` of the work area. Evidence: `ldrh r0, [r0, #0x1e]` at `0208fa44`; `func_0208f328` uses the same halfword as a loop bound and entry-count multiplier. |
| `func_0208fa4c` | Returns the word at `+0x18` of the work area. Evidence: `ldr r0, [r0, #0x18]` at `0208fa4c`; `func_0208f1b8` forwards it unchanged to callers that treat the result as a state word. |
| `func_0208f044` | Forward the three words supplied at 0211151c..02111528 to func_0208e9cc. |
| `func_0208f154` | Release through func_02090024 and return the saved address in r4, no longer valid for access. |
| `func_0208f2b8` | Release through func_0201fb2c and return the saved address in r4, no longer valid for access. |
| `func_0208f2cc` | Request size bytes through the func_0208f008 tail target. |
| `func_0208f2d8` | Return the allocation to the func_0208f014 tail target. |
| `func_02090018` | Request size bytes through the func_0208f008 tail target. |
| `func_02090024` | Return the allocation to the func_0208f014 tail target. |
| `func_0208fe58` | Read the word at +0x88 selected by the provider index at +0x90 (0 or 1). |
| `func_0208e554` | Select VRAM bank B only when the singleton word at +0x54 equals one, otherwise bank A. |
| `func_0208f020` | Set mode zero before CRI teardown and the final call to func_0208ef28. |
| `func_0208f188` | Return zero for null, otherwise read the +0x20 word through func_0208fa3c. |
| `func_0208f1a0` | Return zero for null, otherwise read the +0x1e count through func_0208fa44. |
| `func_0208f1b8` | Return zero for null, otherwise read the +0x18 word through func_0208fa4c. |
| `func_0208f1d0` | Return zero for null, otherwise read the value selected from +0x20 and +0x28 through func_0208fa54. |
| `func_0208f278` | Return zero for null, otherwise read the indexed slot through func_0208fe58. |
| `func_0208f314` | Return the original work address saved in r4 across cleanup by func_0208f8d4. |
| `func_0208f168` | For a non-null work area, run cleanup `func_0208f314` and release `func_0208f2d8`; a null pointer returns immediately. Evidence: `movs r4, r0` and the conditional `cmpne r4, #0` at `0208f17c..0208f184`, followed by the two calls. The original tests the pointer twice, so the C keeps both tests (See DEC-545). |
| `func_0208f1e8` | Return `func_0208fa78(work) == 1`, or 0 for a null work area. Evidence: null guard at `0208f1e8..0208f1f4`, then `cmp r0, #1` with `moveq`/`movne` at `0208f1fc..0208f204`. |
| `func_0208f20c` | Return `func_0208fbb0(work) == 1`, or 0 for null. Evidence: identical shape calling `func_0208fbb0` at `0208f20c..0208f22c`. |
| `func_0208f230` | Return `func_0208fc94(work) == 1`, or 0 for null. Evidence: identical shape calling `func_0208fc94` at `0208f230..0208f250`. |
| `func_0208f254` | Return `func_0208fe18(work) == 1`, or 0 for null. Evidence: identical shape calling `func_0208fe18` at `0208f254..0208f274`. |
| `func_0208f290` | Return `func_0208fe68(work) == 1`, or 0 for null. Evidence: identical shape calling `func_0208fe68` at `0208f290..0208f2b0`. |
| `func_0208fa54` | Return 0 when the `+0x20` word is zero; otherwise return 0x80 when the `+0x28` word is non-zero and 0x100 when it is zero. Evidence: `ldr r1, [r0, #0x20]` and the early return at `0208fa54..0208fa60`, then `ldr r0, [r0, #0x28]` with `movne`/`moveq` at `0208fa64..0208fa74`. |
| `func_0208f050` | Pass the module version string to the empty provider `func_02000b9c`, then forward the three saved arguments to `func_0208f328` and return its result. Evidence: the literal `0x02000bdc` loaded at `0208f058` (BuildInfo + 0x3c, the Mobiclip identifier) before the first call, and the `r6`/`r5`/`r4` restores before the second. The literal has no relocation in the original object, so it stays a plain address (See DEC-028, DEC-545). The file declares `func_02000b9c` locally with the version-string pointer observed at the call site, because the provider's own header declares it with no parameters; the provider stays untouched. |
| `func_0208e3a8` | Configure the sound engine for the work area's `+0x32` mode flag. Evidence: `ldrb r0, [r0, #0x32]` at `0208e3c0` selects `func_02009350(3, 0, 1, 0)` / `func_02009414(3, 0)` when non-zero and `func_02009350(1, 0, 0, 0)` / `func_02009414(1, 0)` when zero, followed by `func_020098c0(1)`. |
| `func_0208e500` | Start the deferred playback hand-off once VCOUNT reaches the blank window. Evidence: `0208e500` reads VCOUNT (`0x04000006`), tests work `+0x58 == 1` and VCOUNT >= 192, then calls `func_0208e408`, clears `+0x58`, and ORs bit zero into the DTCM IRQ-check word at `data_027e0000 + 0x3ff8`. The work pointer is volatile so the original VCOUNT-before-flag load order is preserved. |
| `func_0208e8f0` | Return one when three guards pass, otherwise zero. Evidence: `0208e8f0` returns zero when work `+0x34 == 1`, when `func_02053800(0, mask)` returns zero, or when work `+0x33` is set. It then takes the low tick delta from `+0x74`, scales it by 64 and divides by 33514 (literal-pool magic `0x7d269b01`, shift 14). The final `lsrs r0, r1, #4`/`movpl`/`movmi` tests the sign of `value >> 4`. A logical shift by four always leaves the sign clear, so this path always returns one. The `(s32)(value >> 4) >= 0` source form keeps the original instructions; it does not test an elapsed-time threshold. |
| `func_0208e964` | Report whether channel 0 has all four required start-status bits. Evidence: `0208e964` returns zero when work `+0x33` is set and otherwise requires `func_020537b8(0, 0x200)`, `(0, 0x100)`, `(0, 4)` and `(0, 8)` to be non-zero; `func_020537b8` reads the halfword status word for channel index zero from `data_021605e4`. |
| `func_0208f2e4` | Initialize the 0xd8-byte player allocation. Evidence: `0208f2e4` clears the words at `+0x00`, `+0x58..+0x74` and `+0x94` in the order `+0x5c`, `+0x60`, `+0x68`, `+0x6c`, `+0x70`, `+0x74`, `+0x64`, `+0x58`, `+0x94`; it leaves `r0` untouched so the caller at `0208f104` keeps using the allocation address as the return. |
| `func_0208fe18` | Advance the player's two counters. Evidence: `0208fe18` returns zero when the cursor at `+0x9c` has reached the limit at `+0xa0`; otherwise it increments `+0x9c` and the wrapping counter at `+0xc4`, resets `+0xc4` to zero when it reaches the period at `+0xa8`, and returns one. The caller passes the player allocation through the shared work prefix, so the body casts to the full player view for the fields above `+0x7c`. |
| `func_02090030` | Bind a source record to the player and compute its two size deltas. Evidence: `02090030` stores the source at `+0x0c`, writes the source `+0x28..+0x24` span to `+0x04` and the `+0x2c..+0x24` span to `+0x08` (read back through the stored `+0x0c` pointer), clears the byte at `+0x10` and returns one. |

## Validation

All thirty-nine functions report 100% in objdiff against
`build/delinks/libs/NitroSDK/sdk_0208e1f0.o`. The full checksum gate still
reports every artifact byte-identical to the original, all repository unit
tests pass, and no assembly, `INCLUDE_ASM`, pragma instruction selection or
byte blob was used. `func_0208e500` carries a normal `volatile` qualifier on
its borrowed work pointer so the original VCOUNT-before-flag access order is
preserved; no volatile is used to bypass the compiler.

## Hard list

`func_0208e574` (208 bytes) is left in the delink. Its two 64-bit division
calls pass `(u64)b * 0x00ffb0ff` and `t * a`; the original object emits only
`umull` plus one `mla` for each product. mwcc 2.0/sp1p5 (the project compiler)
adds zero `mla` terms for the high words of the constant and 32-bit operands,
producing 228 bytes; sp2p2/sp2p3/sp2p4 still produce 212 bytes. The remaining
difference is the compiler's 64x32/constant multiply codegen, not the C
arithmetic. The function is reconstructed in this card's scratch work but is
not committed below 100%. A decomp.me scratch (`tools/decompme.py`, platform
`nds_arm9`) should focus on the two multiplies at `0208e5b4`/`0208e5d0` and the
elapsed-tick subtraction at `0208e610..0208e640`.

Additional variants tried on sp1p5 (all 228-232 bytes, none closer):
- the constants as `u32`/`s64` locals and as file-static `const` objects: they
  are propagated and lowered exactly like literals;
- `(u64)count * (u64)(u32)0x00ffb0ff` and a `static inline` 32x32 helper: the
  constant operand still gets both zero `mla` terms;
- splitting `q * rate` into `(u64)(u32)q * rate + ((u64)((u32)(q >> 32) * rate) << 32)`:
  this gives `mul` + `umlal` instead of the ROM's `umull` + `mla`.
sp1p5 emits a bare `umull` only when both operands are non-constant zero-extended
`u32` values. It always materialises the high word of the 64-bit scale with
`mov r3, #253`, but the ROM loads it from the literal pool (word `0x000000fd` at
+0xc8). That suggests this object came from a different compiler build.
Full reconstruction for the scratch (call order and register flow match the ROM;
only the multiply lowering differs). `func_0201f194` is the unnamed u64/u64
division helper: the ROM calls it directly and symbols.txt has no `_ll_udiv`.

```c
s64 func_0208e574(Sdk0208e1f0Work *arg)
{
    Sdk0208e1f0Work *work = func_0208e1f0();
    u32 rate = func_0208f188(arg);
    u64 total;
    s64 now;
    if (rate != 0) {
        u32 count = func_0208f1b8(arg);
        total = func_0201f194((u64)count * 0x00ffb0ff, func_0201f194(0x00ffb0ff, rate) * rate);
    } else {
        total = func_0208f1b8(arg);
    }
    now = func_02007550();
    return func_0201f194((s64)(work->unk_60 + 1) * 0xfd88400000LL, total)
         - (now - ((s64)work->unk_78 << 32 | work->unk_74));
}
```
