#include "libs/NitroSDK/sdk_02007444.h"

extern u16 data_021525b4;
extern TickPrefix data_021525b8;
extern AlarmSystemPrefix data_021525c8;
extern VAlarmSystemPrefix data_021525d4;
extern ResetPrefix data_021525e8;
extern u32 data_021525ec;
extern u16 data_021525f0[9];
extern GxDmaParamsPrefix data_02152604;

extern void WaitByLoop(u32 count);
extern void func_02005640(s32 clear, u32 irqFlags);
extern unsigned int func_020059d8(unsigned int mask);
extern void func_020057d8(unsigned int mask, void (*function)(void));
extern void func_02005934(unsigned int timer, void (*callback)(void *), void *argument);
extern void func_0200a324(void);
extern s32 func_0200a47c(u32 tag, u32 processor);
extern void func_0200a430(u32 tag, void (*callback)(u32, u32, s32));
extern s32 func_0200a4a0(u32 tag, u32 data, s32 error);
extern void func_02008904(const void *src, void *dst, u32 size);
extern void func_020059a8(u32 mask);
extern u8 data_027e0000[];
extern volatile u64 data_021525c0;
extern void (*func_02005860(u32 mask))(void);
extern void func_01ff8530(u32 dmaNo, const void *src, void *dst, u32 control);
extern void func_01ff84c0(u32 dmaNo, const void *src, void *dst, u32 control);
extern void func_01ff8554(u32 dmaNo, const void *src, void *dst, u32 control);
extern void func_0200866c(const void *src, void *dst, u32 size);
extern void func_01ff8480(u32 dmaNo, const void *src, void *dst, u32 control);
extern void func_020058ec(u32 dmaNo, void (*callback)(void *), void *argument);
extern void func_02005a08(u32 mask);
extern u32 func_02007d00(u32 value);
extern void func_020078fc(void);

/* DMA register block at 0x040000b0: source, destination, control per channel. */
static inline void WaitDma(volatile u32 *control)
{
    while (*control & 0x80000000) {
    }
}

static inline void SetDmaRegisters(u32 dmaNo, u32 src, u32 dst, u32 control)
{
    volatile u32 *regs = (volatile u32 *)(dmaNo * 12 + 0x040000b0);

    *regs = src;
    *(regs + 1) = dst;
    *(regs + 2) = control;
}

/* OS_DisableInterrupts, OS_RestoreInterrupts and the IRQ+FIQ pair
 * (func_02007a58 / func_02007a6c / func_02007a84 / func_02007a98) stay linked
 * from the delink: they are handwritten mrs/msr bodies. See DEC-559.
 * MIi_CpuClear16 (func_02008644) and MIi_CpuCopy16 (func_0200866c) stay on
 * the delink: they are handwritten SP1P3_BUG_FOR_CONDITIONAL_ASM_INSTRUCTIONS
 * asm. */

/** MIi_DMACallback in pokediamond mi_dma_gxcommand.c. Disables OS_IE_GXFIFO
 *  (bit 21), restores GXSTAT FI from fifoCond +0x18 (G3X_SetFifoIntrCond),
 *  reinstalls fifoFunc +0x1c, clears isBusy, then MIi_CallCallback. unused is
 *  the DMA IRQ argument. Defined first so mwccarm colours GXSTAT into r2 as in
 *  the original (later functions in this TU swap r2/r3). */
void func_02008500(void *unused)
{
    void (*callback)(void *);
    void *arg;

    (void)unused;
    (void)func_020059d8(0x200000);
    *(volatile u32 *)0x04000600 =
        (data_02152604.fifoCond << 30) | (*(volatile u32 *)0x04000600 & ~0xc0000000);
    func_020057d8(0x200000, data_02152604.fifoFunc);
    data_02152604.isBusy = 0;
    callback = data_02152604.callback;
    arg = data_02152604.arg;
    if (callback) {
        callback(arg);
    }
}

/** OSi_SetTimerReserved in pokediamond OS_timer.c. Records that timerNum is
 *  claimed by ORing (1 << timerNum) into the reserved-timer halfword. */
void func_02007444(int timerNum)
{
    data_021525b4 |= 1 << timerNum;
}

/** OS_IsTickAvailable returns the flag set by the timer-zero setup at 02007460. */
s32 func_020074d8(void)
{
    return data_021525b8.useTick;
}

