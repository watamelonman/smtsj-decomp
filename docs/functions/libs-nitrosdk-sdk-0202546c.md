# sdk_0202546c

This unit combines NitroSystem G3D binary-resource accessors with the SRT
animation dispatch helper. The accessor source was identified from
[ntrtwl/NitroSystem `libraries/g3d/src`](https://github.com/ntrtwl/NitroSystem/tree/d636fb5d2b212e8736f09859fff447be2bd0ac85/libraries/g3d/src),
the same tree used by pret/pokeplatinum. The resource accessors come from
`binres/res_struct_accessor.c` and `res_struct_accessor_anm.c`; the release,
joint-animation and material-color routines come from `util.c`, `anm/nsbca.c`,
`anm/nsbma.c` and `anm.c`. Field offsets, dictionary lookups and the
BTX0/BMD0 signature checks agree with that source and with the original ARM
instructions. Original `func_` linker names are retained because symbol
configuration is human-owned.

## func_02025b14 — first data block (16 bytes)

Returns `header + blocks[0]`, where the block table starts at
`header + headerSize`. This is the model-set block for an NSBMD file
(`NNS_G3dGetMdlSet`). Evidence: callers treat the result as the dictionary
container whose dictionary starts at byte 8.

## func_02025b24 — texture block (64 bytes)

`NNS_G3dGetTex`. A one-block file returns its only block only when the
signature is `BTX0` (`0x30585442`); otherwise it returns null. Multi-block files
return `header + blocks[1]`.

## func_02025b64 — model by index (92 bytes)

Resolves the model-set block from the file header, then looks up the indexed
model dictionary entry and returns `modelSet + entry->offset`. Invalid headers
and out-of-range indices return null. Evidence: the caller passes a loaded file
handle and uses the result as a model resource.

## func_02025bc0 — texture name by index (44 bytes)

`NNSi_G3dGetTexPatAnmTexNameByIdx`: returns
`patAnm + ofsTexName + index * 16` when `index < numTex`, else null.

## func_02025bec — palette name by index (44 bytes)

`NNSi_G3dGetTexPatAnmPlttNameByIdx`: returns
`patAnm + ofsPlttName + index * 16` when `index < numPltt`, else null.

## func_02025c18 — frame value by frame (116 bytes)

`NNSi_G3dGetTexPatAnmFV`. The initial value index is
`(u32)(ratioDataFrame * frame) >> 12` (the original uses a logical shift), then
the walker steps backward while the current `idxFrame >= frame` and forward
while the next `idxFrame <= frame`. Returns the value covering the whole frame.

## func_02025c8c — track data by index (52 bytes)

`NNSi_G3dGetTexPatAnmDataByIdx`: performs the standard dictionary data lookup on
the animation's dictionary at byte 0x0c, returning the fixed-stride record or
null.

## func_02025d3c — clamped SRT frame dispatch (60 bytes)

Reads `frame` and `resAnm` from the `NNSG3dAnmObj` prefix (offsets 0 and 8),
clamps the fixed-point frame to `[0, numFrame * 4096 - 1]`, and forwards the
animation, data index, clamped frame and result block to `func_02026020`, the
SRT track evaluator defined later in this unit. The public `NNSi_G3dAnmCalcNsBta`
has the same object/result argument shape but no clamp; this build's variant
clamps before evaluation.

## func_020256a4 — resource default release (328 bytes)

`NNS_G3dResDefaultRelease`. A signature switch accepts the seven NSBMD/NSBTX/
NSBCA/NSBVA/NSBMA/NSBTP/NSBTA file kinds. NSBMD first resolves the model set and
texture block and releases the model-set binding through `func_02022244` when a
texture exists, then falls through to the shared texture path. That path
releases the palette key (`func_02021b94`), releases the texture and 4x4 keys
(`func_02021adc`), and frees each positive key through the `data_0213d5f0` /
`data_0213d5e8` providers. Animation-only files return without touching VRAM.

## func_02025cc0 — joint animation object init (124 bytes)

`NNSi_G3dAnmObjInitNsBca`. Stores the borrowed NSBCA resource and the default
joint callback (`data_0213d370`), sets `numMapData` from the model's node count,
clears the map halfwords, then walks the resource's SRT-tag offset array and
writes `(tag >> 24) | 0x100` for each node. The object must hold `numNode` map
halfwords; the resource and model remain caller-owned.

## func_02025d78 — model translation fallback (152 bytes)

`getMdlTrans_`. Reads the shared render state's command cursor and node-info
pointer, resolves the current node record, and either sets the joint result's
`TRANS_ZERO` flag or copies the three model translation words into
`result->trans`. The render state and node resource are borrowed.

## func_02025e10 — model scale/rotation fallback (144 bytes)

`getMdlScale_`. Resolves the current node record, skips translation and
rotation data according to the SRT flags (including the pivot form), then
tail-calls the render state's joint-scale callback with the result, the
remaining data pointer, the command cursor and the node flags. The callback and
node resource are borrowed.

## func_02026534 — interpolated joint translation track (348 bytes)

`getTransDataEx_`. Evaluates one joint translation track at a fixed-point frame.
The last frame uses the end-to-start interpolation option when the resource
sets it; other frames select the step-1/2/4 sample pair, interpolate with the
frame remainder and shift by the step. Both `fx16` and `fx32` arrays are
supported. The track data and animation resource are borrowed.

## func_02027448 — material alpha track (236 bytes)

`GetMatColAnmuAlphaValue_`. Evaluates one material-color alpha byte track:
constant, step-1, step-2 or step-4 sampling with the same last-interpolation and
3/4-vs-1/2 blending rules as the color tracks. The animation resource is
borrowed.

## func_02027534 — material-color animation object init (212 bytes)

`NNSi_G3dAnmObjInitNsBma`. Stores the default material callback
(`data_0213d37c`), sets `numMapData` from the model's material count, clears the
map halfwords, then walks the NSBMA dictionary names and maps each one to its
material index with `func_020259ac`. Unlike the NSBCA/NSBTA initializers this
routine does not store `resAnm`; the original omits that assignment. The object
must hold `numMat` map halfwords.

## func_02027608 — material color tracks (240 bytes)

`GetMatColAnm_`. Resolves the indexed material-color record and evaluates the
diffuse, ambient, emission, specular and polygon-alpha tracks through
`func_020272e0` and `func_02027448`. The packed color words preserve the
existing bit 15 and the polygon attribute's alpha field. Result storage is
caller-owned.

## func_020257ec — dictionary data by name (448 bytes)

`NNS_G3dGetResDataByName`. Returns the data record belonging to a 16-byte
dictionary name. Dictionaries with fewer than 16 entries scan linearly;
larger dictionaries walk the name-bit tree at `dict->node[0]`. Returns null
when the name is absent. Evidence: NitroSystem
`binres/res_struct_accessor.c`; `sdk_02021a10.c` passes texture and palette
names and uses the borrowed record.

## func_020259ac — dictionary index by name (360 bytes)

`NNS_G3dGetResDictIdxByName`. Same lookup as above but returns the entry index,
or -1 when the name is absent. Evidence: the material and texture-pattern
initializers use the index to fill their map tables.

## func_02025ea0 — model rotation fallback (384 bytes) — HARD

`getMdlRot_`. Reads the shared render-state command cursor, resolves the
current node record, skips translation data when present, then builds the 3x3
rotation from either the pivot form (two euler values plus `pivotUtil_` slots)
or the stored matrix. Left in the delink: the best source variant reaches
99.23% because the compiler swaps the two live callee-saved registers
(node pointer and pivot index) relative to the original. Tried the public
source, declaration/type permutations, local aliases, cached flags, dead
increments and every mwcc 2.0 service pack; all give the same instruction
sequence with the swapped registers. Needs a decomp.me scratch.

Attempt-1 retry notes (same 99.23% result): the pivot index must be
`(u32)((flag & 0xf0) >> 4)` (cast outside the shift gives the ROM's `asr`).
Declaration order, `register`, branch order, caller-side null checks and
alternative dictionary-lookup inlines do not move the swap. Two lookup shapes
do give the ROM's allocation (node in r5, pivot index in r4), but they change
the prologue: a node-info inline with no `info != 0` check (`data = lookup;
return data ? node : 0;`) is 8 bytes short, because it loses the ROM's second
`beq`. Initialising `data = 0` before the guarded lookup hoists an extra
`mov r4,#0`. The ROM shape needs both the info null check and that
allocation. A scratch should start from these two shapes.

## func_020263d4 — translation track (352 bytes)

`getTransData_`. Evaluates one joint translation track at a whole frame.
Step-1 tracks sample directly; step-2/4 tracks blend the two neighbouring
samples with the quarter-frame remainder, in both `fx16` and `fx32` arrays.

## func_02026690 — scale track (360 bytes)

`getScaleData_`. Evaluates one joint scale/inverse-scale pair at a whole frame.
Each sample holds two values; step-2/4 tracks average the neighbouring samples
with the same quarter-frame rules as the translation track.

## func_02026884 — scale track extended (404 bytes)

`getScaleDataEx_`. Fixed-point variant of the scale evaluator. The last frame
uses the end-to-start interpolation option when the resource sets it;
otherwise step-1/2/4 sampling interpolates with the frame remainder and shifts
by the step.

## func_02027174 — rotation record decode (364 bytes)

`getRotDataByIdx_`. Decodes one packed rotation record into a 3x3 matrix.
Pivot records carry two euler values and fill the `pivotUtil_` slots; ordinary
records pack five 21-bit matrix elements with their low bits spread across the
fifth word. Returns nonzero for the compact form, matching the original BOOL
result.

## func_0202546c — resource default setup (568 bytes)

`NNS_G3dResDefaultSetup`. Accepts the NSBMD/NSBTX texture-bearing signatures
and returns success for the five animation-only signatures. For NSBMD/NSBTX it
resolves the texture block, allocates texture, 4x4 texture and palette VRAM
keys through `data_0213d5e4`/`data_0213d5ec` with the required sizes from
`func_020219e8`, `func_020219fc` and `func_02021b28`, and frees already
allocated keys in reverse order when any allocation returns zero. On success it
assigns the keys, loads texture and palette through the kernel helpers, and for
NSBMD binds the model set through `func_02022194`. Unknown signatures return
zero. Evidence: NitroSystem `util.c`; the signature tree, key stores and
allocator call shapes agree with the original instructions.

## func_02026020 — joint SRT result evaluator (948 bytes)

`getJntSRTAnmResult_`. Resolves the joint tag at
`pJntAnm + sizeof(NNSG3dResJntAnm) + dataIdx * 2` and evaluates the tag's
translation, rotation and scale tracks into the caller-owned
`NNSG3dJntAnmResult`. Identity tags set all three result flags and skip track
reads; per-axis constant fields consume one word and animated fields consume two
words. Interpolation is selected by object flag bit 0 and frame remainder.
Rotation constants call `func_02027174` and derive the third matrix row by cross
product; model fallbacks call `func_02025d78`, `func_02025ea0` and
`func_02025e10`. The scale callback at render-state +0xe8 is called with the
six scale/inverse-scale words and the `SCALE_ONE` SRT flag. Evidence: NitroSystem
`anm/nsbca.c`.

## func_02026a18 — rotation track (1048 bytes)

`getRotData_`. Evaluates one joint rotation track at a whole frame. Step-1/2/4
sampling blends one or two packed records decoded by `func_02027174` with the
1/4 vs 3/4 weights chosen by `(frame & 2)`; rows 0 and 1 are normalized through
`func_020023e0`, while the third row is either cross-product-derived for the
compact form or blended and normalized separately. Evidence: NitroSystem
`anm/nsbca.c`; the packed index reads and normalizer calls agree with the
original instructions.

## func_02026e30 — rotation track extended (836 bytes)

`getRotDataEx_`. Fixed-point variant of the rotation evaluator. It handles the
last frame separately, blending toward frame zero when the resource sets the
end-to-start option, and otherwise applies step-1/2/4 interpolation with the
quarter-frame remainder before the same row normalization/cross-product logic.
Evidence: NitroSystem `anm/nsbca.c`.

## func_020272e0 — material color value (360 bytes)

`GetMatColAnmValue_`. Evaluates one packed material-color channel track at a
whole frame. Constant, step-1, step-2 and step-4 sampling are supported; the
R/B and G fields are averaged separately with `GX_RGB_*` masks so the low alpha
bit is preserved.

## Validation and hard list

Twenty-seven of the twenty-eight functions described here match at 100% in
objdiff; the checksum gate confirms the delink-based image is unchanged. No
behavioral tests were added because this matching-only card does not require
them. Hard list: `func_02025ea0` (`getMdlRot_`, 99.23%, register-allocation
permutation described above). It stays in the delink until a human resolves it
with `tools/decompme.py`.
