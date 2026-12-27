/* NitroSystem sound archive, heap, loader, player and stream helpers. The
 * implementations follow the public reconstruction in
 * ctrl-cheeb-del/pokeheartgold lib/NitroSystem/src/{snd_arc,snd_heap,
 * snd_arc_loader,snd_arc_loader_wave,snd_arc_player,snd_fader,snd_arc_strm}.c.
 * The delinked object keeps the original linker names because
 * config/arm9/symbols.txt is human-owned, so descriptive names live in comments. */
#include "libs/unknown/lib_0202b124.h"
#include "libs/NitroSDK/sdk_020090c4.h"

/** NNS_FndDestroyFrmHeap: release a foundation frame heap. */
extern void func_02020650(void *frmHeap);
/** NNS_FndInitList: initialize a caller-owned intrusive list. */
extern void func_0201fc2c(Unk02b124FndList *list, u16 offset);

/** NNS_FndGetPrevListObject: previous list object, or the tail for null. */
extern void *func_0201fdf0(Unk02b124FndList *list, void *object);
/** NNS_FndGetNextListObject: next list object, or the head for null. */
extern void *func_0201fdd8(Unk02b124FndList *list, void *object);
/** NNS_FndRemoveListObject: unlink an object from a list. */
extern void func_0201fd78(Unk02b124FndList *list, void *object);
/** NNS_FndCreateFrmHeap: create a frame heap in caller storage. */
extern void *func_02020618(void *start, u32 size, u16 options);
/** FS_ConvertPathToFileID: resolve a ROM path to a file id. */
extern int func_0200bc70(Unk02b124FileId *fileId, const char *path);
/** FS_InitFile: initialize an FSFile. */
extern void func_0200ba88(void *file);
/** FS_OpenFileFast: open a file by its id. */
extern int func_0200bcf8(void *file, Unk02b124FileId fileId);
/** FS_SeekFile and FS_ReadFile on an open FSFile. */
extern int func_0200bf14(void *file, s32 offset, int origin);
extern s32 func_0200bf04(void *file, void *buffer, s32 length);
/** snd_arc.c NNS_SndArcSetup: read the archive header, FAT, info and optional
 * symbol blocks into the sound heap. */
int func_0202b1a4(Unk02b124SndArc *arc, Unk02b124SndHeap *heap, int symbolLoad);
/** Info/FAT/symbol heap-disposal callbacks used while loading header blocks. */
int func_0202b744(void *mem, u32 size, Unk02b124SndArc *arc, void *arg);
int func_0202b750(void *mem, u32 size, Unk02b124SndArc *arc, void *arg);
int func_0202b75c(void *mem, u32 size, Unk02b124SndArc *arc, void *arg);
/** Loader-side disposal callback: the first user word is the archive and the
 * second is the file id whose cached address is dropped. */
typedef void (*Unk02b124LoadDisposeFunc)(void *mem, u32 size, Unk02b124SndArc *arc, u32 fileId);

/** snd_heap.c EraseSync: wait until the driver is done with released data. */
extern void func_0202bad8(void);
/** snd_heap.c NewSection: append a frame-heap-owned section. */
extern int func_0202ba9c(Unk02b124SndHeap *heap);
/** snd_arc_loader.c LoadSeq: return the cached sequence or read it. */
extern void *func_0202bf64(u32 fileId, Unk02b124SndHeap *heap, int setAddress);
/** snd_arc_loader.c LoadWaveArc: return the cached wave archive or read it. */
extern void *func_0202c0a8(u32 fileId, Unk02b124SndHeap *heap, int setAddress);
/** snd_arc_strm.c ShutdownPlayer__SndArc: release a stream player. */
extern void func_0202c8cc(Unk02b124ArcStrmPlayer *player);
/** snd_arc_loader.c NNSi_SndArcLoadBank: load or fetch a bank. */
extern int func_0202bcf8(int bankNo, u32 loadFlag, Unk02b124SndHeap *heap, int setAddress,
    void **pData);
/** snd_arc.c NNS_SndArcReadFile: read a file into a buffer. */
extern int func_0202b624(u32 fileId, void *buffer, int size, u32 offset);
/** snd_arc_loader.c LoadWaveArcTable: load a single-load wave archive table. */
extern Unk02b124WaveArcTable *func_0202c114(u32 fileId, Unk02b124SndHeap *heap,
    int setAddress);
/** snd_heap.c NNS_SndHeapAlloc: allocate a block with header and callback. */
extern void *func_0202b8ac(Unk02b124SndHeap *heap, u32 size,
    Unk02b124DisposeFunc callback, u32 data1, u32 data2);
/** DC_StoreRange: flush a CPU-written range to main memory. */
extern void func_02006c78(void *address, u32 size);
/** NNS_FndFreeToFrmHeap: release allocations back to a frame heap mark. */
extern void func_02020690(void *frmHeap, s32 mode);
/** OS_LockMutex and OS_UnlockMutex. */
extern void func_02006a8c(Unk020090c4_Object *object);
extern void func_02006b10(Unk020090c4_Object *object);
/** NNS_SndStrmStop: stop a stream. */
extern void func_0202ab84(void *stream);
/** NNS_SndStrmStart and NNS_SndStrmSetVolume on an embedded stream. */
extern void func_0202ab30(void *stream);
extern void func_0202aba0(void *stream, int volume);
/** Decibel lookup table shared with the sequence player update. */
extern const s16 data_0212a510[];
/** NNS_SndPlayerSetPlayableSeqCount, SetAllocatableChannel and CreateHeap. */
extern void func_02029ff8(int playerNo, int seqCount);
extern void func_0202a018(int playerNo, u32 chBitFlag);
extern int func_0202a030(int playerNo, void *heap, u32 size);
/** SND_GetNextInstData: advance to the next instrument in a bank. */
extern int func_0200a0fc(const void *bank, void *instData, SdkInstrumentPosition *instPos);
/** StartSeqArc: start a sequence from a sequence archive. */
extern int func_0202c634(Unk02b124SndHandle *handle, int playerNo, int bankNo, int playerPrio,
    const Unk02b124SeqArcSeqInfo *seqInfo, void *seqArc, int seqArcNo, int index);
/** Archive info table getters used by the player helpers below. */
extern const Unk02b124SeqArcInfo *func_0202b408(int index);
extern const Unk02b124PlayerInfo *func_0202b534(int index);

/** snd_arc.c NNS_SndArcInit: clear the cached blocks, open the archive file by
 * path, load its header blocks and make it the current archive on success.
 * Failures leave the archive closed or partially loaded; nothing is returned. */
void func_0202b124(Unk02b124SndArc *arc, const char *path, Unk02b124SndHeap *heap, int symbolLoad)
{
    arc->info = 0;
    arc->fat = 0;
    arc->symbol = 0;
    arc->loadBlockSize = 0;
    if (!func_0200bc70(&arc->fileId, path)) {
        return;
    }
    func_0200ba88(arc->file);
    if (!func_0200bcf8(arc->file, arc->fileId)) {
        return;
    }
    arc->fileOpen = 1;
    if (func_0202b1a4(arc, heap, symbolLoad)) {
        data_0215d070 = arc;
    }
}

