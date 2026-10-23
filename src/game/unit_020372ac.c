#include "types.h"

/* Four borrowed configuration bytes; packing in func_02037514 establishes
 * their channel order, but not an external color format. */
typedef struct Unk0372acColor {
    u8 r, g, b, a;
} Unk0372acColor;

/* The submission routine reads exactly 40 bytes starting at work +0x78. */
typedef struct Unk0372acConfig {
    u32 unk_00;
    Unk0372acColor unk_04;
    Unk0372acColor unk_08[8];
} Unk0372acConfig;

/* Partial borrowed work-area view. Padding preserves original offsets;
 * callers must supply storage for the subobject beyond +0x24a4. */
typedef struct Unk0372acWork {
    u8 pad_0000[0x78];
    Unk0372acConfig unk_0078;
    u8 pad_00a0[0x3e0 - 0xa0];
    void *unk_03e0;
    u8 pad_03e4[0x24a4 - 0x3e4];
    u8 unk_24a4[1]; /* Borrowed subobject; extent is not established. */
} Unk0372acWork;

void func_02058a90(void *work, int index);
void func_020577c0(u8 index, u8 r, u8 g, u8 b, u8 a);
void func_02057764(u32 color, u8 alpha, u32 value, int mode);
void func_02057830(int enabled);
void *func_020222d8(void);
void func_020251c8(void *context);
void func_020580ec(int enabled);
void func_02057fd8(void);
void func_020372ac(Unk0372acWork *work, void *view, int mode);
void func_020375c4(void *cells, void *list, Unk0372acWork *work, void *view, int mode);

/* Submit eight four-byte entries, then the packed color and configuration word.
 * The byte layout and channel shifts are evidenced by 02037514's loads. */
void func_02037514(Unk0372acConfig *config)
{
    u8 i;
    for (i = 0; i < 8; i++) {
        func_020577c0(i, config->unk_08[i].r, config->unk_08[i].g,
                     config->unk_08[i].b, config->unk_08[i].a);
    }
    func_02057764(((config->unk_04.r << 27) & 0xff000000) +
                 ((config->unk_04.g << 19) & 0xff0000) +
                 ((config->unk_04.b << 11) & 0xff00) + 255,
                 config->unk_04.a, config->unk_00, 0);
    func_02057830(1);
}

/* Visit all 128 indices of the borrowed subobject at +0x24a4; the callee
 * determines the operation, whose wider purpose is not established. */
void Unk0372ac_Unk_03759c(Unk0372acWork *work)
{
    int i = 0;
    do {
        func_02058a90(work->unk_24a4, i);
        i++;
    } while (i < 128);
}

/* Run the configuration/setup/submission sequence only with all required
 * inputs and the +0x3e0 resource present (02037d50's conditional loads). */
void func_02037d50(void *cells, void *list, Unk0372acWork *work, void *view, int mode)
{
    if (view && work && list && work->unk_03e0) {
        func_020251c8(func_020222d8());
        func_02037514(&work->unk_0078);
        func_020580ec(1);
        func_020372ac(work, view, mode);
        Unk0372ac_Unk_03759c(work);
        func_02057fd8();
        func_020375c4(cells, list, work, view, mode);
        func_020580ec(1);
    }
}
