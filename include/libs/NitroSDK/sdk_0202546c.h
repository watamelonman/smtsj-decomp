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

/** Borrowed resource dictionary prefix (NNSG3dResDict layout). */
typedef struct Sdk2546cDict {
    u8 revision;
    u8 numEntry;
    u16 sizeDictBlk;
    u16 dummy_;
    u16 ofsEntry;
} Sdk2546cDict;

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

/** Borrowed animation-object prefix; the caller owns the rest. */
typedef struct Sdk2546cAnmObj {
    s32 frame;
    s32 ratio;
    void *resAnm;
} Sdk2546cAnmObj;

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

#endif
