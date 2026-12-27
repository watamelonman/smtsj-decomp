/* CRI polyphase synthesis window at 0x020881d0.
 *
 * func_020898d4 drives one synthesis step for one channel: it moves the
 * channel's ring position back by 64 samples, lets func_020881d0 write 64 new
 * samples there, and then calls one of 16 window functions through
 * data_021488ec, selected by position >> 6. Each window function produces 32
 * output samples. Output n sums 16 products of a coefficient (read in order,
 * 16 per output) with the history samples at p + 128 * k and p + 128 * k + 96
 * (k = 0..7), where p is the ring position plus n. The sum is a Q11
 * fixed-point value; it is shifted right by 11 and clamped to the s16 range.
 * The variants differ only in which taps wrap back by 1024 samples, so each
 * one can read the ring without a modulo. This matches the MPEG audio
 * synthesis window shape, which fits the AHX/NITRO decoder named in the
 * middleware strings (config/target.toml), but no public source was found,
 * so the configured func_ symbols are kept. Offsets come from the delinked
 * instructions (020881d0..0208995c). */
#include "types.h"

/* Per-decoder synthesis state reached through r0 of func_020898d4.
 * Two ring positions and two 0x800-byte histories, so two channels. */
typedef struct Cri020881d0Synth {
    u32 unk_00;            /* +0x00: not read in this unit */
    s32 pos[2];            /* +0x04: ring position per channel, multiple of 64 in 0..0x3c0 */
    void *unk_0c;          /* +0x0c: second argument of func_020881d0; must be 32-byte aligned */
    s16 *window;           /* +0x10: coefficient table passed to the window functions */
    s16 history[2][1024];  /* +0x14: per-channel sample ring (0x800 bytes each, `lsl #11`) */
} Cri020881d0Synth;

typedef void (*Cri020881d0WindowFunc)(s16 *src, s16 *coef, s16 *dst);

/* 16 window functions, one per ring phase (index = pos >> 6). */
extern Cri020881d0WindowFunc data_021488ec[16];

/* 32x64 matrixing kernel: builds one 64-sample vector in `dst` from the 32
 * subband samples in `source` and the 64x32 cosine table in `work` (both
 * 32-byte aligned). Still linked from the delink: the original uses packed
 * ARMv5TE smlatt products that mwccarm 2.0/sp1p5 C cannot emit; see the unit
 * doc's hard-list entry for the probes. */
void func_020881d0(void *source, void *work, s16 *dst);

/** Window phase 0: the ring position is 0, so all 16 taps lie inside the
 * 1024-sample history. See the unit comment for the shared loop. */
void func_02088554(s16 *src, s16 *coef, s16 *dst)
{
    s32 i;
    s32 acc;
    s16 *p;

    for (i = 32; i > 0; i--) {
        p = src++;
        acc = 0;
        acc += *coef++ * p[0]; acc += *coef++ * p[96];
        acc += *coef++ * p[128]; acc += *coef++ * p[224];
        acc += *coef++ * p[256]; acc += *coef++ * p[352];
        acc += *coef++ * p[384]; acc += *coef++ * p[480];
        acc += *coef++ * p[512]; acc += *coef++ * p[608];
        acc += *coef++ * p[640]; acc += *coef++ * p[736];
        acc += *coef++ * p[768]; acc += *coef++ * p[864];
        acc += *coef++ * p[896]; acc += *coef++ * p[992];
        if (acc > 0x3fff800) *dst++ = 0x7fff;
        else if (acc < -0x4000000) *dst++ = -0x8000;
        else *dst++ = acc >> 11;
    }
}

/** Window phase 1: the ring position is 64, so the last tap wraps
 * back by 1024 samples. See the unit comment. */
void func_0208868c(s16 *src, s16 *coef, s16 *dst)
{
    s32 i;
    s32 acc;
    s16 *p;

    for (i = 32; i > 0; i--) {
        p = src++;
        acc = 0;
        acc += *coef++ * p[0]; acc += *coef++ * p[96];
        acc += *coef++ * p[128]; acc += *coef++ * p[224];
        acc += *coef++ * p[256]; acc += *coef++ * p[352];
        acc += *coef++ * p[384]; acc += *coef++ * p[480];
        acc += *coef++ * p[512]; acc += *coef++ * p[608];
        acc += *coef++ * p[640]; acc += *coef++ * p[736];
        acc += *coef++ * p[768]; acc += *coef++ * p[864];
        acc += *coef++ * p[896]; acc += *coef++ * p[-32];
        if (acc > 0x3fff800) *dst++ = 0x7fff;
        else if (acc < -0x4000000) *dst++ = -0x8000;
        else *dst++ = acc >> 11;
    }
}

