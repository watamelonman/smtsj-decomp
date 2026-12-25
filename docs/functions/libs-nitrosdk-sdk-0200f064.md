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

## Hard list
None.
