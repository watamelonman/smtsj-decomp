#include "types.h"

/* Nesting counter at data_02172910 used by 0207adc4/0207adec. The counter is
 * reloaded after each store in the ROM, so it is modeled as volatile. */
typedef struct Unk0207adc4Nest {
    u8 pad_00[4];
    s32 unk_04;
    volatile s32 unk_08;
} Unk0207adc4Nest;

/* Pair of words cleared by 0207c180/0207c1b0 at data_02172920. */
typedef struct Unk0207adc4Pair {
    void (*unk_00)(void *context, const char *message);
    void *unk_04;
} Unk0207adc4Pair;

/* Two callback/argument pairs read by 0207c734 at data_02172d88. The callback
 * at +0x00 takes the argument at +0x0c; the one at +0x08 takes +0x04. */
typedef struct Unk0207adc4Hooks {
    void (*unk_00)(void *arg);
    void *unk_04;
    void (*unk_08)(void *arg);
    void *unk_0c;
} Unk0207adc4Hooks;

/* Calls and control state at data_02172a48. The word at +0x10 is the work
 * stage; the callbacks at +0x00/+0x08 take the arguments at +0x14/+0x04
 * respectively (see 0207c3e0). */
typedef struct Unk0207adc4CallbackState {
    void (*unk_00)(void *arg);
    void *unk_04;
    void (*unk_08)(void *arg);
    u8 pad_0c[4];
    s32 unk_10;
    void *unk_14;
} Unk0207adc4CallbackState;

/* Init state at data_02172a60. 0207c4fc clears +0x00/+0x04 and stores the
 * server ids returned by func_020822e8 at +0x08 (id 5) and +0x14 (id 4);
 * 0207c644 passes them back to func_020823b4. +0x10 is the init count. */
typedef struct Unk0207adc4InitState {
    void *unk_00;
    void *unk_04;
    s32 unk_08;
    u8 pad_0c[4];
    s32 unk_10;
    s32 unk_14;
} Unk0207adc4InitState;

/* Big-endian ADX header fields read by 0207afe0. The encoding/block/bitdepth/
 * channel bytes are signed in the original, so they are s8 here. */
typedef struct Unk0207adc4AdxHeader {
    u8 magic_0;
    u8 magic_1;
    u8 copyright_offset_0;
    u8 copyright_offset_1;
    s8 encoding_type;
    s8 block_size;
    s8 sample_bitdepth;
    s8 channel_count;
    u8 sample_rate_0;
    u8 sample_rate_1;
    u8 sample_rate_2;
    u8 sample_rate_3;
    u8 total_samples_0;
    u8 total_samples_1;
    u8 total_samples_2;
    u8 total_samples_3;
} Unk0207adc4AdxHeader;

extern Unk0207adc4Nest data_02172910;
extern Unk0207adc4Pair data_02172920;
extern char data_02172948[0x100]; /* size from the 0x100-byte clear */
extern Unk0207adc4Hooks data_02172d88;

extern void *func_020119c0(void *destination, s32 value, u32 size);
extern void func_020821e0(void);
extern void func_020821f0(void);
extern void func_0207c1e0(const char *message);
extern void func_0207c3e0(void);
extern void func_0207f308(void);
extern void func_0208d670(void);
void func_0207ae2c(void);
void func_0207ae30(void);
void func_0207c3cc(void);
void func_0207c720(void);
void func_0207c734(void);

/** Enter one nesting level; on the first entry the word at +0x04 is cleared. */
void func_0207adc4(void)
{
    data_02172910.unk_08++;
    if (data_02172910.unk_08 == 1) {
        data_02172910.unk_04 = 0;
    }
}

/** Leave one nesting level; when the count returns to zero +0x04 is cleared. */
void func_0207adec(void)
{
    data_02172910.unk_08--;
    if (data_02172910.unk_08 == 0) {
        data_02172910.unk_04 = 0;
    }
}

/** Enter the pair used around the work at 0207c3e4 via the CRI platform hook. */
void func_0207ae14(void)
{
    func_020821e0();
}

/** Leave through the companion platform hook on both paths at 0207c3f8 and 0207c408. */
void func_0207ae20(void)
{
    func_020821f0();
}

/** Opening hook before 0207c734 in 0207c720. The original returns immediately. */
void func_0207ae2c(void)
{
    return;
}

/** Closing hook after 0207c734 in 0207c720. The original returns immediately. */
void func_0207ae30(void)
{
    return;
}

