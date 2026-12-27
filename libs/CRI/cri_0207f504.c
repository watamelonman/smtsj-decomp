/* CRI player-record helpers for the 0x0207f504 unit. The record is a
 * caller-owned work area; this file shows only the bytes these functions
 * touch. Everything is forwarded to existing CRI/SDK providers, so the
 * module boundary is unchanged. See docs/functions/libs-cri-cri-0207f504.md. */
#include "types.h"

/* Partial CRI player-record view. Offsets come from the loads/stores in this
 * translation unit; the remaining bytes stay opaque. */
struct Unk0207f504Stream;
struct Unk0207f504Chunk;

/* Method table of the stream objects at +0x14/+0x18. Only the slots called in
 * this unit are named; the rest stay opaque. */
typedef struct Unk0207f504StreamVtbl {
    u8 pad_00[0x14];
    void (*unk_14)(struct Unk0207f504Stream *stream);
    void (*unk_18)(struct Unk0207f504Stream *stream, s32 side, s32 bytes, struct Unk0207f504Chunk *out);
    void (*unk_1c)(struct Unk0207f504Stream *stream, s32 side, struct Unk0207f504Chunk *chunk);
    void (*unk_20)(struct Unk0207f504Stream *stream, s32 side, struct Unk0207f504Chunk *chunk);
    s32 (*unk_24)(struct Unk0207f504Stream *stream, s32 side);
} Unk0207f504StreamVtbl;

typedef struct Unk0207f504Stream {
    const Unk0207f504StreamVtbl *vtbl;
} Unk0207f504Stream;

/* Two-word chunk descriptor filled by the stream +0x18 method. */
typedef struct Unk0207f504Chunk {
    void *data;
    s32 size;
} Unk0207f504Chunk;

/* Big-endian table read by 0207f900: a count word at +4, then 8-byte entries
 * whose first word is a byte offset from the table start. */
typedef struct Unk0207f504TableEntry {
    s32 offset;
    s32 unk_04;
} Unk0207f504TableEntry;

typedef struct Unk0207f504Table {
    s32 unk_00;
    s32 count;
    Unk0207f504TableEntry entries[1]; /* real length is count */
} Unk0207f504Table;

typedef struct Unk0207f504 {
    u8 unk_00;
    s8 unk_01;       /* +0x01: dispatch state, rewritten by 020805a0/020805d8 */
    s8 unk_02;       /* +0x02: stage byte tested by 02080634 */
    s8 unk_03;       /* +0x03: max channel count checked by 0207ffb4 */
    void *provider;  /* +0x04: provider forwarded by 0207f60c when non-null */
    void *unk_08;    /* +0x08: object polled by 020805d8/02080634 */
    void *player;    /* +0x0c: player object forwarded by 0207f528 */
    void *unk_10;    /* +0x10: optional sjf object reset through vtbl +0x14 */
    Unk0207f504Stream *unk_14;    /* +0x14: stream fed by 0207fa6c */
    Unk0207f504Stream *unk_18[2]; /* +0x18: per-channel streams; length 2 is a guess */
    u8 pad_0020[0x18];
    s32 unk_38;      /* +0x38: sample-rate divisor used by 0207ffb4 */
    u8 pad_003c[4];
    s16 unk_40;      /* +0x40: out-volume halfword forwarded to 0207f214 */
    s16 unk_42;      /* +0x42: first halfword passed to 0207f0c8 */
    s16 unk_44;      /* +0x44: second halfword passed to 0207f0c8 */
    u8 pad_0046[2];
    s32 unk_48;      /* +0x48: per-channel unit count, capped at 2048 by 02080378 */
    s32 unk_4c;      /* +0x4c: callback counter bumped by 0207fa6c */
    s32 unk_50;      /* +0x50: request size used by 0207fa6c */
    u8 pad_0054[0xc];
    s16 unk_60;      /* +0x60: halfword reset to -1 by 020805d8 */
    u8 pad_0062[0xa];
    s8 unk_6c;       /* +0x6c: flag tested by 0207fa6c/0207fbd0/020804cc */
    u8 pad_006d[3];
    s8 unk_70;
    s8 unk_71;       /* +0x71: set by 02080378 */
    s8 unk_72;
    u8 pad_0073[1];
    void *unk_74;    /* +0x74: optional amp object notified with sfreq */
    u8 pad_0078[0x14];
    s32 unk_8c;      /* +0x8c: loop end block count stored by 0207ffb4 */
    s32 unk_90;      /* +0x90: range length stored by 0207f9e8/0207fa6c */
    void *unk_94;    /* +0x94: object polled by 020805d8 */
    s8 unk_98;       /* +0x98: state byte stored by 0207f60c */
    u8 pad_0099[3];
    s32 unk_9c;
    s32 unk_a0;      /* +0xa0: copy of data_02172a64 taken by 02080378 */
    s32 unk_a4;      /* +0xa4: accumulated position updated by 0207fca0 */
    s8 unk_a8;       /* +0xa8: flag set by 0207f774 */
    u8 pad_00a9[3];
    void *unk_ac;    /* +0xac: 256-byte path buffer filled by 0207f774 */
    void *unk_b0;    /* +0xb0: current read pointer */
    u32 unk_b4;
    u32 unk_b8;      /* +0xb8: 0207f774 start argument */
    u32 unk_bc;      /* +0xbc: 0207f774 end argument */
    s32 unk_c0;      /* +0xc0: position limit compared with 0207d730 */
} Unk0207f504;

