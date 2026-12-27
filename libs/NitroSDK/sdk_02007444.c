#include "libs/NitroSDK/sdk_02007444.h"

extern u16 data_021525b4;
extern u16 data_021525b8;
extern u16 data_021525e8;
extern GxDmaParamsPrefix data_02152604;

extern void WaitByLoop(u32 count);
extern void func_02005640(s32 clear, u32 irqFlags);
extern s32 func_0200a4a0(u32 tag, u32 data, s32 error);
extern void func_02008904(const void *src, void *dst, u32 size);
extern void func_020081e0(u32 dmaNo);

/* OS_DisableInterrupts, OS_RestoreInterrupts and the IRQ+FIQ pair
 * (func_02007a58 / func_02007a6c / func_02007a84 / func_02007a98) stay linked
 * from the delink: they are handwritten mrs/msr bodies. See DEC-559.
 * MIi_CpuClear16 (func_02008644) stays on the delink: it is handwritten
 * SP1P3_BUG_FOR_CONDITIONAL_ASM_INSTRUCTIONS asm. */

/** OSi_SetTimerReserved in pokediamond OS_timer.c. Records that timerNum is
 *  claimed by ORing (1 << timerNum) into the reserved-timer halfword. */
void func_02007444(int timerNum)
{
    data_021525b4 |= 1 << timerNum;
}

/** OS_IsTickAvailable returns the flag set by the timer-zero setup at 02007460. */
s32 func_020074d8(void)
{
    return data_021525b8;
}

/** OS_GetTickLo samples the live timer-zero counter at TM0CNT_L. */
u16 func_020075f0(void)
{
    return *(volatile u16 *)0x04000100;
}

/** OS_CreateAlarm clears the handler and tag as in pokediamond OS_alarm.c. */
void func_020076cc(AlarmPrefix *alarm)
{
    alarm->handler = 0;
    alarm->tag = 0;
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
        data_021525e8 = 1;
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
