/* Partial CRI work-area view for the translation unit that spans
 * 0x0207ca2c..0x0207d7e0. These entry points only touch the fields
 * established by their delinked ARM loads and stores, so the remaining bytes
 * stay opaque and the unit keeps linking from the delink until a human marks
 * it `complete` in config/arm9/delinks.txt. */
#include "types.h"

/** Two-word byte range used by the codec's buffer exchange calls. The pair is
 * also what func_020820d8 splits at a byte offset, so the layout is fixed by
 * that callee (`stm r2,{r0,ip}` at 020820d8). Both words are caller-owned. */
typedef struct Cri0207ca2cBlock {
    u8 *ptr;
    s32 size;
} Cri0207ca2cBlock;

/** Stream object borrowed through player+8. Its vtable slots at +0x18..+0x24
 * are the push/pull/release/status entries invoked by this unit; only the
 * offsets observed in the original calls are named. */
typedef struct Cri0207ca2cStreamOps {
    u8 pad_00[0x18];
    s32 (*read)(void *self, s32 mode, u32 size, Cri0207ca2cBlock *block);
    s32 (*release)(void *self, s32 mode, Cri0207ca2cBlock *block);
    s32 (*submit)(void *self, s32 mode, Cri0207ca2cBlock *block);
    s32 (*status)(void *self, s32 mode);
} Cri0207ca2cStreamOps;

/** Borrowed stream handle: its first word is the vtable pointer read by the
 * call sites in this unit. */
typedef struct Cri0207ca2cStream {
    const Cri0207ca2cStreamOps *ops;
} Cri0207ca2cStream;

/** One decoder channel reached from player+0x0c. Only the vtable pointer at +0
 * is observed here; channel storage belongs to the caller. */
typedef struct Cri0207ca2cChannelOps {
    u8 pad_00[0x18];
    s32 (*read)(void *self, s32 mode, u32 size, Cri0207ca2cBlock *block);
    s32 (*release)(void *self, s32 mode, Cri0207ca2cBlock *block);
    s32 (*submit)(void *self, s32 mode, Cri0207ca2cBlock *block);
    s32 (*status)(void *self, s32 mode);
} Cri0207ca2cChannelOps;

typedef struct Cri0207ca2cChannel {
    const Cri0207ca2cChannelOps *ops;
} Cri0207ca2cChannel;

/** Borrowed codec work-area prefix. Offsets +0x2c..+0x4c are read or written by
 * the accessors below; +0x48/+0x4c are the callback/context pair installed by
 * func_0207d75c (caller func_0207f9e8 passes func_0207fa6c and its object).
 * The state halfword at +0x98 and the flag at +0x9a are read here. */
typedef struct Cri0207ca2cWork {
    u8 pad_000[0x2c];
    s32 unk_02c;
    s32 unk_030;
    s32 unk_034;
    s32 unk_038;
    s32 unk_03c;
    s32 unk_040;
    s32 unk_044;
    void *unk_048;
    void *unk_04c;
    u8 pad_050[0x48];
    s16 unk_098;
    s16 unk_09a;
} Cri0207ca2cWork;

/** Player record at data_02172dac[4] (stride 0xb4, also cleared by
 * func_0207c82c). Offsets are the ones touched by this unit: the work handle
 * and stream at +4/+8, two channel pointers, the input block at +0x14, the
 * per-channel blocks at +0x1c/+0x24, the position words at +0x2c..+0x44, the
 * callback pairs at +0x48 and +0x50/+0x58, a 64-byte header buffer at +0x60
 * and the counters at +0xa0..+0xb0. */