extern void func_0207ae2c(void);
extern void func_0207ae30(void);
extern void func_0207d748(void *provider, s32 value);
extern void func_0207f528(Unk0207f504 *self, s32 value);
extern void func_02083a38(void *object, s32 value);

/* Defined later in address order; forward-declared for the wrappers above. */
void func_0207f774(Unk0207f504 *self, const char *source, u32 start, u32 end);
void func_020806bc(Unk0207f504 *self);

/** Apply a player state under the 0207ae2c/0207ae30 enter/leave pair, which
 * brackets the update so it is not observed half-done. */
void func_0207f504(Unk0207f504 *self, s32 value)
{
    func_0207ae2c();
    func_0207f528(self, value);
    func_0207ae30();
}

/** Forward the player object at +0x0c and the requested state to 02083a38,
 * which rewrites bit 3 of that object's +1 byte (see cri_02083954.c). */
void func_0207f528(Unk0207f504 *self, s32 value)
{
    func_02083a38(self->player, value);
}

/** Verified no-op: the target is a lone bx lr. The only call site (0207f5a8)
 * passes self and two output pointers, but the body reads no register. */
void func_0207f5e0(void *self, s32 *first, s32 *second)
{
    (void)self;
    (void)first;
    (void)second;
}

/** Verified no-op: the target is a lone bx lr, the twin of 0207f5e0 at the
 * matching call site (0207f5d4); no register is read. */
void func_0207f5e4(void *self, s32 *first, s32 *second)
{
    (void)self;
    (void)first;
    (void)second;
}

/** Store the state byte at +0x98 and, when a provider is attached, hand that
 * provider and the same state to 0207d748, which forwards to 0207a8d0. */
void func_0207f60c(Unk0207f504 *self, s32 value)
{
    self->unk_98 = value;
    if (self->provider != 0) func_0207d748(self->provider, value);
}

/** Configure the player through 0207f774 with the default range 0..0xfffff;
 * 0207f774 copies the source string into the record's 256-byte path buffer. */
void func_0207f80c(Unk0207f504 *self, const char *source)
{
    func_0207f774(self, source, 0, 0xfffff);
}

/** Verified no-op: the target is a lone bx lr. The dispatcher at 02080720
 * leaves self and the state byte in r0/r1, but the body reads neither, so no
 * parameter contract is established. */
void func_020805d4(void)
{
}

/** Run the 020806bc state dispatcher under the same enter/leave pair used by
 * 0207f504, so the dispatched state change is applied atomically. */
void func_020806a0(Unk0207f504 *self)
{
    func_0207ae2c();
    func_020806bc(self);
    func_0207ae30();
}

extern const char data_0214617c[];
extern const char data_021461fc[];
extern const char data_0214634c[];
extern s32 data_021734e4;
extern void func_0207c1e0(const char *message);
extern s32 func_02083a2c(void *object);
extern void func_0207f654(Unk0207f504 *self, const void *source, u32 arg);
extern void func_0207f850(Unk0207f504 *self, void *buffer, s32 size);
extern void func_0207ae14(void);
extern void func_0207ae20(void);
extern void func_0207efa0(void *self);
extern void func_0207f5e8(Unk0207f504 *self, s32 value);
extern char *func_0208d68c(char *destination, u32 size, const char *source);
extern void func_0207f900(Unk0207f504 *self, const Unk0207f504Table *table, s32 index);
extern s32 func_0207d7a0(void *provider);
extern void func_0207f0c8(Unk0207f504 *self, s32 index, s16 value);
extern s32 func_020839b4(void *object);
extern s32 func_020839cc(void *object);
extern s32 func_0207dddc(void *object);
extern s32 func_0208d664(void *object);
extern s32 func_0207f020(Unk0207f504 *self);
extern void func_0207c9e8(void *provider);
extern void func_020804cc(Unk0207f504 *self);
extern void func_0207ffb4(Unk0207f504 *self);
extern void func_02080378(Unk0207f504 *self);

