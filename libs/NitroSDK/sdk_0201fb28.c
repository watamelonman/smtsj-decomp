#include "types.h"

/** Borrowed intrusive list layout, as in pokediamond NNS_FND_list.h; objects own their links. */
typedef struct SDKFndList {
    void *head;
    void *tail;
    u16 count;
    u16 offset;
} SDKFndList;

/** Caller-owned embedded link; offset is supplied by the containing list. */
typedef struct SDKFndLink {
    void *prev;
    void *next;
} SDKFndLink;

/** Borrowed heap prefix; offsets follow NNS_FND_heapcommon and frameheap FreeHead. */
typedef struct SDKFndHeap {
    u32 signature;
    SDKFndLink link;
    SDKFndList children;
    void *start;
    void *end;
    u32 attributes;
    void *head;
    void *tail;
    void *states;
} SDKFndHeap;

extern void func_020117f0(void *block);
extern SDKFndList *func_0201fe6c(const void *block);
extern void func_0201fd78(SDKFndList *list, void *object);

/** Return immediately; target 0201fb28 is a single return instruction with no side effects. */
void func_0201fb28(void)
{
}

/** Release a non-null block through 020117f0, whose implementation forwards to MSL free. */
void func_0201fb2c(void *block)
{
    if (block != 0) {
        func_020117f0(block);
    }
}

/** Initialize caller-owned list storage; pokediamond NNS_FndInitList establishes the link offset in bytes. */
void func_0201fc2c(SDKFndList *list, u16 offset)
{
    list->head = 0;
    list->tail = 0;
    list->count = 0;
    list->offset = offset;
}

/** Borrow the next object, or the head for null; pokediamond NNS_FndGetNextListObject. */
void *func_0201fdd8(SDKFndList *list, void *object)
{
    if (object == 0) {
        return list->head;
    } else {
        return ((SDKFndLink *)((u8 *)object + list->offset))->next;
    }
}

/** Borrow the previous object, or the tail for null; pokediamond NNS_FndGetPrevListObject. */
void *func_0201fdf0(SDKFndList *list, void *object)
{
    if (object == 0) {
        return list->tail;
    } else {
        return ((SDKFndLink *)((u8 *)object + list->offset))->prev;
    }
}

/** Detach a heap from its containing list without freeing storage; pokediamond NNSi_FndFinalizeHeap. */
void func_0201ff10(SDKFndHeap *heap)
{
    func_0201fd78(func_0201fe6c(heap), heap);
}

/** Reset head allocations and discard saved states; pokediamond frameheap.s FreeHead has the same stores. */
void func_020205d8(SDKFndHeap *heap)
{
    heap->head = heap->start;
    heap->states = 0;
}

/** Finalize a caller-owned frame heap; pokediamond NNS_FndDestroyFrmHeap tail-calls the common finalizer. */
void func_02020650(SDKFndHeap *heap)
{
    func_0201ff10(heap);
}

/* Foundation heap helpers adapted from ntrtwl/NitroSystem libraries/fnd/src.
 * Original linker names are retained for the delinked SDK providers. */

typedef SDKFndList FndList;

/** Borrowed common heap prefix; child lists and bounds belong to the provider. */
typedef struct HeapHead {
    u32 signature;
    void *prev;
    void *next;
    FndList children;
    void *start;
    void *end;
} HeapHead;

/** Sixteen-byte expandable-heap header preceding caller allocation storage. */
typedef struct Block {
    u16 signature;
    u16 attribute;
    u32 size;
    struct Block *prev;
    struct Block *next;
} Block;

/** Borrowed half-open byte range used to describe a heap block. */
typedef struct Region {
    void *start;
    void *end;
} Region;

/** Provider-owned endpoints for intrusive expandable-heap blocks. */
typedef struct BlockList {
    Block *head;
    Block *tail;
} BlockList;

/** Expanded-heap header reached through its free list; offsets match NNSiFndExpHeapHead. */
typedef struct ExpHeapHdr {
    BlockList freeBlocks;
    BlockList usedBlocks;
    u16 groupId;
    u16 feature;
} ExpHeapHdr;