/** OSi_CountUpTick in pokediamond OS_tick.c. Increments OSi_TickCounter, and if
 *  OSi_NeedResetTimer is set restarts TM0 with control 0xc1 (E|I|prescaler 64)
 *  then re-enters timer 0 via OSi_EnterTimerCallback (func_02005934). */
void func_020074e8(void)
{
    data_021525b8.tickCounter++;
    if (data_021525b8.needResetTimer) {
        *(volatile u16 *)0x04000102 = 0;
        *(volatile u16 *)0x04000100 = 0;
        *(volatile u16 *)0x04000102 = 0xc1;
        data_021525b8.needResetTimer = 0;
    }
    func_02005934(0, (void (*)(void *))func_020074e8, 0);
}

/** OS_GetTickLo samples the live timer-zero counter at TM0CNT_L. */
u16 func_020075f0(void)
{
    return *(volatile u16 *)0x04000100;
}

/** OS_InitAlarm in pokediamond OS_alarm.c. First call claims timer 1
 *  (OSi_SetTimerReserved), clears the alarm queue at data_021525c8+4/+8, and
 *  masks OS_IE_TIMER1 (bit 4). FINALROM drops the tick-available asserts. */
void func_0200768c(void)
{
    if (data_021525c8.useAlarm) {
        return;
    }
    data_021525c8.useAlarm = 1;
    func_02007444(1);
    data_021525c8.head = 0;
    data_021525c8.tail = 0;
    (void)func_020059d8(16);
}

/** OS_CreateAlarm clears the handler and tag as in pokediamond OS_alarm.c. */
void func_020076cc(AlarmPrefix *alarm)
{
    alarm->handler = 0;
    alarm->tag = 0;
}

/** OS_InitVAlarm in pokediamond OS_valarm.c. First call enables the system,
 *  clears the VAlarm queue at +12/+16, masks OS_IE_V_COUNT (bit 2), then zeros
 *  OSi_VFrameCount (+8) and OSi_PreviousVCount (+4). */
void func_020079fc(void)
{
    if (data_021525d4.useVAlarm) {
        return;
    }
    data_021525d4.useVAlarm = 1;
    data_021525d4.head = 0;
    data_021525d4.tail = 0;
    (void)func_020059d8(4);
    data_021525d4.vFrameCount = 0;
    data_021525d4.previousVCount = 0;
}

/** OS_WaitVBlankIntr in pokediamond OS_system.c. Yields one SVC wait loop,
 *  then OS_WaitIrq(TRUE, OS_IE_V_BLANK). Both constants are 1; a shared local
 *  reproduces the original mov r1, r0. */
void func_02007ad4(void)
{
    u32 vblank = 1;

    WaitByLoop(vblank);
    func_02005640((s32)vblank, vblank);
}

/** OS_InitReset in pokediamond OS_reset.c. First call sets OSi_IsInitReset,
 *  runs PXI_Init (func_0200a324), waits until PXI_IsCallbackReady(PXI_FIFO_TAG_OS=12,
 *  PXI_PROC_ARM7=1), then PXI_SetFifoRecvCallback(12, OSi_CommonCallback). */
void func_02007af0(void)
{
    u32 tag;
    u32 proc;

    if (data_021525e8.isInitReset) {
        return;
    }
    data_021525e8.isInitReset = 1;
    func_0200a324();
    tag = 12;
    proc = 1;
    while (func_0200a47c(tag, proc) == 0) {
    }
    func_0200a430(12, func_02007b44);
}

/** OSi_CommonCallback in pokediamond OS_reset.c. The PXI OS-tag handler
 *  extracts bits 8-14 of data (OS_PXI_COMMAND_MASK / SHIFT). Command 0x10
 *  (OS_PXI_COMMAND_RESET) sets the reset-occurred halfword; FINALROM OS_Panic
 *  is OS_Terminate (func_02007e94). tag and err are unused as in the SDK. */
void func_02007b44(u32 tag, u32 data, s32 err)
{
    u16 command = (u16)((data & 0x00007f00) >> 8);

    (void)tag;
    (void)err;
    if (command == 0x10) {
        data_021525e8.isResetOccurred = 1;
    } else {
        func_02007e94();
    }
}

