#include "libs/NitroSDK/sdk_020572f8.h"
#include "libs/NitroSDK/sdk_02003e3c.h"

/** Display state shared with sdk_02058370.c; +0x11 selects a 184-byte record,
 * +0x12 is the byte written by func_02057524 and is reset to 0xff by
 * func_02057534. */
extern u8 data_0215f05c[];

/** Base of the 184-byte records written by func_02057660 and read by
 * func_020576e8; +0xa4, +0xa8, +0xac and +0xb0 are the caller words stored by
 * func_020575f0 and func_02057628. */
extern u8 data_02168524[];

/** Inclusive ID range and usage counters reset by func_02058090. */
typedef struct {
    u8 start;
    u8 end;
    u8 requests;
    u8 peak;
    u32 overflow;
    u32 reserved;
} DisplayRange;

/** Provider-owned display state. A negative active index selects the global pool. */
typedef struct {
    u32 control;
    u32 colors[4];
    u8 flags[64];
    u8 selected;
    u8 alpha;
    u8 padding[2];
    u32 overflow;
    DisplayRange ranges[8];
    u8 saved[64];
    s32 active;
} DisplayPool;

extern DisplayPool data_02168b24;

/** Packed 32-bit entries indexed by func_020577c0. */
extern u32 data_02168b04[];

/** Projection parameter block read by func_02057408: five scalar words followed
 * by nine vector components used as look-at inputs by the neighbouring unit. */
typedef struct {
    s32 scalar[5];
    s32 vectors[9];
} ProjectionParameters;

extern ProjectionParameters data_021683c8;

/** Returns the magnitude of a signed value. */
extern s32 func_02011804(s32 value);
/** Stores the two-word pair supplied by the camera helpers. */
extern void func_02052b7c(u32 first, u32 second);

/** Fixed-size 48-byte copy: source is read, destination is written. */
extern void func_020087f8(void *source, void *destination);
/** Returns the display record selected by the current display state. */
extern u8 *func_020576e8(void);
/** Neighbouring display reset that this module's state reset calls as its last step. */
extern void func_02058090(void);

/** Stores a mode byte in the display state; callers pass 0, 4, 6 and 0xff. */
void func_02057524(u32 value)
{
    data_0215f05c[18] = value;
}

/** Tail-calls func_02057524 with all bits set, so the display mode becomes 0xff. */
void func_02057534(void)
{
    func_02057524(0xffffffff);
}

/** Stores two caller words in the +0xa4 and +0xa8 fields of record index and clears
 * the selection byte at +0x11 of 0x0215f05c when index is the selected record. The
 * index is not bounds checked. */
void func_020575f0(s32 index, u32 first, u32 second)
{
    u8 *record = data_02168524 + index * 184;

    *(u32 *)(record + 0xa4) = first;
    *(u32 *)(record + 0xa8) = second;
    if (*(s8 *)(data_0215f05c + 0x11) == index) {
        *(s8 *)(data_0215f05c + 0x11) = -1;
    }
}

/** Same record-selection clear as func_020575f0, but for the +0xac and +0xb0 fields. */
void func_02057628(s32 index, u32 first, u32 second)
{
    u8 *record = data_02168524 + index * 184;

    *(u32 *)(record + 0xac) = first;
    *(u32 *)(record + 0xb0) = second;
    if (*(s8 *)(data_0215f05c + 0x11) == index) {
        *(s8 *)(data_0215f05c + 0x11) = -1;
    }
}

/** Sets the +0x9c word of one 184-byte display record; index is not bounds checked. */
void func_02057660(s32 index, u32 value)
{
    *(u32 *)(data_02168524 + index * 184 + 156) = value;
}

/** Copies the 48-byte block at +0x54 of the current record to destination. */
void func_02057748(void *destination)
{
    u8 *entry;

    entry = func_020576e8();
    func_020087f8(entry + 84, destination);
}

/** Packs b, g, r and a into one little-endian 32-bit entry and stores it at
 * data_02168b04[index]; the index is not bounds checked. */
void func_020577c0(u32 index, u32 b, u32 g, u32 r, u8 a)
{
    data_02168b04[index] = b | (g << 8) | (r << 16) | ((u32)a << 24);
}

