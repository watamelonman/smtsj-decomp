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
#define SDK2546C_JNTANM_RESULTFLAG_ROT_ZERO 0x00000002
#define SDK2546C_SRTFLAG_TRANS_ZERO 0x0001
#define SDK2546C_SRTFLAG_ROT_ZERO 0x0002
#define SDK2546C_SRTFLAG_PIVOT_EXIST 0x0008
#define SDK2546C_SRTFLAG_IDXPIVOT_MASK 0x00f0
#define SDK2546C_SRTFLAG_PIVOT_MINUS 0x0100
#define SDK2546C_SRTFLAG_SIGN_REVC 0x0200
#define SDK2546C_SRTFLAG_SIGN_REVD 0x0400
#define SDK2546C_SRTFLAG_IDXPIVOT_SHIFT 4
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

/* Joint scale track encoding (same flags as the translation track). */
#define SDK2546C_JNTANM_SINFO_STEP_MASK 0xc0000000
#define SDK2546C_JNTANM_SINFO_STEP_2 0x40000000
#define SDK2546C_JNTANM_SINFO_FX16ARRAY 0x20000000
#define SDK2546C_JNTANM_SINFO_LAST_INTERP_MASK 0x1fff0000
#define SDK2546C_JNTANM_SINFO_LAST_INTERP_SHIFT 16

/* Material-color track encoding. */
#define SDK2546C_MATCANM_ELEM_CONST 0x20000000
#define SDK2546C_MATCANM_ELEM_STEP_MASK 0xc0000000
#define SDK2546C_MATCANM_ELEM_STEP_2 0x40000000
#define SDK2546C_MATCANM_ELEM_LAST_INTERP_MASK 0x1fff0000
#define SDK2546C_MATCANM_ELEM_LAST_INTERP_SHIFT 16
#define SDK2546C_MATCANM_ELEM_OFFSET_CONSTANT_MASK 0x0000ffff
#define SDK2546C_GX_RGB_R_MASK 0x0000001f
#define SDK2546C_GX_RGB_G_MASK 0x000003e0
#define SDK2546C_GX_RGB_B_MASK 0x00007c00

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

/* Fill an even byte count in caller-owned aligned halfword storage. */
extern void func_02008644(u16 value, void *dst, u32 size);

/* Zero 36 bytes of a rotation matrix (MI_Zero36B). */
extern void func_02008a84(void *dst);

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
static inline const Sdk2546cResName *Sdk2546cGetResNameByIdx(
    const Sdk2546cDict *dict, u32 idx)
{
    Sdk2546cDictEntryHeader *header;

    if (dict != 0 && idx < dict->numEntry) {
        header = (Sdk2546cDictEntryHeader *)((u8 *)dict + dict->ofsEntry);
        return (const Sdk2546cResName *)((const u8 *)header + header->ofsName +
                                         sizeof(Sdk2546cResName) * idx);
    }
    return 0;
}

