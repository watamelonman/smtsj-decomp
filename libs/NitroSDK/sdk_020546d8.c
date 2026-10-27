#include "types.h"

/* Borrowed state slot; the provider owns all forty bytes. */
typedef struct Unk0546d8State {
    u32 mode;
    u32 selector;
    union { u32 word; u8 dimensions[4]; } shape;
    u32 format;
    u8 reserved16;
    u8 flag;
    u16 value;
    u32 screenBase;
    u32 charBase;
    void *charData;
    u32 dataSize;
    void *data;
} Unk0546d8State;
extern u32 func_020557cc(const Unk0546d8State *state);
extern Unk0546d8State *func_0205410c(u32 index);
extern void func_02054120(Unk0546d8State *state, u32 mode);
extern void func_02054a98(u32 index, u32 a, u32 b, u32 c, u8 flag, u16 value);
void func_02054af0(u32 index, u32 a, u8 flag, u16 value);

/* G2_SetBG2Control256x16Affine: NitroSDK gx_bgcnt.h and MMIO 0x0400000c
 * establish the fields. Inputs are SDK encodings; preserve priority/mosaic. */
void func_020546d8(u32 size, u32 wrap, u32 screenBase, u32 charBase)
{
    volatile u16 *control = (volatile u16 *)0x0400000c;
    *control = (*control & 0x43) | (size << 14) | (charBase << 2) |
               (screenBase << 8) | (wrap << 13);
}

/* Updates BG control at 0x0400100e, preserving priority and mosaic bits.
 * Evidence: the original halfword load/store and mask 0x43. Inputs are
 * register field values: size (bits 14..15), wrap (13), screen base (8..12). */
void func_02054818(u32 size, u32 wrap, u32 screenBase)
{
    volatile u16 *control = (volatile u16 *)0x0400100e;
    *control = (*control & 0x43) | (size << 14) | 128 |
               (screenBase << 8) | (wrap << 13);
}

/* Updates BG control at 0x0400100c, preserving priority and mosaic bits.
 * Evidence: the original halfword load/store and mask 0x43. Inputs are
 * register field values: size (bits 14..15), wrap (13), screen base (8..12). */
void func_02054840(u32 size, u32 wrap, u32 screenBase)
{
    volatile u16 *control = (volatile u16 *)0x0400100c;
    *control = (*control & 0x43) | (size << 14) | 128 |
               (screenBase << 8) | (wrap << 13);
}

/* Updates BG control at 0x0400000e, preserving priority and mosaic bits.
 * Evidence: the original halfword load/store and mask 0x43. Inputs are
 * register field values: size (bits 14..15), wrap (13), screen base (8..12). */
void func_02054868(u32 size, u32 wrap, u32 screenBase)
{
    volatile u16 *control = (volatile u16 *)0x0400000e;
    *control = (*control & 0x43) | (size << 14) | 128 |
               (screenBase << 8) | (wrap << 13);
}

/* Updates BG control at 0x0400000c, preserving priority and mosaic bits.
 * Evidence: the original halfword load/store and mask 0x43. Inputs are
 * register field values: size (bits 14..15), wrap (13), screen base (8..12). */
void func_02054890(u32 size, u32 wrap, u32 screenBase)
{
    volatile u16 *control = (volatile u16 *)0x0400000c;
    *control = (*control & 0x43) | (size << 14) | 128 |
               (screenBase << 8) | (wrap << 13);
}

/* Updates BG control at 0x0400100e, preserving priority and mosaic bits.
 * Evidence: the original halfword load/store and mask 0x43. Inputs are
 * register field values: size (bits 14..15), wrap (13), screen base (8..12). */
void func_020548b8(u32 size, u32 wrap, u32 screenBase)
{
    volatile u16 *control = (volatile u16 *)0x0400100e;
    *control = (*control & 0x43) | (size << 14) | 132 |
               (screenBase << 8) | (wrap << 13);
}

/* NitroSDK gx_bgcnt.h 16-bit bitmap control layout and MMIO 0x0400100c
 * establish these fields. Inputs fit SDK encodings; preserve priority/mosaic. */
void func_020548e0(u32 size, u32 wrap, u32 screenBase)
{
    volatile u16 *control = (volatile u16 *)0x0400100c;
    *control = (*control & 0x43) | (size << 14) | 132 |
               (screenBase << 8) | (wrap << 13);
}

/* NitroSDK gx_bgcnt.h 16-bit bitmap control layout and MMIO 0x0400000e
 * establish these fields. Inputs fit SDK encodings; preserve priority/mosaic. */
void func_02054908(u32 size, u32 wrap, u32 screenBase)
{
    volatile u16 *control = (volatile u16 *)0x0400000e;
    *control = (*control & 0x43) | (size << 14) | 132 |
               (screenBase << 8) | (wrap << 13);
}

/* NitroSDK gx_bgcnt.h 16-bit bitmap control layout and MMIO 0x0400000c
 * establish these fields. Inputs fit SDK encodings; preserve priority/mosaic. */
void func_02054930(u32 size, u32 wrap, u32 screenBase)
{
    volatile u16 *control = (volatile u16 *)0x0400000c;
    *control = (*control & 0x43) | (size << 14) | 132 |
               (screenBase << 8) | (wrap << 13);
}

/* Resets provider-owned slot zero to mode one; evidence: the two original
 * provider calls with index zero and mode one. No storage is retained. */
