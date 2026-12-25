#ifndef LIBS_CRI_CRI_0208ABA0_H
#define LIBS_CRI_CRI_0208ABA0_H

#include "types.h"

/** Borrowed view of the process-wide CRI state at data_02148da8.
 *
 * Only offset 0x10 is observed by this unit: func_0208ae44 loads it and passes
 * the result to func_0208d2fc, and func_0208af40 treats it as the same voice
 * work area through func_0208d2d8/func_0208d244. The remaining bytes stay
 * opaque because another unit owns the complete layout. */
typedef struct Cri0208aba0State {
    u8 pad_000[0x10];
    void *unk_010;  /* voice work area pointer, see cri_0208d1fc.h */
} Cri0208aba0State;

/** Borrowed view of the 0xe0-byte CRI provider entry allocated by
 * func_0208b4a0.
 *
 * Offsets come from the instructions in this translation unit: +0x58 is the
 * state flag tested by func_0208b8ec, +0x94 is the signed state byte returned
 * by func_0208bac0, and +0xb0/+0xb4/+0xb8 are the three words written by the
 * setter entry points. The entry is caller/provider owned; this unit only
 * reads or writes the listed fields. */
typedef struct Cri0208aba0Entry {
    u8 pad_000[0x58];
    s32 unk_058;    /* state flag: 0 before setup, 1 after func_0208b4fc */
    u8 pad_05c[0x38];
    s8 unk_094;     /* signed state byte returned by func_0208bac0 */
    u8 pad_095[0x1b];
    s32 unk_0b0;    /* first setter word, written by func_0208bb38 */
    s32 unk_0b4;    /* second setter word, written by func_0208bb40 */
    s32 unk_0b8;    /* third setter word, written by func_0208bb48 */
} Cri0208aba0Entry;

/* Empty lock/unlock brackets: the original instructions are only `bx lr`.
 * Wrappers in this and neighbouring CRI units call them around provider work. */
void func_0208ae78(void);
void func_0208ae7c(void);

/* Provider accessors and setters; see libs/CRI/cri_0208aba0.c. */
void *func_0208b418(Cri0208aba0State *state);
s32 func_0208b8ec(Cri0208aba0Entry *entry);
s8 func_0208bac0(Cri0208aba0Entry *entry);
void func_0208bb38(Cri0208aba0Entry *entry, s32 value);
void func_0208bb40(Cri0208aba0Entry *entry, s32 value);
void func_0208bb48(Cri0208aba0Entry *entry, s32 value);

#endif
