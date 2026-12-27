# libs/NitroSDK/sdk_02058a1c

Public-source lookup: searched the repository's reconstructed NitroSDK/MSL units and the
existing prior-art notes for these global accessors, path/pool helpers and draw/texture
helpers. The functions reference unnamed BSS globals and a game-owned canvas/entry layout,
so no matching public implementation was identified; the "CreateTex %dx%d" string at
data_02143bbc is the only naming evidence. The split's NitroSDK directory alone does not
prove SDK provenance. Existing `func_` symbols are retained because symbol configuration is
human-owned; contracts below come from the original ARM instructions.

| Function | Evidence and contract | Result |
| --- | --- | --- |
| `func_02059cd8` | Stores three consecutive words at `data_02169968` with one `stm`; callers own the values. | 100% |
| `func_0205a990` | Returns the address of the pool header at `data_0216a0f4` (count at +0, record base at +4). | 100% |
| `func_0205aa54` | Tail-calls `func_02008848(records, 0, 92)`, clearing one 92-byte pool record. | 100% |
| `func_0205aa68` | Calls `func_0205a990` and returns the pool count at offset +0. | 100% |
| `func_0205accc` | Adds 28 to its argument and returns the resulting member address inside the caller's object. | 100% |
| `func_0205ad0c` | Stores its second argument at object +0x50 and its third at +0x4c; the object is caller-owned. | 100% |
| `func_0205ad6c` | Returns the address of the path buffer at `data_0216a100`. | 100% |
| `func_0205ad8c` | Loads the pointer at `data_0216a0fc` and returns its value; the pointed-to storage is provider-owned. | 100% |
| `func_0205ad18` | Copies the object words at +0x50 and +0x4c into the caller's two out pointers. | 100% |
| `func_0205ad78` | Stores its first argument at `data_0216a0fc` +0x00 and its second at +0x84. | 100% |
| `func_0205ad9c` | Calls `func_0205ad8c` and returns the 24-byte table entry selected by the index (`mla` by 0x18). | 100% |
| `func_02058af8` | Returns the +0x15 byte of table entry `index` as a 0/1 boolean. | 100% |
| `func_02059ce8` | Fills `data_02143bb0`: +0x08 = first arg, +0x04 = second arg, +0x00 = 16. | 100% |
| `func_02059c4c` | Uses `index >> 7` as the 24-byte table page and returns record `index & 0x7f` of its 12-byte array. | 100% |
| `func_02059ea8` | Tail-calls `func_02008904(src, state->+0x14->+0x10, state->+0x30)`, a bulk copy. | 100% |
| `func_02059ec8` | Tail-calls `func_02008644(value, state->+0x14->+0x10, state->+0x30)`, a bulk fill. | 100% |
| `func_02058a64` | Scans a 128-entry 24-byte table and returns the first index whose +0x00 pointer is null, else -1. | 100% |
| `func_02058b78` | Fills an object prefix from seven arguments: +0x0c/+0x10 both take the fourth, +0x1c/+0x20 clear, halfword flags +0x34/+0x36 become 1 (`stmib` groups +0x04/+0x08). | 100% |
| `func_02059d04` | Clears the +0x38 word of all 32 slots in the 60-byte `data_02169974` table. | 100% |
| `func_02059d2c` | Returns the first index whose `data_02169974` +0x38 word is zero, else -1. | 100% |
| `func_02059e7c` | Null-safe release: frees the object's +0x28 pointer through `func_02053000`, clears +0x28 and +0x38, then returns 1. | 100% |
| `func_0205a99c` | Returns pool record `index` (`records + index*92`); an out-of-range index calls `func_02007e94` (OS_Terminate). | 100% |
| `func_0205a9d0` | Resizes the pool: allocates `count*92` bytes, clears them with `func_02008848`, then stores the count. | 100% |
| `func_0205acd4` | Calls `func_0205aa78` on the object's +0x0c region with a scratch word and returns +0x1c advanced by the reported length. | 100% |
| `func_02058bb8` | Fills a descriptor prefix: +0x00/+0x04/+0x08 take the format and first two coordinates, +0x0c/+0x10 the next two, +0x18 the stride, +0x14/+0x1c/+0x20 clear, and the +0x34/+0x36 halfword flags become 1. | 100% |
| `func_02058bf8` | Same descriptor shape with bit 15 forced in +0x00, +0x0c/+0x10 set to 1.0f, and the stride/width/height values stored at +0x18/+0x1c/+0x20 in the original order. | 100% |
| `func_02058a1c` | Releases table entry `index`: removes the +0x00 animation link from the render object at `+0x04 + +0x08*92` (evidence: `func_02021994` is NNS_G3dRenderObjRemoveAnmObj), frees the link, and clears the slot. | 100% |
| `func_02058b14` | Stores `value*4096` in the entry's +0x00 state, then compares it with the halfword bound at state->+0x08+4: below the bound the value stands, a one-shot entry (+0x14 == 1) clears it, otherwise it becomes one page under the bound and +0x15 is raised. | 100% |
| `func_02058f84` | Submits a packet through the provider at work[index>>7]->+0x14 when the provider accepts it; the low seven bits select the slot (`func_02058fd0` takes provider,index,packet). | 100% |
| `func_0205aa08` | Scans the 92-byte pool records for the first one whose +0x58 byte is clear, returns that record, and returns null when all are in use. | 100% |
| `func_0205ac68` | Binds a transfer: stores the two caller words at +0x0c/+0x10, copies 16 bytes to +0x18, parses the two halfword results at +0x28/+0x2a, and marks +0x58. | 100% |
| `func_0205ad2c` | Copies at most 127 bytes of source into `data_0216a100` (strncpy) and appends a `/` when the resulting last character is not a separator (strlen evidence in the MSL/NitroSDK providers). | 100% |
| `func_02058a90` | Advances entry `index`'s state value by 0x1000 and applies the same bound clamp as `func_02058b14` (one-shot wrap to zero, otherwise one page under the bound plus the +0x15 flag). | 100% |
| `func_02058e9c` | Builds a `func_02058b78` descriptor on the stack and submits it through `func_02058f84` with the `func_0205ad8c` work, bracketed by geometry MTX_PUSH (`0x04000444`) and MTX_POP of one level (`0x04000448`). | 100% |
| `func_02058f10` | Same submission with the `func_02058bf8` descriptor. | 100% |
| `func_02059c70` | Returns halfword `field` 0..5 of the `func_02059c4c` record (jump table), zero for other fields. | 100% |
| `func_02059ee8` | Finds `value` in the halfword table at state->+0x14->+0x10 (state->+0x30 bytes, entry 0 skipped); when absent, stores it in the first slot equal to entry 0 and returns that index, else -1. A separate second-loop counter reproduces the original registers. | 100% |
| `func_02059f70` | Returns early unless `func_0205b36c` accepts the state, calls `func_020598ac(state->+0x14, flag bit 19 ? 0 : 1)`, then forwards to `func_02059ff0` with a zero third argument. | 100% |
| `func_0205a18c` | Reads texel (x, y) with row width `8 << params->+0x10`: format 2 is 2-bit, 3 is 4-bit (low nibble first), 1/4/6 are bytes, others zero; numbering follows GX_TEXFMT. Declaring the width before the data pointer reproduces the original registers. | 100% |
| `func_02058c3c` | Builds a 56-byte descriptor (format \| 0x28000, x, y, the float scale twice, two caller words, then a size and bounds from the pool record bound at `func_0205ad9c(index)`+0x14, halfwords +0x28/+0x2a) and submits it via `func_02058f84(index << 7, ...)` between the 0x04000444/0x04000448 matrix push/pop writes. The caller in `src/game/unit_020b6570.c` passes 1.0f as the scale. | 100% |
| `func_02059804` | Resets two adjacent four-entry tables of 20-byte vertex records (`data_02169918`, `data_021698c8`) to the corners of a +/-2048 square; the second table's +0x10 words become -1. | 100% |
| `func_02059ff0` | Builds a descriptor from a four-word bounds block (size then bounds), with scale 2.0f when flag bit 7 is set and 1.0f otherwise, and submits it as slot 0 with no work. `state` and the third argument are not read. The original ORs `flags` into word 0 a second time, as in the C. | 100% |
| `func_0205a21c` | Fills the whole canvas buffer with `value` replicated for its texel format (2-bit, 4-bit or byte; other formats call `func_02007e94`); the byte count comes from `func_0205aa78` on the canvas parameter block at +0x18. `value` is a `u8` (no masking in the original). | 100% |
| `func_0205adb4` | Takes a free pool record (`func_0205aa08`), parses the data's two halfwords into +0x28/+0x2a, copies 16 bytes to +0x18, copies an optional source's +0x08/+0x0c/+0x00 to +0x0c/+0x10/+0x54, sets +0x58 and clears +0x59; null when no record is free. | 100% |
| `func_020598ac` | Writes TEXIMAGE_PARAM (0x040004a8: draw state +0x00/+0x18/+0x1c/+0x20; flag bit 16 sets repeat S/T, bit 19 clears colour-0 transparency, bit 18 writes the fixed 0x60030000 instead), PLTT_BASE (0x040004ac: +0x04, or +0x08 with bit 22; only when bit 18 is clear) and POLYGON_ATTR (0x040004a4: cull field 3, or 2 with bit 20; polygon mode 1 with bit 21; display word +0x00, polygon ID +0x54 and alpha +0x55 from `func_02057dc0`). | 100% |
| `func_020599c4` | Writes four 20-byte corners (x0,y0),(x0,y1),(x1,y1),(x1,y0) in 4096ths, each shifted by the display scroll value at data_0215f05c+0x1c modulo the rectangle width/height; flags bits 8/9 pick the positive/negative horizontal remainder and bits 10/11 the vertical one. | 100% |
| `func_02059d5c` | Allocates a texture into the first free data_02169974 slot: stores format and size shifts at +0x18/+0x1c/+0x20, names it with `func_02013c3c` and "CreateTex %dx%d" (data_02143bbc), creates the entry, parses the +0x18 parameter block, allocates and clears the two data halves and links them at entry +0x0c/+0x10/+0x58; returns the slot or null after `func_02007e94`. | 100% |
| `func_02059ae8` | Flips four 20-byte corners by swapping pairs with a -0x1000 offset; flags 0x1000/0x2000/0x4000 select the horizontal, vertical or combined swap sequence. | 100% |
| `func_02058d04` | Builds a 56-byte draw descriptor from a record, mode, coordinates, scale and flags, fills the bounds from the record's +0x50 table or +0x28/+0x2a fallback, selects a geometry mode and submits slot 0 between the matrix push/pop writes. | 100% |
| `func_0205a3d8` | 4-bit texel blit that writes only zero destination texels, with the style colour override. | 100% |
| `func_0205a508` | 2-bit texel blit that overwrites destination texels, with the style colour override. | 100% |
| `func_0205a644` | 2-bit texel blit that writes only zero destination texels, with the style colour override. | 100% |

