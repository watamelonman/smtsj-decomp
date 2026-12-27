/* src/game/unit_020bd5f0.c: matched functions; decompiler-derived bodies are cleaned Ghidra output. */
#include "types.h"

/* Object passed as first arg in this file; layout from observed accesses. */
typedef struct Unk0bd5f0Work {
    u8 pad_0000[0x150];
    u32 unk_0150;
    u32 unk_0154;
    u32 unk_0158;
    u32 unk_015c;
} Unk0bd5f0Work;


/* 60-byte record in the shared work area; only these fields are read here. */
typedef struct Unk0bd5f0Record {
    u8 pad_0000[0x6];
    u8 unk_0006[0x14]; /* passed to func_020c1e18; size unknown */
    s16 unk_001a; /* work-area +0x92 for record 0 */
    s16 unk_001c; /* work-area +0x94 for record 0 */
    u8 pad_001e[0x12];
    u16 unk_0030; /* work-area +0xa8 for record 0 */
    u16 unk_0032; /* work-area +0xaa for record 0 */
    u8 pad_0034[0x8];
} Unk0bd5f0Record;

/* View of the work area returned by Unk02e000_GetWorkArea. The record array base
   (+0x78) and count (12) are guesses: +0x78 keeps both record fields inside one
   60-byte record, and 12 records end exactly at the +0x348 map. */
typedef struct Unk0bd5f0WorkArea {
    u8 pad_0000[0x12];
    u8 unk_0012[0xa]; /* base record passed to func_020c1e18; size unknown */
    s16 unk_001c;
    s16 unk_001e;
    u8 pad_0020[0x28];
    u16 unk_0048[0x18]; /* halfword text; length guessed to end at the records */
    Unk0bd5f0Record unk_0078[12];
    s8 unk_0348[12]; /* signed record indices; size 12 assumed to match the records */
    s8 unk_0354[3];
    u8 unk_0357; /* number of valid unk_0348 entries */
} Unk0bd5f0WorkArea;

/* 28-byte sub-object embedded in both screen objects below. The size is the
   distance between the copies at +0x20/+0x3c (kind 0) and +0x44/+0x60 (kind 3);
   +8 is the first collected mapping index and +0x10 the selected index. */
typedef struct Unk0bd5f0SubObj {
    s32 unk_0000; /* Visible row count written by Unk0bcef4_Unk_0bcef4. */
    s32 unk_0004; /* Row count used to bound the selection search. */
    u32 unk_0008;
    s32 unk_000c; /* previous start, matching SelectionState */
    s32 unk_0010;
    s32 unk_0014; /* previous selected */
    s32 unk_0018; /* wrap */
} Unk0bd5f0SubObj;

/* Text object made by func_020629ac; +0 is the handle passed to func_02059ee8. */
typedef struct Unk0bd5f0Text {
    void *unk_0000;
    u8 pad_0004[0x3c];
    u8 unk_0040; /* set to 2 after drawing */
} Unk0bd5f0Text;

/* Game object made by Unk065e88_Call_02065fc0; +0 is the animation handle. */
typedef struct Unk0bd5f0Anim {
    void *unk_0000;
    u8 pad_0004[0xc];
    u32 unk_0010;
    u8 pad_0014[0x10];
    u32 unk_0024;
    u8 pad_0028[0x8];
    u32 unk_0030;
} Unk0bd5f0Anim;

/* Descriptor passed synchronously to func_020bcbc4 / func_020bcacc / func_020bc9f4;
   two flag bytes precede sixteen word slots, as established by the initialization loops. */
typedef struct Unk0bd5f0InputDescriptor {
    u8 flags[2];
    u32 slots[16];
} Unk0bd5f0InputDescriptor;

/* 352-byte screen object of the kind-0 descriptor (func_020bd9c4); its release
   callback is func_020c0c5c. Kept separate from Unk0bd5f0SelectObj because the
   kind-3 object is 448 bytes and puts different data at the same offsets
   (e.g. +0x3c is a sub-object here but a released handle there). */
typedef struct Unk0bd5f0List {
    s32 unk_0000;
    s32 unk_0004;
    s32 unk_0008; /* mode: 25 or 26 tested */
    s32 unk_000c; /* kind: 37 tested */
    void *unk_0010; /* released with func_0205ddb4 */
    void *unk_0014; /* released with func_0205c368 */
    Unk0bd5f0Anim *unk_0018[2]; /* released with func_02061424 */
    Unk0bd5f0SubObj unk_0020;
    Unk0bd5f0SubObj unk_003c;
    u32 unk_0058;
    u32 unk_005c;
    s32 unk_0060; /* count of valid mappings */
    u32 unk_0064;
    u32 unk_0068;
    s32 unk_006c; /* first of 12 words filled with 150 at init */
    s32 unk_0070[4];
    s32 unk_0080;
    s32 unk_0084[6];
    u32 unk_009c;
    u32 unk_00a0;
    u32 unk_00a4;
    u32 unk_00a8;
    void *unk_00ac;
    void *unk_00b0;
    void *unk_00b4; /* passed to CampStatus_Unk_0dde3c */
    u32 unk_00b8; /* first mapping index at init */
    u32 unk_00bc;
    u32 unk_00c0;
    u32 unk_00c4;
    s32 unk_00c8;
    u8 unk_00cc; /* fade byte used by the kind-0 draw callback */
    u8 pad_00cd[3];
    s32 unk_00d0;
    s32 unk_00d4;
    s32 unk_00d8;
    s32 unk_00dc;
    s32 unk_00e0;
    u32 unk_00e4;
    s16 unk_00e8;
    s16 unk_00ea;
    u16 unk_00ec;
    s16 unk_00ee[12];
    s16 unk_0106[12];
    u16 unk_011e[12];
    u8 pad_0136[0x2];
    Unk0bd5f0Text *unk_0138; /* output; byte +0x40 is set to 2 */
    u32 unk_013c;
    u32 unk_0140;
    Unk0bd5f0Text *unk_0144; /* output; byte +0x40 is set to 2 */
    u32 unk_0148;
    u32 unk_014c;
    u32 unk_0150;
    u32 unk_0154;
    u32 unk_0158;
    u32 unk_015c;
} Unk0bd5f0List;

/* 448-byte screen object of the kind-3 descriptor (func_020c2578); its release
   callback is func_020c67a0. */
typedef struct Unk0bd5f0SelectObj {
    s32 unk_0000; /* state */
    s32 unk_0004; /* next state */
    s32 unk_0008; /* Selection flag tested for 0 or 1, cleared before refreshing rows. */
    u8 pad_000c[0x30];
    void *unk_003c; /* released with func_0205ddb4 */
    void *unk_0040; /* released with func_0205c368 */
    Unk0bd5f0SubObj unk_0044; /* passed to func_020bcfc4 */
    u8 unk_0060[0x60]; /* destination sub-object; size up to +0xc0 is a guess */
    u32 unk_00c0[8];
    u32 unk_00e0[8]; /* zero marks an unavailable row */
    void *unk_0100;
    void *unk_0104;
    void *unk_0108;
    void *unk_010c;
    u8 unk_0110; /* selector passed to func_020445f4 group 12 */
    u8 pad_0111[0x3];
    s32 unk_0114;
    s32 unk_0118;
    s32 unk_011c;
    s32 unk_0120;
    u8 unk_0124; /* stack count */
    u8 pad_0125[0x3];
    u32 unk_0128[8]; /* stack entries; 32 bytes cleared at init */
    u32 unk_0148[8];
    u32 unk_0168;
    u32 unk_016c;
    u32 unk_0170;
    u32 unk_0174;
    u32 unk_0178;
    u8 unk_017c;
    u8 pad_017d;
    s16 unk_017e;
    u32 unk_0180;
    u32 unk_0184;
    Unk0bd5f0Anim *unk_0188;
    Unk0bd5f0Anim *unk_018c[2];
    u32 unk_0194; /* set when more than one of slots 0-6 pass func_02098860 */
    u8 pad_0198[0x4];
    Unk0bd5f0Anim *unk_019c;
    u32 unk_01a0;
    u8 unk_01a4;
    u8 pad_01a5[0x13];
    u32 unk_01b8;
    u8 pad_01bc[4];
} Unk0bd5f0SelectObj;

/* Callback addresses are stored here without invoking them; their full calling
   contracts are not established by these descriptor initializers. */
typedef struct Unk0bd5f0Descriptor {
    u32 size;
    u32 kind;
    u32 unk_0008;
    void (*unk_000c)(void *);
    void (*unk_0010)(void *);
    u32 unk_0014;
    void (*unk_0018)(void *);
    void (*unk_001c)(void *);
    void (*unk_0020)(void *);
} Unk0bd5f0Descriptor;

extern void func_020bf240(void *);
extern void func_020bda18(void *);
extern void func_020bfddc(void *);
extern void func_020c0c5c(void *);
extern void func_020c0d48(void *);
extern void func_020c5094(void *);
/* Kind-3 select-screen input callback installed at descriptor +0x10 by
   func_020c2578. Signature stays void * to match the stored callback slot.
   See docs/functions/game-unit-020bd5f0.md (M1-T1144 hard list). */
extern void func_020c25d0(void *);
extern void func_020c5dc0(void *);
extern void func_020c67a0(void *);
extern void func_020c6888(void *, const void *);
extern u32 *func_020445f4(u32 group, u32 selector);
extern void func_02063920(void);
extern const u16 *func_0204fed8(u32 *table, u32 index);
extern u32 func_02063a30(const u16 *value);
extern void func_02061f10(void *obj, int a, int b, int c, const void *value);
extern void func_020c7304(Unk0bd5f0SelectObj *obj);
extern void func_020bcfc4(void *obj, u32 value);
extern void Unk0a0ce4_Unk_0a0da4(u32 value);

