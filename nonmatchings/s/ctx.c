/* Shin Megami Tensei: Strange Journey (NDS, USA, BMTE): libs/unknown/lib_02061798 (func_02065078) */
#define LIBS_UNKNOWN_LIB_02061798_H 
#define RE_FORGE_TYPES_H 
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long long u64;
typedef signed long long s64;
#define FIELD(T,p,off) (*(T *)((u8 *)(p) + (off)))
typedef struct Unk061798ResultA Unk061798ResultA;
typedef struct Unk061798Object Unk061798Object;
typedef struct Unk061798ResultB {
    Unk061798Object *unk_0000;
    Unk061798Object *unk_0004;
    u32 unk_0008;
    u32 unk_000c;
    s16 unk_0010;
    s16 unk_0012;
    s32 unk_0014;
    u32 unk_0018;
    u32 unk_001c;
    u32 unk_0020;
    u32 unk_0024;
    u32 unk_0028;
    u32 unk_002c;
    s8 unk_0030;
    u8 pad_0031;
    s16 unk_0032;
    s16 unk_0034;
    u8 pad_0036[2];
    u32 unk_0038;
    u32 unk_003c;
    s8 unk_0040;
    u8 pad_0041[3];
    u32 unk_0044;
    s8 unk_0048;
    u8 pad_0049[3];
    u32 unk_004c;
    u32 unk_0050;
    u8 unk_0054;
    u8 unk_0055;
    u8 pad_0056[2];
    u32 unk_0058;
    s32 unk_005c;
    u32 unk_0060;
    u32 unk_0064;
    u8 unk_0068;
    u8 pad_0069[3];
    u32 unk_006c;
    u32 unk_0070;
    u8 unk_0074;
} Unk061798ResultB;
typedef struct Unk061798FontInfo {
    u8 pad_0000[0xc];
    u32 unk_000c;
} Unk061798FontInfo;
typedef struct Unk061798FontData {
    u8 pad_0000[0xc];
    u32 unk_000c;
    Unk061798FontInfo *unk_0010;
} Unk061798FontData;
typedef struct Unk061798Font {
    u16 unk_0000[16];
    u32 unk_0020;
    u8 unk_0024;
    u8 unk_0025;
    u8 pad_0026[2];
    Unk061798FontData *unk_0028;
    u32 *unk_002c;
    u16 *unk_0030;
    s32 unk_0034;
} Unk061798Font;
typedef struct Unk061798IdEntry {
    u16 unk_0000;
    u16 unk_0002;
    u32 unk_0004;
} Unk061798IdEntry;
typedef struct Unk061798NameRecord {
    u8 pad_0000[0x22];
    u8 unk_0022;
} Unk061798NameRecord;
typedef struct Unk061798Buffer {
    u8 *unk_0000;
    s32 unk_0004;
} Unk061798Buffer;
typedef struct Unk061798U16Vec {
    u16 *unk_0000;
    s32 unk_0004;
    s32 unk_0008;
} Unk061798U16Vec;
typedef struct Unk061798Stream {
    const u16 *data;
    s32 unk_0004;
    s32 unk_0008;
    s32 unk_000c;
    s32 unk_0010;
} Unk061798Stream;
extern Unk061798Font data_0216b4c0[4];
extern Unk061798Buffer data_0216b5a0;
extern u8 data_0216b5a8[0x400];
struct Unk061798Object {
    Unk061798Object *unk_0000;
    u32 unk_0004;
    u32 unk_0008;
    u32 unk_000c;
    u32 unk_0010;
    void *unk_0014;
    s32 unk_0018;
    u32 unk_001c;
    u32 unk_0020;
    u32 unk_0024;
    u32 unk_0028;
    u32 unk_002c;
    u32 unk_0030;
    s8 unk_0034;
    s8 unk_0035;
    s8 unk_0036;
    s8 unk_0037;
    u32 unk_0038;
    u32 unk_003c;
    u8 pad_0040[4];
    u32 unk_0044;
    u32 unk_0048;
    s16 unk_004c;
    u16 unk_004e;
    u32 unk_0050;
    u32 unk_0054;
    u8 pad_0058;
    u8 unk_0059;
    u8 pad_005a[2];
    u32 unk_005c;
    u8 pad_0060[8];
    s8 unk_0068;
    u8 pad_0069[3];
    s32 unk_006c;
    u8 pad_0070[0x11];
    s8 unk_0081;
    u8 pad_0082[2];
    u32 unk_0084;
    u32 unk_0088;
    s32 unk_008c;
    u8 unk_0090;
    s8 unk_0091;
    u8 pad_0092[0xe];
    s32 unk_00a0;
    u32 unk_00a4;
    s32 unk_00a8;
    u32 unk_00ac;
    s32 unk_00b0;
};
Unk061798Font *func_020618cc(u32 id);
void func_02061798(void);
Unk061798FontData *func_0206190c(u32 id);
u8 *func_02061950(u32 id);
u8 func_02061960(u32 id);
u8 func_02061970(u32 id);
Unk061798Font *func_0206191c(u32 id);
u32 *func_02061928(u32 id, s32 index);
u8 func_020619f8(u32 id, s32 index);
void func_02062a00(Unk061798Object *object);
Unk061798FontData *func_02062a2c(Unk061798Object *object);
void func_02063490(Unk061798Object *object);
void func_0206357c(Unk061798Object *object, u32 value);
void func_02063584(Unk061798Object *object, s8 value);
void func_0206358c(Unk061798Object *object);
void func_0206359c(Unk061798Object *object, u32 value);
Unk061798ResultA *func_02063a44(const void *text, u32 code);
Unk061798ResultB *func_02063a50(void);
Unk061798ResultB *func_02063a60(void);
s32 func_02063f54(Unk061798Object *object);
void func_020641c4(void);
void func_020641f0(Unk061798Object *object);
s32 func_02061eb4(Unk061798Object *object, u32 mask);
s32 func_02062a74(Unk061798Object *object);
s32 func_020642a8(Unk061798Object *object);
s32 func_0206431c(Unk061798Object *object);
s32 func_0206433c(Unk061798Object *object);
void func_0206435c(Unk061798Object *object);
void func_02065604(u32 value);
void func_02065614(u32 value);
s32 func_0206569c(void *object);
void func_02063920(void);
Unk061798ResultA *func_02063a30(const void *text);
void func_02061e98(Unk061798Object *object, u32 mask, s32 mode);
void *func_020629ac(u32 a, u32 b, u32 ignored, u32 c);
s32 func_0206232c(Unk061798Object *object, s32 count);
s32 func_02062a3c(Unk061798Object *object);
s32 func_02062a5c(Unk061798Object *object);
void func_0206541c(Unk061798ResultB *result);
void func_02065438(Unk061798ResultB *result);
s32 func_0206552c(void);
s32 func_0206557c(void);
s32 func_0206559c(void);
void func_02065628(u32 value);
void func_0206567c(void);
void func_020658a0(void *object);
void func_020658b4(void *object, s32 mode, u32 value);
void func_0206597c(s32 message);
void func_02065b74(void);
void func_02065b98(void);
void func_02065c10(void);
void func_02065c30(void);
void func_02065c58(void);
void func_02065c80(void);
void func_02065ca8(void);
s32 func_02065cd0(void);
void func_02063b4c(void *object, const u32 *state);
void func_02063f84(Unk061798Object *object);
s32 func_02065498(void);
u16 *func_02061980(u32 id, s32 index);
s32 func_02065544(void);
void func_020629c4(Unk061798Object *object);
void func_02065864(void *object, s32 mode);
typedef struct Unk061798Metrics {
    s32 unk_0000, unk_0004, unk_0008, unk_000c;
} Unk061798Metrics;
s32 func_020619b8(u32 id, s32 index);
s32 func_02064268(Unk061798Object *object);
void func_0206563c(s32 flag);
void func_02063b08(Unk061798ResultB *result);
void func_02064370(Unk061798ResultB *result);
void func_02065454(u32 mode);
void func_02061ec8(Unk061798Object *object, Unk061798Metrics *out, s32 count, s32 offset);
s32 func_020621c0(Unk061798Object *object);
s32 func_020632c0(Unk061798Object *object);
s32 func_02064218(Unk061798Object *object);
void func_020655b4(s32 mode);
void func_02065bc0(void);
u16 func_02061bd4(u32 id, u16 code);
void func_02061e44(u32 id, u16 *out, s32 letter);
void func_02063308(Unk061798Object *object);
u32 func_02062208(const u16 *text);
s32 func_02062350(Unk061798Object *object);
void func_02062948(Unk061798Object *object);
s32 func_02063610(Unk061798Object *object);
s32 func_020642bc(Unk061798Object *object);
void func_020643b4(s32 level);
s32 func_020654cc(void);
void func_02065b10(s32 kind, s32 id);
void func_020617c8(u32 id);
typedef struct Unk061798Layout {
    u32 unk_0000;
    u32 unk_0004;
    u8 unk_0008;
    u8 unk_0009;
    u8 unk_000a;
    u8 pad_000b;
    u32 unk_000c[5];
    u8 unk_0020[5];
    u8 pad_0025;
    u16 unk_0026[5];
    u8 unk_0030;
} Unk061798Layout;
typedef struct Unk061798Setup {
    Unk061798Object *unk_0000;
    u8 pad_0004[0xc];
    u32 unk_0010;
    void *unk_0014;
    s32 unk_0018;
    u8 pad_001c[4];
    u32 unk_0020;
    u32 unk_0024;
    u8 pad_0028[0xf];
    s8 unk_0037;
    s8 unk_0038;
    u8 pad_0039[3];
    u32 unk_003c;
    u8 pad_0040[0xc];
    s16 unk_004c;
    u16 unk_004e;
    u32 unk_0050;
    u32 unk_0054;
    u8 unk_0058;
    u8 unk_0059;
    u8 unk_005a;
    u8 pad_005b;
    u32 unk_005c[5];
    u8 unk_0070[5];
    u8 pad_0075;
    u16 unk_0076[5];
    u8 unk_0080;
    s8 unk_0081;
    u8 pad_0082[2];
    u32 unk_0084;
    u32 unk_0088;
    u32 unk_008c;
    u8 pad_0090[2];
    u8 unk_0092;
    u8 unk_0093[10];
    u8 pad_009d[3];
    s32 unk_00a0;
    u32 unk_00a4;
} Unk061798Setup;
typedef struct Unk061798Source {
    u32 unk_0000;
    u32 unk_0004;
    u32 unk_0008;
    u32 unk_000c;
    u32 unk_0010;
} Unk061798Source;
typedef struct Unk061798Canvas {
    u8 pad_0000[0x14];
    Unk061798Source *unk_0014;
    u8 unk_0018[1];
} Unk061798Canvas;
typedef struct Unk061798Sprite {
    s32 unk_0000;
    s32 unk_0004;
    u32 unk_0008;
    u32 unk_000c;
    u32 unk_0010;
    u32 unk_0014;
    u32 unk_0018;
    u32 unk_001c;
    u32 unk_0020;
} Unk061798Sprite;
extern Unk061798Sprite data_02143c44[];
extern Unk061798Sprite data_02143e60[];
extern Unk061798Sprite data_0214407c[];
extern Unk061798Sprite data_021443dc[];
typedef struct Unk061798Transfer {
    u32 unk_0000[6];
    u32 unk_0018[3];
} Unk061798Transfer;
typedef struct Unk061798Cursor {
    const u16 *unk_0000;
    u32 unk_0004;
} Unk061798Cursor;
void func_02061fac(Unk061798Setup *object, s8 value, u32 a, u32 b, u32 c, u32 flags);
void func_02062140(Unk061798Object *object);
s32 func_020623b8(Unk061798Object *object);
void func_02063364(Unk061798Cursor *cursor, s32 count);
s32 func_020635a4(Unk061798Object *object);
void func_02063e3c(Unk061798ResultB *result);
void func_02063ecc(Unk061798ResultB *result);
void func_02065aa4(s32 id, s32 value);
s32 func_02061828(u32 id, Unk061798FontData *data, u8 header0, u8 header1,
                  const void *glyphs, u32 *table2c, u16 *table30, s32 count);
