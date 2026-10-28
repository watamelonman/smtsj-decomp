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
 * therefore not addressed through this struct; only the lock is touched here. */
typedef struct {
    u16 isInit;
    u8 reserved_02[26];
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
