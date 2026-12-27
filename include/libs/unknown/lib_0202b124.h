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

/* Borrowed sound archive info offset table (nnsys/snd_arc_internal.h
 * SndArcOffsetTable). The offsets are relative to the start of the info block
 * and zero means the entry is absent. */
typedef struct Unk02b124ArcOffsetTable {
    u32 count;
    u32 offsets[];
} Unk02b124ArcOffsetTable;

/* Borrowed sound archive info block (nnsys/snd/sndarc.h NNSSndArcInfo). The
 * block header occupies the first eight bytes; the six offset tables follow.
 * The archive's heap owns the block. */
typedef struct Unk02b124ArcInfo {
    u32 blockType;          /* +0x00: SNDBinaryBlockHeader */
    u32 blockSize;          /* +0x04: SNDBinaryBlockHeader */
    u32 seqOffset;          /* +0x08 */
    u32 seqArcOffset;       /* +0x0c */
    u32 bankOffset;         /* +0x10 */
    u32 waveArcOffset;      /* +0x14 */
    u32 playerInfoOffset;   /* +0x18 */
    u32 groupInfoOffset;    /* +0x1c */
    u32 strmPlayerInfoOffset; /* +0x20 */
    u32 strmOffset;         /* +0x24 */
} Unk02b124ArcInfo;

/* Borrowed sequence settings (nnsys/snd/seqdata.h NNSSndSeqParam). Only the
 * bank number is read by the archive loaders in this unit. */
typedef struct Unk02b124SeqParam {
    u16 bankNo;
    u8 volume;
    u8 channelPrio;
    u8 playerPrio;
    u8 playerNo;
    u16 reserved;
} Unk02b124SeqParam;

typedef struct Unk02b124SeqInfo {
    u32 fileId;
    Unk02b124SeqParam param;
} Unk02b124SeqInfo;

typedef struct Unk02b124SeqArcInfo {
    u32 fileId;
} Unk02b124SeqArcInfo;

/* A sequence-archive table entry: an offset into the archive data (-1 marks an
 * unused slot) followed by its sequence settings. */
typedef struct Unk02b124SeqArcSeqInfo {
    u32 offset;
    Unk02b124SeqParam param;
} Unk02b124SeqArcSeqInfo;

/* Borrowed bank entry (nnsys/snd_arc_internal.h SndArcBankInfo): the bank
 * file and its four wave-archive numbers, 0xffff marking an unused slot. */
typedef struct Unk02b124BankInfo {
    u32 fileId;
    u16 waveArcNo[4];
} Unk02b124BankInfo;

/* The wave-archive entry packs its 24-bit file id below the 8-bit flags
 * (nnsys/snd_arc_internal.h SndArcWaveArcInfo). */
typedef struct Unk02b124WaveArcInfo {
    u32 fileId : 24;
    u32 flags : 8;
} Unk02b124WaveArcInfo;

/* Borrowed player settings (nnsys/snd_arc_internal.h SndArcPlayerInfo). */
typedef struct Unk02b124PlayerInfo {
    u8 seqMax;
    u8 padding;
    u16 allocChBitFlag;
    u32 heapSize;
} Unk02b124PlayerInfo;

/* Borrowed group entry (nnsys/snd_arc_internal.h SndArcGroupInfo): count
 * items, each naming an item type (0 sequence, 1 bank, 2 wave archive,
 * 3 sequence archive), its load flags and the item number. */
typedef struct Unk02b124GroupItem {
    u8 type;
    u8 loadFlag;
    u16 padding;
    u32 index;
} Unk02b124GroupItem;

typedef struct Unk02b124GroupInfo {
    u32 count;
    Unk02b124GroupItem items[];
} Unk02b124GroupInfo;

/* Opaque borrowed sequence player handle (NNSSndHandle); the player subsystem
 * owns the record and this unit only forwards it. */
typedef struct Unk02b124SndHandle Unk02b124SndHandle;

/* Opaque borrowed OS mutex storage (OSMutex); only its address is passed to
 * the lock helpers. */
typedef struct Unk02b124Mutex {
    u8 storage[0x18];
} Unk02b124Mutex;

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

/* NitroSDK FSFileID: archive pointer and file index. Passed by value to the
 * fast-open helper, so it is a struct rather than an array. */
