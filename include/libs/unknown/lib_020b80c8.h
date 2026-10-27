#ifndef LIBS_UNKNOWN_LIB_020B80C8_H
#define LIBS_UNKNOWN_LIB_020B80C8_H

#include "types.h"

/* Growth-curve helpers used by the status and battle screens. Levels are
 * 1-based table indices; 99 is the level cap and has no requirement. */
u32 func_020b80c8(s32 level);
u32 func_020b80f8(u16 curve, s32 level);
u32 func_020b8144(u16 curve, s32 level);
u32 func_020b8154(u16 curve, s32 level, s32 target_level);
s32 func_020b819c(s32 start, u32 *remaining);
s32 func_020b81e0(u16 curve, s32 start, u32 *remaining);
u32 func_020b8240(s32 index, s32 level);

/** Record for `index` in the 14-byte-per-entry table; entry 0 when the index
 * is out of range. The returned bytes are borrowed from the resource. */
u8 *func_020b8628(u32 index);

#endif
