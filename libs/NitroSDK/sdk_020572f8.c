#include "libs/NitroSDK/sdk_020572f8.h"

/** Display state shared with sdk_02058370.c; +0x12 is the byte written by
 * func_02057524 and is reset to 0xff by func_02057534. */
extern u8 data_0215f05c[];

/** Base of the 184-byte records written by func_02057660 and read by
 * func_020576e8. */
extern u8 data_02168524[];

/** Display state returned by func_02057dc0; the four words at +4..+16 are the
 * rectangle set by func_02057dcc/func_02057ddc, while +0x54 and +0x55 are the
 * byte fields read and written by the neighbouring display helpers. */
extern u8 data_02168b24[];

/** Fixed-size 48-byte copy: source is read, destination is written. */
extern void func_020087f8(void *source, void *destination);
/** Returns the display record selected by the current display state. */
extern u8 *func_020576e8(void);

/** Stores a mode byte in the display state; callers pass 0, 4, 6 and 0xff. */
void func_02057524(u32 value)
{
    data_0215f05c[18] = value;
}

/** Tail-calls func_02057524 with all bits set, so the display mode becomes 0xff. */
void func_02057534(void)
{
    func_02057524(0xffffffff);
}

/** Sets the +0x9c word of one 184-byte display record; index is not bounds checked. */
void func_02057660(s32 index, u32 value)
{
    *(u32 *)(data_02168524 + index * 184 + 156) = value;
}

/** Copies the 48-byte block at +0x54 of the current record to destination. */
void func_02057748(void *destination)
{
    u8 *entry;

    entry = func_020576e8();
    func_020087f8(entry + 84, destination);
}

/** Returns the display state block at 0x02168b24. */
u8 *func_02057dc0(void)
{
    return data_02168b24;
}

/** Sets the four-word rectangle +4..+16 of the display state in argument order. */
void func_02057dcc(u32 a, u32 b, u32 c, u32 d)
{
    *(u32 *)(data_02168b24 + 4) = a;
    *(u32 *)(data_02168b24 + 8) = b;
    *(u32 *)(data_02168b24 + 12) = c;
    *(u32 *)(data_02168b24 + 16) = d;
}

/** Resets the four-word rectangle +4..+16 of the display state to the same value.
 * The original stores the highest field first; the order is preserved so the stores
 * stay separate. */
void func_02057ddc(u32 value)
{
    *(u32 *)(data_02168b24 + 16) = value;
    *(u32 *)(data_02168b24 + 12) = value;
    *(u32 *)(data_02168b24 + 8) = value;
    *(u32 *)(data_02168b24 + 4) = value;
}

/** Saturates a display parameter at 31 and stores it in the state byte at +0x55;
 * callers reset to 31 and scale animation values to 1..30. */
void func_02057e18(u32 value)
{
    if (value > 31) {
        value = 31;
    }
    data_02168b24[85] = value;
}