extern u8 data_0213c4d4[];
int func_02057ddc();
int Unk02e000_GetWorkArea();
/* Non-zero only for an object whose state word at +8 is 2 and whose value at +4 is at least 2
   (the caller compares the result as a predicate). */
int Unk0bd5f0_Unk_0bd5f0(s32 *p)
{
    if (p[2] == 2 && p[1] >= 2) {
        return 1;
    }
    return 0;
}

/* Forwards the word at data_0213c4d4[index] to func_02057ddc (which copies it into four
   consecutive words of data_02168b24) and always reports 0. */
u32 Unk0bd5f0_Unk_0bd614(int arg0)
{
  func_02057ddc(*(u32 *)(((int)data_0213c4d4) + arg0 * 4));
  return 0;
}

extern Unk0bd5f0List *data_02176bb0;
extern u8 data_02150538[];
extern u8 data_02150548[];
void *func_0205dcd4(const void *name, u32 flag);
void *func_0205c2c4(const void *name);
void func_02008644(u32 value, void *dest, u32 bytes);
void func_020086a0(u32 value, void *dest, u32 bytes);
void *func_020629ac(u32 a, u32 b, u32 c, u32 d);
void func_02061e98(void *text, u32 a, u32 b);
u32 func_02059ee8(void *handle, u32 id);
void Unk0bcef4_Unk_0bcef4(void *obj, u32 a, u32 b, u32 c);
void func_020c1414(Unk0bd5f0List *obj, void *text);
void CampStatus_Unk_0dde3c(void *obj, u32 a, u32 b, const u32 *ids, u32 n);
void func_020c1cd0(Unk0bd5f0List *obj, const u32 *ids);
Unk0bd5f0Anim *Unk065e88_Call_02065fc0(void *a, void *b, u32 c, u16 d);
void func_0205c408(void *anim, int seq);
void func_0205c6f8(void *anim);
void Unk065e88_SetFlag3a(Unk0bd5f0Anim *obj, int on);

/* Init callback of the kind-0 list screen (installed by func_020bd9c4): publishes the object
   in data_02176bb0, loads its resources, clears the state, creates the text objects, counts
   the valid work-area mappings and fills the two lists with the mapped record ids.
   Borrows a writable 352-byte descriptor allocation; the published pointer remains
   live until the release callback clears it. */
