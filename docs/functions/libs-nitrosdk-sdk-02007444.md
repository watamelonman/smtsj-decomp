# NitroSDK OS helpers at 02007444

Names below refer to [pret/pokediamond's NitroSDK sources](https://github.com/pret/pokediamond/tree/master/arm9/lib/NitroSDK/src)
and the NitroSDK 4.2 sources pinned by pret/pokeplatinum
(`~/sj-refs/pokeplatinum/subprojects/NitroSDK-4.2.30001/libraries/`).
The C definitions retain the original delink symbols.

## Matched at 100%

- `void func_02007444(int timerNum)` — OSi_SetTimerReserved in OS_timer.c. ORs `(1 << timerNum)` into the reserved-timer halfword at `data_021525b4`. Evidence: `ldrh`/`orr r0, r3, r2, lsl r0`/`strh` with `#1` in r2.
- `s32 func_020074d8(void)` — OS_IsTickAvailable in OS_tick.c. The timer-zero initializer at 02007460 sets the halfword at data_021525b8. The getter widens it without normalization.
- `void func_020074e8(void)` — OSi_CountUpTick in OS_tick.c. Increments the 64-bit overflow count at `data_021525b8+8`. If needResetTimer at +4 is set, restarts TM0 (`0x04000102`/`0x04000100`) with control `0xc1` then clears the flag. Tails into `OSi_EnterTimerCallback(0, OSi_CountUpTick, 0)` (`func_02005934`). Evidence: `adds`/`adc` on the two words at +8/+12 and `bx ip` to `func_02005934`.
- `void func_0200768c(void)` — OS_InitAlarm in OS_alarm.c. First call sets the enable halfword at `data_021525c8`, claims timer 1 via `OSi_SetTimerReserved`, clears queue head/tail at +4/+8, and masks `OS_IE_TIMER1` (bit 4) through `func_020059d8`. Evidence: `OS_Init` does not call this; SND/alarm setup at `0x0208ef2c` does.
- `void func_020079fc(void)` — OS_InitVAlarm in OS_valarm.c. First call enables `data_021525d4`, clears queue head/tail at +12/+16, masks `OS_IE_V_COUNT` (bit 2), then zeros `OSi_VFrameCount` (+8) and `OSi_PreviousVCount` (+4). Evidence: `OS_Init` (`func_02006d0c`) calls it after `MI_Init`.
- `void func_02007af0(void)` — OS_InitReset in OS_reset.c. First call sets `OSi_IsInitReset` at `data_021525e8+2`, runs `PXI_Init` (`func_0200a324`), waits on `PXI_IsCallbackReady(12, 1)`, then `PXI_SetFifoRecvCallback(12, OSi_CommonCallback)`. Evidence: `OS_Init` calls it after `OS_InitThread`.
- `u16 func_020075f0(void)` — OS_GetTickLo in OS_tick.c. Reads TM0CNT_L once at 0x04000100, without sampling the software overflow count.
- `void func_020076cc(AlarmPrefix *alarm)` — OS_CreateAlarm in OS_alarm.c. Clears the handler at +0 and tag at +8, preserving the callback argument and remaining caller storage.
- `void func_02007ad4(void)` — OS_WaitVBlankIntr in OS_system.c. Calls Thumb `WaitByLoop(1)` then `OS_WaitIrq(TRUE, OS_IE_V_BLANK)` (`func_02005640`); both constants are 1.
- `void func_02007b44(u32 tag, u32 data, s32 err)` — OSi_CommonCallback in OS_reset.c. Extracts PXI command bits 8-14 (`OS_PXI_COMMAND_MASK`); command 0x10 (`OS_PXI_COMMAND_RESET`) stores 1 to the reset-occurred halfword at `data_021525e8`, otherwise FINALROM `OS_Panic` is `OS_Terminate` (`func_02007e94`).
- `void func_02007b78(u32 data)` — OSi_SendToPxi in OS_reset.c. Sends `data << 8` on PXI OS tag 12 (`PXI_FIFO_TAG_OS`) via `PXI_SendWordByFifo` (`func_0200a4a0`) until the FIFO returns 0.
- `void func_02007c60(u8 *macAddress)` — OS_GetMacAddress in OS_ownerInfo.c. Tail-calls `MI_CpuCopy8` (`func_02008904`) from the folded NVRAM MAC slot `0x027FFCF4` (HW_NVRAM_USER_INFO + 0x74) for 6 bytes.
- `void func_02007d08(void)` — OSi_InitVramExclusive in OS_vramExclusive.c. Clears the exclusive bitmap at `data_021525ec` and the nine `OS_VRAM_BANK_KINDS` lock-id halfwords at `data_021525f0`. Evidence: `OS_Init` calls it after `OS_InitVAlarm`; loop `cmp r3, #9`.
- `void func_02007e94(void)` — OS_Terminate in os_terminate_proc.c. Loops `OS_DisableInterrupts` (`func_02007a58`) then `OS_Halt` (`func_02007ea4`). Callers treat it as non-returning.
- `void func_02007eb0(u32 cnt)` — MI_SetWramBank in mi_wram.c. Stores the low byte of `cnt` at VRAMCNT_WRAM `0x04000247`. The MI_Init caller at 02009230 writes 3 (`MI_WRAM_ARM7_ALL`).
- `void func_0200825c(void)` — four `MI_StopDma(0..3)` calls (`func_020081e0`). `PM_ForceToPowerOff` (`func_0200e03c`) stops DMA this way; the same sequence appears in public `OS_ResetSystem` and `CARD_TerminateForPulledOut`.
- `void func_02008308(u32 dmaNo, u32 src, u32 size, u32 dir)` — MIi_CheckDma0SourceAddress in mi_dma.c. DMA0 only: `dir` 0 is INC (`src+size`), `0x800000` is DEC (`src-size`), else FIX. FINALROM `OS_Panic` is `OS_Terminate` when either endpoint's top byte is IO (`0x04000000`) or cartridge (`>= 0x08000000`). Evidence: `MIi_CardDmaCopy32` (`func_02008d60`) passes `0x01000000` as `dir`.
- `void func_02008500(void *unused)` — MIi_DMACallback in mi_dma_gxcommand.c. Disables `OS_IE_GXFIFO` (bit 21), restores GXSTAT FI from `fifoCond` +0x18, reinstalls `fifoFunc` +0x1c, clears `isBusy`, then `MIi_CallCallback`. Defined first in the TU so mwccarm colours the GXSTAT pointer into r2.
- `void func_02008618(void *unused)` — MIi_DMAFastCallback in mi_dma_gxcommand.c. Clears `MIi_GXDmaParams.isBusy` at `data_02152604` and invokes callback +0x10 with arg +0x14. The DMA IRQ argument is unused.

- `void func_02007460(void)` — OS_InitTick in OS_tick.c. Claims timer 0, clears the 64-bit count, starts TM0 with control `0xc1`, installs `func_020074e8` on `OS_IE_TIMER0` and clears needResetTimer. Evidence: writes the statics at `data_021525b8` that `func_020074e8` and `func_020074d8` use.
- `void func_02007808(AlarmPrefix *alarm, u64 tick, void (*handler)(void *), void *argument)` — OS_SetAlarm in OS_alarm.c. Terminates on a null or armed alarm; clears the period, stores handler and argument, then inserts at `OS_GetTick() + tick` (`func_02007550`, `func_020076dc`) with IRQs off.
- `void func_02007c7c(OwnerInfo *info)` — OS_GetOwnerInfo in OS_ownerInfo.c. Unpacks the firmware user settings at `0x027FFC80`; copies the 10-unit nickname and 26-unit comment with `MI_CpuCopy16` (`func_0200866c`) and terminates both.
- `void func_02007ec0(u32 dmaNo, void *dst, u32 data, u32 size)` — MI_DmaFill32 in mi_dma.c. Writes `data` to the DMA fill register (`0x040000e0`) and starts control `0x85000000 | size/4`.
- `void func_02007f40(u32 dmaNo, const void *src, void *dst, u32 size)` — MI_DmaCopy32 in mi_dma.c. DMA0 source check, then control `0x84000000 | size/4`, waiting before and after.
- `void func_02007fb0(u32 dmaNo, const void *src, void *dst, u32 size)` — MI_DmaCopy16 in mi_dma.c. Control `0x80000000 | size/2`; the zero-size test precedes the DMA0 source check.
- `void func_02008178(u32 dmaNo)` — MI_WaitDma in mi_dma.c. Polls the enable bit; on DMA0 writes the dummy transfer `0x81400001`.
- `void func_020081e0(u32 dmaNo)` — MI_StopDma in mi_dma.c. Clears bits `0x3a00` then `0x8000` of the high control halfword, reads it twice, and applies the DMA0 dummy transfer. Evidence: called four times by `func_0200825c`.
- `u64 func_02007550(void)` — OS_GetTick in OS_tick.c. Combines the low 48 bits of the overflow count with TM0 and adds one if the timer-0 interrupt (`0x04000214` bit 3) is pending. Evidence: `func_02007808` adds its `tick` argument to the result.
- `void func_02007600(AlarmPrefix *alarm)` — OSi_SetTimer in OS_alarm.c. Programs TM1 (`0x04000104`/`0x04000106`) from `fire - now`, installs `func_020078fc` and enables `OS_IE_TIMER1`. Defined before `func_02007874` in the source: with the caller first, both scored 99.85/99.86%.
- `void func_02007874(AlarmPrefix *alarm)` — OS_CancelAlarm in OS_alarm.c. Unlinks an armed alarm (prev +0x14, next +0x18) from the queue at `data_021525c8` and reprograms the timer if the head changes.
- `void func_02007d3c(u32 bank, u16 lockId)` — OSi_UnlockVram in OS_vramExclusive.c. For each requested bank (mask `0x1ff`) whose lock id matches, clears the id and the exclusive bit. Uses `func_02007d00` (count leading zeros).
- `void func_020080e0(u32 dmaNo, const void *src, void *dst, u32 size, void (*callback)(void *), void *argument)` — MI_DmaCopy32Async in mi_dma.c. Control `0xc4000000 | size/4` with a callback, `0x84000000 | size/4` without.
- `void func_02008284(u32 dmaNo, u32 dmaType)` — MIi_CheckAnotherAutoDMA in mi_dma.c. Calls `OS_Terminate` if another of DMA0-2 is enabled with a conflicting start timing (bits 27-29).
- `void func_02008454(void)` — MIi_FIFOCallback in mi_dma_gxcommand.c. Sends the next chunk (at most `0x1d8` bytes) to the geometry FIFO at `0x04000400`; the last chunk also installs `func_02008500`.
- `void func_02008560(u32 dmaNo, const void *src, u32 length, void (*callback)(void *), void *argument)` — MI_SendGXCommandAsyncFast in mi_dma_gxcommand.c. Waits for `isBusy`, then starts one FIFO-timed DMA (`0xfc400000 | length/4`) that finishes in `func_02008618`.

- `void func_020076dc(AlarmPrefix *alarm, u64 fire)` — OSi_InsertAlarm (os_alarm.c). The start tick at +0x24 and period at +0x1c determine the next periodic deadline. Equal deadlines retain queue order.
- `void func_0200790c(void)` — OSi_ArrangeTimer (os_alarm.c). Stops timer 1, sets the IRQ check bit at DTCM +0x3ff8 and dispatches the head if due. A periodic callback can cancel rearming by clearing its period.
- `void func_02007dc4(u32 buffer[8])` — OS_GetLowEntropyData (os_entropy.c). Combines VCOUNT, tick, firmware MAC, GX status, RTC, microphone, touch, RSSI and key samples. The two volatile tick reads at data_021525c0 are separate.
- `void func_0200801c(u32 dmaNo, void *dst, u32 data, u32 size, void (*callback)(void *), void *argument)` — MI_DmaFill32Async (mi_dma.c). Uses the per-channel fill register at 0x040000e0 + 4 × dmaNo and enables completion IRQs only for a callback.
- `void func_0200835c(u32 dmaNo, const void *src, u32 length, void (*callback)(void *), void *argument)` — MI_SendGXCommandAsync (mi_dma_gxcommand.c). Waits for FIFO under-half, saves the GX interrupt condition and handler, then starts the first chunk via func_02008454.

## Hard list for decomp.me

These remain in the delink. Probes used mwccarm 2.0/sp1p5 targeting ARM946E.

- `void func_02007ba4(u32 parameter)` — OS_ResetSystem (os_reset.c). SJ masks IRQs before stopping DMA, writes the parameter to 0x027ffc20 and sends PXI command 16. The SDK uses assembly to replace SP before reset. SJ loads 0x027e3f80 and 0x400 separately, subtracts, executes `mov sp, r0` and calls func_01ff81e4. C probes with `__set_SP` and `__setsp` folded the address to 0x027e3b80 and emitted external calls. Neither switched stacks. Retained the delink.
- `void func_020078fc(void *arg)` — OSi_AlarmHandler in OS_alarm.c, a hand-written `asm void` wrapper: `stmfd sp!, {r0, lr} ; bl OSi_ArrangeTimer (func_0200790c) ; ldmfd sp!, {r0, lr} ; bx lr`. A void call compiles to a 12-byte interworking tail (`ldr ip, [pc] ; bx ip`). Returning `arg` is 20 bytes (`push {r4, lr} ; mov r4, r0 ; bl ; mov r0, r4 ; pop {r4, pc}`). mwccarm never preserves incoming r0 across the call or splits the return into `ldmfd` plus `bx lr` (same gap as `func_02007324` in sdk_02005c80). See DEC-558.
- `u32 func_02007a44(void)` — OS_EnableInterrupts in OS_system.c: `mrs r0, cpsr ; bic r1, r0, #0x80 ; msr cpsr_c, r1 ; and r0, r0, #0x80 ; bx lr`. mwccarm has no CPSR intrinsic; the `__get_CPSR`/`__mrs` probes recorded in DEC-556 emit external calls. See DEC-558.
- `u32 func_02007a58(void)` — OS_DisableInterrupts in OS_system.c: `mrs r0, cpsr ; orr r1, r0, #0x80 ; msr cpsr_c, r1 ; and r0, r0, #0x80 ; bx lr` (20 bytes). Sibling of `func_02007a44`; same CPSR-intrinsic gap. See DEC-559.
- `u32 func_02007a6c(u32 state)` — OS_RestoreInterrupts in OS_system.c: `mrs r1, cpsr ; bic r2, r1, #0x80 ; orr r2, r2, r0 ; msr cpsr_c, r2 ; and r0, r1, #0x80 ; bx lr` (24 bytes). See DEC-559.
- `u32 func_02007a84(void)` — OS_DisableInterrupts_IrqAndFiq in OS_system.c: `mrs r0, cpsr ; orr r1, r0, #0xc0 ; msr cpsr_c, r1 ; and r0, r0, #0xc0 ; bx lr` (20 bytes). See DEC-559.
- `u32 func_02007a98(u32 state)` — OS_RestoreInterrupts_IrqAndFiq in OS_system.c: `mrs r1, cpsr ; bic r2, r1, #0xc0 ; orr r2, r2, r0 ; msr cpsr_c, r2 ; and r0, r1, #0xc0 ; bx lr` (24 bytes). See DEC-559.
- `u32 func_02007ab0(void)` — OS_GetCpsrIrq returns CPSR bit 7 in place. The compiler emitted a call for `__get_CPSR()` instead of the required MRS.
- `u32 func_02007abc(void)` — OS_GetProcMode returns the low five CPSR bits. The `__mrs(0)` probe also generated an external call.
- `void func_02007ac8(u32 cycles)` — OS_SpinWait subtracts four repeatedly until unsigned borrow. At O4 the compiler removed the empty countdown. Comparing old and new values kept a separate CMP. At optimization level 1 the wraparound test also needed CMP instead of branching directly on SUBS carry.
- `u32 func_02007d00(u32 value)` — Counts leading zero bits, returning 32 for zero. The compiler emitted an external tail call for `__clz` instead of CLZ.
- `void func_02007ea4(void)` — OS_Halt waits for an interrupt via CP15 c7,c0,4 in the loop at 02007e94. The `__mcr` probe passed the operands to an external function rather than issuing MCR.
- `void func_02008644(u16 data, void *dest, u32 size)` — MIi_CpuClear16 in mi_memory.c. The original is the `SP1P3_BUG_FOR_CONDITIONAL_ASM_INSTRUCTIONS` expansion (`cmp` then `blt`/`b` around `strh` and `add #2`). mwccarm 2.0/sp1p5 C emits a plain conditional loop, never those split branches. Inline asm is forbidden. Scratch: `python3 tools/decompme.py scratch func_02008644`
- `void func_0200866c(const void *src, void *dest, u32 size)` — MIi_CpuCopy16 in mi_memory.c. Same SP1P3 expansion as `func_02008644`: `cmp ip, r2` then `blt`/`b` around `ldrh [r0, ip]`, `strh [r1, ip]` and `add ip, #2`. A C loop emits predicated `ldrh`/`strh`/`add` without the split branches. Inline asm is forbidden. Scratch: `python3 tools/decompme.py scratch func_0200866c`