extern s32 data_02175c38;
/* Stereo decoder entry points remain external while they are on the hard list
 * in docs/functions/libs-cri-cri-0207adc4.md; the delink supplies them. */
extern s32 func_0207bd48(s16 *data, s32 size, s16 *offset, s16 *coef, s32 arg4,
                         s16 *arg5, s16 arg6, s16 arg7, s16 *arg8, s16 arg9,
                         s16 arg10);
extern s32 func_0207b934(s16 *data, s32 size, s16 *offset, s16 *coef, s32 arg4,
                         s16 *arg5, s16 arg6, s16 arg7, s16 *arg8, s16 arg9,
                         s16 arg10);

/** Decode one ADX block with the mono/stereo variant selected by
 * data_02175c38 and return the decoder's result (0 on success). The four
 * halfword arguments are passed sign-extended to the shared decoders. */
s32 func_0207c0dc(s16 *data, s32 size, s16 *offset, s16 *coef, s32 arg4,
                  s16 *arg5, s16 arg6, s16 arg7, s16 *arg8, s16 arg9,
                  s16 arg10)
{
    s32 result;

    if (data_02175c38 == 0)
        result = func_0207bd48(data, size, offset, coef, arg4, arg5, arg6, arg7, arg8, arg9, arg10);
    else
        result = func_0207b934(data, size, offset, coef, arg4, arg5, arg6, arg7, arg8, arg9, arg10);
    return result;
}

/** Clear the 0x100-byte buffer at data_02172948 and both words at data_02172920. */
void func_0207c180(void)
{
    func_020119c0(data_02172948, 0, 0x100);
    data_02172920.unk_00 = 0;
    data_02172920.unk_04 = 0;
}

/** Second copy of 0207c180 with identical instructions and the same targets. */
void func_0207c1b0(void)
{
    func_020119c0(data_02172948, 0, 0x100);
    data_02172920.unk_00 = 0;
    data_02172920.unk_04 = 0;
}

extern Unk0207adc4CallbackState data_02172a48;
extern void func_0207e748(void);
extern void func_0207e6d8(void);
extern void func_0208d644(void);
extern void func_0207e768(void);

/** Run the ADXT work stages. The state at +0x10 guards re-entry: a nonzero
 * state only re-enters the platform hook and aborts. A registered +0x08
 * callback runs once before the stages, and the optional +0x00 callback runs
 * with the +0x14 argument last. */
void func_0207c3e0(void)
{
    func_0207ae14();
    if (data_02172a48.unk_10 != 0) {
        func_0207ae20();
        return;
    }
    data_02172a48.unk_10 = 1;
    func_0207ae20();
    if (data_02172a48.unk_08 != 0)
        data_02172a48.unk_08(data_02172a48.unk_04);
    data_02172a48.unk_10 = 3;
    func_0207e748();
    data_02172a48.unk_10 = 4;
    func_0207e6d8();
    data_02172a48.unk_10 = 5;
    func_0208d644();
    data_02172a48.unk_10 = 6;
    func_0207e6d8();
    data_02172a48.unk_10 = 7;
    func_0207e748();
    data_02172a48.unk_10 = 9;
    func_0207e768();
    data_02172a48.unk_10 = 0;
    if (data_02172a48.unk_00 != 0)
        data_02172a48.unk_00(data_02172a48.unk_14);
}

/** Run 0207c3e0 between the empty hooks 0207ae2c and 0207ae30. */
void func_0207c3cc(void)
{
    func_0207ae2c();
    func_0207c3e0();
    func_0207ae30();
}

/** Callback referenced at 0207c620 forwards only the borrowed message in r1. */
void func_0207c4ac(void *context, const char *message)
{
    func_0207c1e0(message);
}

/** The separate callback at 0207c624 also discards the context and reports the message. */
void func_0207c4bc(void *context, const char *message)
{
    func_0207c1e0(message);
}

/** Adapt 0207c720 to the callback referenced at 0207c63c, always returning zero. */
int func_0207c4cc(void)
{
    func_0207c720();
    return 0;
}

/** Adapt 0207f308 to the callback referenced at 0207c630, always returning zero. */
int func_0207c4dc(void)
{
    func_0207f308();
    return 0;
}

/** Adapt 0207c3cc to a zero-returning callback shape like 0207c4cc. */
int func_0207c4ec(void)
{
    func_0207c3cc();
    return 0;
}

