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
extern void *func_0206190c(void *font);
extern s32 func_02061970(void *font);
extern s32 func_02061ae4(Unk05f70cRect *bounds, void *font, u32 code, s32 mode);
extern s32 func_0204f9fc(u32 code);
extern s32 func_0204f9d8(u32 code);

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

/* Control dispatch and provider calls at 0205f83c establish the text format.
 * Packed units draw low then high byte; providers retain all pixel storage. */
s32 func_0205f7f4(Unk05f70cState *state, const u16 *text, s32 x, s32 y)
{
    void *source = func_0206190c(state->font);
    s32 index = 0;
    s32 row = 0;
    s32 column = 0;
    u32 color = state->color;
    while (!func_0204f9fc(text[index])) {
        if (func_0204f9d8(text[index]) == 1) {
            switch (text[index]) {
            case 0x8001:
                column = 0;
                x = 0;
                row++;
                break;
            case 0x8002:
                state->unk_003c = 0;
                state->mode = 2;
                return index + 1;
            case 0x8003:
                color = text[++index];
                if (!color) color = state->color;
                break;
            case 0x8004:
                index++;
                break;
            }
            index++;
        } else if (text[index] == 0xffff) {
            Unk05f70cRect bounds;
            index++;
            for (;;) {
                u32 high;
                s32 advance, offset;
                if (text[index] == 0xfffe || text[index] == 0) break;
                high = ((s32)text[index] >> 8) & 255;
                /* Original reuses one temporary for low code, then row offset;
                 * keeping that reuse preserves the packed-loop register allocation. */
                offset = text[index] & 255;
                advance = func_02061ae4(&bounds, state->font, offset,
                                        (state->flags & 0x20) == 0);
                offset = row * func_02061970(state->font);
                func_0205f718(state->destination, x, y + offset, bounds, source, color);
                column++;
                x += advance;
                state->dirty = 1;
                if (state->limit_y <= row && state->limit_x <= column) return index + 1;
                if (high) {
                    s32 high_advance = func_02061ae4(&bounds, state->font, high,
                                                    (state->flags & 0x20) == 0);
                    s32 high_offset = row * func_02061970(state->font);
                    func_0205f718(state->destination, x, y + high_offset, bounds, source, color);
                    column++;
                    x += high_advance;
                    state->dirty = 1;
                    if (state->limit_y <= row && state->limit_x <= column) return index + 1;
                }
                index++;
            }
            index++;
        } else {
            Unk05f70cRect bounds;
            s32 advance = func_02061ae4(&bounds, state->font, text[index],
                                       (state->flags & 0x20) == 0);
            s32 offset = row * func_02061970(state->font);
            func_0205f718(state->destination, x, y + offset, bounds, source, color);
            column++;
            x += advance;
            state->dirty = 1;
            index++;
            if (state->limit_y <= row && state->limit_x <= column) break;
        }
    }
    return index;
}

/* Tests +0x44 both before and after polling, preserving redraw on either flag. */
void func_0205fb0c(Unk05f70cState *state)
{
    u32 old = state->unk_0044;
    func_02062948(state);
    if (old || state->unk_0044) {
        const u16 *text = Unk0d297c_Unk_0d32f8(&state->text_slot);
        func_0205f7f4(state, text, 0, 0);
    }
}
