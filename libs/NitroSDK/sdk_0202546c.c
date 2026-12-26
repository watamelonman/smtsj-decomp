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

/* Additional NitroSystem G3D routines adapted from the same tree:
 * libraries/g3d/src/util.c (resource release), anm/nsbca.c (joint init and
 * model SRT fallbacks), anm/nsbma.c (material-color tracks) and anm.c
 * (animation callback registry). Original linker names are retained. */

/* Resource-file signatures from nnsys/g3d/binres/res_struct.h. */
#define SDK2546C_SIG_NSBMD 0x30444d42
#define SDK2546C_SIG_NSBTX 0x30585442
#define SDK2546C_SIG_NSBCA 0x30414342
#define SDK2546C_SIG_NSBVA 0x30415642
#define SDK2546C_SIG_NSBMA 0x30414d42
#define SDK2546C_SIG_NSBTP 0x30505442
#define SDK2546C_SIG_NSBTA 0x30415442

/* Result, SRT and animation-object flags. */
#define SDK2546C_JNTANM_RESULTFLAG_TRANS_ZERO 0x00000004
#define SDK2546C_SRTFLAG_TRANS_ZERO 0x0001
#define SDK2546C_SRTFLAG_ROT_ZERO 0x0002
#define SDK2546C_SRTFLAG_PIVOT_EXIST 0x0008
#define SDK2546C_JNTANM_SRTINFO_NODE_SHIFT 24
#define SDK2546C_ANMOBJ_MAPDATA_EXIST 0x0100

/* Joint translation track encoding. */
#define SDK2546C_JNTANM_TINFO_STEP_1 0x00000000
#define SDK2546C_JNTANM_TINFO_STEP_2 0x40000000
#define SDK2546C_JNTANM_TINFO_STEP_4 0x80000000
#define SDK2546C_JNTANM_TINFO_FX16ARRAY 0x20000000
#define SDK2546C_JNTANM_TINFO_LAST_INTERP_MASK 0x1fff0000
#define SDK2546C_JNTANM_TINFO_STEP_MASK 0xc0000000
#define SDK2546C_JNTANM_TINFO_LAST_INTERP_SHIFT 16
#define SDK2546C_JNTANM_TINFO_STEP_SHIFT 30
#define SDK2546C_JNTANM_OPTION_END_TO_START_INTERPOLATION 0x02

/* Material-color track encoding. */
#define SDK2546C_MATCANM_ELEM_CONST 0x20000000
#define SDK2546C_MATCANM_ELEM_STEP_MASK 0xc0000000
#define SDK2546C_MATCANM_ELEM_STEP_2 0x40000000
#define SDK2546C_MATCANM_ELEM_LAST_INTERP_MASK 0x1fff0000
#define SDK2546C_MATCANM_ELEM_LAST_INTERP_SHIFT 16
#define SDK2546C_MATCANM_ELEM_OFFSET_CONSTANT_MASK 0x0000ffff

#define SDK2546C_FX32_ONE 4096

/* Shared render-state pointer and default animation callbacks (anm.c). */
extern Sdk2546cRenderState *data_02156f8c;
extern void *data_0213d370;
extern void *data_0213d37c;

/* Texture/palette key release providers (kernel.c). */
extern void func_02022244(void *mdlSet);
extern u32 func_02021b94(void *tex);
extern void func_02021adc(void *tex, u32 *texKey, u32 *tex4x4Key);
extern int (*data_0213d5f0)(u32 key);
extern int (*data_0213d5e8)(u32 key);

/* Material-color track evaluator defined earlier in this unit. */
extern u16 func_020272e0(const Sdk2546cResMatCAnm *matAnm, u32 info, u32 frame);

/* Dictionary index-by-name lookup shared with the resource accessors. */
extern int func_020259ac(const Sdk2546cDict *dict, const void *name);

/* Fill an even byte count in caller-owned aligned halfword storage. */
extern void func_02008644(u16 value, void *dst, u32 size);