typedef struct Cri0207ca2cPlayer {
    s8 unk_00;
    s8 unk_01;
    s8 unk_02;
    s8 unk_03;
    void *work;
    Cri0207ca2cStream *stream;
    Cri0207ca2cChannel *channel[2];
    Cri0207ca2cBlock in_block;
    Cri0207ca2cBlock channel_block[2];
    s32 unk_2c;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3c;
    s32 unk_40;
    s32 unk_44;
    void (*unk_48)(void *context);
    void *unk_4c;
    void (*unk_50)(void *context, s32 state, s32 format, u32 word,
                   u32 length);
    void *unk_54;
    void (*unk_58)(void *context, s32 index, u8 *data, s32 size);
    void *unk_5c;
    u8 buf_60[0x40];
    s32 unk_a0;
    s32 unk_a4;
    s32 unk_a8;
    s32 unk_ac;
    s32 unk_b0;
} Cri0207ca2cPlayer;

/** Module hooks around one func_0207d6c4 sweep. The +4/+8 pair runs before
 * the player loop, the +0/+0x10 pair after it. */
typedef struct Cri0207ca2cModule {
    void (*end)(void *context);
    void *begin_context;
    void (*begin)(void *context);
    u8 pad_0c[4];
    void *end_context;
} Cri0207ca2cModule;

/* Query entry points called with the borrowed codec work area; all are defined
 * in cri_02079ea0.c / cri_0207a8d0.c except where noted. */
extern s32 func_0207a690(void *work, const u8 *data, s32 size);
extern s32 func_0207a6e4(void *work);
extern s32 func_0207a6ec(void *work);
extern s32 func_0207a6f4(void *work);
extern s32 func_0207a6fc(void *work);
extern s32 func_0207a720(void *work);
extern s32 func_0207a728(void *work);
extern u32 func_0207a738(void *work);
extern u32 func_0207a8e4(void *work);
extern void func_0207a5ec(void *work);
extern void func_0207a8ec(void *work, void *data, s32 size);
extern void func_0207a958(void *work);
extern void func_0207a988(void *work);
extern void func_0207a8d0(void *work, s32 value);
extern void func_0207ad3c(void *work);
extern void *func_0207a0cc(void);
/* Buffer and session helpers defined in neighbouring CRI units. */
extern void func_020820d8(Cri0207ca2cBlock *source, s32 offset,
                         Cri0207ca2cBlock *first, Cri0207ca2cBlock *second);
extern void func_020119a0(void *destination, const void *source, u32 size);
extern void *func_020119c0(void *destination, int value, u32 size);
extern s32 func_0207b70c(const u8 *data, s32 size, s16 *out);
extern void func_0207c23c(const char *message, const char *detail);
extern s32 func_020815b0(void *source);
extern void func_0207ae14(void);
extern void func_0207ae20(void);
/* Same-unit providers still linked from the delink. */
extern void func_0207cd80(Cri0207ca2cPlayer *self);
extern void func_0207d190(Cri0207ca2cPlayer *self);
extern void func_0207d3a0(Cri0207ca2cPlayer *self);
extern void func_0207d478(Cri0207ca2cPlayer *self);
extern void func_0207d5a8(Cri0207ca2cPlayer *self);
extern u32 func_0207d7c0(Cri0207ca2cPlayer *self);
extern u32 func_0207d7d0(Cri0207ca2cPlayer *self);
extern u32 func_0207d8fc(const void *state);

extern const char data_02145e40[];
extern const char data_02145e60[];
extern const char data_02145e84[];
extern const char data_02145ea8[];
extern Cri0207ca2cModule data_02172d98;
extern Cri0207ca2cPlayer data_02172dac[4];

/** Reads one header-sized block and dispatches on the codec state
 * (0207ca2c). Leading zero padding is submitted first, then the stream
 * parser func_0207a690 consumes the header. A positive length shorter than
 * the block is the header size: state 2 copies up to 64 header bytes into the
 * player's +0x60 buffer and the remainder is either submitted (unknown state)
 * or released (stream states 10/11/12/15/20). A negative result from the
 * parser is cleared when the work flag at +0x9a is set, otherwise the error
 * pair is reported and state 4 is entered. All storage is caller-owned. */
