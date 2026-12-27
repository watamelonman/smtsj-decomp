/* libs/unknown/lib_0204d1bc.c: selection helpers of the 0204d1bc unit.
 * Only the functions owned by this card are defined here; the rest of the unit
 * still links from its delinked object. All field offsets are taken from the
 * delinked ARM instructions, and every pointer is borrowed. */
#include "libs/unknown/lib_0204d1bc.h"
#include "CampStatus.h"

/* Delinked 0204d1bc-unit providers: the entry-selector query and the scaled
 * field query that the helpers below forward their borrowed object to. */
extern s32 func_0204a67c(const void *object, s32 selector);
extern s32 func_02049ce8(const Unk04d1bcObject *object, s32 selector);

/* 8-byte index-to-selector table at 0214346c: entries 0..3 map to selectors
 * 12, 13, 14 and 21, the remaining entries are 0xff (invalid, rejected by the
 * 0204a44c selector).  Evidence: the delinked `ldrb r1,[r2,r1]` read and the
 * bytes immediately before the "%s" literal at 02143474. */
extern const u8 data_0214346c[];

/* Providers outside this unit: the 0209e72c handler that func_0204d1bc forwards
 * its first argument to, the 0204bb9c context setter, and the delinked
 * 02049998-unit entry-type and value queries. */
extern void Unk09e72c_Unk_09e920(u32 arg0);
extern void Unk04bb9c_SetCtxUnka14(u32 value);
extern s32 func_02049f6c(Unk04d1bcObject *object, s32 selector);
extern s32 func_02049d80(const Unk04d1bcObject *object, s32 selector);
extern s32 func_02049f24(const Unk04d1bcObject *object, s32 index);
extern s32 func_0204a244(const Unk04d1bcObject *object);
extern s32 func_0204a9ec(const Unk04d1bcObject *object);
extern Unk04d1bcEntry *func_020cb1a0(u32 key);
extern s32 Unk0cb0d0_Unk_0cb274(const Unk04d1bcEntry *entry);
extern Unk04d1bcWork *Unk044904_Get_data_0215ee98(void);
extern s32 _s32_div_f(s32 numerator, s32 denominator);
extern u32 _u32_div_f(u32 numerator, u32 denominator);
extern s32 data_02143470;


/* ARM 0204d1bc: forwards the value to Unk09e72c_Unk_09e920, sets context
 * +0x08 to 2, passes 6 to Unk04bb9c_SetCtxUnka14 and stores the two halfwords
 * at +0x0c/+0x0e. Evidence: `str r2(=2),[r1,#8]`, `mov r0,#6; bl`, and the
 * two `strh` into the reloaded data_0215eea4 context. */
void func_0204d1bc(u32 value, u32 halfword_a, u32 halfword_b)
{
    Unk09e72c_Unk_09e920(value);
    data_0215eea4->unk_0008 = 2;
    Unk04bb9c_SetCtxUnka14(6);
    data_0215eea4->unk_000c = halfword_a;
    data_0215eea4->unk_000e = halfword_b;
}

/* ARM 0204d200: stores the caller's word at context +0xa1c without a null check.
 * Evidence: the delinked `ldr`/`ldr`/`str r0,[r1,#0xa1c]` sequence. */
void func_0204d200(u32 value)
{
    data_0215eea4->unk_0a1c = value;
}

/* ARM 0204d214: reads the word stored at context +0xa1c.
 * Evidence: the delinked `ldr`/`ldr`/`ldr r0,[r0,#0xa1c]` sequence. */
u32 func_0204d214(void)
{
    return data_0215eea4->unk_0a1c;
}

/* ARM 0204d228: maps an argument index through the 20-byte table; indices
 * outside 0..19 give 8. Evidence: `cmp r0,#0; blt; cmp r0,#19; ldrbls`.
 * The table at 0212cc3c (entries 0..18 are 08..1a, entry 19 is 00) has no symbol and the ROM pool word
 * carries no relocation, so it is addressed directly like the neighbouring
 * 0212cc24 table in unit_02044904.c; see DEC-022 for the scoped pragma that
 * keeps the literal-pool load. */
#pragma push
#pragma opt_propagation off
s32 func_0204d228(s32 index)
{
    if (index >= 0 && (u32)index <= 19) {
        const u8 *table = (const u8 *)0x0212cc3c;
        return table[index];
    }
    return 8;
}
#pragma pop

/* ARM 0204d24c: averages selector 2 over the matching ten work slots that
 * 0204a9ec rejects (`ldr [r0,#100]`, group shift/and, `_s32_div_f`). */
