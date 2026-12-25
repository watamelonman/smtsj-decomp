# NitroSDK OS helpers at 02007444

Names below refer to [pret/pokediamond's NitroSDK sources](https://github.com/pret/pokediamond/tree/master/arm9/lib/NitroSDK/src).
The C definitions retain the original delink symbols.

## Matched at 100%

- `s32 func_020074d8(void)` — OS_IsTickAvailable in OS_tick.c. The timer-zero initializer at 02007460 sets the halfword at data_021525b8. The getter widens it without normalization.
- `u16 func_020075f0(void)` — OS_GetTickLo in OS_tick.c. Reads TM0CNT_L once at 0x04000100, without sampling the software overflow count.
- `void func_020076cc(AlarmPrefix *alarm)` — OS_CreateAlarm in OS_alarm.c. Clears the handler at +0 and tag at +8, preserving the callback argument and remaining caller storage.

## Hard list for decomp.me

These remain in the delink. Probes used mwccarm 2.0/sp1p5 targeting ARM946E. The first three correspond to assembly routines in OS_system.c.

- `u32 func_02007ab0(void)` — OS_GetCpsrIrq returns CPSR bit 7 in place. The compiler emitted a call for `__get_CPSR()` instead of the required MRS.
- `u32 func_02007abc(void)` — OS_GetProcMode returns the low five CPSR bits. The `__mrs(0)` probe also generated an external call.
- `void func_02007ac8(u32 cycles)` — OS_SpinWait subtracts four repeatedly until unsigned borrow. At O4 the compiler removed the empty countdown. Comparing old and new values kept a separate CMP. At optimization level 1 the wraparound test also needed CMP instead of branching directly on SUBS carry.
- `u32 func_02007d00(u32 value)` — Counts leading zero bits, returning 32 for zero. The compiler emitted an external tail call for `__clz` instead of CLZ.
- `void func_02007ea4(void)` — OS_Halt waits for an interrupt via CP15 c7,c0,4 in the loop at 02007e94. The `__mcr` probe passed the operands to an external function rather than issuing MCR.
