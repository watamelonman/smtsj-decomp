/* CRI player/frame helpers from the translation unit beginning at 0x02087268.
 * Only the fields established by the original ARM instructions are named; the
 * remaining functions of the unit still link from the delinked original. */
#include "types.h"

/** 0x30-byte frame descriptor at player +0x1b8, filled bit by bit by 0208745c
 * from the bit reader. The twelve words are independent fields of the
 * per-frame header; the two-bit slots are decoded as 0..3. */
typedef struct Cri02087268Frame {
    s32 unk_000;  /* +0x00: one-bit field, selects the sample-rate row */
    s32 unk_004;  /* +0x04: 4 - two-bit field, channel-count code */
    s32 unk_008;  /* +0x08: inverted one-bit field */
    s32 unk_00c;  /* +0x0c: four-bit field */
    s32 unk_010;  /* +0x10: two-bit field, sample-rate column */
    s32 unk_014;  /* +0x14: one-bit field */
    s32 unk_018;  /* +0x18: one-bit field */
    s32 unk_01c;  /* +0x1c: two-bit field, format selector (3 = slot table) */
    s32 unk_020;  /* +0x20: two-bit field, slot-table row */
    s32 unk_024;  /* +0x24: one-bit field */
    s32 unk_028;  /* +0x28: one-bit field */
    s32 unk_02c;  /* +0x2c: two-bit field */
} Cri02087268Frame;

/** Playback header at player +0x1e8. 02087564 derives the fields at +0x04,
 * +0x08, +0x10, +0x14 and +0x18 from the frame descriptor; the +0x34
 * halfwords pack two-bit slot widths for the two channels. */
typedef struct Cri02087268Header {
    u32 unk_000;    /* +0x00: nonzero keeps only the +0x04/+0x08 fields */
    s32 unk_004;    /* +0x04: channel count */
    s32 unk_008;    /* +0x08: sample rate selected from data_0214761c */
    s32 unk_00c;    /* +0x0c: player +0x1f4, returned by 0208740c */
    s32 unk_010;    /* +0x10: number of coefficient rows (30 stereo, 32 mono) */
    s32 unk_014;    /* +0x14: rows present in the bitstream */
    u8 *unk_018;    /* +0x18: coefficient/band table published by 02086c38 */
    u8 pad_01c[0x34 - 0x1c];
    s16 unk_034[4]; /* +0x34: packed two-bit widths, one pair per channel */
} Cri02087268Header;

/** Borrowed player record. The 0xa2c-byte extent and the areas at +0x1e8,
 * +0x224 and +0x424 were established by the CRI unit 02086b70; this card adds
 * the frame descriptor, the byte flags, the state word and the blob at +0xa24. */
typedef struct Cri02087268Player {
    u8 *unk_000;  /* +0x000: sample table combined with a 0x40-byte frame offset */
    u8 pad_004[0x1a0];
    s32 *unk_1a4; /* +0x1a4: coefficient table forwarded to 020879a0 */
    u8 pad_1a8;
    s8 unk_1a9;    /* nonzero selects the header word in 0208740c */
    u8 pad_1aa;
    s8 unk_1ab;    /* signed byte returned by 020873f4 */
    s32 unk_1ac;   /* 0xc marks the finished state */
    void *unk_1b0; /* bit-reader handle forwarded to the frame helpers */
    void *unk_1b4; /* context forwarded to 020898d4 */
    Cri02087268Frame unk_1b8;  /* +0x1b8: parsed frame descriptor */
    Cri02087268Header unk_1e8; /* +0x1e8: derived playback header */
    u32 unk_224[2][32];    /* per-channel flags, 32 words per channel */
    u32 unk_324[2][32];    /* per-channel slot widths, 32 words per channel */
    u32 unk_424[2][3][32]; /* per-channel/per-frame slot numbers */
    u8 pad_724[0x300];
    u8 unk_a24[8];
} Cri02087268Player;

extern s32 func_02086c38(s32 unused, u32 *value);
extern s32 func_0208a824(void *reader, s32 bits);
extern s32 func_0208a8d4(void *reader);
extern s32 func_0208a7f4(void *reader, s32 bits);
extern s32 func_02087424(void);
/** Sample-rate rows selected by the frame's format fields: 22.05/24/16 kHz in
 * row 0 and 44.1/48/32 kHz in row 1. 02087564 stores the value at header
 * +0x08. */
extern u32 data_0214761c[][4];
/** Row count selected by the frame's channel code and +0x20; values are
 * 4/8/12/16. 02087564 stores the value at header +0x14. */
