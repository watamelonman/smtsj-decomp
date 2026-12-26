# libs/NitroSDK/sdk_0200f064.c

## Public source comparison

The unit's providers look like NitroSDK's CARD library (`card_common.c` /
`card_rom.c` / `card_backup.c` in pret/pokediamond): func_0200f0a0 takes a
lock id plus a target and compares both against a shared state, and
func_0200f2f8 sleeps while bit 2 of state +0x114 is set and returns
`result == 0`, which matches `CARDi_LockResource` and `CARDi_WaitAsync`. That
resemblance does not pin down which public name each wrapper carries in this
build, so the existing `func_` symbols are kept and the comments say what
each routine does. Other functions in the unit stay delinked.

## func_0200f2c0 — 0x0200f2c0, 16 bytes
`u32 func_0200f2c0(void)` returns the word at `data_02154340`. **100% objdiff.**

## func_0200f2e8 — 0x0200f2e8, 16 bytes
`void func_0200f2e8(u32 value)` stores `value` at `data_02154340`. It is the
setter that pairs with func_0200f2c0. **100% objdiff.**

## func_0200f3c8 — 0x0200f3c8, 16 bytes
`void func_0200f3c8(u32 lockId)` tail-calls `func_0200f0a0(lockId, 2)`. The
lock id is `u32` so the thunk does not gain a zero-extension. **100% objdiff.**

## func_0200fbd0 — 0x0200fbd0, 12 bytes
`int func_0200fbd0(void)` tail-calls func_0200f2f8 (the wait for the busy flag
to clear) and returns its result. **100% objdiff.**

## func_0200fbdc — 0x0200fbdc, 12 bytes
`int func_0200fbdc(void)` tail-calls func_0200f344, which returns 1 when bit 2
of the shared state at +0x114 is clear. **100% objdiff.**

## func_020102c4 — 0x020102c4, 12 bytes
`int func_020102c4(void)` is a second entry point that tail-calls
func_0200f2f8. **100% objdiff.**

## func_020102d0 — 0x020102d0, 12 bytes
`Unk0200f064Accessor func_020102d0(void)` returns the address of
func_0200ff84, a routine that reads a request record through its pointer
argument. **100% objdiff.**

## func_02010534 — 0x02010534, 16 bytes
`u32 func_02010534(void)` returns the word at `data_02154c20`. **100% objdiff.**

## func_0200f37c — 0x0200f37c, 20 bytes
`u32 func_0200f37c(void)` returns the first word of the status record pointed
to by `data_021543c0` (two dependent loads in the ROM). Callers use it as a
provider status: `func_020504a4` maps 0 to 1 and everything else to 3.
**100% objdiff.**

## func_0200fa5c — 0x0200fa5c, 20 bytes
`u32 func_0200fa5c(void)` returns the status word at +4 of the shared record.
`func_020508c4`/`func_020509b4` test its low byte for device type 1 or 2.
**100% objdiff.**

## func_0200fa70 — 0x0200fa70, 20 bytes
`u32 func_0200fa70(void)` returns the capacity word at +0x18 of the shared
record; `func_020506d4` compares payload sizes against it. **100% objdiff.**

## func_0200fa84 — 0x0200fa84, 20 bytes
`u32 func_0200fa84(void)` returns the word at +0x1c of the shared record.
**100% objdiff.**

## func_0200f344 — 0x0200f344, 28 bytes
`int func_0200f344(void)` returns 1 while bit 2 of the shared flags at +0x114
is clear, i.e. the provider is not busy. `func_0200f2f8` tests the same bit.
**100% objdiff.**

## func_0200f360 — 0x0200f360, 28 bytes
`int func_0200f360(void)` returns 1 when any shared flag bit at +0x114 is set.
**100% objdiff.**

## func_0200f2d0 — 0x0200f2d0, 24 bytes
`void func_0200f2d0(void)` calls `func_0200f2c0` and, when the shared word is
still zero, enters `func_02007e94` (the SDK termination loop). **100% objdiff.**

