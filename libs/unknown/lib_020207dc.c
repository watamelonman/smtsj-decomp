#include "libs/unknown/lib_020207dc.h"
/** Relocate the bank's self-relative offset table; provider-owned. */
extern void func_02020b54(Unk02020b54Bank *bank);
/** Recompute the playback cursor from the selected animation resource. */
extern int func_02020f1c(Unk02020f7cAnimation *animation);
/** Reset the frame cursor and install the 0x1000 step limits. */
extern void func_020210c0(Unk020210b0Bank *bank);
/** Select an entry in the sequence bank; returns 1 on success. */
extern int func_02020cb0(Unk02020f7cAnimation *animation, u32 index);
/** Advance the controller by `delta`; returns 1 while the animation is live. */
extern int func_02020cf4(Unk02020f7cAnimation *animation, u32 delta);
/** Refresh the controller's derived frame and callback state. */
extern void func_020210e8(Unk02020f7cAnimation *animation);
/** Find a tagged block in borrowed binary resource storage. */
extern void *func_02020b0c(void *resource, u32 signature);
/** Relocate the borrowed cell bank in place. */
extern void func_020209d8(Unk0202092cBank *bank);
/** Fill caller-owned word storage; length is in bytes. */
extern void func_02008644(u32 value, void *destination, u32 length);
/** Callback-record registry addressed by func_020215f0. */
extern Unk02156d1c data_02156d1c;
/** Borrowed controller plus callback slots at +32/+36/+40 and frame at +44.
 * Evidence: the original end handler invokes +40 with +36 and elapsed time. */
typedef struct {
    Unk02020f7cAnimation ctrl;
    u32 type;
    u32 argument;
    void (*callback)(u32, u32);
    u16 frame;
} Unk02020b9cController;
/** Prefer the controller override; zero selects the sequence playback mode. */
static inline s32 PlaybackMode(Unk02020b9cController *a)
{
    return a->ctrl.reserved18 ? a->ctrl.reserved18 : a->ctrl.resource->reserved4[1];
}
/** Handle playback boundaries and clamp the cursor to valid frame storage.
 * Evidence: original 02020b9c toggles direction for modes 3/4, invokes the
 * type-one callback, restarts modes 2/4 and clamps to sequence +12/count. */
void func_02020b9c(Unk02020f7cAnimation *animation)
{
    Unk02020b9cController *a = (Unk02020b9cController *)animation;
    s32 mode = PlaybackMode(a);
    switch (mode) {
    case 3:
    case 4:
        animation->reverse ^= 1;
        if (animation->current <= animation->resource->frames + animation->resource->start - 1) {
            if (a->type == 1) a->callback(a->argument, animation->frameTime);
            mode = PlaybackMode(a);
            if (mode == 2 || mode == 4) func_02020f1c(animation);
            else animation->enabled = 0;
        }
        break;
    default:
        if (a->type == 1) a->callback(a->argument, animation->frameTime);
        mode = PlaybackMode(a);
        if (mode == 2 || mode == 4) func_02020f1c(animation);
        else animation->enabled = 0;
        break;
    }
    const Unk02020cb0Sequence *seq = animation->resource;
    Unk02020cb0Frame *current = animation->current;
    Unk02020cb0Frame *last = seq->frames + seq->count - 1;
    if (current > last) animation->current = last;
    else if (current < seq->frames) animation->current = seq->frames;
}

/** Unpack the CEBK bank at block+8, or clear the output on absence.
 * Evidence: tag 0x4345424b and the relocation call at 02020974. */
int func_02020974(void *resource, Unk0202092cBank **output)
{
    u8 *block = func_02020b0c(resource, 0x4345424b);
    if (block == 0) {
        *output = 0;
        return 0;
    }
    func_020209d8((Unk0202092cBank *)(block + 8));
    *output = (Unk0202092cBank *)(block + 8);
    return 1;
}
/** Return a borrowed cell entry, choosing its stride from flag bit zero.
 * Evidence: 020209b0 bounds by +0 and selects shifts four/three using +2. */
