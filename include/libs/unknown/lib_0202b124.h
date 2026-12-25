#ifndef LIB_0202B124_H
#define LIB_0202B124_H
#include "types.h"

/* Borrowed NitroSystem foundation-list layout (nnsys/fnd/list.h). The list
 * header is embedded in caller-owned storage; objects own their links. */
typedef struct Unk02b124FndList {
    void *head;
    void *tail;
    u16 count;
    u16 offset;
} Unk02b124FndList;

/** Each FAT entry caches a borrowed file address after its offset and size. */
typedef struct Unk02b124File {
    u32 offset;
    u32 size;
    const void *mem;
    u32 reserved;
} Unk02b124File;

/** The archive owns this variable-length table of fileCount entries. */
typedef struct Unk02b124Fat {
    u32 blockType;
    u32 blockSize;
    u32 fileCount;
    Unk02b124File files[];
} Unk02b124Fat;

/** Caller-owned linear fade state, with progress measured in update frames. */
typedef struct Unk02b124Fader {
    s32 origin;
    s32 target;
    s32 counter;
    s32 frames;
} Unk02b124Fader;

/* Borrowed sound archive view (nnsys/snd/sndarc.h NNSSndArc). The header is
 * 0x30 bytes, followed by the open flag, the 0x48-byte FSFile, the 64-bit file
 * id and the three loaded blocks. Only the fields touched by this unit are
 * named; the provider owns the record and the blocks it points at. */
typedef struct Unk02b124SndArc {
    u8 header[0x30];       /* +0x00: NNSSndArcHeader */
    int fileOpen;          /* +0x30: set once FS_OpenFileFast succeeds */
    u8 file[0x48];         /* +0x34: FSFile */
    u32 fileId[2];         /* +0x7c: 64-bit FSFileID */
    Unk02b124Fat *fat;             /* +0x84: loaded FAT block */
    void *symbol;          /* +0x88: loaded symbol block */
    void *info;            /* +0x8c: loaded info block */
    s32 loadBlockSize;     /* +0x90: read chunk size, 0 reads at once */
} Unk02b124SndArc;

/* Borrowed sound heap view (nnsys/snd_arc_internal.h NNSSndHeap): a foundation
 * frame heap followed by the section list. The frame heap owns the storage. */
typedef struct Unk02b124SndHeap {
    void *frmHeap;         /* +0x00: foundation frame heap */
    Unk02b124FndList sectionList; /* +0x04: loaded sections */
} Unk02b124SndHeap;

/* Borrowed sound heap section (nnsys/snd_arc_internal.h SndHeapSection): the
 * block list first, then the link used by the heap's section list. */
typedef struct Unk02b124SndHeapSection {
    Unk02b124FndList blockList; /* +0x00: blocks in this section */
    void *linkPrev;             /* +0x0c: sectionList link */
    void *linkNext;             /* +0x10: sectionList link */
} Unk02b124SndHeapSection;

/* Current sound archive singleton. The original stores a single pointer here;
 * every helper in this unit reads or writes that pointer. */
extern Unk02b124SndArc *data_0215d070;

#endif
