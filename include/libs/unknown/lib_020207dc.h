#ifndef LIB_020207DC_H
#define LIB_020207DC_H
#include "types.h"

/** Indexed bank view; entries are 16 bytes wide when flag bit 0 is set and
 * 8 bytes wide otherwise.
 * Evidence: func_0202092c loads the u16 limit at +0, the entry array at +4,
 * and scales the index by 16; func_02020944 reads the flag halfword at +2 to
 * choose the 16/8-byte stride. The array remains provider-owned. */
typedef struct {
    u16 count;
    u16 flags;
    void *entries;
} Unk0202092cBank;

/** Offset bank reached through the CEBK block selected by func_02020974.
 * Evidence: func_02020b54 loads the u16 entry count at +0 (ldrh [r0]) and the
 * self-relative offset table at +4 (ldr [r0,#4]), then relocates each 32-bit
 * table entry in place. The +2 halfword is not read by the matched code. */
typedef struct {
    u16 count;
    u16 reserved;
    u32 offsetTable;
} Unk02020b54Bank;

/** Borrowed wrapper around the bank embedded eight bytes into a resource block.
 * Evidence: func_02020974/func_02020964 address the embedded bank at +8, the
 * same +8 forwarding used by public UnPackExtendedData_. */
typedef struct {
    u32 signature;
    u32 size;
    Unk02020b54Bank bank;
} Unk02020964Block;

/** "CHAR" character bank; +0x14 holds a self-relative pointer.
 * Public identity: func_02020ab0 matches NNS_G2dUnpackNCG in
 * pret/pokediamond arm9/asm/NNS_G2D_g2d_ncg_load.s, which adds the bank
 * address to the word at +0x14. */
typedef struct {
    u8 reserved[0x14];
    u32 pointer14;
} Unk02020ab0NCG;

/** "PLTT" palette bank; +0xc holds a self-relative pointer.
 * Public identity: func_02020afc matches NNS_G2dUnpackNCL in
 * pret/pokediamond arm9/asm/NNS_G2D_g2d_ncl_load.s, which adds the bank
 * address to the word at +0xc. */
typedef struct {
    u8 reserved[0xc];
    u32 pointer0c;
} Unk02020afcNCL;

/** Animation controller whose +0x10 word is the accumulated frame time and
 * whose +0x1c word holds the selected animation resource.
 * Evidence: func_02020f1c reads +0x1c as the resource and func_02020f7c stores
 * the new selection there; func_02020ea8 clears +0x10 when the current frame
 * changes. Words this unit does not touch stay reserved. */
typedef struct {
    u8 reserved0[0x10];
    u32 frameTime;
    u8 reserved14[0x8];
    const void *resource;
} Unk02020f7cAnimation;

/** Frame state block reached through the controller's +0x3c word.
 * Evidence: func_020210b0 stores its value at +0, while the tail-called
 * func_020210c0 clears 0x18 bytes at +4 and sets the two 0x1000 limits there.
 * func_02021070/func_02021090/func_0202104c only act when the +0 state is 1,
 * then set the 0x4/0x2/0x8 flags and store their arguments into the fields
 * below. */
typedef struct {
    u32 state;
    u32 limit0;
    u32 limit1;
    u16 field0c;
    u16 field0e;
    u16 field10;
    u16 flags;
    u32 reserved14[2];
} Unk020210b0Bank;

/** 48-byte callback registration record returned by func_020215f0.
 * Evidence: func_02021608 stores -1 at +0x24 and its two arguments at
 * +0x28/+0x2c; func_020215f0 scales the index by 48. Only those slots are
 * evidenced, so the rest stays reserved. */
typedef struct {
    u8 reserved0[0x24];
    s32 slot;
    u32 argument0;
    u32 argument1;
} Unk020215f0Record;

/** Registry that owns the callback records addressed by func_020215f0.
 * Evidence: the function loads the word at +8 as the record array base. */
typedef struct {
    u8 reserved0[0x8];
    Unk020215f0Record *records;
} Unk02156d1c;

/** Callback functor cleared by func_02020f04.
 * Public identity: matches NNS_G2dInitAnimCallBackFunctor in
 * pret/pokediamond arm9/asm/NNS_G2D_g2d_animation.s, which zeroes the words at
 * +0/+4/+8 and the u16 at +0xc. Only those cleared slots are evidenced, so the
 * field meanings remain reserved. */
typedef struct {
    u32 reserved0;
    u32 reserved4;
    u32 reserved8;
    u16 reservedC;
} Unk02020f04Functor;

