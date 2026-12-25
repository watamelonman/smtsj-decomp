/* libs/unknown/lib_0204d1bc.c: selection helpers of the 0204d1bc unit.
 * Only the functions owned by this card are defined here; the rest of the unit
 * still links from its delinked object. All field offsets are taken from the
 * delinked ARM instructions, and every pointer is borrowed. */
#include "libs/unknown/lib_0204d1bc.h"

/* Still provided by the delinked remainder of this unit; declared here because
 * the four selectors below forward their arguments unchanged and only supply
 * the constant type. */
extern s32 func_0204d2f0(Unk04d1bcObject *object, s32 argument, s32 type);

/* Delinked 0204d1bc-unit providers: the entry-selector query and the scaled
 * field query that the helpers below forward their borrowed object to. */
extern s32 func_0204a67c(const void *object, s32 selector);
extern s32 func_02049ce8(const Unk04d1bcObject *object, s32 selector);

/* 8-byte index-to-selector table at 0214346c: entries 0..3 map to selectors
 * 12, 13, 14 and 21, the remaining entries are 0xff (invalid, rejected by the
 * 0204a44c selector).  Evidence: the delinked `ldrb r1,[r2,r1]` read and the
 * bytes immediately before the "%s" literal at 02143474. */
extern const u8 data_0214346c[];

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

/* ARM 0204d2d8: maps the index through data_0214346c and tail-calls the entry
 * selector with the borrowed object and the mapped selector.
 * Evidence: `ldr r2,=data_0214346c; ldrb r1,[r2,r1]; ldr ip,=func_0204a67c;
 * bx ip`, so r0 (object) and the byte-loaded r1 (selector) are forwarded. */
s32 func_0204d2d8(const Unk04d1bcObject *object, s32 index)
{
    return func_0204a67c(object, data_0214346c[index]);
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