void func_0207ca2c(Cri0207ca2cPlayer *self)
{
    Cri0207ca2cBlock block;
    Cri0207ca2cBlock prefix;
    void *work = self->work;
    Cri0207ca2cStream *stream = self->stream;
    s32 zeroes;
    s32 status;
    s32 size;
    s32 state;

    stream->ops->read(stream, 1, 0xc800, &block);
    zeroes = 0;
    while (zeroes < block.size) {
        if (((s8 *)block.ptr)[zeroes] != 0)
            break;
        zeroes++;
    }
    func_020820d8(&block, zeroes, &prefix, &block);
    stream->ops->submit(stream, 0, &prefix);
    if (block.size < 16) {
        stream->ops->release(stream, 1, &block);
        return;
    }

    status = func_0207a690(work, block.ptr, block.size);
    if (status == 0 || status > block.size) {
        stream->ops->release(stream, 1, &block);
        return;
    }
    if (status < 0) {
        if (((Cri0207ca2cWork *)work)->unk_09a != 0) {
            func_0207a5ec(work);
            status = 0;
        } else {
            stream->ops->release(stream, 1, &block);
            if (func_0207a0cc() == 0)
                func_0207c23c(data_02145e40, data_02145e60);
            self->unk_01 = 4;
            return;
        }
    }

    self->unk_a0 = status;
    if (self->unk_50 != 0) {
        self->unk_50(self->unk_54, func_0207a6ec(work),
                     func_0207a6fc(work), func_0207a6f4(work),
                     func_0207a738(work));
    }
    if (func_0207a6ec(work) == 4)
        self->unk_03 = 1;
    if (func_0207a6ec(work) == 2) {
        size = block.size;
        if (size >= 64)
            size = 64;
        func_020119a0(self->buf_60, block.ptr, size);
    }

    state = func_0207a6ec(work);
    if (state == 10 || state == 11 || state == 12 || state == 20 ||
        state == 15) {
        stream->ops->release(stream, 1, &block);
    } else {
        func_020820d8(&block, status, &block, &prefix);
        stream->ops->submit(stream, 0, &block);
        stream->ops->release(stream, 1, &prefix);
    }
    self->unk_01 = 2;
}

/** Fills the player's buffers with silence and accounts for the consumed
 * samples (0207ccb0). This is the callback installed by func_0207a6d8: each
 * channel reads a pending block at mode 0 with size 0x4000, then the first
 * channel's block establishes the byte offset and sample count. The output
 * pointers are caller-owned; the third reports 0x1fffffff while the player
 * limit is unset. Ends by calling func_0207a6e4(work). */
void func_0207ccb0(Cri0207ca2cPlayer *self, s32 *first, s32 *second,
                   s32 *third)
{
    Cri0207ca2cChannel *channel = self->channel[0];
    s32 i;
    s32 samples;

    for (i = 0; i < func_0207a6fc(self->work); i++) {
        self->channel[i]->ops->read(self->channel[i], 0, 0x4000,
                                    &self->channel_block[i]);
    }
    *first = ((s32)self->channel_block[0].ptr - func_020815b0(channel)) / 2;
    samples = self->channel_block[0].size / 2;
    if (self->unk_38 <= samples)
        samples = self->unk_38;
    *second = samples;
    if (self->unk_3c >= 0)
        *third = self->unk_3c - self->unk_40;
    else
        *third = 0x1fffffff;
    func_0207a6e4(self->work);
}

/** Advances the stream reader through the codec header (0207cd80). It runs the
 * +0x3c/+0x40 completion callback when the stream is finished, polls a
 * one-shot stream status, reads and validates the 0x8001 header, then skips
 * zero padding until real data arrives. The per-frame path trims the input
 * block to the remaining stream length and finally hands the block to
 * func_0207a8ec before starting the work area. All storage is caller-owned. */