void *func_020209b0(Unk0202092cBank *bank, u32 index)
{
    if (index >= bank->count) {
        return 0;
    }
    if (bank->flags & 1) {
        return (u8 *)bank->entries + index * 16;
    }
    return (u8 *)bank->entries + index * 8;
}
/** Unpack a borrowed CHAR bank, clearing output when the tag is absent.
 * Public source: NNS_G2dGetUnpackedCharacterData in pret/pokediamond
 * arm9/asm/NNS_G2D_g2d_ncg_load.s (same tag, +8 and unpack sequence). */
int func_02020a74(void *resource, Unk02020ab0NCG **output)
{
    u8 *block = func_02020b0c(resource, 0x43484152);
    if (block == 0) {
        *output = 0;
        return 0;
    }
    func_02020ab0((Unk02020ab0NCG *)(block + 8));
    *output = (Unk02020ab0NCG *)(block + 8);
    return 1;
}
/** Select a frame when in range; zero-duration frames leave active unchanged.
 * Evidence: 02020cb0 reads sequence +0/+12 and tests frame halfword +4. */
int func_02020cb0(Unk02020f7cAnimation *animation, u32 index)
{
    const Unk02020cb0Sequence *sequence = animation->resource;
    if (index < sequence->count) {
        Unk02020cb0Frame *frame = &sequence->frames[index];
        animation->current = frame;
        if (frame->duration != 0) {
            animation->active = frame;
        }
        return 1;
    }
    return 0;
}
/** Store two caller-supplied halfwords only for state one.
 * Evidence: 0202104c sets flag 8 at +18 before writing +12/+14. */
void func_0202104c(Unk020210b0Bank *bank, u16 value0, u16 value1)
{
    if (bank->state == 1) {
        bank->flags |= 8;
        bank->field0c = value0;
        bank->field0e = value1;
    }
}
/** Reset the caller-owned frame fields and install Q12 identity limits.
 * Evidence: 020210c0 fills +4..+27 then stores 4096 at +4/+8. */
void func_020210c0(Unk020210b0Bank *bank)
{
    func_02008644(0, &bank->limit0, 24);
    bank->limit0 = 4096;
    bank->limit1 = 4096;
}
/** Restart and enable the controller before refreshing its derived state.
 * Evidence: 0202126c calls the restart provider, writes one at +12, refreshes. */