/** Run 0207c734 between the empty hooks 0207ae2c and 0207ae30. */
void func_0207c720(void)
{
    func_0207ae2c();
    func_0207c734();
    func_0207ae30();
}

/** Call the optional hook at +0x08 (with +0x04), then 0208d670, then the
 * optional hook at +0x00 (with +0x0c). Null hooks are skipped. */
void func_0207c734(void)
{
    if (data_02172d88.unk_08 != 0) {
        data_02172d88.unk_08(data_02172d88.unk_04);
    }
    func_0208d670();
    if (data_02172d88.unk_00 != 0) {
        data_02172d88.unk_00(data_02172d88.unk_0c);
    }
}

/** Search aligned halfwords for the byte-swapped 0x8000 marker.
 * Return its byte offset through offset, or clear it and return -1 on failure. */
s32 func_0207af80(const u8 *data, s32 size, s16 *offset)
{
    s32 found = 0x7fffffff;
    for (s32 i = 0; i < size - 1; i += 2) {
        if (*(const u16 *)(data + i) == 0x80) {
            found = i < found ? i : found;
            break;
        }
    }
    if (found != 0x7fffffff) {
        *offset = found;
        return 0;
    }
    *offset = 0;
    return -1;
}

/* Both header readers interpret the swapped length as signed. */
static inline s16 swapHeaderWord(s32 word)
{
    return ((word >> 8) & 0xff) | (((u32)word << 8) & 0xff00);
}

/** Read the base ADX header fields into the caller's outputs.
 * Returns -1 for fewer than 16 bytes and -2 for a wrong 0x8000 marker.
 * The block size excludes the two-byte frame header, so the caller receives
 * samples_per_block = (block_size - 2) * 8 / bit depth (0 when the depth is 0). */
s32 func_0207afe0(const Unk0207adc4AdxHeader *hdr, s32 size, s16 *audio_offset,
                  s8 *encoding_type, s8 *sample_bitdepth, s8 *block_size,
                  s8 *channel_count, u32 *sample_rate, u32 *total_samples,
                  s32 *samples_per_block)
{
    u16 magic;

    if (size < 16)
        return -1;
    magic = (hdr->magic_0 << 8) | hdr->magic_1;
    if (magic != 0x8000)
        return -2;
    *audio_offset = ((hdr->copyright_offset_0 << 8) | hdr->copyright_offset_1) + 4;
    *encoding_type = hdr->encoding_type;
    *block_size = hdr->block_size;
    *sample_bitdepth = hdr->sample_bitdepth;
    *channel_count = hdr->channel_count;
    *sample_rate = ((u32)hdr->sample_rate_0 << 24) | (hdr->sample_rate_1 << 16) |
                   (hdr->sample_rate_2 << 8) | hdr->sample_rate_3;
    *total_samples = ((u32)hdr->total_samples_0 << 24) | (hdr->total_samples_1 << 16) |
                     (hdr->total_samples_2 << 8) | hdr->total_samples_3;
    if (*sample_bitdepth == 0) {
        *samples_per_block = 0;
    } else {
        *samples_per_block = (*block_size - 2) * 8 / *sample_bitdepth;
    }
    return 0;
}

/** Read the high-pass frequency of an ADPCM2 ADX header.
 * Returns -1 for fewer than 18 bytes or a header shorter than 14 bytes, and -2
 * for a wrong 0x8000 marker. */
s32 func_0207b0d0(const u8 *data, s32 size, s16 *high_pass_frequency)
{
    if (size < 18)
        return -1;
    if ((u16)swapHeaderWord(*(const u16 *)data) != 0x8000)
        return -2;
    if (swapHeaderWord(*(const s16 *)(data + 2)) < 14)
        return -1;
    *high_pass_frequency = swapHeaderWord(*(const u16 *)(data + 16));
    return 0;
}

/** Read bytes 18 and 19 from an aligned 0x8000 header.
 * Return -1 for short data and -2 for a different marker. */
s32 func_0207b160(const u8 *data, s32 size, u8 *first, u8 *second)
{
    if (size < 20)
        return -1;
    if ((u16)swapHeaderWord(*(const u16 *)data) != 0x8000)
        return -2;
    if (swapHeaderWord(*(const s16 *)(data + 2)) < 16)
        return -1;
    *first = data[18];
    *second = data[19];
    return 0;
}