/** Report a missing record and return zero, otherwise query its player at +0x0c. */
s32 func_0207f55c(Unk0207f504 *self)
{
    if (self == 0) {
        func_0207c1e0(data_0214617c);
        return 0;
    }
    return func_02083a2c(self->player);
}

/** Preserve the player query result across the CRI leave call. */
s32 func_0207f538(Unk0207f504 *self)
{
    s32 result;
    func_0207ae2c();
    result = func_0207f55c(self);
    func_0207ae30();
    return result;
}

/** Invoke the first query hook inside the CRI pair. Retail leaves both outputs unchanged. */
void func_0207f588(Unk0207f504 *self, s32 *first, s32 *second)
{
    func_0207ae2c();
    func_0207f5e0(self, first, second);
    func_0207ae30();
}

/** Invoke the second query hook inside the CRI pair. Retail leaves both outputs unchanged. */
void func_0207f5b4(Unk0207f504 *self, s32 *first, s32 *second)
{
    func_0207ae2c();
    func_0207f5e4(self, first, second);
    func_0207ae30();
}

/** Bracket the state-byte update and optional provider notification together. */
void func_0207f5e8(Unk0207f504 *self, s32 value)
{
    func_0207ae2c();
    func_0207f60c(self, value);
    func_0207ae30();
}

/** Pass the source and its opaque argument through to 0207f654 inside the CRI pair. */
void func_0207f628(Unk0207f504 *self, const void *source, u32 arg)
{
    func_0207ae2c();
    func_0207f654(self, source, arg);
    func_0207ae30();
}

/** Bracket setup of the borrowed source path with the default range. */
void func_0207f7e8(Unk0207f504 *self, const char *source)
{
    func_0207ae2c();
    func_0207f80c(self, source);
    func_0207ae30();
}

/** Leave buffer and signed size validation to 0207f850 inside the CRI pair. */
void func_0207f824(Unk0207f504 *self, void *buffer, s32 size)
{
    func_0207ae2c();
    func_0207f850(self, buffer, size);
    func_0207ae30();
}

/** Bracket the table lookup at 0207f900 with the CRI enter/leave pair, keeping
 * the table pointer and index unchanged. */
void func_0207f8d4(Unk0207f504 *self, const Unk0207f504Table *table, s32 index)
{
    func_0207ae2c();
    func_0207f900(self, table, index);
    func_0207ae30();
}

/** Bracket the source-path setup at 0207f774 with the CRI enter/leave pair. */
void func_0207f740(Unk0207f504 *self, const char *source, u32 start, u32 end)
{
    func_0207ae2c();
    func_0207f774(self, source, start, end);
    func_0207ae30();
}

/** Copy a path/source string into the record's 256-byte buffer at +0xac and
 * arm the record: store the read pointer at +0xb0, reset +0xb4, keep the two
 * caller range words at +0xb8/+0xbc, set the +0x01/+0xa8 flags and clear the
 * +0x02 stage. A null record or source reports data_021461fc instead. */
void func_0207f774(Unk0207f504 *self, const char *source, u32 start, u32 end)
{
    if (self == 0 || source == 0) {
        func_0207c1e0(data_021461fc);
        return;
    }
    func_0207efa0(self);
    func_0208d68c(self->unk_ac, 0x100, source);
    self->unk_b0 = self->unk_ac;
    self->unk_b4 = 0;
    self->unk_b8 = start;
    self->unk_bc = end;
    self->unk_01 = 1;
    self->unk_a8 = 1;
    self->unk_02 = 0;
    func_0207f5e8(self, 0);
}

/** Query the provider's channel format through 0207d7a0 and forward the two
 * record halfwords at +0x42/+0x44 to 0207f0c8; format 1 uses only the first. */
void func_0207fc5c(Unk0207f504 *self)
{
    if (func_0207d7a0(self->provider) == 1) {
        func_0207f0c8(self, 0, self->unk_42);
        return;
    }
    func_0207f0c8(self, 0, self->unk_42);
    func_0207f0c8(self, 1, self->unk_44);
}

