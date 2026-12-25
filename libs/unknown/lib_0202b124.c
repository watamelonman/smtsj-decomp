/* NitroSystem sound archive and sound heap helpers. The implementations follow
 * the public reconstruction in ctrl-cheeb-del/pokeheartgold
 * lib/NitroSystem/src/{snd_arc,snd_heap}.c. The delinked object keeps the
 * original linker names because config/arm9/symbols.txt is human-owned, so the
 * descriptive names live in the comments. */
#include "libs/unknown/lib_0202b124.h"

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