void func_0207cd80(Cri0207ca2cPlayer *self)
{
    Cri0207ca2cStream *stream = self->stream;
    void *work = self->work;
    Cri0207ca2cBlock tail;
    s32 status;
    s32 finished = 0;
    s32 zeroes;
    s32 size;
    s32 total;
    s32 state;
    s16 header;
    s16 raw;

    if (self->unk_3c >= 0 && self->unk_40 >= self->unk_3c) {
        if (self->unk_48 != 0)
            self->unk_48(self->unk_4c);
    }

    if (self->unk_03 == 1) {
        if (stream->ops->status(stream, 1) == 0) {
            self->unk_01 = 3;
            return;
        }
    }

    stream->ops->read(stream, 1, 0x7fffffff, &self->in_block);
    if (func_0207a6ec(work) == 0 && self->in_block.size >= 4) {
        raw = *(s16 *)self->in_block.ptr;
        if ((u16)(s16)(((raw >> 8) & 255) | ((raw << 8) & 0xff00)) == 0x8001) {
            self->unk_01 = 3;
            status = func_0207b70c(self->in_block.ptr, self->in_block.size,
                                   &header);
            if (status == 0) {
                if (header > self->in_block.size) {
                    stream->ops->release(stream, 1, &self->in_block);
                    return;
                }
                func_020820d8(&self->in_block, header, &self->in_block, &tail);
                stream->ops->submit(stream, 0, &self->in_block);
                stream->ops->release(stream, 1, &tail);
            }

            if (self->unk_a4 == 0)
                return;
            for (;;) {
                stream->ops->read(stream, 1, 0x7fffffff, &self->in_block);
                size = self->in_block.size;
                if (size == 0)
                    return;
                zeroes = 0;
                while (zeroes < size) {
                    if (((s8 *)self->in_block.ptr)[zeroes] != 0)
                        break;
                    zeroes++;
                }
                func_020820d8(&self->in_block, zeroes, &self->in_block, &tail);
                stream->ops->submit(stream, 0, &self->in_block);
                stream->ops->release(stream, 1, &tail);
                if (zeroes < size)
                    return;
            }
        }
    }

    total = func_0207d7d0(self);
    if (self->unk_34 >= total) {
        if (func_0207a6ec(work) != 1 || func_0207d8fc(self) != 1)
            finished = 1;
    } else if (func_0207a6ec(work) == 10) {
        if (self->unk_34 > 0 && self->unk_34 + 0x240 >= total)
            finished = 1;
        if (total <= 0)
            finished = 1;
    }
    if (finished != 0) {
        self->unk_01 = 3;
        stream->ops->release(stream, 1, &self->in_block);
        return;
    }

    state = func_0207d7c0(self);
    size = self->channel[0]->ops->status(self->channel[0], 0) / 2;
    if (state > size) {
        stream->ops->release(stream, 1, &self->in_block);
        return;
    }

    if (func_0207d8fc(self) != 1 && func_0207a6ec(work) == 1) {
        if (func_0207a720(work) == 16) {
            s32 count = func_0207a6fc(self->work);
            s32 pos = self->unk_34;
            s32 trimmed;
            Cri0207ca2cBlock rest;

            size = (self->in_block.size / count) / 2;
            if (pos + size > total) {
                trimmed = count * (total - pos) * 2;
                func_020820d8(&self->in_block, trimmed, &self->in_block,
                              &rest);
                stream->ops->release(stream, 1, &rest);
            }
        } else {
            func_0207c23c(data_02145e84, data_02145ea8);
        }
    }

    if (func_0207a6ec(work) == 10)
        stream->ops->release(stream, 1, &self->in_block);
    func_0207a8ec(work, self->in_block.ptr, self->in_block.size);
    func_0207a958(work);
}

