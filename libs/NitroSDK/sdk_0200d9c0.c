#include "libs/NitroSDK/sdk_0200d9c0.h"

/* OS interrupt helpers, named after the public NitroSDK os_interrupt.c entry points. */
extern s32 func_02007a58(void);
extern void func_02007a6c(s32 state);

/* Private list helpers from the same NitroSDK spi/src/pm.c unit. */
void func_0200e6a8(PMiSleepCallbackInfo** listp, PMiSleepCallbackInfo* info);
void func_0200e6f4(PMiSleepCallbackInfo** listp, PMiSleepCallbackInfo* info);
void func_0200e74c(PMiSleepCallbackInfo* listp);

/** PM work state that starts at the shared init flag symbol. The two sleep-list heads at
 * +0x14/+0x18 have their own linker symbols (`data_021542e0`/`data_021542e4`) and are
 * therefore not addressed through this struct. Counters and callback/work fields
 * remain SDK-owned; command work and callback arguments are borrowed. */
typedef struct {
    u16 isInit;
    u16 reserved_02;
    u32 lcdCount;
    u32 lcdOffCount;
    u32 sleepEndFlag;
    u8 reserved_10[12];
    volatile s32 lock;
    void (*callback)(u32 result, void* arg);
    void* callbackArg;
    void* work;
} PMiState;

extern PMiState data_021542cc;
extern PMiSleepCallbackInfo* data_021542e0;
extern PMiSleepCallbackInfo* data_021542e4;

/* GX power-control register; bit 0 is the LCD power bit. */
#define REG_GX_POWCNT (*(volatile u16*)0x04000304)
#define REG_GX_POWCNT_LCD_MASK 1

/** PMi_Lock in NitroSDK libraries/spi/src/pm.c (see the unit doc).
 * Take the PM command lock; callers have already disabled interrupts. */
s32 func_0200d9c0(void)
{
    if (data_021542cc.lock) {
        return 0;
    }

    data_021542cc.lock = 1;
    return 1;
}

/** PMi_DummyCallback in NitroSDK libraries/spi/src/pm.c (see the unit doc).
 * Store a PM command result through the caller's optional output pointer. */
void func_0200dacc(u32 result, u32* arg)
{
    if (arg) {
        *arg = result;
    }
}

/** PM_GetLCDPower in NitroSDK libraries/spi/src/pm.c (see the unit doc).
 * Read the LCD power bit from the GX power-control register. */
s32 func_0200e678(void)
{
    return (REG_GX_POWCNT & REG_GX_POWCNT_LCD_MASK) ? 1 : 0;
}

/** PMi_PrependList in NitroSDK libraries/spi/src/pm.c (see the unit doc).
 * Push a node onto the head of a callback list; a null list head is ignored. */
void func_0200e694(PMiSleepCallbackInfo** listp, PMiSleepCallbackInfo* info)
{
    if (listp) {
        info->next = *listp;
        *listp = info;
    }
}

/** PMi_AppendList in NitroSDK libraries/spi/src/pm.c (see the unit doc).
 * Append a node to the end of a callback list; a null list head is ignored. */
void func_0200e6a8(PMiSleepCallbackInfo** listp, PMiSleepCallbackInfo* info)
{
    if (listp) {
        if (*listp == 0) {
            info->next = 0;
            *listp = info;
        } else {
            PMiSleepCallbackInfo* p = *listp;

            while (p->next) {
                p = p->next;
            }

            info->next = p->next;
            p->next = info;
        }
    }
}

/** PMi_DeleteList in NitroSDK libraries/spi/src/pm.c (see the unit doc).
 * Unlink a node from a callback list under interrupt protection; a null list head or an
 * absent node leaves the list unchanged. */
