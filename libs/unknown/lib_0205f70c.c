#include "libs/unknown/lib_0205f70c.h"

extern void *func_0205fb4c(u32 id, u32 a, u32 b);
/* Unmatched text parser remains supplied by the delinked library object. */
extern s32 func_0205f7f4(Unk05f70cState *state, const u16 *text, s32 x, s32 y);
extern void func_02062948(Unk05f70cState *state);
extern const u16 *Unk0d297c_Unk_0d32f8(u32 *slot);

/* Tail-forwards allocation arguments, as the original literal-load thunk does. */
void *func_0205f70c(u32 id, u32 a, u32 b)
{
    return func_0205fb4c(id, a, b);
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