/** Window phase 2: the ring position is 128, so the last 2 taps wrap
 * back by 1024 samples. See the unit comment. */
void func_020887c4(s16 *src, s16 *coef, s16 *dst)
{
    s32 i;
    s32 acc;
    s16 *p;

    for (i = 32; i > 0; i--) {
        p = src++;
        acc = 0;
        acc += *coef++ * p[0]; acc += *coef++ * p[96];
        acc += *coef++ * p[128]; acc += *coef++ * p[224];
        acc += *coef++ * p[256]; acc += *coef++ * p[352];
        acc += *coef++ * p[384]; acc += *coef++ * p[480];
        acc += *coef++ * p[512]; acc += *coef++ * p[608];
        acc += *coef++ * p[640]; acc += *coef++ * p[736];
        acc += *coef++ * p[768]; acc += *coef++ * p[864];
        acc += *coef++ * p[-128]; acc += *coef++ * p[-32];
        if (acc > 0x3fff800) *dst++ = 0x7fff;
        else if (acc < -0x4000000) *dst++ = -0x8000;
        else *dst++ = acc >> 11;
    }
}

/** Window phase 3: the ring position is 192, so the last 3 taps wrap
 * back by 1024 samples. See the unit comment. */
void func_020888fc(s16 *src, s16 *coef, s16 *dst)
{
    s32 i;
    s32 acc;
    s16 *p;

    for (i = 32; i > 0; i--) {
        p = src++;
        acc = 0;
        acc += *coef++ * p[0]; acc += *coef++ * p[96];
        acc += *coef++ * p[128]; acc += *coef++ * p[224];
        acc += *coef++ * p[256]; acc += *coef++ * p[352];
        acc += *coef++ * p[384]; acc += *coef++ * p[480];
        acc += *coef++ * p[512]; acc += *coef++ * p[608];
        acc += *coef++ * p[640]; acc += *coef++ * p[736];
        acc += *coef++ * p[768]; acc += *coef++ * p[-160];
        acc += *coef++ * p[-128]; acc += *coef++ * p[-32];
        if (acc > 0x3fff800) *dst++ = 0x7fff;
        else if (acc < -0x4000000) *dst++ = -0x8000;
        else *dst++ = acc >> 11;
    }
}

/** Window phase 4: the ring position is 256, so the last 4 taps wrap
 * back by 1024 samples. See the unit comment. */
void func_02088a34(s16 *src, s16 *coef, s16 *dst)
{
    s32 i;
    s32 acc;
    s16 *p;

    for (i = 32; i > 0; i--) {
        p = src++;
        acc = 0;
        acc += *coef++ * p[0]; acc += *coef++ * p[96];
        acc += *coef++ * p[128]; acc += *coef++ * p[224];
        acc += *coef++ * p[256]; acc += *coef++ * p[352];
        acc += *coef++ * p[384]; acc += *coef++ * p[480];
        acc += *coef++ * p[512]; acc += *coef++ * p[608];
        acc += *coef++ * p[640]; acc += *coef++ * p[736];
        acc += *coef++ * p[-256]; acc += *coef++ * p[-160];
        acc += *coef++ * p[-128]; acc += *coef++ * p[-32];
        if (acc > 0x3fff800) *dst++ = 0x7fff;
        else if (acc < -0x4000000) *dst++ = -0x8000;
        else *dst++ = acc >> 11;
    }
}

/** Window phase 5: the ring position is 320, so the last 5 taps wrap
 * back by 1024 samples. See the unit comment. */