/** Holder of a borrowed pointer to the active animation state.
 * Evidence: func_02020ce8 loads +4, then dereferences the resulting word. */
typedef struct {
    u8 reserved[4];
    void **animation;
} Unk02020ce8Holder;

/** Return the entry at `index`, or null when `index` is outside the u16 limit.
 * Evidence: matches the bounds/stride sequence at 0x0202092c; entries are
 * borrowed from the provider and are not copied. */
void *func_0202092c(Unk0202092cBank *bank, u32 index);

/** Relocate the offset table of the bank embedded at block+8.
 * Public identity: same +8 forwarding form as UnPackExtendedData_ in
 * pret/pokediamond arm9/asm/NNS_G2D_g2d_nob_load.s (CEBK loader). */
void func_02020964(Unk02020964Block *block);

/** Convert the self-relative "CHAR" pointer at +0x14 to an absolute one.
 * Public identity: NNS_G2dUnpackNCG (see NNS_G2D_g2d_ncg_load.s). */
void func_02020ab0(Unk02020ab0NCG *bank);

/** Convert the self-relative "PLTT" pointer at +0xc to an absolute one.
 * Public identity: NNS_G2dUnpackNCL (see NNS_G2D_g2d_ncl_load.s). */
void func_02020afc(Unk02020afcNCL *bank);

/** Bind `resource` to the animation controller and return the restart status.
 * Evidence: stores +0x1c and tail-calls func_02020f1c; that routine restarts
 * the cursor and tail-calls func_02020cf4, whose int result callers test. The
 * return value is therefore propagated rather than discarded. */
int func_02020f7c(Unk02020f7cAnimation *animation, const void *resource);

/** Select `value` in the frame state, then reset its frame pointers.
 * Evidence: stores +0 and func_020210c0 clears 0x18 bytes at +4 and sets
 * +4/+8 to 0x1000. */
void func_020210b0(Unk020210b0Bank *bank, u32 value);

/** Clear the callback functor: three words and the u16 at +0xc.
 * Public identity: NNS_G2dInitAnimCallBackFunctor (NNS_G2D_g2d_animation.s). */
void func_02020f04(Unk02020f04Functor *functor);

/** Read the animation state pointer held through this handle.
 * Evidence: the original performs two dependent word loads at +4 and +0. */
void *func_02020ce8(Unk02020ce8Holder *holder);

/** Return the address just past the bank's entry table, honouring the 16-byte
 * stride selected by flag bit 0 and the 8-byte stride otherwise.
 * Evidence: func_020209d8 uses the result as the base added to each entry's
 * self-relative pointer at +4. */
void *func_02020944(Unk0202092cBank *bank);

/** Select animation `index` and clear the accumulated frame time on success.
 * Evidence: returns func_02020cb0's status and clears +0x10 only when it is
 * non-zero. */
int func_02020ea8(Unk02020f7cAnimation *animation, u32 index);

/** Record a 16-bit value in the active frame state.
 * Evidence: acts only while the +0 state is 1, setting the 0x4 flag and
 * storing the value at +0x10. */
void func_02021070(Unk020210b0Bank *bank, u16 value);

/** Record a pair of words in the active frame state.
 * Evidence: acts only while the +0 state is 1, setting the 0x2 flag and
 * storing the two arguments at +4/+8. */
void func_02021090(Unk020210b0Bank *bank, u32 value0, u32 value1);

/** Bind `resource` to the controller, then refresh its animation state.
 * Evidence: forwards both arguments to func_02020f7c and then calls
 * func_020210e8 with the controller. */
void func_02021214(Unk02020f7cAnimation *animation, const void *resource);

/** Advance the animation by `delta`, then refresh its state when it moved.
 * Evidence: forwards both arguments to func_02020cf4 and only calls
 * func_020210e8 when that tick reports a change. */
void func_0202122c(Unk02020f7cAnimation *animation, u32 delta);

/** Select animation `index`, then refresh its state when the selection worked.
 * Evidence: forwards both arguments to func_02020ea8 and only calls
 * func_020210e8 when that selection reports success. */
void func_0202124c(Unk02020f7cAnimation *animation, u32 index);

/** Return the 48-byte callback record selected by `index`.
 * Evidence: func_02021608 fills the returned record's +0x24/+0x28/+0x2c slots;
 * the record array base is the registry's +8 pointer and the stride is 48. */
Unk020215f0Record *func_020215f0(u32 index);

#endif
