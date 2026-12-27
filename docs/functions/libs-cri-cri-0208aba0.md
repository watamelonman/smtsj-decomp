# CRI unit 0208aba0

This translation unit reconstructs eight tiny CRI helper entry points from the
delinked ARM instructions in `libs/CRI/cri_0208aba0.c`. The repository and the
known public CRI/ADX Nintendo DS middleware reconstructions were searched first;
no matching public source was established, so the implementations follow the
original instruction evidence and keep the neutral `func_` symbols. The unit
stays linked from the delink until a human marks it `complete` in
`config/arm9/delinks.txt`.

The functions touch two borrowed views, both declared in
`include/libs/CRI/cri_0208aba0.h`:

- `Cri0208aba0State` is the process-wide CRI state at `data_02148da8`. Only the
  pointer at +0x10 is observed here; caller `func_0208ae44` forwards it to the
  voice work-area routines in `cri_0208d1fc.c`.
- `Cri0208aba0Entry` is the 0xe0-byte provider entry allocated by
  `func_0208b4a0`. This unit reads its state flag at +0x58 and signed state byte
  at +0x94, and writes the three words at +0xb0/+0xb4/+0xb8.

| Function | Bytes | Instruction evidence and contract |
| --- | ---: | --- |
| `func_0208ae78` | 4 | `bx lr`: empty lock bracket called before provider work by every wrapper in this unit. It has no state effect in this build. |
| `func_0208ae7c` | 4 | `bx lr`: empty unlock counterpart of `func_0208ae78`, called after the wrapped provider work. |
| `func_0208b418` | 8 | `ldr r0,[r0,#0x10]; bx lr`: returns the voice work-area pointer from the process-wide state. Caller `func_0208ae44` passes the result to `func_0208d2fc`; `func_0208af40` tests the same field before releasing it through `func_0208d2d8`/`func_0208d244`. |
| `func_0208b8ec` | 8 | `ldr r0,[r0,#0x58]; bx lr`: returns the provider ready flag. `func_0208b4fc` sets it to 1 after setup and `func_0208b868` clears it; caller `func_0208d330` treats zero as inactive. |
| `func_0208bac0` | 8 | `ldrsb r0,[r0,#0x94]; bx lr`: returns the signed provider state byte; caller `func_0208d330` compares it with 2. |
| `func_0208bb38` | 8 | `str r1,[r0,#0xb0]; bx lr`: stores the caller's word in the first provider setter field. Wrapper `func_0208ac88` supplies an integer converted from a float. |
| `func_0208bb40` | 8 | `str r1,[r0,#0xb4]; bx lr`: stores the caller's word in the second provider setter field; wrapper `func_0208acb8` supplies the same float-derived integer form. |
| `func_0208bb48` | 8 | `str r1,[r0,#0xb8]; bx lr`: stores the caller's word in the third provider setter field; wrapper `func_0208ace8` supplies the third float-derived integer of the block. |

Every function only reads or writes caller/provider-owned storage; none
allocates memory or takes ownership.

## M2-T945: five setters/getters and three tail-call thunks

The public CRI/ADX Nintendo DS reconstructions (the CRI progress inventories
linked from `libs-cri-cri-0208a978.md`) were searched again for these entry
points; no matching public source was found, so the neutral `func_` symbols
stay. Types follow only what the instructions and the call sites in this
delinked unit prove:

- `Cri0208aba0Entry` gained the byte flag at +0xac and the two words at
  +0xbc/+0xc0.
- `Cri0208aba0Record` is a new borrowed prefix view for the two record
  accessors. In M2-T945 only its signed byte at +0 and its word at +0x1c were
  observed; later cards added more fields (see the M2-T953 layout list below).
  Whether every caller passes the same record type is not established.
- The second register of `func_0208abf8`/`func_0208ac1c` and
  `func_0208ac58`/`func_0208ac7c` was first modelled as an opaque pointer. M2-T953
  showed it is a plain `s32` (the ACSSND_Pause flag and the ACSSND_SetOutVol
  volume), matching the `s32` its callers in `cri_02079238.c` pass.

The thunks are `-interworking` tail calls, which mwccarm emits as
`ldr ip,[pc]; bx ip` with the callee address as the literal, exactly as the
original does. All callees (`func_0208b8f4`, `func_0208b944`, `func_0208b9ac`)
are now defined in this unit (M2-T952, M2-T953).

| Function | Bytes | Instruction evidence and contract |
| --- | ---: | --- |
| `func_0208bb50` | 8 | `str r1,[r0,#0xbc]; bx lr`: stores the caller's word in the fourth provider setter field. No `bl` to this address exists in ARM9 `.text`, so it is only reachable indirectly; it is typed like `func_0208bb38`. |
| `func_0208bb58` | 8 | `str r1,[r0,#0xc0]; bx lr`: stores the caller's word in the fifth provider setter field, also without a direct call site. |
| `func_0208c41c` | 8 | `strb r1,[r0,#0xac]; bx lr`: stores the low byte of the caller's flag. Callers `func_0208c1b4`, `func_0208c268`, `func_0208c39c` and `func_0208c6c0` load 1 or 0 into r1 first (`mov r1,#1` at 0208c270/0208c3ac, `mov r1,#0` at 0208c6b4), so the parameter stays a full word and only the store is narrow. |
| `func_0208c828` | 8 | `ldrsb r0,[r0]; bx lr`: returns the signed record byte. Callers compare it with 0 (0208baa8, 0208c77c, 0208c8f4, 0208d44c, 0208d4d8), with 1 (0208c578) and use `movs` on it, so the load is signed. |
| `func_0208c830` | 8 | `ldr r0,[r0,#0x1c]; bx lr`: returns the record word. The callers at 0208c6f0/0208c734 multiply it by a count and add it to a base offset, and 0208d560/0208d588 scale it the same way, so it is a plain signed word. |
| `func_0208abc4` | 12 | `ldr ip,[pc,#0x0]; bx ip` with literal 0208b8f4: interworking tail call forwarding r0/r1 unchanged. Only caller is the wrapper `func_0208aba0`, which brackets it with `func_0208ae78`/`func_0208ae7c`. |
| `func_0208abec` | 12 | `ldr ip,[pc,#0x0]; bx ip` with literal 0208b944: tail call forwarding r0. Only caller is the wrapper `func_0208abd0`, which passes the entry alone. |
| `func_0208ac1c` | 12 | `ldr ip,[pc,#0x0]; bx ip` with literal 0208b9ac: tail call forwarding r0/r1. Only caller is the wrapper `func_0208abf8`. |