/** Disables fog through func_020041b8 when value is zero; any other value is a no-op. */
void func_02057830(u32 value)
{
    if (value == 0) {
        func_020041b8(0, 0, 3, 0);
    }
}

/** Writes 0x60030000 to 0x040004a8 and a word built from the display state to
 * 0x040004a4: state word 0 with bits 7-6 set, byte +0x54 in the top byte and byte
 * +0x55 in bits 16..23. The locals are assigned in the original order so mwcc keeps
 * the observed register allocation (see DEC-537). */
#pragma push
#pragma opt_propagation off
void func_0205789c(void)
{
    u8 *state = func_02057dc0();
    u32 word;
    u32 high;
    u32 low;

    *(volatile u32 *)0x40004a8 = 0x60030000;
    word = *(u32 *)state;
    high = state[0x55];
    low = state[0x54];
    *(volatile u32 *)0x40004a4 = (word | 0xc0) | (low << 24) | (high << 16);
}
#pragma pop

/** Resets the display state: clears word 0 and byte +0x54, sets byte +0x55 to 31,
 * then resets the rectangle and the neighbouring display state. */
void func_02057d94(void)
{
    data_02168b24.control = 0;
    data_02168b24.selected = 0;
    data_02168b24.alpha = 0x1f;
    func_02057df8();
    func_02058090();
}

/** Returns the display state block at 0x02168b24. */
u8 *func_02057dc0(void)
{
    return (u8 *)&data_02168b24;
}

/** Sets the four-word rectangle +4..+16 of the display state in argument order. */
void func_02057dcc(u32 a, u32 b, u32 c, u32 d)
{
    data_02168b24.colors[0] = a;
    data_02168b24.colors[1] = b;
    data_02168b24.colors[2] = c;
    data_02168b24.colors[3] = d;
}

/** Resets the four-word rectangle +4..+16 of the display state to the same value.
 * The original stores the highest field first; the order is preserved so the stores
 * stay separate. */
void func_02057ddc(u32 value)
{
    data_02168b24.colors[3] = value;
    data_02168b24.colors[2] = value;
    data_02168b24.colors[1] = value;
    data_02168b24.colors[0] = value;
}

/** Resets the four-word rectangle +4..+16 of the display state to all ones, in the
 * same descending store order as func_02057ddc. */
void func_02057df8(void)
{
    data_02168b24.colors[3] = 0xffffffff;
    data_02168b24.colors[2] = 0xffffffff;
    data_02168b24.colors[1] = 0xffffffff;
    data_02168b24.colors[0] = 0xffffffff;
}

/** Saturates a display parameter at 31 and stores it in the state byte at +0x55;
 * callers reset to 31 and scale animation values to 1..30. */
void func_02057e18(u32 value)
{
    if (value > 31) {
        value = 31;
    }
    data_02168b24.alpha = value;
}

/** Clamps value to 63, stores it in the state byte at +0x54 and marks that index in
 * the byte table at 0x02168b38, which is the state block's +0x14 byte array. The
 * table base is assigned after the first store so mwcc emits the observed literal
 * load order; the delinker resolves the literal addend to data_02168b38 (DEC-537). */
#pragma push
#pragma opt_propagation off
void func_02057e30(u32 value)
{
    u8 *table;

    if (value > 63) {
        value = 63;
    }
    data_02168b24.selected = value;
    table = data_02168b24.flags;
    table[value] = 1;
}
#pragma pop

/** Three contiguous coordinates copied as a unit by the camera setter. */
typedef struct {
    s32 xyz[3];
} CameraVector;

extern CameraVector data_021683dc[2];
extern u8 data_0216846c[];
extern u32 data_02168ae4[];
extern s32 func_0200101c(const s32 *source, s32 *inverse);
extern void func_02000f8c(s32 *matrix);
extern void func_02057408(void);
extern void func_02057544(s32 index, void *destination);
extern void func_02057354(void *record);

/** Select position/vector mode and build the view and inverse in the caller's
 * 33-word camera prefix. A failed inversion gets the identity matrix. */