/** View of the common heap head's attribute word, which immediately precedes the header. */
typedef struct ExpHeapHdrPrefix {
    u32 attributes;
    ExpHeapHdr hdr;
} ExpHeapHdrPrefix;

/** Saved frame allocators; previous states remain heap-owned. */
typedef struct FrameState {
    u32 tag;
    void *head;
    void *tail;
    struct FrameState *prev;
} FrameState;

/** Borrowed frame-heap prefix with current allocators and saved-state chain. */
typedef struct FrameHeap {
    HeapHead common;
    u32 attributes;
    void *head;
    void *tail;
    FrameState *state;
} FrameHeap;

extern FndList data_02155d4c;
/** Root-list initialization flag from heapcommon.c; its exact address is the original global. */
extern u32 data_02155d48;
/* Existing recursive heap search borrows the list and address. */
extern HeapHead *func_0201fe04(FndList *list, const void *address);
extern void (*const ARM9_CTOR_START[])(void);
/* Existing list providers used by InsertListObject; both borrow the list and object. */
extern void func_0201fc70(SDKFndList *list, void *object);
extern void func_0201fcc4(SDKFndList *list, void *object);

/** Runs the null-terminated constructor table observed at 0x0213ce28. */
void func_0201fb40(void)
{
    void (*const *entry)(void) = ARM9_CTOR_START;
    while (entry && *entry) {
        (*entry)();
        ++entry;
    }
}

/** SetFirstObject in fnd/list.c: caller supplies an unlinked object. */
void func_0201fc44(FndList *list, void *object)
{
    void **link = (void **)((u8 *)object + list->offset);
    link[1] = 0;
    link[0] = 0;
    list->head = object;
    list->tail = object;
    list->count++;
}

/** FindListContainHeap in fnd/heapcommon.c; returns a borrowed child/root list. */
FndList *func_0201fe6c(const void *heap)
{
    FndList *list = &data_02155d4c;
    HeapHead *parent = func_0201fe04(&data_02155d4c, heap);
    if (parent) list = &parent->children;
    return list;
}

/** NNS_FndFindContainHeap in fnd/heapcommon.c; borrows the queried address. */
HeapHead *func_0201ff28(const void *address)
{
    return func_0201fe04(&data_02155d4c, address);
}

/** GetRegionOfMBlock in fnd/expheap.c; includes the alignment prefix. */
void func_0201ff40(Region *region, Block *block)
{
    u16 alignment = (u16)((block->attribute >> 8) & 0x7f);
    region->start = (u8 *)block - alignment;
    region->end = (void *)(block->size + (u32)(block + 1));
}

/** RemoveMBlock in fnd/expheap.c; returns the borrowed predecessor. */
Block *func_0201ff6c(BlockList *list, Block *block)
{
    Block *prev = block->prev;
    Block *next = block->next;
    if (prev) prev->next = next;
    else list->head = next;
    if (next) next->prev = prev;
    else list->tail = prev;
    return prev;
}

/** InitMBlock in fnd/expheap.c; initializes a free block spanning the region. */
Block *func_0201ffc4(Region *region, u16 signature)
{
    Block *block = region->start;
    block->signature = signature;
    block->attribute = 0;
    block->size = (u8 *)region->end - (u8 *)(block + 1);
    block->prev = 0;
    block->next = 0;
    return block;
}

/** FreeTail in fnd/frameheap.c; resets saved and current tail allocators. */
void func_020205ec(FrameHeap *heap)
{
    FrameState *state;
    for (state = heap->state; state; state = state->prev) {
        state->tail = heap->common.end;
    }
    heap->tail = heap->common.end;
}

/** Borrowed SDK state prefix; only the counter at +0x10 is observed here. */
typedef struct SDKFbState {
    u8 pad_0000[16];
    u32 counter;
} SDKFbState;

