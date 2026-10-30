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
void func_0208a09c(Cri0208995cHandle *handle, Cri0208995cBlockCallback callback,
    void *context)
{
    handle->unk_050 = callback;
    handle->unk_054 = context;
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

typedef struct Cri0208995cGlobals {
    u32 references;
    u32 unk_004;
    u32 unk_008;
    u32 initialized;
} Cri0208995cGlobals;
extern Cri0208995cGlobals data_02175c1c;
extern const u32 data_0214895c[2];
extern void *func_020119c0(void *destination, s32 value, u32 bytes);
extern void func_02086f98(void *player);
extern void func_02089de0(Cri0208995cHandle *handle);
extern void func_02089da0(Cri0208995cHandle *handle);
extern s32 func_02087268(void *player);
extern s32 func_0208733c(void *player);
/* The delinked 02087350 body reads only the player and data words; 02089de0
 * still passes the kind and frame count in r2/r3, so declare all four. */
extern s32 func_02087350(void *player, const u8 *data, s32 kind, s32 frames);
extern s32 func_0208740c(void *player);

/** Normalize the flag at +0x34, as shown by the original conditional moves. */
void func_0208a0ec(Cri0208995cHandle *handle, s32 flag)
{
    if (flag == 0) {
        handle->unk_034 = 0;
    } else {
        handle->unk_034 = 1;
    }
}

/** Decode source bytes +2/+3 in big-endian order into the record count. */
void func_0208a1b4(const u8 *source, Cri0208995cBlock *output)
{
    output->count = (source[2] << 8) | source[3];
}

/** Decrement 02175c1c with word wraparound; its meaning is not established. */
void func_02089a2c(void)
{
    --data_02175c1c.references;
}

/** Clear caller work: the original passes literal size 0x814 to memset. */
void func_02089a8c(void *work)
{
    func_020119c0(work, 0, 0x814);
}

/** Reset the borrowed child, then mark state zero at +9 (instruction evidence). */
void func_02089d84(Cri0208995cHandle *handle)
{
    func_02086f98(handle->player);
    handle->state = 0;
}

/** Clear all 44 bytes of a non-null reader, matching the 0208a520 reset size. */
void func_0208a504(CriBitStream *stream)
{
    if (stream != 0) {
        func_020119c0(stream, 0, 44);
    }
}

/** Dispatch on signed state +9; the original selects only states two and one. */
void func_0208a064(Cri0208995cHandle *handle)
{
    if (handle->state == 2) {
        func_02089de0(handle);
    } else if (handle->state == 1) {
        func_02089da0(handle);
    }
}

/** Read provider words 0214895c/+4 only for the corresponding non-null output. */
void func_0208a100(u32 *first, u32 *second)
{
    if (first != 0) {
        *first = data_0214895c[0];
    }
    if (second != 0) {
        *second = data_0214895c[1];
    }
}


extern u32 data_02175c34;
extern void func_020899ac(void);
extern void func_02086e7c(void);
extern void func_0208a520(CriBitStream *reader, CriBitStreamSource *source);
extern void func_02087054(void *player, CriBitStream *reader);
extern void func_0208706c(void *player);
extern void func_02086f60(void *player);

/** Reset only the counters and sentinels stored by the original 02089bac. */
void func_02089bac(Cri0208995cHandle *handle)
{
    handle->unk_00c = 0;
    handle->unk_01c = 0;
    handle->unk_020 = 0;
    handle->unk_024 = 0;
    handle->unk_028 = 0;
    handle->unk_02c = 0;
    handle->unk_030 = 0x7fffffff;
    handle->unk_038 = -1;
    handle->unk_03c = 0;
    handle->unk_040 = 0;
}

/** 02089d58 resets counters, installs the source and binds the borrowed child. */
void func_02089d58(Cri0208995cHandle *handle)
{
    func_02089bac(handle);
    func_0208a520(handle->reader, handle->source);
    func_02087054(handle->player, handle->reader);
    handle->state = 1;
}

/** 0208997c initializes storage only while the global reference count is zero. */
void func_0208997c(void)
{
    if (data_02175c1c.references == 0) {
        func_020899ac();
    }
    ++data_02175c1c.references;
}

/** 02089b7c calls teardown at count one; arithmetic retains word wraparound. */
void func_02089b7c(void)
{
    if (data_02175c34 == 1) {
        func_02086e7c();
    }
    --data_02175c34;
}

/** The original source method +0x24 gates the state-one to state-two transition. */
void func_02089da0(Cri0208995cHandle *handle)
{
    if (handle->source->vtable->atEnd(handle->source, 1) < 36) {
        return;
    }
    func_0208706c(handle->player);
    func_02087268(handle->player);
    handle->state = 2;
}

/** Runs one decode step of a state-two player.
 *
 * The pending byte count is the source's `atEnd(0)` value divided by the
 * per-frame unit (0208a0a8 / 8); fewer pending frames than 0208a0b8 reports
 * leaves the handle untouched. A finished child (0208733c) first drains
 * 02087268: result one either clears +0x28 or finishes at state three when
 * +0x34 is clear, and result minus one stops the step. Otherwise the source
 * grants one block through `request(0, frames * unit)`, the block is decoded
 * through 02087350, clamped to 0208740c's limit, split by 0208a020 at
 * `size * unit`, optionally delivered through the +0x50 hook, and returned
 * through `release(1)`/`unread(0)`. The counters at +0x20/+0x28/+0x2c/+0x3c
 * accumulate and the reader's consumed bits at +0x24 are refreshed last. */
void func_02089de0(Cri0208995cHandle *handle)
{
    void *player = handle->player;
    s32 unit;
    s32 frames;
    s32 decoded;
    s32 size;
    s32 limit;
    CriBitStreamChunk chunk;
    CriBitStreamChunk rest;

    frames = func_0208a0b8(handle);
    unit = func_0208a0a8(handle) / 8;

    if (handle->parameters[0]->vtable->atEnd(handle->parameters[0], 0) / unit
            < frames) {
        return;
    }
    if (func_0208733c(player) != 0) {
        s32 state = func_02087268(player);
        if (state == 1) {
            if (handle->unk_034 == 0) {
                handle->state = 3;
            } else {
                handle->unk_028 = 0;
            }
            return;
        }
        if (state == -1) {
            return;
        }
    }
    handle->parameters[0]->vtable->request(handle->parameters[0], 0,
        frames * unit, &chunk);
    if (chunk.size / unit != frames) {
        handle->parameters[0]->vtable->unread(handle->parameters[0], 0, &chunk);
        return;
    }
    decoded = func_02087350(player, chunk.data, 0, frames);
    if (handle->unk_020 < 480) {
        size = 0;
    } else {
        size = decoded;
    }
    limit = func_0208740c(handle->player);
    if (size + handle->unk_028 > limit) {
        size = limit - handle->unk_028;
    }
    func_0208a020(&chunk, size * unit, &chunk, &rest);
    if (handle->unk_050 != 0 && size > 0) {
        handle->unk_050(handle->unk_054, 0, chunk.data, chunk.size);
    }
    handle->parameters[0]->vtable->release(handle->parameters[0], 1, &chunk);
    handle->parameters[0]->vtable->unread(handle->parameters[0], 0, &rest);
    handle->unk_020 += decoded;
    handle->unk_024 = (func_0208a890(handle->reader) + 7) / 8;
    handle->unk_028 += size;
    handle->unk_02c += decoded;
    handle->unk_03c += decoded;
    if (handle->unk_038 >= 0 && handle->unk_03c >= handle->unk_038) {
        if (handle->unk_048 != 0) {
            handle->unk_048(handle->unk_04c);
        }
    }
    if (handle->unk_034 != 0) {
        return;
    }
    if (handle->unk_028 >= limit) {
        handle->state = 3;
    }
}

/** Split the two-word byte record, following the original signed comparison. */
void func_0208a020(const CriBitStreamChunk *source, s32 bytes,
    CriBitStreamChunk *part, CriBitStreamChunk *rest)
{
    *part = *source;
    rest->size = part->size;
    if (part->size > bytes) {
        part->size = bytes;
    }
    rest->size -= part->size;
    rest->data = rest->size == 0 ? 0 : part->data + part->size;
}

/** 02089a44 clears the caller extent and copies the global setup words +4/+8. */
Cri0208995cWork *func_02089a44(Cri0208995cWork *work, u32 bytes)
{
    func_020119c0(work, 0, bytes);
    work->unk_004 = work->unk_008 = 64;
    work->unk_010 = data_02175c1c.unk_004;
    work->unk_00c = data_02175c1c.unk_008;
    work->active = 1;
    return work;
}

/** 02089cf8 detaches providers before releasing them, then clears all 88 bytes. */
void func_02089cf8(Cri0208995cHandle *handle)
{
    CriBitStream *reader;
    void *player;
    if (handle == 0) {
        return;
    }
    reader = handle->reader;
    if (reader != 0) {
        handle->reader = 0;
        func_0208a504(reader);
    }
    player = handle->player;
    if (player != 0) {
        handle->player = 0;
        func_02086f60(player);
    }
    func_020119c0(handle, 0, 88);
}

/** Align the two global tables to cache lines and copy backwards, including
 * indices 1024 and 4096, exactly as the original signed-byte loops do. */
void func_020899ac(void)
{
    s32 i;
    s8 *source;
    s8 *destination;
    if (data_02175c1c.initialized != 0) return;
    source = data_02175c2c;
    destination = (s8 *)(((u32)source + 31) & ~31);
    data_02175c1c.unk_004 = (u32)destination;
    for (i = 1024; i >= 0; --i) destination[i] = source[i];
    source = data_02175c30;
    destination = (s8 *)(((u32)source + 31) & ~31);
    data_02175c1c.unk_008 = (u32)destination;
    for (i = 4096; i >= 0; --i) destination[i] = source[i];
    data_02175c1c.initialized = 1;
}

/* Provider word sampled twice by the original setup path. The delink has no
 * symbol for this pointer object, so it must be named in config/arm9/symbols.txt
 * before the TU is marked complete; see DEC-535. */
extern volatile u32 data_0212ed0c;
extern void func_0208d8e8(void **base, u32 *bytes);
extern void func_0208d910(void **base, u32 *bytes);
extern void func_02087ef8(void **base, u32 *bytes);
extern void func_02086e4c(void);
extern void *func_02086ea0(void *work, u32 bytes);

/** 02089ad4 registers four work-area pairs before starting the provider once.
 * The two volatile reads of data_0212ed0c mirror the original's repeated sample
 * of that provider word; their results are not consumed. See DEC-535. */
void func_02089ad4(void)
{
    void *base;
    u32 bytes;
    u32 first = data_0212ed0c;
    u32 second = data_0212ed0c;
    if (data_02175c34 == 0) {
        func_0208d8e8(&base, &bytes);
        func_02089aa4(base, bytes);
        func_0208d910(&base, &bytes);
        func_02089ab0(base, bytes);
        func_02087ef8(&base, &bytes);
        func_02089abc(base, bytes);
        func_0208a100((u32 *)&base, &bytes);
        func_02089ac8(base, bytes);
        func_02086e4c();
    }
    (void)first;
    (void)second;
    ++data_02175c34;
}

/** Decode big-endian fields; +14/+15 are stored at output +60/+61. */
void func_0208a128(const u8 *source, Cri0208995cBlock *output)
{
    const s8 *signedSource = (const s8 *)source;
    output->bytes[0] = signedSource[0];
    output->bytes[1] = signedSource[1];
    output->bytes[2] = signedSource[2];
    output->bytes[3] = signedSource[3];
    output->words[0] = (source[4] << 24) | (source[5] << 16) | (source[6] << 8) | source[7];
    output->words[1] = (source[8] << 24) | (source[9] << 16) | (source[10] << 8) | source[11];
    output->half = (source[12] << 8) | source[13];
    output->type = signedSource[14];
    output->subtype = signedSource[15];
}

/** Decode the two halfwords and four words observed in 0208a1c8. */
void func_0208a1c8(const u8 *source, Cri0208995cRecord *output)
{
    output->halves[0] = (source[0] << 8) | source[1];
    output->halves[1] = (source[2] << 8) | source[3];
    output->words[0] = (source[4] << 24) | (source[5] << 16) | (source[6] << 8) | source[7];
    output->words[1] = (source[8] << 24) | (source[9] << 16) | (source[10] << 8) | source[11];
    output->words[2] = (source[12] << 24) | (source[13] << 16) | (source[14] << 8) | source[15];
    output->words[3] = (source[16] << 24) | (source[17] << 16) | (source[18] << 8) | source[19];
}

/** Decode the signed count, the gated halfword and four signed byte pairs: the
 * first byte of each pair is always copied and only the second is gated by the
 * first being positive, while a nonpositive count leaves just output->half
 * untouched. */
void func_0208a27c(const u8 *source, Cri0208995cPairs *output)
{
    const s8 *signedSource = (const s8 *)source;
    output->count = (source[0] << 8) | source[1];
    if (output->count > 0) {
        output->half = (source[2] << 8) | source[3];
    }
    output->pairs[0] = signedSource[4];
    if (output->pairs[0] > 0) output->pairs[1] = signedSource[5];
    output->pairs[2] = signedSource[6];
    if (output->pairs[2] > 0) output->pairs[3] = signedSource[7];
    output->pairs[4] = signedSource[8];
    if (output->pairs[4] > 0) output->pairs[5] = signedSource[9];
    output->pairs[6] = signedSource[10];
    if (output->pairs[6] > 0) output->pairs[7] = signedSource[11];
}

/** Parses one CRI block: the 0x8000 tag, the big-endian block byte count and,
 * when `block` is non-null, the 16-byte header plus the 20-byte records and
 * 12-byte pair records that follow it.
 *
 * `length` is optional and receives zero on entry and the block byte count
 * once the tag and the first four bytes are known, so a caller can read the
 * payload before supplying storage. Negative returns mean a short or
 * mistagged source (-1: shorter than four bytes, -4: tag is not 0x8000,
 * -2: the declared block does not fit or is smaller than the 22-byte header).
 * A type byte of four adds a 12-byte extension before the record area, and a
 * short remaining extent stops decoding with success, matching the original.
 * See DEC-536. */
s32 func_0208a2fc(const u8 *source, s32 size, u32 *length,
    Cri0208995cBlock *block)
{
    s32 i;
    s32 remaining;
    u16 tag;

    if (length != 0) *length = 0;
    if (size < 4) return -1;
    tag = (source[0] << 8) | source[1];
    if (tag != 0x8000) return -4;
    remaining = (source[2] << 8) | source[3];
    if (length != 0) *length = remaining;
    if (block == 0) return 0;
    if (size < remaining + 4) return -2;
    if (remaining - 6 < 16) return -2;
    func_0208a128(source + 4, block);
    source += 20;
    remaining -= 22;
    if (block->type == 4) {
        source += 12;
        remaining -= 12;
    }
    if (remaining < 4) return 0;
    func_0208a1b4(source, block);
    source += 4;
    if (remaining < block->count * (long)sizeof(Cri0208995cRecord)) return 0;
    for (i = 0; i < block->count; i++) {
        func_0208a1c8(source, &block->record + i);
    }
    remaining -= block->count * (long)sizeof(Cri0208995cRecord);
    for (i = 0; i < block->bytes[3]; i++) {
        if (remaining < 12) return 0;
        func_0208a27c(source, &block->pairs + i);
        source += 12;
        remaining -= 12;
    }
    return 0;
}

/** Align caller storage to eight bytes and initialize a borrowed-source reader;
 * the original requires 44 bytes plus eight bytes of alignment allowance. */
CriBitStream *func_0208a464(CriBitStreamSource *source, void *work, u32 bytes)
{
    CriBitStream *reader;
    s32 first, total;
    if (bytes < 52) return 0;
    reader = (CriBitStream *)(((u32)work + 7) & ~7);
    func_020119c0(reader, 0, 44);
    reader->source = source;
    reader->consumed = 0;
    first = source->vtable->atEnd(source, 1);
    total = first + source->vtable->atEnd(source, 0);
    *(s32 *)reader->pad_014 = total;
    reader->requestBytes = total / 4;
    reader->remaining = 0;
    reader->buffer.data = 0;
    reader->buffer.size = 0;
    reader->cursor = 0;
    reader->unk_000 = (void *)1;
    return reader;
}

/** Reset 44 caller-owned bytes and set the request size to one quarter of the
 * sum returned by source methods +0x24 for kinds one and zero. Null is accepted. */
void func_0208a520(CriBitStream *reader, CriBitStreamSource *source)
{
    s32 first, total;
    if (reader == 0) return;
    func_020119c0(reader, 0, 44);
    reader->source = source;
    reader->consumed = 0;
    first = source->vtable->atEnd(source, 1);
    total = first + source->vtable->atEnd(source, 0);
    *(s32 *)reader->pad_014 = total;
    reader->requestBytes = total / 4;
    reader->remaining = 0;
    reader->buffer.data = 0;
    reader->buffer.size = 0;
    reader->cursor = 0;
    reader->unk_000 = (void *)1;
}

/** Carve an aligned handle, reader and 4688-byte child from caller storage.
 * The original clears the handle before checking child capacity; on failure it
 * resets an already-created reader, and never releases the caller's storage. */
Cri0208995cHandle *func_02089be4(CriBitStreamSource *source, s32 count,
    const u32 *parameters, void *work, u32 bytes)
{
    u32 end;
    Cri0208995cHandle *handle = (Cri0208995cHandle *)(((u32)work + 7) & ~7);
    void *readerWork;
    u8 *next;
    void *childWork;
    s32 i;
    end = (u32)work + bytes;
    func_020119c0(handle, 0, 88);
    readerWork = (void *)(((u32)handle + 95) & ~7);
    next = (u8 *)readerWork + 52;
    if ((u32)next > end) return 0;
    handle->reader = func_0208a464(source, readerWork, 52);
    if (handle->reader == 0) return 0;
    childWork = (void *)(((u32)next + 7) & ~7);
    if ((u32)childWork + 4688 > end) {
        func_0208a504(handle->reader);
        return 0;
    }
    handle->player = func_02086ea0(childWork, 4688);
    if (handle->player == 0) {
        func_0208a504(handle->reader);
        return 0;
    }
    handle->parameterCount = count;
    handle->source = source;
    for (i = 0; i < count; ++i)
        handle->parameters[i] = (CriBitStreamSource *)parameters[i];
    handle->state = 0;
    func_02089bac(handle);
    handle->unk_048 = 0;
    handle->unk_04c = 0;
    handle->unk_050 = 0;
    handle->unk_054 = 0;
    handle->unk_008 = 1;
    return handle;
}
