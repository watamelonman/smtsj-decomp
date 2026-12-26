/* NitroSystem G3D binary-resource accessors and SRT-animation dispatch.
 * Original linker names are retained because symbols.txt is human-owned. */
#include "libs/NitroSDK/sdk_0202546c.h"

#define SDK2546C_SIG_BTX0 0x30585442
#define SDK2546C_FX32_SHIFT 12

/** Evaluate the SRT tracks of one material into caller-owned result storage;
 *  the fourth argument is the result block. Defined later in this unit. */
extern void func_02026020(const Sdk2546cResTexSRTAnm *anm, u32 dataIdx,
                          s32 frame, void *result);

/* Return the first data block of the file; this is the model set for NSBMD. */
void *func_02025b14(const Sdk2546cFileHeader *header)
{
    const u32 *blocks = (const u32 *)((const u8 *)header + header->headerSize);

    return (u8 *)header + blocks[0];
}

/* NNS_G3dGetTex: select the texture block from the file's block table. */
void *func_02025b24(const Sdk2546cFileHeader *header)
{
    const u32 *blocks = (const u32 *)((const u8 *)header + header->headerSize);

    if (header->dataBlocks == 1) {
        if (header->signature == SDK2546C_SIG_BTX0) {
            return (u8 *)header + blocks[0];
        }
        return 0;
    }
    return (u8 *)header + blocks[1];
}

/* Resolve a model by index from the model-set dictionary in the first block. */
void *func_02025b64(const Sdk2546cFileHeader *header, u32 index)
{
    if (header != 0) {
        const Sdk2546cResMdlSet *mdlSet =
            (const Sdk2546cResMdlSet *)((const u8 *)header +
                ((const u32 *)((const u8 *)header + header->headerSize))[0]);
        const Sdk2546cDict *dict = &mdlSet->dict;
        const Sdk2546cDictEntryHeader *entryHeader;
        const u32 *entry;

        if (dict != 0 && index < mdlSet->dict.numEntry) {
            entryHeader = (const Sdk2546cDictEntryHeader *)((const u8 *)mdlSet + 8 +
                                                            mdlSet->dict.ofsEntry);
            entry = (const u32 *)(&entryHeader->data[0] +
                                  entryHeader->sizeUnit * index);
        } else {
            entry = 0;
        }
        if (entry != 0) {
            return (void *)((const u8 *)mdlSet + entry[0]);
        }
    }
    return 0;
}

/* NNSi_G3dGetTexPatAnmTexNameByIdx: fixed 16-byte names at ofsTexName. */
const void *func_02025bc0(const Sdk2546cResTexPatAnm *patAnm, u32 index)
{
    if (patAnm != 0 && index < patAnm->numTex) {
        return (const u8 *)patAnm + patAnm->ofsTexName + index * 16;
    }
    return 0;
}

/* NNSi_G3dGetTexPatAnmPlttNameByIdx: fixed 16-byte names at ofsPlttName. */
const void *func_02025bec(const Sdk2546cResTexPatAnm *patAnm, u32 index)
{
    if (patAnm != 0 && index < patAnm->numPltt) {
        return (const u8 *)patAnm + patAnm->ofsPlttName + index * 16;
    }
    return 0;
}

/* NNSi_G3dGetTexPatAnmDataByIdx: dictionary lookup on the animation's own
 * dictionary, which starts at byte 0x0c. */
void *func_02025c8c(const Sdk2546cResTexPatAnm *patAnm, u32 index)
{
    const Sdk2546cDict *dict = &patAnm->dict;
    const Sdk2546cDictEntryHeader *header;

    if (dict != 0 && index < patAnm->dict.numEntry) {
        header = (const Sdk2546cDictEntryHeader *)((const u8 *)patAnm + 0xc +
                                                   patAnm->dict.ofsEntry);
        return (void *)(&header->data[0] + header->sizeUnit * index);
    }
    return 0;
}

/* NNSi_G3dGetTexPatAnmFV: locate the value covering a whole frame. The ratio
 *  product is unsigned, matching the original logical shift. */
const Sdk2546cTexPatAnmFV *func_02025c18(const Sdk2546cResTexPatAnm *patAnm,
                                        u32 index, u32 frame)
{
    const Sdk2546cDictTexPatAnmData *anmData =
        (const Sdk2546cDictTexPatAnmData *)func_02025c8c(patAnm, index);
    const Sdk2546cTexPatAnmFV *values =
        (const Sdk2546cTexPatAnmFV *)((const u8 *)patAnm + anmData->offset);
    u32 fvIdx = (u32)((u32)anmData->ratioDataFrame * frame) >> SDK2546C_FX32_SHIFT;
    u32 realFvIdx = fvIdx;

    while (realFvIdx > 0 && values[realFvIdx].idxFrame >= frame) {
        realFvIdx--;
    }
    while (realFvIdx + 1 < anmData->numFV &&
           values[realFvIdx + 1].idxFrame <= frame) {
        realFvIdx++;
    }
    return &values[realFvIdx];
}

/* Clamp the fixed-point frame to [0, numFrame*4096-1], then evaluate the SRT
 *  tracks. Evidence: the object prefix is NNSG3dAnmObj and the callee consumes
 *  an SRT animation plus result block. */
void func_02025d3c(void *result, const Sdk2546cAnmObj *anmObj, u32 dataIdx)
{
    const Sdk2546cResTexSRTAnm *anm =
        (const Sdk2546cResTexSRTAnm *)anmObj->resAnm;
    s32 frame = anmObj->frame;
    s32 limit = anm->numFrame << SDK2546C_FX32_SHIFT;

    if (frame >= limit) {
        frame = limit - 1;
    } else if (frame < 0) {
        frame = 0;
    }
    func_02026020(anm, dataIdx, frame, result);
}
