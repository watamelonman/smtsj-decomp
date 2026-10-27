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
/* Existing recursive heap search borrows the list and address. */
extern HeapHead *func_0201fe04(FndList *list, const void *address);
extern void (*const ARM9_CTOR_START[])(void);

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