/** Read the idle-loop halfword pairs of an ADX header.
 * version/flags are supplied by 0207b160; below version 4 all four outputs are
 * cleared. Any 0207b160 failure (short data, wrong marker or short header)
 * returns -1; -2 only comes from the version-4 marker recheck. */
s32 func_0207b1e4(const u8 *data, s32 size, s16 *first, s16 *second)
{
    u8 version;
    u8 flags;

    if (func_0207b160(data, size, &version, &flags) != 0)
        return -1;
    if (version >= 4) {
        if (size < 32)
            return -1;
        if ((u16)swapHeaderWord(*(const u16 *)data) != 0x8000)
            return -2;
        if (swapHeaderWord(*(const s16 *)(data + 2)) < 28)
            return -1;
        first[0] = swapHeaderWord(*(const u16 *)(data + 24));
        second[0] = swapHeaderWord(*(const u16 *)(data + 26));
        first[1] = swapHeaderWord(*(const u16 *)(data + 28));
        second[1] = swapHeaderWord(*(const u16 *)(data + 30));
    } else {
        second[1] = 0;
        first[1] = 0;
        second[0] = 0;
        first[0] = 0;
    }
    return 0;
}

/** Include the four-byte prefix in the length of an aligned 0x8001 header.
 * Return -1 for short data and -2 for a different marker. */
s32 func_0207b70c(const u8 *data, s32 size, s16 *length)
{
    if (size < 16)
        return -1;
    if ((u16)swapHeaderWord(*(const u16 *)data) != 0x8001)
        return -2;
    *length = swapHeaderWord(*(const s16 *)(data + 2));
    *length += 4;
    return 0;
}

/* 32-bit counterpart of swapHeaderWord for the big-endian loop fields. */
static inline s32 swapHeaderLong(s32 word)
{
    return ((word >> 24) & 0xff) | ((word >> 8) & 0xff00) | ((word << 8) & 0xff0000) | (word << 24);
}

/** Read the single loop record of an ADX header (parallels ADX_DecodeInfoExLoop).
 * The record follows the 20-byte base header, or 32 bytes for version 4.
 * Errors from 0207b160 are returned unchanged; short data or a short header
 * length returns -1, a wrong marker or a loop count other than 1 returns -2.
 * field_02 is cleared first so it reads 0 on every early failure. */
s32 func_0207b318(const u8 *data, s32 size, s32 *field_00, s16 *field_02,
                  s16 *field_06, s32 *field_08, s32 *field_0c,
                  s32 *field_10, s32 *field_14)
{
    u8 version;
    u8 flags;
    s32 result;
    s32 need;
    s32 offset;
    const u8 *loop;

    *field_02 = 0;
    result = func_0207b160(data, size, &version, &flags);
    if (result != 0)
        return result;
    /* need = 24-byte base (the 20-byte header plus the 4-byte record prefix)
     * + 24 (one loop record),
     * plus 12 for the version-4 extension. The ROM adds the record size to the
     * base at run time, so the two adds are kept instead of a folded 48. */
    need = 24;
    need += 24;
    if (version == 4)
        need += 12;
    if (size < need)
        return -1;
    if ((u16)swapHeaderWord(*(const u16 *)data) != 0x8000)
        return -2;
    if (swapHeaderWord(*(const s16 *)(data + 2)) < need - 4)
        return -1;
    offset = 20;
    if (version == 4)
        offset += 12;
    loop = data + offset;
    *field_00 = swapHeaderWord(*(const s16 *)loop);
    *field_02 = swapHeaderWord(*(const s16 *)(loop + 2));
    if (*field_02 != 1)
        return -2;
    *field_06 = swapHeaderWord(*(const s16 *)(loop + 6));
    *field_08 = swapHeaderLong(*(const s32 *)(loop + 8));
    *field_0c = swapHeaderLong(*(const s32 *)(loop + 12));
    *field_10 = swapHeaderLong(*(const s32 *)(loop + 16));
    *field_14 = swapHeaderLong(*(const s32 *)(loop + 20));
    return 0;
}

/* 16-byte identifier carried by the AINF record; a struct so it copies as a block. */
typedef struct Unk0207adc4AinfId {
    u8 bytes[16];
} Unk0207adc4AinfId;

