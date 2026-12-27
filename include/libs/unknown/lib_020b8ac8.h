#ifndef LIB_020B8AC8_H
#define LIB_020B8AC8_H

#include "types.h"
#include "libs/unknown/lib_0204e9d8.h"

/* Borrowed command prefix; fields follow stores in 020b8aec/020b8b18.
 * The provider retains ownership and must supply at least 20 bytes. */
typedef struct Unk020b8ac8Command {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u16 selector;
    u16 pad_0e;
    u32 value;
} Unk020b8ac8Command;

/* Borrowed provider prefix; 020b8ac8 exposes the command after its first word. */
typedef struct Unk020b8ac8State {
    void *unk_00;
    Unk020b8ac8Command command;
    u8 pad_18[8];
    Unk04e9d8Request request;
} Unk020b8ac8State;

/* Returns a borrowed command pointer from the current provider. */
Unk020b8ac8Command *func_020b8ac8(void);
/* Queries the current provider's first pointer through 02044ec4. */
u32 func_020b8ad8(void);
/* Stores a truncated selector and full-width value in current provider storage. */
void func_020b8b18(u32 selector, u32 value);
/* Submits the supplied ID with fixed auxiliary values 65535 and 1. */
void func_020b8bc0(u32 id);
/* Publishes command 1 with zero arguments; returns script completion 1. */
s32 func_020b8bfc(void);
/* Publishes command 3 with zero arguments; returns script completion 1. */
s32 func_020b8c3c(void);
/* Publishes command 4 with zero arguments; returns script completion 1. */
s32 func_020b8c58(void);
/* Submits the low halfword of script argument zero; returns completion 1. */
s32 func_020b8c74(void);

/* Writes three command words, reacquiring provider storage before each write. */
void func_020b8aec(u32 command, u32 argument1, u32 argument2);
/* Registers an ID and flag with the current provider word as auxiliary data. */
void func_020b8bd8(u32 id, u32 flag);
/* Publishes command 2 with script argument zero; returns completion 1. */
s32 func_020b8c18(void);
/* Registers the low halfword of argument zero with flag 0; returns 1. */
s32 func_020b8cc8(void);
/* Registers the low halfword of argument zero with flag 1; returns 1. */
s32 func_020b8cec(void);
/* Forwards the low halfword of argument zero to 020ba78c; returns 1. */
s32 func_020b8d4c(void);
/* Submits selector 1 and argument zero, publishes its Boolean result and returns 1. */
s32 func_020b8dd4(void);
/* Submits selector 2 and argument zero, publishes its Boolean result and returns 1. */
s32 func_020b8e00(void);

/* Submits selector 3 and argument zero, publishes the Boolean and returns 1. */
s32 func_020b8e2c(void);
/* Submits selector 5 and argument zero, publishes the Boolean and returns 1. */
s32 func_020b8e58(void);
/* Submits selector 6 and argument zero, publishes the Boolean and returns 1. */
s32 func_020b8e84(void);
/* Submits selector 7 and argument zero, publishes the Boolean and returns 1. */
s32 func_020b8eb0(void);
/* Submits selector 8 and argument zero, publishes the Boolean and returns 1. */
s32 func_020b8edc(void);
/* Submits selector 9 and argument zero, publishes the Boolean and returns 1. */
s32 func_020b8f08(void);
/* Submits selector 10 and argument zero, publishes the Boolean and returns 1. */
s32 func_020b8f34(void);
/* Submits selector 11 and argument zero, publishes the Boolean and returns 1. */
s32 func_020b8f60(void);

/* Borrowed registration slot; a zero ID denotes a free slot (ARM 020b8b78). */
typedef struct Unk020b8ac8Slot {
    u32 id;
    u32 auxiliary;
    u32 flag;
} Unk020b8ac8Slot;

/* Submits four request words and normalizes the provider result to zero or one. */
s32 func_020b8b38(s32 selector, s32 argument, s32 value, s32 flag);
/* Stores in the first zero-ID slot among six; a full table is unchanged. */
void func_020b8b78(u32 id, u32 auxiliary, u32 flag);
/* Registers low halfwords of script arguments zero and one; returns completion 1. */
s32 func_020b8c94(void);
/* Registers two halfword IDs with flags zero and one; returns completion 1. */
s32 func_020b8d10(void);
/* Expands 19 packed halfwords into provider words; returns script completion 1. */
s32 func_020b8d6c(void);

#endif
