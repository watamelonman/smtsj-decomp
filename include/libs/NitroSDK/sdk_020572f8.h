#ifndef SDK_020572F8_H
#define SDK_020572F8_H

#include "types.h"

/** Stores the low byte of value in the per-frame display state byte at +0x12 of
 * 0x0215f05c. Callers pass 0, 4, 6 or -1; the value is not range checked. */
void func_02057524(u32 value);

/** Resets the display state byte changed by func_02057524 to 0xff. */
void func_02057534(void);

/** Stores value in the 32-bit field at +0x9c of record index in the 184-byte record
 * array at 0x02168524. The index is caller-checked; this function does not clamp it. */
void func_02057660(s32 index, u32 value);

/** Copies the 48 bytes at +0x54 of the record selected by func_020576e8 into
 * destination. Both pointers must be valid; the size is fixed. */
void func_02057748(void *destination);

/** Returns the base address of the display state at 0x02168b24. */
u8 *func_02057dc0(void);

/** Writes the four words to the display-state fields at +4, +8, +12 and +16. */
void func_02057dcc(u32 a, u32 b, u32 c, u32 d);

/** Fills the four display-state words at +4 through +16 with the same value; callers
 * use it as the matching reset for func_02057dcc. */
void func_02057ddc(u32 value);

/** Clamps value to 31 and stores it in the display-state byte at +0x55. Callers use
 * 31 for a full-range reset and 1..30 for scaled values. */
void func_02057e18(u32 value);

#endif