/** Read the AINF record of an ADX header (parallels ADX_DecodeInfoAinf).
 * The record follows the 20-byte base header (32 bytes for version 4), the
 * four-byte loop prefix and, when the loop count is nonzero, one 20-byte loop.
 * Errors from 0207b160 are returned unchanged; short data or a short header
 * length returns -1, a wrong marker or a missing "AINF" tag (0x41494e46)
 * returns -2. ainf_length is cleared first so it reads 0 on every failure.
 * field_18 and field_1c (two halfwords) are named by their record offsets. */
s32 func_0207b510(const u8 *data, s32 size, s32 *ainf_length, Unk0207adc4AinfId *data_id,
                  s16 *field_18, s16 *field_1c)
{
    u8 version;
    u8 flags;
    s32 result;
    s32 need;
    s32 offset;
    s16 loop_count;
    const u8 *ainf;
    const s8 *tail;

    *ainf_length = 0;
    result = func_0207b160(data, size, &version, &flags);
    if (result != 0)
        return result;
    /* Two adds as in the ROM: 24 + 36 bytes, plus 12 for version 4. */
    need = 24;
    need += 36;
    if (version == 4)
        need += 12;
    if (size < need)
        return -1;
    if ((u16)swapHeaderWord(*(const u16 *)data) != 0x8000)
        return -2;
    if (swapHeaderWord(*(const s16 *)(data + 2)) < need - 4)
        return -1;
    offset = 20;
    if (version == 4)
        offset += 12;
    loop_count = swapHeaderWord(*(const s16 *)(data + offset + 2));
    offset += 4;
    if (loop_count != 0)
        offset += 20;
    ainf = data + offset;
    if ((((u32)ainf[0] << 24) | (ainf[1] << 16) | (ainf[2] << 8) | ainf[3]) != 0x41494e46)
        return -2;
    *ainf_length = swapHeaderLong(*(const s32 *)(ainf + 4));
    *data_id = *(const Unk0207adc4AinfId *)(data + (offset + 8));
    /* The signed-byte view makes mwcc recompute the record address, as the ROM
     * does, instead of reusing ainf. */
    tail = (const s8 *)data + offset;
    *field_18 = swapHeaderWord(*(const s16 *)(tail + 24));
    field_1c[0] = swapHeaderWord(*(const s16 *)(tail + 28));
    field_1c[1] = swapHeaderWord(*(const s16 *)(tail + 30));
    return 0;
}

/* Signed value added to every decoded sample (bss). */
extern s32 data_0217291c;
/* Sixteen words mapping a low nibble to its value. The ROM loads the address
 * 0x0212ebd0 from the literal pool; symbols.txt has no symbol there yet. */
extern const s32 data_0212ebd0[];

/* Saturate a decoded sample to the signed 16-bit range. A macro because the
 * sample stays in its 32-bit history variable. */
#define UNK0207ADC4_CLAMP16(x)        \
    if (x > 0x7fff || x < -0x8000)    \
        x = x < -0x8000 ? -0x8000 : x > 0x7fff ? 0x7fff : x

/** Decode count 4-bit ADX blocks of one channel into 32 samples each (parallels
 * ADX_DecodeMono4): a big-endian scale header XORed with a running key, then 16
 * data bytes, predicted from the two previous samples with the 4.12
 * coefficients k0/k1. history holds those two samples, newest first, and *key
 * advances once per block as (key * key_mul + key_add) & 0x7fff. Return count,
 * or the number of blocks decoded when a header with bit 15 set stops the
 * stream early; history is not written back in that case. Called by 020809b8. */
s32 func_0207b784(const s16 *src, s32 count, s16 *dst, s16 *history, s16 k0,
                  s16 k1, s16 *key, s16 key_mul, s16 key_add)
{
    /* The declaration order is what reproduces the ROM's register allocation. */
    s32 i;
    const s8 *data;
    s32 newest;
    s32 byte;
    s16 header;
    s16 scale;
    s32 j;
    s32 older;

    newest = history[0];
    older = history[1];
    for (i = 0; i < count; i++) {
        header = swapHeaderWord(*src);
        if (header & 0x8000)
            return i;
        scale = ((header ^ *key) & 0x1fff) + 1;
        *key = *key * key_mul + key_add;
        *key &= 0x7fff;
        src++;
        data = (const s8 *)src;
        for (j = 0; j < 32; j += 2) {
            byte = *data++;
            /* The high nibble is signed by the arithmetic shift. */
            older = (byte >> 4) * scale + ((k0 * newest + k1 * older) >> 12);
            older += data_0217291c;
            UNK0207ADC4_CLAMP16(older);
            *dst++ = older;
            /* byte is reused for the table value to match the ROM. */
            byte = data_0212ebd0[byte & 0xf];
            newest = byte * scale + ((k0 * older + k1 * newest) >> 12);
            newest += data_0217291c;
            UNK0207ADC4_CLAMP16(newest);
            *dst++ = newest;
        }
        src = (const s16 *)data;
    }
    history[0] = newest;
    history[1] = older;
    return count;
}

