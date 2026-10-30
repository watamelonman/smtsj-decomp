/* Growth and level-up helpers reconstructed from the delinked ARM code at
 * 0x020b80c8..0x020b8ac8. They read the game's level tables through the
 * NitroSDK archive accessors func_020445d0/func_0204fde0/func_0204fe18 and
 * the growth records through func_020a1428/func_020b8628.
 * See docs/functions/libs-unknown-lib-020b80c8.md for the evidence. */
#include "libs/unknown/lib_020b80c8.h"

/* Archive/resource accessors owned by the neighbouring NitroSDK unit
 * (libs/NitroSDK/sdk_0204fce8.c). func_020445d0 returns the resource handle
 * for (resource id, sub-index); func_0204fde0 returns its data base;
 * func_0204fe18 returns its entry count. */
extern void *func_020445d0(u32 resource, u32 index);
extern void *func_0204fde0(void *resource);
extern u32 func_0204fe18(void *resource);

/* Loads one per-curve growth record into a caller-owned stack buffer and
 * returns it. The curve byte at +3 is the base level used by func_020b80f8;
 * func_020b8804 reads the rates, weights and base offsets from +0x14..+0x23.
 * Evidence: the func_02011810 load at 020a1428+0x58, the ldrb at
 * 020b80f8+0x3c and the offsets at 020b8804+0x28..0x78. */
extern u8 *func_020a1428(u16 curve);

/* Common libc-style block fill used by the record copies. */
extern void func_02008848(void *dst, s32 value, u32 size);
/* Inclusive random range used by the weighted stat draw. */
extern s32 func_02050074(s32 low, s32 high);
/* Rebuilds the derived level fields of a unit record. */
extern void func_02096c8c(void);
/* Rebuilds the derived fields of an Area-layout record. */
extern void func_0209786c(void *record);
/* Active area work record; see the field comments in UnitWorkRecord. */
extern void *Unk02e000_Thunk_0202e788(void);
/* Marks skill/flag `id` and reports whether it is set. */
extern void Unk0986ac_Unk_098978(s32 id);
extern s32 Unk0986ac_Thunk_02098714(void);
/* Reads/writes the 16-bit record field at +0x1c (0..500). */
extern u32 Unk02e000_GetRecordUnk1c(u32 id);
extern void Unk02e000_SetRecordUnk1c(u32 id, u32 value);
/* Five skill/flag ids whose ownership raises the matching stat on level-up. */
typedef struct SkillTable {
    u32 id[5];
} SkillTable;
extern SkillTable data_0213c4c0;

/* The growth base as the six halfwords that are passed by value to the
 * max-HP/MP helper; v[0] packs hpRate in its low byte and mpRate high. */
typedef struct SixValues {
    u16 v[6];
} SixValues;

/* 14-byte curve record indexed by func_020b8628. Evidence: the byte reads at
 * func_020b875c+0x18..0x50. */
typedef struct CurveRecord {
    u8 stats[5];        /* +0x00..0x04: seed stats copied by func_020b8660 */
    u8 weights[5];      /* +0x05..0x09 */
    u8 hpRate;          /* +0x0a */
    u8 mpRate;          /* +0x0b */
    u8 hpBase;          /* +0x0c: stored zero-extended into a u16 */
    u8 mpBase;          /* +0x0d */
} CurveRecord;

/* 104-byte unit resource read by func_020b8804. Only the bytes it touches are
 * named; the HP/MP rates sit apart from the five visible stats. */
typedef struct GrowthResource {
    u8 pad_0000[20];
    u16 hpBase;         /* +0x14 */
    u16 mpBase;         /* +0x16 */
    u8 hpRate;          /* +0x18 */
    u8 mpRate;          /* +0x19 */
    u8 pad_001a[5];
    u8 weights[5];      /* +0x1f..0x23 */
} GrowthResource;

/* Base experience required for `level` on the default curve, read from the
 * 32-bit table in resource 4/1. Levels at or above 99 are the cap and have no
 * entry, so they return 0. Evidence: the `cmp #99; movge #0` guard and the
 * `ldr [table + (level - 1) * 4]` at 020b80c8. */
