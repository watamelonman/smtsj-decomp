#include "types.h"
#include "game/unit_0202f2a8.h"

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

/* Resource block selected by work +0x408; only the two dimension halves at
 * +0x28/+0x2a are read by the mode-1 submission. */
typedef struct Unk0372acResource {
    u8 pad_0000[0x28];
    u16 unk_0028;
    u16 unk_002a;
} Unk0372acResource;

/* Draw packet filled directly by the mode-1 path. The layout mirrors the
 * words the original stores before handing the packet to func_02058f84. */
typedef struct Unk0372acPacket {
    u32 unk_0000;
    s32 unk_0004;
    s32 unk_0008;
    u32 unk_000c;
    u32 unk_0010;
    u32 unk_0014;
    u32 unk_0018;
    s32 unk_001c;
    s32 unk_0020;
    u8 pad_0024[0x10];
    u16 unk_0034;
    u16 unk_0036;
} Unk0372acPacket;

/* Offset view of the borrowed state body passed by func_02034128. The body
 * belongs to Unk02f2a8State; these are the subobjects this TU reads at fixed
 * offsets beyond the Unk02f2a8Body layout. See include/game/unit_0202f2a8.h
 * (func_02037d50) and the caller in src/game/unit_0202f2a8.c. This view must
 * never be allocated on its own: all pointers are borrowed from the state. */
typedef struct Unk0372acBodyView {
    u8 pad_0000[0x68];
    Unk0372acColor unk_0068[4];
    Unk0372acConfig unk_0078;
    u8 pad_00a0[0x3e0 - 0xa0];
    void *unk_03e0;
    u8 pad_03e4[0x3f4 - 0x3e4]; /* work consumed by func_02058f84 */
    u8 unk_03f4[0x408 - 0x3f4];
    Unk0372acResource *unk_0408;
    u8 pad_040c[0x24a4 - 0x40c];
    u8 unk_24a4[1]; /* Borrowed subobject; extent is not established. */
} Unk0372acBodyView;

/* Three 20.12 components. */
typedef struct Unk0372acVector {
    s32 x, y, z;
} Unk0372acVector;

/* Local view of the position/camera block passed as `position`: two vectors,
 * a 16-bit angle and a signed radius at +0x1c. */
typedef struct Unk0372acPosition {
    Unk0372acVector unk_0000;
    Unk0372acVector unk_000c;
    u16 unk_0018;
    u16 pad_001a;
    s32 unk_001c;
} Unk0372acPosition;

void func_02058a90(void *work, int index);
void func_020577c0(u8 index, u8 r, u8 g, u8 b, u8 a);
void func_02057764(u32 color, u8 alpha, u32 value, int mode);
void func_02057830(int enabled);
void *func_020222d8(void);
void func_020251c8(void *context);
void func_020580ec(int enabled);
void func_02057fd8(void);
void func_02057524(u32 value);
void func_02057e18(u32 value);
void func_0205789c(void);
void func_02057dcc(u32 a, u32 b, u32 c, u32 d);
void func_02057ddc(u32 value);
void func_02057b50(s32 x, s32 y, s32 width, s32 height, s32 mode);
void func_020572d8(void);
void func_020574d4(void);
void func_02058f84(int id, void *packet, void *work);
void func_02057df8(void);

/* Defined by the retained delink implementation; kept here so func_02037d50
 * has the exact five-argument contract recorded in this TU. */
void func_020375c4(void *cells, void *work, Unk02f2a8Body *body,
                   void *position, int flag);

/* Submit eight four-byte entries, then the packed color and configuration word.
 * The byte layout and channel shifts are evidenced by 02037514's loads. */
void func_02037514(Unk0372acConfig *config)
{
    u8 i;
    for (i = 0; i < 8; i++) {
        func_020577c0(i, config->unk_08[i].r, config->unk_08[i].g,
                     config->unk_08[i].b, config->unk_08[i].a);
    }
    func_02057764((((u32)config->unk_04.r << 27) & 0xff000000) +
                 (((u32)config->unk_04.g << 19) & 0xff0000) +
                 (((u32)config->unk_04.b << 11) & 0xff00) + 255,
                 config->unk_04.a, config->unk_00, 0);
    func_02057830(1);
}

/* Visit all 128 indices of the borrowed subobject at +0x24a4; the callee
 * determines the operation, whose wider purpose is not established. */