/** OSi_SendToPxi in pokediamond OS_reset.c. Shifts the command into bits 8+
 *  and retries PXI_SendWordByFifo(PXI_FIFO_TAG_OS=12, word, FALSE) until
 *  PXI_FIFO_SUCCESS (0). */
void func_02007b78(u32 data)
{
    u32 pxi_send_data = data << 8;

    while (func_0200a4a0(12, pxi_send_data, 0) != 0) {
    }
}

/** OS_GetMacAddress in pokediamond OS_ownerInfo.c. The NVRAM user-info base
 *  plus aligned sizeof(NVRAMConfig) folds to 0x027FFCF4; MI_CpuCopy8
 *  (func_02008904) copies the 6-byte MAC into caller storage. */
void func_02007c60(u8 *macAddress)
{
    func_02008904((const void *)0x027FFCF4, macAddress, 6);
}

/** OSi_InitVramExclusive in pokediamond OS_vramExclusive.c. Clears the exclusive
 *  bitmap at data_021525ec and the OS_VRAM_BANK_KINDS=9 lock-id halfwords at
 *  data_021525f0. */
void func_02007d08(void)
{
    s32 i;

    data_021525ec = 0;
    for (i = 0; i < 9; i++) {
        data_021525f0[i] = 0;
    }
}

/** OS_Terminate in pokediamond os_terminate_proc.c: disable IRQ then halt,
 *  forever. Callers (OS_Panic, allocation failures) treat this as non-returning. */
void func_02007e94(void)
{
    while (1) {
        (void)func_02007a58();
        func_02007ea4();
    }
}

/** MI_SetWramBank in pokediamond mi_wram.c. Stores the WRAM bank select at
 *  VRAMCNT_WRAM (0x04000247). The MI_Init caller at 02009230 writes 3
 *  (MI_WRAM_ARM7_ALL). */
void func_02007eb0(u32 cnt)
{
    *(volatile u8 *)0x04000247 = (u8)cnt;
}

/** Four MI_StopDma(0..3) calls. PM_ForceToPowerOff (func_0200e03c) and the
 *  public OS_ResetSystem / CARD_TerminateForPulledOut sequences stop every
 *  DMA channel this way; here it is a standalone function. */
void func_0200825c(void)
{
    func_020081e0(0);
    func_020081e0(1);
    func_020081e0(2);
    func_020081e0(3);
}

/** MIi_CheckDma0SourceAddress in pokediamond mi_dma.c. DMA0 only: computes the
 *  start/end region from dir (0=INC, 0x800000=DEC, else FIX) and FINALROM
 *  OS_Panic is OS_Terminate when either end is IO (0x04000000) or cartridge
 *  (>= 0x08000000). */
void func_02008308(u32 dmaNo, u32 src, u32 size, u32 dir)
{
    u32 addStart;
    u32 addEnd;

    if (dmaNo != 0) {
        return;
    }

    addStart = src & 0xff000000;
    switch (dir) {
    case 0:
        addEnd = src + size;
        break;
    case 0x800000:
        addEnd = src - size;
        break;
    default:
        addEnd = src;
        break;
    }
    addEnd &= 0xff000000;

    if (addStart == 0x04000000 || addStart >= 0x08000000 ||
        addEnd == 0x04000000 || addEnd >= 0x08000000) {
        func_02007e94();
    }
}

/** MIi_DMAFastCallback in pokediamond mi_dma_gxcommand.c. Clears the GX DMA
 *  busy flag at data_02152604, then MIi_CallCallback(callback +0x10, arg
 *  +0x14). unused is the DMA IRQ argument and is ignored. */
void func_02008618(void *unused)
{
    void (*callback)(void *);
    void *arg;

    (void)unused;
    data_02152604.isBusy = 0;
    callback = data_02152604.callback;
    arg = data_02152604.arg;
    if (callback) {
        callback(arg);
    }
}

/** OS_InitTick in OS_tick.c. First call claims timer 0, zeroes the overflow
 *  count, starts TM0 with control 0xc1 and installs func_020074e8 on
 *  OS_IE_TIMER0 (bit 3). */
void func_02007460(void)
{
    if (data_021525b8.useTick) {
        return;
    }
    data_021525b8.useTick = 1;
    func_02007444(0);
    data_021525b8.tickCounter = 0;
    *(volatile u16 *)0x04000102 = 0;
    *(volatile u16 *)0x04000100 = 0;
    *(volatile u16 *)0x04000102 = 0xc1;
    func_020057d8(8, func_020074e8);
    func_020059a8(8);
    data_021525b8.needResetTimer = 0;
}

