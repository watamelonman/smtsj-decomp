# NitroSDK power-management unit 0200d9c0

Source evidence: [NitroSDK libraries/spi/src/pm.c](https://github.com/ntrtwl/NitroSDK/blob/main/libraries/spi/src/pm.c)
and [include/nitro/spi/ARM9/pm.h](https://github.com/ntrtwl/NitroSDK/blob/main/include/nitro/spi/ARM9/pm.h).
The public implementation supplies every routine in this card: the PM command
lock, the dummy result callback, the LCD power query, the four sleep-callback
list primitives and the four registration wrappers. The original instruction
stream agrees with that source except where noted below: this build's lock is a
plain test-and-set because its callers disable interrupts first, and the build
exports only four of the six registration wrappers. Original linker names
remain unchanged because symbol configuration is human-owned.

Shared SDK state starts at `data_021542cc`: the `PMi_IsInit` halfword at +0,
the `PMi_Work` lock at +0x1c, callback at +0x20, callback argument at +0x24 and
work pointer at +0x28. The pre-sleep list head is `data_021542e4` and the
post-sleep list head is `data_021542e0`; `PM_GoSleepMode` (still delinked at
`func_0200e134`) executes the +0x18 head before sleeping and the +0x14 head
after waking, which fixes that order. Sleep-callback nodes hold the callback at
+0, its argument at +4 and the next node at +8. `PM_GetLCDPower` reads bit 0 of
the GX power-control register at `0x04000304`.

| Original symbol | Known source identity and contract | Result |
| --- | --- | --- |
| `func_0200d9c0` | `PMi_Lock`: test-and-set `PMi_Work.lock`; returns false when a PM command already owns it. This build's callers disable interrupts before calling, so the routine only touches the flag. | 100% |
| `func_0200dacc` | `PMi_DummyCallback`: store a PM command result through the caller's optional output pointer. | 100% |
| `func_0200e678` | `PM_GetLCDPower`: return one when the LCD power bit of `REG_GX_POWCNT` is set, otherwise zero. | 100% |
| `func_0200e694` | `PMi_PrependList`: push a node onto the head of a sleep-callback list; a null list head is ignored. | 100% |
| `func_0200e774` | `PM_PrependPreSleepCallback`: prepend a node to the pre-sleep list at `data_021542e4`. | 100% |
| `func_0200e78c` | `PM_AppendPostSleepCallback`: append a node to the post-sleep list at `data_021542e0`. | 100% |
| `func_0200e7a4` | `PM_DeletePreSleepCallback`: unlink a node from the pre-sleep list. | 100% |
| `func_0200e7bc` | `PM_DeletePostSleepCallback`: unlink a node from the post-sleep list. | 100% |
| `func_0200e6a8` | `PMi_AppendList`: append a node at the tail, or install it as the head when the list is empty. Defined here because the registration wrappers above call it. | 100% |
| `func_0200e6f4` | `PMi_DeleteList`: unlink a matching node under interrupt protection; a null list head or an absent node leaves the list unchanged. Defined here because the delete wrappers call it. | 100% |
| `func_0200e74c` | `PMi_ExecuteList`: call every node's callback with its stored argument in list order. Defined here because `PM_GoSleepMode` uses it for both sleep lists. | 100% |

## M2-T660

The same public `pm.c` and `pm.h` sources above were consulted first. This
build uses the indirect wait hook `data_0213cf88` instead of a direct
`PMi_WaitBusy` call. The hook must finish the callback before the synchronous
wrapper returns, since its result pointer borrows stack storage.

| Original symbol | Evidence and contract | Result |
| --- | --- | --- |
| `func_0200dad8` | `PMi_CallCallbackAndUnlock`: state offsets +0x1c/+0x20/+0x24 identify the lock, callback and argument. This build clears the lock unconditionally before clearing and invoking the optional callback. | 100% |
| `func_0200deac` | `PMi_SetLED`: sends the LED status with the dummy callback, waits through the hook on success and returns the callback result; send errors return directly. | 100% |
| `func_0200df68` | `PM_SetBackLight`: same synchronous result contract, forwarding LCD target and switch. | 100% |
| `func_0200e03c` | Power-off termination helper: retries `PM_ForceToPowerOff` at 0xa3a47-cycle intervals, disables interrupts, stops all four DMA channels and repeatedly halts. This extra helper is identified by the call sequence, rather than an exact public-source counterpart. | 100% |
| `func_0200e078` | `PMi_SetAmp`: LCD-power guard matches public source; this build sends utility command 16, the low 16 switch bits and no result buffer through `func_0200de04`. Returns zero when LCD power is off. | 100% |
| `func_0200e108` | `PMi_SendPxiData`: retries `PXI_SendWordByFifo` with PM tag 8 and error flag zero until success. | 100% |
| `func_0200e658` | `PM_SetLCDPower`: only switch value 1 means on; forwards normalized switch, LED zero, skip-delay false and synchronous true. | 100% |
| `func_0200e74c` | `PMi_ExecuteList`: already implemented by M2-T659; confirmed at 100%, traversing callbacks/arguments/next at +0/+4/+8. | 100% |

All eight requested functions match. Hard list: none. Other unimplemented
functions in this TU continue linking from the original delinked object.

## M2-T661

Consulted the public NitroSDK `pm.c` linked above before implementation. The
wait helpers in this SDK build differ from the public source: their initial
lock read uses the shared state symbol, and subsequent volatile reads use the
separate alias `data_021542e8` for the same word. The original interrupt tests
and hook assignments establish the three polling policies below.

| Original symbol | Evidence and contract | Result |
| --- | --- | --- |
| `func_0200d9e0` | `PMi_WaitBusy` variant: poll the receive FIFO in processor mode 0x12 until the command lock clears. | 100% |
| `func_0200de04` | Synchronous wrapper around the command/data/work provider at `0200dd80`; forwards the dummy callback and a stack result, then waits through `data_0213cf88` on success. | 100% |
| `func_0200dff0` | `PM_ForceToPowerOff`: calls the async helper, temporarily selects `0200da20` for completion, then restores the normal `0200d9e0` hook. | 100% |
| `func_0200e6a8` | `PMi_AppendList`: existing implementation appends caller-owned nodes; reverified unchanged. | 100% |
| `func_0200da20` | Wait variant that polls FIFO when CPSR disables IRQs or hardware IME is zero. The lock and IME reads remain volatile. | 100% |
| `func_0200df9c` | `PM_ForceToPowerOffAsync`: temporarily selects the combined wait hook during preparation at `0200e7d4`, restores the previous hook and sends utility command 14 with the caller callback. | 100% |
| `func_0200e6f4` | `PMi_DeleteList`: existing interrupt-protected unlink implementation; reverified unchanged. | 100% |
| `func_0200da70` | Combined wait variant polls FIFO when IRQ delivery is disabled or the processor is already in IRQ mode. | 100% |

All eight requested functions match. Hard list: none. These routines retain
original linker names. No new tests are required by the card; objdiff checks
instruction and relocation equivalence against the delinked original.

## M2-T662

Consulted the public NitroSDK `pm.c` linked above first. The original uses a
single command/data/work submission helper instead of the public register and
utility helpers. All eight routines below match at 100%, including relocations.

| Original symbol | Evidence and contract | Result |
| --- | --- | --- |
| `func_0200db08` | `PM_Init`: init guard, PM FIFO tag 8, ARM7 readiness and receive callback registration identify initialization. This build waits 100 loop cycles between readiness polls and snapshots the shared VBlank count into both LCD counters. | 100% |
| `func_0200dba0` | `PMi_CommonCallback`: decodes command bits 8..14 and result bits 0..7. Error commands 0x61/0x62 report 1, others report 2. Command 0x61 writes optional borrowed halfword work and succeeds; 0x60 succeeds; 0x63 sets sleep-end. Completion unlocks and dispatches the callback. | 100% |
| `func_0200dcf4` | `PMi_SendSleepStart`: sends sync packet 0x03006000, waits for LCD-off with LED status 2, then submits the low trigger byte and low 16 key bits in two FIFO packets. Unlike public source, synchronization uses the existing multiword provider. | 100% |
| `func_0200dd80` | Original command packet 0x02006100 and data packet 0x01010000 establish this build's shared async submission helper. Disables interrupts around lock acquisition, borrowed callback/work installation and FIFO sends; restores interrupts on both success and busy paths. | 100% |
| `func_0200de48` | `PMi_SetLEDAsync`: statuses 1/3/2 map to utility commands 1/2/3; invalid values return 0xffff. | 100% |
| `func_0200dee0` | `PM_SetBackLightAsync`: top/bottom/both targets 0/1/2 map to commands 6/4/8 for on and 7/5/9 for off; invalid requests return 0xffff. | 100% |
| `func_0200e0a8` | `PM_GetBackLight`: command 15/register 1 fills a local halfword; bits 3/2 update optional top/bottom outputs only on success. | 100% |
| `func_0200e7d4` | Power-off preparation identified by its caller and LCD/backlight calls. Waits 0x360000 cycles; if LCD power is off, retries both-backlights-off at 0xa3a47-cycle intervals and LCD-on at ten-cycle intervals. | 100% |

State words +4/+8 are the two LCD VBlank counters and +0x0c is the sleep-end
flag, established by initialization and callback stores. SDK ownership and
existing dependencies are unchanged. Original linker names are retained.
Hard list: none. No new tests are required; objdiff validates original machine
instructions and relocations. The TU remains linked from its original delink
pending the human-controlled completion switch.

## M2-T663

Consulted the public NitroSDK `pm.c` above before reconstruction. All three
functions match at 100%, including relocations; original linker names remain.

| Original symbol | Evidence and contract | Result |
| --- | --- | --- |
| `func_0200dc34` | Multiword PM transaction helper, established by FIFO sends, lock acquisition and dummy callback. Retries lock acquisition and nonzero completions; the caller's word buffer remains borrowed throughout. A volatile stack result starts at 0xffff0000 and is polled between 0xa3a47-cycle waits. | 100% |
| `func_0200e440` | `PMi_SetLCDPower`: public source establishes switch, LED, skip and synchronous parameters. This build retries LED/amplifier commands, rejects early LCD-on within seven VBlanks unless skipped, and waits twice when LCD-off occurs within two VBlanks of the second counter. Amplifier status comes from shared state +0x10. | 100% |
| `func_0200e134` | `PM_GoSleepMode`: public source and display-register access establish display preservation, trigger filtering and pre/post callback order. This build saves/restores IME, enables FIFO and optional tick IRQs, retries backlight queries/commands, waits for the callback's sleep-end flag and terminates on card-removal wake. Local VBlank snapshots and hardware reads remain volatile. | 100% |

No new tests are required by the card. Objdiff checks original instructions and
relocations. Hard list: none. The TU continues to link from its delinked object
until a human marks it complete. No module boundary or ownership changes.