extern s32 func_0207d7f0(void *provider);
extern s32 func_0207d7c0(void *provider);
extern s32 func_0207d790(void *provider);
extern s32 func_0207d7e0(void *provider);
extern s32 func_0207d780(void *provider);
extern s32 func_0207d7b0(void *provider);
extern s32 func_0207d7d0(void *provider);
extern s32 func_0207c9d4(void *provider, s32 value);
extern s32 func_0207d82c(void *provider);
extern void func_0207dfa4(void *object, void *first, void *second);
extern s32 func_0207d81c(void *provider);
extern void func_0207d768(void *provider, s32 value);
extern void func_0207d778(void *provider, s32 value);
extern void func_0207d770(void *provider, s32 value);
extern void func_0207d75c(void *provider, void (*callback)(Unk0207f504 *self), Unk0207f504 *self);
extern void func_0207c360(const void *source, u32 arg, char *name, s32 size);
extern void func_0207c23c(const char *format, const char *name);
extern void func_0207efa0(void *self);
extern void func_02083a14(void *object, s32 value);
extern void func_020839f0(void *object, s32 value);
extern void func_020839e4(void *object, s32 value);
extern void func_02083a44(void *object, u32 value);
extern u32 func_02083a48(void *object, void *value);
extern void func_0207f214(void *self, s32 value);
extern void func_0208d634(void *object, s32 value);
extern void *func_0207d8d4(void *state);
extern void func_0207c9f8(void *work);
extern void func_0207ca10(void *work);
extern s32 func_0207d40c(void *provider);
extern s32 func_0207d738(void *self);
extern s32 func_0207c9b8(void *provider);
extern void func_0207dfdc(void *object, s32 value);
extern void func_0208399c(void *player, s32 value);
extern void func_0207f5e8(Unk0207f504 *self, s32 value);
extern const char data_0214630c[];
extern s32 func_0207b70c(const u8 *data, s32 size, s16 *length);
extern s32 func_0207af80(const u8 *data, s32 size, s16 *offset);
extern s32 func_0208d5ac(const u8 *data, s32 size, u16 *offset);
extern void func_020820d8(const Unk0207f504Chunk *input, s32 maximum, Unk0207f504Chunk *first, Unk0207f504Chunk *remaining);
extern void func_0207ee64(void *work, void *first, u32 second, u32 third, s32 blocks);
extern void func_0207f9e8(Unk0207f504 *self);
extern void func_0207fbd0(Unk0207f504 *self);
extern void (*data_021734e0)(Unk0207f504 *self, s32 sfreq, s32 num_chan, s32 num_smpl);

/** Non-loop trap callback (`adxt_nlp_trap_entry`). func_0207ffb4 registers
 * this through 0207d75c on the num_loop <= 0 path; the 3s-decomp ADX source
 * (`src/anniversary/cri/libadxe/adx_tsvr.c`) does the same with
 * ADXSJD_EntryTrapFunc(..., adxt_nlp_trap_entry). The loop path registers
 * 0207f9e8/0207fa6c instead; that sibling reports data_021462e0
 * ("E8101201 adxt_trap_entry: not enough data"). Reads two chunks from the
 * +0x14 stream, locates the header, splits, then restarts the provider.
 * The pointer-typed zero second-chunk offset keeps the original `mov fp,#0`. */
void func_0207fca0(Unk0207f504 *self)
{
    void *provider = self->provider;
    Unk0207f504Stream *stream = self->unk_14;
    Unk0207f504Chunk chunk1;
    Unk0207f504Chunk part1;
    Unk0207f504Chunk chunk2;
    Unk0207f504Chunk part2;
    s16 len2;
    s32 bound2;
    s32 bound1;
    s32 res1;
    s32 res2;
    s32 ofst1;
    u8 *ofst2;
    s16 len1;

    if (self->unk_98 == 0)
        return;
    len1 = 0;
    len2 = 0;
    func_0207ae14();
    stream->vtbl->unk_18(stream, 1, 0x7fffffff, &chunk1);
    stream->vtbl->unk_18(stream, 1, 0x7fffffff, &chunk2);
    ofst2 = 0;
    ofst1 = (s32)ofst2;
    if (func_0207d780(provider) == 0) {
        if (func_0207b70c((const u8 *)chunk1.data, chunk1.size, &len2) != 0) {
            func_0207f5e8(self, 0);
            stream->vtbl->unk_1c(stream, 1, &chunk2);
            stream->vtbl->unk_1c(stream, 1, &chunk1);
            func_0207ae20();
            return;
        }
    }
    ofst1 += len2;
    if (func_0207d780(provider) == 1) {
        res1 = func_0208d5ac((const u8 *)chunk1.data + ofst1, chunk1.size - ofst1, (u16 *)&len2);
        if (res1 == 0)
            res2 = -1;
        else
            res2 = func_0208d5ac((const u8 *)chunk2.data, chunk2.size, (u16 *)&len1);
    } else {
        res1 = func_0207af80((const u8 *)chunk1.data + ofst1, chunk1.size - ofst1, &len2);
        if (res1 == 0)
            res2 = -1;
        else
            res2 = func_0207af80((const u8 *)chunk2.data, chunk2.size, &len1);
    }
    bound1 = ofst1 + len2;
    bound2 = (s32)ofst2 + len1;
    if (res1 != 0 && res2 != 0) {
        stream->vtbl->unk_1c(stream, 1, &chunk2);
        stream->vtbl->unk_1c(stream, 1, &chunk1);
        func_0207f5e8(self, 0);
        func_0207ae20();
        return;
    }
    if (res1 == 0) {
        stream->vtbl->unk_1c(stream, 1, &chunk2);
        func_020820d8(&chunk1, bound1, &chunk1, &part1);
        stream->vtbl->unk_20(stream, 0, &chunk1);
        stream->vtbl->unk_1c(stream, 1, &part1);
    } else {
        stream->vtbl->unk_20(stream, 0, &chunk1);
        func_020820d8(&chunk2, bound2, &chunk2, &part2);
        stream->vtbl->unk_20(stream, 0, &chunk2);
        stream->vtbl->unk_1c(stream, 1, &part2);
    }
    func_0207ae20();
    self->unk_a4 += func_0207d738(provider);
    func_0207ca10(provider);
    func_0207c9f8(provider);
    func_0207d40c(provider);
    if (func_0207c9b8(provider) != 2) {
        func_0207f5e8(self, 0);
        return;
    }
    func_0207c9d4(provider, self->unk_48);
    func_0207d768(provider, func_0207d7d0(provider));
    func_0207d778(provider, 0);
    func_0207d770(provider, 0);
}

