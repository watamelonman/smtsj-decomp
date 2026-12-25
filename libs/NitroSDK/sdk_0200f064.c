#include "libs/NitroSDK/sdk_0200f064.h"

/* Word shared by the getter/setter pair below; only whole-word access is observed. */
extern u32 data_02154340;
/* Word returned by func_02010534; only a whole-word read is observed. */
extern u32 data_02154c20;

/* Card-provider status words reached through the state's first pointer. The
 * getters below read only +0/+4/+0x18/+0x1c, so the record stays neutral. */
typedef struct Unk0200f064Link {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
} Unk0200f064Link;

/* Shared card-provider state at data_021543c0: the first word points at the
 * status record, and +0x114 holds the busy/status flags (bit 2 tested by
 * func_0200f344 and func_0200f2f8). */
typedef struct Unk0200f064State {
    Unk0200f064Link *link;
    u8 pad_04[0x110];
    u32 flags;
} Unk0200f064State;

extern Unk0200f064State data_021543c0;

/* Same-unit provider calls used by the wrappers below. */
extern void func_02007e94(void);
extern int func_02005cfc(u32 lockId);

/* Returns the word stored at data_02154340 (paired with the setter func_0200f2e8). */
u32 func_0200f2c0(void)
{
    return data_02154340;
}

/* Stores value into data_02154340 (paired with the getter func_0200f2c0). */
void func_0200f2e8(u32 value)
{
    data_02154340 = value;
}

/* Forwards lockId to func_0200f0a0 with target 2. */
void func_0200f3c8(u32 lockId)
{
    func_0200f0a0(lockId, 2);
}

/* Tail call to func_0200f2f8 (waits until the shared busy flag clears, returns result == 0). */
int func_0200fbd0(void)
{
    return func_0200f2f8();
}

/* Tail call to func_0200f344 (returns whether the shared busy flag is clear). */
int func_0200fbdc(void)
{
    return func_0200f344();
}

/* Second tail call to func_0200f2f8 at a different entry point. */
int func_020102c4(void)
{
    return func_0200f2f8();
}

/* Returns the address of the accessor routine func_0200ff84. */
Unk0200f064Accessor func_020102d0(void)
{
    return func_0200ff84;
}

/* Returns the word stored at data_02154c20. */
u32 func_02010534(void)
{
    return data_02154c20;
}

/* Returns the status word at +0 of the record pointed to by the shared state. */
u32 func_0200f37c(void)
{
    return data_021543c0.link->field_00;
}

/* Returns the provider status at +4 of the shared status record; callers test
 * its low byte for device type 1 or 2. */
u32 func_0200fa5c(void)
{
    return data_021543c0.link->field_04;
}

/* Returns the capacity word at +0x18 of the shared status record. */
u32 func_0200fa70(void)
{
    return data_021543c0.link->field_18;
}

/* Returns the word at +0x1c of the shared status record. */
u32 func_0200fa84(void)
{
    return data_021543c0.link->field_1c;
}

/* Returns 1 while bit 2 of the shared flags at +0x114 is clear (not busy). */
int func_0200f344(void)
{
    return (data_021543c0.flags & 4) == 0;
}

/* Returns 1 when any shared flag bit at +0x114 is set. */
int func_0200f360(void)
{
    return data_021543c0.flags != 0;
}

/* Terminates through func_02007e94 when the shared word is still zero. */
void func_0200f2d0(void)
{
    if (func_0200f2c0() == 0) {
        func_02007e94();
    }
}

/* Takes the shared lock for lockId with target 1, then forwards lockId to
 * func_02005cfc and returns its result. */
int func_0200f390(u32 lockId)
{
    func_0200f0a0(lockId, 1);
    return func_02005cfc(lockId);
}
