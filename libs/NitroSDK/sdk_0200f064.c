#include "libs/NitroSDK/sdk_0200f064.h"

/* Word shared by the getter/setter pair below; only whole-word access is observed. */
extern u32 data_02154340;
/* Word returned by func_02010534; only a whole-word read is observed. */
extern u32 data_02154c20;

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