void func_02088b6c(s16 *src, s16 *coef, s16 *dst)
{
    s32 i;
    s32 acc;
    s16 *p;

    for (i = 32; i > 0; i--) {
        p = src++;
        acc = 0;
        acc += *coef++ * p[0]; acc += *coef++ * p[96];
        acc += *coef++ * p[128]; acc += *coef++ * p[224];
        acc += *coef++ * p[256]; acc += *coef++ * p[352];
        acc += *coef++ * p[384]; acc += *coef++ * p[480];
        acc += *coef++ * p[512]; acc += *coef++ * p[608];
        acc += *coef++ * p[640]; acc += *coef++ * p[-288];
        acc += *coef++ * p[-256]; acc += *coef++ * p[-160];
        acc += *coef++ * p[-128]; acc += *coef++ * p[-32];
        if (acc > 0x3fff800) *dst++ = 0x7fff;
        else if (acc < -0x4000000) *dst++ = -0x8000;
        else *dst++ = acc >> 11;
    }
}

/** Window phase 6: the ring position is 384, so the last 6 taps wrap
 * back by 1024 samples. See the unit comment. */
void func_02088ca4(s16 *src, s16 *coef, s16 *dst)
{
    s32 i;
    s32 acc;
    s16 *p;

    for (i = 32; i > 0; i--) {
        p = src++;
        acc = 0;
        acc += *coef++ * p[0]; acc += *coef++ * p[96];
        acc += *coef++ * p[128]; acc += *coef++ * p[224];
        acc += *coef++ * p[256]; acc += *coef++ * p[352];
        acc += *coef++ * p[384]; acc += *coef++ * p[480];
        acc += *coef++ * p[512]; acc += *coef++ * p[608];
        acc += *coef++ * p[-384]; acc += *coef++ * p[-288];
        acc += *coef++ * p[-256]; acc += *coef++ * p[-160];
        acc += *coef++ * p[-128]; acc += *coef++ * p[-32];
        if (acc > 0x3fff800) *dst++ = 0x7fff;
        else if (acc < -0x4000000) *dst++ = -0x8000;
        else *dst++ = acc >> 11;
    }
}

/** Window phase 7: the ring position is 448, so the last 7 taps wrap
 * back by 1024 samples. See the unit comment. */
void func_02088ddc(s16 *src, s16 *coef, s16 *dst)
{
    s32 i;
    s32 acc;
    s16 *p;

    for (i = 32; i > 0; i--) {
        p = src++;
        acc = 0;
        acc += *coef++ * p[0]; acc += *coef++ * p[96];
        acc += *coef++ * p[128]; acc += *coef++ * p[224];
        acc += *coef++ * p[256]; acc += *coef++ * p[352];
        acc += *coef++ * p[384]; acc += *coef++ * p[480];
        acc += *coef++ * p[512]; acc += *coef++ * p[-416];
        acc += *coef++ * p[-384]; acc += *coef++ * p[-288];
        acc += *coef++ * p[-256]; acc += *coef++ * p[-160];
        acc += *coef++ * p[-128]; acc += *coef++ * p[-32];
        if (acc > 0x3fff800) *dst++ = 0x7fff;
        else if (acc < -0x4000000) *dst++ = -0x8000;
        else *dst++ = acc >> 11;
    }
}

/** Window phase 8: the ring position is 512, so the last 8 taps wrap
 * back by 1024 samples. See the unit comment. */
void func_02088f14(s16 *src, s16 *coef, s16 *dst)
{
    s32 i;
    s32 acc;
    s16 *p;

    for (i = 32; i > 0; i--) {
        p = src++;
        acc = 0;
        acc += *coef++ * p[0]; acc += *coef++ * p[96];
        acc += *coef++ * p[128]; acc += *coef++ * p[224];
        acc += *coef++ * p[256]; acc += *coef++ * p[352];
        acc += *coef++ * p[384]; acc += *coef++ * p[480];
        acc += *coef++ * p[-512]; acc += *coef++ * p[-416];
        acc += *coef++ * p[-384]; acc += *coef++ * p[-288];
        acc += *coef++ * p[-256]; acc += *coef++ * p[-160];
        acc += *coef++ * p[-128]; acc += *coef++ * p[-32];
        if (acc > 0x3fff800) *dst++ = 0x7fff;
        else if (acc < -0x4000000) *dst++ = -0x8000;
        else *dst++ = acc >> 11;
    }
}

/** Window phase 9: the ring position is 576, so the last 9 taps wrap
 * back by 1024 samples. See the unit comment. */
