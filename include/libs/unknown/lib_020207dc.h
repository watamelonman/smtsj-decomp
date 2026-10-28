#ifndef LIB_020207DC_H
#define LIB_020207DC_H
#include "types.h"

/** Indexed bank view; entries are addressed by a 16-byte stride.
 * Evidence: func_0202092c loads the u16 limit at +0, the entry array at +4,
 * and scales the index by 16. The array remains provider-owned. */
typedef struct {
    u16 count;
    u16 attribute;
    void *entries;
} Unk0202092cBank;

/** Block prefix of the "CEBK" resource selected by func_02020974.
 * Evidence: func_02020974/func_02020964 address the embedded bank at +8, and
 * func_02020b54 relocates the self-relative offset table at bank+4. */
typedef struct {
    u32 signature;
    u32 size;
    u32 offsetTable;
    u32 count;
} Unk02020b54Bank;

/** Borrowed wrapper around the bank embedded eight bytes into a resource block. */
typedef struct {
    u32 signature;
    u32 size;
    Unk02020b54Bank bank;
} Unk02020964Block;

/** "CHAR" resource bank; +0x14 holds a self-relative pointer.
 * Evidence: func_02020a74 returns block+8, and func_02020ab0 adds the bank
 * address to the word at +0x14 during unpacking. */
typedef struct {
    u8 reserved[0x14];
    u32 pointer14;
} Unk02020ab0Bank;

/** "PLTT" resource bank; +0xc holds a self-relative pointer.
 * Evidence: func_02020ac0 returns block+8, and func_02020afc adds the bank
 * address to the word at +0xc during unpacking. */
typedef struct {
    u8 reserved[0xc];
    u32 pointer0c;
} Unk02020afcBank;

/** Animation state whose +0x1c word selects the current animation resource.
 * Evidence: func_02020f1c reads +0x1c as the resource and func_02020f7c
 * stores the new selection before restarting playback. */
typedef struct {
    u8 reserved[0x1c];
    const void *resource;
} Unk02020f7cAnimation;

/** Frame bank whose +0 word is the active entry.
 * Evidence: func_020210b0 stores its value at +0, while the tail-called
 * func_020210c0 clears the 0x18-byte frame range at +4 and initializes the
 * two 0x1000 limits there. */
typedef struct {
    void *current;
    u8 reserved[0x18];
} Unk020210b0Bank;

/** Cleared animation cursor block; the u16 at +0xc keeps the structure at
 * 20 bytes without implying a fourth word. */
typedef struct {
    u32 current;
    u32 previous;
    u32 flags;
    u16 state;
} Unk02020f04Cursor;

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
 * Evidence: the same +8 adjustment opens func_02020974 (CEBK block loader)
 * before it unpacks via func_020209d8. */
void func_02020964(Unk02020964Block *block);

/** Convert the self-relative "CHAR" bank pointer at +0x14 to an absolute one.
 * Evidence: pairing with func_02020a74 ("CHAR" loader) and the stored
 * `field += bank` sequence. */
void func_02020ab0(Unk02020ab0Bank *bank);

/** Convert the self-relative "PLTT" bank pointer at +0xc to an absolute one.
 * Evidence: pairing with func_02020ac0 ("PLTT" loader) and the stored
 * `field += bank` sequence. */
void func_02020afc(Unk02020afcBank *bank);

/** Select `resource`, then restart playback from the new animation's bounds.
 * Evidence: stores +0x1c and tail-calls func_02020f1c, which reads that field. */
void func_02020f7c(Unk02020f7cAnimation *animation, const void *resource);

/** Select `value` in the frame bank, then reset its two frame pointers.
 * Evidence: clears +0 here and func_020210c0 clears +0x18 starting at +4. */
void func_020210b0(Unk020210b0Bank *bank, void *value);

/** Clear the animation cursor block: three words and the u16 state.
 * Evidence: four consecutive stores at +0/+4/+8/+0xc in the original. */
void func_02020f04(Unk02020f04Cursor *cursor);

/** Read the animation state pointer held through this handle.
 * Evidence: the original performs two dependent word loads at +4 and +0. */
void *func_02020ce8(Unk02020ce8Holder *holder);

#endif