## func_0200f390 — 0x0200f390, 28 bytes
`int func_0200f390(u32 lockId)` takes the shared lock through
`func_0200f0a0(lockId, 1)`, then forwards `lockId` to `func_02005cfc` and
returns its result. **100% objdiff.**

## CARD task and FIFO helpers

Compared against pret/pokediamond's [NitroSDK source](https://github.com/pret/pokediamond/tree/master/arm9/lib/NitroSDK/src).
All eight entries match at 100% in objdiff.

| Function | Bytes | Evidence and behavior |
| --- | ---: | --- |
| func_0200f064 | 60 | CARD_common.c CARDi_SetTask sets priority, publishes the worker and task, sets bit 3 and wakes the worker. |
| func_0200f2f8 | 76 | CARDi_WaitAsync sleeps on the queue at +0x10c while busy and checks the command result after restoring interrupts. See DEC-543. |
| func_0200f3ac | 28 | CARD_UnlockRom releases the bus and then target 1 for the same owner. |
| func_0200f3d8 | 40 | CARD_UnlockBackup waits if the poll fails before releasing target 2. |
| func_020102dc | 52 | CARD_request.c CARDi_OnFifoRecv clears bit 5 and wakes the current thread for tag 11 with the error bit set. |
| func_02010310 | 80 | CARDi_TaskThread sleeps until bit 3 is set and calls the task with shared state. This version omits the reference's current-thread store before sleep. |
| func_020104b4 | 44 | CARD_pullOut.c CARD_InitPulledOutCallback installs func_020104e0 on tag 14 and clears the user callback at +4. |
| func_02010630 | 80 | CARDi_SendtoPxi delays by the supplied loop count between unsuccessful tag-14 sends. |

## CARD lock, ROM and pull-out helpers