/** Frame allocator subheader at heap +0x24; storage remains heap-owned. */
typedef struct FrameAllocator {
    void *head;
    void *tail;
    FrameState *state;
} FrameAllocator;

/** Expanded heap header; free/used lists and group fields follow the common 36-byte prefix. */
typedef struct ExpHeap {
    HeapHead common;
    u32 attributes;
    BlockList freeBlocks;
    BlockList usedBlocks;
    u16 groupId;
    u16 feature;
} ExpHeap;

/* DTCM linker base; the SDK IRQ-check word is fixed at base +0x3ff8. */
extern u8 data_027e0000[];
extern SDKFbState data_0213d338;
extern void func_020523b8(void);
extern void func_0208dab8(void);
extern void *func_0201fff0(void *start, void *end, u16 options);
extern void *func_020201e4(ExpHeap *heap, u32 size, s32 alignment);
extern void *func_02020298(ExpHeap *heap, u32 size, s32 alignment);
extern FrameHeap *func_020204dc(void *start, void *end, u16 options);
extern void *func_02020524(FrameAllocator *allocator, u32 size, s32 alignment);
extern void *func_02020580(FrameAllocator *allocator, u32 size, s32 alignment);
extern s32 func_02011804(s32 value);

/** Original 0201fb6c calls both providers, sets shared flag bit zero and increments +0x10. */
void func_0201fb6c(void)
{
    func_020523b8();
    func_0208dab8();
    ((volatile u32 *)&data_027e0000)[0x3ff8/4] |= 1;
    data_0213d338.counter++;
}

/** InsertMBlock in NitroSystem fnd/expheap.c; borrows an unlinked block and optional predecessor. */
Block *func_0201ff94(BlockList *list, Block *block, Block *prev)
{
    Block *next;
    block->prev = prev;
    if (prev) {
        next = prev->next;
        prev->next = block;
    } else {
        next = list->head;
        list->head = block;
    }
    block->next = next;
    if (next) next->prev = block;
    else list->tail = block;
    return block;
}

/** NNS_FndCreateExpHeapEx in fnd/expheap.c; aligns caller storage inward, requiring 76 bytes. */
HeapHead *func_02020438(void *start, u32 size, u16 options)
{
    void *end = (void *)((size + (u32)start) & ~3U);
    start = (void *)(((u32)start + 3) & ~3U);
    if ((u32)start > (u32)end || (u32)end - (u32)start < 76) return 0;
    return func_0201fff0(start, end, options);
}

/** NNS_FndAllocFromExpHeapEx in fnd/expheap.c; signed alignment selects head or tail allocation. */
void *func_02020470(HeapHead *heap, u32 size, s32 alignment)
{
    if (size == 0) size = 1;
    size = (size + 3) & ~3U;
    if (alignment >= 0) return func_020201e4((ExpHeap *)heap, size, alignment);
    else return func_02020298((ExpHeap *)heap, size, -alignment);
}

/** NNS_FndCreateFrmHeapEx in fnd/frameheap.c; aligns caller storage inward, requiring 48 bytes. */
FrameHeap *func_02020618(void *start, u32 size, u16 options)
{
    void *end = (void *)((size + (u32)start) & ~3U);
    start = (void *)(((u32)start + 3) & ~3U);
    if ((u32)start > (u32)end || (u32)end - (u32)start < 48) return 0;
    return func_020204dc(start, end, options);
}

/** NNS_FndAllocFromFrmHeapEx in fnd/frameheap.c; alignment is a signed multiple of four, magnitude 4..32. */
void *func_0202065c(FrameHeap *heap, u32 size, s32 alignment)
{
    FrameAllocator *allocator = (FrameAllocator *)&heap->head;
    if (size == 0) size = 1;
    size = (size + 3) & ~3U;
    if (alignment >= 0) return func_02020524(allocator, size, alignment);
    else return func_02020580(allocator, size, -alignment);
}