void func_0200e6f4(PMiSleepCallbackInfo** listp, PMiSleepCallbackInfo* info)
{
    PMiSleepCallbackInfo* p;
    PMiSleepCallbackInfo* pre;
    s32 enabled;

    if (!listp) {
        return;
    }

    enabled = func_02007a58();

    pre = p = *listp;

    while (p) {
        if (p == info) {
            if (p == pre) {
                *listp = p->next;
            } else {
                pre->next = p->next;
            }
            break;
        }

        pre = p;
        p = p->next;
    }

    func_02007a6c(enabled);
}

/** PMi_ExecuteList in NitroSDK libraries/spi/src/pm.c (see the unit doc).
 * Call every sleep callback in list order with its stored argument. */
void func_0200e74c(PMiSleepCallbackInfo* listp)
{
    while (listp) {
        listp->callback(listp->arg);
        listp = listp->next;
    }
}

/** PM_PrependPreSleepCallback in NitroSDK libraries/spi/src/pm.c (see the unit doc).
 * Register a callback that runs at the start of PM_GoSleepMode. */
void func_0200e774(PMiSleepCallbackInfo* info)
{
    func_0200e694(&data_021542e4, info);
}

/** PM_AppendPostSleepCallback in NitroSDK libraries/spi/src/pm.c (see the unit doc).
 * Register a callback that runs after the console wakes from sleep. */
void func_0200e78c(PMiSleepCallbackInfo* info)
{
    func_0200e6a8(&data_021542e0, info);
}

/** PM_DeletePreSleepCallback in NitroSDK libraries/spi/src/pm.c (see the unit doc).
 * Remove a previously registered pre-sleep callback. */
void func_0200e7a4(PMiSleepCallbackInfo* info)
{
    func_0200e6f4(&data_021542e4, info);
}

/** PM_DeletePostSleepCallback in NitroSDK libraries/spi/src/pm.c (see the unit doc).
 * Remove a previously registered post-sleep callback. */
void func_0200e7bc(PMiSleepCallbackInfo* info)
{
    func_0200e6f4(&data_021542e0, info);
}

/* PM command providers retain their original linker symbols. */
extern u32 func_0200de48(s32 status, void (*callback)(u32, u32*), u32* arg);
extern u32 func_0200dee0(s32 target, s32 sw, void (*callback)(u32, u32*), u32* arg);
extern u32 func_0200de04(u16 command, u16 data, void* work);
extern u32 func_0200dff0(void);
extern s32 func_0200e440(s32 sw, s32 led, s32 skip, s32 sync);
extern s32 func_0200a4a0(u32 tag, u32 data, s32 error);
extern void func_02007ac8(u32 cycles);
extern void func_0200825c(void);
extern void func_02007ea4(void);
extern void (*data_0213cf88)(void);

/** PMi_CallCallbackAndUnlock: public pm.c and state offsets +0x1c..+0x24
 * identify the lock and callback. Clear ownership before invoking the callback. */
void func_0200dad8(u32 result)
{
    void (*callback)(u32, void*) = data_021542cc.callback;
    void* arg = data_021542cc.callbackArg;
    data_021542cc.lock = 0;
    if (callback) {
        data_021542cc.callback = 0;
        callback(result, arg);
    }
}

/** PMi_SetLED: public pm.c identifies the synchronous LED wrapper; the
 * original loads its wait routine through data_0213cf88. */
u32 func_0200deac(s32 status)
{
    u32 result;
    u32 sent = func_0200de48(status, func_0200dacc, &result);
    if (sent == 0) {
        data_0213cf88();
        return result;
    }
    return sent;
}

/** PM_SetBackLight: public pm.c identifies target/switch and the synchronous
 * result contract. The callback borrows the stack result until the wait ends. */
u32 func_0200df68(s32 target, s32 sw)
{
    u32 result;
    u32 sent = func_0200dee0(target, sw, func_0200dacc, &result);
    if (sent == 0) {
        data_0213cf88();
        return result;
    }
    return sent;
}

/** Power-off termination helper: calls the public-source PM_ForceToPowerOff
 * wrapper until accepted, then disables interrupts, stops DMA and halts.
 * Evidence: calls to dff0/7a58/825c/7ea4; retry interval is 0xa3a47 cycles. */
