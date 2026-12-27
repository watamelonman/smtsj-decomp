# sdk_0208e1f0 (M2-T887 through M2-T892)

These cards reconstruct forty-five functions of the delinked
`libs/NitroSDK/sdk_0208e1f0.c` range (`0x0208e1f0..0x02090068`). A search of
this repository and the known public reconstructs (pret/pokeplatinum, zeldaret
NitroSDK) found no matching source for this unit, so the bodies are written
from the delinked ARM instructions and relocations. The translation unit stays
linked from `config/arm9/delinks.txt` until a human marks it `complete`.

The unit operates on the BSS singleton `data_02175ce8`, returned by
`func_0208e1f0`. `include/libs/NitroSDK/sdk_0208e1f0.h` exposes a borrowed
prefix view with only the members read by the singleton accessors: the word at `+0x18`, the
halfword count at `+0x1e`, the words at `+0x20` and `+0x28`, the mode flags at
`+0x32`/`+0x33`, the word at `+0x34`, the sequencer words at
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
| `func_0208f230` | Return `func_0208fc94(work, dst, pitch, mode) == 1`, or 0 for null. Evidence: identical shape calling `func_0208fc94` at `0208f230..0208f250`. |
| `func_0208f254` | Return `func_0208fe18(work) == 1`, or 0 for null. Evidence: identical shape calling `func_0208fe18` at `0208f254..0208f274`. |
| `func_0208f290` | Return `func_0208fe68(work, dst) == 1`, or 0 for null. Evidence: identical shape calling `func_0208fe68` at `0208f290..0208f2b0`. |
| `func_0208fa54` | Return 0 when the `+0x20` word is zero; otherwise return 0x80 when the `+0x28` word is non-zero and 0x100 when it is zero. Evidence: `ldr r1, [r0, #0x20]` and the early return at `0208fa54..0208fa60`, then `ldr r0, [r0, #0x28]` with `movne`/`moveq` at `0208fa64..0208fa74`. |
| `func_0208f050` | Pass the module version string to the empty provider `func_02000b9c`, then forward the three saved arguments to `func_0208f328` and return its result. Evidence: the literal `0x02000bdc` loaded at `0208f058` (BuildInfo + 0x3c, the Mobiclip identifier) before the first call, and the `r6`/`r5`/`r4` restores before the second. The literal has no relocation in the original object, so it stays a plain address (See DEC-028, DEC-545). The file declares `func_02000b9c` locally with the version-string pointer observed at the call site, because the provider's own header declares it with no parameters; the provider stays untouched. |
| `func_0208e3a8` | Stop timers for channels 0 and 1 plus alarm 0 when work +0x32 is nonzero, or for channel 0 alone when zero. Send sound command 27 with the same channel mask, then flush. Evidence: `ldrb r0, [r0, #0x32]` at `0208e3c0` selects `func_02009350(3, 0, 1, 0)` / `func_02009414(3, 0)` when non-zero and `func_02009350(1, 0, 0, 0)` / `func_02009414(1, 0)` when zero, followed by `func_020098c0(1)`. |
| `func_0208e500` | Start the deferred playback hand-off once VCOUNT reaches the blank window. Evidence: `0208e500` reads VCOUNT (`0x04000006`), tests work `+0x58 == 1` and VCOUNT >= 192, then calls `func_0208e408`, clears `+0x58`, and ORs bit zero into the DTCM IRQ-check word at `data_027e0000 + 0x3ff8`. The work pointer is volatile so the original VCOUNT-before-flag load order is preserved. |
| `func_0208e8f0` | Return one when three guards pass, otherwise zero. Evidence: `0208e8f0` returns zero when work `+0x34 == 1`, when `func_02053800(0, mask)` finds no newly pressed input bits on device 0, or when work `+0x33` is set. It then takes the low tick delta from `+0x74`, scales it by 64 and divides by 33514 (literal-pool magic `0x7d269b01`, shift 14). The final `lsrs r0, r1, #4`/`movpl`/`movmi` tests the sign of `value >> 4`. A logical shift by four always leaves the sign clear, so this path always returns one. The `(s32)(value >> 4) >= 0` source form keeps the original instructions; it does not test an elapsed-time threshold. |
| `func_0208e964` | Report whether L, R, SELECT and START are all held on input device 0. Always return zero while work +0x33 is set. See sdk_020535cc.h. The four calls to `func_020537b8` test masks 0x200, 0x100, 4 and 8 respectively. |
| `func_0208f2e4` | Initialize the 0xd8-byte player allocation. Evidence: `0208f2e4` clears the words at `+0x00`, `+0x58..+0x74` and `+0x94` in the order `+0x5c`, `+0x60`, `+0x68`, `+0x6c`, `+0x70`, `+0x74`, `+0x64`, `+0x58`, `+0x94`; it leaves `r0` untouched so the caller at `0208f104` keeps using the allocation address as the return. |
| `func_0208fe18` | Advance the player's two counters. Evidence: `0208fe18` returns zero when the cursor at `+0x9c` has reached the limit at `+0xa0`; otherwise it increments `+0x9c` and the wrapping counter at `+0xc4`, resets `+0xc4` to zero when it reaches the period at `+0xa8`, and returns one. The caller passes the player allocation through the shared work prefix, so the body casts to the full player view for the fields above `+0x7c`. |
| `func_02090030` | Bind a source record to the stream and compute its two size deltas. Evidence: `02090030` stores the source at `+0x0c`, writes the source `+0x28..+0x24` span to `+0x04` and the `+0x2c..+0x24` span to `+0x08` (read back through the stored `+0x0c` pointer), clears the byte at `+0x10` and returns one. |
| `func_0208e408` | Scale elapsed ticks by 64/33514, fade master brightness and sound channels 0 and 1 when +0x34 is set, then alternate display modes 6 and 2 using +0x54. |
| `func_0208e7f8` | Decode the packet and refill one or two PCM buffers. Each block flushes twice the sample count in bytes and wraps at the block count times the sample count. |
| `func_0208ef28` | Install the VBlank handler, reset LCDC VRAM and fill both engines' OAM and palettes. The destinations are 0x06800000, 0x07000000 and 0x05000000 plus the sub-engine offsets. |
| `func_0208f8d4` | Close and destroy the stream, free decoder and plane arrays, then clear the owned buffer pointers. The outer allocation remains with the caller. |
| `func_0208fbb0` | Dispatch the decoder at +0x38, skip four extra bytes for flagged N3 packets, save decoder +0x3b4 and rotate six references modulo +0xa8. |
| `func_0208fc94` | Select raw planes or allocate and filter two temporary planes. Convert with twice the supplied pitch and advance the output counters only on success. |