/* Resolve a node record from the model's node-info dictionary. */
static inline Sdk2546cResNodeData *Sdk2546cGetNodeDataByIdx(
    const Sdk2546cResNodeInfo *info, u32 idx)
{
    Sdk2546cDictNodeData *data;

    if (info != 0) {
        data = (Sdk2546cDictNodeData *)Sdk2546cGetResDataByIdx(&info->dict,
                                                                idx);
        if (data != 0) {
            return (Sdk2546cResNodeData *)((u8 *)info + data->offset);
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

/* NNS_G3dGetResDataByName: find a dictionary entry by its 16-byte name.
 * Evidence: NitroSystem binres/res_struct_accessor.c and the callers in
 * sdk_02021a10.c, which pass texture/palette names and use the returned
 * borrowed record. Small dictionaries scan linearly; larger ones use the
 * name-bit tree at dict->node[0]. */
void *func_020257ec(const Sdk2546cDict *dict, const Sdk2546cResName *name)
{
    if (!name) {
        return 0;
    }

    if (dict->numEntry < 16) {
        u32 idx;
        const Sdk2546cResName *n;
        u32 v0 = name->val[0];
        u32 v1 = name->val[1];
        u32 v2 = name->val[2];
        u32 v3 = name->val[3];

        for (idx = 0; idx < dict->numEntry; ++idx) {
            n = Sdk2546cGetResNameByIdx(dict, idx);
            if (n->val[0] == v0 && n->val[1] == v1 && n->val[2] == v2 &&
                n->val[3] == v3) {
                return Sdk2546cGetResDataByIdx(dict, idx);
            }
        }
    } else {
        const Sdk2546cResName *n;
        const Sdk2546cDictTreeNode *treeBase;
        const Sdk2546cDictTreeNode *p, *x;

        treeBase = &dict->node[0];
        p = treeBase;

        if (p->idxLeft != 0) {
            x = treeBase + p->idxLeft;
            while (p->refBit > x->refBit) {
                p = x;
                x = treeBase + *(&x->idxLeft +
                                 ((name->val[x->refBit >> 5] >>
                                   (x->refBit & 31)) & 1));
            }

            n = Sdk2546cGetResNameByIdx(dict, x->idxEntry);

            if (n->val[0] == name->val[0] && n->val[1] == name->val[1] &&
                n->val[2] == name->val[2] && n->val[3] == name->val[3]) {
                return Sdk2546cGetResDataByIdx(dict, x->idxEntry);
            }
        }
    }
    return 0;
}

/* NNS_G3dGetResDictIdxByName: same lookup as above, returning the entry index
 * rather than its data; -1 means the name is absent. Evidence: the material
 * and texture-pattern initializers use the index to fill their map tables. */
int func_020259ac(const Sdk2546cDict *dict, const Sdk2546cResName *name)
{
    if (!name) {
        return -1;
    }

    if (dict->numEntry < 16) {
        u32 idx;
        const Sdk2546cResName *n;
        u32 v0 = name->val[0];
        u32 v1 = name->val[1];
        u32 v2 = name->val[2];
        u32 v3 = name->val[3];

        for (idx = 0; idx < dict->numEntry; ++idx) {
            n = Sdk2546cGetResNameByIdx(dict, idx);
            if (n->val[0] == v0 && n->val[1] == v1 && n->val[2] == v2 &&
                n->val[3] == v3) {
                return (int)idx;
            }
        }
    } else {
        const Sdk2546cResName *n;
        const Sdk2546cDictTreeNode *treeBase;
        const Sdk2546cDictTreeNode *p, *x;

        treeBase = &dict->node[0];
        p = treeBase;

        if (p->idxLeft != 0) {
            x = treeBase + p->idxLeft;
            while (p->refBit > x->refBit) {
                p = x;
                x = treeBase + *(&x->idxLeft +
                                 ((name->val[x->refBit >> 5] >>
                                   (x->refBit & 31)) & 1));
            }

            n = Sdk2546cGetResNameByIdx(dict, x->idxEntry);

            if (n->val[0] == name->val[0] && n->val[1] == name->val[1] &&
                n->val[2] == name->val[2] && n->val[3] == name->val[3]) {
                return x->idxEntry;
            }
        }
    }
    return -1;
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

/* pivotUtil_[idxPivot][k]: matrix slots filled from a packed pivot record.
 * Evidence: NitroSystem anm/nsbca.c; the original table lives at 0x0212b3d4. */
static const u8 pivotUtil_[9][4] = { // forge:data-ok NitroSystem rotation pivot indices
    {4, 5, 7, 8}, {3, 5, 6, 8}, {3, 4, 6, 7},

    {1, 2, 7, 8}, {0, 2, 6, 8}, {0, 1, 6, 7},

    {1, 2, 4, 5}, {0, 2, 3, 5}, {0, 1, 3, 4}
};

/* getTransData_: evaluate one joint translation track at a whole frame.
 * Step-1 tracks sample directly; step-2/4 tracks blend the two neighbouring
 * samples with the quarter-frame remainder. */
void func_020263d4(s32 *pVal, s32 Frame, const u32 *pData, const Sdk2546cResJntAnm *pJntAnm)
{
    u32 frame = (u32)(Frame >> SDK2546C_FX32_SHIFT);
    const void *pArray = (const void *)((const u8 *)pJntAnm + *(pData + 1));
    u32 info = *pData;
    u32 last_interp;
    u32 idx;
    u32 idx_sub;

    if (!(info & SDK2546C_JNTANM_TINFO_STEP_MASK)) {
        idx = frame;
        goto TRANS_NONINTERP;
    }

    last_interp = (info & SDK2546C_JNTANM_TINFO_LAST_INTERP_MASK) >>
                  SDK2546C_JNTANM_TINFO_LAST_INTERP_SHIFT;

    if (info & SDK2546C_JNTANM_TINFO_STEP_2) {
        if (frame & 1) {
            if (frame > last_interp) {
                idx = (last_interp >> 1) + 1;
                goto TRANS_NONINTERP;
            } else {
                idx = frame >> 1;
                goto TRANS_INTERP_2;
            }
        } else {
            idx = frame >> 1;
            goto TRANS_NONINTERP;
        }
    } else {
        if (frame & 3) {
            if (frame > last_interp) {
                idx = (last_interp >> 2) + (frame & 3);
                goto TRANS_NONINTERP;
            }

            if (frame & 1) {
                s32 v, v_sub;

                if (frame & 2) {
                    idx_sub = (frame >> 2);
                    idx = idx_sub + 1;
                } else {
                    idx = (frame >> 2);
                    idx_sub = idx + 1;
                }

                if (info & SDK2546C_JNTANM_TINFO_FX16ARRAY) {
                    const s16 *p16 = (const s16 *)pArray;

                    v = *(p16 + idx);
                    v_sub = *(p16 + idx_sub);
                    *pVal = (v + v + v + v_sub) >> 2;
                } else {
                    const s32 *p32 = (const s32 *)pArray;

                    v = *(p32 + idx);
                    v_sub = *(p32 + idx_sub);
                    *pVal = (s32)(((s64)v + v + v + v_sub) >> 2);
                }
                return;
            } else {
                idx = frame >> 2;
                goto TRANS_INTERP_2;
            }
        } else {
            idx = frame >> 2;
            goto TRANS_NONINTERP;
        }
    }

TRANS_INTERP_2:
    if (info & SDK2546C_JNTANM_TINFO_FX16ARRAY) {
        const s16 *p16 = (const s16 *)pArray;

        *pVal = (*(p16 + idx) + *(p16 + idx + 1)) >> 1;
    } else {
        const s32 *p32 = (const s32 *)pArray;
        s32 v1 = *(p32 + idx) >> 1;
        s32 v2 = *(p32 + idx + 1) >> 1;

        *pVal = v1 + v2;
    }
    return;

TRANS_NONINTERP:
    if (info & SDK2546C_JNTANM_TINFO_FX16ARRAY) {
        *pVal = *((const s16 *)pArray + idx);
    } else {
        *pVal = *((const s32 *)pArray + idx);
    }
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

/* getScaleData_: evaluate one joint scale/inverse-scale pair at a whole frame.
 * Both elements of each sample are written; step-2/4 tracks average the two
 * neighbouring samples. */
void func_02026690(s32 *scale, s32 Frame, const u32 *pData, const Sdk2546cResJntAnm *pJntAnm)
{
    u32 frame = (u32)(Frame >> SDK2546C_FX32_SHIFT);
    const void *pArray = (const void *)((const u8 *)pJntAnm + *(pData + 1));
    u32 info = *pData;
    u32 last_interp;
    u32 idx;
    u32 idx_sub;

    if (!(info & SDK2546C_JNTANM_SINFO_STEP_MASK)) {
        idx = frame;
        goto SCALE_NONINTERP;
    }

    last_interp = (info & SDK2546C_JNTANM_SINFO_LAST_INTERP_MASK) >>
                  SDK2546C_JNTANM_SINFO_LAST_INTERP_SHIFT;

    if (info & SDK2546C_JNTANM_SINFO_STEP_2) {
        if (frame & 1) {
            if (frame > last_interp) {
                idx = (last_interp >> 1) + 1;
                goto SCALE_NONINTERP;
            } else {
                idx = frame >> 1;
                goto SCALE_INTERP_2;
            }
        } else {
            idx = frame >> 1;
            goto SCALE_NONINTERP;
        }
    } else {
        if (frame & 3) {
            if (frame > last_interp) {
                idx = (last_interp >> 2) + (frame & 3);
                goto SCALE_NONINTERP;
            }

            if (frame & 1) {
                s32 v, v_sub;

                if (frame & 2) {
                    idx_sub = (frame >> 2);
                    idx = idx_sub + 1;
                } else {
                    idx = (frame >> 2);
                    idx_sub = idx + 1;
                }

                if (info & SDK2546C_JNTANM_SINFO_FX16ARRAY) {
                    const s16 (*p16)[2] = (const s16 (*)[2])pArray;

                    v = p16[idx][0];
                    v_sub = p16[idx_sub][0];
                    scale[0] = (v + (v << 1) + v_sub) >> 2;

                    v = p16[idx][1];
                    v_sub = p16[idx_sub][1];
                    scale[1] = (v + (v << 1) + v_sub) >> 2;
                } else {
                    const s32 (*p32)[2] = (const s32 (*)[2])pArray;

                    v = p32[idx][0];
                    v_sub = p32[idx_sub][0];
                    scale[0] = (s32)(((s64)v + v + v + v_sub) >> 2);

                    v = p32[idx][1];
                    v_sub = p32[idx_sub][1];
                    scale[1] = (s32)(((s64)v + v + v + v_sub) >> 2);
                }
                return;
            } else {
                idx = frame >> 2;
                goto SCALE_INTERP_2;
            }
        } else {
            idx = frame >> 2;
            goto SCALE_NONINTERP;
        }
    }

SCALE_NONINTERP:
    if (info & SDK2546C_JNTANM_SINFO_FX16ARRAY) {
        const s16 (*p16)[2] = (const s16 (*)[2])pArray;

        scale[0] = p16[idx][0];
        scale[1] = p16[idx][1];
    } else {
        const s32 (*p32)[2] = (const s32 (*)[2])pArray;

        scale[0] = p32[idx][0];
        scale[1] = p32[idx][1];
    }
    return;

SCALE_INTERP_2:
    if (info & SDK2546C_JNTANM_SINFO_FX16ARRAY) {
        const s16 (*p16)[2] = (const s16 (*)[2])pArray + idx;

        scale[0] = (p16[0][0] + p16[1][0]) >> 1;
        scale[1] = (p16[0][1] + p16[1][1]) >> 1;
    } else {
        const s32 (*p32)[2] = (const s32 (*)[2])pArray + idx;

        scale[0] = (p32[0][0] + p32[1][0]) >> 1;
        scale[1] = (p32[0][1] + p32[1][1]) >> 1;
    }
}

/* getScaleDataEx_: evaluate one joint scale/inverse-scale pair at a
 * fixed-point frame, including the end-to-start interpolation option. */
void func_02026884(s32 *scale, s32 Frame, const u32 *pData, const Sdk2546cResJntAnm *pJntAnm)
{
    const void *pArray = (const void *)((const u8 *)pJntAnm + *(pData + 1));
    u32 info = *pData;
    u32 last_interp;
    u32 idx0, idx1;
    s32 remainder;
    int step;
    u32 step_shift;
    u32 frame;

    frame = (u32)(Frame >> SDK2546C_FX32_SHIFT);

    if (frame == pJntAnm->numFrame - 1) {
        if (!(info & SDK2546C_JNTANM_SINFO_STEP_MASK)) {
            idx0 = frame;
        } else if (info & SDK2546C_JNTANM_SINFO_STEP_2) {
            idx0 = (frame >> 1) + (frame & 1);
        } else {
            idx0 = (frame >> 2) + (frame & 3);
        }

        if (pJntAnm->flag &
            SDK2546C_JNTANM_OPTION_END_TO_START_INTERPOLATION) {
            idx1 = 0;
            goto SCALE_EX_0_1;
        } else {
            if (info & SDK2546C_JNTANM_SINFO_FX16ARRAY) {
                const s16 (*p16)[2] = (const s16 (*)[2])pArray;

                scale[0] = p16[idx0][0];
                scale[1] = p16[idx0][1];
            } else {
                const s32 (*p32)[2] = (const s32 (*)[2])pArray;

                scale[0] = p32[idx0][0];
                scale[1] = p32[idx0][1];
            }
            return;
        }
    }

    if (!(info & SDK2546C_JNTANM_SINFO_STEP_MASK)) {
        goto SCALE_EX_0;
    }

    last_interp = (info & SDK2546C_JNTANM_SINFO_LAST_INTERP_MASK) >>
                  SDK2546C_JNTANM_SINFO_LAST_INTERP_SHIFT;

    if (info & SDK2546C_JNTANM_SINFO_STEP_2) {
        if (frame >= last_interp) {
            idx0 = (last_interp >> 1);
            idx1 = idx0 + 1;
            goto SCALE_EX_0_1;
        } else {
            idx0 = frame >> 1;
            idx1 = idx0 + 1;
            remainder = Frame & (SDK2546C_FX32_ONE * 2 - 1);
            step = 2;
            step_shift = 1;
            goto SCALE_EX;
        }
    } else {
        if (frame >= last_interp) {
            idx0 = (frame >> 2) + (frame & 3);
            idx1 = idx0 + 1;
            goto SCALE_EX_0_1;
        } else {
            idx0 = frame >> 2;
            idx1 = idx0 + 1;
            remainder = Frame & (SDK2546C_FX32_ONE * 4 - 1);
            step = 4;
            step_shift = 2;
            goto SCALE_EX;
        }
    }

SCALE_EX_0:
    idx0 = frame;
    idx1 = idx0 + 1;
SCALE_EX_0_1:
    remainder = Frame & (SDK2546C_FX32_ONE - 1);
    step = 1;
    step_shift = 0;
SCALE_EX:
    {
        s32 s0, s1;
        s32 inv0, inv1;

        if (info & SDK2546C_JNTANM_SINFO_FX16ARRAY) {
            const s16 (*p16)[2] = (const s16 (*)[2])pArray;

            s0 = p16[idx0][0];
            inv0 = p16[idx0][1];

            s1 = p16[idx1][0];
            inv1 = p16[idx1][1];
        } else {
            const s32 (*p32)[2] = (const s32 (*)[2])pArray;

            s0 = p32[idx0][0];
            inv0 = p32[idx0][1];

            s1 = p32[idx1][0];
            inv1 = p32[idx1][1];
        }

        scale[0] = ((s0 * step) +
                    (((s1 - s0) * remainder) >> SDK2546C_FX32_SHIFT)) >>
                   step_shift;
        scale[1] = ((inv0 * step) +
                    (((inv1 - inv0) * remainder) >> SDK2546C_FX32_SHIFT)) >>
                   step_shift;
    }
}

/* getRotDataByIdx_: decode one packed rotation record. Pivot records store
 * two euler values and fill the pivotUtil_ slots; ordinary records pack five
 * 21-bit matrix elements with their low bits spread across the fifth word.
 * Returns nonzero for the compact form, matching the original BOOL result. */
int func_02027174(Sdk2546cMtx33 *rot, const void *rot3, const void *rot5, u32 info)
{
    if (info & 0x8000) {
        const s16 *data;
        s32 a, b;
        u32 idxPivot;

        rot->a[0] = rot->a[1] = rot->a[2] = rot->a[3] = rot->a[4] =
            rot->a[5] = rot->a[6] = rot->a[7] = rot->a[8] = 0;

        data = (const s16 *)rot3 + ((info & 0x7fff) * 3);
        a = *(data + 1);
        b = *(data + 2);
        idxPivot = (u32)((*data & 0x000f) >> 0);

        rot->a[idxPivot] = (*data & 0x0010) ? -SDK2546C_FX32_ONE
                                            : SDK2546C_FX32_ONE;

        rot->a[pivotUtil_[idxPivot][0]] = a;
        rot->a[pivotUtil_[idxPivot][1]] = b;

        rot->a[pivotUtil_[idxPivot][2]] =
            (*data & 0x0020) ? -b : b;
        rot->a[pivotUtil_[idxPivot][3]] =
            (*data & 0x0040) ? -a : a;

        return 0;
    } else {
        const s16 *data = (const s16 *)rot5 + ((info & 0x7fff) * 5);
        s16 _12;

        _12 = (s16)(data[4] & 7);
        rot->a[4] = (data[4] >> 3);

        _12 = (s16)((_12 << 3) | (data[0] & 7));
        rot->a[0] = (data[0] >> 3);

        _12 = (s16)((_12 << 3) | (data[1] & 7));
        rot->a[1] = (data[1] >> 3);

        _12 = (s16)((_12 << 3) | (data[2] & 7));
        rot->a[2] = (data[2] >> 3);

        _12 = (s16)((_12 << 3) | (data[3] & 7));
        rot->a[3] = (data[3] >> 3);

        rot->a[5] = ((s16)(_12 << 3) >> 3);

        return 1;
    }
}

/* GetMatColAnmValue_: evaluate one packed material-color channel track. The
 * RGB fields are averaged separately so the low alpha bit is preserved. */
u16 func_020272e0(const Sdk2546cResMatCAnm *pAnm, u32 info, u32 frame)
{
    const u16 *pDataHead;
    u32 last_interp;
    u32 idx;

    if (info & SDK2546C_MATCANM_ELEM_CONST) {
        return (u16)(info & SDK2546C_MATCANM_ELEM_OFFSET_CONSTANT_MASK);
    }

    pDataHead = (const u16 *)((const u8 *)pAnm +
                              (info & SDK2546C_MATCANM_ELEM_OFFSET_CONSTANT_MASK));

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
                idx = frame >> 1;
                goto MATC_INTERP_50_50;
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
                u32 idx_sub;
                u32 v, v_sub;
                u32 c, c_sub;
                u32 rval;
                const u32 cmask0 = SDK2546C_GX_RGB_R_MASK |
                                   SDK2546C_GX_RGB_B_MASK;
                const u32 cmask1 = SDK2546C_GX_RGB_G_MASK;

                if (frame & 2) {
                    idx_sub = (frame >> 2);
                    idx = idx_sub + 1;
                } else {
                    idx = (frame >> 2);
                    idx_sub = idx + 1;
                }

                v = *(pDataHead + idx);
                v_sub = *(pDataHead + idx_sub);

                c = v & cmask0;
                c_sub = v_sub & cmask0;
                rval = ((c + c + c + c_sub) >> 2) & cmask0;

                c = v & cmask1;
                c_sub = v_sub & cmask1;
                rval |= ((c + c + c + c_sub) >> 2) & cmask1;

                return (u16)rval;
            } else {
                idx = frame >> 2;
                goto MATC_INTERP_50_50;
            }
        } else {
            return *(pDataHead + (frame >> 2));
        }
    }

MATC_INTERP_50_50:
    {
        u32 rval;
        u32 v0 = *(pDataHead + idx);
        u32 v1 = *(pDataHead + idx + 1);
        const u32 cmask0 = SDK2546C_GX_RGB_R_MASK | SDK2546C_GX_RGB_B_MASK;
        const u32 cmask1 = SDK2546C_GX_RGB_G_MASK;

        rval = (((v0 & cmask0) + (v1 & cmask0)) >> 1) & cmask0;
        rval |= (((v0 & cmask1) + (v1 & cmask1)) >> 1) & cmask1;

        return (u16)rval;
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