void func_0200e03c(void)
{
    while (func_0200dff0() != 0) {
        func_02007ac8(0xa3a47);
    }
    func_02007a58();
    func_0200825c();
    for (;;) {
        func_02007ea4();
    }
}

/** PMi_SetAmp: public pm.c and the LCD-power call identify the amplifier
 * switch. This SDK build sends utility command 16 with no result buffer. */
u32 func_0200e078(s32 status)
{
    if (func_0200e678()) {
        return func_0200de04(16, (u16)status, 0);
    }
    return 0;
}

/** PMi_SendPxiData: public pm.c and FIFO tag 8 identify PM traffic; retry
 * until the FIFO accepts the word, retaining no caller storage. */
void func_0200e108(u32 data)
{
    while (func_0200a4a0(8, data, 0) != 0) {
    }
}

/** PM_SetLCDPower: public pm.c identifies switch normalization and the
 * synchronous LCD-power provider arguments (no LED change, normal delay). */
s32 func_0200e658(s32 sw)
{
    if (sw != 1) {
        sw = 0;
    }
    return func_0200e440(sw, 0, 0, 1);
}

/* OS_GetCpsrIrq, OS_GetProcMode and PXIi_HandlerRecvFifoNotEmpty. */
extern u32 func_02007ab0(void);
extern u32 func_02007abc(void);
extern void func_0200a528(void);
extern volatile s32 data_021542e8;
extern u32 func_0200dd80(u32 command, u32 data, void* work,
                       void (*callback)(u32, u32*), u32* arg);
extern void func_0200e7d4(void);

/** PMi_WaitBusy variant: public pm.c identifies FIFO polling; this build
 * polls only in IRQ processor mode (0x12). The lock alias must be reloaded. */
void func_0200d9e0(void)
{
    volatile s32* lock = &data_021542e8;
    if (data_021542cc.lock) {
        do {
            if (func_02007abc() == 0x12) {
                func_0200a528();
            }
        } while (*lock);
    }
}

/** Wait for PM completion while interrupts cannot deliver the FIFO callback.
 * Evidence: original CPSR IRQ-mask test and volatile IME at 04000208. */
void func_0200da20(void)
{
    volatile s32* lock = &data_021542e8;
    if (data_021542cc.lock) {
        do {
            if (func_02007ab0() == 0x80 || *(volatile u16*)0x04000208 == 0) {
                func_0200a528();
            }
        } while (*lock);
    }
}

/** Combined PM wait variant: original code polls when IRQ delivery is
 * disabled or while already in IRQ mode; caller keeps callback storage alive. */
void func_0200da70(void)
{
    volatile s32* lock = &data_021542e8;
    if (data_021542cc.lock) {
        do {
            if (func_02007ab0() == 0x80 || *(volatile u16*)0x04000208 == 0
                || func_02007abc() == 0x12) {
                func_0200a528();
            }
        } while (*lock);
    }
}

/** Synchronous PM command wrapper, identified by the public pm.c callback/
 * wait pattern; the command provider borrows the result until wait returns. */
u32 func_0200de04(u16 command, u16 data, void* work)
{
    u32 result;
    u32 sent = func_0200dd80(command, data, work, func_0200dacc, &result);
    if (sent == 0) {
        data_0213cf88();
        return result;
    }
    return sent;
}

/** PM_ForceToPowerOffAsync: public pm.c identifies utility 14; this build
 * temporarily uses the combined wait hook while running the preparation helper. */
u32 func_0200df9c(void (*callback)(u32, u32*), u32* arg)
{
    void (*wait)(void) = data_0213cf88;
    data_0213cf88 = func_0200da70;
    func_0200e7d4();
    data_0213cf88 = wait;
    return func_0200dd80(14, 0, 0, callback, arg);
}

