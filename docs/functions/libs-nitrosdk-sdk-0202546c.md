# sdk_0202546c

This unit combines NitroSystem G3D binary-resource accessors with the SRT
animation dispatch helper. The accessor source was identified from
[ntrtwl/NitroSystem `libraries/g3d/src/binres/res_struct_accessor.c` and
`res_struct_accessor_anm.c`](https://github.com/ntrtwl/NitroSystem/tree/d636fb5d2b212e8736f09859fff447be2bd0ac85/libraries/g3d/src/binres),
the same tree used by pret/pokeplatinum. Field offsets, dictionary lookups and
the BTX0/BMD0 signature checks agree with that source and with the original ARM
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

## Validation and hard list

All eight functions match at 100% in objdiff; the checksum gate confirms the
delink-based image is unchanged. No behavioral tests were added because this
matching-only card does not require them. Hard list: none.