extern u32 data_021477a4[][4];
/** Width masks 0, 1, 3, ... 0xff used for the packed three-value read. */
extern u32 data_021477d4[];
/** Decodes one 0x40-byte frame. The delinked callee's field reads at r0+4,
 * r0+0xc and r0+0x10 show that its first argument is the context held in the
 * player's +0x1b4 slot; the source buffer at +0 is the second argument.
 * See DEC-043. */
extern void func_020898d4(void *context, void *source, s32 index, void *dest);
extern s32 func_0208745c(void *reader, Cri02087268Frame *frame);
extern void func_02087564(Cri02087268Frame *frame, Cri02087268Header *header);
extern void func_02087610(void *reader, Cri02087268Header *header,
                          u32 dest[][32]);
extern void func_02087714(void *reader, Cri02087268Header *header,
                          u32 flags[][32], u32 widths[][32],
                          u32 factors[][3][32]);
/** Forwards the coefficient-table getter 02086c38; 02087564 supplies the
 * frame descriptor and channel count, which the wrapper does not use. The
 * getter's second parameter is the `u32 *` destination documented in
 * cri_02086b70.c, so this wrapper preserves that type. */
extern s32 func_02087550(Cri02087268Frame *frame, s32 channels, u32 *value);
/** Expands the coefficient rows into the caller's sample table. `reader` is the
 * bit reader, `header` the playback header, `flags` the per-channel bit flags,
 * `factors` the per-channel/per-frame slot numbers, `frame` selects the
 * 0x80-byte factor group (0..2), `samples` receives channel-major signed
 * samples (3 blocks of 32 per channel) and `coef` is the 64-entry scale
 * table at player +0x1a4. */
extern void func_020879a0(void *reader, Cri02087268Header *header,
                          u32 flags[][32], u32 factors[][3][32], s32 frame,
                          s16 samples[][3][32], s32 *coef);

/** Copies one eight-byte blob as four two-byte moves. The loop shape keeps the
 * destination in the same register as the original 0208742c. */
static inline void Cri02087268CopyBlob8(u8 *dst, const u8 *src)
{
    u8 *d = dst;
    const u8 *s = src;
    u32 n = 4;
    do {
        u8 lo = s[0];
        u8 hi = s[1];
        s += 2;
        d[0] = lo;
        d[1] = hi;
        d += 2;
    } while (--n != 0);
}

/** Brings a fresh player to the framed state. Verifies the bit-reader session
 * (0208a8d4), requires the 20-bit sync word (0208a7f4), parses the 0x30-byte
 * frame descriptor into player +0x1b8, derives the playback header at +0x1e8
 * and expands the per-channel flag/width/slot tables. Returns 0 on success,
 * 1 when the reader is already inside a frame, and -1 when a stage fails;
 * caller 02089ed4 uses the value directly. */
s32 func_02087268(Cri02087268Player *player)
{
    s32 result;

    if (player->unk_1b0 == 0) return -1;
    result = func_0208a8d4(player->unk_1b0);
    if (result == -1) return -1;
    if (result != 1) return 1;
    if (func_0208a7f4(player->unk_1b0, 20) == 0) return -1;
    if (func_0208745c(player->unk_1b0, &player->unk_1b8) < 0) return -1;
    func_02087564(&player->unk_1b8, &player->unk_1e8);
    func_02087610(player->unk_1b0, &player->unk_1e8, player->unk_224);
    func_02087714(player->unk_1b0, &player->unk_1e8, player->unk_224,
                  player->unk_324, player->unk_424);
    player->unk_1a9 = 1;
    player->unk_1ac = 0;
    return 0;
}

/** Reports whether the player has reached the finished state 0xc. The caller
 * at 02089e04 uses it to decide whether a new frame must be built. */
s32 func_0208733c(Cri02087268Player *player)
{
    return player->unk_1ac == 0xc;
}

/** Builds one 0x60-byte frame for the three sub-frames at player +0 and copies
 * the decoded frames to the caller's destination. Returns 0 without touching
 * the destination when the player already reached state 0xc, otherwise 0x60
 * after advancing the state. Caller 02089ed4 passes the destination frame. */
