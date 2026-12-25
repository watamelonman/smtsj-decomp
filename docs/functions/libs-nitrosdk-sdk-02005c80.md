# NitroSDK thread, emulator and spin-lock helpers (0x02005c80)

Four of the eight card functions match the original ARM instructions at **100%**
in objdiff using mwccarm 2.0/sp1p5. Four functions stay on the hard list: three
are CP15-only bodies and one is a hand-written tail-call thunk with a fixed
scratch register. They continue to link from the delinked object, and the
original `func_` symbols are retained for objdiff and linking. This TU remains
linked from the delink until a human marks it `complete`.

## Public source evidence

The implementations correspond to the public NitroSDK sources at
[ntrtwl/NitroSDK revision eaae40f](https://github.com/ntrtwl/NitroSDK), the
dependency pinned by pret/pokeplatinum:

- `libraries/os/src/os_spinLock.c`: `OS_ReadOwnerOfLockWord`,
  `OS_UnLockCartridge`.
- `libraries/os/src/os_thread.c`: `OS_GetThreadPriority`,
  `OS_SetThreadDestructor`.
- `libraries/os/src/os_emulator.c`: `OS_IsRunOnEmulator` (final-ROM branch).
- `libraries/os/src/os_cache.c`: `DC_InvalidateAll`.
- `libraries/os/src/os_protectionRegion.c`: `OS_SetProtectionRegion1` and
  `OS_SetProtectionRegion2`.

The matching bodies also agree with their neighbours: the `OS_SetThreadPriority`
body immediately before `func_020065f4` reads and writes the same +0x70 priority
field, and the exit path at `func_02006394` reads the +0xb4 destructor field that
`func_02006764` stores. The final-ROM `OS_GetConsoleType` next to
`func_02006880` writes `0x82000001`, exactly
`OS_CONSOLE_NITRO | OS_CONSOLE_DEV_CARD | OS_CONSOLE_SIZE_4MB`, which fixes the
`SDK_FINALROM` interpretation of the constant-zero emulator probe.

`OSLockWord` and the borrowed `Unk05c80_Thread` prefix view live in
`include/libs/NitroSDK/sdk_02005c80.h`. The thread storage and lock words are
owned by the OS subsystem; these helpers only read or write the observed fields.

## Function entries

| Original symbol | SDK equivalent | Contract and behavior | Match |
| --- | --- | --- | --- |
| `func_02005d64` | `OS_ReadOwnerOfLockWord` | Returns the halfword owner tag at lock word +4. Callers own the lock storage. | 100% (8 bytes) |
| `func_020065f4` | `OS_GetThreadPriority` | Returns the 32-bit priority field at thread +0x70. | 100% (8 bytes) |
| `func_02006764` | `OS_SetThreadDestructor` | Stores the optional destructor callback at thread +0xb4; the callback later receives the thread argument. | 100% (8 bytes) |
| `func_02006880` | `OS_IsRunOnEmulator` | Final-ROM variant: returns FALSE without probing hardware. | 100% (8 bytes) |
| `func_02005ca0` | `OS_UnLockCartridge` | Tail thunk to `OS_UnlockCartridge` (the public source spells the deprecated symbol with a capital L). | hard list |
| `func_02006bf0` | `DC_InvalidateAll` | Zeroes r0, writes CP15 c7,c6,0 to invalidate the entire data cache, then returns. | hard list |
| `func_02007220` | `OS_SetProtectionRegion1` | Writes the argument to CP15 c6,c1,0. | hard list |
| `func_02007228` | `OS_SetProtectionRegion2` | Writes the argument to CP15 c6,c2,0. | hard list |

## Validation

The card sets `tests_required = false`; the original object is the executable
reference. The match gate verifies the four compiled bodies, the checksum gate
verifies the linked image, and the anticheat and unit-test gates pass.

## Hard list

- `func_02006bf0` (`DC_InvalidateAll`): the target is `mov r0, #0 ; mcr p15, 0,
  r0, c7, c6, 0 ; bx lr`. The public source is an `asm void` body. mwccarm has
  no C-level CP15 write intrinsic, and inline assembly is forbidden, so no C
  body can emit the `mcr`.
- `func_02007220` (`OS_SetProtectionRegion1`) and `func_02007228`
  (`OS_SetProtectionRegion2`): both are single `mcr p15, 0, r0, c6, cN, 0`
  bodies plus `bx lr` and are `asm void` in the public source. Same limitation
  as above.
- `func_02005ca0` (`OS_UnLockCartridge`): the public source is a hand-written
  `asm s32` thunk that loads the target address into **r1** and branches through
  it (`ldr r1, [pc] ; bx r1`). A C tail call compiles to `ldr ip, [pc] ; bx ip`
  (`e59fc000` / `e12fff1c`) on this toolchain; the target uses
  `e59f1000` / `e12fff11`. No C construct changed the scratch register, and the
  original assembly cannot be reproduced without inline assembly. The function
  remains linked from the delink.
