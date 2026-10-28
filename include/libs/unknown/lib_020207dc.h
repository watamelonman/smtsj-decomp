#ifndef LIB_020207DC_H
#define LIB_020207DC_H
#include "types.h"

/** Indexed bank view; entries are addressed by a 16-byte stride.
 * Evidence: func_0202092c loads the u16 limit at +0, the entry array at +4,
 * and scales the index by 16. The +2 halfword is read only by the neighboring
 * func_02020944, so it stays reserved here. The array remains provider-owned. */
typedef struct {
    u16 count;
    u16 reserved;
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

/** Animation controller whose +0x1c word holds the selected animation resource.
 * Evidence: func_02020f1c reads +0x1c as the resource and func_02020f7c stores
 * the new selection there before restarting playback. */
typedef struct {
    u8 reserved[0x1c];
    const void *resource;
} Unk02020f7cAnimation;

/** Frame state whose +0 word is the active entry.
 * Evidence: func_020210b0 stores its value at +0, while the tail-called
 * func_020210c0 clears the 0x18-byte range at +4 and sets the two 0x1000
 * limits there. */
typedef struct {
    void *current;
    u8 reserved[0x18];
} Unk020210b0Bank;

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
 * Evidence: clears +0 here and func_020210c0 clears 0x18 bytes at +4 and sets
 * +4/+8 to 0x1000. */
void func_020210b0(Unk020210b0Bank *bank, void *value);

/** Clear the callback functor: three words and the u16 at +0xc.
 * Public identity: NNS_G2dInitAnimCallBackFunctor (NNS_G2D_g2d_animation.s). */
void func_02020f04(Unk02020f04Functor *functor);

/** Read the animation state pointer held through this handle.
 * Evidence: the original performs two dependent word loads at +4 and +0. */
void *func_02020ce8(Unk02020ce8Holder *holder);

#endif