u32 func_020b80c8(s32 level)
{
    u32 *table;

    if (level >= 99) {
        return 0;
    }
    table = func_0204fde0(func_020445d0(4, 1));
    return table[level - 1];
}

/* Experience still needed for the next level of `curve` starting at `level`.
 * The curve record's +3 byte is the curve's base level; the 16-bit table in
 * resource 4/2 is indexed from one and clamped to 10, with 100 as the
 * fallback when the curve has no remaining level. Evidence: the ldrb/add/sub
 * at 020b80f8+0x3c..0x44, the `<= 0` and `> 10` clamps, and the ldrh at
 * 020b80f8+0x74. */
u32 func_020b80f8(u16 curve, s32 level)
{
    s32 index = level + 1 - func_020a1428(curve)[3];

    if (index <= 0) {
        return 100;
    }
    if (index > 10) {
        index = 10;
    }
    return ((u16 *)func_0204fde0(func_020445d0(4, 2)))[index - 1];
}

/* Tail-call thunk: func_020b8154(curve, level, level). The default curve has
 * no separate target level, so the current level is passed twice. Evidence:
 * the `mov r2, r1` before the `bx` to func_020b8154 at 020b8144. */
u32 func_020b8144(u16 curve, s32 level)
{
    return func_020b8154(curve, level, level);
}

/* Total experience from `level` to `target_level` on `curve`, expressed as
 * base(level) * next(target_level) / 100. Levels at or above 99 have no
 * requirement. Evidence: the #99 guard, the two table calls, the 0x51eb851f
 * reciprocal and the `>> 5` division by 100 at 020b8154. */
u32 func_020b8154(u16 curve, s32 level, s32 target_level)
{
    u32 base;

    if (level >= 99) {
        return 0;
    }
    base = func_020b80c8(level);
    return base * func_020b80f8(curve, target_level) / 100;
}

/* Consume experience from *remaining for consecutive levels starting at
 * `start`, stopping at the first level that costs more than is left or at the
 * level cap (99). Returns how many levels were paid for. Evidence: the
 * `== 99` exit, the unsigned `cost > *remaining` test and the loop increment
 * at 020b819c. */
s32 func_020b819c(s32 start, u32 *remaining)
{
    s32 level = start;

    for (;;) {
        u32 cost;

        if (level == 99) {
            break;
        }
        cost = func_020b80c8(level);
        if (cost > *remaining) {
            break;
        }
        *remaining -= cost;
        level++;
    }
    return level - start;
}

/* Same level walk as func_020b819c, but each level costs
 * base(level) * next(start) / 100, i.e. the progress towards the next level
 * of the curve at the starting level. Evidence: the func_020b80f8 call before
 * the loop and the multiply/reciprocal/`>> 5` inside it at 020b81e0. */
s32 func_020b81e0(u16 curve, s32 start, u32 *remaining)
{
    s32 level = start;
    u32 factor = func_020b80f8(curve, start);
    u32 base;
    u32 cost;

    for (;;) {
        if (level == 99) {
            break;
        }
        base = func_020b80c8(level);
        cost = base * factor / 100;
        if (cost > *remaining) {
            break;
        }
        *remaining -= cost;
        level++;
    }
    return level - start;
}

/* Halfword from resource 4/3 at the level offset `index`, clamped to
 * [0, count - 1]. Evidence: the `+ 10` offset, the signed negative clamp, the
 * unsigned count comparison and the repeated func_0204fe18 call at
 * 020b8240. */
u32 func_020b8240(s32 index, s32 level)
{
    void *resource = func_020445d0(4, 3);
    s32 offset = index - level + 10;

    if (offset < 0) {
        offset = 0;
    }
    if ((u32)offset >= func_0204fe18(resource)) {
        offset = func_0204fe18(resource) - 1;
    }
    return ((u16 *)func_0204fde0(resource))[offset];
}

/* Raises the work record's stat block `levels` times: each step redraws the
 * weighted stat from the curve record and recomputes the derived fields, then
 * advances the level counter. Stops at the level cap (99). Evidence: the
 * 0x6e==99 guard, the three-iteration draw loop and the +0x6e increment at
 * 020b8298. */