No new module boundary was added: the borrowed global, table and object views live in the source
file, and the original linker symbols keep their relocation targets. The new functions add a
92-byte pool-record view and two entry/state views for the scaled-value and transfer helpers.
The latest functions add a texture/parameter view for the texel reader and a caller source view
for the record binder, and extend the record view with the +0x54 word and +0x59 byte.
M2-T968 adds a layer-entry view (+0x14 pool record), a vertex-record view, a canvas view and a
four-word bounds view; the descriptor's +0x0c/+0x10 words are now typed as float scales (the
existing `func_02058b78`/`func_02058e9c` scale parameters became `float`, still byte-identical).
M2-T969 adds a draw-state view for `func_020598ac`, a 20-byte corner view for `func_020599c4`,
and extends the 60-byte slot view with the +0x18 parameter block, the +0x28 allocation, the
+0x2c/+0x30 byte sizes and the +0x34/+0x36 dimension halfwords for `func_02059d5c`.

The three M2-T969 blits borrow a source rectangle with exclusive right and bottom edges
and a destination origin at offsets +8 (x) and +0 (y). The format switch in the inline
source reader lets MWCC specialize the packed reads for each blit. A positive colour
replaces only nonzero source indices. The 2-bit writer narrows both the shifted value
and the mask to bytes. In `func_0205a644`, a volatile destination read preserves the
separate empty check and byte reload observed in the original instructions.

