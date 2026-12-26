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

/** Display state returned by func_02057dc0; the four words at +4..+16 are the
 * rectangle set by func_02057dcc/func_02057ddc, while +0x54 and +0x55 are the
 * byte fields read and written by the neighbouring display helpers. */
extern u8 data_02168b24[];

/** Packed 32-bit entries indexed by func_020577c0. */
extern u32 data_02168b04[];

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
    *(u32 *)data_02168b24 = 0;
    data_02168b24[0x54] = 0;
    data_02168b24[0x55] = 0x1f;
    func_02057df8();
    func_02058090();
}

/** Returns the display state block at 0x02168b24. */
u8 *func_02057dc0(void)
{
    return data_02168b24;
}

/** Sets the four-word rectangle +4..+16 of the display state in argument order. */
void func_02057dcc(u32 a, u32 b, u32 c, u32 d)
{
    *(u32 *)(data_02168b24 + 4) = a;
    *(u32 *)(data_02168b24 + 8) = b;
    *(u32 *)(data_02168b24 + 12) = c;
    *(u32 *)(data_02168b24 + 16) = d;
}

/** Resets the four-word rectangle +4..+16 of the display state to the same value.
 * The original stores the highest field first; the order is preserved so the stores
 * stay separate. */
void func_02057ddc(u32 value)
{
    *(u32 *)(data_02168b24 + 16) = value;
    *(u32 *)(data_02168b24 + 12) = value;
    *(u32 *)(data_02168b24 + 8) = value;
    *(u32 *)(data_02168b24 + 4) = value;
}

/** Resets the four-word rectangle +4..+16 of the display state to all ones, in the
 * same descending store order as func_02057ddc. */
void func_02057df8(void)
{
    *(u32 *)(data_02168b24 + 16) = 0xffffffff;
    *(u32 *)(data_02168b24 + 12) = 0xffffffff;
    *(u32 *)(data_02168b24 + 8) = 0xffffffff;
    *(u32 *)(data_02168b24 + 4) = 0xffffffff;
}

/** Saturates a display parameter at 31 and stores it in the state byte at +0x55;
 * callers reset to 31 and scale animation values to 1..30. */
void func_02057e18(u32 value)
{
    if (value > 31) {
        value = 31;
    }
    data_02168b24[85] = value;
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
    data_02168b24[0x54] = value;
    table = &data_02168b24[0x14];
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
extern void func_02057544(s32 index, s32 flag);
extern void func_02057354(void *record);
extern void func_02057b50(s32 x, s32 y, s32 width, s32 height, s32 mode);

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
