#include "types.h"

/* Without interworking the tail call is a plain `b`, not an `ldr ip`/`bx ip` veneer. */
#pragma interworking off

/* Per-channel audio decoder record; layout is in libs/NitroSDK/sdk_0208e1f0.c. */
typedef struct MovieAudioState MovieAudioState;

extern u32 func_0212f634(MovieAudioState *state);

/**
 * Audio block decoder entry for codec == 1: takes the channel's MovieAudioState
 * (the caller has set its source and destination pointers) and returns how far
 * the caller must advance its input cursor. The work is done by the routine at
 * 0x0212f634, reached by a tail branch; that routine has no symbol in
 * config/arm9/symbols.txt. func_0212ee24's only recorded caller is func_0208fe68
 * (libs/NitroSDK/sdk_0208e1f0.c).
 */
u32 func_0212ee24(MovieAudioState *state) {
    return func_0212f634(state);
}