s32 func_0204d24c(s32 group)
{
    Unk04d1bcWork *work = Unk044904_Get_data_0215ee98();
    s32 sum;
    s32 count;
    s32 i;
    if (work == 0) return 0;
    sum = 0;
    count = 0;
    for (i = 0; i < 10; i++) {
        Unk04d1bcObject *entry = work->slots[i];
        if (entry == 0) continue;
        if (group != (s32)((entry->id >> 16) & 0xff)) continue;
        if (func_0204a9ec(entry) != 0) continue;
        sum += func_02049d80(entry, 2);
        count++;
    }
    return sum / count;
}

/* ARM 0204d2d8: maps the index through data_0214346c and tail-calls the entry
 * selector with the borrowed object and the mapped selector.
 * Evidence: `ldr r2,=data_0214346c; ldrb r1,[r2,r1]; ldr ip,=func_0204a67c;
 * bx ip`, so r0 (object) and the byte-loaded r1 (selector) are forwarded. */
s32 func_0204d2d8(const Unk04d1bcObject *object, s32 index)
{
    return func_0204a67c(object, data_0214346c[index]);
}

/* ARM 0204d2f0: compares the entry type of the mapped argument with the
 * supplied type. Evidence: `bl func_0204d228; bl func_02049f6c; cmp r4,r0`. */
s32 func_0204d2f0(Unk04d1bcObject *object, s32 argument, s32 type)
{
    return type == func_02049f6c(object, func_0204d228(argument));
}

/* ARM 0204d320: reports whether the mapped entry type is 0 or 2.
 * Evidence: `bl func_02049f6c; cmp r0,#0; cmpne r0,#2; moveq r0,#1`. */
s32 func_0204d320(Unk04d1bcObject *object, s32 argument)
{
    s32 type = func_02049f6c(object, func_0204d228(argument));
    return type == 0 || type == 2;
}

/* ARM 0204d350: tail-calls the shared selector with type 1.
 * Evidence: `mov r2,#1` before the interworking branch to 0204d2f0, and the
 * 0204e9d8 dispatch table which uses this symbol as an `(object, id)` predicate. */
s32 func_0204d350(Unk04d1bcObject *object, s32 argument)
{
    return func_0204d2f0(object, argument, 1);
}

/* ARM 0204d360: tail-calls the shared selector with type 2.
 * Evidence: `mov r2,#2` before the interworking branch to 0204d2f0. */
s32 func_0204d360(Unk04d1bcObject *object, s32 argument)
{
    return func_0204d2f0(object, argument, 2);
}

/* ARM 0204d370: tail-calls the shared selector with type 3.
 * Evidence: `mov r2,#3` before the interworking branch to 0204d2f0. */
s32 func_0204d370(Unk04d1bcObject *object, s32 argument)
{
    return func_0204d2f0(object, argument, 3);
}

/* ARM 0204d380: tail-calls the shared selector with type 4.
 * Evidence: `mov r2,#4` before the interworking branch to 0204d2f0. */
s32 func_0204d380(Unk04d1bcObject *object, s32 argument)
{
    return func_0204d2f0(object, argument, 4);
}

/* ARM 0204d390: reports whether the mapped entry type is none of 1, 3 or 4.
 * Evidence: `cmp r0,#1; cmpne r0,#3; cmpne r0,#4; bne`, then `mov r0,#0` on a
 * match and `mov r0,#1` at the branch target. */
s32 func_0204d390(Unk04d1bcObject *object, s32 argument)
{
    switch (func_02049f6c(object, func_0204d228(argument))) {
    case 1:
    case 3:
    case 4:
        return 0;
    }
    return 1;
}

/* ARM 0204d3cc: reports whether the mapped entry selector evaluates positive.
 * Evidence: `bl func_0204d2d8; cmp r0,#0; movgt r0,#1; movle r0,#0` and the
 * 0204e9d8 dispatch table, which uses this symbol as a selection predicate. */
s32 func_0204d3cc(Unk04d1bcObject *object, s32 index)
{
    return func_0204d2d8(object, index) > 0;
}

/* ARM 0204d3e4: reports whether the mapped entry selector evaluates negative.
 * Evidence: `bl func_0204d2d8; cmp r0,#0; movlt r0,#1; movge r0,#0` and the
 * 0204e9d8 dispatch table. */
s32 func_0204d3e4(Unk04d1bcObject *object, s32 index)
{
    return func_0204d2d8(object, index) < 0;
}

/* ARM 0204d3fc: compares the borrowed object's halfword at +0x1d8 against the
 * supplied value. Evidence: `add r0,r0,#256; ldrh r0,[r0,#216]` (0x1d8) and
 * `cmp r0,r1; moveq r0,#1; movne r0,#0`. */
s32 func_0204d3fc(const Unk04d1bcObject *object, s32 value)
{
    return object->field_1d8 == value;
}