/** Decode-info / prepare transition (`adxt_stat_decinfo`). Evidence: reports
 * data_0214630c ("E9081001 adxt_stat_decinfo: can't play this number of
 * channels") and follows the 3s-decomp body in `adx_tsvr.c`, adapted for this
 * DS record (format-10 block size, provider state 4 -> dispatch 6, optional
 * data_021734e0 notify). The local `lesct` is stored at +0x8c and passed to
 * 0207dfdc so both uses share one register. */
void func_0207ffb4(Unk0207f504 *self)
{
    void *provider = self->provider;
    s32 transpose = 0;
    s32 detune = 0;
    s32 div = 2048;
    char num_chan_str[32];
    s32 num_smpl;
    s32 sfreq;
    s32 num_chan;
    s32 num_loop;
    s32 blk_smpl;
    s32 max_dec_smpl;
    s32 lp_end_ofst;
    s32 lesct;

    if ((u8)self->unk_02 <= 1 && self->unk_a8 == 1) {
        if (func_0207dddc(self->unk_08) == 2)
            return;
        if (self->unk_10 != 0) {
            void **vtbl = *(void ***)self->unk_10;
            ((void (*)(void *))vtbl[5])(self->unk_10);
        }
        func_0207ee64(self, self->unk_b0, self->unk_b4, self->unk_b8, self->unk_bc);
        self->unk_a8 = 0;
    }
    s32 state = func_0207c9b8(provider);
    if (state == 2) {
        num_chan = func_0207d7a0(provider);
        if (num_chan > self->unk_03) {
            func_0207c360((const void *)num_chan, self->unk_03, num_chan_str, 16);
            func_0207c23c(data_0214630c, num_chan_str);
            func_0207efa0(self);
            return;
        }
        sfreq = func_0207d790(provider);
        num_loop = func_0207d7e0(provider);
        if (func_0207d780(provider) == 10) {
            self->unk_48 = sfreq / self->unk_38;
            blk_smpl = func_0207d7c0(provider);
        } else {
            if (num_loop > 0)
                self->unk_48 = (sfreq / self->unk_38) * 3;
            else
                self->unk_48 = ((sfreq / self->unk_38) * 3) / 2;
            blk_smpl = func_0207d7c0(provider) * 2;
        }
        max_dec_smpl = ((self->unk_48 + blk_smpl) / blk_smpl) * blk_smpl;
        self->unk_48 = max_dec_smpl;
        func_0207c9d4(provider, max_dec_smpl);
        if (num_loop > 0) {
            if (self->unk_02 == 2) {
                self->unk_50 = 0;
            } else {
                lp_end_ofst = func_0207d82c(provider);
                self->unk_50 = div - (lp_end_ofst % div);
                lp_end_ofst += 0x7ff;
                self->unk_50 %= div;
                lesct = lp_end_ofst / div;
                self->unk_8c = lesct;
                func_0207dfdc(self->unk_08, lesct);
                func_0207dfa4(self->unk_08, func_0207fbd0, self);
            }
            func_0207d81c(provider);
            self->unk_90 = func_0207d7f0(provider);
            func_0207d768(provider, self->unk_90);
            func_0207d778(provider, 0);
            func_0207d770(provider, 0);
            func_0207d75c(provider, func_0207f9e8, self);
        } else {
            if (self->unk_08 != 0)
                func_0207dfdc(self->unk_08, 0x7fffffff);
            func_0207d768(provider, func_0207d7d0(provider));
            func_0207d778(provider, 0);
            func_0207d770(provider, 0);
            func_0207d75c(provider, func_0207fca0, self);
        }
        sfreq = func_0207d790(provider);
        num_chan = func_0207d7a0(provider);
        num_smpl = func_0207d7d0(provider);
        func_02083a14(self->player, func_0207d7b0(provider));
        func_020839f0(self->player, sfreq);
        func_020839e4(self->player, num_chan);
        func_02083a44(self->player, num_smpl);
        func_0207f214(self, self->unk_40);
        func_0207f5b4(self, &transpose, &detune);
        if (transpose != 0 || detune != 0)
            func_0207f588(self, (s32 *)transpose, (s32 *)detune);
        func_0207fc5c(self);
        if (self->unk_74 != 0)
            func_0208d634(self->unk_74, sfreq);
        if (func_0207d780(provider) == 2)
            func_02083a48(self->player, func_0207d8d4(provider));
        func_0208399c(self->player, 1);
        if (data_021734e0 != 0)
            data_021734e0(self, sfreq, num_chan, num_smpl);
        self->unk_01 = 2;
        return;
    }
    if (state == 4)
        self->unk_01 = 6;
}

