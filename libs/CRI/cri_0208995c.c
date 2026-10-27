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

extern void *data_02175c30;
extern void *data_02175c2c;
extern void func_02086e40(void *address);
extern s32 func_020873f4(void *player);
extern s32 func_02087400(void *player);
extern void func_0208742c(void *player, const u8 *source);

/** Store borrowed storage at 02175c30, the slot read by 0208997c. */
void func_0208995c(void *address)
{
    data_02175c30 = address;
}

/** Store borrowed storage in the distinct 02175c2c global slot. */
void func_0208996c(void *address)
{
    data_02175c2c = address;
}

/** Forward setup storage to 02086e40; like the adjacent wrappers, ignore size. */
void func_02089ac8(void *base, u32 size)
{
    (void)size;
    func_02086e40(base);
}

/** Preserve the two caller parameters in +0x50/+0x54; 02087f20 supplies them. */
void func_0208a09c(Cri0208995cHandle *handle, s32 first, s32 second)
{
    handle->unk_050 = first;
    handle->unk_054 = second;
}

/** Forward the borrowed child at +0 to the signed flag query 020873f4. */
s32 func_0208a0a8(const Cri0208995cHandle *handle)
{
    return func_020873f4(handle->player);
}

/** Forward the child at +0 to 02087400, which returns the frame size. */
s32 func_0208a0b8(const Cri0208995cHandle *handle)
{
    return func_02087400(handle->player);
}

/** Forward the child and eight-byte source to the copy provider 0208742c. */
void func_0208a0c8(Cri0208995cHandle *handle, const u8 *source)
{
    func_0208742c(handle->player, source);
}

/** Set +0x0c to one and preserve r0, also returned through caller 020880c8. */
Cri0208995cHandle *func_0208a0e0(Cri0208995cHandle *handle)
{
    handle->unk_00c = 1;
    return handle;
}