/* Dictionary lookup shared by the resource accessors; returns the fixed-stride
 * record for a valid index, or null. */
static inline void *Sdk2546cGetResDataByIdx(const Sdk2546cDict *dict, u32 idx)
{
    Sdk2546cDictEntryHeader *header;

    if (dict != 0 && idx < dict->numEntry) {
        header = (Sdk2546cDictEntryHeader *)((u8 *)dict + dict->ofsEntry);
        return &header->data[0] + header->sizeUnit * idx;
    }
    return 0;
}

/* Fixed-size name lookup used by the animation initializers. */
static inline const void *Sdk2546cGetResNameByIdx(const Sdk2546cDict *dict,
                                                  u32 idx)
{
    Sdk2546cDictEntryHeader *header;

    if (dict != 0 && idx < dict->numEntry) {
        header = (Sdk2546cDictEntryHeader *)((u8 *)dict + dict->ofsEntry);
        return (const u8 *)header + header->ofsName + idx * 16;
    }
    return 0;
}

/* Resolve a node record from the model's node-info dictionary. */
static inline const Sdk2546cResNodeData *Sdk2546cGetNodeDataByIdx(
    const Sdk2546cResNodeInfo *info, u32 idx)
{
    const Sdk2546cDictNodeData *data;

    if (info != 0) {
        data = (const Sdk2546cDictNodeData *)Sdk2546cGetResDataByIdx(
            &info->dict, idx);
        if (data != 0) {
            return (const Sdk2546cResNodeData *)((const u8 *)info +
                                                 data->offset);
        }
    }
    return 0;
}

/* Resolve a material index by name; a missing material block yields -1. */
static inline int Sdk2546cGetMatIdxByName(const Sdk2546cResMat *mat,
                                          const void *name)
{
    if (mat != 0) {
        return func_020259ac(&mat->dict, name);
    }
    return -1;
}

/* Borrow the optional material block from its model-relative offset. */
static inline const Sdk2546cResMat *Sdk2546cGetMat(
    const Sdk2546cResMdl *mdl)
{
    if (mdl != 0 && mdl->ofsMat != 0) {
        return (const Sdk2546cResMat *)((const u8 *)mdl + mdl->ofsMat);
    }
    return 0;
}

/* NNS_G3dResDefaultRelease: release the VRAM keys owned by a resource file.
 * NSBMD files also release their model-set binding before the shared texture
 * release path runs. */
void func_020256a4(void *resData)
{
    u8 *binFile = (u8 *)resData;

    switch (*(u32 *)&binFile[0]) {
    case SDK2546C_SIG_NSBMD: {
        void *mdlSet = func_02025b14((const Sdk2546cFileHeader *)resData);
        void *tex = func_02025b24((const Sdk2546cFileHeader *)resData);

        if (tex != 0) {
            func_02022244(mdlSet);
        }
    }
    /* fall through */
    case SDK2546C_SIG_NSBTX: {
        void *tex = func_02025b24((const Sdk2546cFileHeader *)resData);

        if (tex != 0) {
            u32 plttKey = (u32)func_02021b94(tex);
            u32 texKey;
            u32 tex4x4Key;

            func_02021adc(tex, &texKey, &tex4x4Key);
            if (plttKey > 0) {
                (void)data_0213d5f0(plttKey);
            }
            if (tex4x4Key > 0) {
                (void)data_0213d5e8(tex4x4Key);
            }
            if (texKey > 0) {
                (void)data_0213d5e8(texKey);
            }
        }
    }
    break;
    case SDK2546C_SIG_NSBCA:
    case SDK2546C_SIG_NSBVA:
    case SDK2546C_SIG_NSBMA:
    case SDK2546C_SIG_NSBTP:
    case SDK2546C_SIG_NSBTA:
        break;
    default:
        break;
    }
}