## M2-T946: eight provider-forwarding thunks

The same public CRI/ADX Nintendo DS reconstructions were checked for these entry
points; no matching public source names them, so the neutral `func_` symbols
stay. Each function is an `-interworking` tail call, which mwccarm emits as
`ldr ip,[pc]; bx ip` with the callee address as the literal, exactly like the
original. The callees `func_0208ba58` and `func_0208bac8` are now defined in this
unit (M2-T952, M2-T953) and `func_0208bb60` is still supplied by the delink; the five setters are defined earlier in this unit.

| Function | Bytes | Instruction evidence and contract |
| --- | ---: | --- |
| `func_0208ac4c` | 12 | `ldr ip,[pc,#0x0]; bx ip` with literal 0208ba58: forwards the entry to the provider status query and returns its result. Only caller is wrapper `func_0208ac28`, which forwards r0 back to its caller. |
| `func_0208ac7c` | 12 | `ldr ip,[pc,#0x0]; bx ip` with literal 0208bac8: forwards the entry and the argument block unchanged. Only caller is wrapper `func_0208ac58`. |
| `func_0208acac` | 12 | literal 0208bb38: forwards the entry and value to the first provider setter, `func_0208bb38`. Only caller is wrapper `func_0208ac88`. |
| `func_0208acdc` | 12 | literal 0208bb40: forwards the entry and value to the second provider setter, `func_0208bb40`. Only caller is wrapper `func_0208acb8`. |
| `func_0208ad0c` | 12 | literal 0208bb48: forwards the entry and value to the third provider setter, `func_0208bb48`. Only caller is wrapper `func_0208ace8`. |
| `func_0208ad3c` | 12 | literal 0208bb50: forwards the entry and value to the fourth provider setter, `func_0208bb50`. Only caller is wrapper `func_0208ad18`. |
| `func_0208ad6c` | 12 | literal 0208bb58: forwards the entry and value to the fifth provider setter, `func_0208bb58`. Only caller is wrapper `func_0208ad48`. |
| `func_0208ad94` | 12 | literal 0208bb60: forwards the entry to `func_0208bb60` and returns void. Only caller is wrapper `func_0208ad78`. |

## M2-T947: provider query thunks, lock/unlock thunks and record setters

The same public CRI/ADX Nintendo DS reconstructions were checked for these
entry points; no matching public source names them, so the neutral `func_`
symbols stay. The tail-call targets (`func_0208bc08`, `func_0208bc98`,
`func_0208bcfc`, `func_02082200`, `func_02082210`, `func_0207c1e0`) are still
supplied by the delink or by other units. `func_0207c1e0` is already declared
as `void func_0207c1e0(const char *message)` in `cri_0207adc4.c`, and
`func_0208b494` is declared with the same signature in `cri_0208cf94.c` and
`cri_0208d1fc.c`.

| Function | Bytes | Instruction evidence and contract |
| --- | ---: | --- |
| `func_0208adbc` | 12 | `ldr ip,[pc,#0x0]; bx ip` with literal 0208bc08: forwards the entry to the provider query and returns void. Only caller is wrapper `func_0208ada0`. |
| `func_0208adf4` | 12 | literal 0208bc98: forwards the entry and an index and returns the provider query result. Only caller is wrapper `func_0208adc8`, which forwards r0 back to its caller. |
| `func_0208ae24` | 12 | literal 0208bcfc: forwards the entry and returns the provider query result. Only caller is wrapper `func_0208ae00`. |
| `func_0208ae60` | 12 | literal 02082200: no-argument lock thunk. The provider sets its own argument to 3 before tail-calling 0208211c, so the thunk takes none; callers bracket provider work with it. |
| `func_0208ae6c` | 12 | literal 02082210: no-argument unlock counterpart of `func_0208ae60`; the provider sets its own argument to 3 before tail-calling 02082168. |
| `func_0208b494` | 12 | literal 0207c1e0: forwards a message pointer to the CRI error logger. Callers load a message literal into r0 first; the logger treats null as its default message. |
| `func_0208bdb0` | 16 | `mov r1,#0; str r1,[r0,#0xcc]; str r1,[r0,#0xd0]; bx lr`: clears the two provider counters. Caller `func_0208b46c` runs it after the ready-flag and state-byte checks, before restarting the voice work area. |
| `func_0208ca00` | 16 | `str r1,[r0,#0x2c]; str r2,[r0,#0x30]; str r3,[r0,#0x34]; bx lr`: stores a callback triple. Every call site (0208c1b4, 0208c260, 0208c39c) passes `func_0208c7b0` as the handler, the provider entry as the context and a small mode word (0..5) as the last argument, so `Cri0208aba0Callback` names those three words. |

## M2-T948: provider predicates, wrappers, total/record setters and a second
## callback triple

The same public CRI/ADX Nintendo DS reconstructions were checked for these
entry points; no matching public source names them, so the neutral `func_`
symbols stay. Types follow only what the instructions and the call sites in
this delinked unit prove:

- `Cri0208aba0Entry` gained the word at +0x74 (read by `func_0208b458`).
  `func_0208be60`, which initialises the whole entry, zeroes it.