void func_0208904c(s16 *src, s16 *coef, s16 *dst)
{
    s32 i;
    s32 acc;
    s16 *p;

    for (i = 32; i > 0; i--) {
        p = src++;
        acc = 0;
        acc += *coef++ * p[0]; acc += *coef++ * p[96];
        acc += *coef++ * p[128]; acc += *coef++ * p[224];
        acc += *coef++ * p[256]; acc += *coef++ * p[352];
        acc += *coef++ * p[384]; acc += *coef++ * p[-544];
        acc += *coef++ * p[-512]; acc += *coef++ * p[-416];
        acc += *coef++ * p[-384]; acc += *coef++ * p[-288];
        acc += *coef++ * p[-256]; acc += *coef++ * p[-160];
        acc += *coef++ * p[-128]; acc += *coef++ * p[-32];
        if (acc > 0x3fff800) *dst++ = 0x7fff;
        else if (acc < -0x4000000) *dst++ = -0x8000;
        else *dst++ = acc >> 11;
    }
}

/** Window phase 10: the ring position is 640, so the last 10 taps wrap
 * back by 1024 samples. See the unit comment. */
void func_02089184(s16 *src, s16 *coef, s16 *dst)
{
    s32 i;
    s32 acc;
    s16 *p;

    for (i = 32; i > 0; i--) {
        p = src++;
        acc = 0;
        acc += *coef++ * p[0]; acc += *coef++ * p[96];
        acc += *coef++ * p[128]; acc += *coef++ * p[224];
        acc += *coef++ * p[256]; acc += *coef++ * p[352];
        acc += *coef++ * p[-640]; acc += *coef++ * p[-544];
        acc += *coef++ * p[-512]; acc += *coef++ * p[-416];
        acc += *coef++ * p[-384]; acc += *coef++ * p[-288];
        acc += *coef++ * p[-256]; acc += *coef++ * p[-160];
        acc += *coef++ * p[-128]; acc += *coef++ * p[-32];
        if (acc > 0x3fff800) *dst++ = 0x7fff;
        else if (acc < -0x4000000) *dst++ = -0x8000;
        else *dst++ = acc >> 11;
    }
}

/** Window phase 11: the ring position is 704, so the last 11 taps wrap
 * back by 1024 samples. See the unit comment. */
void func_020892bc(s16 *src, s16 *coef, s16 *dst)
{
    s32 i;
    s32 acc;
    s16 *p;

    for (i = 32; i > 0; i--) {
        p = src++;
        acc = 0;
        acc += *coef++ * p[0]; acc += *coef++ * p[96];
        acc += *coef++ * p[128]; acc += *coef++ * p[224];
        acc += *coef++ * p[256]; acc += *coef++ * p[-672];
        acc += *coef++ * p[-640]; acc += *coef++ * p[-544];
        acc += *coef++ * p[-512]; acc += *coef++ * p[-416];
        acc += *coef++ * p[-384]; acc += *coef++ * p[-288];
        acc += *coef++ * p[-256]; acc += *coef++ * p[-160];
        acc += *coef++ * p[-128]; acc += *coef++ * p[-32];
        if (acc > 0x3fff800) *dst++ = 0x7fff;
        else if (acc < -0x4000000) *dst++ = -0x8000;
        else *dst++ = acc >> 11;
    }
}

/** Window phase 12: the ring position is 768, so the last 12 taps wrap
 * back by 1024 samples. See the unit comment. */
void func_020893f4(s16 *src, s16 *coef, s16 *dst)
{
    s32 i;
    s32 acc;
    s16 *p;

    for (i = 32; i > 0; i--) {
        p = src++;
        acc = 0;
        acc += *coef++ * p[0]; acc += *coef++ * p[96];
        acc += *coef++ * p[128]; acc += *coef++ * p[224];
        acc += *coef++ * p[-768]; acc += *coef++ * p[-672];
        acc += *coef++ * p[-640]; acc += *coef++ * p[-544];
        acc += *coef++ * p[-512]; acc += *coef++ * p[-416];
        acc += *coef++ * p[-384]; acc += *coef++ * p[-288];
        acc += *coef++ * p[-256]; acc += *coef++ * p[-160];
        acc += *coef++ * p[-128]; acc += *coef++ * p[-32];
        if (acc > 0x3fff800) *dst++ = 0x7fff;
        else if (acc < -0x4000000) *dst++ = -0x8000;
        else *dst++ = acc >> 11;
    }
}

/** Window phase 13: the ring position is 832, so the last 13 taps wrap
 * back by 1024 samples. See the unit comment. */