s32 func_02087350(Cri02087268Player *player, u8 *dest)
{
    s32 state;
    s32 i;
    u32 offset;

    state = player->unk_1ac;
    if (state == 0xc) return 0;
    func_020879a0(player->unk_1b0, &player->unk_1e8, player->unk_224,
                   player->unk_424, state >> 2,
                   (s16 (*)[3][32])player->unk_000, player->unk_1a4);
    i = 0;
    offset = 0;
    for (; i < 3; i++) {
        func_020898d4(player->unk_1b4, player->unk_000 + offset, 0, dest);
        dest += 0x40;
        offset += 0x40;
    }
    player->unk_1ac++;
    return 0x60;
}

/** Returns the signed byte flag at +0x1ab. Wrapper 0208a0a8 forwards it for
 * the surrounding state machine. */
s32 func_020873f4(Cri02087268Player *player)
{
    return player->unk_1ab;
}

/** Tail-forwards the constant frame-size query 02087424; wrapper 0208a0b8
 * adds the player indirection. */
s32 func_02087400(void)
{
    return func_02087424();
}

/** Returns the signed +0x1f4 header word when the +0x1a9 flag is set, or zero
 * otherwise. Caller 02089ed4 clamps its output count with the result. */
s32 func_0208740c(Cri02087268Player *player)
{
    return player->unk_1a9 == 0 ? 0 : player->unk_1e8.unk_00c;
}

/** Reports the fixed 0x60-byte frame size used by 02087350. */
s32 func_02087424(void)
{
    return 0x60;
}

/** Copies the caller's eight-byte blob into the player's +0xa24 area; wrapper
 * 0208a0c8 passes the player and the source pointer through. */
void func_0208742c(Cri02087268Player *player, const u8 *src)
{
    Cri02087268CopyBlob8(player->unk_a24, src);
}

/** Parses the frame descriptor: one- and two-bit fields are read in a fixed
 * order into the twelve words at player +0x1b8. Returns 0 when the descriptor
 * names format 3 with slot row 0, otherwise -1; 02087268 aborts the frame on
 * -1. See DEC-043 for the bit-reader contract. */
s32 func_0208745c(void *reader, Cri02087268Frame *frame)
{
    frame->unk_000 = func_0208a824(reader, 1);
    frame->unk_004 = 4 - func_0208a824(reader, 2);
    frame->unk_008 = func_0208a824(reader, 1) == 0 ? 1 : 0;
    frame->unk_00c = func_0208a824(reader, 4);
    frame->unk_010 = func_0208a824(reader, 2);
    frame->unk_014 = func_0208a824(reader, 1);
    frame->unk_018 = func_0208a824(reader, 1);
    frame->unk_01c = func_0208a824(reader, 2);
    frame->unk_020 = func_0208a824(reader, 2);
    frame->unk_024 = func_0208a824(reader, 1);
    frame->unk_028 = func_0208a824(reader, 1);
    frame->unk_02c = func_0208a824(reader, 2);
    if (frame->unk_01c != 3 || frame->unk_020 != 0) {
        return -1;
    }
    return 0;
}

/** Forwards the caller's third argument to the shared word setter 02086c38
 * with a zero first argument, so the setter publishes the coefficient table
 * into header +0x18. The frame and channel arguments are part of the original
 * call shape but not forwarded. */
s32 func_02087550(Cri02087268Frame *frame, s32 channels, u32 *value)
{
    (void)frame;
    (void)channels;
    return func_02086c38(0, value);
}

/** Derives the playback header from the frame descriptor. The channel count is
 * 1 for format 3 and 2 otherwise; a stereo header asks 02086c38 for the
 * coefficient table and uses its 30-row result, all other formats use 32.
 * The row count comes from data_021477a4 for format 1 and the sample rate from
 * data_0214761c, but only the channel count at +0x04 and the sample rate at
 * +0x08 are conditional on header +0x00; +0x10 and +0x14 are always
 * recomputed. */
void func_02087564(Cri02087268Frame *frame, Cri02087268Header *header)
{
    s32 value;
    s32 rows;

    if (header->unk_000 == 0) {
        if (frame->unk_01c == 3) {
            header->unk_004 = 1;
        } else {
            header->unk_004 = 2;
        }
    }
    if (frame->unk_004 == 2) {
        rows = func_02087550(frame, header->unk_004,
                             (u32 *)&header->unk_018);
    } else {
        rows = 32;
    }
    header->unk_010 = rows;
    if (frame->unk_01c == 1) {
        value = data_021477a4[frame->unk_004][frame->unk_020];
    } else {
        value = header->unk_010;
    }
    header->unk_014 = value;
    if (header->unk_000 != 0) return;
    header->unk_008 = data_0214761c[frame->unk_000][frame->unk_010];
}