- `Cri0208aba0Record` gained the word at +0x20 (the sampled length derived by
  `func_0208c838` from the caller's word at +0x1c).
- `Cri0208aba0Callback` gained the second callback triple at +0x38/+0x3c/+0x40,
  which is exactly 12 bytes after the first triple at +0x2c.

| Function | Bytes | Instruction evidence and contract |
| --- | ---: | --- |
| `func_0208ca10` | 16 | `str r1,[r0,#0x38]; str r2,[r0,#0x3c]; str r3,[r0,#0x40]; bx lr`: stores the second callback triple. All four call sites of `func_0208ca00` (0208c230, 0208c310, 0208c354, 0208c3ec in `func_0208c1b4`/`func_0208c260`/`func_0208c39c`) call this one right after with `func_0208c7b0` in r1, the same context in r2 and a second mode word (3, 4 or 5) in r3. |
| `func_0208ae30` | 20 | `push {r3,lr}; bl func_0208ae78; bl func_0208ae44; bl func_0208ae7c; pop {r3,pc}`: releases the voice work area between the empty lock pair. Only caller 020794dc in `func_02079388` runs it while shutting CRI down. |
| `func_0208b458` | 20 | `ldr r0,[r0,#0x74]; cmp r0,#0; movgt r0,#1; movle r0,#0; bx lr`: returns `field > 0`. Callers `func_0208ae80`, `func_0208afe8`, `func_0208b31c` and `func_0208b398` bail out when it is false. |
| `func_0208b4e8` | 20 | `push {r3,lr}; cmp r0,#0; popeq {r3,pc}; bl func_0208be60; pop {r3,pc}`: null-checked `func_0208be60`, i.e. returns the entry to its initial empty state. Caller `func_0208b0c4` runs it on a slot pointer it then clears. |
| `func_0208c814` | 20 | `push {r3,lr}; cmp r0,#0; popeq {r3,pc}; bl func_0208ca20; pop {r3,pc}`: null-checked record reset through `func_0208ca20`, which clears byte 0 and the words at +0x04..+0x28 of the same `Cri0208aba0Record`. Callers 0208b8a4 (`func_0208b868`) and 0208d2ec (`func_0208d2d8`) reset a detached record. |
| `func_0208bd98` | 24 | `ldr r3,[r0,#0xcc]; mov r2,#1; add r1,r3,r1; str r1,[r0,#0xcc]; str r2,[r0,#0xd0]`: adds the caller's word to the running total and marks it updated. Caller `func_0208b398` passes the record length from `func_0208d318`; `func_0208bdb0` clears both words. |
| `func_0208c838` | 24 | `push {r4,lr}; mov r4,r0; str r1,[r4,#0x1c]; bl func_0208cd30; str r0,[r4,#0x20]; pop {r4,pc}`: stores the caller's length, then the sampled count that `func_0208cd30(record, value)` derives from it (it reads the record mode byte at +0x18). Callers pass -960 (`func_0208c1b4`) or the record's +0x24 word (`func_0208c850`, `func_0208c8c8`, `func_0208c8ec`). |
| `func_0208abd0` | 28 | `push {r4,lr}; mov r4,r0; bl func_0208ae78; mov r0,r4; bl func_0208abec; bl func_0208ae7c; pop {r4,pc}`: starts provider playback inside the empty lock pair. Only caller 02079b3c in `func_02079af0` loads the entry from `[data_021490bc]` first. |

`func_0208ae44` (28 bytes) is not one of the card's entry points, but it is now
also implemented in this unit: `func_0208ae30` calls it, and objdiff reports a
`DIFF_ARG_MISMATCH` on that `bl` while the callee is still an undefined asm
symbol of the same target unit (the blind spot noted in
`tools/hand/README.md`). The C form is `ldr r0,[pc] (data_02148da8);
ldr r0,[r0]; bl func_0208b418; bl func_0208d2fc`, i.e. it clears the voice work
area's +0x4c word. Matching it in the same unit removes the argument mismatch
and leaves `func_0208ae30` at 100%.

## M2-T949: provider wrappers, a null-checked dispatch and the shared release
## helper

The same public CRI/ADX Nintendo DS reconstructions were checked for these
entry points; no matching public source names them, so the neutral `func_`
symbols stay. Three wrappers forward a provider entry point between the empty
`func_0208ae78`/`func_0208ae7c` lock pair, exactly like the wrappers matched in
the earlier sections. The entry gains its handler pointer at +0xdc, typed as
`Cri0208aba0Handler` (context plus second argument) because `func_0208c7b0`
loads it and calls it with r0/r1 unchanged.

| Function | Bytes | Instruction evidence and contract |
| --- | ---: | --- |
| `func_0208aba0` | 36 | `push {r3,r4,r5,lr}; mov r5,r0; mov r4,r1; bl func_0208ae78; mov r0,r5; mov r1,r4; bl func_0208abc4; bl func_0208ae7c; pop {r3,r4,r5,pc}`: starts playback with the caller's argument block inside the lock pair. Only caller 02079ae0. |
| `func_0208abf8` | 36 | Same shape as `func_0208aba0` but tail-calls `func_0208ac1c`; only caller 02079ba0. |
| `func_0208ac28` | 36 | `push {r4,lr}; mov r4,r0; bl func_0208ae78; mov r0,r4; bl func_0208ac4c; mov r4,r0; bl func_0208ae7c; mov r0,r4; pop {r4,pc}`: returns the provider query result, which stays in r4 across the unlock. Only caller 02079a28. |
| `func_0208ac58` | 36 | Same shape as `func_0208aba0` but tail-calls `func_0208ac7c` with the argument block; only caller 02079c60. |
| `func_0208ad78` | 28 | `push {r4,lr}; mov r4,r0; bl func_0208ae78; mov r0,r4; bl func_0208ad94; bl func_0208ae7c; pop {r4,pc}`: runs the provider release on the entry; only caller 0207985c. |
| `func_0208ada0` | 28 | Same shape as `func_0208ad78` but tail-calls the query `func_0208adbc`; only caller 02079980. |
| `func_0208c7b0` | 28 | `push {r3,lr}; cmp r0,#0; ldrne r2,[r0,#220]; cmpne r2,#0; popeq {r3,pc}; blx r2; pop {r3,pc}`: invokes the entry's +0xdc handler only when both the entry and the handler are non-null, forwarding r0/r1 unchanged. Every `func_0208ca00`/`func_0208ca10` call site stores this address as the handler. |
| `func_0208ae44` | 28 | Already implemented under M2-T948 because `func_0208ae30` calls it: `push {r3,lr}; ldr r0,[pc,#12] (data_02148da8); ldr r0,[r0]; bl func_0208b418; bl func_0208d2fc; pop {r3,pc}` releases the voice work area held by the process-wide state. |

## M2-T950: five setter wrappers, a query wrapper, a record reset and the
## per-frame restart callback

The same public CRI/ADX Nintendo DS reconstructions were checked for these
entry points; no matching public source names them, so the neutral `func_`
symbols stay. Types follow only what the instructions and the call sites in
this delinked unit prove:

- `Cri0208aba0Record` gained the word at +0x24 (the length `func_0208c8c8`
  feeds back into `func_0208c838`) and the second callback triple at
  +0x38/+0x3c/+0x40 that `func_0208cf68` dispatches. This is the same object
  that `func_0208c8ec` passes to `func_0208cf68`, so the record and the callback
  record are overlapping borrowed views of one provider-owned object.
- `func_0208b31c` is now defined in this unit (M2-T953) with the entry view
  its instructions dereference. `func_0208cf68` is now matched in
  this unit under M2-T951.

The five setter wrappers repeat the `func_0208aba0` shape: save both incoming
registers, take the empty lock, forward through the matching `func_0208acac`
family thunk, unlock and return. `func_0208ae00` repeats the `func_0208ac28`
shape and keeps the query result live across the unlock.

| Function | Bytes | Instruction evidence and contract |
| --- | ---: | --- |
| `func_0208ac88` | 36 | `push {r3,r4,r5,lr}; mov r5,r0; mov r4,r1; bl func_0208ae78; mov r0,r5; mov r1,r4; bl func_0208acac; bl func_0208ae7c; pop {r3,r4,r5,pc}`: stores a value through the first provider setter inside the lock pair. Callers `func_02079670` (16) and `func_02079c7c` (float-derived frame count). |
| `func_0208acb8` | 36 | Same shape as `func_0208ac88` but tail-calls `func_0208acdc`; callers `func_02079670` (0) and `func_02079c7c` (float-derived frame count). |
| `func_0208ace8` | 36 | Same shape but tail-calls `func_0208ad0c`; caller `func_02079670` (0). |
| `func_0208ad18` | 36 | Same shape but tail-calls `func_0208ad3c`; caller `func_02079670` (0). |
| `func_0208ad48` | 36 | Same shape but tail-calls `func_0208ad6c`; caller `func_02079670` (0). |
| `func_0208ae00` | 36 | `push {r4,lr}; mov r4,r0; bl func_0208ae78; mov r0,r4; bl func_0208ae24; mov r4,r0; bl func_0208ae7c; mov r0,r4; pop {r4,pc}`: returns the provider query result across the unlock. Caller `func_02079670` uses it as the loop bound over the provider's entries. |
| `func_0208c8c8` | 36 | `push {r4,lr}; mov r4,r0; ldr r1,[r4,#36]; bl func_0208c838; mov r1,#0; mov r0,r4; strb r1,[r4]; bl func_0208cf68; pop {r4,pc}`: re-samples the record from its +0x24 length, clears the status byte and dispatches the +0x38 callback. Callers `func_0208c260` and `func_0208c5f8`. |
| `func_0208b46c` | 40 | `push {r4,lr}; movs r4,r0; moveq r0,#0; popeq {r4,pc}; bl func_0208ae78; mov r0,r4; bl func_0208b31c; bl func_0208ae7c; mov r0,#0; pop {r4,pc}`: null-checked per-frame restart between the lock pair, always returning 0. `func_0208ae80` installs it as the callback passed to `func_02082464`. |

## M2-T951: provider lifecycle, dispatch, pause/count queries and slot removal

The same public CRI/ADX Nintendo DS reconstructions were checked for these entry
points; no matching public source names them, so the neutral `func_` symbols
stay. Types follow only what the instructions and the call sites in this
delinked unit prove:

- `Cri0208aba0Entry` now exposes the four-slot pointer table at +0x00, the seven
  words +0x74..+0x8c cleared by `func_0208b420`, and the pause state/value pair
  +0x9c/+0xa8 read by `func_0208bcfc`. The old opaque prefix was split at the
  same offsets; every previously matched accessor keeps its offset.
- `Cri0208aba0Record` now also exposes the first callback triple at
  +0x2c/+0x30/+0x34 that `func_0208cf3c` dispatches, matching the second triple
  already used by `func_0208cf68`.
- `Cri0208aba0Object`/`Cri0208aba0ObjectVtable` are borrowed views of the slot
  object reached through entry +0x08 and its method table; only the call at
  vtable +0x24 is observed.

The four diagnostic strings (`data_02148f00`, `data_02148f34`,
`data_02149114`, `data_02149298`) are the ROM's own `ACSSND_*` messages. The
error paths reference those existing symbols so the original `R_ARM_ABS32`
literals are reproduced without adding new `.rodata`.

| Function | Bytes | Instruction evidence and contract |
| --- | ---: | --- |
| `func_0208adc8` | 44 | `push {r3,r4,r5,lr}; mov r5,r0; mov r4,r1; bl func_0208ae78; mov r0,r5; mov r1,r4; bl func_0208adf4; mov r4,r0; bl func_0208ae7c; mov r0,r4; pop {r3,r4,r5,pc}`: runs the index query between the empty lock pair and keeps the result across the unlock. Only caller 020798b0. |
| `func_0208cf3c` | 44 | `push {r3,lr}; mov r1,r0; ldr r2,[r1,#44]; cmp r2,#0; moveq r0,#0; popeq; ldr r0,[r1,#48]; ldr r1,[r1,#52]; blx r2; mov r0,#1; pop`: dispatches the first callback triple and returns 1 when it ran, 0 when the handler is null. Caller 0208c92c. |
| `func_0208cf68` | 44 | Same shape as `func_0208cf3c` but loads +0x38/+0x3c/+0x40: dispatches the second callback triple. Callers 0208c8e4 (`func_0208c8c8`) and 0208c9f4 (`func_0208c8ec`). |
| `func_0208b420` | 56 | `mov r2,#0; mov r1,r2; str r1,[r0,r2,lsl #2]; add r2,r2,#1; cmp r2,#4; blt` then seven `str r1,[r0,#0x74..#0x8c]`: clears the four slot pointers and the seven state words. Caller 0208aea4 in `func_0208ae80`. |
| `func_0208ba20` | 56 | Tests +0x58; a zero logs `data_02149114` and returns 4, otherwise loads the slot object at +0x08, its vtable at +0, and calls the method at vtable +0x24 with the object in r0. Caller 0208d3a4. |
| `func_0208bcfc` | 56 | Tests +0x58; a zero logs `data_02149298` and returns 0, otherwise returns 0 when +0x9c equals 1 and the word at +0xa8 otherwise (`moveq r0,#0; ldrne r0,[r0,#0xa8]`). Caller is the `func_0208ae24` thunk. |
| `func_0208b0c4` | 72 | `push {r4,r5,r6,lr}; movs r5,r1; mov r6,r0; popeq`: null-checked slot removal. It tears down the entry through `func_0208b868`, scans the owner's four slots, calls `func_0208b4e8` on the matching slot value and clears that slot. Callers 0208af8c, 0208b070 and 0208b0ac. |
| `func_0208b4a0` | 72 | `push {r4,lr}; movs r4,r0; bne`; null logs `data_02148f00` and returns 0; `cmp r1,#224; bcs`; too-small logs `data_02148f34` and returns 0; otherwise `bl func_0208be60; mov r0,r4; pop`: initialises one 0xe0-byte work slice and returns it. Caller 0208b034 in `func_0208afe8`. |

## M2-T952: StartFname/Stop/stat bodies, the ACSFDR create and two helpers

The same public CRI/ADX Nintendo DS reconstructions were checked for these entry
points; no matching public source names them, so the neutral `func_` symbols
stay. The purposes come from the ROM's own error strings, referenced through the
existing global symbols:

- `data_02149088` = "E2003052810 ACSSND_StartFname : Not initialized."
- `data_021490bc` = "E2003052901 ACSSND_Stop : Not initialized."
- `data_02149148` = "E2003060200 ACSSND_GetStat : Not initialized."
- `data_02149268` = "E2003052906 ACSSND_GetAdxt : Not initialized."
- `data_021492cc` = "E2003052909 ACSSND_GetAixp : Not initialized."
- `data_0214935c` / `data_02149390` = the two ACSFDR_Create work-pointer and
  work-size messages.

Types follow only what the instructions and the call sites prove:

- `Cri0208aba0Slot` is a new borrowed view of the two 12-byte play slots at
  entry +0x18: `func_0208be60` clears exactly two of them, `func_0208b4fc`
  stores the play object at +0 and the ACSFDR record at +0x08, `func_0208b944`
  passes the element address to `func_0208c260` (which reads +0x08), and
  `func_0208ba58`/`func_0208c758` read the +0x08 record. In M2-T952 the word at
  +0x04 was not touched; M2-T953 showed it is the signed slot state
  (`func_0208c39c` sets 3, `func_0208bac8` compares with 1) and that +0x05 is
  copied from `func_0208c39c`'s fourth argument.
- `Cri0208aba0StartArgs` is the 40-byte block at +0x30: `func_0208b8f4` clears
  +0x30 and copies the file name into the 0x100-byte buffer pointed at by +0x34,
  then hands the block to `func_0208bf54`. `func_0208be60` clears all 40 bytes.
- `Cri0208aba0ObjectVtable` gained the methods at +0x28 (called by
  `func_0208b944`/`func_0208ba58`, results compared with 0 and 3) and +0x40
  (called by `func_0208bc98`/`func_0208bd34`, result forwarded as the provider
  context that `func_02087f20`/`func_02088040` consume).
- Entry +0x10/+0x14 are the current/previous play-slot indices used by
  `func_0208c4c4`, `func_0208b4fc`, `func_0208b944`, `func_0208ba58` and
  `func_0208bf54`. `func_0208ae80` stores the ACSVHL work pointer in the same
  +0x10 word and `func_0208b31c` reads it back as that pointer, so the original
  uses one word for two purposes; the overlap is recorded as DEC-548 and this
  unit names the field neutrally.

| Function | Bytes | Instruction evidence and contract |
| --- | ---: | --- |
| `func_0208b8f4` | 80 | `push {r4,lr}`; zero +0x58 logs `data_02149088` and returns; otherwise `str r0,[r4,#0x30]`, then `func_0208d69c(entry+0x34 word, 256, incoming r1, 256)` and `func_0208bf54(entry, entry+0x30)`. The string copy tail-calls `func_020151fc`. |
| `func_0208b944` | 104 | `push {r4,lr}`; zero +0x58 logs `data_021490bc` and returns; otherwise it calls the +0x08 object's vtable method at +0x28 and returns when it reports 0, else brackets `func_0208c260(entry, entry+0x18+12*+0x10, 0, 2)` with `func_0208ae60`/`func_0208ae6c`. |
| `func_0208ba58` | 104 | `push {r3,r4,r5,lr}`; zero +0x58 logs `data_02149148` and returns 4; otherwise the +0x08 object's +0x28 method yields the status, and a status of 3 becomes 2 when the current slot's +0x08 record reports a nonzero byte through `func_0208c828`. |
| `func_0208bc98` | 100 | `push {r3,lr}`; zero +0x58 logs `data_02149268` and returns 0; +0x9c == 1 returns 0; a negative index or one at/above +0xa8 returns 0; otherwise forwards `entry->unk_000[index]`'s vtable method at +0x40. |
| `func_0208bd34` | 100 | Same shape as `func_0208bc98` but returns 0 when +0x9c is 0 (`cmp r2,#0`) and logs `data_021492cc`, the AIXP counterpart. |
| `func_0208c758` | 88 | Walks the slots while the +0xa8 count is positive, calls `func_0208c828` on each +0x18+12*i+8 record and stops at the first nonzero byte; returns 1 exactly when the loop reached the count. Caller 0208c68c then invokes the +0xdc handler with mode 6. |
| `func_0208c7cc` | 72 | `push {r4,lr}; movs r4,r0`: null logs `data_0214935c` and returns 0; a size below 0x44 logs `data_02149390` and returns 0; otherwise `func_0208ca20` clears the record and the same pointer is returned. `func_0208d258` stores it as the ACSFDR handle. |
| `func_0208cab8` | 72 | `push {r3,r4,r5,r6,r7,lr}`: a divisor that is not positive returns the fixed `0x00316938` word (`ldrle r0,[pc,#40]; pople`); otherwise returns `(func_0208cd30(record,to) - func_0208cd30(record,from)) / divisor` through `_s32_div_f`. Caller `func_0208c850` passes +0x1c as `from` and its own third argument as the divisor. |

`func_0208adc8` and `func_0208adf4` now return the provider context as `void *`
because `func_0208bc98`'s result is handed to `func_02087f20` as its context;
the instruction stream is unchanged. `func_0208aba0`/`func_0208abc4` take the
file name as `const char *` because `func_0208b8f4` forwards that register to
the string copy.

## M2-T953: owner update, entry teardown, pause/volume and slot re-arm

`func_0208b9ac` and `func_0208bac8` are the bodies of ACSSND_Pause and
ACSSND_SetOutVol: their not-initialised paths log `data_021490e8`
("E2003052902 ACSSND_Pause : Not initialized.") and `data_02149178`
("E2003052903 ACSSND_SetOutVol : Not initialized."). The linker names stay
the neutral `func_` symbols. The functions are defined at the end of the file
(`func_0208c39c` before its caller `func_0208bac8`); with the callee after the
caller, objdiff scored `func_0208bac8` at 99.82%.

| Function | Bytes | Instruction evidence and contract |
| --- | ---: | --- |
| `func_0208b31c` | 124 | Returns unless `func_0208b458(owner)`; calls the +0x80 hook with +0x84; if `func_0208d308(+0x10)` is nonzero runs `func_0208d330(+0x10)`; calls `func_0208b398(owner, slot)` for each non-null pointer in the four-slot table; calls the +0x88 hook with +0x8c. +0x10 is the ACSVHL work here (DEC-548). |
| `func_0208b398` | 128 | Returns unless the owner is active and `func_0208b8ec(entry)` is nonzero; `func_0208bdb0(entry)`; when the owner's work reports nonzero through `func_0208d308` and `func_0208d310` and `func_0208bac0(entry) == 1`, adds `func_0208d318(work)` with `func_0208bd98`; always ends with `func_0208bdc0(entry)`. |
| `func_0208b868` | 132 | Returns unless +0x58 or +0x5c is 1 (`cmp; ldrne; cmpne; popne`); clears both, then for each of the +0xa8 slots resets the +0x08 record through `func_0208c814` and, for a non-null table object, calls its vtable +0x04 method and, when +0x9c is 0, `func_0208cfdc` on it. |
| `func_0208b9ac` | 116 | ACSSND_Pause. Calls each slot object's vtable +0x20 method with the flag between `func_0208ae60`/`func_0208ae6c`, then stores the flag at +0x68. |
| `func_0208bac8` | 112 | ACSSND_SetOutVol. Stores the volume at +0xc4; when the current slot's signed byte +4 is not 1, calls `func_0208c39c(entry, slot, 0, 0, volume)` (volume passed on the stack). |
| `func_0208c39c` | 128 | `func_0208c41c(entry, 1)`; `func_0208c850(slot record, stack arg, +0xb8, r2, +0xc0)`; installs `func_0208c7b0`/entry with modes 2 and 5 through `func_0208ca00`/`func_0208ca10`; stores 3 at slot +4 and the r3 byte at slot +5. |
| `func_0208c4c4` | 132 | Between the lock pair: only the vtable +0x20 call (argument 0) on the +0x08 object is guarded by `+0x68 == 0 && +0x6c == 1`; the index advance (+0x14 = +0x10, increment of +0x10 wrapping at +0xa8, refresh of the +0x0c/+0x08 object pointers) runs every time. |
| `func_0208c850` | 120 | Saves record +0x24 into +0x28, stores the new start, sets +0x04 to `func_0208cab8(record, +0x1c, start, divisor)`, stores the two trailing values at +0x10/+0x14 and clears +0x08/+0x0c. If the divisor or +0x10 value is positive it sets state byte 1; otherwise state 2 and `func_0208c838(record, start)`. |

Layout additions in `include/libs/CRI/cri_0208aba0.h`: slot +4/+5 bytes,
entry +0x5c/+0x68/+0x6c/+0xc4 words, the +0x80..+0x8c hook/context pairs,
vtable methods +0x04 and +0x20, and record words +0x04..+0x14 and +0x28.

## M2-T954: owner finish, AHX attach/detach, record reset and slot dispatch

The same public CRI/ADX Nintendo DS reconstructions were checked for these
entry points; no matching public source names them, so the neutral `func_`
symbols stay. Four of them are named by the ROM's own error strings, referenced
through the existing global symbols:

- `data_02148e24` = "E2003090800 ACSSVR_Finish : Too many Finish was called."
- `data_021491a8` / `data_021491d8` = the two ACSSND_AttachAhx messages
- `data_02149208` / `data_02149238` = the two ACSSND_DetachAhx messages
- `data_021492fc` = "E2003052915 ACSSND_ApplyAllVol : Not initialized."

Types follow only what the instructions and the call sites prove:

- `Cri0208aba0Entry` gained +0x74/+0x78 (the AHX buffer bases, which are the
  ACSSVR reference count and setup flag on the process-wide state; DEC-549),
  +0x8c (the `unk_088` hook argument, also the AHX sub-block count), +0x9c
  (AHX mode), +0xa0 (AHX availability), +0xc8 (the AHX offset table) and
  +0xcc/+0xd0 (the AHX position and its dirty word).
- `Cri0208aba0ObjectVtable` gained the command methods +0x08..+0x18, the
  +0x1c method used by slot command 2 and the +0x2c/+0x34 position methods.
- `Cri0208aba0StartArgs` now names the +0x38..+0x54 argument pairs that
  `func_0208c0fc` forwards.
- `Cri0208aba0Record` gained the +0x18 mode byte that `func_0208cd30` reads
  and that `func_0208ca20` clears.

| Function | Bytes | Instruction evidence and contract |
| --- | ---: | --- |
| `func_0208af40` | 168 | ACSSVR_Finish. `ldr r0,[r4,#0x78]; cmp r0,#0; ldreq r0,[r4,#0x74]; subeq r0,r0,#1; streq r0,[r4,#0x74]` decrements the reference count unless the setup flag is set; a negative count logs `data_02148e24` and returns; `ldrne r0,[r4,#0x78]; cmpne r0,#1; popne` returns while the count is nonzero and the flag is not 1. It then removes the four slot entries with `func_0208b0c4`, releases the +0x10 voice work with `func_0208d2d8`/`func_0208d244`, reports (2,4) and (5,+0x7c) through `func_020823b4`, flushes with `func_0207c644` and clears +0x78. Only caller `func_0208aab0` passes the process-wide state. |
| `func_0208bb60` | 168 | ACSSND_AttachAhx. A zero +0x58 ready flag logs `data_021491a8`, a zero +0xa0 AHX word logs `data_021491d8`, both return. Per slot it passes the object from `func_0208bd34` (+0x9c == 1) or `func_0208bc98` to `func_02087f20` with the +0x74 base advanced by 0x1800 per slot. The AHX query result is discarded on that path, exactly as the original does (DEC-550). |
| `func_0208bc08` | 144 | ACSSND_DetachAhx. Same two guards with `data_02149208`/`data_02149238`; per slot it passes the object from `func_0208bd34` or `func_0208bc98` to `func_02088040`. The AHX query result is discarded on that path (DEC-550). |
| `func_0208bdc0` | 160 | ACSSND_ApplyAllVol. A zero +0x58 logs `data_021492fc` and returns. Otherwise, between `func_0208ae60`/`func_0208ae6c`, it runs `func_0208c548` when the +0xac byte flag is 1, updates every slot whose +4 state byte is nonzero (or every slot when +0xd0 is 1) through `func_0208c6c0`, then finishes with `func_0208c5f8`. |
| `func_0208c0fc` | 184 | Dispatches the +0x30 start block: `ldr r1,[lr]; cmp r1,#4; addls pc,pc,r1,lsl #2` selects the +0x08 (mode 0, argument +0x04), +0x0c (mode 1, +0x04/+0x20/+0x24), +0x10 (mode 2, +0x08/+0x0c), +0x14 (mode 3, +0x10/+0x14) or +0x18 (mode 4, +0x18/+0x1c) method of the entry's +0x08 play object. Modes above 4 do nothing. |
| `func_0208c1b4` | 172 | Arms one play slot: `func_0208c41c(entry,1)`, the +0x08 object's +0x20 method with 1, +0x6c = 1, `func_0208c838(record,-960)`, `func_0208c850(record,+0xc4,+0xb4,value,+0xc0)`, the `func_0208c7b0`/entry callback triples with modes 1 and 4, then slot +4 = 2 and slot +5 = the caller's mode. |
| `func_0208c424` | 160 | Switches on the signed slot command byte +5 (`cmp r1,#3; addls pc,pc,r1,lsl #2`). Command 1 starts the slot through `func_0208c1b4` with the +0xbc-+0xb0 headroom and mode 0 inside the lock pair, then `func_0208c6c0` and `func_0208c0fc`. Command 2 calls the object's +0x1c method, command 3 its +0x20 method with 1. |
| `func_0208c548` | 176 | Per-frame restart: a +0x68 pause value of 1 returns; with +0x6c == 1 and the current slot record not reporting state 1 through `func_0208c828`, the +0x08 object's +0x28 status must be 2 (otherwise return), then its +0x20 method gets 0 and +0x6c is cleared. Finally every slot whose +4 state byte is nonzero is reset through `func_0208c8ec`. |
| `func_0208c5f8` | 200 | Per-frame slot pass: a +0xac byte flag other than 1 returns. For every slot it resets the record through `func_0208c8c8` when the +0x00 table object reports status 3, and when the record state is 0 while the slot's +4 byte is nonzero it clears +4 and runs `func_0208c424`. When `func_0208c758` reports 1 the +0xdc handler is called with mode 6 and `func_0208c41c` clears the flag. |
| `func_0208c6c0` | 152 | Advances a slot position. In AHX mode (+0x9c == 1) it walks the +0x8c sub-blocks, calling the object's +0x34 method with the index and `func_0208c830(record) + table[i] + +0xcc`; otherwise the +0x2c method receives `func_0208c830(record) + +0xcc`. |
| `func_0208ca20` | 152 | ACSFDR record reset: zeroes byte 0, the words +0x04..+0x14, byte +0x18, stores the original -960 at +0x1c/+0x24/+0x28, clears +0x20 and clears the 24-byte callback area +0x2c..+0x43 with 24 `strb` (DEC-551). Callers `func_0208c7cc` and `func_0208c814`. |

`func_0208c0fc`, `func_0208c1b4`, `func_0208c424`, `func_0208c548`,
`func_0208c5f8` and `func_0208c6c0` are internal helpers: they have no ROM
error string and no public caller, so they keep the neutral names. They are
defined in address order ahead of `func_0208c7b0` so the already matched
`func_0208bdc0`/`func_0208c5f8` callers keep their relocation shape.

## M2-T955: ACSSVR setup, sound creation, entry reset and slot steps

| Function | Size | Notes |
| --- | --- | --- |
| `func_0208ae80` | 192 | ACSSVR_Init body (string `data_02148df0` "E2003053001 ACSSVR_Init : Failed to initialize VHL."). First call resets the state, sets +0x78, registers server task `func_0208b46c` as "adxcs_exec_svr" (`data_02148de0`) via `func_02082464(2,4,...)`, builds the 0x60-byte ACSVHL work at +0x14 (pointer kept at +0x10); VHL failure logs, runs `func_0208af40` and returns 0. Each success increments the +0x74 reference count and returns 1. |
| `func_0208afe8` | 220 | ACSSVR_CreatSnd body (strings `data_02148e5c`/`data_02148e8c`/`data_02148ec8`: "Not initialized.", "Can't create sound any more.", "Failed to create sound."). Takes the first free of four owner slots, carves a 0xe0-byte entry with `func_0208b4a0`, passes the rest of the buffer to `func_0208b4fc`; failures release the entry with `func_0208b0c4` and return 0. The entry must be assigned as `entry = owner->unk_000[i] = f()` so the store uses r0. |
| `func_0208be60` | 244 | Entry reset: clears the slot table, both 12-byte play slots with explicit byte stores (the original has 12 `strb` per slot; a byte loop compiles to a real loop), the +0x30 and +0x80 40-byte blocks through `func_020119c0`, and every word to +0xdc; +0xb0 starts at 30 and +0xc0 at 60. Named the former `pad_060`/`pad_070`/`pad_0d4` gaps `unk_060`/`unk_064`/`unk_070`/`unk_0d4`/`unk_0d8` in the header. |
| `func_0208c260` | 316 | Slot start: sets +0xac, unpauses the current object and clears +0x6c when the slot object is current; if the object's +0x28 status is 2 and not paused, configures the record from -960 with +0xb0/+0xc0/value, otherwise with zeros plus `func_0208c8c8` and the object's +0x1c method. Callbacks modes 0/3, then state 1 and the mode byte. |
| `func_0208c8ec` | 276 | ACSFDR record step: frame counter +0x08 against delay +0x10; state 1 -> 2 fires `func_0208cf3c`; state 2 accumulates +0x04 into +0x20 clamped to 0..0x316938, recomputes +0x1c via `func_0208cb00`, and at the +0x24 target enters state 3; state 3 waits +0x14 frames, then state 0 and `func_0208cf68`. |

`func_0208c0fc`, `func_0208c548` and `func_0208c5f8` from this card's list
were already matched by M2-T954 (entries above). The ACSSVR strings would
support descriptive names for `func_0208ae80`/`func_0208afe8`, but renaming
needs a `config/arm9/symbols.txt` change, which is outside this card, so the
names are cited in the comments only.

## M2-T956: sound work size, playback and fades

| Function | Size | Notes |
| --- | --- | --- |
| `func_0208b10c` | 528 | Work-buffer size for `func_0208afe8` from the new 40-byte `Cri0208aba0Config` (header): 0xe0 entry + per-slot (16/12 header, rounded block area via `Cri0208aba0_BlockArea`, 68-byte record, optional 0x1800 AHX buffer), doubled for two slots, + 0x100 name buffer + 4 bytes per AHX sub-block. Match notes: `size`/`total` both start at 0 and `total += sizeof(entry)` (keeps `add r0,r3,#224`); the `+ 36U` inside the helper and `* sizeof(s16)` stop mwcc folding `36 + 10432` and `b*2500*2`; `total += size; total += 0x100;` as two statements. The state argument is unused. |
| `func_0208bf54` | 424 | Applies pending volume and queries object status through vtable offset 0x28. In two-slot mode the sign of the transition value selects which slot receives the delay. Releases the lock before dispatching the start request. |
| `func_0208cb00` | 560 | Converts a fade level to volume using the curve byte at record offset 0x18. Levels 0 and 3238200 map directly to -960 and 0. |
| `func_0208cd30` | 524 | Converts volume to the level used by the step calculation in `func_0208cab8`. Preserves single-precision rounding around the double-precision calls and clamps the result to 0 through 3238200. |

`func_0208afe8`'s second parameter and `func_0208b4fc`'s config parameter are
now typed `Cri0208aba0Config *` (was `s32`); method +0x00 of
`Cri0208aba0ObjectVtable` is now typed (the setup call in `func_0208b4fc`).

## Validation

Every function defined in this unit matches the delinked object byte for byte
and, with one objdiff-report exception noted below, reports 100% in objdiff.
The full build produces the original image under the checksum gate, the match
gate reports all C functions in changed files at 100%, all repository tests
pass, and the anticheat gate passes. The cards do not require new behavioral
tests: exact instruction matching verifies each implementation.

The one exception is the objdiff *report* score of `func_0208c1b4`
(99.88372%). Its instruction words and relocations are identical to the delink
object (`objdiff-cli diff` reports 100% for it, and `tools/hand/cmp.py`
compares every word and relocation successfully); only the progress report
drops 5% on one word. The same report artifact exists for one already matched
function outside this unit (`func_0200947c` in `sdk_020090c4.c`, 99.73684%),
and it does not affect the match gate, which reports every C function in the
changed file at 100%.

## Hard list

- `func_0208b4fc` (876 bytes) sets up the configured slots, records and
  optional buffers, then checks the consumed size. The inherited 98% draft
  used byte arithmetic for the slots. Indexing `entry->unk_018[i]` directly
  and advancing `used` by 12 before the setup call removed two extra adds.
  With `s32 args[3] = {0}` after the config copy, the instruction count and
  stack initialization matched. MWCC assigned r4 to the buffer offset, r5
  to the slot cursor and r6 to the index. The original uses r5, r6 and r4
  respectively. Signed and unsigned indices, explicit cursors, separate
  offsets and alternate loop forms did not resolve the allocation. Kept
  the delink implementation for a future decomp.me scratch.
