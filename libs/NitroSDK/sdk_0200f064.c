#include "libs/NitroSDK/sdk_0200f064.h"

/* Word shared by the getter/setter pair below; only whole-word access is observed. */
extern u32 data_02154340;
/* CARD pull-out state shared by the query and callback installer. */
extern struct {
    u32 pulledOut;
    int (*callback)(void);
} data_02154c20;

/* Card command/result record reached through the provider state's first word.
 * The first 0x18 bytes hold the request header; +0x18 begins the 0x48-byte
 * backup-spec region populated by func_0200fa98/func_0200f400. */
typedef struct Unk0200f064Command {
    u32 result;
    u32 type;
    u32 id;
    u32 src;
    u32 dest;
    u32 len;
    u32 totalSize;          /* spec +0x00: backing-store size in bytes */
    u32 sectorSize;         /* spec +0x04: sector/erase block size */
    u32 eraseChipSize;      /* spec +0x08: chip-erase chunk size */
    u32 pageSize;           /* spec +0x0c */
    u32 addrWidth;          /* spec +0x10 */
    u32 programPage;        /* spec +0x14 */
    u32 writePage;          /* spec +0x18 */
    u32 writePageTotal;     /* spec +0x1c */
    u32 eraseChip;          /* spec +0x20 */
    u32 eraseChipTotal;     /* spec +0x24 */
    u32 eraseSector;        /* spec +0x28 */
    u32 eraseSectorTotal;   /* spec +0x2c */
    u32 writeTiming48;      /* spec +0x30: timing pair for the 32Mbit type */
    u32 writeTiming4c;      /* spec +0x34 */
    u32 erasePage;          /* spec +0x38 */
    u8 initialStatus;       /* spec +0x3c */
    u8 pad_55[3];
    u32 caps;               /* spec +0x40: capability bits */
    u32 pad_5c;             /* spec +0x44 */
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
    u32 cacheStart, cacheEnd;
    u8 backupCachePageBuf[256];
} Unk0200f064State;

/* Prefix shared by cardi_rom_base and the aligned rom_stat that follows it.
 * The ROM accessor is installed at +0x20; the base word is zeroed at +0. */
typedef struct Unk0200f064RomBase {
    u32 cardiRomBase;
    u32 pad_04[7];
    Unk0200f064Accessor readFunc;
} Unk0200f064RomBase;