void func_020bd630(Unk0bd5f0List *p)
{
    Unk0bd5f0WorkArea *w;
    u32 ids[6];
    u32 start;
    u32 i;
    u32 end;
    s32 j;

    data_02176bb0 = p;
    p->unk_0010 = func_0205dcd4(data_02150538, 1);
    p->unk_0014 = func_0205c2c4(data_02150548);
    p->unk_0058 = 0;
    p->unk_005c = 0;
    p->unk_0060 = 0;
    p->unk_00bc = 0;
    p->unk_00c0 = 0;
    p->unk_00c4 = 0;
    p->unk_0150 = 0;
    p->unk_0154 = 0;
    p->unk_0158 = 0;
    p->unk_015c = 0;
    p->unk_00e4 = 1;
    p->unk_00e8 = 0;
    p->unk_00ea = 0;
    p->unk_00ec = 0;
    func_02008644(0, p->unk_00ee, 24);
    func_02008644(0, p->unk_0106, 24);
    func_02008644(0, p->unk_011e, 24);
    func_020086a0(150, &p->unk_006c, 48);
    p->unk_0064 = 0;
    p->unk_0068 = 0;
    p->unk_009c = 0;
    p->unk_00a0 = 0;
    p->unk_00a4 = 0;
    p->unk_00a8 = 0;
    p->unk_00ac = func_020629ac(3, 3, 0, 0);
    p->unk_00b4 = func_020629ac(3, 3, 0, 0);
    p->unk_00b0 = func_020629ac(3, 1, 1, 1);
    func_02061e98(p->unk_00ac, 16, 1);
    func_02061e98(p->unk_00b4, 16, 1);
    func_02061e98(p->unk_00b0, 16, 1);
    p->unk_0138 = func_020629ac(3, 3, 0, 0);
    p->unk_013c = func_02059ee8(p->unk_0138->unk_0000, 0x7fff);
    p->unk_0140 = func_02059ee8(p->unk_0138->unk_0000, 31);
    p->unk_0144 = func_020629ac(3, 3, 0, 0);
    p->unk_0148 = func_02059ee8(p->unk_0144->unk_0000, 0x7fff);
    p->unk_014c = func_02059ee8(p->unk_0144->unk_0000, 31);
    w = (Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea();
    p->unk_0060 = 0;
    for (j = 0; j < w->unk_0357; j++) {
        if (w->unk_0348[j] >= 0) p->unk_0060++;
    }
    Unk0bcef4_Unk_0bcef4(&p->unk_0020, 4, 4, 0);
    Unk0bcef4_Unk_0bcef4(&p->unk_003c, 6, ((Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea())->unk_0357, 0);
    func_020c1414(p, p->unk_00ac);
    func_02008644(0, ids, sizeof(ids));
    start = p->unk_003c.unk_0008;
    i = start;
    end = start + 6;
    while (i < end) {
        s32 index = w->unk_0348[i];
        if (index < 0) break;
        ids[i] = w->unk_0078[index].unk_0032;
        i++;
    }
    CampStatus_Unk_0dde3c(p->unk_00b4, 18, 1, ids, i - start);
    func_020c1cd0(p, ids);
    ids[0] = 200;
    CampStatus_Unk_0dde3c(p->unk_00b0, 12, 0, ids, 1);
    p->unk_00b8 = start;
    p->unk_0018[0] = Unk065e88_Call_02065fc0(p->unk_0010, p->unk_0014, 0, 0);
    p->unk_0018[1] = Unk065e88_Call_02065fc0(p->unk_0010, p->unk_0014, 0, 0);
    func_0205c408(p->unk_0018[0]->unk_0000, 0);
    func_0205c6f8(p->unk_0018[0]->unk_0000);
    Unk065e88_SetFlag3a(p->unk_0018[0], 0);
    p->unk_0018[0]->unk_0024 = 21;
    func_0205c408(p->unk_0018[1]->unk_0000, 1);
    func_0205c6f8(p->unk_0018[1]->unk_0000);
    Unk065e88_SetFlag3a(p->unk_0018[1], 0);
    p->unk_0018[1]->unk_0024 = 21;
}

void func_020c8008(s32 index, const u32 *ids, s32 count, s32 flag);
int Unk02e000_GetWorkArea();
void *Unk09974c_Unk_099d78(u32 id);
int Unk09974c_Unk_0998d8(u32 id);
int Unk09974c_HasFlagsMid(void *f);
void CampStatus_Unk_0dde3c(void *obj, u32 a, u32 b, const u32 *ids, u32 n);
void Unk0ddeb0_Unk_0ddeb0(void *obj, int a, int b, int c, int d, int e);
void func_020c72a4(void *obj, u32 a, u32 b);
/* Returns the first matching signed-byte entry at +0x348, or the count at +0x357.
   i indexes the caller-owned three-entry mapping at +0x354. */
int Unk0bd5f0_Unk_0c1870(int i)
{
    Unk0bd5f0WorkArea *w = (Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea();
    int j;
    for (j = 0; j < w->unk_0357; j++) {
        if (w->unk_0348[j] == w->unk_0354[i]) {
            break;
        }
    }
    return j;
}

/* For a nonnegative signed mapping at +0x348+i, tests the mapped 60-byte
   record: true when its +0xa8 halfword is 1 or its signed +0x92 halfword is <= 0. */
int Unk0bd5f0_Unk_0c1918(int i)
{
    Unk0bd5f0WorkArea *w = (Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea();
    s32 k = w->unk_0348[i];
    if (k >= 0) {
        if (w->unk_0078[k].unk_0030 == 1 || w->unk_0078[k].unk_001a <= 0) {
            return 1;
        }
    }
    return 0;
}

/* Tail-calls func_020c8008 with all four arguments zero. */
void Unk0bd5f0_Unk_0c1ad8(void)
{
  func_020c8008(0,0,0,0);
}

void func_020c1b94(Unk0bd5f0List *p);
/* Calls func_020c1b94 on the object stored in data_02176bb0 when that pointer is non-null. */
void Unk0bd5f0_Unk_0c20f0(void)
{
  if (data_02176bb0 == 0) {
    return;
  }
  func_020c1b94(data_02176bb0);
}

extern Unk0bd5f0SelectObj *data_02176bb4;
extern u8 data_02150570[];
extern u8 data_02150580[];
extern s32 func_020c7cdc(void *obj);
extern s32 func_0204ff64(const u32 *table);
extern void Unk0bcef4_Unk_0bd29c(void *dest, const void *source);
extern void func_020bd1a8(void *dest, const void *source, const u32 *values, u32 flag);
void Unk044394_Unk_044428(u32 id);
extern s32 Unk0e651c_Unk_0e666c(u32 id);
void Unk0986ac_Unk_098990(u32 value);
s32 func_02098860(s32 slot);

/* Init callback of the kind-3 select screen (installed by func_020c2578): publishes the
   object in data_02176bb4, clears its state, creates the text and animation objects, sizes
   the cursor from func_020c7cdc (or the group-12 table count minus 99), and picks a value
   for Unk0986ac_Unk_098990 from the first set flag among 0x712..0x70e.
   Borrows a writable 448-byte descriptor allocation, retained through the global
   pointer until its release callback. */
void func_020c2110(Unk0bd5f0SelectObj *p)
{
    u32 rows[8];
    s32 override;
    s32 count;
    u32 i;
    s32 j;
    s32 n;

    data_02176bb4 = p;
    p->unk_0000 = 0;
    p->unk_0118 = -110;
    p->unk_0114 = -110;
    p->unk_0120 = 0;
    p->unk_011c = 0;
    p->unk_01a0 = 0;
    p->unk_0110 = 1;
    func_020086a0(1, p->unk_00c0, 32);
    func_020086a0(0, p->unk_0148, 32);
    p->unk_0168 = 0;
    p->unk_016c = 0;
    p->unk_0170 = 0;
    p->unk_0174 = 0;
    p->unk_0178 = 0;
    p->unk_0194 = 0;
    p->unk_0180 = 0;
    p->unk_0184 = 0;
    p->unk_017c = 0;
    p->unk_017e = 0;
    p->unk_01a4 = 0;
    p->unk_01b8 = 0;
    p->unk_0124 = 0;
    func_020086a0(0, p->unk_0128, 32);
    p->unk_003c = func_0205dcd4(data_02150570, 1);
    p->unk_0040 = func_0205c2c4(data_02150580);
    /* Created through locals: assigning the calls directly schedules the argument moves
       differently from the ROM. */
    {
        void *text = func_020629ac(4, 1, 1, 1);
        p->unk_0100 = text;
    }
    {
        void *text = func_020629ac(4, 4, 1, 1);
        p->unk_0104 = text;
    }
    p->unk_0108 = func_020629ac(5, 2, 1, 1);
    p->unk_010c = func_020629ac(4, 1, 1, 1);
    func_02061e98(p->unk_0100, 16, 1);
    func_02061e98(p->unk_0104, 16, 1);
    func_02061e98(p->unk_0108, 16, 1);
    func_02061e98(p->unk_010c, 16, 1);
    override = func_020c7cdc(p);
    count = func_0204ff64(func_020445f4(12, p->unk_0110)) - 99;
    if (override > 0) count = override;
    Unk0bcef4_Unk_0bcef4(&p->unk_0044, count, count, 1);
    Unk0bcef4_Unk_0bd29c(p->unk_0060, &p->unk_0044);
    func_020bd1a8(p->unk_0060, &p->unk_0044, p->unk_00c0, 1);
    func_020c72a4(p->unk_0100, p->unk_0110, 0);
    for (i = 0; i < 8; i++) {
        if (p->unk_00e0[i] == 0) rows[i] = 10;
        else rows[i] = i + 1;
    }
    CampStatus_Unk_0dde3c(p->unk_0104, 12, p->unk_0110, rows, count);
    if (p->unk_00e0[p->unk_0044.unk_0010] == 0) {
        func_020c72a4(p->unk_0108, p->unk_0110, 10);
    } else {
        func_020c72a4(p->unk_0108, p->unk_0110, (u8)(p->unk_0044.unk_0010 + 100));
    }
    p->unk_0188 = Unk065e88_Call_02065fc0(p->unk_003c, p->unk_0040, 0, 0);
    func_0205c408(p->unk_0188->unk_0000, 21);
    func_0205c6f8(p->unk_0188->unk_0000);
    Unk065e88_SetFlag3a(p->unk_0188, 0);
    p->unk_0188->unk_0030 = 2;
    p->unk_0188->unk_0024 = 3;
    for (j = 0; j < 2; j++) {
        p->unk_018c[j] = Unk065e88_Call_02065fc0(p->unk_003c, p->unk_0040, 0, 0);
        func_0205c408(p->unk_018c[j]->unk_0000, j + 22);
        func_0205c6f8(p->unk_018c[j]->unk_0000);
        Unk065e88_SetFlag3a(p->unk_018c[j], 0);
        p->unk_018c[j]->unk_0030 = 6;
        p->unk_018c[j]->unk_0024 = 10;
    }
    p->unk_019c = Unk065e88_Call_02065fc0(p->unk_003c, p->unk_0040, 0, 0);
    func_0205c408(p->unk_019c->unk_0000, 24);
    func_0205c6f8(p->unk_019c->unk_0000);
    Unk065e88_SetFlag3a(p->unk_019c, 0);
    p->unk_019c->unk_0030 = 6;
    p->unk_019c->unk_0024 = 11;
    p->unk_019c->unk_0010 = 13;
    Unk044394_Unk_044428(30);
    if (Unk0e651c_Unk_0e666c(0x712)) {
        Unk0986ac_Unk_098990(15);
    } else if (Unk0e651c_Unk_0e666c(0x711)) {
        Unk0986ac_Unk_098990(14);
    } else if (Unk0e651c_Unk_0e666c(0x710)) {
        Unk0986ac_Unk_098990(13);
    } else if (Unk0e651c_Unk_0e666c(0x70f)) {
        Unk0986ac_Unk_098990(12);
    } else if (Unk0e651c_Unk_0e666c(0x70e)) {
        Unk0986ac_Unk_098990(11);
    } else {
        Unk0986ac_Unk_098990(10);
    }
    n = 0;
    for (j = 0; j < 7; j++) {
        if (func_02098860(j)) n++;
    }
    if (n > 1) p->unk_0194 = 1;
}


/* Lexicographic ordering of two 16-bit key pairs: compares the word at +2 first and, when those
   are equal, the word at +0. Returns a negative, zero or positive difference. */
int Unk0bd5f0_Unk_0c7588(u16 *arg0,u16 *arg1)
{
  int value;
  value = (u32)arg0[1] - (u32)arg1[1];
  if (value == 0) {
    value = (u32)*arg0 - (u32)*arg1;
  }
  return value;
}




/* Orders accepted ids before unaccepted ids, then compares the second halfword
   and finally the id. Each argument borrows a readable pair of halfwords. */
int Unk0bd5f0_Unk_0c75a8(u16 *arg0,u16 *arg1)
{
  int tmp1;
  int tmp2;
  tmp1 = Unk09974c_Unk_0998d8(*arg0);
  tmp2 = Unk09974c_Unk_0998d8(*arg1);
  if ((tmp1 != 0) && (tmp2 == 0)) {
    return -1;
  }
  if ((tmp1 == 0) && (tmp2 != 0)) {
    return 1;
  }
  tmp1 = (u32)arg0[1] - (u32)arg1[1];
  if (tmp1 == 0) {
    tmp1 = (u32)*arg0 - (u32)*arg1;
  }
  return tmp1;
}


int func_020537b8(u32 port, u32 mask);
/* Latches group-zero input masks 0x40, 0x80, 0x20 and 0x10 into the
   caller-owned words at +0x150..+0x15c; clear queries preserve prior values. */
void Unk0bd5f0_Unk_0c2050(Unk0bd5f0Work *arg0){
  int tmp1;
  tmp1 = func_020537b8(0,0x40);
  if (tmp1 != 0) {
    arg0->unk_0150 = 1;
  }
  tmp1 = func_020537b8(0,0x80);
  if (tmp1 != 0) {
    arg0->unk_0154 = 1;
  }
  tmp1 = func_020537b8(0,0x20);
  if (tmp1 != 0) {
    arg0->unk_0158 = 1;
  }
  tmp1 = func_020537b8(0,0x10);
  if (tmp1 != 0) {
    arg0->unk_015c = 1;
  }
  return;
}

typedef struct Unk0bd5f0Ctx {
    s32 unk_0000; /* state word: 20, 22 or 24 seen */
    s32 unk_0004;
    u8 pad_0008[0xf8];
    void *unk_0100; /* passed to Unk0ddeb0_Unk_0ddeb0 */
    u8 pad_0104[0x4];
    void *unk_0108; /* passed to CampStatus_Unk_0dde3c */
    u8 pad_010c[0x8];
    s32 unk_0114;
    s32 unk_0118;
    s32 unk_011c;
    s32 unk_0120;
    u8 pad_0124[0x94];
    u32 unk_01b8;
} Unk0bd5f0Ctx;

/* Object passed to Unk0bd5f0_Unk_0c8510. Kept separate from Unk0bd5f0Ctx: its -110
   write lands at +0x114 where Unk0bd5f0Ctx has it at +0x118. */
typedef struct Unk0bd5f0Obj {
    s32 unk_0000;
    s32 unk_0004;
    u8 pad_0008[0xf8];
    void *unk_0100; /* passed to func_020c72a4 */
    u8 pad_0104[0xc];
    u8 unk_0110;
    u8 pad_0111[0x3];
    s32 unk_0114;
} Unk0bd5f0Obj;

extern Unk0bd5f0SelectObj *data_02176bb4;

/* Returns true only when both func_020537b8 queries (group 0, masks 0x40 and
   0x80) are clear; the second query is skipped when the first is set. */
int Unk0bd5f0_Unk_0c20bc(void)
{
    if (func_020537b8(0, 64) != 0) {
        return 0;
    }
    return func_020537b8(0, 128) == 0;
}

/* Searches ids 111..210 inclusive for an accepted id whose record passes
   Unk09974c_HasFlagsMid. Evidence for the name: the bounded id loop and
   calls to Unk09974c_Unk_099d78, Unk09974c_Unk_0998d8 and HasFlagsMid. */
int Unk0bd5f0_AnyIdWithFlagsMid(void)
{
    u32 id;
    for (id = 111; id <= 210; id++) {
        void *r = Unk09974c_Unk_099d78(id);
        if (Unk09974c_Unk_0998d8(id) != 0 && Unk09974c_HasFlagsMid(r) != 0) {
            return 1;
        }
    }
    return 0;
}

/* Searches ids 111..210 inclusive for an accepted id whose record fails
   Unk09974c_HasFlagsMid. Evidence for the name: the bounded id loop and
   the negated HasFlagsMid result after Unk09974c_Unk_0998d8 accepts the id. */
int Unk0bd5f0_AnyIdWithoutFlagsMid(void)
{
    u32 id;
    for (id = 111; id <= 210; id++) {
        void *r = Unk09974c_Unk_099d78(id);
        if (Unk09974c_Unk_0998d8(id) != 0 && Unk09974c_HasFlagsMid(r) == 0) {
            return 1;
        }
    }
    return 0;
}

/* For a live global context, forwards its unk_0108 object and the four
   caller-supplied arguments to CampStatus_Unk_0dde3c; a null context is a no-op. */
void Unk0bd5f0_Unk_0c7f70(u32 a, u32 b, const u32 *ids, u32 n)
{
    if (data_02176bb4 == 0) {
        return;
    }
    CampStatus_Unk_0dde3c(data_02176bb4->unk_0108, a, b, ids, n);
}

/* For a live global context, sets the first two words to 20 and 22, the
   word at +0x118 to -110, and the words at +0x120 and +0x11c to zero. */
void Unk0bd5f0_Unk_0c7fbc(void)
{
    if (data_02176bb4 == 0) {
        return;
    }
    data_02176bb4->unk_0000 = 20;
    data_02176bb4->unk_0004 = 22;
    data_02176bb4->unk_0118 = -110;
    data_02176bb4->unk_0120 = 0;
    data_02176bb4->unk_011c = 0;
}

/* For a live global context, passes its +0x100 word and +0x114 word plus
   three to Unk0ddeb0_Unk_0ddeb0, followed by constants -2, 0, 12 and 10. */
void Unk0bd5f0_Unk_0c842c(void)
{
    Unk0bd5f0SelectObj *c = data_02176bb4;
    if (c == 0) {
        return;
    }
    Unk0ddeb0_Unk_0ddeb0(c->unk_0100, c->unk_0114 + 3, -2, 0, 12, 10);
}

/* Tests the global context's first word for 22 or 24, returning false for
   a null context. Evidence for the name: the two equality comparisons in this function
   and the state-word writes in Unk0bd5f0_Unk_0c7fbc. */
int Unk0bd5f0_IsState22or24(void)
{
    s32 v;
    if (data_02176bb4 == 0) {
        return 0;
    }
    v = data_02176bb4->unk_0000;
    return v == 22 || v == 24;
}

/* Marks the context object in data_02176bb4 by setting the word at +0x1b8 to 1. */
void Unk0bd5f0_SetCtxUnk1b8(void)
{
    data_02176bb4->unk_01b8 = 1;
}

/* Reads p->unk_0100 and p->unk_0110 and passes them with zero to func_020c72a4,
   then writes unk_0000 = 20, unk_0004 = b and unk_0114 = -110. */
void Unk0bd5f0_Unk_0c8510(Unk0bd5f0Obj *p, s32 b)
{
    func_020c72a4(p->unk_0100, p->unk_0110, 0);
    p->unk_0000 = 20;
    p->unk_0004 = b;
    p->unk_0114 = -110;
}

/* Membership test for the special ids 5, 6, 8 and 22. */
int Unk0bd5f0_IsSpecialId(int id)
{
    if (id == 8 || id == 5 || id == 6 || id == 22) {
        return 1;
    }
    return 0;
}

/* Returns whether the signed byte at offset 0x348 + index in the shared work area is
   non-negative. The explicit u32 arithmetic reproduces the original addressing (See DEC-002). */
int func_020c1968(int idx)
{
    s8 *flags = (s8 *)((u32)Unk02e000_GetWorkArea() + (u32)idx + 0x300);
    return flags[0x48] >= 0;
}

/* Initializes a 352-byte, kind-zero callback descriptor, preserving +8. */
void func_020bd9c4(Unk0bd5f0Descriptor *p)
{
    p->size = 352;
    p->kind = 0;
    p->unk_000c = func_020bf240;
    p->unk_0010 = func_020bda18;
    p->unk_0014 = 0;
    p->unk_0018 = func_020bfddc;
    p->unk_001c = func_020c0c5c;
    p->unk_0020 = func_020c0d48;
}

/* Initializes a 448-byte, kind-three callback descriptor, preserving +8. */
void func_020c2578(Unk0bd5f0Descriptor *p)
{
    p->size = 448;
    p->kind = 3;
    p->unk_000c = func_020c5094;
    p->unk_0010 = func_020c25d0;
    p->unk_0014 = 0;
    p->unk_0018 = func_020c5dc0;
    p->unk_001c = func_020c67a0;
    p->unk_0020 = (void (*)(void *))func_020c6888;
}

/* Uses group 12 and the supplied selector; only indices below table word +12
   are converted and forwarded to obj. The table and obj are borrowed. */
void func_020c72a4(void *obj, u32 selector, u32 index)
{
    u32 *table = func_020445f4(12, selector);
    if (index >= table[3]) return;
    func_02063920();
    func_02061f10(obj, -1, 0, 0, (const void *)func_02063a30(func_0204fed8(table, index)));
}

/* After func_020c7304, pops the byte-sized stack at +0x124, passes the sub-object
   at +0x44 and the popped +0x128 entry to func_020bcfc4, updates the +0x108 object
   and signals value 2. Requires a populated stack. */
void func_020c84c0(Unk0bd5f0SelectObj *o)
{
    func_020c7304(o);
    o->unk_0124--;
    func_020bcfc4(&o->unk_0044, o->unk_0128[o->unk_0124]);
    func_020c72a4(o->unk_0108, o->unk_0110, (u8)(o->unk_0044.unk_0010 + 100));
    Unk0a0ce4_Unk_0a0da4(2);
}

extern void func_02008644(u32 value, void *dest, u32 bytes);
extern void func_020c1cd0(Unk0bd5f0List *obj, const u32 *ids);
extern int func_0209a158(u32 id);
extern void func_02057e18(u32 value);
extern void func_02057df8(void);

/* Collects at most six mapped halfword ids (+0xaa, stride 60), stopping at a
   negative mapping; forwards the populated count and refreshes the owner.
   The collection loop is repeated inline in the next two functions because the
   original inlines it; a shared helper would emit a call and change codegen. */
void func_020c1af4(Unk0bd5f0List *obj)
{
    Unk0bd5f0WorkArea *w = (Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea();
    u32 ids[6];
    u32 i, start, end;
    func_02008644(0, ids, sizeof(ids));
    start = obj->unk_003c.unk_0008;
    end = start + 6;
    for (i = start; i < end; i++) {
        s32 index = w->unk_0348[i];
        if (index < 0) break;
        ids[i - start] = w->unk_0078[index].unk_0032;
    }
    CampStatus_Unk_0dde3c(obj->unk_00b4, 18, 1, ids, i - start);
    func_020c1cd0(obj, ids);
}

/* Refreshes the owner with six zero-initialized slots populated until the first
   negative signed mapping. The borrowed work records use a 60-byte stride. */
void func_020c1c4c(Unk0bd5f0List *obj)
{
    Unk0bd5f0WorkArea *w = (Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea();
    u32 ids[6];
    u32 i, start, end;
    func_02008644(0, ids, sizeof(ids));
    start = obj->unk_003c.unk_0008;
    end = start + 6;
    for (i = start; i < end; i++) {
        s32 index = w->unk_0348[i];
        if (index < 0) break;
        ids[i - start] = w->unk_0078[index].unk_0032;
    }
    func_020c1cd0(obj, ids);
}

/* Forwards up to six mapped ids to the owner's output. A negative mapping
   terminates collection; the count excludes the unused zero-filled slots. */
void func_020c1d88(Unk0bd5f0List *obj)
{
    u32 ids[6];
    u32 i, start, end;
    Unk0bd5f0WorkArea *w;
    func_02008644(0, ids, sizeof(ids));
    start = obj->unk_003c.unk_0008;
    w = (Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea();
    end = start + 6;
    for (i = start; i < end; i++) {
        s32 index = w->unk_0348[i];
        if (index < 0) break;
        ids[i - start] = w->unk_0078[index].unk_0032;
    }
    CampStatus_Unk_0dde3c(obj->unk_00b4, 18, 1, ids, i - start);
}

/* Counts accepted ids in an inclusive signed range. For 111..210 only,
   additionally requires HasFlagsMid; the result wraps to sixteen bits. */
u16 func_020c7b30(s32 first, s32 last)
{
    u16 count = 0;
    if (first == 111 && last == 210) {
        u32 id;
        for (id = 111; id <= 210; id++) {
            void *record = Unk09974c_Unk_099d78(id);
            if (Unk09974c_Unk_0998d8(id) && Unk09974c_HasFlagsMid(record)) count++;
        }
    } else {
        for (; first <= last; first++) {
            if (Unk09974c_Unk_0998d8(first)) count++;
        }
    }
    return count;
}

/* Tests an inclusive unsigned range, using the alternate predicate for exactly
   411..900. Returns on the first accepted id; an empty range returns false. */
int func_020c7bc8(u32 first, u32 last)
{
    if (first == 411 && last == 900) {
        for (; first <= last; first++) {
            if (func_0209a158(first)) return 1;
        }
    } else {
        for (; first <= last; first++) {
            if (Unk09974c_Unk_0998d8(first)) return 1;
        }
    }
    return 0;
}

/* For a live global context, resets helper state and configures two rows on its
   borrowed +0x108 object with the observed coordinates and flags. */
void func_020c83a0(void)
{
    if (data_02176bb4 == 0) return;
    func_02057e18(31);
    func_02057df8();
    Unk0ddeb0_Unk_0ddeb0(data_02176bb4->unk_0108, 1, 152, 0, 25, 10);
    Unk0ddeb0_Unk_0ddeb0(data_02176bb4->unk_0108, 1, 164, 1, 25, 10);
}

extern void func_020bcbc4(u32 kind, Unk0bd5f0InputDescriptor *descriptor);

/* Installs kind 3 with flag bit 1 and slot 1 set to 24, then latches input
   flags into the caller-owned work object. */
void func_020c1f40(Unk0bd5f0Work *obj)
{
    Unk0bd5f0InputDescriptor desc;
    int i;
    for (i = 0; i < 2; i++) desc.flags[i] = 0;
    for (i = 0; i < 16; i++) desc.slots[i] = 0;
    desc.slots[1] = 24;
    desc.flags[0] |= 2;
    func_020bcbc4(3, &desc);
    Unk0bd5f0_Unk_0c2050(obj);
}

extern void func_0205ddb4(void *resource);
extern void func_0205c368(void *resource);
extern void func_02061424(void *resource);
extern void func_020629c4(void *output);
extern void Unk044394_Unk_044534(u32 value);
extern void func_020c1990(s32 index);
extern void func_020c1e18(void *output, const void *record, s32 a, s32 b,
                         u8 slot, u32 c, u32 d);
extern void func_020bcf14(void *obj, u32 count);
extern void Unk0bcef4_Unk_0bcef4(void *obj, u32 a, u32 b, u32 c);
extern void Unk0bcef4_Unk_0bd29c(void *dest, const void *source);
extern void func_020bd1a8(void *dest, const void *source, const u32 *values, u32 flag);
extern s32 func_020c7cdc(void *obj);
extern s32 func_0204ff64(const u32 *table);

/* Releases the kind-0 object's resource slots, clearing each released handle.
   Takes void * because it is stored as the descriptor's void (*)(void *) callback. */
void func_020c0c5c(void *obj)
{
    Unk0bd5f0List *p = obj;
    int i;
    if (p->unk_0010) { func_0205ddb4(p->unk_0010); p->unk_0010 = 0; }
    if (p->unk_0014) { func_0205c368(p->unk_0014); p->unk_0014 = 0; }
    func_020629c4(p->unk_0144);
    if (p->unk_0144) p->unk_0144 = 0;
    func_020629c4(p->unk_0138);
    if (p->unk_0138) p->unk_0138 = 0;
    for (i = 0; i < 2; i++) { func_02061424(p->unk_0018[i]); p->unk_0018[i] = 0; }
    func_020629c4(p->unk_00ac);
    if (p->unk_00ac) p->unk_00ac = 0;
    func_020629c4(p->unk_00b4);
    if (p->unk_00b4) p->unk_00b4 = 0;
    func_020629c4(p->unk_00b0);
    if (p->unk_00b0) p->unk_00b0 = 0;
    data_02176bb0 = 0;
}

/* Releases the kind-3 object's resource slots after signaling 30.
   Takes void * because it is stored as the descriptor's void (*)(void *) callback. */
void func_020c67a0(void *obj)
{
    Unk0bd5f0SelectObj *p = obj;
    int i;
    Unk044394_Unk_044534(30);
    if (p->unk_003c) { func_0205ddb4(p->unk_003c); p->unk_003c = 0; }
    if (p->unk_0040) { func_0205c368(p->unk_0040); p->unk_0040 = 0; }
    func_02061424(p->unk_0188); p->unk_0188 = 0;
    for (i = 0; i < 2; i++) { func_02061424(p->unk_018c[i]); p->unk_018c[i] = 0; }
    func_02061424(p->unk_019c); p->unk_019c = 0;
    func_020629c4(p->unk_0100); if (p->unk_0100) p->unk_0100 = 0;
    func_020629c4(p->unk_0104); if (p->unk_0104) p->unk_0104 = 0;
    func_020629c4(p->unk_0108); if (p->unk_0108) p->unk_0108 = 0;
    func_020629c4(p->unk_010c); if (p->unk_010c) p->unk_010c = 0;
}

/* Dispatches a signed mapping for kind 37; negative mappings clear via the helper.
   Mode 25 uses the 1-based +0x20 selection (0 means none), mode 26 the +0x3c one. */
void func_020c1fb0(Unk0bd5f0List *p)
{
    s32 index;
    Unk0bd5f0WorkArea *w;
    if (p->unk_000c != 37) return;
    if (p->unk_0008 == 25) {
        index = p->unk_0020.unk_0010;
        if (index == 0) { func_020c1990(-1); return; }
        /* index is 1-based; offsetting the base keeps the -1 in the load offset. */
        w = (Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea();
        index = (w->unk_0354 - 1)[index];
        if (index >= 0) func_020c1990(index);
        else Unk0bd5f0_Unk_0c1ad8();
    } else if (p->unk_0008 == 26) {
        index = p->unk_003c.unk_0010;
        /* u32 arithmetic on the typed map's address keeps the original index + base
           add order; plain indexing emits base + index (See DEC-002). */
        if (*(s8 *)((u32)((Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea())->unk_0348 + (u32)index) >= 0)
            func_020c1990(*(s8 *)((u32)((Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea())->unk_0348 + (u32)index));
        else Unk0bd5f0_Unk_0c1ad8();
    }
}

/* Submits the base record and three valid mapped records, then marks output +64. */
void func_020c1b94(Unk0bd5f0List *p)
{
    Unk0bd5f0WorkArea *w = (Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea();
    u32 i;
    func_020c1e18(p->unk_0138, w->unk_0012, w->unk_001c, w->unk_001e, 0, p->unk_013c, p->unk_0140);
    for (i = 0; i < 3; i++) {
        s32 index = w->unk_0354[i];
        if (index >= 0) {
            func_020c1e18(p->unk_0138, w->unk_0078[index].unk_0006, w->unk_0078[index].unk_001a,
                          w->unk_0078[index].unk_001c, (u8)(i + 1), p->unk_013c, p->unk_0140);
        }
    }
    p->unk_0138->unk_0040 = 2;
}

/* Refreshes six borrowed ids from matching 60-byte records and marks output +64. */
void func_020c1cd0(Unk0bd5f0List *p, const u32 *ids)
{
    Unk0bd5f0WorkArea *w = (Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea();
    u32 i;
    for (i = 0; i < 6; i++) {
        if (ids[i] != 0) {
            u8 j;
            for (j = 0; j < w->unk_0357; j++) {
                if (w->unk_0078[j].unk_0032 == ids[i]) {
                    func_020c1e18(p->unk_0144, w->unk_0078[j].unk_0006, w->unk_0078[j].unk_001a,
                                  w->unk_0078[j].unk_001c, (u8)i, p->unk_0148, p->unk_014c);
                    break;
                }
            }
        }
    }
    p->unk_0144->unk_0040 = 2;
}

/* Converts the base text and three mapped ids, substituting an empty halfword. */
void func_020c1414(Unk0bd5f0List *p, void *output)
{
    u16 *blank;
    Unk0bd5f0WorkArea *w = (Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea();
    u32 *table = func_020445f4(18, 1);
    u32 text, i;
    func_02063920();
    text = func_02063a30(w->unk_0048);
    u16 empty[1] = {0};
    blank = empty;
    for (i = 0; i < 3; i++) {
        s32 index = w->unk_0354[i];
        if (index >= 0) text = func_02063a30(func_0204fed8(table, w->unk_0078[index].unk_0032));
        else text = func_02063a30(blank);
    }
    func_02061f10(output, -1, 0, 0, (const void *)text);
    func_020c1b94(p);
}

/* Recounts valid mappings and refreshes the six visible ids; mappings must be readable.
   The id collection loop is repeated inline (as in func_020c1af4) because the
   original inlines it; a shared helper would emit a call and change codegen. */
void func_020c1770(Unk0bd5f0List *p)
{
    Unk0bd5f0WorkArea *w = (Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea();
    s32 j;
    u32 ids[6], i, start, end;
    p->unk_0060 = 0;
    for (j = 0; j < w->unk_0357; j++) if (w->unk_0348[j] >= 0) p->unk_0060++;
    func_020bcf14(&p->unk_0020, 4);
    Unk0bcef4_Unk_0bcef4(&p->unk_003c, 6, w->unk_0357, 0);
    func_02008644(0, ids, sizeof(ids));
    start = p->unk_003c.unk_0008;
    end = start + 6;
    for (i = start; i < end; i++) {
        s32 index = w->unk_0348[i];
        if (index < 0) break;
        ids[i - start] = w->unk_0078[index].unk_0032;
    }
    CampStatus_Unk_0dde3c(p->unk_00b4, 18, 1, ids, i - start);
    func_020c1cd0(p, ids);
}

/* Rebuilds selection rows and text, then initializes state 20 toward state 24. */
void func_020c7304(Unk0bd5f0SelectObj *p)
{
    s32 override = func_020c7cdc(p);
    s32 count = func_0204ff64(func_020445f4(12, p->unk_0110)) - 99;
    u32 rows[8], i;
    if (override > 0) count = override;
    Unk0bcef4_Unk_0bcef4(&p->unk_0044, count, count, 1);
    Unk0bcef4_Unk_0bd29c(p->unk_0060, &p->unk_0044);
    func_020bd1a8(p->unk_0060, &p->unk_0044, p->unk_00c0, 1);
    func_020c72a4(p->unk_0100, p->unk_0110, 0);
    for (i = 0; i < 8; i++) {
        if (p->unk_00e0[i] == 0) rows[i] = 10;
        else rows[i] = i + 1;
    }
    CampStatus_Unk_0dde3c(p->unk_0104, 12, p->unk_0110, rows, count);
    if (p->unk_00e0[p->unk_0044.unk_0010] == 0) func_020c72a4(p->unk_0108, p->unk_0110, 10);
    else func_020c72a4(p->unk_0108, p->unk_0110, (u8)(p->unk_0044.unk_0010 + 100));
    p->unk_0000 = 20;
    p->unk_0004 = 24;
    p->unk_0118 = -110;
    p->unk_0114 = -110;
    p->unk_0120 = 0;
    p->unk_011c = 0;
}

extern const u32 data_02150558[], data_0215055c[];
extern const u16 data_02150560[], data_02150564[], data_02150568[], data_0215056c[];
extern void func_020a9e14(u32 group, const u32 *data);
extern void func_02057df8(void);
extern void func_02058f10(u32 group, u32 id, u32 x, u32 y, u32 width, u32 a, u32 b);
extern void func_020aa078(u32 output, u32 group, u32 x, u32 y, u32 a, u32 b, u32 color, const u16 *format, s32 value);

/* Formats four signed values in a borrowed output's row; record holds two
   signed halfwords, slot selects a ten-unit row, and c/d select threshold colors. */
void func_020c1e18(void *output, const void *record, s32 a, s32 b, u8 slot, u32 c, u32 d)
{
    s32 first = ((const s16 *)record)[0];
    s32 second = ((const s16 *)record)[1];
    u32 color = c;
    if (a < first / 5) color = d;
    func_020aa078(*(u32 *)output, 2, 2, slot * 10 + 1, 0, 3, color, data_02150560, a);
    func_020aa078(*(u32 *)output, 2, 18, slot * 10 + 3, 0, 3, c, data_02150564, first);
    func_020aa078(*(u32 *)output, 2, 34, slot * 10 + 1, 0, 3, c, data_02150568, b);
    func_020aa078(*(u32 *)output, 2, 50, slot * 10 + 3, 0, 3, c, data_0215056c, second);
}

/* Draws two positive-value bars using the borrowed pair of signed maxima.
   Width derives from a 12-bit fixed-point ratio; slot uses thirteen-unit rows. */
void func_020c14c0(s32 a, s32 b, const s16 *maximum, u32 x, u8 slot)
{
    func_020a9e14(2, data_02150558);
    func_02057df8();
    if (a > 0) {
        s32 first = maximum[0];
        u8 width = (114688 / ((first << 12) / a)) % 29;
        u32 id;
        if (a < first / 5) id = 7433;
        else id = 7431;
        if (width == 0) width = 1;
        func_02058f10(2, id, x, slot * 13, width, 2, 10);
    }
    if (b > 0) {
        u8 width = (114688 / ((maximum[1] << 12) / b)) % 29;
        if (width == 0) width = 1;
        func_02058f10(2, 7432, x, slot * 13, width, 2, 10);
    }
}

/* Draws two positive-value bars using the borrowed pair of signed maxima.
   Width derives from a 12-bit fixed-point ratio; slot uses thirteen-unit rows. */
void func_020c1618(s32 a, s32 b, const s16 *maximum, u32 x, u8 slot)
{
    func_020a9e14(2, data_0215055c);
    func_02057df8();
    if (a > 0) {
        s32 first = maximum[0];
        u8 width = (114688 / ((first << 12) / a)) % 29;
        u32 id;
        if (a < first / 5) id = 7452;
        else id = 7450;
        if (width == 0) width = 1;
        func_02058f10(2, id, x, slot * 13, width, 2, 10);
    }
    if (b > 0) {
        u8 width = (114688 / ((maximum[1] << 12) / b)) % 29;
        if (width == 0) width = 1;
        func_02058f10(2, 7451, x, slot * 13, width, 2, 10);
    }
}

extern void func_020086a0(u32 value, void *destination, u32 size);

u32 func_020c760c(s32 first, s32 last, s32 skip, u32 *ids, u32 *flags);

/* Rebuilds range-backed selection rows, optionally refreshing the secondary output.
   Borrows a live kind-3 object; inclusive range bounds use the existing id helpers. */
void func_020c7428(Unk0bd5f0SelectObj *p, u32 first, u32 last, u32 mode, u32 secondary)
{
    u16 count;
    func_02008644(0, p->unk_0148, sizeof(p->unk_0148));
    count = func_020c7b30(first, last);
    if (count != 0) {
        u32 populated = func_020c760c(first, last, mode, p->unk_0148, p->unk_00c0);
        CampStatus_Unk_0dde3c(p->unk_0104, 6, 0, p->unk_0148, populated);
        if (secondary) CampStatus_Unk_0dde3c(p->unk_0108, 7, 0, p->unk_0148, 1);
    } else {
        u16 empty[1] = {0};
        func_02061f10(p->unk_0104, -1, 0, 0, empty);
        if (secondary) func_02061f10(p->unk_0108, -1, 0, 0, empty);
    }
    Unk0bcef4_Unk_0bcef4(&p->unk_0044, 8, count, 1);
    Unk0bcef4_Unk_0bd29c(p->unk_0060, &p->unk_0044);
    func_020bd1a8(p->unk_0060, &p->unk_0044, p->unk_00c0, 1);
    data_02176bb4->unk_0000 = 20;
    data_02176bb4->unk_0004 = 24;
    data_02176bb4->unk_0118 = -110;
    data_02176bb4->unk_0120 = 0;
    data_02176bb4->unk_011c = 0;
}

/* Selects one of four inclusive 50-id ranges for the live global context.
   Empty ranges mark all rows unavailable, then start the state-22 transition. */
void func_020c8210(u32 range)
{
    data_02176bb4->unk_017c = range;
    switch (range) {
    case 0:
        func_020c7428(data_02176bb4, 211, 260, 0, 0);
        if (func_020c7b30(211, 260) == 0) func_020086a0(1, data_02176bb4->unk_00c0, 32);
        break;
    case 1:
        func_020c7428(data_02176bb4, 261, 310, 0, 0);
        if (func_020c7b30(261, 310) == 0) func_020086a0(1, data_02176bb4->unk_00c0, 32);
        break;
    case 2:
        func_020c7428(data_02176bb4, 311, 360, 0, 0);
        if (func_020c7b30(311, 360) == 0) func_020086a0(1, data_02176bb4->unk_00c0, 32);
        break;
    case 3:
        func_020c7428(data_02176bb4, 361, 410, 0, 0);
        if (func_020c7b30(361, 410) == 0) func_020086a0(1, data_02176bb4->unk_00c0, 32);
        break;
    }
    data_02176bb4->unk_0000 = 22;
    data_02176bb4->unk_0118 = 0;
    data_02176bb4->unk_0120 = 0x3f800000;
    data_02176bb4->unk_011c = 10;
}

/* Only the flag word at +0x24 is observed in the id metadata lookup. */
typedef struct Unk0bd5f0IdInfo {
    u8 pad_0000[0x24];
    u32 unk_0024;
} Unk0bd5f0IdInfo;
extern Unk0bd5f0IdInfo *func_020cb1a0(u32 id);
extern s32 Unk0f90dc_Unk_0f90dc(s32 index, u32 id);

/* Displays caller-owned ids; rows remain available only for kinds 1/3
   accepted by the index/id helper while flag is clear. A null global context is a no-op; zero count clears the output. */
void func_020c8008(s32 index, const u32 *ids, s32 count, s32 flag)
{
    if (data_02176bb4 == 0) return;
    func_02008644(0, data_02176bb4->unk_0148, 32);
    data_02176bb4->unk_017e = index;
    if (count == 0) {
        func_020086a0(1, data_02176bb4->unk_00c0, 32);
        Unk0bcef4_Unk_0bcef4(&data_02176bb4->unk_0044, 6, 1, 1);
        Unk0bcef4_Unk_0bd29c(data_02176bb4->unk_0060, &data_02176bb4->unk_0044);
        func_020bd1a8(data_02176bb4->unk_0060, &data_02176bb4->unk_0044, data_02176bb4->unk_00c0, 1);
        u16 empty[1] = {0};
        func_02061f10(data_02176bb4->unk_0104, -1, 0, 0, empty);
    } else {
        s32 i;
        func_020445f4(10, 0);
        func_020086a0(1, data_02176bb4->unk_00c0, 32);
        for (i = 0; i < count; i++) {
            Unk0bd5f0IdInfo *info;
            data_02176bb4->unk_0148[i] = ids[i];
            info = func_020cb1a0(ids[i]);
            if (!flag && info) {
                u32 kind = (info->unk_0024 << 21) >> 30;
                if (kind == 1 || kind == 3) {
                    if (Unk0f90dc_Unk_0f90dc(index, ids[i])) continue;
                }
            }
            data_02176bb4->unk_00c0[i] = 0;
        }
        Unk0bcef4_Unk_0bcef4(&data_02176bb4->unk_0044, 6, count, 1);
        Unk0bcef4_Unk_0bd29c(data_02176bb4->unk_0060, &data_02176bb4->unk_0044);
        func_020bd1a8(data_02176bb4->unk_0060, &data_02176bb4->unk_0044, data_02176bb4->unk_00c0, 1);
        CampStatus_Unk_0dde3c(data_02176bb4->unk_0104, 10, 0, ids, count);
    }
    data_02176bb4->unk_0000 = 22;
}

extern s32 Unk0e651c_Unk_0e666c(u32 id);
extern s32 Unk06a224_GetUnk00(void);
extern void Unk06a224_Unk_06a224(void);

/* Initializes eight availability words in each bank, then clears rows whose
   selector-specific prerequisites fail. Returns the special row count for selector 16. */
s32 func_020c7cdc(void *obj)
{
    s32 count = 0;
    Unk0bd5f0WorkArea *w;
    Unk0bd5f0SelectObj *p = obj;
    w = (Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea();
    func_020086a0(1, p->unk_00c0, 32);
    func_020086a0(1, p->unk_00e0, 32);
    switch (p->unk_0110) {
    case 0: break;
    case 1:
        if (!Unk0e651c_Unk_0e666c(0x704)) p->unk_00e0[3] = p->unk_00c0[3] = 0;
        if (!Unk0e651c_Unk_0e666c(0x706)) p->unk_00e0[5] = p->unk_00c0[5] = 0;
        if (!Unk0e651c_Unk_0e666c(0x705)) p->unk_00e0[6] = p->unk_00c0[6] = 0;
        if (!Unk0e651c_Unk_0e666c(0x751)) p->unk_00e0[7] = p->unk_00c0[7] = 0;
        break;
    case 2:
        if (!func_020c7bc8(51, 110)) p->unk_00c0[0] = 0;
        if (!Unk0e651c_Unk_0e666c(0x702)) p->unk_00e0[1] = p->unk_00c0[1] = 0;
        if (!func_020c7bc8(1341, 1460)) p->unk_00c0[2] = 0;
        break;
    case 4:
        if (!func_020c7bc8(901, 1120)) p->unk_00c0[0] = 0;
        if (!func_020c7bc8(1121, 1340)) p->unk_00c0[1] = 0;
        break;
    case 14:
        if (!Unk0e651c_Unk_0e666c(0x705)) p->unk_00e0[0] = p->unk_00c0[0] = 0;
        if (!Unk0e651c_Unk_0e666c(0x706)) {
            p->unk_00e0[2] = p->unk_00c0[2] = 0;
            break;
        }
        if (!func_020c7bc8(411, 900)) p->unk_00c0[2] = 0;
        break;
    case 10: {
        s32 i;
        for (i = 0; i < w->unk_0357; i++) if (w->unk_0348[i] >= 0) break;
        if (i == w->unk_0357) {
            p->unk_00c0[0] = 0;
            p->unk_00c0[1] = 0;
            p->unk_00c0[2] = 0;
        }
        break;
    }
    case 16: {
        s32 value;
        count = 2;
        value = Unk06a224_GetUnk00();
        Unk06a224_Unk_06a224();
        if (!value && p->unk_00c0[1]) p->unk_00c0[1] = 0;
        break;
    }
    case 24:
        if (!Unk0bd5f0_AnyIdWithFlagsMid()) p->unk_00c0[1] = 0;
        if (!Unk0bd5f0_AnyIdWithoutFlagsMid()) p->unk_00c0[2] = 0;
        break;
    }
    return count;
}

/* One sortable row built by func_020c760c: an id and its per-category sort key. */
typedef struct Unk0bd5f0SortRow {
    u16 id;
    u16 key;
} Unk0bd5f0SortRow;

/* Lookup records returned by the Unk09974c id helpers; only the id and the
   sort-key fields read here are named. */
typedef struct Unk0bd5f0RecC60 {
    u16 id;
    u8 unk_0002; /* Kind discriminator. Kinds 3 and 4 use the lookup helper. */
    u8 pad_0003;
    u32 unk_0004; /* Bits 10..19 hold the id for other kinds. */
    u8 pad_0008[0x3e];
    u16 unk_0046 : 14; /* sort key; upper 2 bits unused here */
    u16 unk_0046_hi : 2;
} Unk0bd5f0RecC60;

typedef struct Unk0bd5f0RecBfc {
    u16 id;
    u8 pad_0002[0x2];
    u8 unk_0004;
} Unk0bd5f0RecBfc;

typedef struct Unk0bd5f0RecD14 {
    u8 pad_0000[0x20];
    u16 id;
    u8 pad_0022[0xc];
    u8 unk_002e;
} Unk0bd5f0RecD14;

typedef struct Unk0bd5f0RecD78 {
    u16 id;
    u8 pad_0002[0x4];
    u16 unk_0006 : 8; /* sort key; upper byte unused here */
    u16 unk_0006_hi : 8;
} Unk0bd5f0RecD78;

typedef struct Unk0bd5f0RecHalf4 {
    u16 id;
    u8 pad_0002[0x2];
    u16 unk_0004;
} Unk0bd5f0RecHalf4;

typedef struct Unk0bd5f0RecE68f0 {
    u16 id;
    u8 pad_0002[0x6];
    u16 unk_0008;
} Unk0bd5f0RecE68f0;

/* Four ids, one per 50-id range starting at 211, that the ranged pass rejects. */
typedef struct Unk0bd5f0RangeIds {
    u16 unk_0000[4];
} Unk0bd5f0RangeIds;

void *func_02052fe0(u32 size);
void func_020516d0(void *obj);
void func_02008848(void *dest, u32 value, u32 bytes);
void func_02013c68(void *items, u32 count, u32 stride, int (*compare)(u16 *, u16 *));
Unk0bd5f0RangeIds *Unk02e000_Thunk_0202e788(void);
extern int func_0209a158(u32 id);
Unk0bd5f0RecC60 *Unk09974c_Unk_099c60(s32 id);
Unk0bd5f0RecBfc *Unk09974c_Unk_099bfc(s32 id);
Unk0bd5f0RecD14 *Unk09974c_Unk_099d14(s32 id);
Unk0bd5f0RecHalf4 *Unk09974c_Unk_099ddc(s32 id);
Unk0bd5f0RecHalf4 *Unk09974c_Unk_099e40(s32 id);
Unk0bd5f0RecE68f0 *func_020e68f0(u16 id);
int Unk09974c_Unk_099ea4(u32 id);
int Unk09974c_Unk_09a0c0(u32 id);
int Unk09974c_Unk_09a090(u32 id);

/* Collects every listed id in [first, last] into a temporary row array keyed by a
   per-category field, sorts it (Unk0bd5f0_Unk_0c75a8 for the 411..900 range, else
   Unk0bd5f0_Unk_0c7588), then skips `skip` rows and copies up to 8 ids to `ids`,
   clearing `flags[k]` (preset to 1) for rows the availability checks reject.
   Returns the number of ids written. Both output arrays borrow eight writable
   words; skip is a nonnegative row count and the inclusive id range must be
   one supported by the category lookups below. */
u32 func_020c760c(s32 first, s32 last, s32 skip, u32 *ids, u32 *flags)
{
    Unk0bd5f0SortRow *rows;
    u32 n;
    u16 skipped;
    Unk0bd5f0RangeIds *taken;
    s32 i;
    u32 j;
    u16 out;
    u32 size;

    func_020086a0(1, flags, 32);
    /* The inclusive id loop can visit last - first + 1 rows, so this allocation
       is one row short at the upper bound. That is the original behaviour; the
       candidate must keep it to stay instruction-identical. */
    size = (last - first) * 4;
    rows = func_02052fe0(size);
    func_02008848(rows, 0, size);
    out = 0;
    skipped = 0;
    taken = Unk02e000_Thunk_0202e788();
    n = 0;
    for (i = first; i <= last; i++) {
        if (!((i >= 411 && i <= 900 && func_0209a158(i) != 0) || Unk09974c_Unk_0998d8(i) != 0))
            continue;
        if (ids == 0) continue;
        if (i >= 211 && i <= 410) {
            Unk0bd5f0RecC60 *r = Unk09974c_Unk_099c60(i);
            rows[n].id = r->id;
            rows[n].key = r->unk_0046;
            n++;
        } else if (i >= 1341 && i <= 1460) {
            Unk0bd5f0RecBfc *r = Unk09974c_Unk_099bfc(i);
            rows[n].id = r->id;
            rows[n].key = r->unk_0004;
            n++;
        } else if (i >= 51 && i <= 110) {
            Unk0bd5f0RecD14 *r = Unk09974c_Unk_099d14(i);
            rows[n].id = r->id;
            rows[n].key = r->unk_002e;
            n++;
        } else if (i >= 901 && i <= 1120) {
            Unk0bd5f0RecHalf4 *r = Unk09974c_Unk_099ddc(i);
            rows[n].id = r->id;
            rows[n].key = r->unk_0004;
            n++;
        } else if (i >= 1121 && i <= 1340) {
            Unk0bd5f0RecHalf4 *r = Unk09974c_Unk_099e40(i);
            rows[n].id = r->id;
            rows[n].key = r->unk_0004;
            n++;
        } else if (i >= 111 && i <= 210) {
            Unk0bd5f0RecD78 *r = Unk09974c_Unk_099d78(i);
            if (Unk09974c_HasFlagsMid(r) != 0) {
                rows[n].id = r->id;
                rows[n].key = r->unk_0006;
                n++;
            }
        } else if (i >= 411 && i <= 900) {
            Unk0bd5f0RecE68f0 *r = func_020e68f0(i);
            rows[n].id = r->id;
            rows[n].key = r->unk_0008;
            n++;
        }
    }
    if (first >= 411 && last <= 900)
        func_02013c68(rows, n, 4, Unk0bd5f0_Unk_0c75a8);
    else
        func_02013c68(rows, n, 4, Unk0bd5f0_Unk_0c7588);
    for (j = 0; j < n; j++) {
        if (skipped >= skip) {
            u32 id;
            ids[out] = rows[j].id;
            id = rows[j].id;
            if (id >= 211 && id <= 260) {
                if (taken->unk_0000[0] == id) flags[out] = 0;
                if (Unk09974c_Unk_099ea4(rows[j].id) == 0) flags[out] = 0;
            } else if (id >= 261 && id <= 310) {
                if (taken->unk_0000[1] == id) flags[out] = 0;
                if (Unk09974c_Unk_099ea4(rows[j].id) == 0) flags[out] = 0;
            } else if (id >= 311 && id <= 360) {
                if (taken->unk_0000[2] == id) flags[out] = 0;
                if (Unk09974c_Unk_099ea4(rows[j].id) == 0) flags[out] = 0;
            } else if (id >= 361 && id <= 410) {
                if (taken->unk_0000[3] == id) flags[out] = 0;
                if (Unk09974c_Unk_099ea4(rows[j].id) == 0) flags[out] = 0;
            } else if (id >= 411 && id <= 900) {
                if (Unk09974c_Unk_0998d8(id) == 0) flags[out] = 0;
            } else if (Unk09974c_Unk_09a0c0(id) == 0 || Unk09974c_Unk_09a090(rows[j].id) == 0) {
                flags[out] = 0;
            }
            if (++out < 8) continue;
            break;
        } else {
            skipped++;
        }
    }
    func_020516d0(rows);
    return out;
}

/* Shared helpers for the kind-3 select-screen message callback. */
/* Incoming slots are readable even when their mask bit is clear. */
typedef struct MsgParams { u8 mask[2]; u8 pad[2]; u32 value[16]; } MsgParams;
typedef struct Msg { u32 kind; MsgParams params; } Msg;
static inline int getParam(const MsgParams *p, int bit, u32 *out)
{
    u32 value;
    if (!p) return 0;
    value = p->value[bit];
    return (p->mask[bit / 8] & (1 << (bit % 8))) ? (*out = value, 1) : 0;
}
static inline void clearDesc(Unk0bd5f0InputDescriptor *d)
{
    int i;
    for (i = 0; i < 2; i++) d->flags[i] = 0;
    for (i = 0; i < 16; i++) d->slots[i] = 0;
}
static inline void setDesc(Unk0bd5f0InputDescriptor *d, int bit, u32 value)
{
    d->slots[bit] = value;
    d->flags[bit / 8] |= 1 << (bit % 8);
}
void Unk02cad4_GetUnk00(void);
void func_020525cc(u32 value);
void func_020e7f44(u32 a, u32 b, u32 c, u32 d);
void Unk0bc1a8_SetFlag1Inv(void *obj, u32 value);
void Unk0bc1a8_Unk_0bc504(void *obj, u32 value);
void Unk0bc1a8_Unk_0bc928(u32 a, u32 b, Unk0bd5f0InputDescriptor *params);
u32 Unk09974c_Unk_099cc4(void *record);
void func_0204faf0(u32 slot, u32 value);
static inline void restoreRow(Unk0bd5f0SelectObj *p)
{
    func_020bcfc4(&p->unk_0044, p->unk_0128[--p->unk_0124]);
}
static inline void refreshRows(Unk0bd5f0SelectObj *p)
{
    Unk0bcef4_Unk_0bd29c(p->unk_0060, &p->unk_0044);
    func_020bd1a8(p->unk_0060, &p->unk_0044, p->unk_00c0, 1);
}
void func_020bc9f4(u32 kind, Unk0bd5f0InputDescriptor *d);
s32 func_02052728(void);

/* Descriptor +0x20 message callback; masks guard optional incoming values.
   The borrowed screen and message remain live throughout synchronous dispatch. */
void func_020c6888(void *obj, const void *input)
{
    const Msg *message = input;
    Unk0bd5f0SelectObj *p = obj;
    Unk0bd5f0InputDescriptor desc;
    const MsgParams *params;
    u32 value;
    clearDesc(&desc);
    params = &message->params;
    switch (message->kind) {
    case 0:
        p->unk_0000 = 22;
        if (getParam(params, 3, &value) && value == 1) return;
        Unk02cad4_GetUnk00();
        return;
    case 3:
        if (p->unk_0184) p->unk_0184 = 0;
        if (getParam(params, 0, &value) && p->unk_0000 == 22 && value == 11) {
            func_020c7304(p);
            func_020525cc(0);
            p->unk_0000 = 20; p->unk_0004 = 24;
            p->unk_0118 = -110; p->unk_0114 = -110;
            p->unk_0120 = 0; p->unk_011c = 0;
            func_020e7f44(0, 0, 9, 12);
            restoreRow(p);
            func_020c72a4(p->unk_0108, p->unk_0110, (u8)(p->unk_0044.unk_0010 + 100));
        } else if (p->unk_0000 == 9) p->unk_0000 = 10;
        else if (p->unk_0000 == 13) p->unk_0000 = 14;
        else if (p->unk_0000 == 17) p->unk_0000 = 18;
        else if (p->unk_0000 == 6) {
            func_020525cc(0);
            if (p->unk_0110 == 21) p->unk_0110 = 14;
            else p->unk_0110 = 18;
            func_020c7304(p);
            restoreRow(p);
            func_020c72a4(p->unk_0108, p->unk_0110, (u8)(p->unk_0044.unk_0010 + 100));
            func_020e7f44(0, 0, 9, 12);
        } else if (p->unk_0000 == 4) {
            p->unk_0000 = 24;
            p->unk_0124--;
            refreshRows(p);
        } else p->unk_0000 = 24;
        if (!getParam(params, 3, &value)) return;
        if (value == 9) {
            if (p->unk_0110 == 3) {
                refreshRows(p); restoreRow(p);
                func_020e7f44(0, 0, 9, 12);
                setDesc(&desc, 1, 1); func_020bcbc4(3, &desc);
            } else if (p->unk_0110 == 9) {
                if (p->unk_0008 == 0) {
                    p->unk_0110 = 1; func_020c7304(p); restoreRow(p);
                    func_020c72a4(p->unk_0108, p->unk_0110, (u8)(p->unk_0044.unk_0010 + 100));
                    func_020e7f44(0, 14, 9, 12);
                    setDesc(&desc, 1, 1); func_020bcbc4(3, &desc);
                } else if (p->unk_0008 == 1) {
                    p->unk_0008 = 0; refreshRows(p); restoreRow(p);
                    func_020e7f44(0, 0, 9, 12);
                    if (p->unk_0118 == -110) {
                        p->unk_0114 = 0; p->unk_0118 = 0;
                        p->unk_011c = 20; p->unk_0120 = 0x3f800000;
                    }
                    if (p->unk_017e < 0) setDesc(&desc, 1, 1);
                    else { setDesc(&desc, 1, 2); setDesc(&desc, 7, p->unk_017e); }
                    func_020bcbc4(3, &desc);
                }
            } else if (p->unk_0110 == 25) {
                p->unk_0110 = 24; func_020c7304(p); restoreRow(p);
                func_020c72a4(p->unk_0108, p->unk_0110, (u8)(p->unk_0044.unk_0010 + 100));
                Unk0bd5f0_Unk_0c20f0(); func_020e7f44(0, 0, 9, 12);
            }
        } else if (value == 10) {
            if (p->unk_0110 != 3) return;
            func_02008644(0, p->unk_0148, 32);
            { s32 count = func_020c7b30(51, 110);
              if (count) {
                u32 n = func_020c760c(51, 110, 0, p->unk_0148, p->unk_00c0);
                CampStatus_Unk_0dde3c(p->unk_0104, 6, 0, p->unk_0148, n);
                CampStatus_Unk_0dde3c(p->unk_0108, 7, 0, p->unk_0148, 1);
                Unk0bcef4_Unk_0bcef4(&p->unk_0044, 8, count, 1);
                refreshRows(p); p->unk_0124--;
              } else { p->unk_0110 = 2; func_020c84c0(p); }
            }
            func_020e7f44(0, 0, 9, 12);
            setDesc(&desc, 1, 1); func_020bcbc4(3, &desc);
        } else if (value == 12) {
            if (p->unk_0110 == 25) {
                Unk0bd5f0RecC60 *record;
                setDesc(&desc, 1, 18);
                setDesc(&desc, 7, p->unk_0148[p->unk_0044.unk_0010 - p->unk_0044.unk_0008]);
                func_020bcbc4(3, &desc);
                record = Unk09974c_Unk_099c60(p->unk_0148[p->unk_0044.unk_0010 - p->unk_0044.unk_0008]);
                if (record->unk_0002 == 3 || record->unk_0002 == 4) func_0204faf0(1, Unk09974c_Unk_099cc4(record));
                else func_0204faf0(1, (record->unk_0004 << 12) >> 22);
                CampStatus_Unk_0dde3c(p->unk_0108, 7, 0, &p->unk_0148[p->unk_0044.unk_0010 - p->unk_0044.unk_0008], 1);
                func_020e7f44(0, 8, 9, 12);
            } else {
                s32 i;
                for (i = 0; i < p->unk_0044.unk_0004; i++) {
                    if (p->unk_00c0[i] && p->unk_0044.unk_0010 - p->unk_0044.unk_0008 == 0) {
                        func_020bcfc4(&p->unk_0044, i); break;
                    }
                }
                func_0204faf0(10, p->unk_0148[p->unk_0044.unk_0010 - p->unk_0044.unk_0008]);
                CampStatus_Unk_0dde3c(p->unk_0108, 10, 1, &p->unk_0148[p->unk_0044.unk_0010 - p->unk_0044.unk_0008], 1);
                func_020e7f44(0, 0, 9, 12);
                return;
            }
        }
        return;
    case 2:
        if (getParam(params, 2, &value) && value == 1) Unk0bc1a8_SetFlag1Inv(p, 0);
        if (getParam(params, 3, &value) && value == 2) {
            p->unk_0004 = p->unk_0000 == 6 ? 6 : 22;
            p->unk_0000 = 20;
        } else if (p->unk_0000) p->unk_0000 = 22;
        return;
    case 1: Unk0bc1a8_Unk_0bc504(p, 0); return;
    case 4:
        if (!getParam(params, 7, &value)) return;
        if (value == 1) {
            p->unk_0000 = 20; p->unk_0004 = 22;
            p->unk_0118 = -110; p->unk_0114 = -110;
            p->unk_0120 = 0; p->unk_011c = 0;
        } else if (value == 2) {
            p->unk_0000 = 20; p->unk_0004 = 24;
            p->unk_0118 = -110; p->unk_0114 = -110;
            p->unk_0120 = 0; p->unk_011c = 0;
        } else if (value == 3) {
            Unk0bd5f0InputDescriptor next;
            p->unk_016c = 1; func_020525cc(0);
            p->unk_0110 = 21; func_020e7f44(6, 8, 0, 12);
            clearDesc(&next); setDesc(&next, 3, 3);
            Unk0bc1a8_Unk_0bc928(6, 2, &next);
            Unk0bd5f0_Unk_0c8510((Unk0bd5f0Obj *)p, 22);
        } else if (value == 4) p->unk_0170 = 1;
        else if (value == 5) { p->unk_0174 = 1; p->unk_0178 = 1; }
        else if (value == 6) p->unk_0174 = 1;
        return;
    }
}
