#include "libs/unknown/lib_020207dc.h"

/** Relocate the bank's self-relative offset table; provider-owned. */
extern void func_02020b54(Unk02020b54Bank *bank);
/** Recompute the playback cursor from the selected animation resource. */
extern int func_02020f1c(void *animation);
/** Reset the frame cursor and install the 0x1000 step limits. */
extern void func_020210c0(Unk020210b0Bank *bank);
/** Select an entry in the sequence bank; returns 1 on success. */
extern int func_02020cb0(Unk02020f7cAnimation *animation, u32 index);
/** Advance the controller by `delta`; returns 1 while the animation is live. */
extern int func_02020cf4(Unk02020f7cAnimation *animation, u32 delta);
/** Refresh the controller's derived frame and callback state. */
extern void func_020210e8(Unk02020f7cAnimation *animation);

/** Callback-record registry addressed by func_020215f0. */
extern Unk02156d1c data_02156d1c;

/** Return the entry at `index`, or null when `index` is outside the u16 limit.
 * Evidence: 0x0202092c compares the u16 at +0 with the index, then addresses
 * the +4 array with a 16-byte stride. Entries stay provider-owned.
 */
void *func_0202092c(Unk0202092cBank *bank, u32 index)
{
    if (bank->count > index) {
        return (u8 *)bank->entries + index * 16;
    }
    return 0;
}

/** Return the address just past the entry table, choosing the stride from the
 * +2 flag word. Evidence: 0x02020944 reads +2 first, tests bit 0, then uses
 * count*16 for the set case and count*8 otherwise; func_020209d8 feeds the
 * result back as the relocation base for every entry.
 */
void *func_02020944(Unk0202092cBank *bank)
{
    if (bank->flags & 1) {
        return (u8 *)bank->entries + bank->count * 16;
    }
    return (u8 *)bank->entries + bank->count * 8;
}

/** Relocate the offset table of the bank embedded at block+8.
 * Public identity: same +8 forwarding form as UnPackExtendedData_ in
 * pret/pokediamond arm9/asm/NNS_G2D_g2d_nob_load.s; func_02020b54 relocates the
 * table at bank+4.
 */
void func_02020964(Unk02020964Block *block)
{
    func_02020b54(&block->bank);
}

/** Convert the self-relative "CHAR" pointer at +0x14 to an absolute one.
 * Public identity: NNS_G2dUnpackNCG in NNS_G2D_g2d_ncg_load.s; the original
 * stores back `word + bank`.
 */
void func_02020ab0(Unk02020ab0NCG *bank)
{
    bank->pointer14 += (u32)bank;
}

/** Convert the self-relative "PLTT" pointer at +0xc to an absolute one.
 * Public identity: NNS_G2dUnpackNCL in NNS_G2D_g2d_ncl_load.s; the original
 * stores back `word + bank`.
 */
void func_02020afc(Unk02020afcNCL *bank)
{
    bank->pointer0c += (u32)bank;
}

/** Select animation `index`, clearing the accumulated frame time on success.
 * Evidence: 0x02020ea8 tail-calls func_02020cb0 with both arguments, then
 * clears the word at +0x10 when the returned status is non-zero.
 */
int func_02020ea8(Unk02020f7cAnimation *animation, u32 index)
{
    int result = func_02020cb0(animation, index);

    if (result != 0) {
        animation->frameTime = 0;
    }
    return result;
}

/** Bind `resource` to the controller and return the restart status.
 * Evidence: the original stores the second argument at +0x1c and tail-calls
 * func_02020f1c, which reads +0x1c, restarts the cursor and tail-calls the
 * status-returning func_02020cf4; the int result is propagated to the caller.
 */
int func_02020f7c(Unk02020f7cAnimation *animation, const void *resource)
{
    animation->resource = resource;
    return func_02020f1c(animation);
}

/** Record a 16-bit value in the active frame state.
 * Evidence: 0x02021070 acts only when the +0 state is 1; it sets the 0x4
 * flag at +0x12 and stores the 16-bit argument at +0x10.
 */
void func_02021070(Unk020210b0Bank *bank, u16 value)
{
    if (bank->state == 1) {
        bank->flags |= 4;
        bank->field10 = value;
    }
}

/** Record a pair of words in the active frame state.
 * Evidence: 0x02021090 acts only when the +0 state is 1; it sets the 0x2
 * flag at +0x12 and stores the two arguments at +4 and +8 with one stmib.
 */
void func_02021090(Unk020210b0Bank *bank, u32 value0, u32 value1)
{
    if (bank->state == 1) {
        bank->flags |= 2;
        bank->limit0 = value0;
        bank->limit1 = value1;
    }
}

/** Select `value` in the frame state, then reset its frame pointers.
 * Evidence: the original stores the second argument at +0, and the tail-called
 * func_020210c0 clears the 0x18 bytes at +4 and sets +4/+8 to 0x1000.
 */
void func_020210b0(Unk020210b0Bank *bank, u32 value)
{
    bank->state = value;
    func_020210c0(bank);
}

/** Bind `resource` to the controller, then refresh its animation state.
 * Evidence: 0x02021214 keeps the controller in r4, calls func_02020f7c with
 * the untouched second argument, then calls func_020210e8 on the controller.
 */
void func_02021214(Unk02020f7cAnimation *animation, const void *resource)
{
    func_02020f7c(animation, resource);
    func_020210e8(animation);
}

/** Advance the controller by `delta`, refreshing only when the tick moves it.
 * Evidence: 0x0202122c forwards both arguments to func_02020cf4 and calls
 * func_020210e8 only when the returned status is non-zero.
 */
void func_0202122c(Unk02020f7cAnimation *animation, u32 delta)
{
    if (func_02020cf4(animation, delta) != 0) {
        func_020210e8(animation);
    }
}

/** Select animation `index`, refreshing only when the selection succeeds.
 * Evidence: 0x0202124c forwards both arguments to func_02020ea8 and calls
 * func_020210e8 only when the returned status is non-zero.
 */
void func_0202124c(Unk02020f7cAnimation *animation, u32 index)
{
    if (func_02020ea8(animation, index) != 0) {
        func_020210e8(animation);
    }
}

/** Clear the callback functor: three words and the u16 at +0xc.
 * Public identity: NNS_G2dInitAnimCallBackFunctor in NNS_G2D_g2d_animation.s.
 * Evidence: 0x02020f04 stores zero at +0/+4/+8 and a halfword at +0xc.
 */
void func_02020f04(Unk02020f04Functor *functor)
{
    functor->reserved0 = 0;
    functor->reserved4 = 0;
    functor->reserved8 = 0;
    functor->reservedC = 0;
}

/** Read the active animation state through this handle.
 * Evidence: 0x02020ce8 performs two dependent word loads, at +4 then +0.
 */
void *func_02020ce8(Unk02020ce8Holder *holder)
{
    return *holder->animation;
}

/** Return the 48-byte callback record selected by `index`.
 * Evidence: 0x020215f0 loads the record array base from data_02156d1c+8 and
 * uses an mla with constant 48; func_02021608 fills the returned record's
 * +0x24/+0x28/+0x2c slots.
 */
Unk020215f0Record *func_020215f0(u32 index)
{
    return &data_02156d1c.records[index];
}