void func_020b8298(UnitWorkRecord *work, s8 levels)
{
    GrowthBase base;
    s32 i;
    s32 j;

    if (levels <= 0) {
        return;
    }
    for (i = 0; i < levels; i++) {
        if (work->count == 99) {
            break;
        }
        for (j = 0; j < 3; j++) {
            func_020b875c(&base, work->index);
            func_020b88ac(&work->stats, base, 0);
        }
        work->count++;
    }
    func_02096c8c();
    work->limit[0] = work->current[0];
    work->limit[1] = work->current[1];
    work->unk_006c = 0;
}

/* Applies `levels` level-ups to a unit growth record. Each level raises one
 * weighted stat (three draws) both in the base and saved blocks, then gives
 * each owned skill from data_0213c4c0 a chance (11/99) to raise the stat in
 * the same slot. Ends with the derived-field rebuild and limit copy. Evidence:
 * the switch over the func_020b88ac result, the shared 0x18 stride of the
 * saved stats and the two counter increments at 020b8374. */
void func_020b8374(UnitGrowthRecord *record, s32 levels)
{
    SkillTable row;
    GrowthBase base;
    SkillTable skills;
    s32 i;
    s32 j;

    if (levels <= 0) {
        return;
    }
    i = 0;
    if (levels > 0) {
        skills = data_0213c4c0;
        do {
            if (record->level == 99) {
                break;
            }
            for (j = 0; j < 3; j++) {
                func_020b8804(&base, record->id);
                switch (func_020b88ac(&record->base, base, 1)) {
                case 0:
                    record->saved[0]++;
                    break;
                case 1:
                    record->saved[1]++;
                    break;
                case 2:
                    record->saved[2]++;
                    break;
                case 3:
                    record->saved[3]++;
                    break;
                case 4:
                    record->saved[4]++;
                    break;
                }
            }
            row = skills;
            for (j = 0; j < 5; j++) {
                Unk0986ac_Unk_098978(row.id[j]);
                if (Unk0986ac_Thunk_02098714() == 0) {
                    continue;
                }
                if ((u32)func_02050074(1, 99) >= 12) {
                    continue;
                }
                switch (j) {
                case 0:
                    if (record->base.stats[0] >= 99) {
                        continue;
                    }
                    record->base.stats[0]++;
                    record->saved[0]++;
                    break;
                case 1:
                    if (record->base.stats[1] >= 99) {
                        continue;
                    }
                    record->base.stats[1]++;
                    record->saved[1]++;
                    break;
                case 2:
                    if (record->base.stats[2] >= 99) {
                        continue;
                    }
                    record->base.stats[2]++;
                    record->saved[2]++;
                    break;
                case 3:
                    if (record->base.stats[3] >= 99) {
                        continue;
                    }
                    record->base.stats[3]++;
                    record->saved[3]++;
                    break;
                case 4:
                    if (record->base.stats[4] >= 99) {
                        continue;
                    }
                    record->base.stats[4]++;
                    record->saved[4]++;
                    break;
                }
            }
            record->unk_0039++;
            record->level++;
            Unk02e000_SetRecordUnk1c(record->id,
                                     Unk02e000_GetRecordUnk1c(record->id) + 50);
            i++;
        } while (i < levels);
    }
    func_0209786c(record);
    record->limit[0] = record->current[0];
    record->limit[1] = record->current[1];
    record->unk_0034 = 0;
}

/* Record for `index` from the 14-byte-entry table in resource 4/0, falling
 * back to entry 0 when `index` is out of range. Evidence: the 14-byte `mla`
 * at 020b8628+0x30 and the unsigned count test that clears the index. */
u8 *func_020b8628(u32 index)
{
    void *resource = func_020445d0(4, 0);

    if (index >= func_0204fe18(resource)) {
        index = 0;
    }
    return (u8 *)func_0204fde0(resource) + index * 14;
}

/* Resets the active area work record to curve `index` and seeds its stats from
 * that curve's record. Indices above four fall back to curve 0; the level
 * counter starts at one. Evidence: the `cmp #5; movcs #0` clamp, the five
 * record bytes copied to +0x0c..+0x10 and the func_020b89c4 call at 020b8660. */