/** OS_SetAlarm in OS_alarm.c. Terminates on a null or already armed alarm, then
 *  queues a one-shot alarm (period 0) firing tick ticks from now. */
void func_02007808(AlarmPrefix *alarm, u64 tick, void (*handler)(void *), void *argument)
{
    u32 enabled;

    if (!alarm || alarm->handler) {
        func_02007e94();
    }
    enabled = func_02007a58();
    alarm->period = 0;
    alarm->handler = handler;
    alarm->argument = argument;
    func_020076dc(alarm, func_02007550() + tick);
    (void)func_02007a6c(enabled);
}

/** OS_GetOwnerInfo in OS_ownerInfo.c. Unpacks the firmware user settings at
 *  0x027FFC80 into info and terminates both UTF-16 strings. */
void func_02007c7c(OwnerInfo *info)
{
    const NvramOwnerPrefix *nvram = (const NvramOwnerPrefix *)0x027FFC80;

    info->language = nvram->language;
    info->favoriteColor = nvram->favoriteColor;
    info->birthMonth = nvram->birthMonth;
    info->birthDay = nvram->birthDay;
    info->nickNameLength = nvram->nickNameLength;
    info->commentLength = nvram->commentLength;
    func_0200866c(nvram->nickName, info->nickName, 20);
    func_0200866c(nvram->comment, info->comment, 52);
    info->nickName[10] = 0;
    info->comment[26] = 0;
}

/** MI_DmaFill32 in mi_dma.c. Writes data to the channel's fill register
 *  (0x040000e0) with interrupts off, starts the fill and waits for it. */
void func_02007ec0(u32 dmaNo, void *dst, u32 data, u32 size)
{
    volatile u32 *control;
    volatile u32 *fill;
    u32 enabled;

    if (size == 0) {
        return;
    }
    control = &((volatile u32 *)0x040000b0)[dmaNo * 3 + 2];
    WaitDma(control);
    enabled = func_02007a58();
    fill = &((volatile u32 *)0x040000e0)[dmaNo];
    *fill = data;
    func_01ff8554(dmaNo, (const void *)fill, dst, 0x85000000 | (size / 4));
    (void)func_02007a6c(enabled);
    WaitDma(control);
}

/** MI_DmaCopy32 in mi_dma.c. Synchronous 32-bit DMA copy of size bytes. */
void func_02007f40(u32 dmaNo, const void *src, void *dst, u32 size)
{
    volatile u32 *control;

    func_02008308(dmaNo, (u32)src, size, 0);
    if (size == 0) {
        return;
    }
    control = &((volatile u32 *)0x040000b0)[dmaNo * 3 + 2];
    WaitDma(control);
    func_01ff84c0(dmaNo, src, dst, 0x84000000 | (size / 4));
    WaitDma(control);
}

/** MI_DmaCopy16 in mi_dma.c. Synchronous 16-bit DMA copy of size bytes. */
void func_02007fb0(u32 dmaNo, const void *src, void *dst, u32 size)
{
    volatile u32 *control;

    if (size == 0) {
        return;
    }
    func_02008308(dmaNo, (u32)src, size, 0);
    control = &((volatile u32 *)0x040000b0)[dmaNo * 3 + 2];
    WaitDma(control);
    func_01ff84c0(dmaNo, src, dst, 0x80000000 | (size / 2));
    WaitDma(control);
}

/** MI_WaitDma in mi_dma.c. Waits for the channel to go idle; DMA0 is then
 *  re-pointed at a harmless dummy transfer. */
void func_02008178(u32 dmaNo)
{
    u32 enabled = func_02007a58();

    volatile u32 *control = &((volatile u32 *)0x040000b0)[dmaNo * 3 + 2];

    WaitDma(control);
    if (dmaNo == 0) {
        SetDmaRegisters(dmaNo, 0, 0, 0x81400001);
    }
    (void)func_02007a6c(enabled);
}

/** MI_StopDma in mi_dma.c. Clears the timing/repeat bits and then the enable
 *  bit of the channel's high control halfword. */
