#ifndef GUARD_LIBS_NITROSDK_SDK_020519E8_H
#define GUARD_LIBS_NITROSDK_SDK_020519E8_H

#include "types.h"

/* Opaque SDK context whose +0x48 member func_020519e8 returns. The layout is
 * private to libs/NitroSDK/sdk_020519e8.c; callers only hold the pointer. */
typedef struct Unk0519e8Context Unk0519e8Context;

/* Borrowed pointer at +0x48 of the context; see the implementation comment
 * for the caller evidence (the result is released through func_02053000). */
void *func_020519e8(Unk0519e8Context *context);

/* Forwards (context, path) to the SDK path helper func_0200bc70. Returns its
 * success flag. */
int func_020519f0(void *context, const char *path);

/* Releases the supplied block through the SDK helper func_0200c754. Returns
 * its success flag (always 1 in the current implementation). */
int func_02051b0c(void *block);

/* Returns the global FS handle at data_0215f03c + 0x24, or zero when the FS
 * subsystem has not installed one. Callers only test it (they never
 * dereference it), so it is typed as a 32-bit handle. */
u32 func_02051ba4(void);

/* Returns the status word at data_021437dc (callers compare it with 0 or 1). */
u32 func_020523a8(void);

/* Overwrites the global FS byte flag at data_0215f03c + 0x44. */
void func_020524f0(u8 value);

/* Reads the global FS byte flag at data_0215f03c + 0x44. */
u8 func_02052500(void);

/* Reads the signed byte at data_0215f48c + 0x0c. */
s8 func_02052624(void);

#endif