## M2-T970

- `func_0205aa78` (496 bytes, 100%) decodes GX size codes 0 through 7 into
  8 through 1024 pixels. Each output is optional. Formats 2 and 3 pack four
  and two pixels per byte and use 8 and 32 palette bytes respectively.
  Formats 4, 1 and 6 use one byte per pixel and 512 palette bytes. The
  offset calculation in `func_0205acd4` and extent stores in `func_0205ac68`
  establish the output order. The local NitroSDK sources yielded no matching
  implementation for this descriptor.

## Hard list

Five functions remain delinked because register allocation or instruction scheduling still
differs.

- `func_0205a0d8` (plot one texel; formats 2/3/1-4-6): every case matches except the 2-bit
  case, where the original puts the index in r2 and the shift in ip (ours swap them). Tried:
  inline expressions, `index`/`shift` declaration order swapped, a `u8 mask` local, computing
  the shift first.
- `func_0205a2cc` (4-bit masked blit): the prologue, the format check and the spill layout
  (h at sp, width at sp+4) match with inline get/set-texel helpers and `width` declared first.
  The inner loop still differs: ours fuses `and #15; cmp #0` into `ands` (or adds `ands #255`)
  and stores through a separately computed `index >> 1`. Tried: plain code, s32/u32/u8 texel,
  a u8 getter return, a ternary setter.
- `func_0205a788` / `func_0205a888` (byte blit; 888 only fills zero destination texels): the
  format-check layout matches when written as `if (fmt == srcfmt) { if (fmt != 1 && fmt != 4
  && fmt != 6) { panic; return; } } else { panic; return; }`. The loop bodies differ only in
  register colouring (original: out r4, w r5, texel r6, i r7, j r8, src width fp, src lr) and in
  where `movgt` (colour override) is scheduled. Tried: inline 8-bit get/set helpers and several
  declaration orders.

- `func_02058fd0` (2100 bytes, delinked) selects an 8- or 12-byte frame,
  prepares the four corners, writes translation, rotation and scale, then
  submits the quad through `func_0205798c`. An m2c-based draft reached 98.27%
  with individual rectangle field copies, layer arguments on the depth reads,
  unsigned 16-bit angle narrowing and inline matrix writes. MWCC assigned
  the frame to r4 and x offset to r5 instead of r5 and fp. The offset-only
  translation and sine/cosine loads also differed in scheduling. Tried varying
  offset types, factoring the depth conversion and a bounded decomp-permuter
  search. The best permuter candidate read an uninitialized offset on flag 4
  and was discarded. Start a scratch with the layer-dependent depth calls
  and preserve the three distinct translation branches.

A decomp.me scratch for each (tools/decompme.py) is the suggested next step. No tests were
added because this card uses instruction matching and the ROM checksum as its oracle.