void Unk0372ac_Unk_03759c(Unk0372acBodyView *work)
{
    int i = 0;
    do {
        func_02058a90(work->unk_24a4, i);
        i++;
    } while (i < 128);
}

/* Draw the mode-1 four-band color setup or the mode-0 fallback, then submit
 * the resource-sized quad. Evidence: the 020372ac conditional mode test and
 * the color loop whose channel shifts match 02037514. `work` is the borrowed
 * state body; `position` supplies 20.12 camera extents; `mode` selects the
 * path. */
void func_020372ac(Unk0372acBodyView *work, Unk0372acPosition *position, int mode)
{
    s32 scale;

    func_020251c8(func_020222d8());
    func_02057524(0);
    func_02057e18(31);
    if (mode == 1) {
        /* Zero-initialization is a matching requirement: removing it changes
         * the generated stack stores and drops func_020372ac to 89.99%. */
        u32 colors[4] = {0};
        int i;

        for (i = 0; i < 4; i++) {
            colors[i] = (((u32)work->unk_0068[i].r << 27) & 0xff000000) +
                        (((u32)work->unk_0068[i].g << 19) & 0xff0000) +
                        (((u32)work->unk_0068[i].b << 11) & 0xff00) + 255;
        }
        func_0205789c();
        func_02057dcc(colors[0], colors[1], colors[1], colors[0]);
        func_02057b50(0, 0, 0x100, 0x40, 0);
        func_02057dcc(colors[1], colors[2], colors[2], colors[1]);
        func_02057b50(0, 0x40, 0x100, 0x40, 0);
        func_02057dcc(colors[2], colors[3], colors[3], colors[2]);
        func_02057b50(0, 0x80, 0x100, 0x40, 0);
        func_02057df8();
    } else {
        func_0205789c();
        func_020580ec(0);
        func_02057ddc(0);
        func_02057b50(0, 0, 0x100, 0x80, 0);
        func_020580ec(1);
        func_02057ddc(0);
        func_02057b50(0, 0x80, 0x100, 0x40, 0);
        func_02057df8();
    }

    scale = ((position->unk_000c.y - position->unk_0000.y) >> 12) * 15;
    if (mode == 1) {
        Unk0372acPacket packet;
        Unk0372acResource *resource = work->unk_0408;
        u32 width = resource->unk_0028;
        u32 height = resource->unk_002a;
        u32 count = 256 / width + 1;
        u32 offset = (((position->unk_0018 % 0x4000) * 256) / 0x4000 +
                      width / 2) % width;

        packet.unk_0000 = 0x00018001;
        packet.unk_0004 = -(s32)offset;
        packet.unk_0008 = (scale + 0x6c) - (s32)height;
        packet.unk_000c = 0x3f800000;
        packet.unk_0010 = 0x3f800000;
        packet.unk_0014 = 0;
        packet.unk_0018 = 1;
        packet.unk_001c = width * count;
        packet.unk_0020 = height;
        packet.unk_0034 = (u16)count;
        packet.unk_0036 = 1;
        func_020574d4();
        *(volatile u32 *)0x04000444 = 0;
        func_02058f84(0, &packet, work->unk_03f4);
        *(volatile u32 *)0x04000448 = 1;
    }
    func_020572d8();
}

/* Run the configuration/setup/submission sequence only with all required
 * inputs and the +0x3e0 resource present (02037d50's conditional loads).
 * Prototype and parameter meanings follow include/game/unit_0202f2a8.h:618;
 * the caller at src/game/unit_0202f2a8.c:1775 passes (cells, work, &state->body,
 * position, flag). `body` is borrowed from the state and is viewed here as the
 * larger offset layout this TU reads; it is never standalone storage. */
void func_02037d50(void *cells, void *work, Unk02f2a8Body *body,
                   void *position, int flag)
{
    Unk0372acBodyView *view = (Unk0372acBodyView *)body;

    if (position && body && work && view->unk_03e0) {
        func_020251c8(func_020222d8());
        func_02037514(&view->unk_0078);
        func_020580ec(1);
        func_020372ac(view, position, flag);
        Unk0372ac_Unk_03759c(view);
        func_02057fd8();
        func_020375c4(cells, work, body, position, flag);
        func_020580ec(1);
    }
}
