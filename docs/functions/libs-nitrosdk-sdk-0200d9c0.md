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

The remaining functions in the delinked `sdk_0200d9c0` range (the PM command
senders, `PM_Init`, `PM_GoSleepMode` and the register/backlight helpers) are
still linked from the delink object and are not part of this card.
