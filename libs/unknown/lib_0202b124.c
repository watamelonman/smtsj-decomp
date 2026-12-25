/* NitroSystem sound archive and sound heap helpers. The implementations follow
 * the public reconstruction in ctrl-cheeb-del/pokeheartgold
 * lib/NitroSystem/src/{snd_arc,snd_heap,snd_arc_loader,snd_fader}.c. The delinked object keeps the
 * original linker names because config/arm9/symbols.txt is human-owned, so the
 * descriptive names live in the comments. */
#include "libs/unknown/lib_0202b124.h"
#include "libs/NitroSDK/sdk_020090c4.h"

/** NNS_SndHeapClear: free every allocation in a sound heap. */
extern void func_0202b7f0(Unk02b124SndHeap *heap);
/** NNS_FndDestroyFrmHeap: release a foundation frame heap. */
extern void func_02020650(void *frmHeap);
/** NNS_FndInitList: initialize a caller-owned intrusive list. */
extern void func_0201fc2c(Unk02b124FndList *list, u16 offset);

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

/** The provider stores the entry count immediately before the array at +32. */
typedef struct Unk02b124Table {
    u8 header[28];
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

/** snd_fader.c NNSi_SndFaderGet interpolates in frames, returning the target
 * immediately for a completed or zero-duration fade. */
s32 func_0202ca70(Unk02b124Fader *fader)
{
    if (fader->counter >= fader->frames) {
        return fader->target;
    }
    return fader->origin + (fader->target - fader->origin) * fader->counter / fader->frames;
}

/** Report whether the archive info block holds a valid entry for index, and
 * return its borrowed pointer. Each table offset is relative to the info block
 * and zero means the table is absent. Evidence: snd_arc.c
 * DEFINE_ARC_INFO_GETTER and NNSSndArcInfo offsets +0x08..+0x1c. */
const Unk02b124SeqInfo *func_0202b3a4(int index)
{
    Unk02b124SndArc *arc = data_0215d070;
    u8 *info = (u8 *)arc->info;
    u32 tableOfs = ((Unk02b124ArcInfo *)info)->seqOffset;
    Unk02b124ArcOffsetTable *table = tableOfs == 0 ? 0 : (Unk02b124ArcOffsetTable *)(info + tableOfs);

    if (table == 0) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if ((u32)index >= table->count) {
        return 0;
    }
    {
        u32 offset = table->offsets[index];
        u8 *base = *(u8 *volatile *)&arc->info;

        return offset == 0 ? 0 : (const Unk02b124SeqInfo *)(base + offset);
    }
}

/** Sequence-archive table getter; reads the info block's +0x0c table offset.
 * Evidence: snd_arc.c NNS_SndArcGetSeqArcInfo. */
const Unk02b124SeqArcInfo *func_0202b408(int index)
{
    Unk02b124SndArc *arc = data_0215d070;
    u8 *info = (u8 *)arc->info;
    u32 tableOfs = ((Unk02b124ArcInfo *)info)->seqArcOffset;
    Unk02b124ArcOffsetTable *table = tableOfs == 0 ? 0 : (Unk02b124ArcOffsetTable *)(info + tableOfs);

    if (table == 0) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if ((u32)index >= table->count) {
        return 0;
    }
    {
        u32 offset = table->offsets[index];
        u8 *base = *(u8 *volatile *)&arc->info;

        return offset == 0 ? 0 : (const Unk02b124SeqArcInfo *)(base + offset);
    }
}

/** Bank table getter; reads the info block's +0x10 table offset.
 * Evidence: snd_arc.c NNS_SndArcGetBankInfo. */
const Unk02b124BankInfo *func_0202b46c(int index)
{
    Unk02b124SndArc *arc = data_0215d070;
    u8 *info = (u8 *)arc->info;
    u32 tableOfs = ((Unk02b124ArcInfo *)info)->bankOffset;
    Unk02b124ArcOffsetTable *table = tableOfs == 0 ? 0 : (Unk02b124ArcOffsetTable *)(info + tableOfs);

    if (table == 0) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if ((u32)index >= table->count) {
        return 0;
    }
    {
        u32 offset = table->offsets[index];
        u8 *base = *(u8 *volatile *)&arc->info;

        return offset == 0 ? 0 : (const Unk02b124BankInfo *)(base + offset);
    }
}

/** Wave-archive table getter; reads the info block's +0x14 table offset.
 * Evidence: snd_arc.c NNS_SndArcGetWaveArcInfo. */
const Unk02b124WaveArcInfo *func_0202b4d0(int index)
{
    Unk02b124SndArc *arc = data_0215d070;
    u8 *info = (u8 *)arc->info;
    u32 tableOfs = ((Unk02b124ArcInfo *)info)->waveArcOffset;
    Unk02b124ArcOffsetTable *table = tableOfs == 0 ? 0 : (Unk02b124ArcOffsetTable *)(info + tableOfs);

    if (table == 0) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if ((u32)index >= table->count) {
        return 0;
    }
    {
        u32 offset = table->offsets[index];
        u8 *base = *(u8 *volatile *)&arc->info;

        return offset == 0 ? 0 : (const Unk02b124WaveArcInfo *)(base + offset);
    }
}

/** Stream-player table getter; reads the info block's +0x18 table offset.
 * Evidence: snd_arc.c NNS_SndArcGetStrmInfo. */
const Unk02b124PlayerInfo *func_0202b534(int index)
{
    Unk02b124SndArc *arc = data_0215d070;
    u8 *info = (u8 *)arc->info;
    u32 tableOfs = ((Unk02b124ArcInfo *)info)->playerInfoOffset;
    Unk02b124ArcOffsetTable *table = tableOfs == 0 ? 0 : (Unk02b124ArcOffsetTable *)(info + tableOfs);

    if (table == 0) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if ((u32)index >= table->count) {
        return 0;
    }
    {
        u32 offset = table->offsets[index];
        u8 *base = *(u8 *volatile *)&arc->info;

        return offset == 0 ? 0 : (const Unk02b124PlayerInfo *)(base + offset);
    }
}

/** Group table getter; reads the info block's +0x1c table offset.
 * Evidence: snd_arc.c NNS_SndArcGetGroupInfo. */
const Unk02b124GroupInfo *func_0202b598(int index)
{
    Unk02b124SndArc *arc = data_0215d070;
    u8 *info = (u8 *)arc->info;
    u32 tableOfs = ((Unk02b124ArcInfo *)info)->groupInfoOffset;
    Unk02b124ArcOffsetTable *table = tableOfs == 0 ? 0 : (Unk02b124ArcOffsetTable *)(info + tableOfs);

    if (table == 0) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if ((u32)index >= table->count) {
        return 0;
    }
    {
        u32 offset = table->offsets[index];
        u8 *base = *(u8 *volatile *)&arc->info;

        return offset == 0 ? 0 : (const Unk02b124GroupInfo *)(base + offset);
    }
}

/** Load a sequence archive from the current sound archive, or return its
 * cached address when the load flag does not request loading. Evidence:
 * snd_arc_loader.c NNSi_SndArcLoadSeqArc. */
extern void *func_0202bfd0(u32 fileId, Unk02b124SndHeap *heap, int setAddress);
const void *func_0202b6ec(u32 fileId);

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

/** Release a sound archive stream player: drop a channel ref, call its dispose
 * callback, remove queued commands from the global and optional thread lists,
 * then clear its state. Evidence: snd_arc_strm.c ShutdownPlayer__SndArc; the
 * list/player offsets match SndArcStrmPlayer and SndArcStrmThreadWork. */
extern void func_0202c954(Unk02b124FndList *commandList, Unk02b124ArcStrmPlayer *player);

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