/* ARM 0204d414: forwards the borrowed work pointer to the tagged-record test.
 * Evidence: a bare interworking branch whose pool word is func_02049b24, which
 * takes the same single pointer. */
s32 func_0204d414(const Unk049998Work *work)
{
    return func_02049b24(work);
}

/* ARM 0204d420: forwards the borrowed work pointer and bit index to the
 * packed-bit test. Evidence: a bare interworking branch whose pool word is
 * func_02049b7c, which takes `(work, bit)` in the same registers. */
s32 func_0204d420(const Unk049998Work *work, s32 bit)
{
    return func_02049b7c(work, bit);
}

/* ARM 0204d42c: reports whether the object's value from the scaled field query
 * is at most the supplied bound. Evidence: `mov r4,r1; mov r1,#0;
 * bl func_02049ce8; cmp r0,r4; movle r0,#1; movgt r0,#0`. */
s32 func_0204d42c(const Unk04d1bcObject *object, s32 bound)
{
    return func_02049ce8(object, 0) <= bound;
}

/* ARM 0204d44c: reports whether the scaled value is at least the supplied
 * bound. Evidence: the same sequence with `movge r0,#1; movlt r0,#0`. */
s32 func_0204d44c(const Unk04d1bcObject *object, s32 bound)
{
    return func_02049ce8(object, 0) >= bound;
}

/* ARM 0204d46c: reports whether the scaled value for selector 1 is at most
 * the bound. Evidence: `mov r1,#1; bl func_02049ce8; cmp r0,r4; movle r0,#1`. */
s32 func_0204d46c(const Unk04d1bcObject *object, s32 bound)
{
    return func_02049ce8(object, 1) <= bound;
}

/* ARM 0204d48c: reports whether the 02049d80 value for selector 2 is at
 * least the bound. Evidence: `mov r1,#2; bl func_02049d80; movge r0,#1`. */
s32 func_0204d48c(const Unk04d1bcObject *object, s32 bound)
{
    return func_02049d80(object, 2) >= bound;
}

/* ARM 0204d4ac: compares func_0204a244's state with the 0x0212cc30 byte table,
 * accepting index 12; the pool word has no symbol, so it is addressed directly
 * with the scoped pragma used for the neighbouring 0204d228 table (DEC-022). */
#pragma push
#pragma opt_propagation off
s32 func_0204d4ac(const Unk04d1bcObject *object, s32 index)
{
    s32 state = func_0204a244(object);
    const u8 *table;
    if (state == 0) return 0;
    switch (index) {
    case 12:
        return 1;
    }
    table = (const u8 *)0x0212cc30;
    return state == table[index];
}
#pragma pop

/* ARM 0204d4f0: looks up the CampStatus entry for the object's +0x1d8 id and
 * compares its +0x05 kind with the value. Evidence: `ldrh r0,[r0,#0x1d8];
 * bl func_020a1428; ldrb r0,[r0,#5]; cmp r0,r4`. */
s32 func_0204d4f0(const Unk04d1bcObject *object, s32 value)
{
    CampStatusEntry *entry = func_020a1428(object->field_1d8);
    return entry->kind == (u32)value;
}

/* ARM 0204d518: accepts when one of the six +0x1b8 entries has set +0x32
 * flags, a nonzero +0x3d byte, or passes the 020cb274 test. */
s32 func_0204d518(Unk04d1bcObject *object)
{
    s32 i;
    for (i = 0; i < 6; i++) {
        Unk04d1bcEntry *entry;
        u32 key = object->field_1b8[i];
        if (key == 0) continue;
        entry = func_020cb1a0(key);
        if (Unk0cb0d0_Unk_0cb274(entry) != 0) return 1;
        if (entry->field_032_0 != 0 || entry->field_032_12 != 0 || entry->field_03d != 0) return 1;
    }
    return 0;
}

/* ARM 0204d590: reports whether a +0x1b8 entry's +0x24 bits 12..16 equal value
 * (`ldr [r0,#36]; lsl #15; cmp r5,r0,lsr #27`). */
s32 func_0204d590(Unk04d1bcObject *object, s32 value)
{
    s32 i;
    for (i = 0; i < 6; i++) {
        Unk04d1bcEntry *entry;
        u32 key = object->field_1b8[i];
        if (key == 0) continue;
        entry = func_020cb1a0(key);
        if (value == (s32)entry->field_024_12) return 1;
    }
    return 0;
}

/* ARM 0204d5e0: reports whether the entry selector is set on the borrowed
 * object. Evidence: `bl func_0204a67c` with r0/r1 untouched, then
 * `cmp r0,#0; movne r0,#1; moveq r0,#0`. */
s32 func_0204d5e0(const Unk04d1bcObject *object, s32 selector)
{
    return func_0204a67c(object, selector) != 0;
}

