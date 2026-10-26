/* src/game/unit_0204bb9c.c: matched functions. */
#include "types.h"

/* Borrowed singleton layout; offsets are evidenced by the context accessors. */
typedef struct Unk04bb9cCtx {
    u8 pad_0000[0x8];
    u32 unk_0008;
    u16 unk_000c;
    u16 unk_000e;
    u16 unk_0010;
    u8 pad_0012[0x6e0];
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

/* Accept kinds 0, 2 and 32..34; the comparisons at 0x0204c13c establish this set. */
int Unk04bb9c_IsKind02Or32to34(int x)
{
    if (x == 2 || x == 0 || (u32)(x - 32) <= 2) {
        return 1;
    }
    return 0;
}

#ifndef FIELD
#define FIELD(T, p, off) (*(T *)((u8 *)(p) + (off)))
#endif
int GameState_GetBody();
void Unk04bb9c_SetCtxUnk0c(s16 a, s16 b, u16 c);

/* Translate coordinates using body +0x354 bytes 8/9 before requesting a 20-unit update. */
void Unk04bb9c_Unk_04c404(int x, int y)
{
    u8 *a;
    u8 *b;
    if (data_0215eea4 == 0) {
        return;
    }
    a = (u8 *)GameState_GetBody();
    b = (u8 *)GameState_GetBody();
    Unk04bb9c_SetCtxUnk0c((s16)(x - FIELD(u8, FIELD(u8 *, a, 852), 8)), (s16)(y - FIELD(u8, FIELD(u8 *, b, 852), 9)), 20);
}

/* Store three halfwords at +0xc/+0xe/+0x10 and set +8, as evidenced by the stores in 0x0204c464; absent contexts are ignored. */
void Unk04bb9c_SetCtxUnk0c(s16 a, s16 b, u16 c)
{
    if (data_0215eea4 == 0) {
        return;
    }
    data_0215eea4->unk_0008 = 1;
    data_0215eea4->unk_000c = a;
    data_0215eea4->unk_000e = b;
    data_0215eea4->unk_0010 = c;
}

/* Report clear when the singleton is absent or its +8 word is zero (direct load/comparison evidence). */
int Unk04bb9c_IsCtxUnk8Clear(void)
{
    if (data_0215eea4 == 0) {
        return 1;
    }
    return data_0215eea4->unk_0008 == 0;
}

#ifndef FIELD
#define FIELD(T, p, off) (*(T *)((u8 *)(p) + (off)))
#endif
/* Four-byte record: the low six bits encode kind, followed by three lookup keys. */
typedef struct Unk04bb9cEnt {
    u8 kind : 6;
    u8 hi : 2;
    u8 a;
    u8 b;
    u8 c;
} Unk04bb9cEnt;
Unk04bb9cEnt *Unk02e000_Unk_02e89c(int i);
int GetGameState();
int GameState_GetBody();
u8 *Unk038fbc_Unk_039160(u8 **o, int x, int y);

/* Search 96 packed records by their three byte fields and return the six-bit kind; 980 maps to field value zero. */
int Unk04bb9c_Unk_04c98c(int a, int b, int c)
{
    s8 i;
    for (i = 0; i < 96; i++) {
        Unk04bb9cEnt *e = Unk02e000_Unk_02e89c(i);
        if (e->a == a && e->b == b && e->c == (c == 980 ? 0 : c)) {
            return e->kind;
        }
    }
    return 0;
}

/* Store the word at singleton +0xa14 when present, evidenced by the direct store in this routine. */
void Unk04bb9c_SetCtxUnka14(u32 value)
{
    if (data_0215eea4 != 0) {
        data_0215eea4->unk_0a14 = value;
    }
}

/* Read the halfword at singleton +0xa20, or zero when absent, evidenced by the direct halfword load. */
u16 Unk04bb9c_GetCtxUnka20(void)
{
    if (data_0215eea4 == 0) {
        return 0;
    }
    return data_0215eea4->unk_0a20;
}

/* Return bits 16..19 of the queried object word at +4, or zero for a missing object; uses body +0x23c coordinates. */
u8 Unk04bb9c_Unk_04cbe8(int x, int y)
{
    u8 *g = (u8 *)GetGameState();
    u8 *a = (u8 *)GameState_GetBody();
    u8 *b = (u8 *)GameState_GetBody();
    u8 *o = Unk038fbc_Unk_039160((u8 **)(g + 576), x + FIELD(u8, FIELD(u8 *, a, 572), 8), y + FIELD(u8, FIELD(u8 *, b, 572), 9));
    if (o == 0) {
        return 0;
    }
    return (FIELD(u32, o, 4) << 12) >> 28;
}

/* Return bits 16..19 of the queried object word at +4, or zero for a missing object; uses body +0x354 coordinates. */
u8 Unk04bb9c_Unk_04cc4c(int x, int y)
{
    u8 *g = (u8 *)GetGameState();
    u8 *a = (u8 *)GameState_GetBody();
    u8 *b = (u8 *)GameState_GetBody();
    u8 *o = Unk038fbc_Unk_039160((u8 **)(g + 856), x + FIELD(u8, FIELD(u8 *, a, 852), 8), y + FIELD(u8, FIELD(u8 *, b, 852), 9));
    if (o == 0) {
        return 0;
    }
    return (FIELD(u32, o, 4) << 12) >> 28;
}

/* Read singleton +0xa14 as a signed word; the load at 0x0204ca2c and absent sentinel -1 are the evidence. */
s32 func_0204ca1c(void)
{
    if (data_0215eea4 == 0) {
        return -1;
    }
    return data_0215eea4->unk_0a14;
}

/* Read singleton +0xa18, with absent value 1; evidenced by 0x0204cb9c..0x0204cba0. */
u32 func_0204cb90(void)
{
    if (data_0215eea4 == 0) {
        return 1;
    }
    return data_0215eea4->unk_0a18;
}

/* Store the +0xa20 halfword when present; the strh at 0x0204cbbc establishes the width. */
void func_0204cbac(u16 value)
{
    if (data_0215eea4 != 0) {
        data_0215eea4->unk_0a20 = value;
    }
}

void func_0204b6f4(void);

/* Free-slot insertion: find the first slot whose signed halfword at +0x8b4 is
   negative, clear it, and record `a` at +0x8f4, `b` at +0x934 and -1 at +0x974.
   The ldrsh/strh and -1 sentinel stores in 0x0204c4cc are the evidence.
   Returns the slot index, or -1 when the singleton is absent or all 32 slots are used. */
int func_0204c4cc(int a, int b)
{
    s8 i;

    if (data_0215eea4 == 0) {
        return -1;
    }
    for (i = 0; i < 32; i++) {
        if (data_0215eea4->unk_08b4[i] < 0) {
            data_0215eea4->unk_08b4[i] = 0;
            data_0215eea4->unk_08f4[i] = a;
            data_0215eea4->unk_0934[i] = b;
            data_0215eea4->unk_0974[i] = -1;
            return i;
        }
    }
    return -1;
}

/* Same free-slot search as func_0204c4cc, but the third value stored at +0x974 is
   the caller's `c` instead of the -1 sentinel (0x0204c564 stores r2 there).
   Returns the slot index, or -1 when the singleton is absent or all slots are used. */
int func_0204c564(int a, int b, int c)
{
    s8 i;

    if (data_0215eea4 == 0) {
        return -1;
    }
    for (i = 0; i < 32; i++) {
        if (data_0215eea4->unk_08b4[i] < 0) {
            data_0215eea4->unk_08b4[i] = 0;
            data_0215eea4->unk_08f4[i] = a;
            data_0215eea4->unk_0934[i] = b;
            data_0215eea4->unk_0974[i] = c;
            return i;
        }
    }
    return -1;
}

/* Release the first occupied entry at +0x9b4 whose keys at +0x9d4/+0x9f4 match
   (`a`, `b`), clearing all three parallel byte arrays and committing the change
   through func_0204b6f4; the byte compares and zero stores at 0x0204c780 are the evidence. */
void func_0204c780(int a, int b)
{
    s32 i;

    if (data_0215eea4 == 0) {
        return;
    }
    for (i = 0; i < 32; i++) {
        if (data_0215eea4->unk_09b4[i] != 0 &&
            a == data_0215eea4->unk_09d4[i] &&
            b == data_0215eea4->unk_09f4[i]) {
            data_0215eea4->unk_09b4[i] = 0;
            data_0215eea4->unk_09d4[i] = 0;
            data_0215eea4->unk_09f4[i] = 0;
            func_0204b6f4();
            return;
        }
    }
}

/* Release the packed record whose kind is non-zero and whose three byte keys match
   (`a`, `b`, and `c`, where 980 maps to zero), clearing its kind and all three keys
   and committing via func_0204b6f4; the `and 63` clear at 0x0204c970 is the evidence. */
void func_0204c8f4(int a, int b, int c)
{
    s8 i;

    for (i = 0; i < 96; i++) {
        Unk04bb9cEnt *e = Unk02e000_Unk_02e89c(i);
        if (e->kind != 0 && e->a == a && e->b == b && e->c == (c == 980 ? 0 : c)) {
            e->kind = 0;
            e->a = 0;
            e->b = 0;
            e->c = 0;
            func_0204b6f4();
            return;
        }
    }
}

int GetGameState();
u8 *Unk02e000_GetWorkArea(void);
int Unk02f078_TestFlag380(int i);
void Unk02f078_SetFlag380(int i);
u8 Unk02f2a8_Unk_035c14(int i, int j);

/* Test one bit of the per-cell flag table selected by work-area id `id`.
   The row stride 45 and the (index >> 3, index - byte * 8) split come from
   0x0204c510..0x0204c530; the two byte arrays at context +0x6f2 and +0x7d3
   and the +0x35c id comparison are read at 0x0204c548..0x0204c590. */
int func_0204c074(int x, int y, int id)
{
    u8 *gs;
    u16 index;
    u16 byte;
    u16 bit;

    gs = (u8 *)GetGameState();
    if (Unk04bb9c_IsKind02Or32to34(
            FIELD(u8, FIELD(u8 *, gs, 0x360),
                  (FIELD(u8, FIELD(u8 *, gs, 0x358), 10) * y + x) * 8))) {
        return 0;
    }
    index = x + y * 45;
    byte = index >> 3;
    bit = index - byte * 8;
    if (id == FIELD(u16, Unk02e000_GetWorkArea(), 0x35c)) {
        if (((data_0215eea4->unk_06f2[byte] >> bit) & 1) == 1) {
            return 1;
        }
    } else {
        if (((data_0215eea4->unk_07d3[byte] >> bit) & 1) == 1) {
            return 1;
        }
    }
    return 0;
}

/* Register a byte-keyed entry in the 32-entry table at +0x9b4/+0x9d4/+0x9f4.
   An occupied entry with both keys (b, c) already present makes the request
   fail (-1); otherwise the first free entry records (a, b, c), commits through
   func_0204b6f4 and marks flag `a` in 0x0202f078's bit array. Returns the slot
   index or -1. Evidence: the conditional key compares at 0x0204c6b0, the
   stores at 0x0204c6d0..0x0204c6e0 and the final flag calls. */
int func_0204c698(int a, int b, int c)
{
    s8 i;

    if (data_0215eea4 == 0) {
        return -1;
    }
    for (i = 0; i < 32; i++) {
        if (data_0215eea4->unk_09b4[i] != 0 &&
            b == data_0215eea4->unk_09d4[i] &&
            c == data_0215eea4->unk_09f4[i]) {
            return -1;
        }
    }
    for (i = 0; i < 32; i++) {
        if (data_0215eea4->unk_09b4[i] == 0) {
            data_0215eea4->unk_09b4[i] = a;
            data_0215eea4->unk_09d4[i] = b;
            data_0215eea4->unk_09f4[i] = c;
            func_0204b6f4();
            if (a >= 0 && Unk02f078_TestFlag380(a) == 0) {
                Unk02f078_SetFlag380(a);
            }
            return i;
        }
    }
    return -1;
}

/* Insert a new packed record (kind `a`, byte keys `b`, `c`, `d`) into the
   96-entry table behind Unk02e000_Unk_02e89c. Only a record whose six-bit
   kind is zero is reused; 980 is stored as key zero. When key `d` equals the
   context halfword +0xa20, the record's two high bits are set from the
   0202f2a8 helper result for the object at (b, c). Commits via func_0204b6f4
   and marks flag `a` when non-negative. Returns the record index or -1.
   Evidence: the `and 0x3f` writes and bit packing at 0x0204c880..0x0204c8f4. */
int func_0204c804(int a, int b, int c, int d)
{
    s8 i;
    Unk04bb9cEnt *e;
    int obj;

    for (i = 0; i < 96; i++) {
        e = Unk02e000_Unk_02e89c(i);
        if (e->kind != 0) {
            continue;
        }
        e->kind = a;
        e->a = b;
        e->b = c;
        e->c = (d == 980) ? 0 : d;
        e->hi = 0;
        if (d == Unk04bb9c_GetCtxUnka20()) {
            obj = Unk04bb9c_Unk_04cc4c(b, c);
            if (obj != 0) {
                e->hi = Unk02f2a8_Unk_035c14(d, obj);
            }
        }
        func_0204b6f4();
        if (a >= 0 && Unk02f078_TestFlag380(a) == 0) {
            Unk02f078_SetFlag380(a);
        }
        return i;
    }
    return -1;
}

int Unk1124f0_Unk_1125ac(u32 a, u32 b, u32 c);
int GameState_GetBody(void);

/* Cell record fetched from the grid table at body +0x354/+0x358; only the
   one-bit field at bit 24 of the second word is consumed here. */
typedef struct Unk04bb9cCell {
    u32 unk_0000;
    u32 pad_0004_0 : 24;
    u32 unk_0004_24 : 1;
    u32 pad_0004_25 : 7;
} Unk04bb9cCell;

/* Direction/kind-to-slot mapping indexed by a cell kind 1..40; the jump table
   at 0x0204ca60 and the returned constants at 0x0204cb00..0x0204cb80 are the
   evidence. Values outside 1..40 map to zero. */
int func_0204ca38(int kind)
{
    if (kind <= 0) {
        return 0;
    }
    if (kind >= 41) {
        return 0;
    }
    switch (kind) {
    case 1:
    case 2:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 40:
        return 0;
    case 3:
        return 1;
    case 4:
    case 5:
    case 6:
    case 7:
        return 4;
    case 8:
    case 9:
    case 24:
    case 25:
        return 3;
    case 10:
        return 5;
    case 11:
        return 6;
    case 12:
        return 7;
    case 13:
        return 8;
    case 14:
        return 11;
    case 15:
        return 10;
    case 16:
    case 17:
    case 18:
    case 19:
        return 12;
    case 20:
        return 14;
    case 21:
    case 22:
        return 15;
    case 38:
        return 16;
    case 39:
        return 17;
    case 23:
    case 37:
        return 9;
    case 36:
        return 20;
    default:
        return 0;
    }
}

/* Decide whether the cell at grid (x, y) may be entered for interaction `a`
   and work-area id `d`. Kinds 0/2/32..34 are always allowed (return 1); the
   directional kinds 4..7 need the neighbour probe; kinds 40, 35, 24 and 25
   have their own tests. The comparisons and calls at 0x0204c164..0x0204c3f8
   are the evidence; the bool result means "allowed". */
int func_0204c164(int x, int y, int a, int d)
{
    u8 *gs;
    u8 kind;

    gs = (u8 *)GetGameState();
    kind = FIELD(u8, FIELD(u8 *, gs, 0x360),
                 (FIELD(u8, FIELD(u8 *, gs, 0x358), 10) * y + x) * 8);
    if (Unk04bb9c_IsKind02Or32to34(kind)) {
        return 1;
    }
    if (kind == 40) {
        if (func_0204c074(x, y, d) == 0) {
            return 1;
        }
    }
    if (kind == 35) {
        u8 *b1 = (u8 *)GameState_GetBody();
        u8 *b2 = (u8 *)GameState_GetBody();
        if (Unk1124f0_Unk_1125ac(d,
                x + FIELD(u8, FIELD(u8 *, b1, 0x354), 8),
                y + FIELD(u8, FIELD(u8 *, b2, 0x354), 9)) == 0) {
            return 1;
        }
    }
    if (kind == 4) {
        if (func_0204c074(x, y, d) == 0) {
            if (func_0204c074(x, (s16)(y + 1), d) != 0) {
                if (a == 1) {
                    return 0;
                }
            }
            return 1;
        }
    }
    if (kind == 5) {
        if (func_0204c074(x, y, d) == 0) {
            if (func_0204c074(x, (s16)(y - 1), d) != 0) {
                if (a == 2) {
                    return 0;
                }
            }
            return 1;
        }
    }
    if (kind == 6) {
        if (func_0204c074(x, y, d) == 0) {
            if (func_0204c074((s16)(x + 1), y, d) != 0) {
                if (a == 4) {
                    return 0;
                }
            }
            return 1;
        }
    }
    if (kind == 7) {
        if (func_0204c074(x, y, d) == 0) {
            if (func_0204c074((s16)(x - 1), y, d) != 0) {
                if (a == 3) {
                    return 0;
                }
            }
            return 1;
        }
    }
    if (kind == 24 || kind == 25) {
        Unk04bb9cCell cell;
        u8 *cells;
        u32 index;

        {
            u8 *gs_a = (u8 *)GetGameState();
            u8 *gs_b = (u8 *)GetGameState();
            cells = FIELD(u8 *, gs_a, 0x360);
            index = y * FIELD(u8, FIELD(u8 *, gs_b, 0x358), 10) + x;
        }
        cell = *(Unk04bb9cCell *)(cells + index * 8);
        if (func_0204c074(x, y, d) == 0 && cell.unk_0004_24 == 0) {
            return 1;
        }
    }
    return 0;
}
