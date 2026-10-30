#include "types.h"

/* Caller-owned IMA ADPCM predictor and bounded step-table index. */
typedef struct ADPCMState {
    s32 sample;
    s32 index;
} ADPCMState;

/* Packed stream header: the index precedes the signed initial predictor. */
typedef struct ADPCMHeader {
    u8 index;
    u8 reserved;
    s16 sample;
} ADPCMHeader;

extern const s16 data_0213bd08[];
extern const s8 data_0213bcf8[];

/* The byte/halfword loads at 020909c8 initialize the decoder's two words.
 * The caller retains both the stream header and the decoder storage. */
void func_020909c8(ADPCMState *state, const ADPCMHeader *header)
{
    state->index = header->index;
    state->sample = header->sample;
}

/* IMA step/index tables and nibble masks in 020909dc establish this decode.
 * Keep the predictor in signed 16-bit range; index is clamped to 0..88. */
static inline s32 DecodeNibble(ADPCMState *state, s32 nibble)
{
    s32 index = state->index;
    s32 step;
    s32 delta;
    step = data_0213bd08[index];
    state->index += data_0213bcf8[nibble & 7];
    if (state->index < 0) state->index = 0;
    if (state->index > 88) state->index = 88;
    delta = step >> 3;
    if (nibble & 4) delta += step;
    if (nibble & 2) delta += step >> 1;
    if (nibble & 1) delta += step >> 2;
    if (nibble & 8) state->sample -= delta;
    else state->sample += delta;
    if (state->sample < -32768) state->sample = -32768;
    if (state->sample > 32767) state->sample = 32767;
    return state->sample;
}

/* Decode low nibble first, packing two signed PCM16 samples per output word.
 * Tables at 0213bd08/0213bcf8 and the masks in 020909dc establish IMA ADPCM;
 * caller supplies count input bytes and count writable, word-aligned words. */
void func_020909dc(ADPCMState *state, const u8 *input, s32 count, u32 *output)
{
    s32 i;
    for (i = 0; i < count; i++) {
        s32 nibble = input[i];
        s32 low = DecodeNibble(state, nibble);
        nibble >>= 4;
        *output++ = (u16)low | (DecodeNibble(state, nibble) << 16);
    }
}

/* Borrowed 28-byte resource entry: only its trailing identifier is observed. */
typedef struct Entry090b34 {
    u8 pad_00[26];
    u16 id;
} Entry090b34;

/* Borrowed display wrapper; provider owns both wrapper and inner object. */
typedef struct Display090b34 {
    void *inner;
    u8 pad_04[32];
    s32 unk_24;
    u8 pad_28[8];
    s32 unk_30;
} Display090b34;

/* Partial caller-owned state; extents follow accesses in 02090b34. */
typedef struct Work090b34 {
    u8 pad_000[0x94];
    Entry090b34 *entries;
    u8 pad_098[0x1a];
    u8 count_b2;
    u8 pad_0b3[9];
    u16 count_bc;
    u8 pad_0be[0x92];
    void *text;
    u16 unk_154;
    u16 unk_156;
    s16 unk_158;
    u8 pad_15a[2];
    u16 *items[24];
    u8 pad_1bc[0x138];
    u16 unk_2f4;
    u16 unk_2f6;
    u16 ids[30];
    u8 pad_334[0x1e];
    u8 unk_352;
    u8 unk_353;
    u8 selected[30];
    u8 pad_372[0x1e];
    s32 unk_390;
    s32 list[4];
    u8 pad_3a4[0x30];
    Display090b34 *display;
    u8 pad_3d8[8];
    u8 unk_3e0;
    u8 pad_3e1;
    u16 unk_3e2;
    u8 pad_3e4[0x10];
    s32 unk_3f4;
    u8 pad_3f8[0x14];
    Display090b34 *slots[12];
} Work090b34;

/* Provider-owned work prefix, with twelve signed availability bytes. */
typedef struct Global090b34 {
    u8 pad_000[0x348];
    s8 available[12];
} Global090b34;