void func_0202126c(Unk02020f7cAnimation *animation)
{
    func_02020f1c(animation);
    animation->enabled = 1;
    func_020210e8(animation);
}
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
/** Relocate each bank-relative offset; 02020b54 reads count/+4 table in place. */
void func_02020b54(Unk02020b54Bank *bank)
{
    u16 i;
    bank->offsetTable += (u32)bank;
    for (i = 0; i < bank->count; i++)
        ((u32 *)bank->offsetTable)[i] = (u32)((u8 *)bank + ((u32 *)bank->offsetTable)[i]);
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
/** Unpack PLTT storage; NNS_G2dGetUnpackedPaletteData in pokediamond ncl_load. */
int func_02020ac0(void *resource, Unk02020afcNCL **output)
{
    u8 *block = func_02020b0c(resource, 0x504c5454);
    if (block == 0) { *output = 0; return 0; }
    func_02020afc((Unk02020afcNCL *)(block + 8));
    *output = (Unk02020afcNCL *)(block + 8);
    return 1;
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
/** Reset a borrowed callback record's slot and install its argument words.
 * Evidence: 02021608 writes -1/+36 and caller arguments at +40/+44. */
void func_02021608(u32 index, u32 argument0, u32 argument1)
{
    Unk020215f0Record *record = func_020215f0(index);
    record->slot = -1;
    record->argument0 = argument0;
    record->argument1 = argument1;
}

/** Borrowed binary file prefix; header size and block count are byte offsets 12/14. */
typedef struct { u8 reserved[12]; u16 headerSize; u16 count; } Unk02020b0cFile;
/** Borrowed tagged block; size includes the eight-byte block header. */
typedef struct { u32 signature; u32 size; } Unk02020b0cBlock;
/** Find a tagged block; original 02020b0c walks count blocks using their sizes. */
void *func_02020b0c(void *resource, u32 signature)
{
    Unk02020b0cFile *file = resource;
    Unk02020b0cBlock *block = (void *)((u8 *)file + file->headerSize);
    u16 i;
    for (i = 0; i < file->count; i++) {
        if (block->signature == signature) return block;
        block = (void *)((u8 *)block + block->size);
    }
    return 0;
}

/** Initialize controller state; NNS_G2dInitAnimCtrl in pokediamond animation.s. */
void func_02020ec4(Unk02020f7cAnimation *animation)
{
    func_02020f04((Unk02020f04Functor *)((u8 *)animation + 32));
    animation->current = 0; animation->active = 0; animation->reverse = 0;
    animation->enabled = 1; animation->frameTime = 0; animation->speed = 4096;
    animation->reserved18 = 0; animation->resource = 0;
}
/** Restart cursor; NNS_G2dResetAnimCtrlState selects start or last by direction. */
int func_02020f1c(Unk02020f7cAnimation *animation)
{
    u32 forward = animation->speed > 0;
    if (forward ^ animation->reverse)
        animation->current = animation->resource->frames + animation->resource->start;
    else
        animation->current = animation->resource->frames + animation->resource->count - 1;
    animation->active = animation->current;
    animation->frameTime = 0;
    return func_02020cf4(animation, 0);
}
/** Relocate cells, optional transfer bank and extended data; original 020209d8. */
void func_020209d8(Unk0202092cBank *bank)
{
    u8 *base;
    u16 i;
    bank->entries = (u8 *)bank->entries + (u32)bank;
    base = func_02020944(bank);
    for (i = 0; i < bank->count; i++) {
        Unk02020b0cBlock *entry = func_020209b0(bank, i);
        entry->size += (u32)base;
    }
    if (bank->extension != 0) {
        Unk02020b54Bank *extension = (void *)((u8 *)bank->extension + (u32)bank);
        bank->extension = extension;
        extension->offsetTable += (u32)extension;
        bank->extension = extension;
    }
    if (bank->extended != 0) {
        bank->extended = (void *)((u8 *)bank->extended + (u32)bank);
        func_02020964(bank->extended);
    }
}
/** Initialize and bind a cell animation, borrowing resource and cell-bank storage. */
void func_020211d8(Unk020211d8 *object, const void *resource, void *cells)
{
    object->cells = cells; object->index = -1;
    func_020210b0(&object->state, 1);
    func_02020ec4((Unk02020f7cAnimation *)object);
    func_02021214((Unk02020f7cAnimation *)object, resource);
}
/** Provider-owned G2D cache arrays; 02020f8c fills their original fixed extents. */
extern u32 data_02155e5c[], data_0215639c[], data_021568dc[];
extern u32 data_02155d5c[], data_0215629c[], data_021567dc[];
extern u32 data_0215625c[], data_0215679c[], data_02156cdc[];
/** Reset three cache groups: 256 words to 192, then 64 and 16 words to 65535. */
void func_02020f8c(void)
{
    func_02008644(192, data_02155e5c, 1024);
    func_02008644(192, data_0215639c, 1024);
    func_02008644(192, data_021568dc, 1024);
    func_02008644(65535, data_02155d5c, 256);
    func_02008644(65535, data_0215629c, 256);
    func_02008644(65535, data_021567dc, 256);
    func_02008644(65535, data_0215625c, 64);
    func_02008644(65535, data_0215679c, 64);
    func_02008644(65535, data_02156cdc, 64);
}
