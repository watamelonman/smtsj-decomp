#include "libs/unknown/lib_0205f70c.h"

extern void *func_0205fb4c(u32 id, u32 a, u32 b);
extern void func_02062948(Unk05f70cState *state);
extern const u16 *Unk0d297c_Unk_0d32f8(u32 *slot);

/* Tail-forwards allocation arguments, as the original literal-load thunk does. */
void *func_0205f70c(u32 id, u32 a, u32 b)
{
    return func_0205fb4c(id, a, b);
}

extern u32 func_0205a18c(void *source, u16 x, u16 y);
extern void func_02056008(void *destination, s32 x, s32 y, u32 color);

/* The loads and calls at 0205f794 establish transparent-zero pixel copying. */
void func_0205f718(void *destination, s32 x, s32 y, Unk05f70cRect bounds,
                   void *source, const u32 color)
{
    s32 width = bounds.right - bounds.left;
    s32 height = bounds.bottom - bounds.top;
    s32 row, column;
    row = 0;
    if (height <= 0) return;
    {
      u32 pixel_color = color;
      do {
        for (column = 0; column < width; column++) {
            if (func_0205a18c(source, (u16)(bounds.left + column),
                             (u16)(bounds.top + row))) {
                func_02056008(destination, x + column, y + row, pixel_color);
            }
        }
      } while (++row < height);
    }
}

/* The +0x14 slot and +0x44 loads at 0205fb0c establish the borrowed state
 * view; polling can set or clear the redraw flag, so both values are tested. */
void func_0205fb0c(Unk05f70cState *state)
{
    u32 old = state->unk_0044;
    func_02062948(state);
    if (old || state->unk_0044) {
        const u16 *text = Unk0d297c_Unk_0d32f8(&state->text_slot);
        func_0205f7f4(state, text, 0, 0);
    }
}
