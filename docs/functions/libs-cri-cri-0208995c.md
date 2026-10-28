# libs/CRI/cri_0208995c — CRI player accessors and setup wrappers (M2-T589)

The delinked range 0208995c..0208a5ac is a CRI player unit. This card covers the
eight small entry points at its start, middle and end: five field accessors, a
state/source/store set of setters and three setup-path forwarding wrappers. The
rest of the range still links from the delinked object. No string, caller or
data table names the unit, so every symbol keeps its `func_<addr>` name; only
the private handle fields below carry names derived from instruction evidence.

## Layout

`Cri0208995cHandle` in `include/libs/CRI/cri_0208995c.h` exposes only the slots
these accessors touch. Evidence for each offset:

- +0x04 is a `CriBitStream *`: 02089de0 loads it and passes it to
  `func_0208a890`, whose parameter is the bit reader.
- +0x09 is a signed state byte: 02089d58 and 02089d84 store 1 and 0, 02089de0
  stores 2 or 3, and 0208a064 compares it with 1 and 2. The `ldrsb` in
  func_02089d48 confirms the signed byte width.
- +0x10 is a `CriBitStreamSource *`: 02089d58 passes it to func_0208a520,
  which copies it into the source slot (+0x04) of a `CriBitStream`.
- +0x24 is the whole-byte read count: 02089de0 computes
  `(func_0208a890(handle->reader) + 7) / 8` and stores the result there.
- +0x28 accumulates the block size after each decode in 02089de0.
- +0x30 is written only by func_0208a0d8. 020880bc installs that setter as the
  provider callback at data_02172528; the unit never reads the slot, so its
  meaning stays owner-defined.

The rest of the record is opaque in this header.

## Matched

| Function | Contract and evidence from the original ARM instructions |
| --- | --- |
| `func_02089d48` | `ldrsb r0, [r0, #9]` returns the signed state byte at +0x09. |
| `func_02089d50` | `str r1, [r0, #16]` stores the bit-stream source at +0x10. |
| `func_0208a08c` | `ldr r0, [r0, #0x24]` returns the whole-byte read count. |
| `func_0208a094` | `ldr r0, [r0, #0x28]` returns the accumulated block offset. |
| `func_0208a0d8` | `str r1, [r0, #0x30]` stores one caller word at +0x30. |
| `func_02089aa4` | `ldr ip,[pc]; bx ip` tail-calls func_02086e18 with r0/r1 unchanged. 02089ad4 passes the base/size pair from func_0208d8e8; only the base is consumed by the 02086e18 -> 02086c28 chain. |
| `func_02089ab0` | The same tail-call form targets func_02086e24, which stores the base in data_02175a08 + 0xc. 02089ad4 supplies the func_0208d910 pair. |
| `func_02089abc` | The same tail-call form targets func_02086e34, which forwards the base to func_0208995c (data_02175c30). 02089ad4 supplies the func_02087ef8 pair. |

All eight compile to the original 8-byte or 12-byte bodies exactly, including
the ABS32 literal relocations for the three forwarding wrappers.

## Hard list

None. Every function on this card matches at 100%.

No tests are required by this card: validation is objdiff at 100% for the eight
C functions plus the full-image checksum.

## M2-T590: global storage, child forwarding and request setters

A public-source search for CRI Nintendo DS decoder code found no matching
implementation. These bodies are reconstructed from the original ARM instructions
and the existing neighbouring CRI providers; neutral symbol names are retained.
The previous card's eight functions remain unchanged.

| Function | Contract and instruction evidence |
| --- | --- |
| `func_0208995c` | Store the borrowed pointer in `data_02175c30`; literal load, store, return. The slot is read by 0208997c. |
| `func_0208996c` | Store the borrowed pointer in the distinct `data_02175c2c` slot. |
| `func_02089ac8` | Tail-call 02086e40 with the base; setup-path size is unused, like the adjacent three wrappers. |
| `func_0208a09c` | Store r1/r2 at handle +0x50/+0x54; 02087f20 supplies the parent words +0x58/+0x5c. Their semantics remain unknown. |
| `func_0208a0a8` | Load the child pointer at +0 and tail-call 020873f4, which returns its signed byte at +0x1ab. |
| `func_0208a0b8` | Load the child pointer at +0 and tail-call 02087400, the frame-size query. Its provider ignores the argument, but this wrapper forwards it exactly as the original does. |
| `func_0208a0c8` | Load the child pointer at +0 and tail-call 0208742c with the caller's source; that provider copies eight bytes into child +0xa24. |
| `func_0208a0e0` | Store one at +0x0c, preserving r0. The pointer return documents the observed register contract consumed through 020880c8; no success-code meaning is inferred. |

The handle view now includes the borrowed child, the request word and the
caller pair. No storage is allocated or ownership transferred. The global
slots remain externally owned. No behavioural tests are required by this card;
validation passed: all eight functions are 100% in objdiff, all nine existing
tests pass, anti-cheat passes, and all checksum artifacts are byte-identical.
Hard list: none.