/** PM_ForceToPowerOff: public pm.c identifies the synchronous power-off
 * contract; this build temporarily polls disabled IRQ delivery then restores
 * the normal IRQ-mode wait hook. The result remains stack-owned. */
u32 func_0200dff0(void)
{
    u32 result;
    u32 sent = func_0200df9c(func_0200dacc, &result);
    if (sent == 0) {
        data_0213cf88 = func_0200da20;
        data_0213cf88();
        data_0213cf88 = func_0200d9e0;
        return result;
    }
    return sent;
}

extern void func_0200a324(void);
extern s32 func_0200a47c(u32 tag, s32 processor);
extern void func_0200a430(u32 tag, void (*callback)(u32, u32, s32));
extern void WaitByLoop(u32 cycles);
extern u32 data_027ffc3c;
extern void func_0200dc34(const u32* words, u32 count);

/** PM_Init in public pm.c; FIFO readiness and the shared VBlank counter
 * identify this build's initialization. Repeated calls preserve SDK state. */
void func_0200db08(void)
{
    if (data_021542cc.isInit) return;
    data_021542cc.isInit = 1;
    data_021542cc.lock = 0;
    data_021542cc.callback = 0;
    func_0200a324();
    while (!func_0200a47c(8, 1)) WaitByLoop(100);
    func_0200a430(8, func_0200dba0);
    data_021542cc.lcdCount = data_021542cc.lcdOffCount = data_027ffc3c;
}

/** PMi_CommonCallback in public pm.c; commands 0x60..0x63 in the
 * original identify utility completion, register data and sleep completion. */
void func_0200dba0(u32 tag, u32 data, s32 error)
{
    u16 command = (u16)((data & 0x7f00) >> 8);
    u16 result = (u16)(data & 0xff);
    if (error) {
        switch (command) {
        case 0x61:
        case 0x62: result = 1; break;
        default: result = 2; break;
        }
        func_0200dad8(result);
        return;
    }
    switch (command) {
    case 0x61:
        if (data_021542cc.work) *(u16*)data_021542cc.work = result;
        result = 0;
        break;
    case 0x60:
        result = 0;
        break;
    case 0x62:
        break;
    case 0x63:
        data_021542cc.sleepEndFlag = 1;
        break;
    }
    func_0200dad8(result);
}

/** PMi_SendSleepStart in public pm.c; original packets identify sync and
 * sleep commands. Caller retains trigger/key data; LCD power-off must finish. */
u32 func_0200dcf4(u32 trigger, u32 keys)
{
    u32 words[2];
    words[0] = 0x03006000;
    func_0200dc34(words, 1);
    while (func_0200e440(0, 2, 0, 1) != 1) {}
    words[0] = 0x02006200 | (trigger & 0xff);
    words[1] = 0x01010000 | (keys & 0xffff);
    func_0200dc34(words, 2);
    return 0;
}

/** Public pm.c command/callback pattern; original FIFO words combine the
 * low command byte and 16-bit payload. Work stays borrowed until completion. */
u32 func_0200dd80(u32 command, u32 data, void* work,
                 void (*callback)(u32, u32*), u32* arg)
{
    s32 enabled = func_02007a58();
    if (!func_0200d9c0()) {
        func_02007a6c(enabled);
        return 1;
    }
    data_021542cc.callback = (void (*)(u32, void*))callback;
    data_021542cc.callbackArg = arg;
    data_021542cc.work = work;
    func_0200e108(0x02006100 | (command & 0xff));
    func_0200e108(0x01010000 | (data & 0xffff));
    func_02007a6c(enabled);
    return 0;
}

/** PMi_SetLEDAsync in public pm.c; original maps statuses 1/3/2 to
 * utility commands 1/2/3. Invalid status returns 0xffff without submission. */
u32 func_0200de48(s32 status, void (*callback)(u32, u32*), u32* arg)
{
    u32 command;
    switch (status) {
    case 1: command = 1; break;
    case 3: command = 2; break;
    case 2: command = 3; break;
    default: command = 0;
    }
    return command ? func_0200dd80(command, 0, 0, callback, arg) : 0xffff;
}