void func_0208952c(s16 *src, s16 *coef, s16 *dst)
{
    s32 i;
    s32 acc;
    s16 *p;

    for (i = 32; i > 0; i--) {
        p = src++;
        acc = 0;
        acc += *coef++ * p[0]; acc += *coef++ * p[96];
        acc += *coef++ * p[128]; acc += *coef++ * p[-800];
        acc += *coef++ * p[-768]; acc += *coef++ * p[-672];
        acc += *coef++ * p[-640]; acc += *coef++ * p[-544];
        acc += *coef++ * p[-512]; acc += *coef++ * p[-416];
        acc += *coef++ * p[-384]; acc += *coef++ * p[-288];
        acc += *coef++ * p[-256]; acc += *coef++ * p[-160];
        acc += *coef++ * p[-128]; acc += *coef++ * p[-32];
        if (acc > 0x3fff800) *dst++ = 0x7fff;
        else if (acc < -0x4000000) *dst++ = -0x8000;
        else *dst++ = acc >> 11;
    }
}

/** Window phase 14: the ring position is 896, so the last 14 taps wrap
 * back by 1024 samples. See the unit comment. */
void func_02089664(s16 *src, s16 *coef, s16 *dst)
{
    s32 i;
    s32 acc;
    s16 *p;

    for (i = 32; i > 0; i--) {
        p = src++;
        acc = 0;
        acc += *coef++ * p[0]; acc += *coef++ * p[96];
        acc += *coef++ * p[-896]; acc += *coef++ * p[-800];
        acc += *coef++ * p[-768]; acc += *coef++ * p[-672];
        acc += *coef++ * p[-640]; acc += *coef++ * p[-544];
        acc += *coef++ * p[-512]; acc += *coef++ * p[-416];
        acc += *coef++ * p[-384]; acc += *coef++ * p[-288];
        acc += *coef++ * p[-256]; acc += *coef++ * p[-160];
        acc += *coef++ * p[-128]; acc += *coef++ * p[-32];
        if (acc > 0x3fff800) *dst++ = 0x7fff;
        else if (acc < -0x4000000) *dst++ = -0x8000;
        else *dst++ = acc >> 11;
    }
}

/** Window phase 15: the ring position is 960, so the last 15 taps wrap
 * back by 1024 samples. See the unit comment. */
void func_0208979c(s16 *src, s16 *coef, s16 *dst)
{
    s32 i;
    s32 acc;
    s16 *p;

    for (i = 32; i > 0; i--) {
        p = src++;
        acc = 0;
        acc += *coef++ * p[0];
        acc += *coef++ * p[-928];
        acc += *coef++ * p[-896]; acc += *coef++ * p[-800];
        acc += *coef++ * p[-768]; acc += *coef++ * p[-672];
        acc += *coef++ * p[-640]; acc += *coef++ * p[-544];
        acc += *coef++ * p[-512]; acc += *coef++ * p[-416];
        acc += *coef++ * p[-384]; acc += *coef++ * p[-288];
        acc += *coef++ * p[-256]; acc += *coef++ * p[-160];
        acc += *coef++ * p[-128]; acc += *coef++ * p[-32];
        if (acc > 0x3fff800) *dst++ = 0x7fff;
        else if (acc < -0x4000000) *dst++ = -0x8000;
        else *dst++ = acc >> 11;
    }
}

/** Runs one synthesis step for channel `ch`: steps the ring position back by
 * 64 samples, has func_020881d0 fill those 64 history samples from `source`,
 * and writes 32 windowed s16 samples to `dest` through the phase table.
 * `source` and `synth->unk_0c` must be 32-byte aligned; otherwise the function
 * hangs (the original spins on a branch to itself). Called by func_02087350
 * with channel 0 for each of three sub-frames. */
void func_020898d4(Cri020881d0Synth *synth, void *source, s32 ch, s16 *dest)
{
    s16 *history;
    s16 *fill;
    void *work;

    synth->pos[ch] = (synth->pos[ch] - 64) & 0x3ff;
    history = synth->history[ch];
    fill = history + synth->pos[ch];
    work = synth->unk_0c;
    if (((u32)source & 31) != 0 || ((u32)work & 31) != 0) {
        while (1) {
        }
    }
    func_020881d0(source, work, fill);
    data_021488ec[synth->pos[ch] >> 6](history + synth->pos[ch], synth->window, dest);
}
