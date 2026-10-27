#ifndef LIB_0205F70C_H
#define LIB_0205F70C_H
#include "types.h"

/* Borrowed callback state; only the slot and flag observed by 0205fb0c are
 * exposed. The provider retains ownership of the state and its text storage. */
typedef struct Unk05f70cState {
    u32 unk_0000;
    u32 flags;
    u8 pad_0008[8];
    u32 mode;
    u32 text_slot;
    u8 pad_0018[0x10];
    void *font;
    u32 color;
    u8 pad_0030[7];
    s8 limit_x;
    s8 limit_y;
    u8 pad_0039[3];
    u32 unk_003c;
    u8 dirty;
    u8 pad_0041[3];
    u32 unk_0044;
    u8 pad_0048[0x60];
    void *destination;
} Unk05f70cState;

/* Caller-owned source bounds in the provider's pixel coordinate system. */
typedef struct Unk05f70cRect {
    s32 top, bottom, left, right;
} Unk05f70cRect;

/* Copies nonzero source pixels; storage remains owned by the providers. */
void func_0205f718(void *destination, s32 x, s32 y, Unk05f70cRect bounds,
                   void *source, u32 color);
/* Returns consumed halfwords; controls and signed state limits can stop drawing. */
s32 func_0205f7f4(Unk05f70cState *state, const u16 *text, s32 x, s32 y);
/* Forwards creation arguments unchanged; lifetime follows the provider. */
void *func_0205f70c(u32 id, u32 a, u32 b);
/* Polls state and redraws its text if the +0x44 flag was or becomes nonzero. */
void func_0205fb0c(Unk05f70cState *state);
#endif