void func_020081e0(u32 dmaNo)
{
    u32 enabled = func_02007a58();
    volatile u16 *control = &((volatile u16 *)0x040000b0)[dmaNo * 6 + 5];

    *control &= ~0x3a00;
    *control &= ~0x8000;
    (void)*control;
    (void)*control;
    if (dmaNo == 0) {
        SetDmaRegisters(dmaNo, 0, 0, 0x81400001);
    }
    (void)func_02007a6c(enabled);
}

/** OSi_SetTimer in OS_alarm.c. Programs timer 1 to overflow at the alarm's
 *  fire tick, clamping overdue and far-future deadlines. */
void func_02007600(AlarmPrefix *alarm)
{
    u16 count;
    s64 delta;
    u64 tick = func_02007550();

    *(volatile u16 *)0x04000106 = 0;
    delta = (s64)(alarm->fire - tick);
    func_02005934(1, (void (*)(void *))func_020078fc, 0);
    if (delta < 0) {
        count = 0xfffe;
    } else if (delta < 0x10000) {
        count = (u16)~delta;
    } else {
        count = 0;
    }
    *(volatile u16 *)0x04000104 = count;
    *(volatile u16 *)0x04000106 = 0xc1;
    func_020059a8(16);
}

/** OS_CancelAlarm in OS_alarm.c. Unlinks an armed alarm from the queue and
 *  reprograms timer 1 when the head changes. Idle alarms are left alone. */
void func_02007874(AlarmPrefix *alarm)
{
    u32 enabled = func_02007a58();
    AlarmPrefix *next;

    if (!alarm->handler) {
        (void)func_02007a6c(enabled);
        return;
    }
    next = alarm->next;
    if (!next) {
        data_021525c8.tail = alarm->prev;
    } else {
        next->prev = alarm->prev;
    }
    if (alarm->prev) {
        alarm->prev->next = next;
    } else {
        data_021525c8.head = next;
        if (next) {
            func_02007600(next);
        }
    }
    alarm->handler = 0;
    alarm->period = 0;
    (void)func_02007a6c(enabled);
}

/** OS_GetTick in OS_tick.c. Joins the 48-bit overflow count with timer 0,
 *  counting an overflow whose interrupt is still pending. */
u64 func_02007550(void)
{
    volatile u16 low;
    volatile u64 high;
    u32 enabled = func_02007a58();

    low = *(volatile u16 *)0x04000100;
    high = data_021525b8.tickCounter & 0x0000ffffffffffffULL;
    if ((*(volatile u32 *)0x04000214 & 8) && !(low & 0x8000)) {
        high++;
    }
    (void)func_02007a6c(enabled);
    return (high << 16) | low;
}

/** OSi_UnlockVram in OS_vramExclusive.c. Releases every requested bank that
 *  lockId owns, walking the bank bits from the highest down. */
void func_02007d3c(u32 bank, u16 lockId)
{
    u32 work;
    u32 enabled = func_02007a58();

    work = bank & data_021525ec & 0x1ff;
    while (1) {
        s32 index = 31 - func_02007d00(work);

        if (index < 0) {
            break;
        }
        work &= ~(1 << index);
        if (data_021525f0[index] == lockId) {
            data_021525f0[index] = 0;
            data_021525ec &= ~(1 << index);
        }
    }
    (void)func_02007a6c(enabled);
}

/** MI_DmaCopy32Async in mi_dma.c. Starts a 32-bit copy and arranges for
 *  callback to run on completion; an empty copy calls it immediately. */
void func_020080e0(u32 dmaNo, const void *src, void *dst, u32 size, void (*callback)(void *),
                   void *argument)
{
    func_02008308(dmaNo, (u32)src, size, 0);
    if (size == 0) {
        if (callback) {
            callback(argument);
        }
        return;
    }
    func_02008178(dmaNo);
    if (callback) {
        func_020058ec(dmaNo, callback, argument);
        func_01ff8480(dmaNo, src, dst, 0xc4000000 | (size / 4));
    } else {
        func_01ff8480(dmaNo, src, dst, 0x84000000 | (size / 4));
    }
}

/** MI_SendGXCommandAsyncFast in mi_dma_gxcommand.c. Streams a display list to
 *  the geometry FIFO with FIFO-timed DMA once any earlier send has finished. */
