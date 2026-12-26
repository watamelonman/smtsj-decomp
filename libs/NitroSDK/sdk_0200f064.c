#include "libs/NitroSDK/sdk_0200f064.h"

/* Word shared by the getter/setter pair below; only whole-word access is observed. */
extern u32 data_02154340;
/* CARD pull-out state shared by the query and callback installer. */
extern struct {
    u32 pulledOut;
    int (*callback)(void);
} data_02154c20;

/* Card command/result record reached through the provider state's first word.
 * Only the result (+0), type (+4) and the two size words at +0x18/+0x1c are
 * read by this unit; the remaining fields belong to the CARD provider. */
typedef struct Unk0200f064Command {
    u32 result;
    u32 type;
    u32 id;
    u32 src;
    u32 dest;
    u32 len;
    u32 totalSize;
    u32 sectorSize;
    u32 pad_20[8];
} Unk0200f064Command;

/* Shared card-provider state at data_021543c0, matching the CARDiCommon layout:
 * the lock fields feed func_0200f0a0/func_0200f124, the DMA fields feed
 * func_0200fcd4, and +0x114 holds the busy/status flags. */
typedef struct Unk0200f064State {
    Unk0200f064Command *cmd;
    s32 command;
    s32 lockOwner;
    s32 lockRef;
    void *lockQueue[2];
    s32 lockTarget;
    u32 src;
    u32 dst;
    u32 len;
    u32 dma;
    s32 reqType;
    s32 reqRetry;
    s32 reqMode;
    void (*callback)(void *);
    void *callbackArg;
    void (*task)(struct Unk0200f064State *);
    u32 thread[0xc0 / sizeof(u32)];
    void *currentThread;
    u32 priority;
    void *busyQueue[2];
    volatile u32 flags;
    u8 pad_118[8];
    u8 backupCachePageBuf[256];
} Unk0200f064State;

/* Prefix shared by cardi_rom_base and the aligned rom_stat that follows it.
 * The ROM accessor is installed at +0x20; the base word is zeroed at +0. */
typedef struct Unk0200f064RomBase {
    u32 cardiRomBase;
    u32 pad_04[7];
    Unk0200f064Accessor readFunc;
} Unk0200f064RomBase;

/* Card ROM status record at data_02154a00; only ctrl (+4) is used here. */
typedef struct Unk0200f064RomStat {
    Unk0200f064Accessor readFunc;
    u32 ctrl;
    u8 *cachePage;
    u32 pad_10[5];
    u8 cacheBuf[512];
} Unk0200f064RomStat;

extern Unk0200f064State data_021543c0;
extern Unk0200f064RomBase data_021549e0;
extern Unk0200f064RomStat data_02154a00;
/* ROM header prefix: only the game command parameter word (+0x60), the
 * cached ROM control value, is read by func_02010074. */
typedef struct Unk0200f064RomHeader {
    u8 pad_0000[0x60];
    volatile u32 gameCmdParam;
} Unk0200f064RomHeader;

/* Pointer to the ROM header used to build the ROM control value. */
extern Unk0200f064RomHeader *data_0213cf8c;

/* Same-unit provider calls used by the wrappers below. */
extern void func_02007e94(void);
extern int func_02005cfc(u32 lockId);
extern int func_0200654c(void *thread, u32 priority);
extern void func_020064e0(void *thread);
extern u32 func_02007a58(void);
extern void func_02007a6c(u32 state);
extern void func_02006428(void **queue);
extern void func_02006478(void **queue);
extern void func_02008d60(u32 channel, const void *source, void *destination, u32 size);
extern void func_0200f1b0(void);
extern Unk0200f064Accessor func_020102d0(void);
extern void func_020104b4(void);
extern void func_02010544(void);
extern int func_02005d18(u16 lockId);
extern void func_0200a324(void);
extern void func_0200a430(u32 tag, void (*callback)(u32, u32, s32));
extern s32 func_0200a4a0(u32 tag, u32 data, u32 error);
extern void WaitByLoop(u32 count);

enum {
    CARD_BUSY = 4,
    CARD_TASK = 8,
    CARD_REQUEST = 0x20,
    FIFO_FS = 11,
    FIFO_CARD = 14
};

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
    return data_021543c0.cmd->result;
}

/* Returns the provider status at +4 of the shared status record; callers test
 * its low byte for device type 1 or 2. */
u32 func_0200fa5c(void)
{
    return data_021543c0.cmd->type;
}

/* Returns the capacity word at +0x18 of the shared status record. */
u32 func_0200fa70(void)
{
    return data_021543c0.cmd->totalSize;
}