The ROM build identifier names Actimagine Mobiclip SDK V1.1.0. No matching
implementation was found in the local SDK, pret or zeldaret references.

## M2-T893 functions

Names stay neutral. All five match in objdiff.

| Function | Behaviour and evidence |
| --- | --- |
| `func_0208e1fc` | Flush the PCM ring buffers and start one looping PCM16 channel per audio track. Evidence: the ten-argument call to `func_0200947c` follows SND_SetupChannelPcm, with timer `0xffb0ff / rate` and pans 0/127 (stereo) or 64 (mono). |
| `func_0208e644` | Alarm handler: present the next frame, skip conversion when few frames are queued, and re-arm itself. Evidence: it passes its own address to `func_02007808`; `+0x64..+0x70` count skipped and per-mode frames. |
| `func_0208e9cc` | Play a movie file: reserve arenas, open the player, prefill twelve blocks, then loop until end of stream, key skip or reset chord, handling the lid bit at `0x027fffa8`. Reached through `func_0208f044`. |
| `func_0208f328` | Open a `MODS` stream (the header bytes are compared with `MODS`, `N2`/`N3`, size 10), skip the N3 chunk list to `HE`, allocate decoder, planes, packets and audio state, and preload the first packet. |
| `func_0208fe68` | Decode the next audio block for one channel by codec, then advance the channel index and block counter. Evidence: the `+0x1c` codec dispatch and `+0x1e` channel wrap. |

## M2-T892 hard list

- `func_0208f080` (96.23%) allocates a 20-byte stream and a 216-byte player.
  On failed source binding, MWCC loads the method table through r4 before
  moving the stream to r0. The original moves first and loads through r0.
  Separate stream aliases and an inline release helper produced the same order.
- `func_0208fa78` (99.74%) swaps packet buffers and splits a header at bit 14.
  At the indirect read, MWCC uses ip for the size and r2 for the method table
  where the original uses r2 and r3. Reordering buffer, size and method locals
  and introducing an inline read helper did not resolve allocation.

Both remain delinked. Use `python3 tools/decompme.py scratch <function>` to
inspect the original call sequences.


## Validation

All fifty functions report 100% in objdiff against
`build/delinks/libs/NitroSDK/sdk_0208e1f0.o`. The full checksum gate still
reports every artifact byte-identical to the original, all repository unit
tests pass, and no assembly, `INCLUDE_ASM`, pragma instruction selection or
byte blob was used. `func_0208e500` carries a normal `volatile` qualifier on
its borrowed work pointer so the original VCOUNT-before-flag access order is
preserved.

## Hard list

`func_0208e574` (208 bytes) computes the next playback deadline minus elapsed
ticks. The original remains linked from the delink. The literal words at
`0208e63c` and `0208e640` are 0x7fd and 0x88400000. The correct combined
scale is **0x7fd88400000**. The load pair at work +0x74/+0x78 supplies the
start tick. Compute elapsed time before the final division to reproduce the
subtract-with-borrow sequence at `0208e608..0208e614`.

The initial C scored 58.81%. On mwccarm 2.0/sp1p5 the direct products below
emit redundant multiply-adds for zero high words. Splitting the denominator
into low and high words reproduced the ROM's UMULL and MLA. A scratch
experiment casting the scale through a pointer also eliminated the extra
multiply-adds on the numerator, but produced 196 bytes with different moves
around the first division. That cast has no basis in the playback data.
For a future scratch, focus on the zero held in r5 across the count call
and the quotient moved to r5/ip at `0208e5b8..0208e5c0`.

Reconstruction for `tools/decompme.py` with `func_0201f194` as unsigned
64-bit division and a 64-bit start tick at work +0x74:

```c
s64 func_0208e574(Sdk0208e1f0Work *arg)
{
    Sdk0208e1f0Work *work = func_0208e1f0();
    u32 rate = func_0208f188(arg);
    u64 total;
    u64 elapsed;

    if (rate != 0) {
        u32 count = func_0208f1b8(arg);
        u64 quotient = func_0201f194(0xffb0ff, rate);
        total = func_0201f194((u64)count * 0xffb0ff, quotient * rate);
    } else {
        total = func_0208f1b8(arg);
    }
    elapsed = func_02007550() - work->baseTick;
    return func_0201f194((s64)(work->unk_60 + 1) * 0x7fd88400000LL, total) - elapsed;
}
```
