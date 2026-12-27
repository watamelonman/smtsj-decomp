#ifndef SDK_02007444_H
#define SDK_02007444_H

#include "types.h"

/** Caller-owned OSAlarm prefix. The argument survives alarm creation. */
typedef struct {
    void (*handler)(void *);
    void *argument;
    u32 tag;
} AlarmPrefix;

/** Borrowed prefix of MIi_GXDmaParams at data_02152604. isBusy is at +0,
 *  callback at +0x10 and arg at +0x14. The GX DMA sender owns the rest. */
typedef struct {
    s32 isBusy;
    u32 dmaNo;
    u32 src;
    u32 length;
    void (*callback)(void *);
    void *arg;
} GxDmaParamsPrefix;

/** OSi_SetTimerReserved in OS_timer.c. ORs (1 << timerNum) into the reserved
 *  timer halfword at data_021525b4. */
void func_02007444(int timerNum);

/** OS_IsTickAvailable returns the flag set by the timer-zero setup at 02007460. */
s32 func_020074d8(void);

/** OS_GetTickLo samples the live timer-zero counter at TM0CNT_L. */
u16 func_020075f0(void);

/** OS_CreateAlarm clears the handler and tag as in pokediamond OS_alarm.c. */
void func_020076cc(AlarmPrefix *alarm);

/** OS_DisableInterrupts in OS_system.c. Sets CPSR I (bit 7) and returns the
 *  previous I bit. Hand-written mrs/orr/msr; stays on the delink (See DEC-559). */
u32 func_02007a58(void);

/** OS_RestoreInterrupts in OS_system.c. Restores CPSR I from `state` and
 *  returns the previous I bit. Hand-written mrs/bic/orr/msr (See DEC-559). */
u32 func_02007a6c(u32 state);

/** OS_DisableInterrupts_IrqAndFiq in OS_system.c. Sets CPSR I+F (bits 7 and 6)
 *  and returns the previous I+F bits. Hand-written mrs/orr/msr (See DEC-559). */
u32 func_02007a84(void);

/** OS_RestoreInterrupts_IrqAndFiq in OS_system.c. Restores CPSR I+F from
 *  `state` and returns the previous I+F bits (See DEC-559). */
u32 func_02007a98(u32 state);

/** OS_WaitVBlankIntr in OS_system.c. Yields one loop, then waits for VBlank. */
void func_02007ad4(void);

/** OSi_CommonCallback in OS_reset.c. PXI OS-tag handler: command 0x10 sets the
 *  reset-occurred halfword; any other command terminates. */
void func_02007b44(u32 tag, u32 data, s32 err);

/** OSi_SendToPxi in OS_reset.c. Sends (data << 8) on PXI OS tag 12 until the
 *  FIFO accepts it. */
void func_02007b78(u32 data);

/** OS_GetMacAddress in OS_ownerInfo.c. Copies 6 bytes from the NVRAM MAC slot
 *  at 0x027FFCF4 into caller storage. */
void func_02007c60(u8 *macAddress);

/** OS_Terminate disables IRQ then halt, forever. */
void func_02007e94(void);

/** OS_Halt waits for an interrupt via CP15 c7,c0,4. Still delinked. */
void func_02007ea4(void);

/** MI_SetWramBank stores the WRAM bank select at VRAMCNT_WRAM. */
void func_02007eb0(u32 cnt);

/** Four-channel MI_StopDma(0..3) sequence used by PM power-off. */
void func_0200825c(void);

/** MIi_DMAFastCallback in mi_dma_gxcommand.c. Clears isBusy and runs the
 *  stored GX DMA callback with its argument. */
void func_02008618(void *unused);

#endif
