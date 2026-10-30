#ifndef LIB_020207DC_H
#define LIB_020207DC_H
#include "types.h"

typedef struct Unk02020b54Bank Unk02020b54Bank;
typedef struct Unk02020964Block Unk02020964Block;

/** Indexed bank view; entries are 16 bytes wide when flag bit 0 is set and
 * 8 bytes wide otherwise.
 * Evidence: func_0202092c loads the u16 limit at +0, the entry array at +4,
 * and scales the index by 16; func_02020944 reads the flag halfword at +2 to
 * choose the 16/8-byte stride. The array remains provider-owned. */
typedef struct {
    u16 count;
    u16 flags;
    void *entries;
    u32 reserved8;
    Unk02020b54Bank *extension;
    u32 reserved10;
    Unk02020964Block *extended;
} Unk0202092cBank;

/** Offset bank reached through the CEBK block selected by func_02020974.
 * Evidence: func_02020b54 loads the u16 entry count at +0 (ldrh [r0]) and the
 * self-relative offset table at +4 (ldr [r0,#4]), then relocates each 32-bit
 * table entry in place. The +2 halfword is not read by the matched code. */
struct Unk02020b54Bank {
    u16 count;
    u16 reserved;
    u32 offsetTable;
};

/** Borrowed wrapper around the bank embedded eight bytes into a resource block.
 * Evidence: func_02020974/func_02020964 address the embedded bank at +8, the
 * same +8 forwarding used by public UnPackExtendedData_. */
struct Unk02020964Block {
    u32 signature;
    u32 size;
    Unk02020b54Bank bank;
};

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

/** Borrowed eight-byte frame; +4 is its duration (02020cb0 ldrh). */
typedef struct {
    void *content;
    u16 duration;
    u16 reserved;
} Unk02020cb0Frame;

/** Borrowed sequence; 02020cb0 bounds the index by +0 and reads frames at +12. */
typedef struct {
    u16 count;
    u16 start;
    u32 reserved4[2];
    Unk02020cb0Frame *frames;
} Unk02020cb0Sequence;

/** Animation controller whose +0x10 word is the accumulated frame time and
 * whose +0x1c word holds the selected animation resource.
 * Evidence: func_02020f1c reads +0x1c as the resource and func_02020f7c stores
 * the new selection there; func_02020ea8 clears +0x10 when the current frame
 * changes. Words this unit does not touch stay reserved. */
typedef struct {
    Unk02020cb0Frame *current;
    Unk02020cb0Frame *active;
    u32 reverse;
    u32 enabled;
    u32 frameTime;
    s32 speed;
    u32 reserved18;
    const Unk02020cb0Sequence *resource;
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

/** Unpack the CEBK bank at block+8, or clear the output on absence.
 * Evidence: tag 0x4345424b and the relocation call at 02020974. */
int func_02020974(void *resource, Unk0202092cBank **output);

/** Return a borrowed cell entry, choosing its stride from flag bit zero.
 * Evidence: 020209b0 bounds by +0 and selects shifts four/three using +2. */
void *func_020209b0(Unk0202092cBank *bank, u32 index);

/** Unpack a borrowed CHAR bank, clearing output when the tag is absent.
 * Public source: NNS_G2dGetUnpackedCharacterData in pret/pokediamond
 * arm9/asm/NNS_G2D_g2d_ncg_load.s (same tag, +8 and unpack sequence). */
int func_02020a74(void *resource, Unk02020ab0NCG **output);

/** Select a frame when in range; zero-duration frames leave active unchanged.
 * Evidence: 02020cb0 reads sequence +0/+12 and tests frame halfword +4. */
int func_02020cb0(Unk02020f7cAnimation *animation, u32 index);

/** Store two caller-supplied halfwords only for state one.
 * Evidence: 0202104c sets flag 8 at +18 before writing +12/+14. */
void func_0202104c(Unk020210b0Bank *bank, u16 value0, u16 value1);

/** Reset the caller-owned frame fields and install Q12 identity limits.
 * Evidence: 020210c0 fills +4..+27 then stores 4096 at +4/+8. */
void func_020210c0(Unk020210b0Bank *bank);

/** Restart and enable the controller before refreshing its derived state.
 * Evidence: 0202126c calls the restart provider, writes one at +12, refreshes. */
void func_0202126c(Unk02020f7cAnimation *animation);

/** Reset a borrowed callback record's slot and install its argument words.
 * Evidence: 02021608 writes -1/+36 and caller arguments at +40/+44. */
void func_02021608(u32 index, u32 argument0, u32 argument1);

/** Borrowed cell-animation object; original 020211d8 writes +52/+56/+60. */
typedef struct { u8 controller[52]; void *cells; s32 index; Unk020210b0Bank state; } Unk020211d8;

/** Unpack a borrowed PLTT block, clearing output on failure. */
int func_02020ac0(void *resource, Unk02020afcNCL **output);
/** Find a block by signature in a borrowed binary resource. */
void *func_02020b0c(void *resource, u32 signature);
/** Relocate the caller's bank-relative offset table in place, exactly once. */
void func_02020b54(Unk02020b54Bank *bank);
/** Initialize caller-owned controller storage, including its inline callback at +32. */
void func_02020ec4(Unk02020f7cAnimation *animation);
/** Restart the selected sequence according to speed and direction; return tick status. */
int func_02020f1c(Unk02020f7cAnimation *animation);
/** Relocate borrowed cell-bank entries and optional extensions in place, exactly once. */
void func_020209d8(Unk0202092cBank *bank);
/** Bind borrowed sequence and cell-bank storage to the caller-owned animation object. */
void func_020211d8(Unk020211d8 *object, const void *resource, void *cells);
/** Reset provider-owned G2D cache arrays to their initial sentinel values. */
void func_02020f8c(void);

/** Handle a reached playback boundary; storage and callback remain provider-owned.
 * Modes 3/4 reverse direction and modes 2/4 restart; the cursor is clamped. */
void func_02020b9c(Unk02020f7cAnimation *animation);

#endif