typedef struct Unk02b124FileId {
    void *archive;
    u32 fileId;
} Unk02b124FileId;

/* Borrowed sound-archive file header (nnsys/snd/sndarc.h NNSSndArcHeader).
 * The 16-byte SNDBinaryFileHeader is followed by the symbol, info, FAT and
 * file-image offset/size pairs that NNS_SndArcSetup reads into the archive. */
typedef struct Unk02b124ArcHeader {
    u8 fileHeader[0x10];   /* +0x00: SNDBinaryFileHeader */
    u32 symbolOffset;      /* +0x10 */
    u32 symbolSize;        /* +0x14 */
    u32 infoOffset;        /* +0x18 */
    u32 infoSize;          /* +0x1c */
    u32 fatOffset;         /* +0x20 */
    u32 fatSize;           /* +0x24 */
    u32 fileImageOffset;   /* +0x28 */
    u32 fileImageSize;     /* +0x2c */
} Unk02b124ArcHeader;

/* Borrowed sound archive view (nnsys/snd/sndarc.h NNSSndArc). The header is
 * 0x30 bytes, followed by the open flag, the 0x48-byte FSFile, the 64-bit file
 * id and the three loaded blocks. Only the fields touched by this unit are
 * named; the provider owns the record and the blocks it points at. */
