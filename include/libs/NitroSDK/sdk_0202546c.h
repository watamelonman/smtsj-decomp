#ifndef SDK_0202546C_H
#define SDK_0202546C_H

#include "types.h"

/** Borrowed NitroSystem resource-file header (NNSG3dResFileHeader layout).
 *  The data-block table starts at header + headerSize; every entry is a
 *  header-relative byte offset to a block. */
typedef struct Sdk2546cFileHeader {
    u32 signature;
    u16 byteOrder;
    u16 version;
    u32 fileSize;
    u16 headerSize;
    u16 dataBlocks;
} Sdk2546cFileHeader;

/** Borrowed dictionary tree node used when a dictionary has 16 or more entries
 *  (NNSG3dResDictTreeNode layout). idxLeft/idxRight select child nodes by the
 *  name bit named by refBit; idxEntry is the dictionary entry for a leaf. */
typedef struct Sdk2546cDictTreeNode {
    u8 refBit;
    u8 idxLeft;
    u8 idxRight;
    u8 idxEntry;
} Sdk2546cDictTreeNode;

/** Borrowed resource dictionary prefix (NNSG3dResDict layout). The node array
 *  starts at byte 8 and is only read for dictionaries with 16+ entries. */
typedef struct Sdk2546cDict {
    u8 revision;
    u8 numEntry;
    u16 sizeDictBlk;
    u16 dummy_;
    u16 ofsEntry;
    Sdk2546cDictTreeNode node[1];
} Sdk2546cDict;

/** Fixed-size resource name compared as four 32-bit words (NNSG3dResName). */
typedef union Sdk2546cResName {
    char name[16];
    u32 val[4];
} Sdk2546cResName;

/** Borrowed dictionary entry header; payload records begin at data[0] and are
 *  sizeUnit bytes apart. */
typedef struct Sdk2546cDictEntryHeader {
    u16 sizeUnit;
    u16 ofsName;
    u8 data[1];
} Sdk2546cDictEntryHeader;

/** Borrowed model-set block header: a data-block header followed by the
 *  model dictionary (NNSG3dResMdlSet layout). */
typedef struct Sdk2546cResMdlSet {
    u32 kind;
    u32 size;
    Sdk2546cDict dict;
} Sdk2546cResMdlSet;

/** One texture-pattern animation value: whole frame and texture/palette ids. */
typedef struct Sdk2546cTexPatAnmFV {
    u16 idxFrame;
    u8 idTex;
    u8 idPltt;
} Sdk2546cTexPatAnmFV;

/** Per-material texture-pattern track header; offset is relative to the
 *  owning Sdk2546cResTexPatAnm. */
typedef struct Sdk2546cDictTexPatAnmData {
    u16 numFV;
    u16 flag;
    s16 ratioDataFrame;
    u16 offset;
} Sdk2546cDictTexPatAnmData;

/** Borrowed texture-pattern animation resource prefix; the dictionary follows
 *  the name offsets at byte 0x0c. */
typedef struct Sdk2546cResTexPatAnm {
    u8 category0;
    u8 revision;
    u16 category1;
    u16 numFrame;
    u8 numTex;
    u8 numPltt;
    u16 ofsTexName;
    u16 ofsPlttName;
    Sdk2546cDict dict;
} Sdk2546cResTexPatAnm;

/** Borrowed texture SRT animation prefix; numFrame is the last valid frame. */
typedef struct Sdk2546cResTexSRTAnm {
    u32 anmHeader;
    u16 numFrame;
    u16 dummy_;
} Sdk2546cResTexSRTAnm;

/** Borrowed animation-object prefix; the caller owns the trailing map halfwords. */
typedef struct Sdk2546cAnmObj {
    s32 frame;
    s32 ratio;
    void *resAnm;
    void *funcAnm;
    struct Sdk2546cAnmObj *next;
    const void *resTex;
    u8 priority;
    u8 numMapData;
    u16 mapData[1];
} Sdk2546cAnmObj;

/** Borrowed node-info block: a dictionary whose records hold node offsets. */
typedef struct Sdk2546cResNodeInfo {
    Sdk2546cDict dict;
} Sdk2546cResNodeInfo;

/** Dictionary record holding a node's byte offset from the node-info block. */
typedef struct Sdk2546cDictNodeData {
    u32 offset;
} Sdk2546cDictNodeData;

/** Borrowed node SRT flags and first rotation element. */
typedef struct Sdk2546cResNodeData {
    u16 flag;
    s16 _00;
} Sdk2546cResNodeData;

/** Borrowed model-info prefix: node and material counts follow the three
 *  scaling-rule bytes. */
typedef struct Sdk2546cResMdlInfo {
    u8 sbcType;
    u8 scalingRule;
    u8 texMtxMode;
    u8 numNode;
    u8 numMat;
    u8 numShp;
    u8 firstUnusedMtxStackID;
    u8 dummy_;
    u8 pad_08[36]; /* remaining info fields; nodeInfo starts at byte 64 */
} Sdk2546cResMdlInfo;

