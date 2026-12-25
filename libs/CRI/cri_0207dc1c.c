#include "types.h"

extern void func_02082f08(void);
extern void func_0207ae14(void);
extern void func_0207ae20(void);
extern u32 func_02082788(u32 *state);

/** Return the slot's second byte with the sign extension used by the guarded reader. */
s32 func_0207de00(const s8 *slot)
{
    return slot[1];
}

/** Store both words in the borrowed slot while func_0207dfa4 holds the guard. */
void func_0207dfd0(void *slot, u32 first, u32 second)
{
    FIELD(u32, slot, 0x3c) = first;
    FIELD(u32, slot, 0x40) = second;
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

/** Update only the low byte of the supplied value at work offset 0xa9. */
void func_0207f2d0(void *work, u32 value)
{
    FIELD(u8, work, 0xa9) = (u8)value;
}