/** Publish the player's stream query result in data_021734e4 and, unless the
 * player state is 2, move the dispatch state at +0x01 to 5. */
void func_020805a0(Unk0207f504 *self)
{
    data_021734e4 = func_020839b4(self->player);
    if (func_020839cc(self->player) != 2)
        self->unk_01 = 5;
}

/** Move the record to dispatch state 6 and mark +0x60 unavailable when the
 * +0x08 object is in state 4 or the +0x94 object is in state 3. */
void func_020805d8(Unk0207f504 *self)
{
    if (self->unk_08 != 0 && func_0207dddc(self->unk_08) == 4) {
        self->unk_60 = -1;
        self->unk_01 = 6;
    }
    if (self->unk_94 != 0 && func_0208d664(self->unk_94) == 3) {
        self->unk_60 = -1;
        self->unk_01 = 6;
    }
}

/** Advance the +0x02 stage: stages 0/1 release the +0x04 provider when the
 * +0x08 object reaches state 3, and stage 2 always releases it. */
void func_02080634(Unk0207f504 *self)
{
    if (self->unk_08 == 0) return;
    if (func_0207f020(self) == 0) return;
    switch (self->unk_02) {
    case 0:
    case 1:
        if (func_0207dddc(self->unk_08) == 3)
            func_0207c9e8(self->provider);
        break;
    case 2:
        func_0207c9e8(self->provider);
        break;
    case 3:
    case 4:
        break;
    }
}

/** Dispatch the record's +0x01 state to its handler, then run the stage and
 * completion checks. A null record reports data_0214634c. */
void func_020806bc(Unk0207f504 *self)
{
    if (self == 0) {
        func_0207c1e0(data_0214634c);
        return;
    }
    if (self->unk_01 == 3)
        func_020804cc(self);
    else if (self->unk_01 == 1)
        func_0207ffb4(self);
    else if (self->unk_01 == 2)
        func_02080378(self);
    else if (self->unk_01 == 4)
        func_020805a0(self);
    else if (self->unk_01 == 5)
        func_020805d4();
    func_02080634(self);
    func_020805d8(self);
}

extern const char data_021461ac[];
extern const char data_021461d8[];
extern const char data_0214622c[];
extern const char data_02146258[];
extern const char data_02146284[];
extern const char data_021462b0[];
extern const char data_021462e0[];
extern s32 data_021734e8;
extern s32 data_021734ec;
extern s32 data_02172a64;
extern s32 func_0208d648(const void *source, u32 arg, void *buffer, u32 *first, u32 *range_start, u32 *range_end);
extern void func_0207c360(const void *source, u32 arg, char *name, s32 size);
extern void func_0207c23c(const char *format, const char *name);
extern void *func_02081858(const void *data, s32 size);
extern void func_0207eda4(Unk0207f504 *self, void *object);
extern s32 func_0207d7f0(void *provider);
extern s32 func_0207d800(void *provider);
extern s32 func_0207d81c(void *provider);
extern void func_0207d8dc(void *provider);
extern void func_0207d8ec(void *provider);
extern void func_0207d770(void *provider, s32 value);
extern void func_0207d768(void *provider, s32 value);
extern void func_0207d778(void *provider, s32 value);
extern void func_0207d740(void *provider, s32 value);
extern void func_0207d75c(void *provider, void (*callback)(Unk0207f504 *self), Unk0207f504 *self);
extern s32 func_0207d730(void *provider);
extern s32 func_0207d7c0(void *provider);
extern s32 func_0207c9b8(void *provider);
extern void func_0207dfdc(void *object, s32 value);
extern void func_0207de08(void *object, s32 value);
extern void func_02083a20(void *player);
extern void func_0208399c(void *player, s32 value);
extern s32 func_020839c0(void *player);
extern void func_020839a8(void *player, s32 value);
extern s32 func_0207f068(Unk0207f504 *self);
extern void *func_020119c0(void *destination, s32 value, u32 size);