/** Borrowed model prefix; nodeInfo begins at byte 64. */
typedef struct Sdk2546cResMdl {
    u32 size;
    u32 ofsSbc;
    u32 ofsMat;
    u32 ofsShp;
    u32 ofsEvpMtx;
    Sdk2546cResMdlInfo info;
    Sdk2546cResNodeInfo nodeInfo;
} Sdk2546cResMdl;

/** Borrowed joint animation resource; the SRT tag offset array follows it. */
typedef struct Sdk2546cResJntAnm {
    u32 anmHeader;
    u16 numFrame;
    u16 numNode;
    u32 flag;
    u32 ofsRot3;
    u32 ofsRot5;
} Sdk2546cResJntAnm;

/** One joint's packed SRT tag. */
typedef struct Sdk2546cResJntAnmSRTTag {
    u32 tag;
} Sdk2546cResJntAnmSRTTag;

/** Borrowed material block; the material dictionary follows the header. */
typedef struct Sdk2546cResMat {
    u32 header;
    Sdk2546cDict dict;
} Sdk2546cResMat;

/** Borrowed material-color animation resource; its dictionary starts at 8. */
typedef struct Sdk2546cResMatCAnm {
    u32 anmHeader;
    u16 numFrame;
    u16 flag;
    Sdk2546cDict dict;
} Sdk2546cResMatCAnm;

/** Per-material color animation track offsets. */
typedef struct Sdk2546cDictMatCAnmData {
    u32 diffuse;
    u32 ambient;
    u32 specular;
    u32 emission;
    u32 polygon_alpha;
} Sdk2546cDictMatCAnmData;

/** Borrowed 3x3 rotation matrix as produced by getRotDataByIdx_ (MtxFx33). */
typedef struct Sdk2546cMtx33 {
    s32 a[9];
} Sdk2546cMtx33;

/** Caller-owned joint animation result (NNSG3dJntAnmResult layout). */
typedef struct Sdk2546cJntAnmResult {
    u32 flag;
    s32 scale[3];
    s32 scaleEx0[3];
    s32 scaleEx1[3];
    Sdk2546cMtx33 rot;
    s32 trans[3];
} Sdk2546cJntAnmResult;

/** Caller-owned material animation result prefix used by the color tracks. */
typedef struct Sdk2546cMatAnmResult {
    u32 flag;
    u32 prmMatColor0;
    u32 prmMatColor1;
    u32 prmPolygonAttr;
} Sdk2546cMatAnmResult;

/** Borrowed render-state prefix: the command cursor is at 0, the node-info
 *  pointer at 0xd4 and the joint-scale callback at 0xe8. */
typedef struct Sdk2546cRenderState {
    u8 *c;
    u8 pad_04[0xd0]; /* callback vectors, caches and resource pointers */
    const Sdk2546cResNodeInfo *pResNodeInfo;
    const Sdk2546cResMat *pResMat;
    const void *pResShp;
    u32 unk_e0;
    u32 unk_e4;
    void (*funcJntScale)(Sdk2546cJntAnmResult *, const s32 *,
                         const u8 *, u32);
    u32 unk_ec;
    u32 unk_f0;
} Sdk2546cRenderState;

/** Look up a dictionary entry by its 16-byte name and return its data record
 *  (NNS_G3dGetResDataByName). Small dictionaries use a linear scan; 16+ entry
 *  dictionaries walk the name-bit tree. Returns null when not found. */
void *func_020257ec(const Sdk2546cDict *dict, const Sdk2546cResName *name);

/** Look up a dictionary entry index by its 16-byte name
 *  (NNS_G3dGetResDictIdxByName). Returns -1 when not found. */
int func_020259ac(const Sdk2546cDict *dict, const Sdk2546cResName *name);

/** Return the first data block (the model set) of a resource file.
 *  Evidence: callers treat the result as the model-set dictionary container. */
void *func_02025b14(const Sdk2546cFileHeader *header);

/** Return the texture block of a resource file (NNS_G3dGetTex).
 *  A one-block file yields its only block only when it is BTX0. */
void *func_02025b24(const Sdk2546cFileHeader *header);

/** Return a model by index from the file's first block (model set), or null. */
void *func_02025b64(const Sdk2546cFileHeader *header, u32 index);

/** Return the fixed-size texture name at a texture index, or null. */
const void *func_02025bc0(const Sdk2546cResTexPatAnm *patAnm, u32 index);

/** Return the fixed-size palette name at a palette index, or null. */
const void *func_02025bec(const Sdk2546cResTexPatAnm *patAnm, u32 index);

/** Return the dictionary data record at a texture-pattern track index, or null. */
void *func_02025c8c(const Sdk2546cResTexPatAnm *patAnm, u32 index);

