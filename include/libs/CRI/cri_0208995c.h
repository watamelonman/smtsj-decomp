#ifndef LIBS_CRI_CRI_0208995C_H
#define LIBS_CRI_CRI_0208995C_H

#include "types.h"
#include "libs/CRI/cri_0208a5ac.h"

/** Borrowed handle behind the 0208995c..0208a5ac CRI unit.
 *
 * Only the offsets touched by the reconstructed accessors are named. The
 * bit-reader and bit-source slots are typed because the unit passes them to
 * `func_0208a890` and `func_0208a520`; the remaining bytes stay opaque. */
typedef struct Cri0208995cHandle {
    void *player;                         /* +0x00: borrowed child player */
    CriBitStream *reader;                 /* +0x04: passed to func_0208a890 */
    u8 unk_008;                           /* +0x08: not touched here */
    s8 state;                             /* +0x09: written 1/2/3 and tested */
    u8 pad_00a[2];
    u32 unk_00c;                          /* +0x0c: request flag */
    CriBitStreamSource *source;           /* +0x10: installed by func_0208a520 */
    u8 pad_014[0x10];
    s32 unk_024;                          /* +0x24: whole bytes read so far */
    s32 unk_028;                          /* +0x28: accumulated block offset */
    u32 unk_02c;                          /* +0x2c: not touched here */
    u32 unk_030;                          /* +0x30: written by func_0208a0d8 */
    u8 pad_034[0x1c];
    s32 unk_050;                          /* +0x50: caller parameter */
    s32 unk_054;                          /* +0x54: caller parameter */
} Cri0208995cHandle;

/** Signed state byte at +0x09; 0208a064 dispatches on values 1 and 2. */
s8 func_02089d48(const Cri0208995cHandle *handle);

/** Stores the bit-stream source pointer at +0x10. 02089d58 passes that slot
 * to func_0208a520, which copies it into a CriBitStream's source field. */
void func_02089d50(Cri0208995cHandle *handle, CriBitStreamSource *source);

/** Word at +0x24, the byte count 02089de0 derives from the reader's
 * consumed-bit count. */
s32 func_0208a08c(const Cri0208995cHandle *handle);

/** Word at +0x28, accumulated by 02089de0 after each decoded block. */
s32 func_0208a094(const Cri0208995cHandle *handle);

/** Stores a word at +0x30; exposed through the provider callback 020880bc. */
void func_0208a0d8(Cri0208995cHandle *handle, u32 value);

/** Tail-call wrappers used by the 02089ad4 setup path. 02089ad4 obtains a
 * base/size pair from 0208d8e8, 0208d910 or 02087ef8 and passes both words to
 * each wrapper; only the base reaches the provider (func_02086e18,
 * func_02086e24 and func_02086e34 respectively). */
void func_02089aa4(void *base, u32 size);
void func_02089ab0(void *base, u32 size);
void func_02089abc(void *base, u32 size);

/** Borrow caller storage in the global slots at 02175c30 and 02175c2c. */
void func_0208995c(void *address);
/** Borrow caller storage in the second global slot; no ownership transfer. */
void func_0208996c(void *address);
/** Forward the setup base to provider 02086e40; the size is unused. */
void func_02089ac8(void *base, u32 size);
/** Store the caller pair at +0x50/+0x54, as supplied by 02087f20. */
void func_0208a09c(Cri0208995cHandle *handle, s32 first, s32 second);
/** Query the borrowed child's signed +0x1ab flag through 020873f4. */
s32 func_0208a0a8(const Cri0208995cHandle *handle);
/** Query the frame size through 02087400, forwarding the child pointer. */
s32 func_0208a0b8(const Cri0208995cHandle *handle);
/** Copy eight caller-owned bytes through child provider 0208742c. */
void func_0208a0c8(Cri0208995cHandle *handle, const u8 *source);
/** Set the request word at +0x0c to one; r0 remains the handle. */
Cri0208995cHandle *func_0208a0e0(Cri0208995cHandle *handle);

#endif