void func_0207fa6c(Unk0207f504 *self);

/* Byte-swap a big-endian table word. The left shifts run on u32 so no bits
 * are shifted out of a signed value; the masked right shifts keep the
 * original signed loads. */
#define UNK0207F504_SWAP32(x) \
    ((s32)((((x) >> 24) & 0xff) | (((x) >> 8) & 0xff00) | (((u32)(x) << 8) & 0xff0000) | ((u32)(x) << 24)))

/** Resolve a source through 0208d648 into the +0xac path buffer and arm the
 * record with the three returned words (stage 1). If resolution succeeds but
 * no +0x08 object exists, format the source name into data_021461d8 and move
 * to dispatch state 6. A null record reports data_021461ac. */
void func_0207f654(Unk0207f504 *self, const void *source, u32 arg)
{
    char name[16];
    u32 range_start;
    u32 range_end;
    u32 first;

    if (self == 0) {
        func_0207c1e0(data_021461ac);
        return;
    }
    func_0207efa0(self);
    if (func_0208d648(source, arg, self->unk_ac, &first, &range_start, &range_end) != 0)
        return;
    if (self->unk_08 == 0) {
        func_0207c360(source, arg, name, 16);
        func_0207c23c(data_021461d8, name);
        self->unk_60 = -1;
        self->unk_01 = 6;
        return;
    }
    self->unk_b0 = self->unk_ac;
    self->unk_b4 = first;
    self->unk_b8 = range_start;
    self->unk_bc = range_end;
    self->unk_01 = 1;
    self->unk_a8 = 1;
    self->unk_02 = 1;
    func_0207f5e8(self, 0);
}

/** Open an in-memory buffer through 02081858, attach the result with
 * 0207eda4 and enter stage 2. The open runs between 0207ae14/0207ae20; a null
 * record or buffer or a negative size reports data_0214622c, a failed open
 * data_02146258. */
void func_0207f850(Unk0207f504 *self, void *buffer, s32 size)
{
    void *object;

    if (self == 0 || buffer == 0 || size < 0) {
        func_0207c1e0(data_0214622c);
        return;
    }
    func_0207efa0(self);
    func_0207ae14();
    object = func_02081858(buffer, size);
    if (object == 0) {
        func_0207ae20();
        func_0207c1e0(data_02146258);
        return;
    }
    self->unk_02 = 2;
    func_0207eda4(self, object);
    func_0207f5e8(self, 0);
    func_0207ae20();
}

/** Open entry `index` of a big-endian offset table the same way 0207f850 opens
 * a buffer (size 0x40000000). Out-of-range indices are ignored; a null record
 * or table or a negative index reports data_02146284, a failed open
 * data_021462b0. */
void func_0207f900(Unk0207f504 *self, const Unk0207f504Table *table, s32 index)
{
    s32 count;
    s32 offset;
    void *object;

    if (self == 0 || table == 0 || index < 0) {
        func_0207c1e0(data_02146284);
        return;
    }
    func_0207efa0(self);
    count = table->count;
    if (index >= UNK0207F504_SWAP32(count)) return;
    if (index < 0) return;
    func_0207ae14();
    offset = table->entries[index].offset;
    object = func_02081858((const u8 *)table + UNK0207F504_SWAP32(offset), 0x40000000);
    if (object == 0) {
        func_0207ae20();
        func_0207c1e0(data_021462b0);
        return;
    }
    self->unk_02 = 2;
    func_0207eda4(self, object);
    func_0207f5e8(self, 0);
    func_0207ae20();
}

/** Reset the provider range from its three position queries, store the range
 * length at +0x90 and register 0207fa6c as the provider callback for self. */
void func_0207f9e8(Unk0207f504 *self)
{
    void *provider = self->provider;
    s32 start = func_0207d7f0(provider);
    s32 middle = func_0207d800(provider);
    s32 end = func_0207d81c(provider);

    func_0207d8dc(provider);
    func_0207d770(provider, 0);
    self->unk_90 = end - start;
    func_0207d768(provider, end - start);
    func_0207d778(provider, middle);
    func_0207d740(provider, start);
    func_0207d75c(provider, func_0207fa6c, self);
}

/** Provider callback: in stages 2/3 without the +0x6c flag, stop the provider
 * (value -1). Otherwise pull a +0x50-sized chunk from the +0x14 stream
 * (reporting data_021462e0 when short), rewind the provider range, and in
 * stage 2 cycle the stream once more; finally bump the +0x4c counter. */