/* NNSi_G3dAnmObjInitNsBca: map each joint animation tag to its node index. */
void func_02025cc0(Sdk2546cAnmObj *anmObj, void *resAnm,
                   const Sdk2546cResMdl *resMdl)
{
    u32 i;
    u16 *ofsArray;
    Sdk2546cResJntAnm *jntAnm = (Sdk2546cResJntAnm *)resAnm;

    anmObj->resAnm = resAnm;
    anmObj->funcAnm = data_0213d370;
    anmObj->numMapData = resMdl->info.numNode;

    func_02008644(0, &anmObj->mapData[0],
                  sizeof(u16) * anmObj->numMapData);

    ofsArray = (u16 *)((u8 *)jntAnm + sizeof(Sdk2546cResJntAnm));

    for (i = 0; i < jntAnm->numNode; ++i) {
        Sdk2546cResJntAnmSRTTag *tag =
            (Sdk2546cResJntAnmSRTTag *)((u8 *)jntAnm + ofsArray[i]);

        anmObj->mapData[i] = (u16)((tag->tag >>
                                    SDK2546C_JNTANM_SRTINFO_NODE_SHIFT) |
                                   SDK2546C_ANMOBJ_MAPDATA_EXIST);
    }
}

/* getMdlTrans_: copy the current node's model translation into the result. */
void func_02025d78(Sdk2546cJntAnmResult *result)
{
    Sdk2546cRenderState *rs = data_02156f8c;
    u32 idxNode = *(rs->c + 1);
    const Sdk2546cResNodeData *nodeData =
        Sdk2546cGetNodeDataByIdx(rs->pResNodeInfo, idxNode);

    if (nodeData->flag & SDK2546C_SRTFLAG_TRANS_ZERO) {
        result->flag |= SDK2546C_JNTANM_RESULTFLAG_TRANS_ZERO;
    } else {
        const s32 *p = (const s32 *)((const u8 *)nodeData +
                                     sizeof(Sdk2546cResNodeData));

        result->trans[0] = p[0];
        result->trans[1] = p[1];
        result->trans[2] = p[2];
    }
}

/* getMdlScale_: forward the current node's model scale/rotation data to the
 * joint-scale callback selected by the model's scaling rule. */
void func_02025e10(Sdk2546cJntAnmResult *result)
{
    Sdk2546cRenderState *rs = data_02156f8c;
    u8 *cmd = rs->c;
    u32 idxNode = cmd[1];
    const Sdk2546cResNodeData *nodeData =
        Sdk2546cGetNodeDataByIdx(rs->pResNodeInfo, idxNode);
    const u8 *p = (const u8 *)nodeData + sizeof(Sdk2546cResNodeData);

    if (!(nodeData->flag & SDK2546C_SRTFLAG_TRANS_ZERO)) {
        p += 3 * sizeof(s32);
    }
    if (!(nodeData->flag & SDK2546C_SRTFLAG_ROT_ZERO)) {
        if (nodeData->flag & SDK2546C_SRTFLAG_PIVOT_EXIST) {
            p += 2 * sizeof(s16);
        } else {
            p += 8 * sizeof(s16);
        }
    }
    rs->funcJntScale(result, (const s32 *)p, cmd, nodeData->flag);
}

