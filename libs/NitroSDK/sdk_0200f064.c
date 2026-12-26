#include "libs/NitroSDK/sdk_0200f064.h"

/* Word shared by the getter/setter pair below; only whole-word access is observed. */
extern u32 data_02154340;
/* CARD pull-out state shared by the query and callback installer. */
extern struct {
    u32 pulledOut;
    int (*callback)(void);
} data_02154c20;

/* Card-provider status words reached through the state's first pointer. The
 * getters below read only +0/+4/+0x18/+0x1c, so the record stays neutral. */
typedef struct Unk0200f064Link {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
} Unk0200f064Link;

/* Shared card-provider state at data_021543c0: the first word points at the
 * status record, and +0x114 holds the busy/status flags (bit 2 tested by
 * func_0200f344 and func_0200f2f8). */
typedef struct Unk0200f064State {
    Unk0200f064Link *link;
    u8 pad_04[0x3c];
    void (*task)(struct Unk0200f064State *);
    u32 thread[0xc0 / sizeof(u32)];
    void *currentThread;
    u32 priority;
    void *busyQueue[2];
    u32 flags;
} Unk0200f064State;

extern Unk0200f064State data_021543c0;

/* Same-unit provider calls used by the wrappers below. */
extern void func_02007e94(void);
extern int func_02005cfc(u32 lockId);

/* Returns the word stored at data_02154340 (paired with the setter func_0200f2e8). */
u32 func_0200f2c0(void)
{
    return data_02154340;
}

/* Stores value into data_02154340 (paired with the getter func_0200f2c0). */
void func_0200f2e8(u32 value)
{
    data_02154340 = value;
}

/* Forwards lockId to func_0200f0a0 with target 2. */
void func_0200f3c8(u32 lockId)
{
    func_0200f0a0(lockId, 2);
}

/* Tail call to func_0200f2f8 (waits until the shared busy flag clears, returns result == 0). */
int func_0200fbd0(void)
{
    return func_0200f2f8();
}

/* Tail call to func_0200f344 (returns whether the shared busy flag is clear). */
int func_0200fbdc(void)
{
    return func_0200f344();
}

/* Second tail call to func_0200f2f8 at a different entry point. */
int func_020102c4(void)
{
    return func_0200f2f8();
}

/* Returns the address of the accessor routine func_0200ff84. */
Unk0200f064Accessor func_020102d0(void)
{
    return func_0200ff84;
}

/* Returns the word stored at data_02154c20. */
u32 func_02010534(void)
{
    return data_02154c20.pulledOut;
}

/* Returns the status word at +0 of the record pointed to by the shared state. */
u32 func_0200f37c(void)
{
    return data_021543c0.link->field_00;
}

/* Returns the provider status at +4 of the shared status record; callers test
 * its low byte for device type 1 or 2. */
u32 func_0200fa5c(void)
{
    return data_021543c0.link->field_04;
}

/* Returns the capacity word at +0x18 of the shared status record. */
u32 func_0200fa70(void)
{
    return data_021543c0.link->field_18;
}

/* Returns the word at +0x1c of the shared status record. */
u32 func_0200fa84(void)
{
    return data_021543c0.link->field_1c;
}

/* Returns 1 while bit 2 of the shared flags at +0x114 is clear (not busy). */
int func_0200f344(void)
{
    return (data_021543c0.flags & 4) == 0;
}

/* Returns 1 when any shared flag bit at +0x114 is set. */
int func_0200f360(void)
{
    return data_021543c0.flags != 0;
}

/* Terminates through func_02007e94 when the shared word is still zero. */
void func_0200f2d0(void)
{
    if (func_0200f2c0() == 0) {
        func_02007e94();
    }
}

/* Takes the shared lock for lockId with target 1, then forwards lockId to
 * func_02005cfc and returns its result. */
int func_0200f390(u32 lockId)
{
    func_0200f0a0(lockId, 1);
    return func_02005cfc(lockId);
}

extern int func_0200654c(void *thread, u32 priority);
extern void func_020064e0(void *thread);
extern u32 func_02007a58(void);
extern void func_02007a6c(u32 state);
extern void func_02006428(void **queue);
extern int func_02005d18(u16 lockId);
extern void func_0200f124(u32 lockId, u32 target);
extern void func_0200a324(void);
extern void func_0200a430(u32 tag, void (*callback)(u32, u32, s32));
extern void func_020104e0(u32 tag, u32 data, s32 error);
extern s32 func_0200a4a0(u32 tag, u32 data, u32 error);
extern void WaitByLoop(u32 count);

enum {
    CARD_BUSY = 4,
    CARD_TASK = 8,
    CARD_REQUEST = 0x20,
    FIFO_FS = 11,
    FIFO_CARD = 14
};

/* Publish the task and its worker before waking it, as in CARDi_SetTask. */
void func_0200f064(void (*task)(Unk0200f064State *))
{
    Unk0200f064State *const p = &data_021543c0;

    func_0200654c(p->thread, p->priority);
    p->currentThread = p->thread;
    p->task = task;
    p->flags |= CARD_TASK;
    func_020064e0(p->thread);
}

/* Keep a single busy test at the loop latch. See DEC-543. */
#pragma push
#pragma optimization_level 2
/* CARDi_WaitAsync sleeps on the busy queue and returns true for result zero. */
int func_0200f2f8(void)
{
    Unk0200f064State *const p = &data_021543c0;
    u32 state = func_02007a58();

    while (p->flags & CARD_BUSY) {
        func_02006428(p->busyQueue);
    }
    func_02007a6c(state);
    return p->link->field_00 == 0;
}

#pragma pop

/* Release the ROM bus before dropping target 1, paired with func_0200f390. */
void func_0200f3ac(u16 lockId)
{
    func_02005d18(lockId);
    func_0200f124(lockId, 1);
}

/* CARD_UnlockBackup waits for outstanding work before releasing target 2. */
void func_0200f3d8(u16 lockId)
{
    if (!func_0200fbdc()) {
        func_0200fbd0();
    }
    func_0200f124(lockId, 2);
}

/* CARDi_OnFifoRecv wakes the requester only for error-marked FS messages. */
void func_020102dc(u32 tag, u32 data, s32 error)
{
    if (tag == FIFO_FS && error) {
        Unk0200f064State *const p = &data_021543c0;
        p->flags &= ~CARD_REQUEST;
        func_020064e0(p->currentThread);
    }
}

/* CARDi_TaskThread restores interrupt state before each task runs on shared work. */
void func_02010310(void *arg)
{
    Unk0200f064State *const p = &data_021543c0;

    for (;;) {
        u32 state = func_02007a58();
        while (!(p->flags & CARD_TASK)) {
            func_02006428(0);
        }
        func_02007a6c(state);
        p->task(p);
    }
}

/* CARD_InitPulledOutCallback installs the tag-14 handler and clears the user hook. */
void func_020104b4(void)
{
    func_0200a324();
    func_0200a430(FIFO_CARD, func_020104e0);
    data_02154c20.callback = 0;
}

/* CARDi_SendtoPxi retries the same word after wait loop iterations on failure. */
void func_02010630(u32 data, u32 wait)
{
    while (func_0200a4a0(FIFO_CARD, data, 0) != 0) {
        WaitByLoop(wait);
    }
}
