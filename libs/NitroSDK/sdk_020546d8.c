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

/* Sorting and allocation workspace for the per-engine BG setup pass. The
 * provider fills the first record; func_02054294 may append free blocks, so
 * the caller-owned copy must hold eight offset/size pairs (68 bytes). */
typedef struct Unk0546d8Banks {
    u32 count;
    struct { u32 start; u32 size; } blocks[8];
} Unk0546d8Banks;

extern u32 func_020557cc(const Unk0546d8State *state);
extern Unk0546d8State *func_0205410c(u32 index);
extern void func_02054120(Unk0546d8State *state, u32 mode);
extern void func_02054a98(u32 index, u32 a, u32 b, u32 c, u8 flag, u16 value);
void func_02054af0(u32 index, u32 a, u8 flag, u16 value);
extern void func_02054140(Unk0546d8Banks *banks, u32 selector);
extern u32 func_02054294(Unk0546d8Banks *banks, u32 size, u32 align,
                         u32 fromStart);
extern void func_02013c68(void *base, s32 count, u32 size,
                          s32 (*compare)(const u32 *, const u32 *));
extern void func_02051d88(u32 engine, u32 mode);
extern void *func_02052ff0(u32 size);
extern u32 data_0212e220[];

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

/* Three-argument bitmap control callback installed by the BG provider. */
typedef void (*Unk0546d8Control)(u32, u32, u32);
extern Unk0546d8Control data_0212e270[];
extern Unk0546d8Control data_0212e2b0[];

/* Dispatches bitmap control for BG2/BG3. Evidence: mode-five/six callback
 * tables at 0x0212e270/0x0212e2b0 and mode-seven main BG2 MMIO 0x0400000c.
 * Storage is borrowed from the state provider. */
void func_02054958(u32 index, const Unk0546d8State *state, u32 screenBase)
{
    switch (index) {
    case 0: case 1: case 4: case 5: return;
    }
    switch (state->mode) {
    case 5:
        data_0212e270[index](state->selector, state->shape.word, screenBase);
        break;
    case 6:
        data_0212e2b0[index](state->selector, state->shape.word, screenBase);
        break;
    case 7:
        if (index == 2) {
            volatile u16 *control = (volatile u16 *)0x0400000c;
            *control = (state->selector << 14) | (*control & 0x43) |
                       (state->shape.word << 13);
        }
        break;
    }
}

/* Character control callback signatures: the text table takes an extra word,
 * the affine tables take four arguments. */
typedef void (*Unk0546d8TextControl)(u32, u32, u32, u32, u32);
typedef void (*Unk0546d8AffineControl)(u32, u32, u32, u32);
extern Unk0546d8TextControl data_02143a90[];
extern Unk0546d8AffineControl data_0212e290[];
extern Unk0546d8Control data_0212e250[];

/* Dispatches character BG control by slot mode. Evidence: callback tables at
 * 0x02143a90/0x0212e290/0x0212e250, the mode-eight selector swap and the
 * affine slot set {2,3,6,7}. Mode 2/8 share the 0x02143a90 table; the affine
 * form drops the stack-passed extra word. Mode 3 and 4 dispatch four-argument
 * setters. All fields are unshifted hardware encodings. */
void func_02054704(u32 index, const Unk0546d8State *state, u32 charBase,
                   u32 screenBase)
{
    u32 affine = 0;
    u32 size;
    u32 extra;
    switch (index) {
    case 2: case 3: case 6: case 7: affine = 1; break;
    }
    switch (state->mode) {
    case 2: case 8:
        size = 0;
        if (state->mode == 8) {
            extra = state->selector;
        } else {
            size = state->selector;
            extra = state->shape.word;
        }
        if (!affine)
            data_02143a90[index](size, state->format, charBase, screenBase,
                                 extra);
        else
            ((Unk0546d8AffineControl *)data_02143a90)[index](
                size, state->format, charBase, screenBase);
        break;
    case 3:
        if (affine)
            ((Unk0546d8AffineControl *)data_0212e290)[index](
                state->selector, state->shape.word, charBase, screenBase);
        break;
    case 4:
        if (affine)
            ((Unk0546d8AffineControl *)data_0212e250)[index](
                state->selector, state->shape.word, charBase, screenBase);
        break;
    }
}

