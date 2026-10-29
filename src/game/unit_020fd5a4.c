#include "types.h"

/** Borrowed work view; offsets follow the loads in 020fd5e0..020fd71c. */
typedef struct Unk0fd5a4Obj {
    void *resource;
    s32 unk04;
    s32 x, y;
    s32 dx, dy;
    s32 unk18;
    s32 mode;
    s32 counter;
    s32 unk24;
    s32 flag;
    s32 state;
    s32 unk30; /* x offset added to every draw */
    s32 unk34; /* y offset added to every draw */
} Unk0fd5a4Obj;

extern void func_020572d8(void);
extern void func_02057524(s32 value);
extern void func_02057ddc(s32 value);
extern void func_02057e18(s32 value);
extern void func_02057e58(s32 a, s32 b, s32 c);
extern void func_02057eb8(s32 value);
extern void func_02057fd8(void);
extern void func_020580ec(s32 value);
extern void func_0205bb68(void);
extern void func_0205ddb4(void *resource);
extern s32 func_020e666c(s32 mask);
void func_020fd7d8(Unk0fd5a4Obj *o);
extern u32 data_02176e1c;
extern int Unk03e43c_Unk_03fa28(void);
extern void func_021261d8(void *work, s32 x, s32 y, u32 a, u32 b);
extern void func_0205de40(s32 kind, void *resource, s32 frame, s32 x, s32 y,
                         float scaleX, float scaleY, s32 rotation, float alpha, s32 layer);

/** Absolute distance; the paired frame is mirrored around frame 8. */
static inline s32 frameAbs(s32 value)
{
    return value < 0 ? -value : value;
}

/** Release the owned resource if present, clear its slot, and reset the global word. */
void Unk0fd5a4_Unk_0fd5a4(void **resource)
{
    if (*resource != 0) {
        func_0205ddb4(*resource);
        *resource = 0;
    }
    func_0205bb68();
    func_0205bb68();
    data_02176e1c = 0;
}

/** Advance each signed coordinate toward its bounds, stopping its delta on arrival. */
void func_020fd5e0(Unk0fd5a4Obj *o, s32 minX, s32 minY, s32 maxX, s32 maxY)
{
    if (o->dx < 0) {
        o->x += o->dx;
        if (o->x <= minX) { o->x = minX; o->dx = 0; }
    }
    if (o->dy < 0) {
        o->y += o->dy;
        if (o->y <= minY) { o->y = minY; o->dy = 0; }
    }
    if (o->dx > 0) {
        o->x += o->dx;
        if (o->x >= maxX) { o->x = maxX; o->dx = 0; }
    }
    if (o->dy > 0) {
        o->y += o->dy;
        if (o->y >= maxY) { o->y = maxY; o->dy = 0; }
    }
}

/** Wrap the frame counter at 65535, latch the queried flag, and advance coordinates. */
void func_020fd68c(Unk0fd5a4Obj *o)
{
    if (++o->counter >= 65535) o->counter = 0;
    if (func_020e666c(0x700)) o->flag = 1;
    func_020fd5e0(o, -81, 0, 0, 0);
}

void func_020fd71c(Unk0fd5a4Obj *o);

/** Submit the work only when its state differs from zero. */
void Unk0fd5a4_Unk_0fd6ec(Unk0fd5a4Obj *o)
{
    if (o->state == 0) return;
    func_020fd71c(o);
}

/** Submit the work only when its state differs from one. */
void Unk0fd5a4_Unk_0fd704(Unk0fd5a4Obj *o)
{
    if (o->state == 1) return;
    func_020fd71c(o);
}

/** Establish the fixed submission settings used by 020fd71c. */
void Unk0fd5a4_Unk_0fd9b4(void)
{
    func_020580ec(0);
    func_02057e18(31);
    func_02057ddc(-1);
    func_02057524(4);
}

/** Restore selector -1 and finish the submission sequence. */
void Unk0fd5a4_Unk_0fd9dc(void)
{
    func_02057eb8(-1);
    func_020572d8();
}

/** Dispatch the mode-specific setup around 020fd7d8; valid modes are 0..3. */
void func_020fd71c(Unk0fd5a4Obj *o)
{
    Unk0fd5a4_Unk_0fd9b4();
    switch (o->mode) {
    case 1:
        func_02057e58(2, 48, 10);
        func_02057eb8(2);
        func_020fd7d8(o);
        func_02057eb8(-1);
        break;
    case 0:
        func_02057e58(1, 40, 10);
        func_02057eb8(1);
        func_020fd7d8(o);
        func_02057eb8(-1);
        break;
    case 2:
        func_02057e58(0, 5, 10);
        func_02057eb8(0);
        func_020fd7d8(o);
        break;
    case 3:
        func_02057fd8();
        func_020fd7d8(o);
        break;
    }
    Unk0fd5a4_Unk_0fd9dc();
}

/** Submit the mode- and flag-selected sprite frames; original 020fd7d8.
 * Coordinates use work offsets +8/+48 and +12/+52; the signed counter at +32
 * drives the first paired frame's alpha. The sin/cos table at 0x0212629c has
 * no symbols.txt entry and begins exactly at the end (size 0xc4) of
 * func_021261d8, so that symbol plus its size anchors the table without a
 * fabricated data symbol (See DEC-009). No ownership transfer is implied. */
void func_020fd7d8(Unk0fd5a4Obj *o)
{
    u8 seed = Unk03e43c_Unk_03fa28();
    s32 frame, angle, paired, x, y; s32 index;
    float scale, alpha; s32 brightness;
    if (seed < 8) seed += 8;
    else seed -= 8;
    frame = seed;
    angle = (o->counter * 180 / 80) % 180;
    index = (u16)(((s64)(angle << 12) * 0xb60b60b60bLL + (1LL << 43)) >> 44);
    index >>= 4;
    brightness = ((40 * ((s16 *)((u8 *)func_021261d8 + 0xc4))[index * 2]) >> 12) + 60;
    paired = 24 - frameAbs(8 - frame);
    scale = 1.0f;
    x = o->x + o->unk30;
    y = o->y + o->unk34;
    alpha = (float)(u32)brightness / 100.0f;
    switch (o->mode) {
    case 0: case 1:
        func_0205de40(2, o->resource, 25, x, y, scale, scale, 0, 1.0f, 12);
    }
    if (o->flag) {
        func_0205de40(2, o->resource, 0, x, y, scale, scale, 0, 1.0f, 14);
        func_0205de40(2, o->resource, frame, x, y, scale, scale, 0, alpha, 15);
        func_0205de40(2, o->resource, paired, x, y, scale, scale, 0, 1.0f, 15);
    }
}