/* Called with 2.0 and with a non-negative product below, so 0201d8c4 behaves
 * as sqrt; 0201b27c receives 2*pi*cutoff/rate, i.e. cos. Names stay neutral. */
extern double func_0201d8c4(double x);
extern double func_0201b27c(double x);

/** Compute the two 4.12 fixed-point ADX prediction coefficients for a
 * high-pass cutoff (parallels ADX_GetCoefficient). 6.2831855f is 2*pi and
 * 4096.0f the 4.12 scale (both literal-pool words). */
void func_0207ae34(s32 cutoff, s32 sample_rate, s16 *coef1, s16 *coef2)
{
    float a;
    float b;
    float c;

    a = (float)func_0201d8c4(2.0) - (float)func_0201b27c(cutoff * 6.2831855f / sample_rate);
    b = (float)func_0201d8c4(2.0) - 1.0f;
    c = (a - (float)func_0201d8c4((a + b) * (a - b))) / b;
    *coef1 = (s16)(c * 2.0f * 4096.0f);
    *coef2 = (s16)(-c * c * 4096.0f);
}

extern const char data_02145d78[], data_02145d80[], data_02145d88[];
extern void func_02082220(const char *format, ...);
extern char *func_0208d69c(char *destination, u32 size, const char *source, u32 count);
extern char *func_0208d6c0(char *destination, u32 size, const char *source, u32 count);
extern u32 func_02015118(const char *text);
extern void func_0207c2b4(s32 value, char *buffer, s32 size);

/** Deliver the shared copy to the registered callback before reporting it.
 * A null input reports a fixed diagnostic directly. */
void func_0207c1e0(const char *message)
{
    if (!message) {
        func_02082220(data_02145d78);
        return;
    }
    func_0208d69c(data_02172948, 256, message, 255);
    if (data_02172920.unk_00)
        data_02172920.unk_00(data_02172920.unk_04, data_02172948);
    func_02082220(data_02172948);
}

/** Join two borrowed message parts for the callback and reporter.
 * Either null input bypasses the callback. */
void func_0207c23c(const char *first, const char *second)
{
    if (!first || !second) {
        func_02082220(data_02145d80);
        return;
    }
    func_0208d69c(data_02172948, 256, first, 255);
    func_0208d6c0(data_02172948, 256, second, 255);
    if (data_02172920.unk_00)
        data_02172920.unk_00(data_02172920.unk_04, data_02172948);
    func_02082220(data_02172948);
}

extern char data_02172928[32];

/** Write value as raw decimal remainders (least significant first) into the
 * caller's buffer, then prepend the reversed contents of data_02172928. The
 * copy is capped at base - 1 and the result is always null-terminated. */
void func_0207c2b4(s32 value, char *str, s32 base)
{
    s32 i;
    s32 len;

    for (i = 0; i < 32; i++) {
        str[i] = value % 10;
        value /= 10;
        if (value == 0) {
            str[i] = '\0';
            break;
        }
    }
    len = func_02015118(data_02172928);
    if (len >= base - 1)
        len = base - 1;
    for (i = 0; i < len; i++)
        str[i] = ((const s8 *)data_02172928)[len - 1 - i];
    str[i] = '\0';
}

/** Format two decimal values with a separator in the caller's buffer.
 * The original uses a fixed four-byte budget for the final conversion. */
void func_0207c360(s32 first, s32 second, char *buffer, s32 size)
{
    func_0207c2b4(first, buffer, size);
    func_0208d6c0(buffer, size, data_02145d88, size - func_02015118(buffer) - 1);
    func_0207c2b4(second, buffer + func_02015118(buffer), 4 - func_02015118(buffer));
}

/* The release path reloads the count after decrementing it. */
typedef struct Unk0207adc4State {
    u8 pad_00[12];
    volatile s32 count;
} Unk0207adc4State;

extern Unk0207adc4State data_02172d98;
extern u32 data_02172dac[180];
extern void func_0207a0dc(void);