/** NNS_FndFreeToFrmHeap in fnd/frameheap.c; mode bits 1/2 invalidate head/tail allocations. */
void func_02020690(SDKFndHeap *heap, s32 mode)
{
    if (mode & 1) func_020205d8(heap);
    if (mode & 2) func_020205ec((FrameHeap *)heap);
}

/** NNS_FndGetAllocatableSizeForFrmHeapEx in fnd/frameheap.c; returns bytes available at alignment 4..32. */
u32 func_020206bc(FrameHeap *heap, s32 alignment)
{
    void *block;
    alignment = func_02011804(alignment);
    block = (void *)(((alignment - 1) + (u32)heap->head) & ~(alignment - 1));
    if ((u32)block > (u32)heap->tail) return 0;
    return (u32)heap->tail - (u32)block;
}

/** Register a borrowed interrupt callback for the mask. */
extern void func_020057d8(u32 mask, void (*handler)(void));
/** Enable the requested IRQ bits. */
extern u32 func_020059a8(u32 mask);
/** Enable CPU IRQs; the original caller leaves one in the unused argument register. */
extern u32 func_02007a44(u32 unused);
/** Set the display enable state through the existing GX provider. */
extern void func_020027f0(s32 enabled);
/** Initialize one input mask with delay and repeat interval. */
extern void func_020538dc(s32 index, u16 mask, s32 delay, s32 interval);
/** Recycle the borrowed region into the expanded heap's free list. */
extern s32 func_02020348(BlockList *freeBlocks, const Region *region);
/* Expanded-heap header addressed through its free list; the attribute word sits at -4. */
extern void *func_02020064(ExpHeapHdr *head, Block *freeBlock, void *memory,
                           u32 size, u16 direction);
/** Initialize the common heap header with exclusive end and caller option bits. */
extern void func_0201fe94(SDKFndHeap *heap, u32 signature, void *start, void *end, u16 options);
/** Fill destination with size bytes of value. */
extern void func_020086a0(u32 value, void *destination, u32 size);