void func_020572f8(s32 *camera)
{
    *(volatile u32 *)0x04000440 = 2;
    func_02004500(camera, camera + 6, camera + 3, 1, camera + 9);
    if (func_0200101c(camera + 9, camera + 21) != 0) {
        func_02000f8c(camera + 21);
    }
}

/** Invalidate the cached camera and copy both caller vectors before recomputing it. */
void func_02057494(const CameraVector *position, const CameraVector *target)
{
    data_0215f05c[16] = 0;
    data_021683dc[0] = *position;
    data_021683dc[1] = *target;
    func_02057408();
}

/** Apply the signed override when present, otherwise load the default camera once. */
void func_020574d4(void)
{
    s32 index = *(s8 *)(data_0215f05c + 18);
    if (index != -1) {
        func_02057544(index, 0);
    } else if (data_0215f05c[16] != 1) {
        func_02057354(data_0216846c);
        data_0215f05c[16] = 1;
    }
}

/** Replace four words at +0x84 in a caller-selected record and invalidate its selection. */
void func_020575ac(s32 index, u32 a, u32 b, u32 c, u32 d)
{
    u8 *record = data_02168524 + index * 184;

    *(u32 *)(record + 0x84) = a;
    *(u32 *)(record + 0x88) = b;
    *(u32 *)(record + 0x8c) = c;
    *(u32 *)(record + 0x90) = d;
    if (*(s8 *)(data_0215f05c + 17) == index) {
        *(s8 *)(data_0215f05c + 17) = -1;
    }
}

/** Pack 32 fog densities from 0 through 124 into eight little-endian words. */
void func_020577e0(void)
{
    s32 i;
    for (i = 0; i < 8; i++) {
        data_02168ae4[i] = (i * 16) | ((i * 16 + 4) << 8) |
                           ((i * 16 + 8) << 16) | ((i * 16 + 12) << 24);
    }
}

/** Convert the upper RGB bytes to RGB555 for the fog color register, preserving alpha. */
void func_02057854(u32 color, u8 alpha)
{
    u32 r = (color >> 24) & 255;
    u32 g = (color >> 16) & 255;
    u32 b = (color >> 8) & 255;
    u16 rgb = (r >> 3) | ((g >> 3) << 5) | ((b >> 3) << 10);
    *(volatile u32 *)0x04000358 = rgb | ((u32)alpha << 16);
}

/** Enable fog with a linear density ramp for mode one or the caller-filled table otherwise.
 * Keep both callees above this wrapper for objdiff branch resolution. See DEC-011. */
void func_02057764(u32 color, u8 alpha, s32 offset, s32 mode)
{
    func_020041b8(1, 0, 3, offset);
    if (mode == 1) {
        func_020577e0();
        func_02004270(data_02168ae4);
    } else {
        func_02004270(data_02168b04);
    }
    func_02057854(color, alpha);
}

/** Draw one rectangle with a uniform value, restoring the all-ones default afterwards. */
void func_02057d54(u32 value, s32 x, s32 y, s32 width, s32 height, s32 mode)
{
    func_02057ddc(value);
    func_02057b50(x, y, width, height, mode);
    func_02057df8();
}

/** Builds an orthographic projection from the caller's 184-byte record, selects
 * the record as the view matrix and forwards its +0x9c/+0xa0 word pair. The
 * rectangle fields at +0xa4..+0xb0 are combined with the +0x84..+0x90 offsets;
 * 0x64000 is the fixed Q12 depth scale. */
void func_02057354(void *record)
{
    u8 *r = record;

    *(volatile u32 *)0x04000440 = 0;
    *(volatile u32 *)0x04000454 = 0;
    func_0200449c((*(s32 *)(r + 0x84) + *(s32 *)(r + 0xa8)) - *(s32 *)(r + 0xb0),
                  *(s32 *)(r + 0xb0) + (*(s32 *)(r + 0x88) + *(s32 *)(r + 0xa8)),
                  (*(s32 *)(r + 0x8c) + *(s32 *)(r + 0xa4)) - *(s32 *)(r + 0xac),
                  *(s32 *)(r + 0xac) + (*(s32 *)(r + 0x90) + *(s32 *)(r + 0xa4)),
                  *(s32 *)(r + 0x94), *(s32 *)(r + 0x98), 0x64000, 1, 0);
    *(volatile u32 *)0x0400044c = 0;
    func_020572f8((s32 *)r);
    func_02052b7c(*(u32 *)(r + 0x9c), *(u32 *)(r + 0xa0));
}