void func_02008560(u32 dmaNo, const void *src, u32 length, void (*callback)(void *), void *argument)
{
    if (length == 0) {
        if (callback) {
            callback(argument);
        }
        return;
    }
    while (data_02152604.isBusy) {
    }
    data_02152604.isBusy = 1;
    data_02152604.dmaNo = dmaNo;
    data_02152604.callback = callback;
    data_02152604.arg = argument;
    func_02008284(dmaNo, 0x38000000);
    func_02008308(dmaNo, (u32)src, length, 0);
    func_02008178(dmaNo);
    func_020058ec(dmaNo, func_02008618, 0);
    func_01ff8480(dmaNo, src, (void *)0x04000400, 0xfc400000 | (length / 4));
}

/** MIi_FIFOCallback in mi_dma_gxcommand.c. Sends the next chunk (at most 0x1d8
 *  bytes) of the pending display list; the last chunk installs func_02008500. */
void func_02008454(void)
{
    u32 length;
    u32 src;

    if (data_02152604.length == 0) {
        return;
    }
    length = data_02152604.length >= 0x1d8 ? 0x1d8 : data_02152604.length;
    src = data_02152604.src;
    data_02152604.length -= length;
    data_02152604.src += length;
    if (data_02152604.length == 0) {
        func_020058ec(data_02152604.dmaNo, func_02008500, 0);
        func_01ff8480(data_02152604.dmaNo, (const void *)src, (void *)0x04000400,
                      0xc4400000 | (length / 4));
        func_02005a08(0x200000);
    } else {
        func_01ff8480(data_02152604.dmaNo, (const void *)src, (void *)0x04000400,
                      0x84400000 | (length / 4));
        func_02005a08(0x200000);
    }
}

/** MIi_CheckAnotherAutoDMA in mi_dma.c. Terminates if another of DMA0-2 is
 *  armed with an automatic start timing that conflicts with dmaType. */
void func_02008284(u32 dmaNo, u32 dmaType)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        u32 control;

        if (i == dmaNo) {
            continue;
        }
        control = *(volatile u32 *)(0x040000b8 + i * 12);
        if (!(control & 0x80000000)) {
            continue;
        }
        control &= 0x38000000;
        if (control == dmaType || (control == 0x08000000 && dmaType == 0x10000000) ||
            (control == 0x10000000 && dmaType == 0x08000000)) {
            continue;
        }
        if (control == 0x18000000 || control == 0x20000000 || control == 0x28000000 ||
            control == 0x30000000 || control == 0x38000000 || control == 0x08000000 ||
            control == 0x10000000) {
            func_02007e94();
        }
    }
}

/** OSi_InsertAlarm in os_alarm.c. Keep equal deadlines in insertion order
 * and advance periodic alarms from their original start tick. */
void func_020076dc(AlarmPrefix *alarm, u64 fire)
{
    AlarmPrefix *prev;
    AlarmPrefix *next;

    if (alarm->period) {
        u64 tick = func_02007550();
        fire = alarm->start;
        if (fire < tick) {
            fire += alarm->period * ((tick - fire) / alarm->period + 1);
        }
    }
    alarm->fire = fire;
    for (next = data_021525c8.head; next; next = next->next) {
        if ((s64)(fire - next->fire) >= 0) {
            continue;
        }
        alarm->prev = next->prev;
        next->prev = alarm;
        alarm->next = next;
        prev = alarm->prev;
        if (prev) {
            prev->next = alarm;
        } else {
            data_021525c8.head = alarm;
            func_02007600(alarm);
        }
        return;
    }
    alarm->next = 0;
    prev = data_021525c8.tail;
    data_021525c8.tail = alarm;
    alarm->prev = prev;
    if (prev) {
        prev->next = alarm;
    } else {
        data_021525c8.head = data_021525c8.tail = alarm;
        func_02007600(alarm);
    }
}

/** OSi_ArrangeTimer in os_alarm.c. Acknowledge timer 1, dispatch the due
 * callback and recheck its period in case it cancelled itself. */