/** Observed calls register callback 0201fb6c for IRQ bit zero, then enable IME. */
void func_0201fba8(void)
{
    func_020057d8(1, func_0201fb6c);
    func_020059a8(1);
    /* Preserve the SDK IME enable operation's read before its write. */
    (void)*(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = 1;
    func_02007a44(1);
    func_020027f0(1);
}

/** The original loop supplies each of twelve mask bits with delay 30, interval 6. */
void func_0201fbe8(void)
{
    s32 i;
    for (i = 0; i < 12; i++) func_020538dc(0, (u16)(1 << i), 30, 6);
}

/** NNS_FndAppendListObject in fnd/src/list.c; objects remain caller-owned. */
void func_0201fc70(FndList *list, void *object)
{
    if (list->head == 0) {
        func_0201fc44(list, object);
    } else {
        SDKFndLink *link = (SDKFndLink *)((u8 *)object + list->offset);
        link->prev = list->tail;
        link->next = 0;
        ((SDKFndLink *)((u8 *)list->tail + list->offset))->next = object;
        list->tail = object;
        list->count++;
    }
}

/** NNS_FndPrependListObject in fnd/src/list.c; links use the list's byte offset. */
void func_0201fcc4(FndList *list, void *object)
{
    if (list->head == 0) {
        func_0201fc44(list, object);
    } else {
        SDKFndLink *link = (SDKFndLink *)((u8 *)object + list->offset);
        link->prev = 0;
        link->next = list->head;
        ((SDKFndLink *)((u8 *)list->head + list->offset))->prev = object;
        list->head = object;
        list->count++;
    }
}

/** NNS_FndFreeToExpHeap in fnd/src/expheap.c; the block header is sixteen bytes. */
void func_020204a0(ExpHeap *heap, void *memory)
{
    Block *block = (Block *)memory - 1;
    Region region;
    func_0201ff40(&region, block);
    func_0201ff6c(&heap->usedBlocks, block);
    func_02020348(&heap->freeBlocks, &region);
}

/** InitFrameHeap in fnd/src/frameheap.c; FRMH signature corroborates the layout. */
FrameHeap *func_020204dc(void *start, void *end, u16 options)
{
    FrameHeap *heap = start;
    func_0201fe94((SDKFndHeap *)heap, 0x46524d48, heap + 1, end, options);
    heap->head = heap->common.start;
    heap->tail = heap->common.end;
    heap->state = 0;
    return heap;
}

/** AllocFromTail in fnd/src/frameheap.c; attribute bit zero requests zero filling. */
void *func_02020580(FrameAllocator *frame, u32 size, s32 alignment)
{
    void *block = (void *)(((u32)frame->tail - size) & ~(alignment - 1));
    if ((u32)block < (u32)frame->head) return 0;
    {
        u32 size = (u32)frame->tail - (u32)block;
        u32 options = (u8)((FrameHeap *)((u8 *)frame - 36))->attributes;
        if (options & 1) func_020086a0(0, block, size);
    }
    frame->tail = block;
    return block;
}

/** NNS_FndRecordStateForFrmHeap in frameheap.c; snapshot allocation precedes linking. */
s32 func_020206f4(FrameHeap *heap, u32 tag)
{
    void *head = heap->head;
    FrameState *state = func_02020524((FrameAllocator *)&heap->head, sizeof(FrameState), 4);
    if (!state) return 0;
    state->tag = tag;
    state->head = head;
    state->tail = heap->tail;
    state->prev = heap->state;
    heap->state = state;
    return 1;
}

/*
 * M2-T583 heap/list providers adapted from ntrtwl/NitroSystem
 * libraries/fnd/src/{list,heapcommon,expheap,frameheap}.c.
 * Release builds omit the debug assertions, fill patterns and dumps.
 */

/** NNS_FndInsertListObject in fnd/list.c: link before the target, or at both ends. */
void func_0201fd14(SDKFndList *list, void *target, void *object)
{
    if (target == 0) {
        func_0201fc70(list, object);
    } else if (target == list->head) {
        func_0201fcc4(list, object);
    } else {
        SDKFndLink *link = (SDKFndLink *)((u8 *)object + list->offset);
        void *prev = ((SDKFndLink *)((u8 *)target + list->offset))->prev;
        SDKFndLink *prevLink = (SDKFndLink *)((u8 *)prev + list->offset);

        link->prev = prev;
        link->next = target;
        prevLink->next = object;
        ((SDKFndLink *)((u8 *)target + list->offset))->prev = object;
        list->count++;
    }
}

/** NNS_FndRemoveListObject in fnd/list.c: unlink and clear the object's embedded links. */
void func_0201fd78(SDKFndList *list, void *object)
{
    SDKFndLink *link = (SDKFndLink *)((u8 *)object + list->offset);

    if (link->prev == 0) {
        list->head = link->next;
    } else {
        ((SDKFndLink *)((u8 *)link->prev + list->offset))->next = link->next;
    }
    if (link->next == 0) {
        list->tail = link->prev;
    } else {
        ((SDKFndLink *)((u8 *)link->next + list->offset))->prev = link->prev;
    }
    link->prev = 0;
    link->next = 0;
    list->count--;
}

/** FindContainHeap in fnd/heapcommon.c: deepest registered heap holding the address. */
HeapHead *func_0201fe04(FndList *list, const void *address)
{
    HeapHead *heap = 0;

    while ((heap = func_0201fdd8(list, heap)) != 0) {
        if ((u32)heap->start <= (u32)address && (u32)address < (u32)heap->end) {
            HeapHead *child = func_0201fe04(&heap->children, address);

            if (child) {
                return child;
            }
            return heap;
        }
    }
    return 0;
}

/** NNSi_FndInitHeapHead in fnd/heapcommon.c: initialize a heap prefix and register it. */
void func_0201fe94(SDKFndHeap *heap, u32 signature, void *start, void *end, u16 options)
{
    heap->signature = signature;
    heap->start = start;
    heap->end = end;
    heap->attributes = 0;
    heap->attributes = (heap->attributes & ~0xffU) | (options & 0xffU);

    func_0201fc2c(&heap->children, 4);
    if (!data_02155d48) {
        func_0201fc2c(&data_02155d4c, 4);
        data_02155d48 = 1;
    }
    func_0201fc70(func_0201fe6c(heap), heap);
}

/** InitExpHeap in fnd/expheap.c: build the free-list over the storage after the header. */
void *func_0201fff0(void *start, void *end, u16 options)
{
    ExpHeap *heap = (ExpHeap *)start;
    Block *block;
    Region region;

    func_0201fe94((SDKFndHeap *)heap, 0x45585048, heap + 1, end, options);

    heap->groupId = 0;
    heap->feature = 0;
    heap->feature = (heap->feature & ~(u16)1) | (u16)(0 & 1);

    region.start = heap->common.start;
    region.end = heap->common.end;
    block = func_0201ffc4(&region, 0x4652);
    heap->freeBlocks.head = block;
    heap->freeBlocks.tail = block;
    heap->usedBlocks.head = 0;
    heap->usedBlocks.tail = 0;
    return heap;
}

/** AllocFromHead in fnd/expheap.c: best-fit aligned block from the free-list head. */
void *func_020201e4(ExpHeap *heap, u32 size, s32 alignment)
{
    u16 feature = heap->feature;
    s32 allocFirst = (u16)(feature & 1) == 0;
    Block *block;
    Block *found = 0;
    u32 foundSize = 0xffffffffU;
    void *foundMemory = 0;

    for (block = heap->freeBlocks.head; block; block = block->next) {
        void *memory = block + 1;
        void *aligned = (void *)(((u32)(alignment - 1) + (u32)memory) & ~(alignment - 1));
        u32 offset = (u32)aligned - (u32)memory;

        if (block->size >= size + offset && foundSize > block->size) {
            found = block;
            foundSize = block->size;
            foundMemory = aligned;
            if (allocFirst || foundSize == size) {
                break;
            }
        }
    }
    if (!found) {
        return 0;
    }
    return func_02020064((ExpHeapHdr *)&heap->freeBlocks, found, foundMemory, size, 0);
}

/** AllocFromTail in fnd/expheap.c: best-fit aligned block from the free-list tail. */
void *func_02020298(ExpHeap *heap, u32 size, s32 alignment)
{
    u16 feature = heap->feature;
    s32 allocFirst = (u16)(feature & 1) == 0;
    Block *block;
    Block *found = 0;
    u32 foundSize = 0xffffffffU;
    void *foundMemory = 0;

    for (block = heap->freeBlocks.tail; block; block = block->prev) {
        void *memory = block + 1;
        void *memoryEnd = (void *)((u32)block->size + (u32)memory);
        void *aligned = (void *)(((u32)memoryEnd - size) & ~(alignment - 1));

        if ((s32)aligned - (s32)memory >= 0 && foundSize > block->size) {
            found = block;
            foundSize = block->size;
            foundMemory = aligned;
            if (allocFirst || foundSize == size) {
                break;
            }
        }
    }
    if (!found) {
        return 0;
    }
    return func_02020064((ExpHeapHdr *)&heap->freeBlocks, found, foundMemory, size, 1);
}

/** AllocFromHead in fnd/frameheap.c: bump the head allocator after filling the range. */
void *func_02020524(FrameAllocator *frame, u32 size, s32 alignment)
{
    void *block = (void *)(((u32)(alignment - 1) + (u32)frame->head) & ~(alignment - 1));
    void *end = (void *)(size + (u32)block);

    if ((u32)end > (u32)frame->tail) {
        return 0;
    }
    {
        u32 length = (u32)end - (u32)frame->head;
        u32 options = (u8)((FrameHeap *)((u8 *)frame - 36))->attributes;

        if (options & 1) {
            func_020086a0(0, frame->head, length);
        }
    }
    frame->head = end;
    return block;
}

/*
 * M2-T584: the free-block splitter and recycler from fnd/expheap.c.
 * Both borrow the heap's block lists and never allocate storage of their own.
 */

/** NNSi_FndSetBitValue from heapcommoni.h; replaces one packed field of a block attribute. */
#define SetBlockAttribute(data, shift, bits, value) \
    do { \
        u32 maskBits = (u32)((1 << (bits)) - 1); \
        u32 newValue = (value) & maskBits; \
        (void)(maskBits <<= (shift)); \
        (data) &= ~maskBits; \
        (data) |= newValue << (shift); \
    } while (0);

/** AllocUsedBlockFromFreeBlock in fnd/expheap.c; splits a free block around an allocation. */
void *func_02020064(ExpHeapHdr *head, Block *freeBlock, void *memory, u32 size, u16 direction)
{
    Region freeRgnT;
    Region freeRgnB;
    Block *prev;

    func_0201ff40(&freeRgnT, freeBlock);
    freeRgnB.end = freeRgnT.end;
    freeRgnB.start = (void *)(size + (u32)memory);
    freeRgnT.end = (u8 *)memory - sizeof(Block);

    prev = func_0201ff6c(&head->freeBlocks, freeBlock);

    if ((u32)freeRgnT.end - (u32)freeRgnT.start < sizeof(Block) + 4) {
        freeRgnT.end = freeRgnT.start;
    } else {
        prev = func_0201ff94(&head->freeBlocks, func_0201ffc4(&freeRgnT, 0x4652), prev);
    }

    if ((u32)freeRgnB.end - (u32)freeRgnB.start < sizeof(Block) + 4) {
        freeRgnB.start = freeRgnB.end;
    } else {
        (void)func_0201ff94(&head->freeBlocks, func_0201ffc4(&freeRgnB, 0x4652), prev);
    }

    {
        u32 fillSize = (u32)freeRgnB.start - (u32)freeRgnT.end;

        if ((u8)((ExpHeapHdrPrefix *)((u8 *)head - 4))->attributes & 1) {
            func_020086a0(0, freeRgnT.end, fillSize);
        }
    }

    {
        Region region;
        Block *used;

        region.start = (u8 *)memory - sizeof(Block);
        region.end = freeRgnB.start;
        used = func_0201ffc4(&region, 0x5544);

        SetBlockAttribute(used->attribute, 15, 1, direction);
        {
            /* The alignment field keeps the SDK macro's load/clear/merge order with the
             * preceding free-region end still live, preserving the original registers. */
            void *freeEnd = freeRgnT.end;

            used->attribute &= ~0x7f00;
            used->attribute |= ((u16)((u8 *)used - (u8 *)freeEnd) & 0x7f) << 8;
        }
        SetBlockAttribute(used->attribute, 0, 8, head->groupId);

        (void)func_0201ff94(&head->usedBlocks, used, head->usedBlocks.tail);
    }

    return memory;
}

/** RecycleRegion in fnd/expheap.c; coalesces a freed region into neighbouring free blocks. */
s32 func_02020348(BlockList *list, const Region *region)
{
    Block *prevFree = 0;
    Region freeRgn = *region;
    Block *block;

    for (block = list->head; block; block = block->next) {
        if ((u8 *)block < (u8 *)region->start) {
            prevFree = block;
            continue;
        }

        if (block == (Block *)region->end) {
            u32 blockSize = block->size;

            freeRgn.end = (void *)(blockSize + (u32)(block + 1));
            (void)func_0201ff6c(list, block);
        }
        break;
    }

    if (prevFree) {
        u32 prevEnd = prevFree->size + (u32)(prevFree + 1);

        if (prevEnd == (u32)region->start) {
            freeRgn.start = prevFree;
            prevFree = func_0201ff6c(list, prevFree);
        }
    }

    if ((u32)freeRgn.end - (u32)freeRgn.start < sizeof(Block)) {
        return 0;
    }

    (void)func_0201ff94(list, func_0201ffc4(&freeRgn, 0x4652), prevFree);
    return 1;
}