/** Rebuilds the default perspective projection from data_021683c8 unless the
 * display state already owns mode two, then selects the default view matrix and
 * marks mode two. */
void func_02057408(void)
{
    ProjectionParameters *params;

    if (data_0215f05c[16] == 2) {
        return;
    }
    params = &data_021683c8;
    *(volatile u32 *)0x04000440 = 0;
    func_02004440(params->scalar[0], params->scalar[1], params->scalar[2],
                  params->scalar[3], params->scalar[4], 0x1000, 1, 0);
    *(volatile u32 *)0x0400044c = 0;
    func_020572f8((s32 *)data_021683dc);
    data_0215f05c[16] = 2;
}

/** Selects one 184-byte record as the current camera unless it is already mode
 * three on the same index, applies its projection, optionally copies the 48-byte
 * block at +0x24 to destination and records the new selection. */
void func_02057544(s32 index, void *destination)
{
    u8 *record;

    if (data_0215f05c[16] == 3 &&
        *(s8 *)(data_0215f05c + 17) == index) {
        return;
    }
    record = data_02168524 + index * 184;
    func_02057354(record);
    if (destination != 0) {
        func_020087f8(record + 0x24, destination);
    }
    data_0215f05c[16] = 3;
    data_0215f05c[17] = index;
}

/** Converts the caller's x/y offsets to Q12 using the signed scale pair at
 * +0xb4/+0xb6 of the selected record, then stores them in the record through
 * func_020575f0. A negative scale flips the offset and the magnitude is the
 * right-shift count. */
void func_02057678(s32 index, s32 x, s32 y)
{
    u8 *record = data_02168524 + index * 184;
    s32 scaledX;
    s32 scaledY;
    s32 scaleX = *(s16 *)(record + 0xb4);
    s32 scaleY = *(s16 *)(record + 0xb6);

    if (scaleX < 0) {
        x = -x;
    }
    if (scaleY < 0) {
        y = -y;
    }
    scaledX = x << 12;
    scaledY = y << 12;
    if (scaleX != 0) {
        scaledX >>= func_02011804(scaleX);
    }
    if (scaleY != 0) {
        scaledY >>= func_02011804(scaleY);
    }
    func_020575f0(index, scaledX, scaledY);
}

/** Returns the camera record for the current display mode: the default record in
 * mode one, the copied vector block in mode two or the fallback, and the selected
 * 184-byte record in mode three. */
u8 *func_020576e8(void)
{
    switch (data_0215f05c[16]) {
    case 1:
        return data_0216846c;
    case 2:
        return (u8 *)data_021683dc;
    case 3:
        return data_02168524 + *(s8 *)(data_0215f05c + 17) * 184;
    default:
        return (u8 *)data_021683dc;
    }
}

/** Programs display-control mode from the entry count (four selects one, larger
 * counts select three, otherwise zero) and writes each twenty-byte entry's RGB555
 * color and three halfword endpoint values to the display ports. */
void func_020578d8(const u8 *entries, s32 count)
{
    u32 control = 0;
    s32 i;

    if (count == 4) {
        control = 1;
    } else if ((u32)count > 4) {
        control = 3;
    }
    *(volatile u32 *)0x04000500 = control;
    for (i = 0; i < count; i++) {
        u32 color = *(const u32 *)(entries + 16);
        u32 r = (color >> 24) & 255;
        u32 g = (color >> 16) & 255;
        u32 b = (color >> 8) & 255;
        u16 rgb = (r >> 3) | ((g >> 3) << 5) | ((b >> 3) << 10);

        u32 packed;
        u16 last;

        *(volatile u32 *)0x04000480 = rgb;
        packed = *(const u16 *)(entries + 0) |
                 (*(const u16 *)(entries + 2) << 16);
        last = *(const u16 *)(entries + 4);
        *(volatile u32 *)0x0400048c = packed;
        *(volatile u32 *)0x0400048c = last;
        entries += 20;
    }
    *(volatile u32 *)0x04000504 = 0;
}