/** Return the texture-pattern value whose frame range contains the given whole
 *  frame; the initial index is ratioDataFrame * frame, then adjusted by walking
 *  the frame table. */
const Sdk2546cTexPatAnmFV *func_02025c18(const Sdk2546cResTexPatAnm *patAnm,
                                        u32 index, u32 frame);

/** Clamp the object's fixed-point frame to the SRT animation's valid range and
 *  evaluate its tracks into the caller-owned result. */
void func_02025d3c(void *result, const Sdk2546cAnmObj *anmObj, u32 dataIdx);

/** Allocate and load a resource file's texture and palette VRAM keys
 *  (NNS_G3dResDefaultSetup), binding model sets to the texture for NSBMD.
 *  Returns zero on allocation failure or an unknown signature. */
int func_0202546c(void *resData);

/** Release the texture/palette VRAM keys owned by a resource file
 *  (NNS_G3dResDefaultRelease). Model-set binding is released first for NSBMD. */
void func_020256a4(void *resData);

/** Initialize a joint animation object from an NSBCA resource
 *  (NNSi_G3dAnmObjInitNsBca). The object must hold numNode map halfwords. */
void func_02025cc0(Sdk2546cAnmObj *anmObj, void *resAnm,
                   const Sdk2546cResMdl *resMdl);

/** Copy the current node's model translation into the joint result
 *  (getMdlTrans_). Reads the shared render-state command cursor. */
void func_02025d78(Sdk2546cJntAnmResult *result);

/** Forward the current node's model scale/rotation data to the joint-scale
 *  callback (getMdlScale_). Reads the shared render-state command cursor. */
void func_02025e10(Sdk2546cJntAnmResult *result);

/** Evaluate one joint SRT tag and all of its tracks into the caller-owned
 *  result, finishing through the render-state scale callback
 *  (getJntSRTAnmResult_). */
void func_02026020(const Sdk2546cResJntAnm *pJntAnm, u32 dataIdx,
                   s32 Frame, void *result);

/** Evaluate one joint translation track at a whole frame (getTransData_);
 *  supports step-1/2/4 sampling and quarter-frame blending. */
void func_020263d4(s32 *value, s32 frame, const u32 *data,
                   const Sdk2546cResJntAnm *jntAnm);

/** Evaluate one joint scale/inverse-scale track at a whole frame
 *  (getScaleData_); supports step-1/2/4 sampling and quarter-frame blending. */
void func_02026690(s32 *scale, s32 frame, const u32 *data,
                   const Sdk2546cResJntAnm *jntAnm);

/** Evaluate one joint scale/inverse-scale track at a fixed-point frame,
 *  including the end-to-start interpolation option (getScaleDataEx_). */
void func_02026884(s32 *scale, s32 frame, const u32 *data,
                   const Sdk2546cResJntAnm *jntAnm);

/** Evaluate one interpolated joint translation track at a fixed-point frame
 *  (getTransDataEx_). */
void func_02026534(s32 *value, s32 frame, const u32 *data,
                   const Sdk2546cResJntAnm *jntAnm);

/** Evaluate one joint rotation track at a whole frame (getRotData_). */
void func_02026a18(Sdk2546cMtx33 *pRot, s32 Frame, const u32 *pData,
                   const Sdk2546cResJntAnm *pJntAnm);

/** Evaluate one interpolated joint rotation track at a fixed-point frame
 *  (getRotDataEx_). */
void func_02026e30(Sdk2546cMtx33 *pRot, s32 Frame, const u32 *pData,
                   const Sdk2546cResJntAnm *pJntAnm);

/** Decode one packed rotation record into a 3x3 matrix (getRotDataByIdx_).
 *  Returns nonzero when the record is the compact 5-word euler form. */
int func_02027174(Sdk2546cMtx33 *rot, const void *rot3, const void *rot5,
                  u32 info);

/** Evaluate one packed material-color channel track at a whole frame
 *  (GetMatColAnmValue_). */
u16 func_020272e0(const Sdk2546cResMatCAnm *matAnm, u32 info, u32 frame);

/** Evaluate one material-color track's alpha byte at a whole frame
 *  (GetMatColAnmuAlphaValue_). */
u16 func_02027448(const Sdk2546cResMatCAnm *matAnm, u32 info, u32 frame);

/** Initialize a material-color animation object from an NSBMA resource
 *  (NNSi_G3dAnmObjInitNsBma). The object must hold numMat map halfwords. */
void func_02027534(Sdk2546cAnmObj *anmObj, void *resAnm,
                   const Sdk2546cResMdl *resMdl);

/** Evaluate one material's color tracks into the caller-owned result
 *  (GetMatColAnm_). */
void func_02027608(Sdk2546cMatAnmResult *result, const Sdk2546cAnmObj *anmObj,
                   u32 dataIdx);

#endif