/** snd_arc.c NNS_SndArcSetup: seek the open archive file to its start, read
 * the 0x30-byte NNSSndArcHeader into the archive, and when a heap is supplied
 * load the info, FAT and optional symbol blocks through NNS_SndHeapAlloc with
 * their dispose callbacks. A null heap keeps only the header. symbolLoad with
 * a non-zero symbolSize loads the symbol block. Evidence: nnsys/snd/sndarc.h
 * NNS_SndArcSetup and NNSSndArcHeader offsets +0x10..+0x24; pokeheartgold
 * snd_arc.c. Returns true on success. */
int func_0202b1a4(Unk02b124SndArc *arc, Unk02b124SndHeap *heap, int symbolLoad)
{
    if (!func_0200bf14(arc->file, 0, 0)) {
        return 0;
    }
    if (func_0200bf04(arc->file, arc, sizeof(Unk02b124ArcHeader)) != sizeof(Unk02b124ArcHeader)) {
        return 0;
    }
    if (heap != 0) {
        arc->info = func_0202b8ac(heap, arc->header.infoSize,
            (Unk02b124DisposeFunc)func_0202b744, (u32)arc, 0);
        if (arc->info == 0) {
            return 0;
        }
        if (!func_0200bf14(arc->file, arc->header.infoOffset, 0)) {
            return 0;
        }
        {
            /* Keep the read result in a local so mwcc emits cmp r0, r1. */
            s32 nread = func_0200bf04(arc->file, arc->info, arc->header.infoSize);

            if (nread != arc->header.infoSize) {
                return 0;
            }
        }
        arc->fat = func_0202b8ac(heap, arc->header.fatSize,
            (Unk02b124DisposeFunc)func_0202b750, (u32)arc, 0);
        if (arc->fat == 0) {
            return 0;
        }
        if (!func_0200bf14(arc->file, arc->header.fatOffset, 0)) {
            return 0;
        }
        {
            s32 nread = func_0200bf04(arc->file, arc->fat, arc->header.fatSize);

            if (nread != arc->header.fatSize) {
                return 0;
            }
        }
        if (symbolLoad && arc->header.symbolSize != 0) {
            arc->symbol = func_0202b8ac(heap, arc->header.symbolSize,
                (Unk02b124DisposeFunc)func_0202b75c, (u32)arc, 0);
            if (arc->symbol == 0) {
                return 0;
            }
            if (!func_0200bf14(arc->file, arc->header.symbolOffset, 0)) {
                return 0;
            }
            {
                s32 nread = func_0200bf04(arc->file, arc->symbol, arc->header.symbolSize);

                if (nread != arc->header.symbolSize) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

/** NNS_SndArcSetCurrent: make arc the current sound archive and return the
 * previous one. Evidence: snd_arc.c stores the argument in gSndCurrentArc and
 * returns the old value. */
Unk02b124SndArc *func_0202b37c(Unk02b124SndArc *arc)
{
    Unk02b124SndArc *old = data_0215d070;

    data_0215d070 = arc;
    return old;
}

/** NNS_SndArcGetCurrent: return the current sound archive, or null when none
 * is selected. Evidence: snd_arc.c loads gSndCurrentArc. */
Unk02b124SndArc *func_0202b394(void)
{
    return data_0215d070;
}

/** snd_arc.c NNS_SndArcGetFileSize: size of a FAT entry in the current
 * archive, or 0 for an out-of-range file ID. */
u32 func_0202b5fc(u32 fileId)
{
    Unk02b124Fat *fat = data_0215d070->fat;

    if (fileId >= fat->fileCount) {
        return 0;
    }
    return fat->files[fileId].size;
}

/** snd_arc.c NNS_SndArcGetFileAddress: cached address of a FAT entry in the
 * current archive, or null for an out-of-range file ID. */
const void *func_0202b6ec(u32 fileId)
{
    Unk02b124Fat *fat = data_0215d070->fat;

    if (fileId >= fat->fileCount) {
        return 0;
    }
    return fat->files[fileId].mem;
}

/** NNS_SndArcSetLoadBlockSize: set the read chunk size used by
 * NNS_SndArcReadFile; 0 reads a whole file at once. Evidence: snd_arc.c
 * NNS_SndArcReadFile reads arc->loadBlockSize, and the callers in
 * unit_020caea8 raise it to 0x400 around a load and restore it to 0. */
void func_0202b730(s32 blockSize)
{
    data_0215d070->loadBlockSize = blockSize;
}

/** InfoDisposeCallback: clear the archive's info pointer when its block is
 * freed. The memory, size and user-data arguments are unused. Evidence:
 * snd_arc.c InfoDisposeCallback. */
int func_0202b744(void *mem, u32 size, Unk02b124SndArc *arc, void *arg)
{
    (void)mem;
    (void)size;
    (void)arg;
    arc->info = 0;
    return 0;
}

/** FatDisposeCallback: clear the archive's FAT pointer when its block is
 * freed. The memory, size and user-data arguments are unused. Evidence:
 * snd_arc.c FatDisposeCallback. */
int func_0202b750(void *mem, u32 size, Unk02b124SndArc *arc, void *arg)
{
    (void)mem;
    (void)size;
    (void)arg;
    arc->fat = 0;
    return 0;
}

/** SymbolDisposeCallback: clear the archive's symbol pointer when its block is
 * freed. The memory, size and user-data arguments are unused. Evidence:
 * snd_arc.c SymbolDisposeCallback. */
int func_0202b75c(void *mem, u32 size, Unk02b124SndArc *arc, void *arg)
{
    (void)mem;
    (void)size;
    (void)arg;
    arc->symbol = 0;
    return 0;
}

/** snd_heap.c NNS_SndHeapClear: release every block newest-first through its
 * disposal callback, remove each section, free the whole frame heap and start
 * a fresh section. The return value reports whether that new section exists. */
int func_0202b7f0(Unk02b124SndHeap *heap)
{
    Unk02b124SndHeapSection *section;
    int needSync = 0;
    Unk02b124SndHeapBlock *block;

    section = func_0201fdf0(&heap->sectionList, 0);
    while (section) {
        block = func_0201fdf0(&section->blockList, 0);
        while (block) {
            if (block->callback) {
                block->callback(block + 1, block->size, block->data1, block->data2);
                needSync = 1;
            }
            block = func_0201fdf0(&section->blockList, block);
        }
        func_0201fd78(&heap->sectionList, section);
        section = func_0201fdf0(&heap->sectionList, 0);
    }
    func_02020690(heap->frmHeap, 3);
    if (needSync) {
        func_0202bad8();
    }
    return func_0202ba9c(heap);
}

/** NNS_SndHeapDestroy: clear the heap's allocations, then destroy the
 * foundation frame heap. Evidence: snd_heap.c; the ROM calls NNS_SndHeapClear
 * and then NNS_FndDestroyFrmHeap on +0x00. */
void func_0202b7d8(Unk02b124SndHeap *heap)
{
    func_0202b7f0(heap);
    func_02020650(heap->frmHeap);
}

/** InitHeapSection: initialize the section's block list with the link offset
 * of SndHeapBlock, which is zero. Evidence: snd_arc_internal.h SndHeapSection
 * and snd_heap.c InitHeapSection. */
void func_0202ba58(Unk02b124SndHeapSection *section)
{
    func_0201fc2c(&section->blockList, 0);
}

/** Query available frame heap bytes at the requested alignment. */
extern u32 func_020206bc(void *frmHeap, int alignment);
/** Submit queued driver commands with the given blocking flags. */
extern void func_020098c0(u32 flags);
/** Wait for the driver to finish commands through tag. */
extern void func_02009a7c(u32 tag);
/** Load a group into heap, returning zero on success. */
extern int func_0202bb10(int groupNo, Unk02b124SndHeap *heap);
/** Clear the archive file address if it still refers to this block. */
extern void func_0202c21c(void *block, Unk02b124SndArc *arc, u32 fileId);
/** SND_DestroyBank: disconnect a bank from its wave archives. */
extern void func_02009ffc(void *bank);
/** NNS_SndStrmFreeChannel: release a stream's hardware channels. */
extern void func_0202a968(void *stream);
/** OS_DisableInterrupts: mask IRQs and return the previous state. */
extern u32 func_02007a58(void);
/** OS_RestoreInterrupts: restore a state returned by func_02007a58. */
extern void func_02007a6c(u32 state);
/** NNS_FndAppendListObject: append object to the tail of list. */
extern void func_0201fc70(Unk02b124FndList *list, void *object);
/** NNSi_SndFaderGet: current interpolated fader value. */
extern s32 func_0202ca70(Unk02b124Fader *fader);
/** Foundation list that func_0202c9c4 appends to under interrupt lock. */
extern Unk02b124FndList data_0215d0bc;

/** snd_arc.c NNS_SndArcSetFileAddress caches a borrowed address for a valid
 * file ID in the current archive's FAT. */
void func_0202b714(u32 fileId, const void *address)
{
    data_0215d070->fat->files[fileId].mem = address;
}

/** snd_heap.c NNS_SndHeapGetFreeSize reserves a 32-byte block header and
 * rounds the remaining payload down to a whole number of cache lines. */
u32 func_0202ba34(Unk02b124SndHeap *heap)
{
    u32 available = func_020206bc(heap->frmHeap, 32);

    if (available < 32) {
        return 0;
    }
    return (available - 32) & ~31u;
}

/** snd_heap.c EraseSync waits until the driver is done with released data. */
void func_0202bad8(void)
{
    u32 tag = func_02009ae8();

    func_020098c0(1);
    func_02009a7c(tag);
}

/** snd_arc_loader.c NNS_SndArcLoadGroup converts the loader status to a
 * success flag for callers that do not need individual error codes. */
int func_0202baf8(int groupNo, Unk02b124SndHeap *heap)
{
    return func_0202bb10(groupNo, heap) == 0;
}

/** snd_arc_loader.c SeqDisposeCallback: drop the cached file address, then
 * invalidate the driver's copy of the freed sequence data range. */
void func_0202c274(void *mem, u32 size, Unk02b124SndArc *arc, u32 fileId)
{
    func_0202c21c(mem, arc, fileId);
    func_020094c8((u32)mem, (u32)((u8 *)mem + size));
}

/** snd_arc_loader.c BankDisposeCallback: drop the cached file address,
 * invalidate the freed bank range and disconnect the bank's wave links. */
void func_0202c29c(void *mem, u32 size, Unk02b124SndArc *arc, u32 fileId)
{
    func_0202c21c(mem, arc, fileId);
    func_020094e8((u32)mem, (u32)((u8 *)mem + size));
    func_02009ffc(mem);
}

/** The callback pointer at 0202c218 and SDK unlink call identify the wave
 * archive table disposal path. Drop its cached address before bank links. */
void func_0202c2fc(Unk020090c4_Counted *table, u32 size, Unk02b124SndArc *arc, u32 fileId)
{
    (void)size;
    func_0202c21c(table, arc, fileId);
    func_0200a094(table);
}

/** Clear the optional word at +0x14c and its pointer, then clear the three
 * state flags at +0x110. */
void func_0202c808(Unk02b124FlagOwner *owner)
{
    if (owner->unk_014c != 0) {
        *owner->unk_014c = 0;
        owner->unk_014c = 0;
    }
    owner->unk_0110 &= ~1u;
    owner->unk_0110 &= ~4u;
    owner->unk_0110 &= ~2u;
}

/** Drop one channel user; the last one releases the embedded stream's
 * channels through NNS_SndStrmFreeChannel. */
void func_0202c930(Unk02b124StrmUser *user)
{
    if (user->unk_0120 == 0) {
        return;
    }
    if (--user->unk_0120 != 0) {
        return;
    }
    func_0202a968(user);
}

/** Append object to the list at data_0215d0bc with interrupts disabled. */
void func_0202c9c4(void *object)
{
    u32 state = func_02007a58();

    func_0201fc70(&data_0215d0bc, object);
    func_02007a6c(state);
}

/** snd_fader.c NNSi_SndFaderInit starts at zero with no pending fade. */
void func_0202ca30(Unk02b124Fader *fader)
{
    fader->target = 0;
    fader->origin = 0;
    fader->frames = 0;
    fader->counter = 0;
}

/** snd_fader.c NNSi_SndFaderSet: start a fade from the current value to
 * target over frames updates. */
void func_0202ca48(Unk02b124Fader *fader, s32 target, s32 frames)
{
    fader->origin = func_0202ca70(fader);
    fader->target = target;
    fader->frames = frames;
    fader->counter = 0;
}

/** snd_fader.c NNSi_SndFaderUpdate advances one frame while a fade is active. */
void func_0202caa4(Unk02b124Fader *fader)
{
    if (fader->counter < fader->frames) {
        fader->counter++;
    }
}

/** snd_fader.c NNSi_SndFaderIsFinished includes zero-duration fades. */
int func_0202cabc(Unk02b124Fader *fader)
{
    return fader->counter >= fader->frames;
}

/** Allocate section storage from the frame heap with byte alignment. */
extern void *func_0202065c(void *heap, u32 size, s32 alignment);
/** Save the frame heap bounds under the section level for later rollback. */
extern int func_020206f4(void *heap, u32 tag);
/** Restore saved bounds, with zero selecting the latest record. */
extern int func_02020744(void *heap, u32 tag);
/** Select a borrowed archive and return the previous selection. */
extern Unk02b124SndArc *func_0202b37c(Unk02b124SndArc *arc);

/** snd_heap.c NewSection appends a frame-heap-owned section on success. */
int func_0202ba9c(Unk02b124SndHeap *heap)
{
    Unk02b124SndHeapSection *section = func_0202065c(heap->frmHeap, sizeof(*section), 4);

    if (!section) {
        return 0;
    }
    func_0202ba58(section);
    func_0201fc70(&heap->sectionList, section);
    return 1;
}

/** snd_heap.c InitHeap links sections at +12 and creates the initial level. */
int func_0202ba68(Unk02b124SndHeap *heap, void *frmHeap)
{
    func_0201fc2c(&heap->sectionList, 12);
    heap->frmHeap = frmHeap;
    return func_0202ba9c(heap) != 0;
}

/** snd_heap.c NNS_SndHeapSaveState returns the restore level or -1, undoing
 * the frame heap checkpoint if the new section cannot be allocated. */
int func_0202b914(Unk02b124SndHeap *heap)
{
    u16 level = heap->sectionList.count;
    void *frmHeap = heap->frmHeap;

    if (!func_020206f4(frmHeap, level)) {
        return -1;
    }
    if (func_0202ba9c(heap)) {
        return heap->sectionList.count - 1;
    }
    func_02020744(heap->frmHeap, 0);
    return -1;
}

/** Disposal callbacks pass an optional archive. Protect the temporary switch
 * from interrupts and preserve any replacement cached under the same ID. */
void func_0202c21c(void *block, Unk02b124SndArc *arc, u32 fileId)
{
    if (arc) {
        Unk02b124SndArc *previous;
        u32 state = func_02007a58();
        previous = func_0202b37c(arc);

        if (block == func_0202b6ec(fileId)) {
            func_0202b714(fileId, 0);
        }
        func_0202b37c(previous);
        func_02007a6c(state);
    }
}

/** The driver range invalidation and wave archive destructor at 0200a094
 * release a whole archive after removing its cached address. */
void func_0202c2cc(Unk020090c4_Counted *table, u32 size, Unk02b124SndArc *arc, u32 fileId)
{
    func_0202c21c(table, arc, fileId);
    func_02009508(table, (u8 *)table + size);
    func_0200a094(table);
}

/** Clear the wave slot only if it still refers to the freed buffer, then
 * invalidate its byte range even if the slot has since been replaced. */
void func_0202c31c(void *mem, u32 size, Unk020090c4_Counted *table, s32 index)
{
    if (mem == func_0200a2e8(table, index)) {
        func_0200a2b4(table, index, 0);
    }
    func_02009508(mem, (u8 *)mem + size);
}

/** A borrowed 12-byte entry uses an all-ones first word for unused slots. */
typedef struct Unk02b124Entry {
    u32 firstWord;
    u32 unknown[2];
} Unk02b124Entry;

/** The provider stores the entry count immediately before the array at +32;
 * the word before it is the sequence data's offset from the table start. */
typedef struct Unk02b124Table {
    u8 header[24];
    u32 baseOffset;
    u32 count;
    Unk02b124Entry entries[];
} Unk02b124Table;

/** Return a borrowed entry, or null for an invalid index or unused slot. */
const Unk02b124Entry *func_0202c9f0(const Unk02b124Table *table, int index)
{
    const Unk02b124Entry *entry;

    if (index < 0) {
        return 0;
    }
    if ((u32)index >= table->count) {
        return 0;
    }
    entry = &table->entries[index];
    if (entry->firstWord == 0xffffffffu) {
        return 0;
    }
    return entry;
}

/** Borrowed instrument record returned by SND_GetNextInstData; only the type,
 * wave number and wave-archive slot are read here. */
typedef struct Unk02b124InstData {
    u8 type;
    u8 padding;
    u16 waveNo;
    u16 waveArcIdx;
    u8 unknown[4];
} Unk02b124InstData;

/** snd_arc_loader_wave.c LoadSingleWave: load wave `index` of the wave
 * archive file unless it is already cached. The wave size spans from its
 * offset to the next offset, or to the archive file size for the last wave.
 * Allocates a heap block with the single-wave dispose callback, reads the
 * wave bytes, flushes them and records the address in the table. Returns
 * false for a null heap, allocation or read failure, or true on success. */
int func_0202c364(Unk02b124WaveArcTable *table, int index, u32 fileId,
    Unk02b124SndHeap *heap)
{
    u32 start, end, size, waveCount;
    void *data;

    start = (u32)func_0200a2e8((const Unk020090c4_Counted *)table, index);
    if (start) {
        return 1;
    }
    waveCount = func_0200a2ac((Unk020090c4_Counted *)table);
    start = table->offsets[table->waveCount + index];
    end = index < waveCount - 1 ? (&table->offsets[table->waveCount + index])[1] :
        ((Unk02b124BinaryFileHeader *)table)->fileSize;
    size = end - start;
    if (!heap) {
        return 0;
    }
    data = func_0202b8ac(heap, size + 32, (Unk02b124DisposeFunc)func_0202c31c,
        (u32)table, index);
    if (!data) {
        return 0;
    }
    if (func_0202b624(fileId, data, size, start) != (int)size) {
        return 0;
    }
    func_02006c78(data, size);
    func_0200a2b4((Unk020090c4_Counted *)table, index, data);
    return 1;
}

/** snd_arc_loader_wave.c LoadSingleWaves: walk the bank's instruments and
 * load every PCM wave that belongs to the given wave-archive slot. Returns
 * false when the bank is null or a wave cannot be loaded. */
int func_0202c42c(void *table, const void *bank, int waveArcIdx, u32 fileId,
    Unk02b124SndHeap *heap)
{
    SdkInstrumentPosition pos;
    SdkInstrumentPosition first;
    Unk02b124InstData instData;

    first = func_0200a0dc((const Unk020090c4_Counted *)bank);
    pos = first;
    if (!bank) {
        return 0;
    }
    while (func_0200a0fc(bank, &instData, &pos)) {
        if (instData.type == 1 && waveArcIdx == instData.waveArcIdx) {
            if (!func_0202c364(table, instData.waveNo, fileId, heap)) {
                return 0;
            }
        }
    }
    return 1;
}

/** snd_arc_player.c NNS_SndArcPlayerSetup: apply each player-info entry's
 * playable sequence count and channel mask, then create one sequence heap per
 * sequence when the entry has a heap size and a heap was supplied. Returns
 * false if any heap creation fails. */
int func_0202c4ec(Unk02b124SndHeap *heap)
{
    int playerNo;

    func_0202b394();
    for (playerNo = 0; playerNo < 32; playerNo++) {
        const Unk02b124PlayerInfo *playerInfo = func_0202b534(playerNo);

        if (playerInfo) {
            int i;

            func_02029ff8(playerNo, playerInfo->seqMax);
            func_0202a018(playerNo, playerInfo->allocChBitFlag);
            if (playerInfo->heapSize && heap) {
                for (i = 0; i < playerInfo->seqMax; i++) {
                    if (!func_0202a030(playerNo, heap, playerInfo->heapSize)) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

/** snd_arc_player.c NNS_SndArcPlayerStartSeqArcEx: look up a sequence-archive
 * entry, use the sequence's own player, bank and priority for negative
 * arguments, then start the sequence through StartSeqArc. */
int func_0202c588(Unk02b124SndHandle *handle, int playerNo, int bankNo, int playerPrio,
    int seqArcNo, int index)
{
    const Unk02b124SeqArcInfo *seqArcInfo = func_0202b408(seqArcNo);
    const Unk02b124SeqArcSeqInfo *seqInfo;
    void *seqArc;

    if (!seqArcInfo) {
        return 0;
    }
    seqArc = (void *)func_0202b6ec(seqArcInfo->fileId);
    if (!seqArc) {
        return 0;
    }
    seqInfo = (const Unk02b124SeqArcSeqInfo *)func_0202c9f0(
        (const Unk02b124Table *)seqArc, index);
    if (!seqInfo) {
        return 0;
    }
    if (playerPrio < 0) {
        playerPrio = seqInfo->param.playerPrio;
    }
    if (bankNo < 0) {
        bankNo = seqInfo->param.bankNo;
    }
    if (playerNo < 0) {
        playerNo = seqInfo->param.playerNo;
    }
    return func_0202c634(handle, playerNo, bankNo, playerPrio, seqInfo, seqArc, seqArcNo, index);
}

/** snd_fader.c NNSi_SndFaderGet interpolates in frames, returning the target
 * immediately for a completed or zero-duration fade. */
s32 func_0202ca70(Unk02b124Fader *fader)
{
    if (fader->counter >= fader->frames) {
        return fader->target;
    }
    return fader->origin + (fader->target - fader->origin) * fader->counter / fader->frames;
}

/** Resolve entry index of the info offset table at tableOfs, returning a
 * borrowed pointer or null. tableOfs is relative to the info block and zero
 * means the table is absent. The reference source implements this body once
 * through its DEFINE_ARC_INFO_GETTER macro; here it is a single inline helper
 * so the six typed getters below stay one-liners.
 *
 * The second read of arc->info is deliberate: the reference source's
 * ARC_INFO_VOLATILE macro reloads it after the offset is fetched, and the
 * original instructions keep that reload. Both macro names belong to the
 * reference source, not to this file. */
static inline const void *ArcInfoEntry(Unk02b124SndArc *arc, u8 *info, u32 tableOfs, int index)
{
    Unk02b124ArcOffsetTable *table =
        tableOfs == 0 ? 0 : (Unk02b124ArcOffsetTable *)(info + tableOfs);
    u32 offset;
    u8 *base;

    if (table == 0) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if ((u32)index >= table->count) {
        return 0;
    }
    offset = table->offsets[index];
    base = *(u8 *volatile *)&arc->info;
    return offset == 0 ? 0 : base + offset;
}

/** Sequence table getter; reads the info block's seqOffset (+0x08).
 * Evidence: snd_arc.c NNS_SndArcGetSeqInfo. */
const Unk02b124SeqInfo *func_0202b3a4(int index)
{
    Unk02b124SndArc *arc = data_0215d070;
    u8 *info = (u8 *)arc->info;

    return (const Unk02b124SeqInfo *)ArcInfoEntry(
        arc, info, ((Unk02b124ArcInfo *)info)->seqOffset, index);
}

/** Sequence-archive table getter; reads seqArcOffset (+0x0c).
 * Evidence: snd_arc.c NNS_SndArcGetSeqArcInfo. */
const Unk02b124SeqArcInfo *func_0202b408(int index)
{
    Unk02b124SndArc *arc = data_0215d070;
    u8 *info = (u8 *)arc->info;

    return (const Unk02b124SeqArcInfo *)ArcInfoEntry(
        arc, info, ((Unk02b124ArcInfo *)info)->seqArcOffset, index);
}

/** Bank table getter; reads bankOffset (+0x10).
 * Evidence: snd_arc.c NNS_SndArcGetBankInfo. */
const Unk02b124BankInfo *func_0202b46c(int index)
{
    Unk02b124SndArc *arc = data_0215d070;
    u8 *info = (u8 *)arc->info;

    return (const Unk02b124BankInfo *)ArcInfoEntry(
        arc, info, ((Unk02b124ArcInfo *)info)->bankOffset, index);
}

/** Wave-archive table getter; reads waveArcOffset (+0x14).
 * Evidence: snd_arc.c NNS_SndArcGetWaveArcInfo. */
const Unk02b124WaveArcInfo *func_0202b4d0(int index)
{
    Unk02b124SndArc *arc = data_0215d070;
    u8 *info = (u8 *)arc->info;

    return (const Unk02b124WaveArcInfo *)ArcInfoEntry(
        arc, info, ((Unk02b124ArcInfo *)info)->waveArcOffset, index);
}

/** Player-info table getter; reads playerInfoOffset (+0x18) and returns the
 * borrowed player entry. The reference source names this instantiation
 * NNS_SndArcGetStrmInfo even though it indexes playerInfoOffset; the separate
 * strmPlayerInfoOffset (+0x20) belongs to a different table. */
const Unk02b124PlayerInfo *func_0202b534(int index)
{
    Unk02b124SndArc *arc = data_0215d070;
    u8 *info = (u8 *)arc->info;

    return (const Unk02b124PlayerInfo *)ArcInfoEntry(
        arc, info, ((Unk02b124ArcInfo *)info)->playerInfoOffset, index);
}

/** Group table getter; reads groupInfoOffset (+0x1c).
 * Evidence: snd_arc.c NNS_SndArcGetGroupInfo. */
const Unk02b124GroupInfo *func_0202b598(int index)
{
    Unk02b124SndArc *arc = data_0215d070;
    u8 *info = (u8 *)arc->info;

    return (const Unk02b124GroupInfo *)ArcInfoEntry(
        arc, info, ((Unk02b124ArcInfo *)info)->groupInfoOffset, index);
}

/** Load a file into the sound heap and return it, or null on failure. */
extern void *func_0202bfd0(u32 fileId, Unk02b124SndHeap *heap, int setAddress);

/** snd_heap.c NNS_SndHeapCreate: build a sound heap at the 4-aligned start of
 * caller storage, with a frame heap over the remainder. Null on failure. */
Unk02b124SndHeap *func_0202b768(void *start, u32 size)
{
    u8 *end = (u8 *)start + size;
    Unk02b124SndHeap *heap = (Unk02b124SndHeap *)(((u32)start + 3) & ~3);
    void *frmHeap;

    if ((u8 *)heap > end) {
        return 0;
    }
    if ((u32)(end - (u8 *)heap) < sizeof(Unk02b124SndHeap)) {
        return 0;
    }
    frmHeap = func_02020618(heap + 1, (u32)(end - (u8 *)heap) - sizeof(Unk02b124SndHeap), 0);
    if (frmHeap == 0) {
        return 0;
    }
    if (!func_0202ba68(heap, frmHeap)) {
        func_02020650(frmHeap);
        return 0;
    }
    return heap;
}

/** snd_heap.c NNS_SndHeapAlloc: allocate a 32-byte aligned block in the newest
 * section, recording the disposal callback and its two user words. */
void *func_0202b8ac(Unk02b124SndHeap *heap, u32 size, Unk02b124DisposeFunc callback, u32 data1, u32 data2)
{
    Unk02b124SndHeapSection *section;
    Unk02b124SndHeapBlock *block = func_0202065c(heap->frmHeap,
        ((size + 31) & ~31) + sizeof(Unk02b124SndHeapBlock), 32);

    if (block == 0) {
        return 0;
    }
    section = func_0201fdf0(&heap->sectionList, 0);
    block->size = size;
    block->callback = callback;
    block->data1 = data1;
    block->data2 = data2;
    func_0201fc70(&section->blockList, block);
    return block + 1;
}

/** snd_arc_loader.c NNSi_SndArcLoadSeq: load the sequence's bank first, then
 * either load the sequence file or use its cached address. Returns the loader
 * status unchanged for bank errors, 2 for a missing sequence, 6 for a failed
 * sequence file load and zero on success. */
int func_0202bc14(int seqNo, u32 loadFlag, Unk02b124SndHeap *heap, int setAddress, void **pData)
{
    const Unk02b124SeqInfo *seqInfo = func_0202b3a4(seqNo);
    int result;
    u32 fileId;
    void *data;

    if (!seqInfo) {
        return 2;
    }
    result = func_0202bcf8(seqInfo->param.bankNo, loadFlag, heap, setAddress, 0);
    if (result) {
        return result;
    }
    fileId = seqInfo->fileId;
    if (loadFlag & 1) {
        data = func_0202bf64(fileId, heap, setAddress);
        if (!data) {
            return 6;
        }
    } else {
        data = (void *)func_0202b6ec(fileId);
    }
    if (pData) {
        *pData = data;
    }
    return 0;
}

/** snd_arc_loader.c NNSi_SndArcLoadWaveArc: load the wave archive or return
 * its cached address. A single-load archive goes through the header/table
 * loader. Returns 5 for a missing entry and 9 when loading fails. */
int func_0202be38(int waveArcNo, u32 loadFlag, Unk02b124SndHeap *heap, int setAddress, void **pData)
{
    const Unk02b124WaveArcInfo *waveArcInfo = func_0202b4d0(waveArcNo);
    void *data;

    if (!waveArcInfo) {
        return 5;
    }
    if (loadFlag & 4) {
        if (waveArcInfo->flags & 1) {
            data = func_0202c114(waveArcInfo->fileId, heap, setAddress);
        } else {
            data = func_0202c0a8(waveArcInfo->fileId, heap, setAddress);
        }
        if (!data) {
            return 9;
        }
    } else {
        data = (void *)func_0202b6ec(waveArcInfo->fileId);
    }
    if (pData) {
        *pData = data;
    }
    return 0;
}

/** Load a sequence archive from the current sound archive, or return its
 * cached address when the load flag does not request loading. Evidence:
 * snd_arc_loader.c NNSi_SndArcLoadSeqArc. */
int func_0202bc98(int seqArcNo, u32 loadFlag, Unk02b124SndHeap *heap, int setAddress, void **pData)
{
    const Unk02b124SeqArcInfo *seqArcInfo = func_0202b408(seqArcNo);
    u32 fileId;
    void *data;

    if (!seqArcInfo) {
        return 3;
    }
    fileId = seqArcInfo->fileId;
    if (loadFlag & 8) {
        data = func_0202bfd0(fileId, heap, setAddress);
        if (!data) {
            return 7;
        }
    } else {
        data = (void *)func_0202b6ec(fileId);
    }
    if (pData) {
        *pData = data;
    }
    return 0;
}

/** snd_arc_loader.c NNSi_SndArcLoadFile: read a whole archive file into the
 * sound heap, recording the disposal callback and its two user words. The
 * allocator adds its own header beyond the extra 32 payload bytes. Returns null on failure. */
void *func_0202bec4(u32 fileId, Unk02b124LoadDisposeFunc callback, Unk02b124SndArc *arc,
    u32 data2, Unk02b124SndHeap *heap)
{
    u32 size = func_0202b5fc(fileId);
    void *data;

    if (!size) {
        return 0;
    }
    if (!heap) {
        return 0;
    }
    data = func_0202b8ac(heap, size + 32, (Unk02b124DisposeFunc)callback, (u32)arc, data2);
    if (!data) {
        return 0;
    }
    if (func_0202b624(fileId, data, size, 0) != (int)size) {
        return 0;
    }
    func_02006c78(data, size);
    return data;
}

/** snd_arc_loader.c LoadFile: return the cached file address, otherwise read
 * the file into the heap with func_0202c274 as its disposal callback. With
 * setAddress the current archive is passed to the callback and the new
 * address is cached in the FAT. */
void *func_0202bf64(u32 fileId, Unk02b124SndHeap *heap, int setAddress)
{
    void *data = (void *)func_0202b6ec(fileId);

    if (data == 0) {
        data = func_0202bec4(fileId, func_0202c274, setAddress ? func_0202b394() : 0, fileId, heap);
        if (setAddress && data) {
            func_0202b714(fileId, data);
        }
    }
    return data;
}

/** snd_arc_loader.c LoadFile: return the cached file address, otherwise read
 * the file into the heap with func_0202c274 as its disposal callback. With
 * setAddress the current archive is passed to the callback and the new
 * address is cached in the FAT. */
void *func_0202bfd0(u32 fileId, Unk02b124SndHeap *heap, int setAddress)
{
    void *data = (void *)func_0202b6ec(fileId);

    if (data == 0) {
        data = func_0202bec4(fileId, func_0202c274, setAddress ? func_0202b394() : 0, fileId, heap);
        if (setAddress && data) {
            func_0202b714(fileId, data);
        }
    }
    return data;
}

/** snd_arc_loader.c LoadFile: return the cached file address, otherwise read
 * the file into the heap with func_0202c29c as its disposal callback. With
 * setAddress the current archive is passed to the callback and the new
 * address is cached in the FAT. */
void *func_0202c03c(u32 fileId, Unk02b124SndHeap *heap, int setAddress)
{
    void *data = (void *)func_0202b6ec(fileId);

    if (data == 0) {
        data = func_0202bec4(fileId, func_0202c29c, setAddress ? func_0202b394() : 0, fileId, heap);
        if (setAddress && data) {
            func_0202b714(fileId, data);
        }
    }
    return data;
}

/** snd_arc_loader.c LoadFile: return the cached file address, otherwise read
 * the file into the heap with func_0202c2cc as its disposal callback. With
 * setAddress the current archive is passed to the callback and the new
 * address is cached in the FAT. */
void *func_0202c0a8(u32 fileId, Unk02b124SndHeap *heap, int setAddress)
{
    void *data = (void *)func_0202b6ec(fileId);

    if (data == 0) {
        data = func_0202bec4(fileId, (Unk02b124LoadDisposeFunc)func_0202c2cc, setAddress ? func_0202b394() : 0, fileId, heap);
        if (setAddress && data) {
            func_0202b714(fileId, data);
        }
    }
    return data;
}

/** snd_arc_strm.c: with interrupts disabled, remove and free every queued
 * command in the list that refers to the given player. */
void func_0202c954(Unk02b124FndList *commandList, Unk02b124ArcStrmPlayer *player)
{
    u32 state = func_02007a58();
    Unk02b124ArcStrmCommand *command = func_0201fdd8(commandList, 0);

    while (command) {
        Unk02b124ArcStrmCommand *next = func_0201fdd8(commandList, command);

        if (command->player == player) {
            func_0201fd78(commandList, command);
            func_0202c9c4(command);
        }
        command = next;
    }
    func_02007a6c(state);
}

/** snd_arc_strm.c ForceStopStrm__SndArc: under the archive-stream mutex (and
 * the optional thread-work mutex), stop a started stream, call the stop
 * callback if active, shut the player down and unlock both mutexes. */
void func_0202c834(Unk02b124ArcStrmPlayer *player)
{
    func_02006a8c((Unk020090c4_Object *)&data_0215d728);
    if (data_0215d0b0.threadWork) {
        func_02006a8c((Unk020090c4_Object *)&data_0215d0b0.threadWork->mutex);
    }
    if (player->isStarted) {
        func_0202ab84(player);
    }
    if (player->isActive) {
        player->stopFunc(player);
    }
    func_0202c8cc(player);
    func_02006b10((Unk020090c4_Object *)&data_0215d728);
    if (data_0215d0b0.threadWork) {
        func_02006b10((Unk020090c4_Object *)&data_0215d0b0.threadWork->mutex);
    }
}

/** Release a sound archive stream player: drop a channel ref, call its dispose
 * callback, remove queued commands from the global and optional thread lists,
 * then clear its state. Evidence: snd_arc_strm.c ShutdownPlayer__SndArc; the
 * list/player offsets match SndArcStrmPlayer and SndArcStrmThreadWork. */
void func_0202c8cc(Unk02b124ArcStrmPlayer *player)
{
    if (!player->isActive) {
        return;
    }
    func_0202c930((Unk02b124StrmUser *)player);
    player->disposeFunc(player);
    func_0202c954(&data_0215d740, player);
    if (data_0215d0b0.threadWork) {
        func_0202c954(&data_0215d0b0.threadWork->commandList, player);
    }
    func_0202c808((Unk02b124FlagOwner *)player);
}

/* Keep the reference's fade + initial operand order in the decibel sum. */
static inline int AddDecibels(int fade, int init)
{
    return fade + init;
}

/** snd_arc_strm.c NNSi_SndArcStrmMain: update the four archive stream
 * players once per frame. Invalid players are force-stopped; prepared ready
 * streams start; started streams advance their fader, combine the initial,
 * extra and fade decibel values (extra + (fade + initial)) and submit a
 * changed volume; a completed fade-out force-stops the player. */
void func_0202c6f8(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        Unk02b124ArcStrmPlayer *player = &data_0215d74c[i];

        if (player->isActive) {
            if (!player->isValid) {
                func_0202c834(player);
            } else {
                if (player->isPrepared && player->isReady) {
                    func_0202ab30(player);
                    player->isStarted = 1;
                    player->isPrepared = 0;
                }
                if (player->isStarted) {
                    int volume;

                    func_0202caa4(&player->fader);
                    volume = data_0212a510[player->initVolume];
                    {
                        int fadeVolume = func_0202ca70(&player->fader) >> 8;
                        int extVolume = player->extVolume;

                        volume = data_0212a510[extVolume] +
                            AddDecibels(data_0212a510[fadeVolume], volume);
                    }
                    if (volume != player->volume) {
                        func_0202aba0(player, volume);
                        player->volume = volume;
                    }
                    if (player->isFadeOut && func_0202cabc(&player->fader)) {
                        func_0202c834(player);
                    }
                }
            }
        }
    }
}

/** FS_SeekFile and FS_ReadFile on the archive's open FSFile. */
extern int func_0200bf14(void *file, s32 offset, int origin);
extern s32 func_0200bf04(void *file, void *buffer, s32 length);
/** Sequence player helpers from snd_player.c (lib_02029de4): allocate a
 * player, get its heap, free it, prepare a sequence, set volume, channel
 * priority and the sequence-archive id. */
extern void *func_0202a414(Unk02b124SndHandle *handle, int playerNo, int prio);
extern void *func_0202a57c(int playerNo, void *player);
extern void func_0202a4ac(void *player);
extern void func_0202a4b8(void *player, const void *seqBase, u32 seqOffset, void *bank);
extern void func_0202a170(Unk02b124SndHandle *handle, int volume);
extern void func_0202a1b0(Unk02b124SndHandle *handle, int prio);
extern void func_0202a1d0(Unk02b124SndHandle *handle, int seqArcNo, int index);

/** snd_arc.c NNS_SndArcReadFile: read size bytes of a FAT file starting at
 * offset, in loadBlockSize chunks when one is set. Returns the bytes read,
 * -1 for an invalid file or failed seek, or the FS_ReadFile error. */
int func_0202b624(u32 fileId, void *buffer, int size, u32 offset)
{
    Unk02b124SndArc *arc = data_0215d070;
    Unk02b124Fat *fat = arc->fat;
    s32 total;
    s32 blockSize;
    Unk02b124File *file;

    if (fileId >= fat->fileCount) {
        return -1;
    }
    file = &fat->files[fileId];
    blockSize = arc->loadBlockSize;
    if (blockSize == 0) {
        blockSize = size;
    }
    total = 0;
    while (total < size) {
        s32 len = size - total;
        s32 result;

        if (len > blockSize) {
            len = blockSize;
        }
        if ((u32)len > file->size - offset) {
            len = file->size - offset;
        }
        if (len == 0) {
            break;
        }
        if (!func_0200bf14(arc->file, file->offset + offset, 0)) {
            return -1;
        }
        result = func_0200bf04(arc->file, buffer, len);
        if (result < 0) {
            return result;
        }
        total += result;
        offset += result;
        buffer = (u8 *)buffer + result;
    }
    return total;
}

/** snd_heap.c NNS_SndHeapLoadState: level 0 clears the heap; otherwise
 * dispose every block of the sections above level newest-first, roll the
 * frame heap back, wait for the driver if a callback ran and open a fresh
 * section. Returns whether that section was created. */
int func_0202b960(Unk02b124SndHeap *heap, int level)
{
    Unk02b124SndHeapSection *section;
    int needSync;
    Unk02b124SndHeapBlock *block;

    block = 0;
    needSync = 0;
    if (level == 0) {
        return func_0202b7f0(heap);
    }
    while (level < heap->sectionList.count) {
        section = func_0201fdf0(&heap->sectionList, 0);
        block = func_0201fdf0(&section->blockList, block);
        while (block) {
            if (block->callback) {
                block->callback(block + 1, block->size, block->data1, block->data2);
                needSync = 1;
            }
            block = func_0201fdf0(&section->blockList, block);
        }
        func_0201fd78(&heap->sectionList, section);
    }
    func_02020744(heap->frmHeap, level);
    if (needSync) {
        func_0202bad8();
    }
    func_020206f4(heap->frmHeap, heap->sectionList.count);
    return func_0202ba9c(heap);
}

/** Independent load bits used by NNSi_SndArcLoadBank and StartSeqArc.
 * A clear bit requests reuse of the corresponding cached archive data. */
enum {
    LOAD_BANK = 2,
    LOAD_WAVE_ARC = 4
};

/** snd_arc_loader.c NNSi_SndArcLoadBank: load (flag 2) or fetch the bank,
 * then its wave archives; single-load archives with flag 4 load only the
 * waves the bank uses; every loaded archive is linked to the bank. Returns 4
 * for a missing bank, 8 for a failed bank load, 5 for a missing wave archive,
 * 9 for a failed wave load, a wave archive loader error, or zero. */
int func_0202bcf8(int bankNo, u32 loadFlag, Unk02b124SndHeap *heap, int setAddress,
    void **pData)
{
    const Unk02b124BankInfo *bankInfo = func_0202b46c(bankNo);
    const Unk02b124WaveArcInfo *waveArcInfo;
    void *bank;
    void *waveArc;
    int i;
    int result;

    if (!bankInfo) {
        return 4;
    }
    if (loadFlag & LOAD_BANK) {
        bank = func_0202c03c(bankInfo->fileId, heap, setAddress);
        if (!bank) {
            return 8;
        }
    } else {
        bank = (void *)func_0202b6ec(bankInfo->fileId);
    }
    for (i = 0; i < 4; i++) {
        if (bankInfo->waveArcNo[i] == 0xffff) {
            continue;
        }
        waveArcInfo = func_0202b4d0(bankInfo->waveArcNo[i]);
        if (!waveArcInfo) {
            return 5;
        }
        result = func_0202be38(bankInfo->waveArcNo[i], loadFlag, heap, setAddress, &waveArc);
        if (result) {
            return result;
        }
        /* A successful single-wave load still falls through to the link
         * below, as in the original instructions. */
        if ((waveArcInfo->flags & 1) && (loadFlag & LOAD_WAVE_ARC)) {
            if (!func_0202c42c(waveArc, bank, i, waveArcInfo->fileId, heap)) {
                return 9;
            }
        }
        if (bank && waveArc) {
            /* SND_AssignWaveArc: typed declaration lives in sdk_020090c4.h. */
            func_02009f30(bank, i, waveArc);
        }
    }
    if (pData) {
        *pData = bank;
    }
    return 0;
}

/** snd_arc_loader.c NNSi_SndArcLoadGroup: load every item of a group with
 * its own load flags, caching addresses. Returns 1 for a missing group, the
 * first item loader error, or zero on success. */
int func_0202bb10(int groupNo, Unk02b124SndHeap *heap)
{
    const Unk02b124GroupInfo *groupInfo = func_0202b598(groupNo);
    u32 i;
    int result;

    if (!groupInfo) {
        return 1;
    }
    for (i = 0; i < groupInfo->count; i++) {
        const Unk02b124GroupItem *item = &groupInfo->items[i];

        switch (item->type) {
        case 0:
            result = func_0202bc14(item->index, item->loadFlag, heap, 1, 0);
            if (result) {
                return result;
            }
            break;
        case 3:
            result = func_0202bc98(item->index, item->loadFlag, heap, 1, 0);
            if (result) {
                return result;
            }
            break;
        case 1:
            result = func_0202bcf8(item->index, item->loadFlag, heap, 1, 0);
            if (result) {
                return result;
            }
            break;
        case 2:
            result = func_0202be38(item->index, item->loadFlag, heap, 1, 0);
            if (result) {
                return result;
            }
            break;
        }
    }
    return 0;
}

/** snd_arc_player.c StartSeqArc: allocate a sequence player, load its bank
 * without caching addresses, then start the sequence-archive entry and apply
 * its volume, channel priority and archive/index. Returns false if no player
 * is free or the bank load fails (the player is released again). */
int func_0202c634(Unk02b124SndHandle *handle, int playerNo, int bankNo, int playerPrio,
    const Unk02b124SeqArcSeqInfo *seqInfo, void *seqArc, int seqArcNo, int index)
{
    void *player = func_0202a414(handle, playerNo, playerPrio);
    void *bank;

    if (!player) {
        return 0;
    }
    if (func_0202bcf8(bankNo, LOAD_BANK | LOAD_WAVE_ARC,
            func_0202a57c(playerNo, player), 0, &bank)) {
        func_0202a4ac(player);
        return 0;
    }
    func_0202a4b8(player, (u8 *)seqArc + ((const Unk02b124Table *)seqArc)->baseOffset,
        seqInfo->offset, bank);
    func_0202a170(handle, seqInfo->param.volume);
    func_0202a1b0(handle, seqInfo->param.channelPrio);
    func_0202a1d0(handle, seqArcNo, index);
    return 1;
}

/** MI_CpuCopy8 / MI_CpuFill8 used while splitting the wave-offset table. */
extern void func_02008904(const void *src, void *dst, u32 size);
extern void func_02008848(void *dst, int value, u32 size);

/* The original LoadWaveArcTable reloads data_0215d074 from two adjacent
 * literal-pool words (header buffer, then waveCount). MWCC's C frontend
 * merges those relocations. Two extern "C" declarations in distinct C++
 * namespaces keep both words, as in DEC-545 / func_02049fb4. */
#pragma cplusplus on
namespace Unk02b124WaveHdrA {
extern "C" {
extern Unk02b124WaveArcHeader data_0215d074;
}
}
namespace Unk02b124WaveHdrB {
extern "C" {
extern Unk02b124WaveArcHeader data_0215d074;
}
}

/** snd_arc_loader.c LoadWaveArcTable: return the cached single-load wave
 * archive table, or read the 0x3c-byte header, allocate room for two offset
 * arrays, copy file offsets into the second half and clear the first half
 * for cached wave addresses. Evidence: pokeheartgold snd_arc_loader.c. */
Unk02b124WaveArcTable *func_0202c114(u32 fileId, Unk02b124SndHeap *heap, int setAddress)
{
    u32 tableSize;
    Unk02b124WaveArcTable *table;
    u32 offsetsSize;
    Unk02b124SndArc *arc;

    table = (Unk02b124WaveArcTable *)func_0202b6ec(fileId);
    if (table == 0) {
        if (func_0202b624(fileId, Unk02b124WaveHdrA::data_0215d074.header,
                sizeof(Unk02b124WaveArcHeader), 0) != sizeof(Unk02b124WaveArcHeader)) {
            return 0;
        }
        offsetsSize = Unk02b124WaveHdrB::data_0215d074.waveCount * sizeof(u32);
        tableSize = offsetsSize * 2;
        if (heap == 0) {
            return 0;
        }
        arc = setAddress ? func_0202b394() : 0;
        table = (Unk02b124WaveArcTable *)func_0202b8ac(heap,
            tableSize + sizeof(Unk02b124WaveArcHeader) + 32,
            (Unk02b124DisposeFunc)func_0202c2fc, (u32)arc, fileId);
        if (table == 0) {
            return 0;
        }
        {
            s32 readSize = func_0202b624(fileId, table,
                sizeof(Unk02b124WaveArcHeader) + offsetsSize, 0);

            if (readSize != (s32)sizeof(Unk02b124WaveArcHeader) + (s32)offsetsSize) {
                return 0;
            }
        }
        func_02008904(&table->offsets[0], &table->offsets[table->waveCount], offsetsSize);
        func_02008848(&table->offsets[0], 0, offsetsSize);
        func_02006c78(table, tableSize + sizeof(Unk02b124WaveArcHeader));
        if (setAddress) {
            func_0202b714(fileId, table);
        }
    }
    return table;
}
#pragma cplusplus off

