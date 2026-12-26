#include "libs/NitroSDK/sdk_0205bf18.h"

extern void func_020059d8(u32 lock);
extern void func_020059a8(u32 lock);
extern void func_02007e94(void);
extern void func_02008904(const void *source, void *destination, u32 bytes);
extern void func_02006c94(const void *source, u32 bytes);
extern u32 func_02007a58(void);
extern void func_02007a6c(u32 state);

/** Original +0x2e1c/+0x2e1e halfwords and 28-byte copies establish the ring contract. */
void func_0205bf18(Unk05bf18_Work *work, const Unk05bf18_Request *request)
{
    u16 tail;
    u32 next;
    Unk05bf18_Request *slot;
    func_020059d8(1);
    tail = work->tail;
    next = tail + 1 == 128 ? 0 : (u16)(tail + 1);
    if (work->head == next) {
        func_02007e94();
        func_020059a8(1);
        return;
    }
    slot = &work->requests[tail];
    func_02008904(request, slot, 28);
    slot->progress = 0;
    if (slot->status)
        slot->status->flags &= ~0x04000000;
    tail = work->tail;
    work->tail = tail + 1 == 128 ? 0 : (u16)(tail + 1);
    func_020059a8(1);
}

/** Original decrements +0x2000 and saves the selected record's first word at +0x2004. */
void func_0205bfd0(Unk05bf18_Work *work)
{
    if (work->count) {
        --work->count;
        work->last = work->records[work->count].unk_00;
    }
}

/** Original unsigned count comparison bounds the returned borrowed eight-byte record. */
Unk05bf18_Record *func_0205bff4(Unk05bf18_Work *work, u32 index)
{
    return work->count > index ? &work->records[index] : 0;
}

/** VCOUNT register 0x04000006 and literals 252, 1800, /3 establish the byte budget. */
s32 func_0205c00c(s32 bytes)
{
    s32 line = *(volatile u16 *)0x04000006;
    s32 limit;
    if (line < 191 || line > 252)
        return 0;
    limit = ((252 - line) * 1800 / 3) * 4;
    if (bytes > limit)
        bytes = limit;
    return bytes & ~3;
}

/** Passes one chunk to the range provider func_02006c94, then to the transfer provider. */
static inline void Unk05bf18_CopyChunk(u8 *destination, const u8 *source, s32 bytes, Unk05bf18_Copy copy)
{
    func_02006c94(source, bytes);
    copy(source, destination, bytes);
}

/** Processes a scanline-budgeted chunk; original offsets establish byte progress. */
int func_0205c064(Unk05bf18_Request *request, Unk05bf18_Copy copy)
{
    s32 bytes;
    s32 remaining;
    if (request->progress >= request->size)
        return 1;
    remaining = request->size - request->progress;
    if ((bytes = func_0205c00c(remaining)) > 0) {
        Unk05bf18_CopyChunk(request->destination + (request->size - remaining),
                            request->source + (request->size - remaining), bytes, copy);
        request->progress += bytes;
    }
    return request->progress >= request->size;
}

/** Original VCOUNT polling and bit-26 updates establish the completion window and notification. */
void func_0205c0ec(Unk05bf18_Work *work)
{
    u32 state = func_02007a58();
    if ((s32)*(volatile u16 *)0x04000006 >= 191 && (s32)*(volatile u16 *)0x04000006 <= 252) {
        while (work->head != work->tail) {
            Unk05bf18_Request *slot = &work->requests[work->head];
            if (!func_0205c064(slot, work->copy))
                break;
            if (slot->status)
                slot->status->flags |= 0x04000000;
            if (slot->callback)
                slot->callback(slot->context);
            work->head = work->head + 1 == 128 ? 0 : (u16)(work->head + 1);
            if ((s32)*(volatile u16 *)0x04000006 >= 252)
                break;
        }
    }
    func_02007a6c(state);
}
