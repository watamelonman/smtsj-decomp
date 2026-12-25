#ifndef GAME_UNIT_0204BB9C_H
#define GAME_UNIT_0204BB9C_H

/* Shared views and callee prototypes for src/game/unit_0204bb9c.c. Layouts are
 * partial: only the members this TU reads are named, and every offset is taken
 * from the delinked instructions. */

#include "types.h"

#ifndef FIELD
#define FIELD(T, p, off) (*(T *)((u8 *)(p) + (off)))
#endif

/* One 0x50-byte row of the 3x7 grid at context +0x60. Copying row y into
 * row y+1 is what func_0204bb9c does for each map row after the first; the
 * first halfword is the row-0 header that the copy reads as y advances. */
typedef struct Unk04bb9cGridRow {
    u16 rows[0x28];
} Unk04bb9cGridRow;

/* Low view of context +0x10: the row plane used by the copy step, and the
 * per-(group, object) counters that start two bytes later at +0x12. */
typedef union Unk04bb9cLowMap {
    u16 plane[0x28];
    struct {
        u16 unk_0010;
        Unk04bb9cGridRow rows[3][7];
    } counter;
} Unk04bb9cLowMap;

/* High view from +0x10: the same memory read as the 3x7 grid at +0x60, whose
 * rows are copied one map row ahead before each scan. */
typedef struct Unk04bb9cHighMap {
    u16 pad_0010[0x28];
    Unk04bb9cGridRow rows[3][7];
} Unk04bb9cHighMap;

typedef union Unk04bb9cMaps {
    Unk04bb9cLowMap low;
    Unk04bb9cHighMap high;
} Unk04bb9cMaps;

/* Borrowed singleton; offsets are evidenced by the accessors in this TU. */
typedef struct Unk04bb9cCtx {
    u8 pad_0000[0x8];
    u32 unk_0008;
    u16 unk_000c;
    u16 unk_000e;
    Unk04bb9cMaps map;
    u8 pad_06f0[2];
    u8 unk_06f2[0xe1];
    u8 unk_07d3[0xe1];
    s16 unk_08b4[32];
    s16 unk_08f4[32];
    s16 unk_0934[32];
    s16 unk_0974[32];
    u8 unk_09b4[32];
    u8 unk_09d4[32];
    u8 unk_09f4[32];
    u32 unk_0a14;
    u32 unk_0a18;
    u8 pad_0a1c[0x4];
    u16 unk_0a20;
} Unk04bb9cCtx;

extern Unk04bb9cCtx *data_0215eea4;

/* Four-byte record: the low six bits encode kind, followed by three lookup keys. */
typedef struct Unk04bb9cEnt {
    u8 kind : 6;
    u8 hi : 2;
    u8 a;
    u8 b;
    u8 c;
} Unk04bb9cEnt;

/* Cell record from the grid table; only bit 24 of the second word is read. */
typedef struct Unk04bb9cCell {
    u32 unk_0000;
    u32 pad_0004_0 : 24;
    u32 unk_0004_24 : 1;
    u32 pad_0004_25 : 7;
} Unk04bb9cCell;

/* Map header reached through body +0x354: the grid runs from +8/+9 while the
 * 0x10/0x12 halfword planes are copied per row by func_0204bb9c. */
typedef struct Unk04bb9cMap {
    u8 pad_0000[8];
    u8 unk_0008;
    u8 unk_0009;
    u8 width;                  /* +0xa, bound of the x scan */
    u8 height;                 /* +0xb, bound of the y scan */
    u8 pad_000c[4];
} Unk04bb9cMap;

/* 0x228-byte reload output: the second table starts at +0x200, and byte
 * 0x1b + i of that table is the key for owner slot i. */
typedef struct Unk04bb9cWork {
    u8 unk_0000[0x200];
    s8 second[0x28];
} Unk04bb9cWork;

/* Owner record filled by func_02038ff8; +8..+0xb bound its cell grid. */
typedef struct Unk04bb9cOwner {
    u8 pad_0000[8];
    u8 startX;
    u8 startY;
    u8 width;
    u8 height;
    u8 pad_000c[0x8c - 0xc];
} Unk04bb9cOwner;

/* Element record returned by Unk038fbc_GetElement; only its first word is
 * inspected by this TU (bits 8..15 and byte 0 in the two kind branches). */
typedef struct Unk02f2a8Element {
    u32 unk_0000;
} Unk02f2a8Element;

int GetGameState(void);
int GameState_GetBody(void);
u8 *Unk02e000_GetWorkArea(void);
void *Unk02e000_Unk_02e8b8(void);
Unk04bb9cEnt *Unk02e000_Unk_02e89c(int i);
u8 *Unk038fbc_Unk_039160(void *owner, int x, int y);
u8 *func_0202e4dc(int value);
u8 *Unk02e000_Call_02e4dc(int a, int b);
int Unk02f2a8_Unk_035c14(int i, int j);
int Unk02f2a8_GetRes36Unk1b(int i, int j);
int Unk02f078_TestFlag380(int i);
void Unk02f078_SetFlag380(int i);
int Unk1124f0_Unk_1125ac(u32 a, u32 b, u32 c);
void func_0204b6f4(void);
void func_0204b414(int a, int x, int y);
Unk02f2a8Element *Unk038fbc_GetElement(void *map, int type, int index);
int Unk0e651c_Get2Bits(int id, int value);

void func_02008644(int value, void *dst, u32 size);
void func_02008848(void *dst, int value, u32 size);
void func_020119c0(void *dst, int value, u32 size);
void *func_0204fdac(int handle, int index);
void *func_0204fde0(void *entry);
int Unk0387bc_Unk_0387bc(u32 a);
u32 Unk0387bc_Unk_038820(int handle, const void *context);
void func_02035234(u32 id);
void func_02038888(void *block, int id, int flag);
int func_02038ff8(void *owner, const void *key, u8 a, u8 b);
int Unk0e5fb8_Unk_0e63c8(int key);
void Unk038fbc_Unk_039138(void *owner);

extern u8 data_02143444[];
extern u8 data_02143458[];

void Unk04bb9c_SetCtxUnk0c(s16 a, s16 b, u16 c);
int Unk04bb9c_IsKind02Or32to34(int x);
int Unk04bb9c_IsCtxUnk8Clear(void);
u16 Unk04bb9c_GetCtxUnka20(void);
u8 Unk04bb9c_Unk_04cbe8(int x, int y);
u8 Unk04bb9c_Unk_04cc4c(int x, int y);
int Unk04bb9c_Unk_04c98c(int a, int b, int c);
void Unk04bb9c_SetCtxUnka14(u32 value);

#endif
