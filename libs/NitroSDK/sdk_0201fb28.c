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