/** Advances the player by one decoded block (0207d190). The work area reports
 * the stream length, the decoder result and the step word; unless the stream
 * is already ending, the step is clamped to the remaining length. The input
 * block is split so the head is submitted and the tail released, then every
 * channel splits its own block and gets the same treatment, with the optional
 * +0x58 callback seeing the head. The five position words accumulate the step
 * and the decoder result before func_0207a988 commits the work state. Both
 * objects stay caller-owned. */
void func_0207d190(Cri0207ca2cPlayer *self)
{
    void *work = self->work;
    Cri0207ca2cStream *stream = self->stream;
    Cri0207ca2cBlock head;
    Cri0207ca2cBlock tail;
    s32 total = func_0207a738(work);
    s32 advanced = func_0207a9b4(work);
    s32 step = func_0207a9bc(work);
    s32 i;

    if (func_0207a6ec(work) != 1 || func_0207d8fc(self) != 1) {
        s32 limit = total - self->unk_34;
        step = step < limit ? step : limit;
    }

    func_020820d8(&self->in_block, advanced, &head, &tail);
    stream->ops->submit(stream, 0, &head);
    stream->ops->release(stream, 1, &tail);

    for (i = 0; i < func_0207a6fc(self->work); i++) {
        func_020820d8(&self->channel_block[i], step * 2, &head, &tail);
        if (self->unk_58 != 0)
            self->unk_58(self->unk_5c, i, head.ptr, head.size);
        self->channel[i]->ops->submit(self->channel[i], 1, &head);
        self->channel[i]->ops->release(self->channel[i], 0, &tail);
    }

    self->unk_2c += step;
    self->unk_30 += advanced;
    self->unk_34 += step;
    self->unk_40 += step;
    self->unk_44 += advanced;
    func_0207a988(work);
}

/** Runs the player's input drain (0207d478): every channel returns its pending
 * output block, the total is clamped to twice the +0xa8 sample count, and the
 * accepted span is split out of the block, zero-filled and submitted. The
 * remaining sample count is then reduced by half the accepted span. */
void func_0207d478(Cri0207ca2cPlayer *self)
{
    Cri0207ca2cBlock block;
    s32 limit;
    s32 i;
    s32 half;
    s32 rounded;

    limit = self->unk_a8 * 2;
    for (i = 0; i < self->unk_02; i++) {
        self->channel[i]->ops->read(self->channel[i], 0, 0x7fffffff, &block);
        limit = limit < block.size ? limit : block.size;
        self->channel[i]->ops->release(self->channel[i], 0, &block);
    }
    half = limit / 2;
    rounded = half * 2;
    if (rounded <= 0)
        return;
    for (i = 0; i < self->unk_02; i++) {
        self->channel[i]->ops->read(self->channel[i], 0, rounded, &block);
        func_020119c0(block.ptr, 0, rounded);
        self->channel[i]->ops->submit(self->channel[i], 1, &block);
    }
    self->unk_a8 -= half;
}

/** Discards the player's buffered input (0207d5a8): every channel releases
 * its pending input block, the total is clamped to twice the +0xac sample
 * count, and the accepted span is submitted again as consumed data. The
 * remaining sample count is then reduced by half the accepted span. */
void func_0207d5a8(Cri0207ca2cPlayer *self)
{
    Cri0207ca2cBlock block;
    s32 limit = self->unk_ac * 2;
    s32 i;
    s32 half;
    s32 rounded;

    for (i = 0; i < self->unk_02; i++) {
        self->channel[i]->ops->read(self->channel[i], 1, 0x7fffffff, &block);
        limit = limit < block.size ? limit : block.size;
        self->channel[i]->ops->release(self->channel[i], 1, &block);
    }
    half = limit / 2;
    rounded = half * 2;
    if (rounded <= 0)
        return;
    for (i = 0; i < self->unk_02; i++) {
        self->channel[i]->ops->read(self->channel[i], 1, rounded, &block);
        self->channel[i]->ops->submit(self->channel[i], 0, &block);
    }
    self->unk_ac -= half;
}

