#ifndef LIB_0205F70C_H
#define LIB_0205F70C_H
#include "types.h"

/* Borrowed callback state; only the slot and flag observed by 0205fb0c are
 * exposed. The provider retains ownership of the state and its text storage. */
typedef struct Unk05f70cState {
    u8 pad_0000[0x14];
    u32 text_slot;
    u8 pad_0018[0x2c];
    u32 unk_0044;
} Unk05f70cState;

/* Forwards creation arguments unchanged; lifetime follows the provider. */
void *func_0205f70c(u32 id, u32 a, u32 b);
/* Polls state and redraws its text if the +0x44 flag was or becomes nonzero. */
void func_0205fb0c(Unk05f70cState *state);
#endif
