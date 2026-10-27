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