s32 func_02061f10(Unk061798Object *object, s8 value, u32 a, u32 b,
                  const u16 *text);
void func_02063100(Unk061798Object *object, const u16 *text);
s32 func_02062434(Unk061798Object *object);
s32 func_02063678(Unk061798Object *object, s32 reset, s32 force);
void func_02063b80(Unk061798ResultB *result);
void func_02064978(s32 flag, s32 from, s32 to, s32 frame);
void func_02064bd8(s32 index, s32 scale, s32 frame, s32 dir, u8 group);
void func_02064e14(Unk061798ResultB *result);
u32 func_02062268(const u16 *text);
s32 func_020633e0(Unk061798Object *object, s8 value, u32 a, u32 b,
                  const u16 *text);
void func_02063a6c(Unk061798ResultB *result);
void func_02064410(s32 index);
void func_02065374(Unk061798ResultB *result);
void func_020658dc(void *object, s32 mode, u32 value, u32 flags);
u32 func_020634a0(Unk061798U16Vec *vec, const u16 *text, u32 limit);
Unk061798ResultA *func_02063954(const void *text, u32 code);
void func_02065cfc(s32 mode, s16 value);
s32 func_02061a04(u32 font, const u16 *text, s32 mode);
s32 func_02061ae4(Unk061798Metrics *out, u32 id, s32 index, s32 flag);
s32 func_02062044(Unk061798Object *object);
s32 func_02061d44(u32 id, u16 *out, const char *format, u32 value);
void func_020659a4(s32 id, s32 value);
s32 func_02061c28(u32 id, u16 *out, const s8 *text);
void func_02063fb8(Unk061798ResultB *result);
void func_020640c0(Unk061798ResultB *result);
void func_020644c0(s32 x, s32 y, s32 angle, s32 arg3, s32 force_alpha);
void func_020645ec(Unk061798Sprite *a, Unk061798Sprite *b, s32 t, s32 extra);
void func_02064714(s32 index, s32 b, s32 c, s32 d, u8 e, u8 f, s32 g, s32 h);
void func_02064830(s32 flag, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_020656ac(void *object, s32 mode);
extern s32 func_0204f9fc(u32 code);
extern void func_02063a6c(Unk061798ResultB *result);
extern s32 func_02061c28(u32 id, u16 *out, const s8 *text);
extern s32 func_020bab80(void);
extern void func_0205a21c(Unk061798Object *object, u32 value);
extern void func_02059ec8(Unk061798Object *object, u32 value);
extern void func_02007e94(void);
extern u32 Unk0d297c_Unk_0d32ac(void *slot);
extern s32 func_0204f9d8(u32 code);
extern u8 func_0204f8c0(u32 code);
extern void func_02008904(const void *source, void *destination, u32 size);
extern void func_02125f60(void *state, u32 pattern);
extern s32 func_0205fd10(Unk061798Object *object, const u16 *text);
extern s32 func_02062044(Unk061798Object *object);
extern void Unk0d297c_Unk_0d3250(Unk061798Stream *cursor, const u16 *text, s32 index);
extern void Unk0d297c_Unk_0d3290(void *slot, u32 value);
extern void Unk0d297c_PushU16(void *vec, u32 value);
extern s32 func_02062a88(s32 code, void *vec, Unk061798Stream *cursor);
extern void Unk0d297c_Unk_0d3200(void *buffer, u32 capacity);
extern s32 func_02060600(Unk061798Object *object, const u16 *text);
extern void func_02057e18(u32 alpha);
extern void func_02057df8(void);
extern void func_02057ddc(s32 value);
extern void func_02057524(s32 value);
extern void func_020572d8(void);
extern void func_02065078(void);
extern void func_02058f10(u32 format, u32 index, s32 x, s32 y,
                          s32 w, s32 h, s32 stride);
extern void func_020ba918(Unk061798ResultB *result);
extern void func_020bac48(void);
extern void func_020bab90(void);
extern void func_020bac34(s32 mode);
extern Unk061798ResultA *func_02063954(const void *text, u32 code);
extern s32 func_020656ac(void *object, s32 mode);
extern void *func_02060a48(u32 a, u32 b, u32 mode);
extern void func_02062a00(Unk061798Object *object);
extern
void func_02065864(void *object, s32 mode);
extern void func_020bac00(u32 value);
extern void *Unk095560_Unk_095778(s32 message);
extern void func_020babec(u32 value);
extern void func_02065374(Unk061798ResultB *result);
extern void func_0206563c(s32 flag);
extern void func_02065bc0(void);
extern void func_02008644(u32 value, void *dst, u32 size);
extern s32 func_02053800(u32 device, u32 mask);
extern void Unk0bc1a8_Unk_0bc9b4(u32 id);
extern void Unk0d297c_FreeSlot(void **slot);
typedef struct Unk061798Bss {
    u32 unk_0000;
    Unk061798ResultB *unk_0004;
} Unk061798Bss;
extern Unk061798Bss data_0216b9a8;
#pragma push
#pragma opt_strength_reduction off
#pragma opt_rotateloops off
void func_02061798(void);

#pragma pop
#pragma push
#pragma opt_strength_reduction off
#pragma opt_rotateloops off
Unk061798Font *func_020618cc(u32 id);

#pragma pop
Unk061798FontData *func_0206190c(u32 id);

Unk061798Font *func_0206191c(u32 id);

u32 *func_02061928(u32 id, s32 index);

u8 *func_02061950(u32 id);

u8 func_02061960(u32 id);

u8 func_02061970(u32 id);

u8 func_020619f8(u32 id, s32 index);

void func_02061e98(Unk061798Object *object, u32 mask, s32 mode);

s32 func_02061eb4(Unk061798Object *object, u32 mask);

s32 func_0206232c(Unk061798Object *object, s32 count);

void *func_020629ac(u32 a, u32 b, u32 ignored, u32 c);

void func_02062a00(Unk061798Object *object);

Unk061798FontData *func_02062a2c(Unk061798Object *object);

s32 func_02062a3c(Unk061798Object *object);

s32 func_02062a5c(Unk061798Object *object);

s32 func_02062a74(Unk061798Object *object);

void func_02063490(Unk061798Object *object);

void func_0206357c(Unk061798Object *object, u32 value);

void func_02063584(Unk061798Object *object, s8 value);

void func_0206358c(Unk061798Object *object);

void func_0206359c(Unk061798Object *object, u32 value);

void func_02063920(void);

Unk061798ResultA *func_02063a30(const void *text);

Unk061798ResultA *func_02063a44(const void *text, u32 code);

Unk061798ResultB *func_02063a50(void);

Unk061798ResultB *func_02063a60(void);

s32 func_02063f54(Unk061798Object *object);

void func_020641c4(void);

void func_020641f0(Unk061798Object *object);

s32 func_020642a8(Unk061798Object *object);

s32 func_0206431c(Unk061798Object *object);

s32 func_0206433c(Unk061798Object *object);

void func_0206435c(Unk061798Object *object);

void func_0206541c(Unk061798ResultB *result);

void func_02065438(Unk061798ResultB *result);

s32 func_0206552c(void);

s32 func_0206557c(void);

s32 func_0206559c(void);

void func_02065604(u32 value);

void func_02065614(u32 value);

void func_02065628(u32 value);

void func_0206567c(void);

s32 func_0206569c(void *object);

void func_020658a0(void *object);

void func_020658b4(void *object, s32 mode, u32 value);

void func_0206597c(s32 message);

void func_02065b74(void);

void func_02065b98(void);

void func_02065c10(void);

void func_02065c30(void);

void func_02065c58(void);

void func_02065c80(void);

void func_02065ca8(void);

s32 func_02065cd0(void);

extern void Unk0bc1a8_Unk_0bc504(void *object, u32 value);
extern s32 func_02053824(u32 device, u32 mask);
extern void Unk0bc1a8_Unk_0bc928(u32 id, u32 value, u32 mode);
extern void func_02060160(Unk061798Object *object);
extern void func_0205bb68(Unk061798Object *object);
extern void func_02060248(Unk061798Object *object);
extern void func_02061424(Unk061798Object *object);
extern void func_020ba964(s32 mode);
void func_02063b4c(void *object, const u32 *state);

void func_02063f84(Unk061798Object *object);

extern void func_020ba9a4(void);
extern void func_020ba9e8(void);
extern void func_020baa6c(void);
extern void func_020baab4(void);
extern void func_020bab40(void);
extern void func_020bab64(void);
extern s32 func_020bac60(void);
extern s32 func_02060f40(void *object);
extern void func_02065dd8(void);
void func_02063fb8(Unk061798ResultB *result);

void func_020640c0(Unk061798ResultB *result);

s32 func_02065498(void);

u16 *func_02061980(u32 id, s32 index);

s32 func_020619b8(u32 id, s32 index);

void func_02061ec8(Unk061798Object *object, Unk061798Metrics *out, s32 count, s32 offset);

s32 func_020621c0(Unk061798Object *object);

s32 func_02065544(void);

void func_020629c4(Unk061798Object *object);

void func_02063b08(Unk061798ResultB *result);

s32 func_02064268(Unk061798Object *object);

void func_02064370(Unk061798ResultB *result);

void func_02065454(u32 mode);

void func_0206563c(s32 flag);

void func_02065864(void *object, s32 mode);

void func_02063100(Unk061798Object *object, const u16 *text);

s32 func_020632c0(Unk061798Object *object);

s32 func_02064218(Unk061798Object *object);

void func_020655b4(s32 mode);

void func_02065bc0(void);

#pragma push
#pragma opt_strength_reduction off
#pragma opt_rotateloops off
u16 func_02061bd4(u32 id, u16 code);

#pragma pop
void func_02061e44(u32 id, u16 *out, s32 letter);

#pragma push
#pragma opt_rotateloops off
void func_02063308(Unk061798Object *object);

#pragma pop
extern void func_02057fd8(void);
extern void func_02057d54(s32 x, s32 y, s32 z, s32 width, s32 height, s32 last);
extern u32 Unk0d297c_Unk_0d32c0(void **slot);
extern void Unk0a0ce4_Unk_0a0da4(s32 se);
extern u8 *func_020a1428(s32 id);
extern void func_0204faf0(s32 group, s32 value);
s32 func_02062350(Unk061798Object *object);

void func_02062948(Unk061798Object *object);

s32 func_02063610(Unk061798Object *object);

s32 func_020642bc(Unk061798Object *object);

void func_020643b4(s32 level);

s32 func_020654cc(void);

void func_02065b10(s32 kind, s32 id);

extern void func_02008848(void *dst, int value, u32 size);
#pragma push
#pragma opt_strength_reduction off
#pragma opt_rotateloops off
void func_020617c8(u32 id);

#pragma pop
extern void func_0205aa78(void *bounds, u32 *first, u32 *second, s16 *a, s16 *b);
extern void Unk05ae50_Unk_05b228(void);
extern void func_0205b234(Unk061798Transfer *transfer, void (*callback)(void),
                          Unk061798Source *source);
extern u16 *Unk0d297c_Unk_0d32f8(void **slot);
extern u8 Unk09974c_GetEntryUnk08(u32 id);
void func_02061fac(Unk061798Setup *object, s8 value, u32 a, u32 b, u32 c, u32 flags);

void func_02062140(Unk061798Object *object);

s32 func_020623b8(Unk061798Object *object);

void func_02063364(Unk061798Cursor *cursor, s32 count);

s32 func_020635a4(Unk061798Object *object);

void func_02063e3c(Unk061798ResultB *result);

void func_02063ecc(Unk061798ResultB *result);

void func_02065aa4(s32 id, s32 value);

#pragma push
#pragma opt_strength_reduction off
#pragma opt_rotateloops off
s32 func_02061828(u32 id, Unk061798FontData *data, u8 header0, u8 header1,
                  const void *glyphs, u32 *table2c, u16 *table30, s32 count);

#pragma pop
s32 func_02061f10(Unk061798Object *object, s8 value, u32 a, u32 b,
                  const u16 *text);

u32 func_02062268(const u16 *text);

s32 func_020633e0(Unk061798Object *object, s8 value, u32 a, u32 b,
                  const u16 *text);

void func_02063a6c(Unk061798ResultB *result);

void func_02064410(s32 index);

extern s32 func_02011804(s32 value);
void func_020644c0(s32 x, s32 y, s32 angle, s32 arg3, s32 force_alpha);

void func_02064714(s32 index, s32 b, s32 c, s32 d, u8 e, u8 f, s32 g, s32 h);

void func_02065374(Unk061798ResultB *result);

void func_020658dc(void *object, s32 mode, u32 value, u32 flags);

extern u32 func_0201703c(const u16 *text);
extern void func_02059ea8(Unk061798Object *object, const void *source);
extern void func_02055cb0(u32 index);
extern void func_02055b40(u32 index, u32 value);
extern void func_02055990(u32 engine, u32 slot, const void *source);
extern void func_02126178(void *state);
extern s32 func_02013c3c(char *buffer, const char *format, ...);
extern s32 func_02015118(const char *string);
extern const u16 *Unk095560_Unk_09579c(s32 id);
extern const u16 *Unk095560_Call_0a1814(s32 id);
extern int Unk09974c_Unk_09a1e4(int id);
extern u32 Unk0a0ce4_Get_data_02176afc(void);
extern void Unk0caea8_Unk_0caf98(int value);
u32 func_020634a0(Unk061798U16Vec *vec, const u16 *text, u32 limit);

Unk061798ResultA *func_02063954(const void *text, u32 code);

void func_02065cfc(s32 kind, s16 value);

#pragma push
#pragma opt_lifetimes off
s32 func_02061a04(u32 font, const u16 *text, s32 mode);

#pragma pop
s32 func_02061ae4(Unk061798Metrics *out, u32 id, s32 index, s32 flag);

s32 func_02062044(Unk061798Object *object);

s32 func_02061d44(u32 id, u16 *out, const char *format, u32 value);

void func_020659a4(s32 id, s32 value);

static inline s32 Unk061798_GetStripMode(s32 flag, s32 from, s32 to)
{
    if (flag != 0) {
        switch (from) {
        case 2:
            switch (to) {
            case 1:
            case 2:
                return 1;
            default:
                return 1;
            }
        default:
            return 0;
        }
    }
    switch (to) {
    case 1:
    case 2:
        return 2;
    default:
        return 0;
    }
}
static inline void Unk061798_SetStripAlpha(u8 alpha)
{
    if (alpha == 0) {
        alpha = 1;
    }
    func_02057e18(alpha);
}
void func_02064978(s32 flag, s32 from, s32 to, s32 frame);

void func_02064bd8(s32 index, s32 scale, s32 frame, s32 dir, u8 group);

extern void func_02060b60(u32 mode, void *text, s32 x, s32 y, u32 zero,
                          u32 value);
static inline u8 Unk061798_GetSlot(const Unk061798Object *object)
{
    if (object->unk_008c == -1) {
        return object->unk_0059;
    }
    if (object->unk_008c == 2) {
        u32 half = (u32)object->unk_0090 >> 1;
        if (object->unk_0090 & 1) {
            half = (u8)(half + 1);
        }
        return object->unk_0091 + half;
    }
    return object->unk_0091 + object->unk_0090;
}
static inline void Unk061798_DrawPortraits(Unk061798ResultB *result, s32 group,
                                           s32 alpha, s32 frame)
{
    func_02064714(group, alpha, frame, result->unk_0048, result->unk_0054,
                  result->unk_0055, result->unk_003c, *(const s32 *)&result->unk_0038);
}
void func_02064e14(Unk061798ResultB *result);

static inline s32 Unk061798_RingPending(const Unk061798Layout *ring)
{
    if (ring->unk_0000 == 0) {
        return 0;
    }
    return ring->unk_0030 != 0;
}
static inline s32 Unk061798_RingPaged(const Unk061798Layout *ring)
{
    if (ring->unk_0000 == 0) {
        return 0;
    }
    if (ring->unk_0004 == 0) {
        return 0;
    }
    return 1;
}
void func_02063b80(Unk061798ResultB *result);

extern s32 func_0204f8f0(u32 code, u32 active);
extern s32 func_0204fb38(u32 code, u32 value);
extern void func_0205e6a8(u32 value);
extern void func_0205e484(u32 value, s32 mode);
extern void func_0205e590(u32 value);
extern void ImageObj_Unk_07782c(u32 value, s32 slot);
extern void ImageObj_Unk_07784c(s32 slot);
extern void ImageObj_Unk_077860(u32 value, s32 slot);
extern void ImageObj_Unk_077880(s32 slot);
extern void ImageObj_Unk_077894(u32 value, s32 slot);
extern void ImageObj_Unk_0778d4(s32 slot);
s32 func_02062434(Unk061798Object *o);

extern u16 Unk0d297c_Unk_0d32e8(const void *slot, s32 index);
s32 func_02063678(Unk061798Object *o, s32 reset, s32 force);

extern u32 func_0204f8d8(u32 code);
extern u32 func_0204fa0c(u32 selector);
extern s32 func_0204fb14(u32 index);
extern void *func_0204fce8(u32 id);
extern const u16 *Unk095560_Unk_0957c0(u32 value);
extern const u16 *Unk09974c_Unk_099bac(u32 value);
extern const u16 *Unk095560_Call_0a1814(s32 id);
extern const u16 *Unk095560_Call_0a1834(s32 id);
extern const u16 *Unk095560_Thunk_020cb044(u32 index);
extern s32 Unk044394_HasEntry(s32 id);
extern s32 func_0209993c(u32 value);
extern u32 Unk10a034_Get_data_02176e3c(void);
extern const u16 *Unk0d297c_Unk_0d2f18(u32 value);
extern const u16 *Unk0d297c_Unk_0d2f3c(u32 value);
extern const u16 *func_020d2f60(u32 index);
extern const u16 *Unk0d297c_Unk_0d3034(u32 first, u32 second);
extern Unk061798IdEntry *Unk10a034_GetEntry8(s32 index);
extern Unk061798IdEntry *Unk10a034_Unk_10afc0(void);
extern void Unk10a034_Unk_10af40(s32 value);
extern s32 Unk0cb0d0_IsAbove15e(s32 id);
extern void func_020cb21c(s32 id);
extern Unk061798NameRecord *func_020cb1a0(s32 id);
extern const u16 *func_020cb0d0(s32 id);
extern const u16 *func_020cb12c(s32 id);
extern s32 Unk02f2a8_Unk_03550c(u16 *out, u32 capacity, s32 value);
extern const char data_02143c28[];
extern const char data_02143c2c[];
extern const char data_02143c30[];
extern const char data_02143c34[];
extern const u16 data_02143c38[];
extern const char data_02143c3c[];
extern const char data_02143c40[];
s32 func_02062a88(s32 code, void *vec, Unk061798Stream *cursor);

