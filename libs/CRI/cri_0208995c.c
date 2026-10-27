#include "libs/CRI/cri_0208995c.h"

/* Provider setters in the 02086b70 unit. Each one consumes only its first
 * argument (02086e18 -> 02086c28 stores the base, 02086e24 stores the word in
 * data_02175a08 + 0xc, and 02086e34 forwards to 0208995c), so the setup
 * wrappers below intentionally forward the base only. */
extern void func_02086e18(void *address);
extern void func_02086e24(void *address);
extern void func_02086e34(void *address);

/** Returns the signed byte at +0x09, the player state byte. 02089d58 and
 * 02089d84 write it to 1 and 0, 02089de0 writes 2 or 3, and 0208a064
 * dispatches on those values. */
s8 func_02089d48(const Cri0208995cHandle *handle)
{
    return handle->state;
}

/** Stores the source pointer at +0x10. 02089d58 immediately hands that slot
 * to func_0208a520, whose body installs it into the +0x04 slot of a
 * CriBitStream, so the stored word is a bit-stream source and not arbitrary
 * data. */
void func_02089d50(Cri0208995cHandle *handle, CriBitStreamSource *source)
{
    handle->source = source;
}

/** Returns the +0x24 word. 02089de0 computes it as
 * `(func_0208a890(handle->reader) + 7) / 8`, i.e. the number of whole bytes
 * the bit reader has consumed. */
s32 func_0208a08c(const Cri0208995cHandle *handle)
{
    return handle->unk_024;
}

/** Returns the +0x28 word. 02089de0 adds the current block size to it after
 * decoding, so it is the running byte offset of the player position. */
s32 func_0208a094(const Cri0208995cHandle *handle)
{
    return handle->unk_028;
}

/** Stores a caller word at +0x30. 020880bc exposes this setter as the
 * provider callback at data_02172528; the unit itself never reads the slot,
 * so its meaning is owner-defined (only the store offset is evidence). */
void func_0208a0d8(Cri0208995cHandle *handle, u32 value)
{
    handle->unk_030 = value;
}

/** Tail-call wrapper for the first work area pair. 02089ad4 calls it with the
 * base and the size returned by func_0208d8e8; func_02086e18 records the base
 * in data_02175a04 and ignores the size, which is not used here either. */
void func_02089aa4(void *base, u32 size)
{
    (void)size;
    func_02086e18(base);
}

/** Tail-call wrapper for the second work area pair. 02089ad4 calls it with
 * the base and size returned by func_0208d910; func_02086e24 stores the base
 * in data_02175a08 + 0xc and ignores the size. */
void func_02089ab0(void *base, u32 size)
{
    (void)size;
    func_02086e24(base);
}

/** Tail-call wrapper for the third work area pair. 02089ad4 calls it with
 * the base and size returned by func_02087ef8; func_02086e34 forwards the
 * base to func_0208995c, which stores it in data_02175c30. */
void func_02089abc(void *base, u32 size)
{
    (void)size;
    func_02086e34(base);
}