/* ARM 0204d5f8: compares the mapped entry selector of the index with the
 * supplied value. Evidence: `mov r4,r2; bl func_0204d2d8; cmp r4,r0;
 * moveq r0,#1; movne r0,#0`. */
s32 func_0204d5f8(Unk04d1bcObject *object, s32 index, s32 value)
{
    return value == func_0204d2d8(object, index);
}

/* ARM 0204d614: counts the matching ten-work-slot entries that 0204a9ec
 * accepts (`ldr [r0,#100]`, group shift/and, `addeq`). */
s32 func_0204d614(s32 group)
{
    Unk04d1bcWork *work = Unk044904_Get_data_0215ee98();
    s32 count;
    s32 i;
    if (work == 0) return 0;
    count = 0;
    for (i = 0; i < 10; i++) {
        Unk04d1bcObject *entry = work->slots[i];
        if (entry == 0) continue;
        if (group != (s32)((entry->id >> 16) & 0xff)) continue;
        if (func_0204a9ec(entry) == 0) count++;
    }
    return count;
}

/* ARM 0204d678: returns 100 times the selector-0 02049d80 total divided by
 * the 02049f24 total; evidence `mov r0,#100; mul` and `_u32_div_f`. */
u32 func_0204d678(s32 group)
{
    Unk04d1bcWork *work = Unk044904_Get_data_0215ee98();
    u32 sum;
    u32 divisor;
    s32 i;
    if (work == 0) return 0;
    sum = 0;
    divisor = 0;
    for (i = 0; i < 10; i++) {
        Unk04d1bcObject *entry = work->slots[i];
        if (entry == 0) continue;
        if (group != (s32)((entry->id >> 16) & 0xff)) continue;
        sum += func_02049d80(entry, 0);
        divisor += func_02049f24(entry, 0);
    }
    return 100 * sum / divisor;
}

/* ARM 0204d708: scans matching accepted slots with the caller's predicate,
 * filtering +0x1d8 while data_02143470 is nonnegative; `invert` selects the
 * `blx r8` arm and the final `invert != 0` result. */
s32 func_0204d708(s32 group, s32 value,
                  s32 (*predicate)(Unk04d1bcObject *, s32), s32 invert)
{
    Unk04d1bcWork *work = Unk044904_Get_data_0215ee98();
    s32 i;
    if (work == 0) return 0;
    for (i = 0; i < 10; i++) {
        Unk04d1bcObject *entry = work->slots[i];
        if (entry == 0) continue;
        if (group != (s32)((entry->id >> 16) & 0xff)) continue;
        if (func_0204a9ec(entry) != 0) continue;
        if (data_02143470 >= 0 && entry->field_1d8 != data_02143470) continue;
        if (invert != 0) {
            if (predicate(entry, value) != 0) continue;
            return 0;
        } else {
            if (predicate(entry, value) != 0) return 1;
        }
    }
    return invert != 0;
}

/* ARM 0204d7d8: the func_0204d708 scan with a two-argument predicate; the
 * fifth (stacked) argument selects the inverted arm (`ldr r6,[sp,#40]`,
 * `mov r2,r8; blx r7`). */
s32 func_0204d7d8(s32 group, s32 first, s32 second,
                  Unk04d1bcPredicate2 predicate, s32 invert)
{
    Unk04d1bcWork *work = Unk044904_Get_data_0215ee98();
    s32 i;
    if (work == 0) return 0;
    for (i = 0; i < 10; i++) {
        Unk04d1bcObject *entry = work->slots[i];
        if (entry == 0) continue;
        if (group != (s32)((entry->id >> 16) & 0xff)) continue;
        if (func_0204a9ec(entry) != 0) continue;
        if (data_02143470 >= 0 && entry->field_1d8 != data_02143470) continue;
        if (invert != 0) {
            if (predicate(entry, first, second) != 0) continue;
            return 0;
        } else {
            if (predicate(entry, first, second) != 0) return 1;
        }
    }
    return invert != 0;
}

/* ARM 0204d8b4: reports whether a matching accepted slot has another id word
 * but the given group and +0x1d8 halfword (`ldr r0,[r6]; ldrh [r0,#216]`). */
s32 func_0204d8b4(s32 group, s32 value, u32 id)
{
    Unk04d1bcWork *work = Unk044904_Get_data_0215ee98();
    s32 i;
    if (work == 0) return 0;
    for (i = 0; i < 10; i++) {
        Unk04d1bcObject *entry = work->slots[i];
        if (entry == 0) continue;
        if (func_0204a9ec(entry) != 0) continue;
        if (id == entry->id) continue;
        if (group != (s32)((entry->id >> 16) & 0xff)) continue;
        if (value != entry->field_1d8) continue;
        return 1;
    }
    return 0;
}
