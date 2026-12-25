/* libs/unknown/lib_0204d1bc.c: selection helpers of the 0204d1bc unit.
 * Only the functions owned by this card are defined here; the rest of the unit
 * still links from its delinked object. All field offsets are taken from the
 * delinked ARM instructions, and every pointer is borrowed. */
#include "libs/unknown/lib_0204d1bc.h"

/* Still provided by the delinked remainder of this unit; declared here because
 * the four selectors below forward their arguments unchanged and only supply
 * the constant type. */
extern s32 func_0204d2f0(Unk04d1bcObject *object, s32 argument, s32 type);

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
