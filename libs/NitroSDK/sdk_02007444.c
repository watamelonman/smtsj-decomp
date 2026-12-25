#include "types.h"

/** Caller-owned OSAlarm prefix. The argument survives alarm creation. */
typedef struct {
    void (*handler)(void *);
    void *argument;
    u32 tag;
} AlarmPrefix;

extern u16 data_021525b8;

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
