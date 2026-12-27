#include "libs/NitroSDK/sdk_02007444.h"

extern u16 data_021525b8;

/* OS_DisableInterrupts, OS_RestoreInterrupts and the IRQ+FIQ pair
 * (func_02007a58 / func_02007a6c / func_02007a84 / func_02007a98) stay linked
 * from the delink: they are handwritten mrs/msr bodies. See DEC-559. */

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
