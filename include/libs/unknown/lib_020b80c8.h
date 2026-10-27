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

/** 12-byte growth base read from a curve record. The five weights at +2 are
 * the per-stat growth chances; hpRate/mpRate scale the max HP/MP terms and
 * hpBase/mpBase are their offsets. */
typedef struct GrowthBase {
    u8 hpRate;          /* +0x00: percent of Vi*3 added to max HP */
    u8 mpRate;          /* +0x01: percent of Ma*2 added to max MP */
    u8 weights[5];      /* +0x02..0x06: per-stat growth weights */
    u8 pad_0007;
    u16 hpBase;         /* +0x08 */
    u16 mpBase;         /* +0x0a */
} GrowthBase;

/** Max HP/MP followed by the five signed stats they are derived from. The
 * level-up helpers receive this block at the record base or at +0x08. */
typedef struct StatBlock {
    s16 hp;             /* +0x00 */
    s16 mp;             /* +0x02 */
    s8 stats[5];        /* +0x04..0x08 */
} StatBlock;

/** Area-layout record used by func_020b8374: base block at +0, current stat
 * block at +0x0a, saved copy at +0x18, limits at +0x1e and the level byte at
 * +0x38. The same layout is the Area struct in src/game/unit_02097514.c. */
typedef struct UnitGrowthRecord {
    StatBlock base;     /* +0x00, includes the +0x09 pad */
    s16 current[2];     /* +0x0a */
    s8 values[5];       /* +0x0e..0x12 */
    u8 pad_0013;
    s16 zero[2];        /* +0x14 */
    s8 saved[5];        /* +0x18..0x1c */
    u8 pad_001d;
    s16 limit[2];       /* +0x1e and +0x20 */
    u8 pad_0022[2];
    u32 exp;            /* +0x24 */
    u16 ids[6];         /* +0x28..0x32 */
    u16 unk_0034;       /* +0x34: cleared after a level-up */
    u16 id;             /* +0x36 */
    u8 level;           /* +0x38: capped at 99 */
    u8 unk_0039;        /* +0x39: incremented per level-up */
} UnitGrowthRecord;

/** Work-area layout used by func_020b8298/func_020b8660: the stat block starts
 * at +0x08, the level-like counter is at +0x6e and the curve index at +0x6f. */
typedef struct UnitWorkRecord {
    u8 pad_0000[8];
    StatBlock stats;    /* +0x08 */
    s16 current[2];     /* +0x12 */
    u8 pad_0016[6];
    s16 limit[2];       /* +0x1c and +0x1e */
    u32 unk_0020;       /* +0x20 */
    u8 pad_0024[0x12];
    u16 id;             /* +0x36 */
    u8 pad_0038[0x34];
    u16 unk_006c;       /* +0x6c */
    u8 count;           /* +0x6e: capped at 99 */
    u8 index;           /* +0x6f: curve record index (0..4) */
} UnitWorkRecord;

/** Applies up to `levels` level-ups to an area work record, stopping at 99. */
void func_020b8298(UnitWorkRecord *work, s8 levels);
/** Applies up to `levels` level-ups to a unit growth record, stopping at 99. */
void func_020b8374(UnitGrowthRecord *record, s32 levels);
/** Resets the active area work record to curve `index` (clamped to 0..4). */
void func_020b8660(u32 index);
/** Expands curve record `index` into the 12-byte growth base. */
void func_020b875c(GrowthBase *out, u32 index);
/** Expands unit resource `id` into the 12-byte growth base. */
void func_020b8804(GrowthBase *out, u16 id);
/** Raises one weighted stat; returns its index or 5 when none is eligible. */
u32 func_020b88ac(StatBlock *block, GrowthBase base, u32 unk);
/** Writes the block's capped max HP/MP from `level` and the growth base. */
void func_020b89c4(u32 level, StatBlock *block, GrowthBase data);

#endif
