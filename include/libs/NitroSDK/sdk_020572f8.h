#ifndef SDK_020572F8_H
#define SDK_020572F8_H

#include "types.h"

/** Stores the low byte of value in the per-frame display state byte at +0x12 of
 * 0x0215f05c. Callers pass 0, 4, 6 or -1; the value is not range checked. */
void func_02057524(u32 value);

/** Resets the display state byte changed by func_02057524 to 0xff. */
void func_02057534(void);

/** Stores two caller words in the +0xa4 and +0xa8 fields of the 184-byte record at
 * 0x02168524 selected by index, and clears the signed selection byte at +0x11 of
 * 0x0215f05c when it equals index. The index is not bounds checked. */
void func_020575f0(s32 index, u32 first, u32 second);

/** Same as func_020575f0 but writes the +0xac and +0xb0 fields of the record. */
void func_02057628(s32 index, u32 first, u32 second);

/** Stores value in the 32-bit field at +0x9c of record index in the 184-byte record
 * array at 0x02168524. The index is caller-checked; this function does not clamp it. */
void func_02057660(s32 index, u32 value);

/** Copies the 48 bytes at +0x54 of the record selected by func_020576e8 into
 * destination. Both pointers must be valid; the size is fixed. */
void func_02057748(void *destination);

/** Packs b, g, r, a (in that byte order) into the 32-bit entry at
 * 0x02168b04[index]; the index is not bounds checked. */
void func_020577c0(u32 index, u32 b, u32 g, u32 r, u8 a);

/** Disables fog through func_020041b8 when value is zero; other values do nothing. */
void func_02057830(u32 value);

/** Writes the 0x60030000 command and a display-state word to 0x040004a8/0x040004a4. */
void func_0205789c(void);

/** Resets word 0, bytes +0x54 and +0x55 and the rectangle of the display state, then
 * calls the neighbouring display reset func_02058090. */
void func_02057d94(void);

/** Returns the base address of the display state at 0x02168b24. */
u8 *func_02057dc0(void);

/** Writes the four words to the display-state fields at +4, +8, +12 and +16. */
void func_02057dcc(u32 a, u32 b, u32 c, u32 d);

/** Fills the four display-state words at +4 through +16 with the same value; callers
 * use it as the matching reset for func_02057dcc. */
void func_02057ddc(u32 value);

/** Resets the four display-state words at +4 through +16 to all ones. */
void func_02057df8(void);

/** Clamps value to 31 and stores it in the display-state byte at +0x55. Callers use
 * 31 for a full-range reset and 1..30 for scaled values. */
void func_02057e18(u32 value);

/** Clamps value to 63, stores it in the display-state byte at +0x54 and marks the
 * clamped index in the byte table at 0x02168b38. */
void func_02057e30(u32 value);

/** Builds the projection and view matrix for the caller-owned 184-byte record and
 * forwards its +0x9c/+0xa0 word pair. The record is borrowed for the call. */
void func_02057354(void *record);

/** Rebuilds the default perspective projection from the provider-owned parameter
 * block unless the display state already selected mode two. */
void func_02057408(void);

/** Selects the 184-byte record at index as the camera, optionally copying its
 * 48-byte block at +0x24 to destination, and records mode three with the index. */
void func_02057544(s32 index, void *destination);

/** Converts x and y to Q12 through the selected record's signed scale pair at
 * +0xb4/+0xb6 and stores the results in that record. */
void func_02057678(s32 index, s32 x, s32 y);

/** Returns the camera record selected by the display mode. The returned storage
 * remains owned by the display provider. */
u8 *func_020576e8(void);

/** Writes display-control mode and the RGB555 colors and endpoint halfwords of
 * count twenty-byte entries to the display ports. The entries are caller-owned. */
void func_020578d8(const u8 *entries, s32 count);

/** Clears the flag table, the two state words and the eight twelve-byte entries
 * of the display state at 0x02168b24. */
void func_02058090(void);

/** Draw quads from count aligned 20-byte records with Q12 positions and UVs.
 * Uniform color mode reads the first record even for an empty draw. */
void func_0205798c(const u8 *entries, s32 count, s32 perVertex);

/** Draw a pixel rectangle with the current corner colors and layer depth. */
void func_02057b50(s32 x, s32 y, s32 width, s32 height, s32 mode);

/** Select range 0..7 for ID allocation. A negative index restores the global flags. */
void func_02057eb8(s32 index);

/** Claim the lowest free ID from 0..63. Exhaustion also returns 63 and increments
 * the pool's overflow counter without changing the selected ID. */
u32 func_02057fd8(void);

#endif
