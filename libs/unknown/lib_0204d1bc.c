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

/* ARM 0204d4f0: looks up the CampStatus entry for the object's +0x1d8 id and
 * compares its +0x05 kind with the value. Evidence: `ldrh r0,[r0,#0x1d8];
 * bl func_020a1428; ldrb r0,[r0,#5]; cmp r0,r4`. */
s32 func_0204d4f0(const Unk04d1bcObject *object, s32 value)
{
    CampStatusEntry *entry = func_020a1428(object->field_1d8);
    return entry->kind == (u32)value;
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