/** Drives one player frame (0207d40c): silence is flushed when the +0xa8
 * sample count is positive, the state byte selects the player step (2, the
 * stream machine) or the header path (1, func_0207ca2c), and buffered input is
 * discarded when +0xac is positive. Both flushes run inside the
 * func_0207ae14/0207ae20 critical section. The player stays caller-owned. */
void func_0207d40c(Cri0207ca2cPlayer *self)
{
    if (self->unk_a8 > 0) {
        func_0207ae14();
        func_0207d478(self);
        func_0207ae20();
    }
    if (self->unk_01 == 2) {
        func_0207d3a0(self);
    } else if (self->unk_01 == 1) {
        func_0207ca2c(self);
    }
    if (self->unk_ac > 0) {
        func_0207ae14();
        func_0207d5a8(self);
        func_0207ae20();
    }
}

/** Runs one frame over the whole module (0207d6c4): calls the +8 begin hook
 * with its +4 context, steps each of the four player records whose state byte
 * is 1, then calls the +0 end hook with its +0x10 context. */
void func_0207d6c4(void)
{
    s32 i;

    if (data_02172d98.begin != 0)
        data_02172d98.begin(data_02172d98.begin_context);
    for (i = 0; i < 4; i++) {
        if (data_02172dac[i].unk_00 == 1)
            func_0207d40c(&data_02172dac[i]);
    }
    if (data_02172d98.end != 0)
        data_02172d98.end(data_02172d98.end_context);
}

/** Advances the player's three accumulated position words from the codec work
 * state (0207d33c). The step is the work's result word at +0x90, clamped to the
 * remaining stream length (work+0x18 minus the player's +0x34 word); the same
 * clamped step is added to +0x2c and +0x34, while the +0x94 word advances
 * +0x30. Both the player and its borrowed work area remain caller-owned. */
void func_0207d33c(Cri0207ca2cPlayer *self)
{
    void *work = self->work;
    s32 remaining = func_0207a738(work);
    s32 advanced = func_0207a9b4(work);
    s32 step = func_0207a9bc(work);
    s32 limit = remaining - self->unk_34;

    if (step >= limit)
        step = limit;

    self->unk_2c += step;
    self->unk_30 += advanced;
    self->unk_34 += step;
}

/** Runs the codec state machine for one player update (0207d3a0). A zero state
 * word at work+4 first dispatches the reset helper func_0207cd80;
 * func_0207ad3c then always runs, and state 3 additionally runs
 * func_0207d190. Finally, only for the stream states 10/20/11/12/15 held in the
 * state halfword at work+0x98, the position advance is committed via
 * func_0207d33c. Both objects remain caller-owned. */
void func_0207d3a0(Cri0207ca2cPlayer *self)
{
    void *work = self->work;
    s16 state;

    if (func_0207a8e4(work) == 0)
        func_0207cd80(self);

    func_0207ad3c(work);

    if (func_0207a8e4(work) == 3)
        func_0207d190(self);

    state = ((Cri0207ca2cWork *)work)->unk_098;
    if (state == 10 || state == 20 || state == 11 || state == 12 || state == 15)
        func_0207d33c(self);
}

/** Returns the word at +0x30 (0207d730: `ldr r0,[r0,#48]`), the value written
 * through the +4 work-area handle by the neighbouring CRI provider. The work
 * area is borrowed and ownership stays with the caller. */
s32 func_0207d730(Cri0207ca2cWork *self)
{
    return self->unk_030;
}

/** Returns the word at +0x2c (0207d738: `ldr r0,[r0,#44]`); callers
 * func_0207ff28 feed it to the position stride setup. The work area remains
 * caller-owned. */
s32 func_0207d738(Cri0207ca2cWork *self)
{
    return self->unk_02c;
}

/** Stores the caller's word at +0x34 (0207d740: `str r1,[r0,#52]`). Callers
 * func_0207f9e8/func_0207fbd0 pass the result of func_0207d7f0; no storage
 * changes hands. */