extern void Unk0bcef4_Unk_0bcef4(s32 *list, s32 count, s32 value, s32 flag);
extern void Unk065e88_Unk_0672fc(Work090b34 *work, s32 a, s32 b);
extern Global090b34 *Unk02e000_GetWorkArea(void);
extern s32 func_020445f4(s32 group, s32 index);
extern void func_02008848(void *dst, s32 value, u32 size);
extern void Unk090e60_Unk_0937a0(Work090b34 *work, s32 index);
extern void func_0205c6f8(void *object);
extern void Unk065e88_SetFlag3a(Display090b34 *display, s32 flag);
extern s32 Unk02f078_GetEntry5e12Bit0(s32 index);
extern void func_0205cac0(void *object);
extern s32 Unk06a224_Unk_06a224(void);
extern s32 Unk0e651c_Unk_0e666c(s32 id);
extern void Unk06a224_Unk_06a244(s32 value);
extern void func_02063920(void);
extern s32 func_0204fed8(s32 resource, s32 id);
extern s32 func_02063a30(s32 value);
extern void func_02061f10(void *text, s32 a, s32 b, s32 c, s32 value);
extern void func_020935b8(Work090b34 *work, s32 id, s32 flag);
extern void func_0205c408(void *object, s32 value);
extern void Unk06a224_Unk_06adc0(s32 value);
extern void Unk0bd5f0_SetCtxUnk1b8(void);

/* Reset and populate the borrowed selection/display state. Evidence: the
 * 30 identifier comparisons at 02090c14 and the twelve display calls at
 * 02090c74. Provider calls determine resource lifetimes; this routine retains
 * no storage. The inner scan uses its own index because the original keeps it
 * distinct from the outer identifier cursor. The window loop keeps the
 * absolute slot index (j) and its window-relative form (k) in separate locals,
 * matching the original register allocation. See DEC-039. */
void func_02090b34(Work090b34 *work)
{
    Global090b34 *global;
    s32 other, resource, value;
    s32 i, j;
    u8 count;
    s32 start;
    work->unk_3e2 = 0;
    work->unk_3f4 = 0;
    work->unk_2f6 = 0;
    work->unk_2f4 = 0;
    work->unk_3e0 = 0;
    work->unk_353 = 0;
    work->unk_390 = 0;
    work->unk_154 = 0;
    work->unk_156 = 0;
    Unk0bcef4_Unk_0bcef4(work->list, 12, work->unk_352, 1);
    Unk065e88_Unk_0672fc(work, 17, 6);
    work->count_b2 = 0;
    global = Unk02e000_GetWorkArea();
    for (i = 0; i < 12; i++) {
        if (global->available[i] >= 0) work->count_b2++;
    }
    func_020445f4(18, 1);
    count = 0;
    func_02008848(work->selected, 0, 30);
    for (j = 0; j < 30; j++) {
        s32 si;
        for (si = 0; si < work->count_bc; si++) {
            if (work->ids[j] == work->entries[si].id) {
                work->selected[count] = si;
                count++;
            }
        }
    }
    Unk090e60_Unk_0937a0(work, work->selected[0]);
    start = work->list[2];
    for (i = 0; i < 12; i++) {
        func_0205c6f8(work->slots[i]->inner);
        Unk065e88_SetFlag3a(work->slots[i], 0);
    }
    {
        s32 k;
        for (i = start, k = start, j = start; i < start + 12; j = k = ++i) {
            if (j < work->list[1] && Unk02f078_GetEntry5e12Bit0(work->selected[j])) {
                k -= start;
                Unk065e88_SetFlag3a(work->slots[k], 1);
                func_0205cac0(work->slots[k]->inner);
            }
        }
    }
    if (Unk06a224_Unk_06a224()) {
        if (work->unk_158 <= 0 || !Unk0e651c_Unk_0e666c(0x702)) {
            Unk06a224_Unk_06a244(0);
        } else {
            func_02063920();
            resource = func_020445f4(12, 17);
            other = func_020445f4(24, 0);
            for (i = 0; i < 24; i++) {
                if (work->items[i] == 0) {
                    if (i == 0) value = func_02063a30(func_0204fed8(resource, 5));
                } else if (*work->items[i] != 0) {
                    value = func_02063a30(func_0204fed8(other, *work->items[i]));
                }
            }
            func_02061f10(work->text, -1, 0, 0, value);
        }
    }
    func_020935b8(work, work->entries[work->selected[0]].id, 0);
    func_0205c408(work->display->inner, 7);
    func_0205c6f8(work->display->inner);
    Unk065e88_SetFlag3a(work->display, 0);
    work->display->unk_30 = 4;
    work->display->unk_24 = 0;
    Unk06a224_Unk_06adc0(14);
    Unk0bd5f0_SetCtxUnk1b8();
}
