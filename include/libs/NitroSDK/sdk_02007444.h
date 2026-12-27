#ifndef SDK_02007444_H
#define SDK_02007444_H

#include "types.h"

/** Caller-owned OSAlarm prefix. The argument survives alarm creation. */
typedef struct AlarmPrefix {
    void (*handler)(void *);
    void *argument;
    u32 tag;
    u64 fire;
    struct AlarmPrefix *prev;
    struct AlarmPrefix *next;
    u64 period;
    u64 start;
} AlarmPrefix;

/** Borrowed prefix of the firmware user settings at 0x027FFC80. */
typedef struct {
    u8 pad_00[2];
    u8 favoriteColor : 4;
    u8 pad_02 : 4;
    u8 birthMonth;
    u8 birthDay;
    u8 pad_05;
    u16 nickName[10];
    u8 nickNameLength;
    u8 pad_1b;
    u16 comment[26];
    u8 commentLength;
    u8 pad_51[0x13];
    u16 language : 3;
    u16 pad_64 : 13;
} NvramOwnerPrefix;

/** Caller-owned OSOwnerInfo. String lengths are in UTF-16 code units. */
typedef struct {
    u8 language;
    u8 favoriteColor;
    u8 birthMonth;
    u8 birthDay;
    u16 nickName[11];
    u16 nickNameLength;
    u16 comment[27];
    u16 commentLength;
} OwnerInfo;

/** Borrowed OS tick statics at data_021525b8. useTick is the halfword OS_IsTickAvailable
 *  returns; needResetTimer is at +4 and the 64-bit overflow count at +8. */
typedef struct {
    u16 useTick;
    u16 pad_02;
    s32 needResetTimer;
    volatile u64 tickCounter;
} TickPrefix;

/** Borrowed OS alarm-system statics at data_021525c8. useAlarm is the enable
 *  halfword; the queue head/tail follow at +4 and +8. */
typedef struct {
    u16 useAlarm;
    u16 pad_02;
    void *head;
    void *tail;
} AlarmSystemPrefix;

/** Borrowed OS VAlarm statics at data_021525d4. useVAlarm is at +0,
 *  previousVCount at +4, vFrameCount at +8, queue head at +12 and tail at +16. */
typedef struct {
    u16 useVAlarm;
    u16 pad_02;
    s32 previousVCount;
    s32 vFrameCount;
    void *head;
    void *tail;
} VAlarmSystemPrefix;

/** Borrowed OS reset flags at data_021525e8. isResetOccurred is the halfword
 *  OSi_CommonCallback writes; isInitReset is the adjacent enable at +2. */
typedef struct {
    u16 isResetOccurred;
    u16 isInitReset;
} ResetPrefix;

/** Borrowed prefix of MIi_GXDmaParams at data_02152604. isBusy is at +0,
 *  callback at +0x10, arg at +0x14, fifoCond at +0x18 and fifoFunc at +0x1c.
 *  The GX DMA sender owns the rest. */
typedef struct {
    volatile s32 isBusy;
    u32 dmaNo;
    u32 src;
    u32 length;
    void (*callback)(void *);
    void *arg;
    u32 fifoCond;
    void (*fifoFunc)(void);
} GxDmaParamsPrefix;

/** OSi_SetTimerReserved in OS_timer.c. ORs (1 << timerNum) into the reserved
 *  timer halfword at data_021525b4. */
void func_02007444(int timerNum);

/** OS_IsTickAvailable returns the flag set by the timer-zero setup at 02007460. */
s32 func_020074d8(void);

/** OSi_CountUpTick in OS_tick.c. Increments the 64-bit overflow count, optionally
 *  restarts timer 0, then re-enters the timer-0 callback. */
void func_020074e8(void);

/** OS_GetTickLo samples the live timer-zero counter at TM0CNT_L. */
u16 func_020075f0(void);

/** OS_InitAlarm in OS_alarm.c. Claims timer 1 once and clears the alarm queue. */
void func_0200768c(void);

/** OS_CreateAlarm clears the handler and tag as in pokediamond OS_alarm.c. */
void func_020076cc(AlarmPrefix *alarm);

/** OS_InitVAlarm in OS_valarm.c. Enables the VAlarm system once and clears its queue. */
void func_020079fc(void);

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

/** OS_InitReset in OS_reset.c. Waits for the ARM7 OS PXI tag, then installs
 *  OSi_CommonCallback. */
void func_02007af0(void);

/** OSi_CommonCallback in OS_reset.c. PXI OS-tag handler: command 0x10 sets the
 *  reset-occurred halfword; any other command terminates. */
void func_02007b44(u32 tag, u32 data, s32 err);

