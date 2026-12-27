#ifndef SDK_02007444_H
#define SDK_02007444_H

#include "types.h"

/** Caller-owned OSAlarm prefix. The argument survives alarm creation. */
typedef struct {
    void (*handler)(void *);
    void *argument;
    u32 tag;
} AlarmPrefix;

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

/** OS_Terminate disables IRQ then halt, forever. */
void func_02007e94(void);

/** OS_Halt waits for an interrupt via CP15 c7,c0,4. Still delinked. */
void func_02007ea4(void);

/** MI_SetWramBank stores the WRAM bank select at VRAMCNT_WRAM. */
void func_02007eb0(u32 cnt);

#endif
