#include "libs/unknown/lib_020207dc.h"

/** Relocate the bank's self-relative offset table; provider-owned. */
extern void func_02020b54(Unk02020b54Bank *bank);
/** Recompute the playback cursor from the selected animation resource. */
extern int func_02020f1c(void *animation);
/** Reset the frame cursor and install the 0x1000 step limits. */
extern void func_020210c0(Unk020210b0Bank *bank);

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

/** Relocate the offset table of the bank embedded at block+8.
 * Evidence: the same +8 adjustment opens the CEBK block loader func_02020974
 * and func_02020b54 relocates the table at bank+4.
 */
void func_02020964(Unk02020964Block *block)
{
    func_02020b54(&block->bank);
}

/** Convert the self-relative "CHAR" pointer at +0x14 to an absolute one.
 * Evidence: func_02020a74 ("CHAR" loader) passes block+8 here, and the
 * original stores back `word + bank`.
 */
void func_02020ab0(Unk02020ab0Bank *bank)
{
    bank->pointer14 += (u32)bank;
}

/** Convert the self-relative "PLTT" pointer at +0xc to an absolute one.
 * Evidence: func_02020ac0 ("PLTT" loader) passes block+8 here, and the
 * original stores back `word + bank`.
 */
void func_02020afc(Unk02020afcBank *bank)
{
    bank->pointer0c += (u32)bank;
}

/** Select `resource`, then let func_02020f1c restart from its first frame.
 * Evidence: the original stores the second argument at +0x1c and tail-calls
 * func_02020f1c, which reads +0x1c as the active resource.
 */
void func_02020f7c(Unk02020f7cAnimation *animation, const void *resource)
{
    animation->resource = resource;
    func_02020f1c(animation);
}

/** Select `value` in the frame bank, then reset its frame pointers.
 * Evidence: the original stores the second argument at +0, and the tail-called
 * func_020210c0 clears the 0x18 bytes at +4 and sets +4/+8 to 0x1000.
 */
void func_020210b0(Unk020210b0Bank *bank, void *value)
{
    bank->current = value;
    func_020210c0(bank);
}

/** Clear the animation cursor block: three words and the u16 state.
 * Evidence: 0x02020f04 stores zero at +0/+4/+8 and a halfword at +0xc.
 */
void func_02020f04(Unk02020f04Cursor *cursor)
{
    cursor->current = 0;
    cursor->previous = 0;
    cursor->flags = 0;
    cursor->state = 0;
}

/** Read the active animation state through this handle.
 * Evidence: 0x02020ce8 performs two dependent word loads, at +4 then +0.
 */
void *func_02020ce8(Unk02020ce8Holder *holder)
{
    return *holder->animation;
}