/** Clears the 64-byte flag table at +0x14, the two words at +0x58/+0xfc and the
 * eight twelve-byte entries at +0x5c, moving each entry's +0x5f byte to +0x60
 * before clearing it. */
void func_02058090(void)
{
    s32 i;
    u8 *p;

    for (i = 0, p = (u8 *)&data_02168b24; i < 64; i++) {
        p[20] = 0;
        p++;
    }
    data_02168b24.active = 0xffffffff;
    data_02168b24.overflow = 0;
    for (i = 0, p = (u8 *)&data_02168b24; i < 8; i++) {
        p[0x5d] = 0;
        p[0x60] = p[0x5f];
        p[0x5f] = 0;
        p += 12;
    }
}

/** Entry table; typed as an array so mwcc folds the +1 field offset into a
 * second literal (data_02168b81) and keeps the two byte stores in order. */
extern DisplayRange data_02168b80[];

/** Records the inclusive range [first, first + count - 1] in entry `index` and
 * sets the matching `count` bytes of the +0x14 flag table to one. Neither the
 * index nor the range is bounded here. */
void func_02057e58(s32 index, s32 first, s32 count)
{
    s32 i;

    data_02168b80[index].start = first;
    data_02168b80[index].end = first + count - 1;
    for (i = 0; i < count; i++) {
        data_02168b24.flags[first + i] = 1;
    }
}

extern u8 data_02168be0[];
extern u8 data_02168b38[];
extern void func_02008904(const void *source, void *destination, u32 size);

/** Select an inclusive polygon ID range, saving the original flags until a
 * negative index restores them. The caller supplies an index below eight. */
void func_02057eb8(s32 index)
{
    s32 i;
    s32 previous;

    if (index < 0) {
        if (data_02168b24.active < 0)
            return;
        previous = data_02168b24.active;
        if (data_02168b80[previous].requests > data_02168b80[previous].peak)
            data_02168b80[previous].peak = data_02168b80[previous].requests;
        func_02008904(data_02168be0, data_02168b38, 64);
        data_02168b24.active = -1;
        return;
    }
    if (!data_02168b80[index].end)
        return;
    if (data_02168b80[index].requests > data_02168b80[index].peak)
        data_02168b80[index].peak = data_02168b80[index].requests;
    data_02168b80[index].overflow = 0;
    data_02168b80[index].requests = 0;
    if (data_02168b24.active < 0)
        func_02008904(data_02168b38, data_02168be0, 64);
    for (i = 0; i < 64; i++) {
        if (data_02168b24.ranges[index].start <= i && i <= data_02168b24.ranges[index].end)
            data_02168b24.flags[i] = 0;
        else
            data_02168b24.flags[i] = 1;
    }
    data_02168b24.active = index;
}

/** Reserve the first free ID and update the display byte. Exhaustion counts
 * against the active range or the global pool and returns 63. */
u32 func_02057fd8(void)
{
    s32 i;
    /* See DEC-547. Keep the initial read distinct from the exhaustion check. */
    s32 active = *(s32 *)((u8 *)&data_02168b24 + 0xfc);
    if (active >= 0)
        data_02168b80[active].requests++;
    for (i = 0; i < 64; i++) {
        if (!data_02168b24.flags[i]) {
            data_02168b24.selected = i;
            data_02168b24.flags[i] = 1;
            return (u8)i;
        }
    }
    if (data_02168b24.active < 0)
        data_02168b24.overflow++;
    else
        data_02168b80[data_02168b24.active].overflow++;
    return 63;
}

/** Convert the upper three bytes of a vertex color to the GX RGB555 layout. */
static inline u16 vertexColor(u32 color)
{
    u32 r = (color >> 24) & 255;
    u32 g = (color >> 16) & 255;
    u32 b = (color >> 8) & 255;
    return (r >> 3) | ((g >> 3) << 5) | ((b >> 3) << 10);
}