void func_0200790c(void)
{
    u64 tick;
    AlarmPrefix *alarm;
    AlarmPrefix *next;
    void (*handler)(void *);

    *(volatile u16 *)0x04000106 = 0;
    func_020059d8(16);
    *(volatile u32 *)((u32)data_027e0000 + 0x3ff8) |= 16;
    tick = func_02007550();
    alarm = data_021525c8.head;
    if (!alarm) {
        return;
    }
    if (tick < alarm->fire) {
        func_02007600(alarm);
        return;
    }
    next = alarm->next;
    data_021525c8.head = next;
    if (!next) {
        data_021525c8.tail = 0;
    } else {
        next->prev = 0;
    }
    handler = alarm->handler;
    if (!alarm->period) {
        alarm->handler = 0;
    }
    if (handler) {
        handler(alarm->argument);
    }
    if (alarm->period) {
        alarm->handler = handler;
        func_020076dc(alarm, 0);
    }
    if (data_021525c8.head) {
        func_02007600(data_021525c8.head);
    }
}

/** OS_GetLowEntropyData in os_entropy.c. Sample timing, MAC, RTC, mic
 * and input state into eight caller-owned words. */
void func_02007dc4(u32 buffer[8])
{
    const u8 *work = (const u8 *)0x027ffc00;
    const u8 *mac = work + 0xf4;

    u32 vcount = *(volatile u16 *)0x04000006;
    buffer[0] = (vcount << 16) | func_020075f0();
    buffer[1] = ((u32)*(const u16 *)(mac + 4) << 16) ^ (u32)data_021525c0;
    buffer[2] = (u32)(data_021525c0 >> 32) ^ *(const u32 *)mac ^ *(const u32 *)(work + 0x3c);
    buffer[2] ^= *(volatile u32 *)0x04000600;
    buffer[3] = *(const u32 *)(work + 0x1e8);
    buffer[4] = *(const u32 *)(work + 0x1ec);
    buffer[5] = ((u32)*(const u16 *)(work + 0x394) << 16) ^ *(const u32 *)(work + 0x390);
    buffer[6] = ((u32)*(const u16 *)(work + 0x3aa) << 16) | *(const u16 *)(work + 0x3ac);
    buffer[7] = ((u32)*(const u16 *)(work + 0x398) << 16) |
                (*(volatile u16 *)0x04000130 | *(volatile u16 *)0x027fffa8);
}

/** Keep the channel fill register stable until DMA has been programmed. */
static inline void StartFill(u32 dmaNo, u32 data, void *dst, u32 control)
{
    u32 enabled = func_02007a58();
    volatile u32 *fill = &((volatile u32 *)0x040000e0)[dmaNo];

    *fill = data;
    func_01ff8530(dmaNo, (const void *)fill, dst, control);
    (void)func_02007a6c(enabled);
}

/** MI_DmaFill32Async in mi_dma.c. Empty fills complete synchronously. */
void func_0200801c(u32 dmaNo, void *dst, u32 data, u32 size, void (*callback)(void *), void *argument)
{
    if (!size) {
        if (callback) {
            callback(argument);
        }
        return;
    }
    func_02008178(dmaNo);
    if (callback) {
        func_020058ec(dmaNo, callback, argument);
        StartFill(dmaNo, data, dst, 0xc5000000 | (size / 4));
    } else {
        StartFill(dmaNo, data, dst, 0x85000000 | (size / 4));
    }
}

/** MI_SendGXCommandAsync in mi_dma_gxcommand.c. Borrow the FIFO IRQ
 * until the final chunk completes and func_02008500 restores it. */
void func_0200835c(u32 dmaNo, const void *src, u32 length, void (*callback)(void *), void *argument)
{
    u32 enabled;
    volatile u32 *status = (volatile u32 *)0x04000600;

    if (!length) {
        if (callback) {
            callback(argument);
        }
        return;
    }
    while (data_02152604.isBusy) {
    }
    while (!(((*status & 0x07000000) >> 24) & 2)) {
    }
    data_02152604.isBusy = 1;
    data_02152604.dmaNo = dmaNo;
    data_02152604.src = (u32)src;
    data_02152604.length = length;
    data_02152604.callback = callback;
    data_02152604.arg = argument;
    func_02008308(dmaNo, (u32)src, length, 0);
    func_02008178(dmaNo);
    enabled = func_02007a58();
    data_02152604.fifoCond = (*status & 0xc0000000) >> 30;
    data_02152604.fifoFunc = func_02005860(0x200000);
    *status = (*status & ~0xc0000000) | 0x40000000;
    func_020057d8(0x200000, func_02008454);
    func_020059a8(0x200000);
    func_02008454();
    (void)func_02007a6c(enabled);
}