The eight entries below also follow pret/pokediamond's
[NitroSDK source](https://github.com/pret/pokediamond/tree/master/arm9/lib/NitroSDK/src);
each keeps the target's `func_` symbol and cites the public routine in its comment.
All eight match at 100% in objdiff.

| Function | Bytes | Evidence and behavior |
| --- | ---: | --- |
| func_0200f0a0 | 132 | CARD_common.c CARDi_LockResource: saves interrupts, waits on the lock queue until the owner is `OS_LOCK_ID_ERROR` (-3), then records owner/target and increments the reference count. |
| func_0200f124 | 140 | CARD_common.c CARDi_UnlockResource: terminates on a bad owner/target, decrements the reference count and wakes the queue when it reaches zero. |
| func_0200fc74 | 96 | CARD_rom.c CARDi_SetRomOp: waits for `CARD_START` to clear, writes master control `0xc0`, then stores the eight command bytes. |
| func_0200fcd4 | 84 | CARD_rom.c CARDi_SetCardDma: starts the 512-byte card DMA from `0x04100010` into the current destination, programs the page-read command and publishes the saved control word. |
| func_02010074 | 92 | CARD_rom.c CARDi_ReadRomIDCore: issues the ROM ID command, masks the latency bits from the cached header control word, polls `CARD_DATA_READY` and returns `0x04100010`. |
| func_02010260 | 100 | CARD_rom.c CARD_Init: runs once, clears the DMA/callback fields, clears `cardi_rom_base`, calls CARDi_InitCommon, installs the ROM accessor and then installs the pulled-out callback. |
| func_020104e0 | 84 | CARD_pullOut.c CARDi_PulledOutCallback: only accepts command 17, sets the pulled-out flag once, consults the user hook and terminates when requested. |
| func_020105d0 | 96 | CARD_pullOut.c CARDi_CheckPulledOutCore: reads the boot card ID through `0x027ffc10` and reports removal through the callback when it differs. |

## M2-T782 — CARD requests and reads

Compared with [pret/pokediamond's NitroSDK sources](https://github.com/pret/pokediamond/tree/master/arm9/lib/NitroSDK/src).
The original object establishes the 96-byte command size and the byte limit
on transfers from the card data port.

| Function | Bytes | Evidence and behavior |
| --- | ---: | --- |
| func_0200f1b0 | 272 | CARD_common.c initializes the shared command, lock and queues, starts a priority-4 worker with a 1024-byte stack and registers the FS FIFO handler. Multiboot children skip the header copy and enable call. |
| func_0200f974 | 232 | CARD_backup.c records the stream, retries and callback. Asynchronous submissions return immediately, synchronous ones check the command result. |
| func_0200fbe8 | 140 | CARD_rom.c copies at most the remaining bytes of a cached page and returns whether more data is needed. |
| func_0200fd28 | 208 | CARD_rom.c stops DMA on each page interrupt. The final page clears the interrupt and completes the request. |
| func_0200ff84 | 240 | CARD_rom.c reads aligned pages directly and stages partial or unaligned reads through the cache at +0x20. |
| func_020100d0 | 152 | CARD_rom.c checks the cache before dispatching through the accessor, verifies the card ID and releases waiters before calling back. |
| func_02010168 | 248 | CARD_rom.c adds the ROM base to the source offset, tries DMA and selects worker or caller for the fallback. |
| func_02010544 | 140 | CARD_pullOut.c stops four DMA channels, retries power-off while busy on a closed lid and sends the termination command unless power-off succeeded. |

## M2-T783 — CARD backup, request and DMA eligibility

Compared against pret/pokediamond's NitroSDK CARD sources (`CARD_backup.c`,
`CARD_rom.c`, `CARD_request.c`, `CARD_common.c` and `CARD_spi.c`); the target
adds newer 32Mbit/vendor-specific backup timing tables and uses the observed
CARD command/state layouts. All five entries match at 100% in objdiff.

| Function | Bytes | Evidence and behavior |
| --- | ---: | --- |
| func_0200f400 | 900 | CARD_spi.c `CARDi_IdentifyBackupCore`: clears the 72-byte backup spec, records the requested type and capability mask, and fills page/sector/address-width/program/erase timing fields for EEPROM, FLASH and FRAM, including the target's 32Mbit and vendor-specific FLASH cases. Unknown devices leave type zero and report UNSUPPORTED. |
| func_0200f784 | 496 | CARD_backup.c `CARDi_RequestStreamCommandCore`: chooses 0x100-byte chunks (or sector/chip-erase size for request types 11 and 15), cancels on flag 0x40, dispatches RECV/SEND/SEND_VERIFY/SPECIAL cache copies, sends each chunk through `func_02010360`, verifies when requested, advances src/dst/len and finishes through the shared callback helper. See DEC-547. |
| func_0200fa98 | 312 | CARD_backup.c `CARD_IdentifyBackup`: rejects type zero, checks the card provider, waits for the busy queue, runs the identification core, records the current thread, requests IDENTIFY and a one-byte backup read, ends the task and returns result success. |
| func_0200fdf8 | 396 | CARD_rom.c `CARDi_TryReadCardDma`: tests 32-byte destination alignment, DMA channel bounds, ITCM/DTCM overlap (using the `func_01ff8000` ITCM start symbol and CP15 DTCM address) and source/length alignment; writes the cached page control word and, when eligible, performs the target's range-vs-all cache invalidation, write-buffer drain, card IRQ setup and DMA start. See DEC-547. |
| func_02010360 | 340 | CARD_request.c `CARDi_Request`: performs the lazy FS FIFO callback handshake, flushes the command, sends the request tag and INIT command pointer through the PXI FIFO, waits on the request flag with the original `CARDi_SendPxi` helper, invalidates the command, retries timeouts and returns result success. See DEC-547. |

## Hard list
None. All eight M2-T782 functions and the five M2-T783 functions match at 100% in objdiff.
