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
    u8 parameterCount;                    /* +0x0a: parameter words copied to +0x14 */
    u8 pad_00b;                           /* +0x0b: not touched here */
    u32 unk_00c;                          /* +0x0c: request flag */
    CriBitStreamSource *source;           /* +0x10: installed by func_0208a520 */
    u32 parameters[2];
    u32 unk_01c;
    u32 unk_020;
    s32 unk_024;                          /* +0x24: whole bytes read so far */
    s32 unk_028;                          /* +0x28: accumulated block offset */
    u32 unk_02c;                          /* +0x2c: not touched here */
    u32 unk_030;                          /* +0x30: written by func_0208a0d8 */
    u32 unk_034;                          /* +0x34: normalized caller flag */
    u32 unk_038;
    u32 unk_03c;
    u32 unk_040;
    u32 unk_044;
    u32 unk_048;
    u32 unk_04c;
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

/** Caller-owned output prefix; only the halfword at +0x0e is written. */
typedef struct Cri0208995cOutput {
    u8 pad_000[14];
    u16 unk_00e;
} Cri0208995cOutput;

/** Normalize the caller flag into the word at +0x34. */
void func_0208a0ec(Cri0208995cHandle *handle, s32 flag);
/** Copy the big-endian halfword at source +2 into output +0x0e. */
void func_0208a1b4(const u8 *source, Cri0208995cOutput *output);
/** Decrement the provider-owned counter at 02175c1c. */
void func_02089a2c(void);
/** Clear 0x814 bytes of caller-owned work storage. */
void func_02089a8c(void *work);
/** Reset the child through 02086f98 and clear the handle state byte. */
void func_02089d84(Cri0208995cHandle *handle);
/** Clear a non-null caller-owned bit reader; null is accepted. */
void func_0208a504(CriBitStream *stream);
/** Dispatch states two and one to the existing update providers. */
void func_0208a064(Cri0208995cHandle *handle);
/** Copy the two provider words to independently optional caller outputs. */
void func_0208a100(u32 *first, u32 *second);

/** Caller-owned setup prefix; offsets follow stores in 02089a44. */
typedef struct Cri0208995cWork {
    u8 active;
    u8 pad_001[3];
    u32 unk_004;
    u32 unk_008;
    u32 unk_00c;
    u32 unk_010;
} Cri0208995cWork;

/** Reset counters and sentinel words without changing borrowed providers. */
void func_02089bac(Cri0208995cHandle *handle);
/** Reset the handle and connect its reader/source before setting state one. */
void func_02089d58(Cri0208995cHandle *handle);
/** Initialize global storage on the first reference, then increment its count. */
void func_0208997c(void);
/** Release provider setup on the last reference, then decrement its count. */
void func_02089b7c(void);
/** Start child processing when source method +0x24 reports at least 36 bytes. */
void func_02089da0(Cri0208995cHandle *handle);
/** Split a borrowed byte range at the signed byte limit; outputs must be writable. */
void func_0208a020(const CriBitStreamChunk *source, s32 bytes,
    CriBitStreamChunk *part, CriBitStreamChunk *rest);
/** Clear the supplied byte extent and initialize its setup prefix. */
Cri0208995cWork *func_02089a44(Cri0208995cWork *work, u32 bytes);
/** Release borrowed reader/child through their providers and clear 88 handle bytes. */
void func_02089cf8(Cri0208995cHandle *handle);

/** Caller-owned decoded header; byte offsets follow 0208a128 stores. */
typedef struct Cri0208995cHeader {
    s8 bytes[4];
    u32 words[2];
    u16 half;
    u8 pad_00e[46];
    s8 tail[2];
} Cri0208995cHeader;
/** Caller-owned decoded record; source words are big-endian. */
typedef struct Cri0208995cRecord {
    u16 halves[2];
    u32 words[4];
} Cri0208995cRecord;
/** Caller-owned optional signed byte pairs, gated by the signed count. */
typedef struct Cri0208995cPairs {
    s16 count;
    u16 half;
    s8 pairs[8];
} Cri0208995cPairs;
/** Align and copy global setup tables once; providers retain storage. */
void func_020899ac(void);
/** Register four provider work areas on the first reference. */
void func_02089ad4(void);
/** Decode a 16-byte header into caller-owned storage of at least 62 bytes. */
void func_0208a128(const u8 *source, Cri0208995cHeader *output);
/** Decode a 20-byte big-endian record into caller-owned storage. */
void func_0208a1c8(const u8 *source, Cri0208995cRecord *output);
/** Decode positive-count records, preserving absent optional pair values. */
void func_0208a27c(const u8 *source, Cri0208995cPairs *output);
/** Construct a reader in caller storage; requires 52 bytes including alignment. */
CriBitStream *func_0208a464(CriBitStreamSource *source, void *work, u32 bytes);
/** Reset a non-null reader and bind its borrowed source. */
void func_0208a520(CriBitStream *reader, CriBitStreamSource *source);
/** Construct a player in caller storage; return null if child storage is short.
 * The parameter count must fit the handle's two-word parameter array. */
Cri0208995cHandle *func_02089be4(CriBitStreamSource *source, s32 count,
    const u32 *parameters, void *work, u32 bytes);

#endif
