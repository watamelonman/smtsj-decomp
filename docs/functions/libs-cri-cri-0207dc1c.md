# CRI unit 0207dc1c

The local public-source check found no matching unit. The delinked ARM
instructions and relocations establish the following contracts. All sixty-nine
entries match at 100% in objdiff. The partial unit remains linked from the delink.

| Entry | Evidence and behavior |
| --- | --- |
| `func_0207dc1c` | Saves the slot in r4, calls the lock thunk `func_0207e7d4`, passes the slot to `func_0207dc38`, then calls the unlock thunk `func_0207e7e0`. |
| `func_0207dd20` | Same lock-wrapper shape around `func_0207dd3c`. |
| `func_0207dd6c` | Same lock-wrapper shape around `func_0207dd88`. |
| `func_0207de00` | Loads the signed byte at slot offset 1 with LDRSB and returns the sign-extended value. |
| `func_0207de08` | Saves object and value in r5/r4, calls `func_0207de34` inside the `func_0207e7d4`/`func_0207e7e0` lock, and returns its result after unlock. |
| `func_0207de34` | Stores the argument at +0x5c, replaces it with the +0x18 word when the argument is greater (STRGT), and returns the reloaded +0x5c word. |
| `func_0207ded8` | Same lock-wrapper shape around `func_0207def4`. |
| `func_0207df3c` | Same lock-wrapper shape around `func_0207df58`. |
| `func_0207dfd0` | Stores the two words passed through the guarded caller `func_0207dfa4` at +0x3c and +0x40 in order. |
| `func_0207e000` | Called with `(slot, value)` from `func_0207dfdc`: when `value` is negative it substitutes the word at +0x18, then writes the result to +0x34. |
| `func_0207e010` | Increments the word at `data_0217307c` + 0x14 (address from the literal pool, then LDR/ADD/STR). |
| `func_0207e6d8` | Pushes one register for alignment, then calls the lock thunk `func_0207e7d4`, the ten-slot scan `func_0207e6ec`, and the unlock thunk `func_0207e7e0`. |
| `func_0207e748` | Same alignment push; calls the lock thunk, the callback-table walker `func_0207e75c`, and the unlock thunk. |
| `func_0207e75c` | Tail-calls `func_02082f08`, which walks the callback table. |
| `func_0207e768` | The entire routine is BX LR. An explicit return preserves the no-op called at 0x0207c480. |
| `func_0207e7a0` | Called with `(slot, first, second)` from `func_0207e76c`: stores `first` at +0x20 and `second` at +0x1c, then returns 1. |
| `func_0207e7b0` | Forwards to `func_0207ae14` before the slot writes in `func_0207d9ac`. |
| `func_0207e7bc` | Forwards to `func_0207ae20` after the same caller sets the active byte. |
| `func_0207e7c8` | Forwards a state pointer to `func_02082788`. A zero result makes `func_0207e6ec` bypass its ten-slot scan. |
| `func_0207e7d4` | Thunk at 0x0207e7d4 that tail-calls the lock stub `func_0207ae2c`. |
| `func_0207e7e0` | Thunk at 0x0207e7e0 that tail-calls the unlock stub `func_0207ae30`. |
| `func_0207ed58` | Same lock/scan/unlock shape as `func_0207e6d8`, but the guarded scan is the four-slot `func_0207ed6c`. |
| `func_0207f020` | Saves the object in r4, calls `func_0207f044` inside the `func_0207ae2c`/`func_0207ae30` lock, and returns its result after unlock. |
| `func_0207f044` | Returns the signed byte at +0x01 (LDRSB); for a null object it reports `data_02146018` through `func_0207c1e0` and returns -1. |
| `func_0207f068` | Same lock-wrapper shape around `func_0207f08c`, returning its result after unlock. |
| `func_0207f214` | Saves object and value in r5/r4 and forwards both to `func_0207f238` inside the direct lock pair. |
| `func_0207f288` | Same lock-wrapper shape around `func_0207f2ac`, returning its result after unlock. |
| `func_0207f2ac` | Returns the signed halfword at +0x40 (LDRSH); for a null object it reports `data_02146124` and returns 0. |
| `func_0207f2d0` | STRB writes the low eight bits of the argument at work offset +0xa9. |
| `func_0207f2f4` | Loads the address of `data_0217347c` and publishes the argument word to +0x28 and +0x2c. |
| `func_0207f308` | Calls the lock stub `func_0207ae2c`, then `func_0207f31c`, then the unlock stub `func_0207ae30`. |
| `func_0207f404` | Saves object and value in r5/r4 and forwards both to `func_0207f428` inside the direct lock pair. |
| `func_0207dddc` | Saves the signed byte returned by `func_0207de00` in r4 across the unlock call. |
| `func_0207de88` | Locks around `func_0207deac` and preserves its return word in r4 through unlock. |
| `func_0207dfdc` | Saves both slot and value across lock acquisition and forwards them to `func_0207e000` for the +0x34 store. |
| `func_0207eb70` | Passes 1, buffer and byte count to `func_0207e820`, which aligns the buffer to 64 bytes. Returns zero on failure. |
| `func_0207eb90` | Loads the callback at `data_0217347c` +0x30 and calls it with the original work pointer if installed. |
| `func_0207ebb0` | Brackets `func_0207ebcc(work)` with the direct lock and unlock calls at 0x0207ae2c and 0x0207ae30. |
| `func_0207efa0` | Uses the same direct lock pair around `func_0207efbc(work)`, preserving work in r4. |
| `func_0207f2d8` | Guards both shared stores at +0x28 and +0x2c by calling `func_0207f2f4(value)` under the direct lock. |
| `func_0207dc38` | Returns at once for a null slot (MOVS/POPEQ). Otherwise calls `func_0207df3c` and `func_0207dd6c`, clears byte +0x00, then calls `func_020119c0(slot, 0, 100)` (the 3-argument fill used elsewhere as `(dst, value, size)`). |
| `func_0207dd3c` | Calls `func_0207ded8(slot)`, then inside `func_0207e7b0`/`func_0207e7bc` writes 1 to +0x4a when the LDRSB byte at +0x4d equals 1, and clears +0x49. |
| `func_0207deac` | Inside `func_0207e7b0`/`func_0207e7bc`, calls `func_0207de4c(slot)` and stores the pool word 0x000fffff at +0x60. Returns 1 to `func_0207de88`. |
| `func_0207dfa4` | Keeps slot, first and second in r6/r5/r4 and forwards them to `func_0207dfd0` under `func_0207e7d4`/`func_0207e7e0`. |
| `func_0207e76c` | Same three-argument lock wrapper around `func_0207e7a0`. Its result is kept in r4 across unlock and then returned. |
| `func_0207e7ec` | Forwards `(count, buffer, bytes)` to `func_0207e820` inside the direct lock pair `func_0207ae2c`/`func_0207ae30` and returns its pointer. |
| `func_0207eb44` | Forwards `(buffer, bytes)` to `func_0207eb70` inside the direct lock pair and returns its pointer. |
| `func_0207f0c8` | Forwards three arguments to `func_0207f0f4` inside the direct lock pair, with no return value (r0 is not preserved). |
| `func_0207dc68` | Locks around `func_0207dcb4`. The two stack words form a 64-bit byte count that the callee rounds up to blocks of 2048. |
| `func_0207dd88` | Calls `func_0207df3c` and `func_0207dd20`, then services work through `func_0207c3cc` until bytes +0x4d and +0x4a both clear. A nonzero `data_02172a58` enables a delay of 1 per iteration. |
| `func_0207de4c` | Clears progress words and byte +2, sets +1 to 3 for zero blocks or 2 otherwise, and sets +0x4b to 1. |
| `func_0207def4` | Inside the guard, state bytes (2, 1) cause +0x4c to be set and +0x4b to clear if equal to 1. Other states set +1 to 1. |
| `func_0207df58` | Calls `func_0207ded8` and uses the same service and delay loop as `func_0207dd88` until +1 equals 1 and the word at +0x28 is zero. |
| `func_0207ed6c` | Walks four 0xc4-byte records at `data_02172a78`, calling `func_0207ebcc` for each whose first byte equals 1. |
| `func_0207f08c` | Reports a null object and returns -1. Returns zero for signed states below 2 and otherwise queries the provider at +4 via `func_0207d7a0`. |
| `func_0207f238` | Reports a null object. Otherwise stores the halfword at +0x40 and passes its signed value to `func_020839fc` on the object at +0xc, adding the provider adjustment only when +0xa9 equals 1. |
| `func_0207dcb4` | Inside `func_0207e7b0`/`func_0207e7bc`, stores the third word at +0xc, the 64-bit byte count at +0x10, the count rounded up to 2048-byte blocks at +0x18 (signed 64-bit division through the runtime label at 0x0201efe4), the first two words at +0x54/+0x58, and sets +0x49 to 1. |
| `func_0207e6ec` | Returns when `func_0207e7c8(data_02173080)` is zero. Otherwise calls `func_0207e420` for each of ten 100-byte slots at `data_02173094` whose first byte is 1, then clears the word at `data_0217307c` + 4. |
| `func_0207eda4` | Calls vtable slot +0x14 on each of the signed-byte +3 count of streams at +0x18, passes the value to `func_0207c9c0` on the provider at +4, stores it at +0x14, calls `func_0207c9f8`, and resets state fields (+1 = 1, +0x8c = 0x7fffffff, +0x90 = -1, +0xa0 = `data_02172a64`). State 4 calls `func_0207f404(work, 0)`. A nonzero +0x74 goes to `func_0208d62c`. |
| `func_0207ee64` | Configures the slot at +8: window from halfwords +0x3e/+0x3c shifted by 11, value `data_02145f3c`, zero words, then `func_0207ded8`/`func_0207dd20`. Next it calls `func_0207dc68` with the three words and the stack argument times 2048 as a 64-bit count, then `func_0207de88`, and restarts through `func_0207eda4(work, +0x10)`. |
| `func_0207ef20` | Under `func_0207ae14`/`func_0207ae20`, sends 0 to `func_0208399c`/`func_020839a8` on +0xc and stops the provider via `func_0207ca10`. In state 2 it detaches the stream at +0x14 and calls its vtable slot +0xc. It passes a nonzero +0x74 to `func_0208d630`, then clears +0x14, +1 and +0xa8. |
| `func_0207efbc` | A null handle is reported via `data_02145ff0`. Otherwise it calls `func_0207dd20` on a nonzero +8. In state 4 it passes +0x94 to `func_0208d66c` and calls stream vtable slot +0x14. It finishes with `func_0207ef20`. |
| `func_0207f31c` | Re-entry guard on the phase word `data_0217347c` +0x24, set under `func_0207ae14`/`func_0207ae20`. Calls the optional hooks +0x18(+0x14), `func_0207d6c4`, the four-record `func_020806a0` scan of `data_02172a78` (phase 2), hook +0x08(+0x04) (phase 3), `func_020839d8`, hook +0x00(+0x1c), then sets phase 0 and calls hook +0x10(+0x0c). |
| `func_0207f428` | A null handle is reported via `data_02146150`. Reads the position from stream vtable slot +0x24 (0 without a stream). Outside state 4, when +0x6c was 1 and the value is 0, it computes the window from `func_0207d800`/`func_0207d82c` rounded to 2048 bytes. It stores at +0xc0 the window start plus a whole multiple of the span (0 for an empty span), then stores the value at +0x6c. |
| `func_0207e028` | Advances a 100-byte slot: stage 1 flushes the pending chunk through provider vtable slots +0x20/+0x1c, adds the block count to +0x5c/+0x38, calls the optional +0x3c callback when +0x5c reaches +0x34, and switches to state 3 at the block limit or +0x60 threshold; stage 3 releases the chunk and applies the 0208316c / signed `data_0217307c`+0x10 retry check; stage 0 requests one chunk via 02082eb0 within the +0x18/+0x30/+0x34/+0x60 limits and reports +0x24/+0x28/+0x2c. |
| `func_0207e420` | Clears completed +0x4c/+0x4a flags, opens the configured source with 02082b08 (logging `data_02145ee4` on failure), sizes the block range from 02083054/02082f98 or 02082e00*2048, clamps the +0x10 byte count and +0x0c/+0x18 block range, resets progress with 0207de08, logs `data_02145f10` and sets state 4 when the handle reports status 3, clears +0x4b, and dispatches state-2 slots to func_0207e028. |
| `func_0207e820` | Allocates the first free 196-byte work record at `data_02172a78`, aligns the caller buffer to 64 bytes, partitions the count-dependent buffer and stream blocks, allocates the chunk/object/player/stream handles through 02080bd0/0207dbc0/0207c868/02083978, initialises the range and 0.85-scaled halfwords, clears the per-channel -128 sentinels and state fields, and marks the record active. |
| `func_0207ebcc` | Tears down a 196-byte work record: reports `data_02145fc8` for null, calls the +0x30 callback, stops the active player, releases the +0xc player, +0x4 provider, +0x8 slot, +0x94 handle, +0x10 object and per-channel streams at +0x18/+0x78/+0x80, releases +0x74, zeroes all 196 bytes and clears the active byte. |
| `func_0207f0f4` | Validates a 196-byte work record and channel index 0/1, clamps the value to [-15, 15] while preserving -128, obtains the provider adjustment through 0207d884 when +0xa9 is 1, computes the forwarded value from the `data_02172a60` flag or the 0207d7a0 format-2 fallback, stores the halfword at +0x42/+0x44 and forwards it to 02083a08 when the index is below the +0x03 channel count (otherwise logs `data_021460cc`). |
