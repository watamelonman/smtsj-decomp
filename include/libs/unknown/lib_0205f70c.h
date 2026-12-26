#ifndef LIB_0205F70C_H
#define LIB_0205F70C_H
#include "types.h"

/* Borrowed text-renderer state. The offsets cover only the words loaded or
 * stored by the renderer and polling callback at 0205f70c; the provider retains
 * ownership of the state, font, source text and destination pixel storage. */
typedef struct Unk05f70cState {
    u32 unk_0000;
    u32 flags;             /* +0x04: bit 0x20 selects the glyph layout mode */
    u8 pad_0008[8];
    u32 mode;              /* +0x10: set to 2 on the 0x8002 control code */
    u32 text_slot;         /* +0x14: slot whose provider resolves the text pointer */
    u8 pad_0018[0x10];
    void *font;            /* +0x28: provider-owned font handle */
    u32 color;             /* +0x2c: default glyph color */
    u8 pad_0030[7];
    s8 limit_x;            /* +0x37: signed column limit; drawing stops once row >= limit_y and column >= limit_x */
    s8 limit_y;            /* +0x38: signed row limit; drawing stops once row >= limit_y and column >= limit_x */
    u8 pad_0039[3];
    u32 unk_003c;          /* +0x3c: cleared by the 0x8002 control code */
    u8 dirty;              /* +0x40: set after each drawn glyph */
    u8 pad_0041[3];
    u32 unk_0044;          /* +0x44: redraw flag saved around polling */
    u8 pad_0048[0x60];
    void *destination;     /* +0xa8: provider-owned pixel destination */
} Unk05f70cState;

/* Caller-owned source bounds in the provider's pixel coordinate system. */
typedef struct Unk05f70cRect {
    s32 top, bottom, left, right;
} Unk05f70cRect;

/* Copies nonzero source pixels; storage remains owned by the providers. */
void func_0205f718(void *destination, s32 x, s32 y, Unk05f70cRect bounds,
                   void *source, const u32 color);
/* Returns consumed halfwords; controls and signed state limits can stop drawing. */
s32 func_0205f7f4(Unk05f70cState *state, const u16 *text, s32 x, s32 y);
/* Forwards creation arguments unchanged; lifetime follows the provider. */
void *func_0205f70c(u32 id, u32 a, u32 b);
/* Polls state and redraws its text if the +0x44 flag was or becomes nonzero. */
void func_0205fb0c(Unk05f70cState *state);
#endif