/* Returns the word at +0x1c of the shared status record. */
u32 func_0200fa84(void)
{
    return data_021543c0.cmd->sectorSize;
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

/* CARDi_UnlockResource: drops one reference and wakes the next owner when the
 * last reference is released. */
void func_0200f124(s32 owner, s32 target)
{
    Unk0200f064State *const p = &data_021543c0;
    s32 bakPsr = func_02007a58();

    if (p->lockOwner != owner || !p->lockRef) {
        func_02007e94();
    } else {
        if (p->lockTarget != target) {
            func_02007e94();
        }
        if (!--p->lockRef) {
            p->lockOwner = -3;
            p->lockTarget = 0;
            func_02006478(p->lockQueue);
        }
    }
    p->cmd->result = 0;
    func_02007a6c(bakPsr);
}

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
    return p->cmd->result == 0;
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

/* CARDi_SetRomOp from NitroSDK's CARD_rom.c: waits for the previous transfer
 * then writes the master-control and eight command bytes. */
void func_0200fc74(u32 cmd1, u32 cmd2)
{
    volatile u8 *const reg = (volatile u8 *)0x040001a1;

    while (*(volatile u32 *)0x040001a4 & 0x80000000) {
    }
    reg[0] = 0xc0;
    reg[7] = (u8)(cmd1 >> 24);
    reg[8] = (u8)(cmd1 >> 16);
    reg[9] = (u8)(cmd1 >> 8);
    reg[10] = (u8)cmd1;
    reg[11] = (u8)(cmd2 >> 24);
    reg[12] = (u8)(cmd2 >> 16);
    reg[13] = (u8)(cmd2 >> 8);
    reg[14] = (u8)cmd2;
}

/* CARDi_SetCardDma: starts the card DMA into the current destination and
 * programs a 512-byte page read. The null test keeps the provider pointer in a
 * register across the DMA setup, matching the original register allocation. */
void func_0200fcd4(void)
{
    Unk0200f064State *const c = &data_021543c0;
    Unk0200f064RomStat *p = &data_02154a00;

    if (!p) {
        return;
    }
    func_02008d60(c->dma, (const void *)0x04100010, (void *)c->dst, 512);
    func_0200fc74(0xb7000000 | (c->src >> 8), c->src << 24);
    *(volatile u32 *)0x040001a4 = p->ctrl;
}

/* CARDi_ReadRomIDCore: issues the ROM ID command and reads the resulting ID. */
u32 func_02010074(void)
{
    u32 romCtrl;

    func_0200fc74(0xb8000000, 0);
    romCtrl = data_0213cf8c->gameCmdParam;
    *(volatile u32 *)0x040001a4 = ((romCtrl & ~0x07000000) | 0xa7000000) & ~0x00001fff;
    while (!(*(volatile u32 *)0x040001a4 & 0x00800000)) {
    }
    return *(volatile u32 *)0x04100010;
}

/* CARD_Init: initialises the provider once, installs the ROM accessor and the
 * pulled-out callback. */
void func_02010260(void)
{
    Unk0200f064State *const p = &data_021543c0;

    if (p->flags) {
        return;
    }

    p->flags = 1;
    p->src = p->dst = p->len = 0;
    p->dma = ~0U;
    p->callback = 0;
    p->callbackArg = 0;
    data_021549e0.cardiRomBase = 0;
    func_0200f1b0();
    data_021549e0.readFunc = func_020102d0();
    func_020104b4();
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

/* CARDi_PulledOutCallback from NitroSDK's CARD_pullOut.c: marks the card as
 * removed, consults the user hook, and terminates when the hook asks for it. */
void func_020104e0(u32 tag, u32 data, s32 error)
{
    u32 command = data & 0x3f;

    (void)tag;
    (void)error;
    if (command == 17) {
        if (!data_02154c20.pulledOut) {
            s32 terminate = 1;

            data_02154c20.pulledOut = 1;
            if (data_02154c20.callback) {
                terminate = data_02154c20.callback();
            }
            if (terminate) {
                func_02010544();
            }
        }
    } else {
        func_02007e94();
    }
}

/* CARD_InitPulledOutCallback installs the tag-14 handler and clears the user hook. */
void func_020104b4(void)
{
    func_0200a324();
    func_0200a430(FIFO_CARD, func_020104e0);
    data_02154c20.callback = 0;
}

/* CARDi_CheckPulledOutCore compares the inserted card ID with the boot card ID
 * and reports removal through the pulled-out callback. */
void func_020105d0(u32 id)
{
    volatile u32 iplCardID = *(volatile u32 *)((*(volatile u16 *)0x027ffc10 == 0)
        ? 0x027ff800 : 0x027ffc00);

    if (id != iplCardID) {
        s32 bakPsr = func_02007a58();
        func_020104e0(14, 17, 0);
        func_02007a6c(bakPsr);
    }
}

/* CARDi_SendtoPxi retries the same word after wait loop iterations on failure. */
void func_02010630(u32 data, u32 wait)
{
    while (func_0200a4a0(FIFO_CARD, data, 0) != 0) {
        WaitByLoop(wait);
    }
}

/* CARDi_LockResource from NitroSDK's CARD_common.c: serialises access to the
 * card provider and records owner/target on first acquisition. The rotated
 * loop is written with labels so the target's branch layout is reproduced. */
void func_0200f0a0(s32 owner, s32 target)
{
    Unk0200f064State *const p = &data_021543c0;
    s32 bakPsr = func_02007a58();

    if (p->lockOwner == owner) {
        if (p->lockTarget != target) {
            func_02007e94();
        }
    } else {
        goto check_owner;
    wait_owner:
        func_02006428(p->lockQueue);
    check_owner:
        if (p->lockOwner != -3) {
            goto wait_owner;
        }
        p->lockOwner = owner;
        p->lockTarget = target;
    }
    ++p->lockRef;
    p->cmd->result = 0;
    func_02007a6c(bakPsr);
}
