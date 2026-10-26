#ifndef GAME_UNIT_0204BB9C_H
#define GAME_UNIT_0204BB9C_H

/* Shared views and callee prototypes for src/game/unit_0204bb9c.c. Layouts are
 * partial: only the members this TU reads are named, and every offset is taken
 * from the delinked instructions. */

#include "types.h"

#ifndef FIELD
#define FIELD(T, p, off) (*(T *)((u8 *)(p) + (off)))
#endif

/* Borrowed singleton; offsets are evidenced by the accessors in this TU. */
typedef struct Unk04bb9cCtx {
    u8 pad_0000[0x8];
    u32 unk_0008;
    u16 unk_000c;
    u16 unk_000e;
    u16 unk_0010;
    u8 unk_0012[0x6e0];   /* the two overlapping 3x7 grids */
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

int GetGameState(void);
int GameState_GetBody(void);
u8 *Unk02e000_GetWorkArea(void);
Unk04bb9cEnt *Unk02e000_Unk_02e89c(int i);
u8 *Unk038fbc_Unk_039160(void *owner, int x, int y);
u8 Unk02f2a8_Unk_035c14(int i, int j);
int Unk02f078_TestFlag380(int i);
void Unk02f078_SetFlag380(int i);
int Unk1124f0_Unk_1125ac(u32 a, u32 b, u32 c);
void func_0204b6f4(void);

void Unk04bb9c_SetCtxUnk0c(s16 a, s16 b, u16 c);
int Unk04bb9c_IsKind02Or32to34(int x);
int Unk04bb9c_IsCtxUnk8Clear(void);
u16 Unk04bb9c_GetCtxUnka20(void);
u8 Unk04bb9c_Unk_04cbe8(int x, int y);
u8 Unk04bb9c_Unk_04cc4c(int x, int y);
int Unk04bb9c_Unk_04c98c(int a, int b, int c);
void Unk04bb9c_SetCtxUnka14(u32 value);

#endif