/* Builds both BG engines: chooses the engine mode from the BG2/BG3 state pair,
 * allocates screen and character bases through func_02054294, propagates shared
 * bases to dependent slots, then dispatches each slot and publishes the used
 * banks in DISPCNT. Evidence: the two-engine loop, 40-byte state stride, bank
 * mask table 0x0212e220 and the two DISPCNT MMIO writes. */
void func_02054c60(void)
{
    Unk0546d8Banks banks;
    Unk0546d8State *state;
    Unk0546d8State *other;
    Unk0546d8State *previous;
    u32 slots[4];
    s32 engine;
    s32 base;
    s32 i;
    u32 mode;
    u32 flags;
    s32 j;

    for (engine = 0; engine < 2; engine++) {
        base = engine * 4;
        for (i = 0; i < 4; i++)
            slots[i] = i + base;

        mode = 0;
        state = func_0205410c(slots[2]);
        other = func_0205410c(slots[3]);
        switch (state->mode) {
        case 3:
            mode = (other->mode == 3) ? 2 : 4;
            break;
        case 4:
        case 5:
        case 6:
            mode = 5;
            break;
        case 7:
            mode = 6;
            break;
        default:
            switch (other->mode) {
            case 3:
                mode = 1;
                break;
            case 4:
            case 5:
            case 6:
                mode = 3;
                break;
            }
            break;
        }

        func_02051d88(engine, mode);
        func_02054140(&banks, engine);
        func_02013c68(slots, 4, 4, func_02054ba4);

        for (i = 0; i < 4; i++) {
            state = func_0205410c(slots[i]);
            if (state->mode == 0 || state->mode == 1)
                continue;
            if (state->flag != 0)
                continue;
            state->screenBase =
                func_02054294(&banks, state->value, 16, 0) >> 4;
        }

        func_02013c68(slots, 4, 4, func_02054c0c);

        for (i = 0; i < 4; i++) {
            state = func_0205410c(slots[i]);
            if (state->mode == 0 || state->mode == 1)
                continue;
            if (state->flag != 0)
                continue;
            state->charBase =
                func_02054294(&banks, func_020557cc(state) >> 10, 2, 1) >> 1;
        }

        state = func_0205410c(base);
        flags = 0;
        for (i = 0; i < 4; i++, state++) {
            if (state->mode == 0)
                continue;
            if (state->mode == 1) {
                flags |= data_0212e220[i];
                continue;
            }
            if (state->dataSize != 0)
                state->data = func_02052ff0(state->dataSize);
            if (state->flag != 0) {
                for (j = 0; j < i; j++) {
                    if (state->flag & data_0212e220[j]) {
                        previous = func_0205410c(j + base);
                        state->screenBase = previous->screenBase;
                        state->value = previous->value;
                    }
                }
            }
            switch (state->mode) {
            case 2:
            case 3:
            case 4:
            case 8:
                state->charData = func_02052ff0(func_020557cc(state));
                func_02054704(i + base, state, state->charBase,
                              state->screenBase);
                break;
            case 5:
            case 6:
            case 7:
                func_02054958(i + base, state, state->screenBase);
                break;
            }
            flags |= data_0212e220[i];
        }

        if (engine == 0) {
            *(volatile u32 *)0x04000000 =
                (*(volatile u32 *)0x04000000 & ~0x1f00) | (flags << 8);
        } else {
            *(volatile u32 *)0x04001000 =
                (*(volatile u32 *)0x04001000 & ~0x1f00) | (flags << 8);
        }
    }
}