/* getTransDataEx_: evaluate one interpolated joint translation track. */
void func_02026534(s32 *pVal, s32 Frame, const u32 *pData,
                   const Sdk2546cResJntAnm *pJntAnm)
{
    const void *pArray = (const void *)((const u8 *)pJntAnm + *(pData + 1));
    u32 info = *pData;
    u32 last_interp;
    u32 idx;
    s32 remainder;
    int step;
    u32 step_shift;
    u32 frame;

    frame = (u32)(Frame >> SDK2546C_FX32_SHIFT);

    if (frame == pJntAnm->numFrame - 1) {
        if (!(info & SDK2546C_JNTANM_TINFO_STEP_MASK)) {
            idx = frame;
        } else if (info & SDK2546C_JNTANM_TINFO_STEP_2) {
            idx = (frame >> 1) + (frame & 1);
        } else {
            idx = (frame >> 2) + (frame & 3);
        }

        if (pJntAnm->flag &
            SDK2546C_JNTANM_OPTION_END_TO_START_INTERPOLATION) {
            s32 v0, v1;

            remainder = Frame & (SDK2546C_FX32_ONE - 1);
            if (info & SDK2546C_JNTANM_TINFO_FX16ARRAY) {
                const s16 *p16 = (const s16 *)pArray;

                v0 = *(p16 + idx);
                v1 = *p16;
            } else {
                const s32 *p32 = (const s32 *)pArray;

                v0 = *(p32 + idx);
                v1 = *p32;
            }
            *pVal = v0 + (((v1 - v0) * remainder) >>
                          SDK2546C_FX32_SHIFT);
            return;
        } else {
            if (info & SDK2546C_JNTANM_TINFO_FX16ARRAY) {
                *pVal = *((const s16 *)pArray + idx);
            } else {
                *pVal = *((const s32 *)pArray + idx);
            }
            return;
        }
    }

    if (!(info & SDK2546C_JNTANM_TINFO_STEP_MASK)) {
        goto TRANS_EX_0;
    }

    last_interp = ((u32)info & SDK2546C_JNTANM_TINFO_LAST_INTERP_MASK) >>
                  SDK2546C_JNTANM_TINFO_LAST_INTERP_SHIFT;

    if (info & SDK2546C_JNTANM_TINFO_STEP_2) {
        if (frame >= last_interp) {
            idx = last_interp >> 1;
            goto TRANS_EX_0_1;
        } else {
            idx = frame >> 1;
            remainder = Frame & (SDK2546C_FX32_ONE * 2 - 1);
            step = 2;
            step_shift = 1;
            goto TRANS_EX;
        }
    } else {
        if (frame >= last_interp) {
            idx = (frame >> 2) + (frame & 3);
            goto TRANS_EX_0_1;
        } else {
            idx = frame >> 2;
            remainder = Frame & (SDK2546C_FX32_ONE * 4 - 1);
            step = 4;
            step_shift = 2;
            goto TRANS_EX;
        }
    }

TRANS_EX_0:
    idx = frame;
TRANS_EX_0_1:
    remainder = Frame & (SDK2546C_FX32_ONE - 1);
    step = 1;
    step_shift = 0;
TRANS_EX:
    {
        s32 v0, v1;

        if (info & SDK2546C_JNTANM_TINFO_FX16ARRAY) {
            const s16 *p16 = (const s16 *)pArray;

            v0 = *(p16 + idx);
            v1 = *(p16 + idx + 1);
        } else {
            const s32 *p32 = (const s32 *)pArray;

            v0 = *(p32 + idx);
            v1 = *(p32 + idx + 1);
        }
        *pVal = ((v0 * step) +
                 (((v1 - v0) * remainder) >> SDK2546C_FX32_SHIFT)) >>
                step_shift;
    }
}