/** PM_SetBackLightAsync in public pm.c; target 0/1/2 selects top/bottom/
 * both LCDs. Switch must be 0 or 1; callback storage remains caller-owned. */
u32 func_0200dee0(s32 target, s32 sw, void (*callback)(u32, u32*), u32* arg)
{
    u32 command = 0;
    if (target == 0) {
        if (sw == 1) command = 6;
        if (sw == 0) command = 7;
    } else if (target == 1) {
        if (sw == 1) command = 4;
        if (sw == 0) command = 5;
    } else if (target == 2) {
        if (sw == 1) command = 8;
        if (sw == 0) command = 9;
    }
    return command ? func_0200dd80(command, 0, 0, callback, arg) : 0xffff;
}

/** PM_GetBackLight in public pm.c; utility 15 reads register 1 and bits
 * 3/2 report top/bottom state. Optional outputs change only after success. */
u32 func_0200e0a8(s32* top, s32* bottom)
{
    u16 reg;
    u32 result = func_0200de04(15, 1, &reg);
    if (result == 0) {
        if (top) *top = (reg & 8) ? 1 : 0;
        if (bottom) *bottom = (reg & 4) ? 1 : 0;
    }
    return result;
}

/** Power-off preparation, identified by original calls to LCD/backlight
 * providers: wait, extinguish both backlights, then ensure LCD power is on. */
void func_0200e7d4(void)
{
    func_02007ac8(0x360000);
    if (func_0200e678() != 1) {
        while (func_0200df68(2, 0) != 0) func_02007ac8(0xa3a47);
        while (!func_0200e658(1)) func_02007ac8(10);
    }
}

/** Multiword PM transaction: original callback/result loop retries failed
 * commands with interrupts restored; words stay borrowed until completion. */
void func_0200dc34(const u32* words, u32 count)
{
    s32 i;
    s32 enabled;
    volatile u32 result;
    for (;;) {
        enabled = func_02007a58();
        if (!func_0200d9c0()) {
            func_02007a6c(enabled);
            continue;
        }
        result = 0xffff0000;
        data_021542cc.callback = (void (*)(u32, void*))func_0200dacc;
        data_021542cc.callbackArg = (void*)&result;
        for (i = 0; i < (s32)count; i++) func_0200e108(words[i]);
        func_02007a6c(enabled);
        while (result == 0xffff0000) func_02007ac8(0xa3a47);
        if (result == 0) return;
        func_02007ac8(0xa3a47);
    }
}

extern void func_02007ad4(void);

/** PMi_SetLCDPower in public pm.c; original adds command retries and a
 * two-VBlank delay when shutting off soon after the previous power change. */
s32 func_0200e440(s32 sw, s32 led, s32 skip, s32 sync)
{
    switch (sw) {
    case 1:
        if (!skip && *(volatile u32*)0x027ffc3c - data_021542cc.lcdCount <= 7) return 0;
        if (led != 0) {
            if (sync) {
                while (func_0200deac(led) != 0) func_02007ac8(0xa3a47);
            } else {
                while (func_0200de48(led, 0, 0) != 0) func_02007ac8(0xa3a47);
            }
        }
        REG_GX_POWCNT |= 1;
        while (func_0200e078(*(s32*)((u8*)&data_021542cc + 0x10)) != 0) func_02007ac8(0xa3a47);
        break;
    case 0:
        while (func_0200e078(0) != 0) func_02007ac8(0xa3a47);
        if (*(volatile u32*)0x027ffc3c - data_021542cc.lcdOffCount <= 2) {
            func_02007ad4();
            func_02007ad4();
        }
        REG_GX_POWCNT &= ~1;
        data_021542cc.lcdCount = *(volatile u32*)0x027ffc3c;
        if (led != 0) {
            if (sync) {
                while (func_0200deac(led) != 0) func_02007ac8(0xa3a47);
            } else {
                while (func_0200de48(led, 0, 0) != 0) func_02007ac8(0xa3a47);
            }
        }
        break;
    }
    return 1;
}