void func_0207d740(Cri0207ca2cWork *self, s32 value)
{
    self->unk_034 = value;
}

/** Mirrors the caller's value into the player word at +0xa4 and forwards it to
 * func_0207a8d0, which reduces it to the work flag at +0xac (0207d748:
 * `str r1,[r0,#164]; ldr r0,[r0,#4]; bx ip`). Caller func_0207f60c passes the
 * provider from its own +4 slot; the provider and work area stay borrowed. */
void func_0207d748(Cri0207ca2cPlayer *self, s32 value)
{
    self->unk_a4 = value;
    func_0207a8d0(self->work, value);
}

/** Installs the callback/context pair at +0x48/+0x4c (0207d75c:
 * `str r1,[r0,#72]; str r2,[r0,#76]`). Caller func_0207f9e8 passes
 * func_0207fa6c and its owning object; the pair stays borrowed. */
void func_0207d75c(Cri0207ca2cWork *self, void *callback, void *context)
{
    self->unk_048 = callback;
    self->unk_04c = context;
}

/** Stores the caller's word at +0x3c (0207d768: `str r1,[r0,#60]`), the
 * current-position word read by func_0207a6e4. The work area is borrowed. */
void func_0207d768(Cri0207ca2cWork *self, s32 value)
{
    self->unk_03c = value;
}

/** Stores the caller's word at +0x40 (0207d770: `str r1,[r0,#64]`), the stream
 * position read by func_0207a120. The work area is borrowed. */
void func_0207d770(Cri0207ca2cWork *self, s32 value)
{
    self->unk_040 = value;
}

/** Stores the caller's word at +0x44 (0207d778: `str r1,[r0,#68]`), the fourth
 * setup word written by func_0207a1ac. The work area is borrowed. */
void func_0207d778(Cri0207ca2cWork *self, s32 value)
{
    self->unk_044 = value;
}

/** Forwards the handle's +4 work area to func_0207a6ec, the signed-halfword
 * reader at work+0x98 (0207d780: `ldr r0,[r0,#4]; bx ip`). The provider and
 * the work area remain caller-owned. */
s32 func_0207d780(Cri0207ca2cPlayer *self)
{
    return func_0207a6ec(self->work);
}

/** Tail-forwards the handle's borrowed work area to func_0207a6f4, the word
 * reader at work+0x14 (0207d790: `ldr r0,[r0,#4]; bx ip`). */
u32 func_0207d790(Cri0207ca2cPlayer *self)
{
    return func_0207a6f4(self->work);
}

/** Tail-forwards the handle's borrowed work area to func_0207a6fc, the
 * signed-byte channel/format reader at work+0x0e (0207d7a0:
 * `ldr r0,[r0,#4]; bx ip`). */
s32 func_0207d7a0(Cri0207ca2cPlayer *self)
{
    return func_0207a6fc(self->work);
}

/** Tail-forwards the handle's borrowed work area to func_0207a728 (0207d7b0:
 * `ldr r0,[r0,#4]; bx ip`). That entry point returns the constant 16 and
 * reads no field, but the thunk still loads and passes the work pointer, so
 * the declared parameter records the register contract rather than a read. */
s32 func_0207d7b0(Cri0207ca2cPlayer *self)
{
    return func_0207a728(self->work);
}

/** Tail-forwards the handle's borrowed work area to func_0207a730, the word
 * reader at work+0x10 (0207d7c0: `ldr r0,[r0,#4]; bx ip`). */
u32 func_0207d7c0(Cri0207ca2cPlayer *self)
{
    return func_0207a730(self->work);
}

/** Tail-forwards the handle's borrowed work area to func_0207a738, the word
 * reader at work+0x18 (0207d7d0: `ldr r0,[r0,#4]; bx ip`). */
u32 func_0207d7d0(Cri0207ca2cPlayer *self)
{
    return func_0207a738(self->work);
}