/** Submit Q12 texture coordinates and positions to TEXCOORD and VTX_10. */
static inline void submitVertex(const u8 *entry)
{
    s16 t = *(const s32 *)(entry + 12) >> 8;
    s16 s = *(const s32 *)(entry + 8) >> 8;
    *(volatile u32 *)0x04000488 = (u16)s | ((u32)(u16)t << 16);
    *(volatile u32 *)0x04000490 = ((*(const s16 *)entry >> 6) & 1023) |
        (((*(const s16 *)(entry + 2) >> 6) & 1023u) << 10) |
        (((*(const s16 *)(entry + 4) >> 6) & 1023u) << 20);
}

/** Submit quads from borrowed 20-byte vertices. Uniform shading reads the
 * first color even for a zero count, so entries must always be valid. */
void func_0205798c(const u8 *entries, s32 count, s32 perVertex)
{
    s32 i;
    if (perVertex) {
        *(volatile u32 *)0x04000500 = 1;
        for (i = 0; i < count; i++, entries += 20) {
            *(volatile u32 *)0x04000480 = vertexColor(*(const u32 *)(entries + 16));
            submitVertex(entries);
        }
        *(volatile u32 *)0x04000504 = 0;
    } else {
        *(volatile u32 *)0x04000500 = 1;
        *(volatile u32 *)0x04000480 = vertexColor(*(const u32 *)(entries + 16));
        for (i = 0; i < count; i++, entries += 20)
            submitVertex(entries);
        *(volatile u32 *)0x04000504 = 0;
    }
}

extern s32 func_02052bf8(s32 mode);
extern u32 func_02052c20(s32 mode);
extern s32 func_02052b8c(void);
extern s32 func_02052b9c(void);
extern void func_02052c08(s32 mode);

/** Only position and color are consumed by the untextured quad path. */
typedef struct {
    s16 x, y, z;
    s32 s, t;
    u32 color;
} QuadVertex;

static inline void setCorner(QuadVertex *vertex, s16 x, s16 y, u32 color)
{
    vertex->x = x;
    vertex->y = y;
    vertex->z = 0;
    vertex->color = color;
}

/** Center the unit quad on the requested pixel rectangle and translate in Q12. */
static inline void translateQuad(s32 x, s32 y, s32 width, s32 height, s32 depth)
{
    *(volatile u32 *)0x04000470 = ((u32)width << 11) + ((u32)x << 12);
    *(volatile u32 *)0x04000470 = ((u32)height << 11) + ((u32)y << 12);
    *(volatile u32 *)0x04000470 = depth;
}

/** Draw the four display colors over a pixel rectangle, applying the layer's
 * optional fractional depth before restoring the pushed matrix. */
void func_02057b50(s32 x, s32 y, s32 width, s32 height, s32 mode)
{
    QuadVertex vertices[4];
    u32 *state = (u32 *)func_02057dc0();

    setCorner(&vertices[0], -2048, -2048, state[1]);
    setCorner(&vertices[1], -2048, 2048, state[2]);
    setCorner(&vertices[2], 2048, 2048, state[3]);
    setCorner(&vertices[3], 2048, -2048, state[4]);
    func_020574d4();
    *(volatile u32 *)0x04000444 = 0;
    *(volatile u32 *)0x04000440 = 2;
    if (func_02052bf8(mode) == 1) {
        float offset = 0.05f * func_02052c20(mode) > 0.0f
            ? 0.5f + 4096.0f * (0.05f * func_02052c20(mode))
            : 4096.0f * (0.05f * func_02052c20(mode)) - 0.5f;
        translateQuad(x, y, width, height,
                      (s32)offset + (((u32)func_02052b8c() + (u32)mode * func_02052b9c()) << 12));
        func_02052c08(mode);
    } else {
        translateQuad(x, y, width, height, ((u32)func_02052b8c() + (u32)mode * func_02052b9c()) << 12);
    }
    *(volatile u32 *)0x0400046c = (u32)width << 12;
    *(volatile u32 *)0x0400046c = (u32)height << 12;
    *(volatile u32 *)0x0400046c = 4096;
    func_0205789c();
    func_020578d8((const u8 *)vertices, 4);
    *(volatile u32 *)0x04000448 = 1;
}