/* GetMatColAnmuAlphaValue_: evaluate one material-color alpha track. */
u16 func_02027448(const Sdk2546cResMatCAnm *pAnm, u32 info, u32 frame)
{
    const u8 *pDataHead;
    u32 last_interp;

    if (info & SDK2546C_MATCANM_ELEM_CONST) {
        return (u16)(info & SDK2546C_MATCANM_ELEM_OFFSET_CONSTANT_MASK);
    }

    pDataHead = (const u8 *)pAnm +
                (info & SDK2546C_MATCANM_ELEM_OFFSET_CONSTANT_MASK);

    if (!(info & SDK2546C_MATCANM_ELEM_STEP_MASK)) {
        return *(pDataHead + frame);
    }

    last_interp = (SDK2546C_MATCANM_ELEM_LAST_INTERP_MASK & info) >>
                  SDK2546C_MATCANM_ELEM_LAST_INTERP_SHIFT;
    if (info & SDK2546C_MATCANM_ELEM_STEP_2) {
        if (frame & 1) {
            if (frame > last_interp) {
                return *(pDataHead + (last_interp >> 1) + 1);
            } else {
                return (u16)((*(pDataHead + (frame >> 1)) +
                              *(pDataHead + (frame >> 1) + 1)) >> 1);
            }
        } else {
            return *(pDataHead + (frame >> 1));
        }
    } else {
        if (frame & 3) {
            if (frame > last_interp) {
                return *(pDataHead + (last_interp >> 2) + (frame & 3));
            }

            if (frame & 1) {
                u32 idx, idx_sub;
                u32 v, v_sub;

                if (frame & 2) {
                    idx_sub = (frame >> 2);
                    idx = idx_sub + 1;
                } else {
                    idx = (frame >> 2);
                    idx_sub = idx + 1;
                }

                v = *(pDataHead + idx);
                v_sub = *(pDataHead + idx_sub);

                return (u16)((v + v + v + v_sub) >> 2);
            } else {
                return (u16)((*(pDataHead + (frame >> 2)) +
                              *(pDataHead + (frame >> 2) + 1)) >> 1);
            }
        } else {
            return *(pDataHead + (frame >> 2));
        }
    }
}

/* NNSi_G3dAnmObjInitNsBma: map each material-color track to its material. */
void func_02027534(Sdk2546cAnmObj *pAnmObj, void *pResAnm,
                   const Sdk2546cResMdl *pResMdl)
{
    u32 i;
    Sdk2546cResMatCAnm *matCAnm;
    const Sdk2546cResMat *mat;

    matCAnm = (Sdk2546cResMatCAnm *)pResAnm;
    mat = Sdk2546cGetMat(pResMdl);
    pAnmObj->funcAnm = data_0213d37c;
    pAnmObj->numMapData = pResMdl->info.numMat;

    func_02008644(0, &pAnmObj->mapData[0],
                  sizeof(u16) * pAnmObj->numMapData);

    for (i = 0; i < matCAnm->dict.numEntry; ++i) {
        const void *name = Sdk2546cGetResNameByIdx(&matCAnm->dict, i);
        int idx = Sdk2546cGetMatIdxByName(mat, name);

        if (!(idx < 0)) {
            pAnmObj->mapData[idx] = (u16)(i | SDK2546C_ANMOBJ_MAPDATA_EXIST);
        }
    }
}

/* GetMatColAnm_: evaluate one material's diffuse, ambient, emission, specular
 * and polygon-alpha tracks into the caller-owned result. */
void func_02027608(Sdk2546cMatAnmResult *result, const Sdk2546cAnmObj *anmObj,
                   u32 dataIdx)
{
    const Sdk2546cResMatCAnm *matAnm =
        (const Sdk2546cResMatCAnm *)anmObj->resAnm;
    u32 frame = (u32)(anmObj->frame >> SDK2546C_FX32_SHIFT);
    const Sdk2546cDictMatCAnmData *anmData =
        (const Sdk2546cDictMatCAnmData *)Sdk2546cGetResDataByIdx(
            &matAnm->dict, (u16)dataIdx);
    u16 diffuse, ambient, emission, specular, polygonAlpha;

    diffuse = func_020272e0(matAnm, anmData->diffuse, frame);
    ambient = func_020272e0(matAnm, anmData->ambient, frame);
    result->prmMatColor0 = (u32)(diffuse | (ambient << 16) |
        (((result->prmMatColor0 & 0x8000) ? 1 : 0) << 15));

    emission = func_020272e0(matAnm, anmData->emission, frame);
    specular = func_020272e0(matAnm, anmData->specular, frame);
    result->prmMatColor1 = (u32)(specular | (emission << 16) |
        (((result->prmMatColor1 & 0x8000) ? 1 : 0) << 15));

    polygonAlpha = func_02027448(matAnm, anmData->polygon_alpha, frame);
    result->prmPolygonAttr = (result->prmPolygonAttr & ~0x001f0000) |
                             ((u32)polygonAlpha << 16);
}