void func_0207fa6c(Unk0207f504 *self)
{
    void *provider = self->provider;
    Unk0207f504Stream *stream = self->unk_14;
    Unk0207f504Chunk chunk;
    s32 start = func_0207d7f0(provider);
    s32 middle = func_0207d800(provider);
    s32 end = func_0207d81c(provider);

    /* Stages 2 and 3. */
    if ((u8)(s8)(self->unk_02 - 2) <= 1 && self->unk_6c == 0) {
        func_0207d768(self->provider, -1);
        return;
    }
    stream->vtbl->unk_18(stream, 1, self->unk_50, &chunk);
    if (chunk.size < self->unk_50)
        func_0207c1e0(data_021462e0);
    stream->vtbl->unk_20(stream, 0, &chunk);
    func_0207d770(provider, 0);
    self->unk_90 = end - start;
    func_0207d768(provider, end - start);
    func_0207d778(provider, middle);
    func_0207d740(provider, start);
    if (self->unk_02 == 2) {
        stream->vtbl->unk_14(stream);
        stream->vtbl->unk_18(stream, 1, middle, &chunk);
        stream->vtbl->unk_20(stream, 0, &chunk);
    }
    func_0207d8ec(provider);
    self->unk_4c++;
}

/** Feed the +0x08 object: in stage 4, or whenever the +0x6c flag is clear,
 * send 0x7fffffff (without the flag, also stop the provider once 0207d730
 * reaches the +0xc0 limit); with the flag set, send the provider's 0207d800
 * position / 2048. */
void func_0207fbd0(Unk0207f504 *self)
{
    void *provider = self->provider;
    void *object = self->unk_08;
    s32 position;

    if (object == 0 || provider == 0) return;
    position = func_0207d800(provider);
    if (self->unk_02 == 4) {
        func_0207dfdc(self->unk_08, 0x7fffffff);
        return;
    }
    if (self->unk_6c == 0) {
        if (func_0207d730(self->provider) >= self->unk_c0)
            func_0207d768(self->provider, -1);
        func_0207dfdc(self->unk_08, 0x7fffffff);
        return;
    }
    func_0207de08(object, position / 2048);
}

/** Dispatch state 2: once the player is short of data (or the provider is in
 * state 3), latch the +0x71 flag and, unless the +0x70 guard is set, move to
 * state 3 (the +0x72 guard additionally skips the 020839a8 restart). While
 * the provider is in state 3, zero-fill a chunk of every channel stream. */
void func_02080378(Unk0207f504 *self)
{
    void *player;
    s32 queued;
    s32 pending;
    void *provider;
    s32 limit;

    player = self->player;
    provider = self->provider;
    queued = func_020839b4(player);
    pending = func_020839c0(player);
    limit = self->unk_48;
    s32 count;
    s32 i;
    s32 bytes;
    Unk0207f504Chunk chunk;

    if (limit >= 2048) limit = 2048;
    if (queued >= limit || pending <= func_0207d7c0(provider) || func_0207c9b8(self->provider) == 3) {
        if (self->unk_70 == 0) {
            if (self->unk_72 == 0) {
                func_020839a8(player, 1);
                self->unk_9c = 0;
                self->unk_a0 = data_02172a64;
            }
            self->unk_01 = 3;
        }
        self->unk_71 = 1;
    }
    if (func_0207c9b8(self->provider) != 3) return;
    count = func_0207f068(self);
    bytes = self->unk_48 * count * 2;
    for (i = 0; i < count; i++) {
        Unk0207f504Stream *stream = self->unk_18[i];
        stream->vtbl->unk_18(stream, 0, bytes, &chunk);
        func_020119c0(chunk.data, 0, chunk.size);
        stream->vtbl->unk_20(stream, 1, &chunk);
    }
}

/** Dispatch state 3: stop the provider once it passes the +0xc0 limit (unless
 * +0x6c is set); when it reports state 3, publish its channel count in
 * data_021734ec, then poll each channel stream (last value in data_021734e8)
 * and enter state 4 when none reports 64 or more. */
void func_020804cc(Unk0207f504 *self)
{
    s32 i;
    s32 count;

    if (self->unk_6c == 0 && self->unk_c0 != 0 && func_0207d730(self->provider) >= self->unk_c0)
        func_0207d768(self->provider, -1);
    if (func_0207c9b8(self->provider) != 3) return;
    count = func_0207d7a0(self->provider);
    data_021734ec = count;
    func_02083a20(self->player);
    for (i = 0; i < count; i++) {
        Unk0207f504Stream *stream = self->unk_18[i];
        if ((data_021734e8 = stream->vtbl->unk_24(stream, 1)) >= 64) break;
    }
    if (i != count) return;
    func_0208399c(self->player, 0);
    self->unk_01 = 4;
}