/* Card ROM status record at data_02154a00; cache data starts at +0x20. */
typedef struct Unk0200f064RomStat {
    Unk0200f064Accessor readFunc;
    u32 ctrl;
    u8 *cachePage;
    u32 pad_10[5];
    u32 cacheBuf[128];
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

/* CARD request/result values used by the backup and ROM paths below. */
enum {
    CARD_REQ_INIT = 0,
    CARD_REQ_IDENTIFY = 2,
    CARD_REQ_READ_BACKUP = 6,
    CARD_REQ_VERIFY_BACKUP = 9,
    CARD_REQ_ERASE_SECTOR_BACKUP = 11,
    CARD_REQ_ERASE_CHIP_BACKUP = 15,
    CARD_REQUEST_MODE_RECV = 0,
    CARD_REQUEST_MODE_SEND = 1,
    CARD_REQUEST_MODE_SEND_VERIFY = 2,
    CARD_REQUEST_MODE_SPECIAL = 3,
    CARD_RESULT_SUCCESS = 0,
    CARD_RESULT_UNSUPPORTED = 3,
    CARD_RESULT_TIMEOUT = 4,
    CARD_RESULT_CANCELED = 7,
    CARD_BACKUP_TYPE_NOT_USE = 0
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

extern Unk0200f064Command data_02154360;
extern struct {
    u32 reserved;
    void *current;
} data_02152284;
extern void func_0200870c(u32 value, void *dst, u32 size);
extern void func_02008848(void *dst, int value, u32 size);
extern void func_02006c94(void *ptr, u32 size);
extern void func_02006c5c(const void *ptr, u32 size);
extern void func_02006c78(void *ptr, u32 size);
extern void func_02006cb8(void);
extern void func_02006cc4(void);
extern void func_02006cd0(void *ptr, u32 size);
extern void func_02006c28(void);
extern u32 func_020071d8(void);
extern void func_020057d8(u32 mask, void (*function)(void));
extern void func_02008904(const void *src, void *dst, u32 size);
extern void func_0200621c(void *thread, void (*entry)(void *), void *arg,
                          void *stackTop, u32 size, u32 priority);
extern void func_020081e0(u32 dma);
extern u32 func_020059a8(u32 mask);
extern u32 func_020059d8(u32 mask);
extern u32 func_02005a08(u32 mask);
extern u32 func_0200e03c(void);
extern void func_02007ac8(u32 cycles);
extern s32 func_0200a47c(u32 tag, u32 processor);
extern void func_0200f400(s32 type);
extern void func_01ff8000(void);
extern int func_0200fdf8(Unk0200f064RomStat *rom);
extern void func_0200f784(Unk0200f064State *state);
/* CARD_backup.c passes the SDK backup marker to OSi_ReferSymbol. */
extern void func_02000b9c(const void *symbol);

static inline void clearCommand(void *dst, u32 size)
{
    func_0200870c(0, dst, size);
}

static inline int isChild(void)
{
    return *(volatile u16 *)0x027ffc40 == 2;
}

/* CARD_common.c initialises the shared command and worker. Multiboot children
 * skip the boot header copy and card enable step. */
void func_0200f1b0(void)
{
    Unk0200f064State *const p = &data_021543c0;

    /* Preserve the shared owner and reference write order. See DEC-546. */
    volatile Unk0200f064State *lock = p;
    lock->lockOwner = -3;
    lock->lockRef = 0;
    p->lockTarget = 0;
    p->cmd = &data_02154360;
    clearCommand(&data_02154360, sizeof(data_02154360));
    func_02006c94(&data_02154360, sizeof(data_02154360));
    p->cacheStart = ~0U;
    p->cacheEnd = ~0U;
    if (!isChild()) {
        func_02008904((void *)0x027ffe00, (void *)0x027ffa80, 0x160);
    }
    p->lockQueue[0] = p->lockQueue[1] = 0;
    p->busyQueue[0] = p->busyQueue[1] = 0;
    p->priority = 4;
    func_0200621c(p->thread, func_02010310, 0, &data_021549e0, 1024, p->priority);
    func_020064e0(p->thread);
    func_0200a430(FIFO_FS, func_020102dc);
    if (!isChild()) {
        func_0200f2e8(1);
    }
}

/* CARD_pullOut.c stops all DMA and requests power-off on a closed lid.
 * Busy power requests retry after one hundredth of a second. */
void func_02010544(void)
{
    int halt = 1;
    func_020081e0(0);
    func_020081e0(1);
    func_020081e0(2);
    func_020081e0(3);
    if ((*(volatile u16 *)0x027fffa8 & 0x8000) >> 15) {
        u32 result;
        while ((result = func_0200e03c()) == 4) {
            func_02007ac8(670279);
        }
        if (!result) {
            halt = 0;
        }
    }
    if (halt) {
        func_02010630(1, 1);
    }
    func_02007e94();
}

/* CARD_rom.c consumes the cached page up to the request boundary.
 * A nonzero return means more bytes remain. */
int func_0200fbe8(Unk0200f064RomStat *rom)
{
    Unk0200f064State *c = &data_021543c0;
    u32 page = c->src & ~511U;
    if (page == (u32)rom->cachePage) {
        u32 offset = c->src - page;
        u32 count = 512 - offset;
        if (count > c->len) {
            count = c->len;
        }
        func_02008904((u8 *)rom->cacheBuf + offset, (void *)c->dst, count);
        c->src += count;
        c->dst += count;
        c->len -= count;
    }
    return c->len != 0;
}

/* Both read paths release waiters before invoking the saved callback. */
static inline void finishRomRead(void)
{
    Unk0200f064State *const c = &data_021543c0;
    u32 irq;
    void *arg;
    void (*callback)(void *);

    func_020105d0(func_02010074());
    c->cmd->result = 0;
    callback = c->callback;
    arg = c->callbackArg;
    irq = func_02007a58();
    c->flags &= ~(CARD_BUSY | CARD_TASK | 0x40);
    func_02006478(c->busyQueue);
    if (c->flags & 0x10) {
        func_020064e0(c->thread);
    }
    func_02007a6c(irq);
    if (callback) {
        callback(arg);
    }
}

/* A direct transfer always consumes one whole ROM page. */
static inline int advancePage(void)
{
    Unk0200f064State *c = &data_021543c0;
    c->src += 512;
    c->dst += 512;
    c->len -= 512;
    return c->len != 0;
}

/* The interrupt path materializes an unsigned pending flag. See DEC-546. */
static inline u32 advanceDmaPage(void)
{
    Unk0200f064State *const c = &data_021543c0;
    c->src += 512;
    c->dst += 512;
    c->len -= 512;
    return c->len != 0;
}

/* CARD_rom.c DMA interrupt handler rearms the next page or clears
 * the card data interrupt before completing the request. */
void func_0200fd28(void)
{
    func_020081e0(data_021543c0.dma);
    if (!advanceDmaPage()) {
        func_020059d8(1 << 19);
        func_02005a08(1 << 19);
        finishRomRead();
    } else {
        func_0200fcd4();
    }
}

/* CARD_rom.c polls the data port, staging partial pages and unaligned
 * destinations in the accessor's 512-byte cache. */
void func_0200ff84(void *request)
{
    Unk0200f064RomStat *rom = request;
    Unk0200f064State *const c = &data_021543c0;
    for (;;) {
        u32 page = c->src & ~511U;
        u32 *dst;
        u32 index;
        u32 ctrl;
        if (page != c->src || (c->dst & 3) || c->len < 512) {
            dst = rom->cacheBuf;
            rom->cachePage = (u8 *)page;
        } else {
            dst = (u32 *)c->dst;
        }
        func_0200fc74(0xb7000000 | (page >> 8), page << 24);
        index = 0;
        *(volatile u32 *)0x040001a4 = rom->ctrl;
        do {
            ctrl = *(volatile u32 *)0x040001a4;
            if (ctrl & 0x00800000) {
                u32 word = *(volatile u32 *)0x04100010;
                if (index * 4 < 512) {
                    dst[index++] = word;
                }
            }
        } while (ctrl & 0x80000000);
        if (dst == (u32 *)c->dst) {
            if (advancePage()) {
                continue;
            }
            break;
        } else if (!func_0200fbe8(rom)) {
            return;
        }
    }
}

/* CARD_rom.c synchronous task consults the cache before calling the
 * installed accessor. The worker always passes the shared state. */
void func_020100d0(Unk0200f064State *state)
{
    Unk0200f064RomStat *rom = &data_02154a00;
    (void)state;
    if (func_0200fbe8(rom)) {
        rom->readFunc(rom);
    }
    finishRomRead();
}

/* Claim the single CARD request slot before publishing its callback. */
static inline void waitTask(Unk0200f064State *c, void (*callback)(void *), void *arg)
{
    u32 irq = func_02007a58();
    while (c->flags & CARD_BUSY) {
        func_02006428(c->busyQueue);
    }
    c->flags |= CARD_BUSY;
    c->callback = callback;
    c->callbackArg = arg;
    func_02007a6c(irq);
}

/* CARD_backup.c queues a byte stream request or runs it on the caller's
 * thread. Async success indicates submission only. */
int func_0200f974(u32 src, u32 dst, u32 len, void (*callback)(void *), void *arg,
                  int async, int type, int retry, int mode)
{
    Unk0200f064State *const c = &data_021543c0;
    func_02000b9c((void *)0x02000bc4);
    waitTask(c, callback, arg);
    c->src = src;
    c->dst = dst;
    c->len = len;
    c->reqType = type;
    c->reqRetry = retry;
    c->reqMode = mode;
    if (async) {
        func_0200f064(func_0200f784);
        return 1;
    }
    data_021543c0.currentThread = data_02152284.current;
    func_0200f784(c);
    return c->cmd->result == 0;
}

#pragma push
#pragma optimization_level 2
/* CARD_rom.c starts a byte range read relative to the ROM base, falling
 * back to the worker or caller when DMA cannot be used. See DEC-543. */
void func_02010168(u32 dma, const void *src, void *dst, u32 len,
                   void (*callback)(void *), void *arg, int async)
{
    Unk0200f064RomStat *rom = &data_02154a00;
    Unk0200f064State *const c = &data_021543c0;
    func_0200f2d0();
    waitTask(c, callback, arg);
    c->dma = dma;
    c->src = (u32)src + data_021549e0.cardiRomBase;
    c->dst = (u32)dst;
    c->len = len;
    if (dma <= 3) {
        func_020081e0(dma);
    }
    if (func_0200fdf8(rom)) {
        if (!async) {
            func_020102c4();
        }
    } else if (async) {
        func_0200f064(func_020100d0);
    } else {
        c->currentThread = data_02152284.current;
        func_020100d0(c);
    }
}
#pragma pop

/* CARDi_IdentifyBackupCore from NitroSDK's CARD_spi.c: clears the backup
 * capability spec and fills timing/capability fields for the requested
 * EEPROM, FLASH or FRAM type. Unknown types report UNSUPPORTED. */
void func_0200f400(s32 type)
{
    Unk0200f064Command *const p = data_021543c0.cmd;

    func_02008848(&p->totalSize, 0, 0x48);
    p->type = type;
    p->caps = 0x203f;
    if (type != CARD_BACKUP_TYPE_NOT_USE) {
        const u32 size = 1U << ((type >> 8) & 0xff);
        const s32 device = (s32)(type & 0xff);
        const s32 vendor = (s32)((type >> 16) & 0xff);

        p->totalSize = size;
        p->initialStatus = 0xff;
        if (device == 1) {
            switch (size) {
                default:
                    goto invalid_type;
                case 0x000200:
                    p->pageSize = 0x10;
                    p->addrWidth = 1;
                    p->programPage = 5;
                    p->initialStatus = 0xf0;
                    break;
                case 0x002000:
                    p->pageSize = 0x20;
                    p->addrWidth = 2;
                    p->programPage = 5;
                    p->initialStatus = 0x00;
                    break;
                case 0x010000:
                    p->pageSize = 0x80;
                    p->addrWidth = 2;
                    p->programPage = 10;
                    p->initialStatus = 0x00;
                    break;
                case 0x020000:
                    p->pageSize = 0x100;
                    p->addrWidth = 3;
                    p->programPage = 5;
                    p->initialStatus = 0x00;
                    break;
            }
            p->sectorSize = p->pageSize;
            /* Separate capability bits reproduce the original OR schedule. */
            p->caps |= 0x40;
            p->caps |= 0x4300;
        } else if (device == 2) {
            switch (size) {
                default:
                    goto invalid_type;
                case 0x040000:
                case 0x080000:
                case 0x100000:
                    p->writePage = 25;
                    p->writePageTotal = 300;
                    p->erasePage = 300;
                    p->eraseSector = 5000;
                    p->caps |= 0x480;
                    break;
                case 0x200000:
                    p->writePage = 23;
                    p->writePageTotal = 300;
                    p->eraseSector = 500;
                    p->eraseSectorTotal = 5000;
                    p->eraseChip = 10000;
                    p->eraseChipTotal = 60000;
                    p->initialStatus = 0x00;
                    p->caps |= 0x80;
                    p->caps |= 0x5400;
                    break;
                case 0x400000:
                    p->eraseSector = 600;
                    p->eraseSectorTotal = 3000;
                    p->writeTiming48 = 70;
                    p->writeTiming4c = 150;
                    p->eraseChip = 23000;
                    p->eraseChipTotal = 800000;
                    p->initialStatus = 0x00;
                    p->eraseChipSize = 0x1000;
                    p->caps |= 0x1000;
                    p->caps |= 0x4000;
                    p->caps |= 0x8000;
                    break;
                case 0x800000:
                    if (vendor == 0) {
                        p->eraseSector = 1000;
                        p->eraseSectorTotal = 3000;
                        p->eraseChip = 68000;
                        p->eraseChipTotal = 160000;
                        p->initialStatus = 0x00;
                        p->caps |= 0x1000;
                        p->caps |= 0x4000;
                    } else if (vendor == 1) {
                        p->eraseSector = 1000;
                        p->eraseSectorTotal = 3000;
                        p->eraseChip = 68000;
                        p->eraseChipTotal = 160000;
                        p->initialStatus = 0x84;
                        p->caps |= 0x1000;
                        p->caps |= 0x4000;
                    }
                    break;
            }
            p->sectorSize = 0x10000;
            p->pageSize = 0x100;
            p->addrWidth = 3;
            p->programPage = 5;
            p->caps |= 0xb40;
        } else if (device == 3) {
            if (size != 0x2000 && size != 0x8000) {
                goto invalid_type;
            }
            p->pageSize = size;
            p->sectorSize = size;
            p->addrWidth = 2;
            p->initialStatus = 0x00;
            p->caps |= 0x40;
            p->caps |= 0x4300;
        } else {
        invalid_type:
            p->type = CARD_BACKUP_TYPE_NOT_USE;
            p->totalSize = 0;
            data_021543c0.cmd->result = CARD_RESULT_UNSUPPORTED;
            return;
        }
    }
}

/* CARDi_EndTask releases the busy/task/cancel flags, wakes waiters and then
 * calls the saved callback on the worker's behalf. */
static inline void cardEndTask(Unk0200f064State *p, int isOwnTask)
{
    void (*const func)(void *) = p->callback;
    void *const arg = p->callbackArg;

    {
        u32 bakPsr = func_02007a58();

        p->flags &= ~(CARD_BUSY | CARD_TASK | 0x40);
        func_02006478(p->busyQueue);
        if (p->flags & 0x10) {
            func_020064e0(p->thread);
        }
        func_02007a6c(bakPsr);
    }
    if (isOwnTask && func) {
        func(arg);
    }
}

/* CARDi_RequestStreamCommandCore from NitroSDK's CARD_backup.c: sends the
 * queued backup stream in cache-sized chunks, verifying or copying received
 * data, then releases waiters and invokes the saved callback. */
void func_0200f784(Unk0200f064State *p)
{
    const s32 reqMode = p->reqMode;
    const s32 retryCount = p->reqRetry;
    u32 size = 0x100;
    /* Keep the cache-page address as a u32 word for command fields and the
     * original register assignment. See DEC-547. */
    u32 cache;
    const s32 reqType = p->reqType;

    func_02000b9c((void *)0x02000bc4);
    if (reqType == CARD_REQ_ERASE_SECTOR_BACKUP) {
        size = func_0200fa84();
    } else if (reqType == CARD_REQ_ERASE_CHIP_BACKUP) {
        size = data_021543c0.cmd->eraseChipSize;
    }
    cache = (u32)p->backupCachePageBuf;
    do {
        const u32 len = (size < p->len) ? size : p->len;
        p->cmd->len = len;
        if (p->flags & 0x40) {
            p->flags &= ~0x40;
            p->cmd->result = CARD_RESULT_CANCELED;
            break;
        }
        switch (reqMode) {
            case CARD_REQUEST_MODE_RECV:
                func_02006c5c((const void *)cache, len);
                p->cmd->src = p->src;
                p->cmd->dest = cache;
                break;
            case CARD_REQUEST_MODE_SEND:
            case CARD_REQUEST_MODE_SEND_VERIFY:
                func_02008904((const void *)p->src, (void *)cache, len);
                func_02006c94((void *)cache, len);
                func_02006cb8();
                p->cmd->src = cache;
                p->cmd->dest = p->dst;
                break;
            case CARD_REQUEST_MODE_SPECIAL:
                p->cmd->src = p->src;
                p->cmd->dest = p->dst;
                break;
        }
        if (!func_02010360(p, reqType, retryCount)) {
            break;
        }
        if (reqMode == CARD_REQUEST_MODE_SEND_VERIFY) {
            if (func_02010360(p, CARD_REQ_VERIFY_BACKUP, 1)) {
                goto next_chunk;
            }
            break;
        } else if (reqMode == CARD_REQUEST_MODE_RECV) {
            func_02008904((const void *)cache, (void *)p->dst, len);
        }
    next_chunk:
        p->src += len;
        p->dst += len;
        p->len -= len;
    } while (p->len != 0);

    cardEndTask(p, 1);
}

/* CARD_IdentifyBackup from NitroSDK's CARD_backup.c: probes the backup
 * device type, asks the ARM7 to identify it, then reads one status byte and
 * returns whether both requests succeeded. */
int func_0200fa98(u32 type)
{
    Unk0200f064State *const p = &data_021543c0;

    func_02000b9c((void *)0x02000bc4);
    if (type == CARD_BACKUP_TYPE_NOT_USE) {
        func_02007e94();
    }
    func_0200f2d0();
    {
        u32 bakPsr = func_02007a58();

        while (p->flags & CARD_BUSY) {
            func_02006428(p->busyQueue);
        }
        p->flags |= CARD_BUSY;
        p->callback = 0;
        p->callbackArg = 0;
        func_02007a6c(bakPsr);
    }
    func_0200f400(type);
    data_021543c0.currentThread = data_02152284.current;
    (void)func_02010360(p, CARD_REQ_IDENTIFY, 1);
    p->cmd->src = 0;
    p->cmd->dest = (u32)p->backupCachePageBuf;
    p->cmd->len = 1;
    (void)func_02010360(p, CARD_REQ_READ_BACKUP, 1);
    cardEndTask(p, 1);
    return p->cmd->result == CARD_RESULT_SUCCESS;
}

/* CARDi_IsInTcm from NitroSDK's CARD_rom.h: checks whether the byte range
 * overlaps either the ITCM window at 0x01ff8000 or the current DTCM block.
 * The ITCM base keeps its symbol relocation and operand order. See DEC-547. */
static inline int isInTcm(u32 buf, u32 len)
{
    const u32 i = (u32)func_01ff8000;
    const u32 d = func_020071d8();

    return ((buf + len > i) && (0x02000000 > buf)) ||
           ((d < buf + len) && (d + 0x4000 > buf));
}

/* CARDi_TryReadCardDma from NitroSDK's CARD_rom.c: decides whether the
 * queued ROM read can use card DMA, always updating the cached control word
 * and flushing caches when DMA is selected. */
int func_0200fdf8(Unk0200f064RomStat *p)
{
    Unk0200f064State *const c = &data_021543c0;
    const u32 dst = c->dst;
    u32 len = c->len;
    const int isAsync = !(dst & 31) &&
                        (c->dma <= 3) &&
                        !isInTcm(dst, len) &&
                        !((c->src | len) & 0x1ff) &&
                        (len > 0);

    p->ctrl = (data_0213cf8c->gameCmdParam & ~0x07000000) | 0xa1000000;
    if (isAsync) {
        u32 bakPsr = func_02007a58();

        if (len < c->cacheStart) {
            func_02006cd0((void *)dst, len);
        } else {
            func_02006cc4();
        }
        if (len < c->cacheEnd) {
            u32 pos = dst;
            u32 mod = dst & 31;

            if (mod) {
                pos -= mod;
                func_02006c78((void *)pos, 32);
                func_02006c78((void *)(pos + len), 32);
                len += 32;
            }
            func_02006c5c((const void *)pos, len);
            func_02006cb8();
        } else {
            func_02006c28();
        }
        func_020057d8(0x80000, func_0200fd28);
        (void)func_02005a08(0x80000);
        (void)func_020059a8(0x80000);
        func_02007a6c(bakPsr);
        func_0200fcd4();
    }
    return isAsync;
}

/* CARDi_SendPxi from CARD_common.h: retry until the FS FIFO accepts the
 * request word with interrupts masked. See DEC-547. */
static inline void cardSendPxi(u32 data)
{
    while (func_0200a4a0(FIFO_FS, data, 1) < 0) {
    }
}

/* CARDi_Request from NitroSDK's CARD_request.c: lazily initialises the ARM7
 * FIFO callback handshake, sends a request tag (and command pointer for
 * INIT), waits for the reply and retries timeouts. */
int func_02010360(Unk0200f064State *p, s32 reqType, s32 retryCount)
{
    if ((p->flags & 2) == 0) {
        p->flags |= 2;
        while (!func_0200a47c(FIFO_FS, 1)) {
            func_02007ac8(100);
        }
        (void)func_02010360(p, CARD_REQ_INIT, 1);
    }
    func_02006c94(p->cmd, 0x60);
    func_02006cb8();
    do {
        u32 bakPsr;

        p->command = reqType;
        p->flags |= CARD_REQUEST;
        cardSendPxi((u32)reqType);
        switch (reqType) {
            case CARD_REQ_INIT:
                cardSendPxi((u32)p->cmd);
                break;
        }
        bakPsr = func_02007a58();
        while (p->flags & CARD_REQUEST) {
            func_02006428(0);
        }
        func_02007a6c(bakPsr);
        func_02006c5c(p->cmd, 0x60);
    } while (p->cmd->result == CARD_RESULT_TIMEOUT && --retryCount > 0);
    return p->cmd->result == CARD_RESULT_SUCCESS;
}