void func_02054a80(void)
{
    func_02054120(func_0205410c(0), 1);
}

/* Resets a borrowed indexed slot to mode two, then stores caller fields.
 * Evidence: original stores at +4/+8/+12/+17/+18 after 02054120. */
void func_02054a98(u32 index, u32 a, u32 b, u32 c, u8 flag, u16 value)
{
    Unk0546d8State *state = func_0205410c(index);
    func_02054120(state, 2);
    state->selector = a;
    state->shape.word = c;
    state->format = b;
    state->flag = flag;
    state->value = value;
}

/* Applies the original zero flag and value eight defaults to the indexed
 * provider-owned state slot. Evidence: constants in the original tail call. */
void func_02054ad8(u32 index)
{
    func_02054af0(index, 0, 0, 8);
}

/* Initializes mode two with two cleared words and caller-supplied trailing
 * fields; evidence: func_02054a98 stores these at slot +17 and +18.
 * The provider retains ownership of the indexed slot. */
void func_02054af0(u32 index, u32 a, u8 flag, u16 value)
{
    func_02054a98(index, a, 0, 0, flag, value);
}

/* Orders borrowed slot indices: modes 0/1 last, then flagged slots last,
 * then descending +18 value. Evidence: original unsigned mode comparisons
 * and byte/halfword loads. The provider must accept both indices. */
s32 func_02054ba4(const u32 *left, const u32 *right)
{
    Unk0546d8State *a = func_0205410c(*left);
    Unk0546d8State *b = func_0205410c(*right);
    if (a->mode <= 1) return 1;
    if (b->mode <= 1) return -1;
    if (a->flag != 0) return 1;
    if (b->flag != 0) return -1;
    return b->value - a->value;
}

/* Orders borrowed slot indices with modes 0/1 last, otherwise descending
 * provider size. Evidence: original calls 020557cc for right then left.
 * Both indices must be valid for the state provider. */
s32 func_02054c0c(const u32 *left, const u32 *right)
{
    Unk0546d8State *a = func_0205410c(*left);
    Unk0546d8State *b = func_0205410c(*right);
    u32 size;
    if (a->mode <= 1) return 1;
    if (b->mode <= 1) return -1;
    size = func_020557cc(b);
    return size - func_020557cc(a);
}

extern u32 func_02054a08(const Unk0546d8State *state, u32 large);

/* Initializes bitmap slot mode five, excluding BG0/BG1 on either engine.
 * Evidence: original index switch, mode reset and stores at +4..+18/+32.
 * The provider owns the slot; large selects the size helper's large buffer. */
void func_02054b14(u32 index, u32 size, u32 wrap, u32 large)
{
    Unk0546d8State *state;
    switch (index) {
    case 0: case 1: case 4: case 5: return;
    }
    state = func_0205410c(index);
    func_02054120(state, 5);
    state->format = 1;
    state->selector = size;
    state->shape.word = wrap;
    state->dataSize = func_02054a08(state, large);
    state->flag = 0;
    state->value = state->dataSize >> 10;
    if (state->value == 0) state->value = 1;
}

/* Dispatches bitmap control for BG2/BG3. Evidence: mode-five/six callback
 * tables and mode-seven main BG2 MMIO at 0x0400000c. Storage is borrowed. */
void func_02054958(u32 index, const Unk0546d8State *state, u32 screenBase)
{
    typedef void (*Control)(u32, u32, u32);
    switch (index) {
    case 0: case 1: case 4: case 5: return;
    }
    switch (state->mode) {
    case 5:
        ((Control *)0x0212e270)[index](state->selector, state->shape.word, screenBase);
        break;
    case 6:
        ((Control *)0x0212e2b0)[index](state->selector, state->shape.word, screenBase);
        break;
    case 7:
        if (index == 2) {
            volatile u16 *control = (volatile u16 *)0x0400000c;
            *control = (*control & 0x43) | (state->selector << 14) |
                       (state->shape.word << 13);
        }
        break;
    }
}

/* Dispatches character BG control by slot mode. Evidence: three original
 * callback tables, mode-eight selector adjustment and affine slot switch.
 * All control fields use the provider's unshifted hardware encodings. */
void func_02054704(u32 index, const Unk0546d8State *state, u32 charBase, u32 screenBase)
{
    typedef void (*TextControl)(u32, u32, u32, u32, u32);
    typedef void (*AffineControl)(u32, u32, u32, u32);
    typedef void (*BitmapControl)(u32, u32, u32);
    extern TextControl data_02143a90[];
    u32 affine = 0;
    u32 size, extra;
    switch (index) {
    case 2: case 3: case 6: case 7: affine = 1; break;
    }
    switch (state->mode) {
    case 2: case 8:
        if (state->mode == 8) { size = 0; extra = state->selector; }
        else { size = state->selector; extra = state->shape.word; }
        if (!affine)
            data_02143a90[index](size, state->format, charBase, screenBase, extra);
        else
            ((AffineControl *)0x0212e290)[index](size, state->format, charBase, screenBase);
        break;
    case 3:
        if (affine)
            ((BitmapControl *)0x0212e250)[index](state->selector, state->shape.word, charBase);
        break;
    case 4:
        if (affine)
            ((BitmapControl *)0x0212e250)[index](state->selector, state->shape.word, charBase);
        break;
    }
}