/** OSi_SendToPxi in OS_reset.c. Sends (data << 8) on PXI OS tag 12 until the
 *  FIFO accepts it. */
void func_02007b78(u32 data);

/** OS_GetMacAddress in OS_ownerInfo.c. Copies 6 bytes from the NVRAM MAC slot
 *  at 0x027FFCF4 into caller storage. */
void func_02007c60(u8 *macAddress);

/** OSi_InitVramExclusive in OS_vramExclusive.c. Clears the exclusive bitmap and
 *  the nine bank lock-id halfwords. */
void func_02007d08(void);

/** OS_Terminate disables IRQ then halt, forever. */
void func_02007e94(void);

/** OS_Halt waits for an interrupt via CP15 c7,c0,4. Still delinked. */
void func_02007ea4(void);

/** MI_SetWramBank stores the WRAM bank select at VRAMCNT_WRAM. */
void func_02007eb0(u32 cnt);

/** Four-channel MI_StopDma(0..3) sequence used by PM power-off. */
void func_0200825c(void);

/** MIi_CheckDma0SourceAddress in mi_dma.c. FINALROM: DMA0 sources that start
 *  or end in IO or cartridge space terminate. */
void func_02008308(u32 dmaNo, u32 src, u32 size, u32 dir);

/** MIi_DMACallback in mi_dma_gxcommand.c. Restores the saved GX FIFO interrupt
 *  condition and handler, then runs the stored callback. */
void func_02008500(void *unused);

/** MIi_DMAFastCallback in mi_dma_gxcommand.c. Clears isBusy and runs the
 *  stored GX DMA callback with its argument. */
void func_02008618(void *unused);

/** OS_InitTick: claims timer 0 once and starts the 64-bit tick counter. */
void func_02007460(void);

/** OS_SetAlarm: arms a one-shot alarm tick ticks from now; alarm must be idle. */
void func_02007808(AlarmPrefix *alarm, u64 tick, void (*handler)(void *), void *argument);

/** OS_GetOwnerInfo: copies the firmware user settings into info. */
void func_02007c7c(OwnerInfo *info);

/** MI_DmaFill32: synchronous fill of size bytes (multiple of 4). */
void func_02007ec0(u32 dmaNo, void *dst, u32 data, u32 size);

/** MI_DmaCopy32: synchronous copy of size bytes (multiple of 4). */
void func_02007f40(u32 dmaNo, const void *src, void *dst, u32 size);

/** MI_DmaCopy16: synchronous copy of size bytes (multiple of 2). */
void func_02007fb0(u32 dmaNo, const void *src, void *dst, u32 size);

/** MI_WaitDma: waits until DMA channel dmaNo (0-3) is idle. */
void func_02008178(u32 dmaNo);

/** MI_StopDma: aborts DMA channel dmaNo (0-3). */
void func_020081e0(u32 dmaNo);

/** OS_CancelAlarm: unlinks an armed alarm; idle alarms are ignored. */
void func_02007874(AlarmPrefix *alarm);

/** OSi_SetTimer: programs timer 1 for the alarm's fire tick. */
void func_02007600(AlarmPrefix *alarm);

/** OS_GetTick: 64-bit tick count. */
u64 func_02007550(void);

/** OSi_UnlockVram: releases the banks in bank that lockId owns. */
void func_02007d3c(u32 bank, u16 lockId);

/** MI_DmaCopy32Async: size is in bytes (multiple of 4). */
void func_020080e0(u32 dmaNo, const void *src, void *dst, u32 size, void (*callback)(void *),
                   void *argument);

/** MI_SendGXCommandAsyncFast: length is in bytes (multiple of 4). */
void func_02008560(u32 dmaNo, const void *src, u32 length, void (*callback)(void *),
                   void *argument);

/** MIi_FIFOCallback: GX FIFO interrupt handler for chunked display-list DMA. */
void func_02008454(void);

/** MIi_CheckAnotherAutoDMA: terminates on a conflicting DMA0-2 start timing. */
void func_02008284(u32 dmaNo, u32 dmaType);

/** Insert with IRQs disabled. Periodic alarms derive fire from start in ticks. */
void func_020076dc(AlarmPrefix *alarm, u64 fire);

/** Timer 1 dispatch for the SDK alarm interrupt wrapper. */
void func_0200790c(void);

/** Fill eight words with low-entropy system samples. */
void func_02007dc4(u32 buffer[8]);

/** Fill size bytes (multiple of four). Keep dst valid through completion. */
void func_0200801c(u32 dmaNo, void *dst, u32 data, u32 size, void (*callback)(void *), void *argument);

/** Send length bytes of GX commands. Keep src valid through completion. */
void func_0200835c(u32 dmaNo, const void *src, u32 length, void (*callback)(void *), void *argument);

#endif