extern u32 func_020059d8(u32 mask);
extern u32 func_0200597c(u32 mask);
extern s32 func_020074d8(void);
extern s32 func_02011010(void);
#define PM_IME (*(volatile u16*)0x04000208)
#define PM_VBLANK (*(volatile u32*)0x027ffc3c)
#define PM_DISPLAY (*(volatile u32*)0x04000000)
#define PM_SUB_DISPLAY (*(volatile u32*)0x04001000)

/** PM_GoSleepMode in public pm.c; original registers and FIFO calls identify
 * display preservation, wake triggers and callback order. Caller supplies the
 * trigger mask and key logic; SDK retains the shared sleep state. */
void func_0200e134(u32 trigger, u32 logic, u32 keyPattern)
{
    u32 preGX;
    s32 powerOffFlag = 0;
    u32 preGXS;
    u32 prepIrq;
    s32 prepIntrMode;
    u32 prepIntrMask;
    s32 preTop;
    s32 preBottom;
    s32 preLCDPower;
    volatile u32 vcount;

    func_0200e74c(*(PMiSleepCallbackInfo**)((u8*)&data_021542cc + 0x18));
    prepIrq = PM_IME;
    PM_IME = 0;
    prepIntrMode = func_02007a58();
    prepIntrMask = func_020059d8(0x3fffff);
    func_0200597c(0x40000 | (func_020074d8() ? 8 : 0));
    func_02007a6c(prepIntrMode);
    (void)PM_IME;
    PM_IME = 1;
    if (trigger & 8) {
        if (*(volatile u16*)0x027ffc40 == 2) trigger &= ~8;
    }
    if (trigger & 16) {
        if (!func_02011010()) trigger &= ~16;
    }
    preGX = PM_DISPLAY;
    preGXS = PM_SUB_DISPLAY;
    preLCDPower = func_0200e678();
    while (func_0200e0a8(&preTop, &preBottom) != 0) func_02007ac8(0xa3a47);
    while (func_0200df68(2, 0) != 0) func_02007ac8(0xa3a47);
    vcount = PM_VBLANK;
    for (;;) {
        u32 current = PM_VBLANK;
        if (vcount != current) break;
    }
    vcount = PM_VBLANK;
    PM_DISPLAY &= ~0x30000;
    PM_SUB_DISPLAY &= ~0x10000;
    for (;;) {
        u32 current = PM_VBLANK;
        if (vcount != current) break;
    }
    vcount = PM_VBLANK;
    for (;;) {
        u32 current = PM_VBLANK;
        if (vcount != current) break;
    }
    data_021542cc.sleepEndFlag = 0;
    func_0200dcf4((u16)(trigger | (preTop ? 0x40 : 0) | (preBottom ? 0x80 : 0)),
                  (u16)(logic | keyPattern));
    while (!data_021542cc.sleepEndFlag) func_02007ea4();
    if ((trigger & 8) && (*(volatile u32*)0x04000214 & 0x100000)) powerOffFlag = 1;
    if (!powerOffFlag) {
        if (preLCDPower == 1) {
            while (func_0200e440(1, 1, 1, 1) != 1) {}
        } else {
            while (func_0200deac(1) != 0) func_02007ac8(0xa3a47);
        }
        PM_DISPLAY = preGX;
        PM_SUB_DISPLAY = preGXS;
    }
    func_02007ac8(0x360000);
    func_02007a58();
    func_0200597c(prepIntrMask);
    func_02007a6c(prepIntrMode);
    (void)PM_IME;
    PM_IME = prepIrq;
    if (powerOffFlag) func_0200e03c();
    func_0200e74c(*(PMiSleepCallbackInfo**)((u8*)&data_021542cc + 0x14));
}