## M2-T591: state dispatch, clearing and field transfers

A public-source search found standalone ADX decoders, including
[libadx](https://github.com/sega-dreamcast/libadx), but no matching DS CRI
wrapper source. These implementations follow the original ARM instructions;
existing neutral symbol names are retained because no public identity is established.

| Function | Contract and instruction evidence |
| --- | --- |
| `func_0208a0ec` | Compare the caller word with zero and store exactly zero or one at handle +0x34. Explicit branches reproduce the original conditional move order. |
| `func_0208a1b4` | Load unsigned source bytes +2/+3, combine them big-endian and store a halfword at output +0x0e. No alignment requirement is imposed on the source. |
| `func_02089a2c` | Decrement the word at `data_02175c1c`; unsigned arithmetic preserves the original word wraparound. The counter's purpose remains unknown. |
| `func_02089a8c` | Tail-call memset provider 020119c0 with zero and literal byte count 0x814; the caller supplies writable storage. |
| `func_02089d84` | Call 02086f98 with the borrowed child at +0, then clear the signed state byte at +9. |
| `func_0208a504` | Accept null; otherwise clear the 44-byte bit reader through 020119c0, the same size used by 0208a520. |
| `func_0208a064` | Read signed state +9, call 02089de0 for two or 02089da0 for one, and return without a call for other values. |
| `func_0208a100` | Independently test two output pointers and copy the corresponding word from `data_0214895c` or +4. Outputs stay caller-owned. |

The output view exposes only its written halfword, and the handle now exposes
+0x34. No allocation or ownership transfer is added. All eight pass local
instruction/relocation comparison. Validation uses objdiff and the original-image
checksum; the card requires no new behavioural tests. Hard list: none.


## M2-T592: reset, setup, reference counts and byte-range splitting

A public-source search for CRI Nintendo DS player implementations found no
matching source. The [official CRI API reference](https://game.criware.jp/manual/native/adx2_en/latest/criapi_refman.html)
describes current APIs rather than these DS bodies. Reconstruction uses the
original ARM instructions and keeps the existing neutral symbol names.

| Function | Contract and instruction evidence |
| --- | --- |
| `func_02089d58` | Reset through 02089bac, install source into reader through 0208a520, bind child/reader through 02087054, then store state one at +9. |
| `func_0208997c` | Call 020899ac when the 02175c1c count is zero, then increment that word with unsigned wraparound. |
| `func_02089b7c` | Call 02086e7c when the distinct 02175c34 count is one, then decrement it with unsigned wraparound. |
| `func_02089bac` | Clear +0x0c and +0x1c..+0x2c; store 0x7fffffff at +0x30 and 0xffffffff at +0x38; clear +0x3c/+0x40. Borrowed pointers remain attached. |
| `func_02089da0` | Invoke source vtable +0x24 with kind one; return for signed results below 36. Otherwise call 0208706c and 02087268 on the child, then set state two. The existing vtable member name `atEnd` does not establish the meaning of this threshold. |
| `func_0208a020` | Copy a two-word byte range, clamp the prefix size with a signed comparison, subtract that size for the suffix, and use a null suffix pointer when the remainder is zero. The original reloads outputs, so no additional alias restrictions are imposed. |
| `func_02089a44` | Clear the caller-supplied byte extent; set +8/+4 to 64, copy global 02175c1c +4/+8 into +0x10/+0x0c, set byte zero to one, and return the work pointer. The caller must provide storage for the setup prefix. |
| `func_02089cf8` | Accept null; otherwise detach and reset a non-null reader, detach and release a non-null child through 02086f60, then clear 88 handle bytes. |

All eight match the original instructions and relocations exactly. No new
behavioural tests are required by this card; objdiff and checksum validate the
reconstruction. Hard list: none.


## M2-T593: global setup, work-area registration and big-endian decoding

A public-source search for a CRI Nintendo DS player implementation again found no
matching source. These bodies are reconstructed from the delinked ARM instructions;
the existing neutral symbol names are retained because no string, caller or data
table establishes a public identity.

| Function | Contract and instruction evidence |
| --- | --- |
| `func_020899ac` | Return when `data_02175c1c` +0x0c is nonzero (`cmp`/`msrne`). Otherwise align the pointer from `data_02175c2c` up to a 32-byte boundary, store it at +0x04, and copy 1025 bytes backwards (indices 1024..0, `ldrsb`/`strb` loop with `bpl`); repeat for `data_02175c30` into +0x08 with 4097 bytes (4096..0); finally set +0x0c to one. |
| `func_0208a27c` | Combine source bytes 0/1 big-endian into a signed halfword count, then read the second halfword only when that count is positive (`ldrsh`/`ble`). Copy signed bytes 4, 6, 8 and 10, and copy the following byte only when the preceding signed byte is positive (`ldrsbgt`/`strbgt` pairs). |
| `func_0208a128` | Copy source bytes 0..3 as signed bytes, assemble big-endian words from bytes 4..7 and 8..11, a big-endian halfword from bytes 12/13, and signed bytes 14/15 to output +0x3c/+0x3d. |
| `func_0208a520` | Accept null. Otherwise clear 44 reader bytes, store the source at +0x04, clear +0x10, call source vtable +0x24 with kinds 1 and 0, store the signed sum at +0x14 and one quarter of it at +0x18, clear request/buffer/remaining/cursor fields, and set word +0 to one. |
| `func_0208a464` | Reject storage smaller than 52 bytes (`cmp r2,#52`/`movcc`). Align the work pointer to eight bytes, initialize the same reader fields as 0208a520, and return the reader instead of a status. |
| `func_0208a1c8` | Decode two big-endian halfwords and four big-endian words from source bytes 0..19 into caller-owned output. |
| `func_02089be4` | Align the work pointer to eight bytes, clear 88 handle bytes, and require 52 bytes for the reader at handle+95 rounded up to eight bytes. Construct the reader through 0208a464, require 4688 bytes for the child, and construct it through 02086ea0. On short storage reset an already-built reader and return null. On success store the count at +0x0a, the source at +0x10, copy the parameter words from +0x14, clear state +0x09, call 02089bac, clear +0x48..+0x54 and set byte +0x08 to one. |
| `func_02089ad4` | On the first reference, obtain three base/size pairs from 0208d8e8, 0208d910 and 02087ef8 and a fourth pair from the two `data_0214895c` words, forward each pair to the corresponding setup wrapper, start the provider through 02086e4c, then increment `data_02175c34`. The two volatile samples of `data_0212ed0c` preserve the original's repeated read of that word; their values are unused. |

The two reads of `data_0212ed0c` use an external volatile word because the
relocation table shows that address holds a pointer to `data_0214892c`, but the
delink provides no symbol for the pointer object itself. Per DEC-535 the human
symbol configuration must add `data_0212ed0c` together with that relocation
before the TU is marked complete; an absolute-address read shifts the register
allocation and only reaches 99.52%. All eight functions are at 100% in objdiff.
The full-image checksum and anti-cheat gates pass. Hard list: none.


## M2-T594: state-two frame decode and 0x8000-tagged block parser

No public/known CRI implementation matching these two bodies was identified;
the reconstruction follows the delinked ARM instructions and the existing
neighbouring CRI providers, keeping the neutral symbol names.

| Function | Contract and instruction evidence |
| --- | --- |
| `func_02089de0` | One state-two decode step. Divide `0208a0a8(handle)` (the signed unit count, `asr`/`add`/`asr` sequence) by eight, call the +0x14 source's `atEnd(0)` and stop while `atEnd(0) / unit < 0208a0b8(handle)`. A non-zero `0208733c` first drains `02087268`: result one either clears +0x28 or writes state three when +0x34 is clear, and result minus one returns. Otherwise `request(0, frames * unit)` fills an 8-byte chunk pair; a `chunk.size / unit != frames` mismatch returns through `unread(0)`. The matching path decodes through `02087350(player, data, 0, frames)`, clamps the byte count to zero while +0x20 is below 480, limits it by `0208740c(player)` and +0x28, splits `chunk` at `size * unit` into `rest`, optionally delivers the block through the +0x50 hook, then calls `release(1)`/`unread(0)`. Finally +0x20/+0x2c/+0x3c add the decoded byte count, +0x24 becomes `(0208a890(reader) + 7) / 8`, +0x28 adds the delivered size, and the optional +0x48 hook runs when +0x3c reaches the non-negative +0x38 limit before state three is set at the +0x28 limit. |
| `func_0208a2fc` | Parse an 0x8000-tagged block. Optional `length` is cleared, a source shorter than four bytes returns -1, a tag other than 0x8000 returns -4, and the big-endian byte count at +2 is stored through `length`. A null `block` returns zero after reporting the length. The declared block must fit (`size < remaining + 4` returns -2) and be at least 22 bytes (`remaining - 6 < 16` returns -2). `0208a128` decodes the 16-byte header; the data pointer then advances 20 bytes and the extent loses 22. A header type byte of four adds a 12-byte extension. Fewer than four bytes left returns zero; otherwise `0208a1b4` fills the record count at block +0x0e, `0208a1c8` decodes that many 20-byte records at +0x10 from one unchanged source pointer, and `0208a27c` decodes `block->bytes[3]` 12-byte pair records at +0x24 while skipping each pair record that does not fit. All short-data exits return zero. |

The two decoders share the block view added to `include/libs/CRI/cri_0208995c.h`:
+0x00..+0x0d header bytes/words/halfword, +0x0e record count, +0x10 the first
20-byte record, +0x24 the first 12-byte pair record and +0x3c/+0x3d the two
signed header tail bytes. The +0x14 caller word is the source object used by
`02089de0`, while +0x10 remains the reader source installed by `0208a520`; see
DEC-536 for the long-typed record stride that keeps the original `smulbb`
sequence. Both functions are at 100% in objdiff, all other functions in the TU
stay at 100%, and the checksum and anti-cheat gates pass. Hard list: none.