void func_020b8660(u32 index)
{
    UnitWorkRecord *work = Unk02e000_Thunk_0202e788();
    CurveRecord *record;
    SixValues copy;
    SixValues values;

    work->count = 1;
    work->unk_0020 = 0;
    if (index >= 5) {
        index = 0;
    }
    work->index = index;
    work->unk_006c = 0;
    record = (CurveRecord *)func_020b8628(work->index);
    work->stats.stats[0] = record->stats[0];
    work->stats.stats[1] = record->stats[1];
    work->stats.stats[2] = record->stats[2];
    work->stats.stats[3] = record->stats[3];
    work->stats.stats[4] = record->stats[4];
    func_020b875c((GrowthBase *)&values, work->index);
    copy.v[0] = values.v[0];
    copy.v[1] = values.v[1];
    copy.v[2] = values.v[2];
    copy.v[3] = values.v[3];
    copy.v[4] = values.v[4];
    copy.v[5] = values.v[5];
    func_020b89c4(work->count, &work->stats, *(GrowthBase *)&copy);
    func_02096c8c();
    work->limit[0] = work->current[0];
    work->limit[1] = work->current[1];
}

/* Expands the 14-byte curve record for `index` into the 12-byte growth base:
 * both rate bytes, the five per-stat weights and the two base offsets. The
 * result is written through `out` because the original returns it by hidden
 * pointer. Evidence: the record byte reads at 020b875c+0x18..0x50. */
void func_020b875c(GrowthBase *out, u32 index)
{
    CurveRecord *record = (CurveRecord *)func_020b8628(index);
    GrowthBase base;

    func_02008848(&base, 0, 12);
    base.hpRate = record->hpRate;
    base.mpRate = record->mpRate;
    base.weights[0] = record->weights[0];
    base.weights[1] = record->weights[1];
    base.weights[2] = record->weights[2];
    base.weights[3] = record->weights[3];
    base.weights[4] = record->weights[4];
    base.hpBase = record->hpBase;
    base.mpBase = record->mpBase;
    *out = base;
}

/* Expands the 104-byte unit resource for `id` into the same growth base. The
 * rate bytes live at +0x18/+0x19, the weights at +0x1f..+0x23 and the two
 * 16-bit bases at +0x14/+0x16. Evidence: the ldrb/ldrh offsets at
 * 020b8804+0x28..0x78. */
void func_020b8804(GrowthBase *out, u16 id)
{
    GrowthResource *record = (GrowthResource *)func_020a1428(id);
    GrowthBase base;

    func_02008848(&base, 0, 12);
    base.hpRate = record->hpRate;
    base.mpRate = record->mpRate;
    base.weights[0] = record->weights[0];
    base.weights[1] = record->weights[1];
    base.weights[2] = record->weights[2];
    base.weights[3] = record->weights[3];
    base.weights[4] = record->weights[4];
    base.hpBase = record->hpBase;
    base.mpBase = record->mpBase;
    *out = base;
}


/* Writes the block's max HP/MP from `level` and the growth base: 6 HP and 3 MP
 * per level plus the rate percent of 3*Vi and 2*Ma, both capped at 999.
 * Evidence: the two 0x51eb851f divisions by 100, the 6/3 level terms and the
 * two 999 clamps at 020b89c4. */
void func_020b89c4(u32 level, StatBlock *block, GrowthBase data)
{
    GrowthBase hpData = data;
    GrowthBase mpData;
    s32 hp;
    s32 mp;
    u16 hpResult;
    u16 mpResult;

    hp = hpData.hpBase + (level * 6 +
                          hpData.hpRate * (block->stats[1] * 3) / 100);
    if (hp > 999) {
        hpResult = 999;
    } else {
        hpResult = hp;
    }
    block->hp = hpResult;
    mpData = data;
    mp = mpData.mpBase + (level * 3 +
                          mpData.mpRate * (block->stats[4] * 2) / 100);
    if (mp > 999) {
        mpResult = 999;
    } else {
        mpResult = mp;
    }
    block->mp = mpResult;
}
