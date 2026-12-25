#include "types.h"

extern void func_02082f08(void);
extern void func_0207ae14(void);
extern void func_0207ae20(void);
extern void func_0207ae2c(void);
extern void func_0207ae30(void);
extern u32 func_02082788(u32 *state);
extern void func_0207e6ec(void);
extern void func_0207ed6c(void);
extern void func_0207e75c(void);
extern void func_0207e7d4(void);
extern void func_0207e7e0(void);
extern u32 func_0207e7a0(void *self, u32 first, u32 second);
extern void func_0207dc38(void *slot);
extern void func_0207dd3c(void *slot);
extern void func_0207dd88(void *slot);
extern void func_0207def4(void *slot);
extern void func_0207df58(void *slot);
extern void func_0207f31c(void);
extern u8 data_0217347c[];
extern u32 data_0217307c[];

/** Run func_0207dc38 on the slot inside the shared lock (func_0207e7d4/func_0207e7e0). */
void func_0207dc1c(void *slot)
{
    func_0207e7d4();
    func_0207dc38(slot);
    func_0207e7e0();
}

/** Run func_0207dd3c on the slot inside the shared lock. */
void func_0207dd20(void *slot)
{
    func_0207e7d4();
    func_0207dd3c(slot);
    func_0207e7e0();
}

/** Run func_0207dd88 on the slot inside the shared lock. */
void func_0207dd6c(void *slot)
{
    func_0207e7d4();
    func_0207dd88(slot);
    func_0207e7e0();
}

/** Return the slot's second byte with the sign extension used by the guarded reader. */
s32 func_0207de00(const s8 *slot)
{
    return slot[1];
}

/** Store value at +0x5c, clamped to the limit word at +0x18, and return the stored value. */
s32 func_0207de34(void *slot, s32 value)
{
    FIELD(s32, slot, 0x5c) = value;
    if (value > FIELD(s32, slot, 0x18))
        FIELD(s32, slot, 0x5c) = FIELD(s32, slot, 0x18);
    return FIELD(s32, slot, 0x5c);
}

/** Run func_0207def4 on the slot inside the shared lock. */
void func_0207ded8(void *slot)
{
    func_0207e7d4();
    func_0207def4(slot);
    func_0207e7e0();
}

/** Run func_0207df58 on the slot inside the shared lock. */
void func_0207df3c(void *slot)
{
    func_0207e7d4();
    func_0207df58(slot);
    func_0207e7e0();
}

/** Store both words in the borrowed slot while func_0207dfa4 holds the guard. */
void func_0207dfd0(void *slot, u32 first, u32 second)
{
    FIELD(u32, slot, 0x3c) = first;
    FIELD(u32, slot, 0x40) = second;
}

/** Copy a positive value to +0x34, or fall back to the +0x18 field when negative. */
void func_0207e000(void *slot, s32 value)
{
    if (value < 0)
        value = FIELD(s32, slot, 0x18);
    FIELD(s32, slot, 0x34) = value;
}

/** Increment the counter word at data_0217307c + 0x14. */
void func_0207e010(void)
{
    data_0217307c[5]++;
}

/** Enter the guard, run the ten-slot callback scan, then release the guard. */
void func_0207e6d8(void)
{
    func_0207e7d4();
    func_0207e6ec();
    func_0207e7e0();
}

/** Enter the guard, dispatch the callback table walker, then release the guard. */
void func_0207e748(void)
{
    func_0207e7d4();
    func_0207e75c();
    func_0207e7e0();
}

/** Dispatch registered callbacks through the table walker in func_02082f08. */
void func_0207e75c(void)
{
    func_02082f08();
}

/** The original entry at 0207e768 returns immediately without changing state. */
void func_0207e768(void)
{
    return;
}

/** Store the two words in the slot and report success to the caller at 0207e76c. */
u32 func_0207e7a0(void *slot, u32 first, u32 second)
{
    FIELD(u32, slot, 0x20) = first;
    FIELD(u32, slot, 0x1c) = second;
    return 1;
}

/** Enter the guard used around slot initialization in func_0207d9ac. */
void func_0207e7b0(void)
{
    func_0207ae14();
}

/** Release the guard after func_0207d9ac publishes the initialized slot. */
void func_0207e7bc(void)
{
    func_0207ae20();
}

/** Pass the borrowed state to the hook dispatcher and return its slot-scan decision. */
u32 func_0207e7c8(u32 *state)
{
    return func_02082788(state);
}

/** Enter the shared lock through the no-op stub at 0207ae2c. */
void func_0207e7d4(void)
{
    func_0207ae2c();
}

/** Release the shared lock through the no-op stub at 0207ae30. */
void func_0207e7e0(void)
{
    func_0207ae30();
}

/** Enter the lock, run the four-slot callback scan, then release the lock. */
void func_0207ed58(void)
{
    func_0207ae2c();
    func_0207ed6c();
    func_0207ae30();
}

/** Update only the low byte of the supplied value at work offset 0xa9. */
void func_0207f2d0(void *work, u32 value)
{
    FIELD(u8, work, 0xa9) = (u8)value;
}

/** Publish the same value into the two words at +0x28 and +0x2c of data_0217347c. */
void func_0207f2f4(u32 value)
{
    FIELD(u32, data_0217347c, 0x28) = value;
    FIELD(u32, data_0217347c, 0x2c) = value;
}

/** Run func_0207f31c between the lock stub func_0207ae2c and unlock stub func_0207ae30. */
void func_0207f308(void)
{
    func_0207ae2c();
    func_0207f31c();
    func_0207ae30();
}
