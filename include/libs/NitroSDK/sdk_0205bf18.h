#ifndef SDK_0205BF18_H
#define SDK_0205BF18_H
#include "types.h"

/** Borrowed completion flag; bit 26 is cleared on enqueue and set on completion. */
typedef struct {
    u32 unk_00;
    u32 flags;
} Unk05bf18_Status;
/** Transfer provider receives source, destination and byte count. */
typedef void (*Unk05bf18_Copy)(const void *, void *, u32);
/** Caller-owned 28-byte request; storage and callback context must outlive processing. */
typedef struct {
    u8 *destination;
    const u8 *source;
    u32 size;
    u32 progress;
    void (*callback)(void *);
    void *context;
    Unk05bf18_Status *status;
} Unk05bf18_Request;
/** Borrowed eight-byte stack record; only the first word is used by pop. */
typedef struct {
    u32 unk_00;
    u32 unk_04;
} Unk05bf18_Record;
/** Caller-owned stack and 128-slot transfer ring; one ring slot remains empty. */
typedef struct {
    Unk05bf18_Record records[1024];
    u32 count;
    u32 last;
    u32 unk_2008[2];
    Unk05bf18_Copy copy;
    u32 unk_2014[2];
    Unk05bf18_Request requests[128];
    u16 head;
    u16 tail;
} Unk05bf18_Work;
/** Enqueues a borrowed request under the existing provider lock; a full ring terminates. */
void func_0205bf18(Unk05bf18_Work *work, const Unk05bf18_Request *request);
/** Pops a nonempty stack and saves its first word as last; empty stacks are unchanged. */
void func_0205bfd0(Unk05bf18_Work *work);
/** Returns a borrowed record only when index is below the current count. */
Unk05bf18_Record *func_0205bff4(Unk05bf18_Work *work, u32 index);
/** Clamps bytes to the scanline budget and rounds down to a four-byte boundary. */
s32 func_0205c00c(s32 bytes);
/** Processes one budgeted chunk; returns one when the request has completed. */
int func_0205c064(Unk05bf18_Request *request, Unk05bf18_Copy copy);
/** Drains completed requests during VBlank while preserving the interrupt state. */
void func_0205c0ec(Unk05bf18_Work *work);
#endif