typedef struct Unk02b124SndArc {
    Unk02b124ArcHeader header; /* +0x00: NNSSndArcHeader */
    int fileOpen;          /* +0x30: set once FS_OpenFileFast succeeds */
    u8 file[0x48];         /* +0x34: FSFile */
    Unk02b124FileId fileId; /* +0x7c: FSFileID */
    Unk02b124Fat *fat;             /* +0x84: loaded FAT block */
    void *symbol;          /* +0x88: loaded symbol block */
    Unk02b124ArcInfo *info; /* +0x8c: loaded info block */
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

/* Sound heap disposal callback: block memory, its size and two user words. */
typedef void (*Unk02b124DisposeFunc)(void *mem, u32 size, u32 data1, u32 data2);

/* Sound heap block header (nnsys/snd_arc_internal.h SndHeapBlock). The 32-byte
 * header precedes the caller's data and is linked into its section's block
 * list; the frame heap owns the storage. */
typedef struct Unk02b124SndHeapBlock {
    void *linkPrev;              /* +0x00: blockList link */
    void *linkNext;              /* +0x04: blockList link */
    u32 size;                    /* +0x08: requested size */
    Unk02b124DisposeFunc callback; /* +0x0c */
    u32 data1;                   /* +0x10 */
    u32 data2;                   /* +0x14 */
    u8 pad_0018[8];              /* +0x18: pads the header to 32 bytes */
} Unk02b124SndHeapBlock;

/* Borrowed archive-stream command: list link then the player it refers to.
 * Only the player field is read; the command pool owns the storage. */
typedef struct Unk02b124ArcStrmCommand {
    void *linkPrev;              /* +0x00 */
    void *linkNext;              /* +0x04 */
    struct Unk02b124ArcStrmPlayer *player; /* +0x08 */
} Unk02b124ArcStrmCommand;

/* Borrowed view of an object that embeds a sound stream at +0x00 and counts
 * its channel users at +0x120. The size of the leading stream area is only
 * known from that offset; the owner keeps the storage. */
typedef struct Unk02b124StrmUser {
    u8 pad_0000[0x120];    /* +0x00: stream passed to the channel release */
    u32 unk_0120;          /* +0x120: outstanding channel users */
} Unk02b124StrmUser;

/* Borrowed view with three state flags at +0x110 and an optional pointer to a
 * caller-owned word at +0x14c. Only these two fields are accessed here. */
typedef struct Unk02b124FlagOwner {
    u8 pad_0000[0x110];
    u32 unk_0110;          /* +0x110: bits 0..2 are state flags */
    u8 pad_0114[0x38];
    u32 *unk_014c;         /* +0x14c: optional word cleared on reset */
} Unk02b124FlagOwner;

/* Borrowed sound archive stream player view (nnsys/snd_arc_strm_internal.h
 * SndArcStrmPlayer). The leading embedded stream and fader are not touched by
 * this unit; the provider owns the player, its handle and command lists. */
typedef struct Unk02b124ArcStrmHandle {
    struct Unk02b124ArcStrmPlayer *player;
} Unk02b124ArcStrmHandle;

typedef struct Unk02b124ArcStrmPlayer {
    u8 pad_0000[0xe8];     /* +0x00: embedded SndStrm and padding */
    Unk02b124Fader fader;  /* +0xe8: volume fader */
    u8 pad_00f8[0x18];     /* +0xf8: remaining stream state */
    s32 isActive : 1;      /* +0x110: bit 0 */
    s32 isStarted : 1;     /* +0x110: bit 1 */
    s32 isPrepared : 1;    /* +0x110: bit 2 */
    s32 isFadeOut : 1;     /* +0x110: bit 3 */
    s32 unused : 28;
    s32 isValid;           /* +0x114: false means force-stop this frame */
    s32 isReady;           /* +0x118: prepared stream may start */
    u8 pad_011c[4];
    u32 chRefCount;        /* +0x120: outstanding channel users */
    u8 pad_0124[0x28];
    Unk02b124ArcStrmHandle *handle; /* +0x14c: optional handle */
    u32 unk_0150;
    int initVolume;        /* +0x154: base decibel table index */
    int extVolume;         /* +0x158: extra decibel table index */
    int volume;            /* +0x15c: last submitted decibels */
    u8 pad_0160[8];
    void (*disposeFunc)(struct Unk02b124ArcStrmPlayer *player); /* +0x168 */
    u32 unk_016c;
    void (*stopFunc)(struct Unk02b124ArcStrmPlayer *player); /* +0x170 */
} Unk02b124ArcStrmPlayer;

/* Borrowed archive-stream command work. The mutex starts at +0x4c8 and the
 * command list at +0x4e0; the thread work object is owned by the sound
 * archive stream subsystem. */
typedef struct Unk02b124ArcStrmThreadWork {
    u8 pad_0000[0x4c8];    /* +0x000: work area before the mutex */
    Unk02b124Mutex mutex;  /* +0x4c8: guards the thread work */
    Unk02b124FndList commandList; /* +0x4e0: commands referencing players */
} Unk02b124ArcStrmThreadWork;

/* Global archive-stream work block; threadWork is optional. */
typedef struct Unk02b124ArcStrmWork {
    u32 unk_0000;
    Unk02b124ArcStrmThreadWork *threadWork; /* +0x04 */
} Unk02b124ArcStrmWork;

/* Borrowed SNDBinaryFileHeader prefix; only fileSize (+0x08), the end of the
 * last wave in a single-load archive, is read here. */
typedef struct Unk02b124BinaryFileHeader {
    u8 magic[4];
    u16 byteOrder;
    u16 version;
    u32 fileSize;          /* +0x08: total archive byte size */
} Unk02b124BinaryFileHeader;

/* The first 0x3c bytes of a wave archive (file header, block header and wave
 * count); single-wave loading retains them in the cached wave archive table. */
typedef struct Unk02b124WaveArcHeader {
    u8 header[0x38];
    u32 waveCount;         /* +0x38: number of wave offsets in the archive */
} Unk02b124WaveArcHeader;

/* A single-wave-loaded archive table: its 0x3c-byte header followed by the
 * wave offset/cache-address slots owned by the sound heap. */
typedef struct Unk02b124WaveArcTable {
    u8 header[0x38];
    u32 waveCount;         /* +0x38: number of wave offsets */
    u32 offsets[];         /* +0x3c: offsets then cached addresses */
} Unk02b124WaveArcTable;

/* Current sound archive singleton. The original stores a single pointer here;
 * every helper in this unit reads or writes that pointer. */
extern Unk02b124SndArc *data_0215d070;

/* Scratch header used when reading a single-load wave archive's fixed prefix. */
extern Unk02b124WaveArcHeader data_0215d074;

/* Four archive-stream players updated once per frame. */
extern Unk02b124ArcStrmPlayer data_0215d74c[4];

/* Archive-stream command list, mutex and global thread-work selector. */
extern Unk02b124FndList data_0215d740;
extern Unk02b124Mutex data_0215d728;
extern Unk02b124ArcStrmWork data_0215d0b0;

#endif