/** Initialize and clear the shared 720-byte area on the first acquisition. */
void func_0207c774(void)
{
    if (!data_02172d98.count) {
        func_0207a0dc();
        __builtin__clear(data_02172dac, sizeof(data_02172dac));
    }
    data_02172d98.count++;
}

/** Clear the shared area when the last reference is released. */
void func_0207c7d4(void)
{
    data_02172d98.count--;
    if (!data_02172d98.count)
        __builtin__clear(data_02172dac, sizeof(data_02172dac));
}

extern Unk0207adc4InitState data_02172a60;
extern char *data_02145d90;
extern const char data_02145d94[], data_02145da4[], data_02145db4[];
extern const char data_02145dc8[], data_02145e14[];
extern u32 data_02172a78[196];
extern void func_0208d674(void);
extern void func_02082004(void);
extern void func_02080afc(void);
extern void func_02081774(void);
extern void func_0207d904(void);
extern void func_0208d63c(void);
extern void func_02083954(void);
extern void func_0208d650(void);
extern void func_02082718(void);
extern void func_0208396c(void (*callback)(void *, const char *), void *arg);
extern void func_0208d660(void (*callback)(void *, const char *), void *arg);
extern void func_02082464(s32 id, s32 sub, int (*callback)(void), void *arg,
                          const char *name);
extern s32 func_020822e8(s32 id, int (*callback)(void), void *arg,
                           const char *name);
extern void func_0207f2d8(s32 frequency);
extern void func_0207ed58(void);
extern void func_02083960(void);
extern void func_0208d640(void);
extern void func_0207d95c(void);
extern void func_0208d654(void);
extern void func_020823b4(s32 id, s32 value);
extern void func_02082748(void);
extern void func_020817ec(void);
extern void func_02080b6c(void);
extern void func_02082074(void);
extern void func_0208228c(const char *message);
extern void func_0207ebb0(void *work);

/** Register the ADX subsystems on the first initialization and prepare the
 * four-record work table. Re-entry only raises the +0x10 count. The build
 * string pointer at data_02145d90 is rewritten every call; the two server ids
 * returned by func_020822e8 are stored for 0207c644 to unregister. */
void func_0207c4fc(void)
{
    data_02145d90 = (char *)0x0212ec10;
    func_0208d674();
    if (data_02172a60.unk_10 == 0) {
        func_0207adc4();
        func_0207ae14();
        func_02082004();
        func_02080afc();
        func_02081774();
        func_0207c180();
        func_0207d904();
        func_0207c774();
        func_0208d63c();
        func_02083954();
        func_0208d650();
        func_02082718();
        func_0208396c(func_0207c4ac, 0);
        func_0208d660(func_0207c4bc, 0);
        __builtin__clear(data_02172a78, sizeof(data_02172a78));
        func_02082464(2, 1, func_0207c4dc, 0, data_02145d94);
        data_02172a60.unk_14 = func_020822e8(4, func_0207c4ec, 0, data_02145da4);
        data_02172a60.unk_08 = func_020822e8(5, func_0207c4cc, 0, data_02145db4);
        data_02172a60.unk_04 = 0;
        data_02172a60.unk_00 = 0;
        func_0207f2d8(60);
        func_0207ae20();
    }
    data_02172a60.unk_10++;
}

/** Shut down the ADX subsystems when the +0x10 count reaches zero, then clear
 * every occupied record in the four-entry work table. A nonpositive count
 * reports data_02145dc8 instead of touching the table. */
void func_0207c644(void)
{
    s32 i;
    u8 *work;

    if (data_02172a60.unk_10 <= 0) {
        func_0208228c(data_02145dc8);
        return;
    }
    if (--data_02172a60.unk_10 != 0)
        return;
    func_0207ed58();
    func_02083960();
    func_0208d640();
    func_0207d95c();
    func_0208d654();
    func_0207ae14();
    func_020823b4(2, 1);
    func_020823b4(4, data_02172a60.unk_14);
    func_020823b4(5, data_02172a60.unk_08);
    func_02082748();
    func_0207c7d4();
    func_0207c1b0();
    func_020817ec();
    func_02080b6c();
    func_02082074();
    func_0207ae20();
    func_0207adec();
    work = (u8 *)data_02172a78;
    for (i = 0; i < 4; work += 0xc4, i++) {
        if (FIELD(s8, work, 0) != 0) {
            func_0208228c(data_02145e14);
            func_0207ebb0(work);
        }
    }
}
