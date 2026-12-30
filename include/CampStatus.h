/*
 * include/CampStatus.h: shared types, data and prototypes for src/CampStatus.c.
 * All declarations live here so the implementation file stays focused on the
 * matched function bodies (see docs/functions/campstatus.md).
 */
#ifndef INCLUDE_CAMPSTATUS_H
#define INCLUDE_CAMPSTATUS_H

typedef unsigned int u32; typedef signed int s32; typedef unsigned short u16; typedef signed short s16;
typedef unsigned char u8; typedef signed char s8; typedef unsigned long long u64; typedef signed long long s64;
#define FIELD(T, p, off) (*(T *)((u8 *)(p) + (off)))
typedef float f32;
/* First word of a CampStatusObj; also the handle the func_0205c* helpers take. */
typedef struct CampStatusLink {
    u8 pad_0000[0x14];
    u32 unk_0014;
    u8 pad_0018[0x10];
    u32 unk_0028;               /* +0x28: copied between the two bust-up animations */
} CampStatusLink;
/* Game object made by Unk065e88_Call_02065fc0 and released with func_02061424. */
typedef struct CampStatusObj {
    CampStatusLink *link;
    u32 unk_0004;               /* +0x04/+0x08: position (set together, see Unk065e88_SetPair04) */
    s32 unk_0008;
    u32 unk_000c;
    s32 unk_0010;
    u8 pad_0014[0xc];
    f32 scale;                  /* +0x20: reset to 1.0 by CampStatus_ResetAnim */
    s32 unk_0024;
    s32 unk_0028;               /* +0x28: reset to -1 by CampStatus_ResetAnim */
    u8 pad_002c[0x4];
    s32 unk_0030;
    u8 pad_0034[0x6];
    u8 flag_3a;                 /* +0x3a: written by Unk065e88_SetFlag3a */
} CampStatusObj;
/* Bust-up picture set; CampStatus_Unk_0dc6c0 builds two from "Camp/Status/st_bu_anime" and the
 * "bust_up/st_bu_en%03d" / "st_bu_mt%03d" textures (CampStatus_Unk_0db338 / _0db394). */
/* Texture slot made by func_0205ba28; +0x59 is set once the texture is ready. */
typedef struct CampStatusTexSlot {
    u8 pad_0000[0x59];
    u8 unk_59;
} CampStatusTexSlot;

typedef struct CampStatusBustUp {
    u32 res;                    /* +0x00: func_0205dcd4 resource, freed by func_0205ddb4 */
    u32 anim;                   /* +0x04: func_0205c2c4 animation, freed by func_0205c368 */
    CampStatusTexSlot *unk_08;  /* +0x08: from func_0205ba28 */
    u32 tex;                    /* +0x0c: func_02051610 texture, freed by func_02053000 */
    CampStatusObj *obj;
    u32 unk_14;
} CampStatusBustUp;
/* Byte pairs copied as a block (see CampStatus_Copy168 / CampStatus_Copy176). */
typedef struct CampStatusPair {
    u8 a;
    u8 b;
} CampStatusPair;
typedef struct CampStatusPairs6 {
    CampStatusPair p[6];
} CampStatusPairs6;
typedef struct CampStatusPairs5 {
    CampStatusPair p[5];
} CampStatusPairs5;
/* HP/MP and the five stats as shown on the status pages (also subtracted and clamped by
 * CampStatus_Unk_0dc5dc). unk_05 feeds max HP and unk_08 max MP (CampStatus_CalcMaxHp/Mp). */
typedef struct CampStatusStats {
    s16 unk_00;                 /* +0x00: HP (max HP on the unit pages) */
    s16 unk_02;                 /* +0x02: MP */
    s8 unk_04;
    s8 unk_05;
    s8 unk_06;
    s8 unk_07;
    s8 unk_08;
} CampStatusStats;

/* Text object (func_020629ac); only the fields read in this file. */
typedef struct CampStatusText {
    u8 pad_0000[0x14];
    u16 *unk_0014;              /* +0x14: glyph codes; 0x8001 ends a line (see CampStatus_Unk_0d9830) */
    u8 pad_0018[0x10];
    u32 unk_0028;
} CampStatusText;
/* Unit record at CampStatusWork.unk_00cc (also the argument of CampStatus_Unk_0ddb04). */
typedef struct CampStatusUnit {
    CampStatusStats unk_0000;   /* +0x00: stats as shown */
    CampStatusStats unk_000a;   /* +0x0a: stats with max HP/MP at +0x0a/+0x0c */
    u8 pad_0014[0xa];
    s16 unk_001e;               /* +0x1e: current HP (> 0 checked by CampStatus_Unk_0dd9d8) */
    s16 unk_0020;               /* +0x20: current MP */
    u8 pad_0022[0x2];
    u32 unk_0024;               /* +0x24: subtracted from func_020b8144's value for the level line */
    u16 unk_0028[6];            /* +0x28: id list, 0-terminated */
    u16 unk_0034;               /* +0x34: values 1 and 7 are treated alike by CampStatus_Unk_0dd9d8 */
    u16 unk_0036;               /* +0x36: id passed to func_020a1428 */
    u8 unk_0038;                /* +0x38: level */
    u8 pad_0039[0x3];
} CampStatusUnit;

/* Camp status work; the first argument here and also *data_02176be4. */
typedef struct CampStatusWork {
    u8 unk_0000;                /* +0x00: screen mode; selects the id source in CampStatus_Unk_0dbf6c */
    u8 pad_0001[0x3];
    u32 unk_0004;
    u32 unk_0008;
    s16 unk_000c;               /* +0x0c: bust-up texture to load (0: first, > 0: number, < 0: loaded) */
    s16 unk_000e;               /* +0x0e: frame delay before loading it */
    s32 unk_0010;               /* +0x10: frame counter for the blinking bar segments */
    u32 unk_0014;
    u32 unk_0018;               /* +0x18/+0x1c: resources (func_0205ddb4), +0x20 animation */
    u32 unk_001c;
    u32 unk_0020;
    CampStatusObj *unk_0024[22]; /* +0x24: objects; [2], [11..18] and [21] are used here */
    CampStatusLink *unk_007c;   /* +0x7c: overlay animation (func_0205c3c0) */
    u32 unk_0080;
    CampStatusBustUp unk_0084[2];
    CampStatusText *unk_00b4;   /* +0xb4..+0xc8: text objects (func_020629ac), drawn with */
    CampStatusText *unk_00b8;   /* CampStatus_Unk_0dde3c / Unk0ddeb0_Unk_0ddeb0, released by */
    CampStatusText *unk_00bc;   /* func_020629c4 */
    CampStatusText *unk_00c0;
    CampStatusText *unk_00c4;
    CampStatusText *unk_00c8;
    CampStatusUnit *unk_00cc;
    u16 unk_00d0;
    u16 unk_00d2[4];            /* +0xd2: id list (4 slots, filled by func_020d3680) */
    u16 unk_00da;               /* +0xda: id passed to func_020a1740 */
    u16 unk_00dc[6];            /* +0xdc: id list filled by func_020a18c8 */
    u32 unk_00e8;
    u32 unk_00ec;
    s8 unk_00f0;                /* +0xf0: record index into func_020a1740's result */
    s8 unk_00f1;
    u8 pad_00f2[0x2];
    u32 unk_00f4;
    u32 unk_00f8;
    s16 unk_00fc[10];           /* +0xfc: slide-in offsets, all moved to 0 by CampStatus_Unk_0d5644: [0] y of the
                                 * frame, [1] x of the status panel, [2..6] x of the five rows,
                                 * [7] x of the top bar, [8] y of the top panel, [9] title x */
    f32 unk_0110;               /* +0x110: alpha passed to func_0205dee8 */
    u32 unk_0114;               /* +0x114: set once unk_0118 matches the shown stats */
    s16 unk_0118[10];           /* +0x118: animated bar lengths: [row] current, [row + 5] target */
    u8 unk_012c[0x3c];          /* +0x12c: 60 bytes written by CampStatus_Copy12c */
    CampStatusPairs6 unk_0168;
    s16 unk_0174;               /* +0x174: selected area entry index, -1 when none */
    CampStatusPairs5 unk_0176;
    CampStatusStats unk_0180;   /* +0x180: stats with the new equipment (mode 14/18 compare) */
    u8 pad_018a[0x2];
    u32 unk_018c;               /* +0x18c: CampStatus_Unk_0d6948 draws only when set */
    u32 unk_0190;               /* +0x190: candidate id compared on the player page */
    u16 unk_0194[4];            /* +0x194: candidate ids per slot */
    s16 unk_019c;               /* +0x19c/+0x19e: candidate HP/MP */
    s16 unk_019e;
    u32 unk_01a0;
    u32 unk_01a4;               /* +0x1a4: when set, CampStatus_Unk_0d5d44 skips one frame */
    u32 unk_01a8;
    u32 unk_01ac;               /* +0x1ac/+0x1b0: hide the two tabs drawn by CampStatus_Unk_0d6120 */
    u32 unk_01b0;
    u8 unk_01b4[0x8c];          /* +0x1b4: object for func_020a208c / func_020a22e0 / func_020a2250 */
    u8 unk_0240;
    u8 unk_0241;
    u8 pad_0242[0x2];
    CampStatusObj *unk_0244;    /* +0x244: object from func_020a22e0 (mode 5) */
    u16 unk_0248;               /* +0x248: id for CampStatus_Unk_0dbd04 */
    s16 unk_024a;               /* +0x24a: negative selects the icon-only path of CampStatus_Unk_0db548 */
    s16 unk_024c;               /* +0x24c: icon id shown on unk_00b8 */
    u8 pad_024e[0x2];
    u32 unk_0250;               /* +0x250: written to 1 by func_020dcb44 */
    u32 unk_0254;               /* +0x254: object [18] is hidden once its animation ends */
    u32 unk_0258;
    u32 unk_025c;               /* +0x25c: selects the id list in CampStatus_Unk_0dc3b8 */
    u32 unk_0260;
    u32 unk_0264;
    s32 unk_0268;               /* +0x268: set by CampStatus_Unk_0dcad4 */
} CampStatusWork;                /* 0x26c bytes: the size CampStatus_Unk_0d3624 registers */

/* Cell returned by Unk038fbc_Unk_039160; bits 12..15 of the word at +4 select a flag. */
typedef struct CampStatusCell {
    u32 unk_00;
    u32 pad_bits : 12;
    u32 flag : 4;
    u32 pad_hi : 16;
} CampStatusCell;
/* Object handled by the four-entry table at 0x0213c1d8 (CampStatus_GetUnkField7494,
 * CampStatus_Unk_0dcb68, CampStatus_Unk_0dcc00, func_020dd0a4); a different object from CampStatusWork. */
/* Per-flag data reached from CampStatusGrid.info; one byte per 4-bit cell flag (1-based). */
typedef struct CampStatusGridInfo {
    u8 pad_0000[0x10];
    u8 unk_0010[15];
} CampStatusGridInfo;
/* Grid looked up by Unk038fbc_Unk_039160 (only the fields used here). */
typedef struct CampStatusGrid {
    u32 unk_0000;
    CampStatusGridInfo *info;
} CampStatusGrid;
/* Record at CampStatusTableWork.unk_03e4; +7 selects the entry ids. */
typedef struct CampStatusMapInfo {
    u8 pad_0000[0x7];
    u8 unk_0007;
} CampStatusMapInfo;
/* Borrowed transform prefix used by handler 4; coordinates and radius are Q12. */
typedef struct CampStatusTransform {
    u8 pad_00[0x70];
    s32 translation[3];
    s32 position[3];
    s32 unk_88[3];
    u16 angle;
    u16 pad_96;
    s32 radius;
} CampStatusTransform;
typedef struct CampStatusTableWork {
    u32 unk_0000;
    u8 unk_0004[0x23c];         /* +0x004: Unk09a268 work (Unk09a268_FindEntry); it extends past the
                                 * grid to its entry table at +0x24a8 */
    CampStatusGrid unk_0240;    /* +0x240: grid passed to Unk038fbc_Unk_039160 */
    u8 pad_0248[0x19c];
    CampStatusMapInfo *unk_03e4;
    u8 pad_03e8[0x20c0];
    u8 unk_24a8[0x4f98];        /* +0x24a8: Unk09a268 entry table (func_02058b14); size from the next field */
    u32 unk_7440;               /* +0x7440: CampStatus_Unk_0dcc00 waits for it in state 5 */
    u8 pad_7444[0x3d];
    s8 unk_7481;                /* +0x7481: state of CampStatus_Unk_0dcc00 */
    s8 unk_7482;                /* +0x7482/+0x7483: (x, y) passed with unk_0240 */
    s8 unk_7483;
    s32 unk_7484;               /* +0x7484: set to 60 when a new flag is raised */
    u8 pad_7488[0xc];
    u32 unk_7494;
} CampStatusTableWork;
extern CampStatusWork *data_02176be4;
/* Record buffer filled by Unk02e000_SetRecord (36 bytes on the stack in CampStatus_Unk_0dc3b8). */
typedef struct CampStatusSavedRecord {
    u8 unk_0000;                /* +0x00: level (see CampStatus_CalcMaxHp) */
    u8 unk_0001;                /* +0x01..+0x05: the five stats; +2 feeds max MP, +3 max HP */
    u8 unk_0002;
    u8 unk_0003;
    u8 unk_0004;
    u8 unk_0005;
    u8 pad_0006[0xa];
    u16 unk_0010[6];            /* +0x10: id list, 0-terminated */
    u8 pad_001c[0x4];
    u32 unk_0020;               /* +0x20: subtracted from func_020b8144's value for the level line */
} CampStatusSavedRecord;
int Unk02e000_SetRecord(u32 id, CampStatusSavedRecord *out);
void func_0204fcb0(u32 slot, u32 v);
void func_0205bb68(void);
void func_02053000(u32 handle);
void func_0205ddb4(u32 handle);
void func_0205c368(u32 handle);
void func_02061424();
/* 16-byte descriptor copied from data_0213c590 / data_0213c5a0 for func_0205ba28. */
typedef struct CampStatusDesc {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
} CampStatusDesc;
extern const CampStatusDesc data_0213c590;
extern const CampStatusDesc data_0213c5a0;
extern char data_021506a4[];
extern char data_02150854[];
extern char data_0215086c[];
extern char data_02150884[];
extern char data_02150894[];
extern char data_021508ac[];
extern char data_021508c4[];
CampStatusObj *Unk065e88_Call_02065fc0(u32 a, u32 b, u32 c, u16 d);
void func_0205c408(CampStatusLink *link, int seq);
void func_0205c6e0(CampStatusLink *link);
u32 func_0205dcd4(const char *path, u32 a);
u32 func_0205c2c4(const char *path);
CampStatusTexSlot *func_0205ba28(CampStatusDesc *desc, const char *file, u32 line);
void func_0205de30(u32 res, u32 a, CampStatusTexSlot *slot);
u32 CampStatus_Unk_0db338(CampStatusBustUp *b, u32 n);
u32 CampStatus_Unk_0db394(CampStatusBustUp *b, u32 i);
void func_0205c3dc(CampStatusLink *link);
void func_020629c4(void *text);
void Unk0c855c_Unk_0ca648(u32 a);
void Unk044394_Unk_044534(u32 a);
void CampStatus_Unk_0dab5c(CampStatusWork *work, s16 cur, s32 next, s32 add, u8 row, u32 mode);
/* Request block sent with func_020bc9f4 / func_020bcacc (same layout as unit_020e1648's). */
typedef struct CampStatusRequest {
    u8 flags[2];
    u8 pad_0002[2];
    u32 values[16];
} CampStatusRequest;
/* Incoming event: kind word followed by its optional payload. */
typedef struct CampStatusEvent {
    u32 kind;
    CampStatusRequest payload;
} CampStatusEvent;
void func_020bc9f4(u32 kind, CampStatusRequest *req);
void func_020bcacc(u32 kind, CampStatusRequest *req);
/* Opaque grey RGBA: v in all three colour bytes, alpha 0xff. */
#define CAMP_GREY(v) (((v) << 24) + ((v) << 16) + ((v) << 8) + 0xff)
/* Player-side record from Unk02e000_Thunk_0202e788 (fields as used in this file). */
typedef struct CampStatusPlayer {
    u16 unk_0000[4];            /* +0x00: four ids passed to Unk09974c_Unk_099c60 (equipment?) */
    CampStatusStats unk_0008;   /* +0x08: base stats */
    CampStatusStats unk_0012;   /* +0x12: current stats */
    s16 unk_001c;               /* +0x1c/+0x1e: current HP/MP; HP compared > 0 by CampStatus_Unk_0dd910 */
    s16 unk_001e;
    u32 unk_0020;               /* +0x20: subtracted from func_020b80c8(level) for the level line */
    u8 pad_0024[0x24];
    char unk_0048[0x24];        /* +0x48: text passed to func_02061f10; size guessed */
    u16 unk_006c;               /* +0x6c: values 1 and 7 are treated alike by CampStatus_Unk_0dd910 */
    u8 unk_006e;                /* +0x6e: level */
    u8 unk_006f;                /* +0x6f: curve record index */
} CampStatusPlayer;
/* Signed modifier halfword: 10-bit amount, 6-bit state code (see CampStatus_Unk_0dd500). */
typedef struct CampStatusStatMod {
    s16 value : 10;
    s16 state : 6;
} CampStatusStatMod;
/* Result halfword of CampStatus_Unk_0dd500: 10-bit total, 6-bit state code (as CampStatus_Unk_0dd88c). */
typedef struct CampStatusStateWord {
    u16 value : 10;
    u16 state : 6;
} CampStatusStateWord;
/* Record from Unk09974c_Unk_099c60. */
typedef struct CampStatusInfo {
    u8 pad_0000[0x2];
    u8 unk_0002;                /* +0x02: 3 and 4 select the slot set in CampStatus_Unk_0db910 */
    u8 pad_0003;
    u32 pad_04_0 : 10;
    u32 unk_04_10 : 10;         /* +0x04 bits 10..19: bonus summed by CampStatus_Unk_0d78bc */
    u32 unk_04_20 : 12;         /* +0x04: top 12 bits */
    u8 lo : 4;                  /* +0x08: two nibbles compared by CampStatus_Unk_0db824 */
    u8 hi : 4;
    u8 unk_0009;
    u8 pad_000a;
    u8 unk_000b;
    u8 pad_000c[4];
    s8 unk_0010;                /* +0x10..+0x14: stat bonuses */
    s8 unk_0011;
    s8 unk_0012;
    s8 unk_0013;
    s8 unk_0014;
    s8 unk_0015;                /* +0x15/+0x16: HP/MP bonuses */
    s8 unk_0016;
    u8 pad_0017;
    CampStatusStatMod unk_0018[8];  /* +0x18: per-slot modifiers; 7 used (index 0..6), size guessed */
    u8 pad_0028[0x18];
    u16 unk_0040[3];            /* +0x40: id list, 0-terminated */
} CampStatusInfo;
/* Global at data_0215f05c; +0x18 is a running tick count fed to the ramp helpers. */
typedef struct CampStatusTicker {
    u8 pad_0000[0x18];
    s32 unk_0018;
} CampStatusTicker;
extern CampStatusTicker data_0215f05c;
extern u8 data_0213c600[];
void func_02057fd8(void);
void func_02057df8(void);
void func_02057e18(u32 alpha);
void func_02057eb8(s32 v);
void func_0205dee8(int screen, u32 obj, int frame, int x, int y, float sx, float sy, int rot, float alpha, int prio);
void func_0205de40(int screen, u32 obj, int frame, int x, int y, float sx, float sy, int rot, float alpha, int prio);
void func_02058e9c(int screen, u32 res, int x, int y, float scale, int a, int b);
void func_02058f10(int screen, u32 res, int x, int y, int w, int h, int c);
CampStatusPlayer *Unk02e000_Thunk_0202e788(void);
CampStatusInfo *Unk09974c_Unk_099c60(u32 id);
void func_02008644(u32 value, void *dst, u32 size);
int func_020a18c8(u16 id, u16 *out, u32 n);
void Unk0ddeb0_Unk_0ddeb0(void *obj, int a, int b, int c, int d, int e);
s32 Unk02ee5c_GetTierFromField70(void);
int func_020523a8(void);
u32 Unk0ddeb0_Unk_0ddfd8(u32 i);
u32 Unk0ca69c_Unk_0ca6a4(u32 v);
void CampStatus_Unk_0db910(CampStatusInfo *info);
void CampStatus_Unk_0da710(void *obj, const u16 *ids, const u16 *ref, s32 sel);
u8 CampStatus_Unk_0db288(s32 t);
/* Record list returned by func_020a1740: three 6-byte records from +0x48. */
typedef struct CampStatusRecord {
    u16 id;
    u8 pad_02[0x4];
} CampStatusRecord;
typedef struct CampStatusRecordSet {
    u16 unk_0000;
    u8 unk_0002;
    u8 pad_0003;
    u32 unk_0004;               /* +0x04/+0x08: current/max pair shown by CampStatus_Unk_0d9830 */
    u32 unk_0008;
    u16 unk_000c[5];            /* +0x0c: five stats, copied to a CampStatusStats */
    u16 pad_16_0 : 1;           /* +0x16: flags and three small values */
    u16 unk_16_1 : 1;           /* "???" mode for func_020da2cc */
    u16 unk_16_2 : 1;           /* +0x16 bit 2: record flag */
    u16 pad_16_3 : 2;
    u16 unk_16_5 : 4;
    u16 unk_16_9 : 3;
    u16 unk_16_c : 3;
    u16 pad_16_f : 1;
    u8 unk_0018;
    u8 pad_0019;
    u8 unk_001a;
    u8 pad_001b[0x7];
    CampStatusStateWord unk_0022[8];  /* +0x22: per-slot base words for func_020dd364 */
    u8 pad_0032[0x16];
    CampStatusRecord rec[3];
    u8 unk_005a;                /* +0x5a/+0x5b: marks on the 0..100 gauge of CampStatus_Unk_0d9d54 */
    u8 unk_005b;
} CampStatusRecordSet;
/* Work area from Unk02e000_GetWorkArea; map entries and selector list feed the event handler. */
typedef struct CampStatusWorkArea {
    u8 pad_0000[0x74];
    CampStatusUnit records[12]; /* +0x074: twelve 60-byte area unit records */
    u8 pad_0344[0x4];
    s8 indices[12];             /* +0x348: signed record indices */
    u8 pad_0354[0x3];
    u8 count;                   /* +0x357: number of active indices */
    u32 unk_0358;
    u16 unk_035c;               /* +0x35c: flag set id */
    u8 pad_035e[0x6];
    s8 unk_0364;                /* +0x364/+0x365: map position */
    s8 unk_0365;
} CampStatusWorkArea;
extern char data_021507cc[];
extern char data_021507d0[];
extern char data_021507d4[];
extern char data_021507dc[];
extern char data_021507e0[];
extern char data_021507e4[];
extern char data_021507e8[];
void CampStatus_Unk_0db3e0(s32 a, s32 b, s32 c, s32 mode);
extern u32 data_0213c568[];
void func_02057ddc(u32 color);
char *func_020a9e14(int mode, const char *format, ...);
/* Formatted number/text draw: width is a sample string sized by func_020a9e14 (or 0), fmt a
 * printf format ("%d", "%07d", "???") followed by its values. */
void func_020a9fd8(u32 mode, s32 x, s32 y, u32 align, const char *width, u32 size, const char *fmt, ...);
int Unk09974c_Unk_0998d8(u32 id);
int func_0204faf0(u32 a, u32 b);
CampStatusRecordSet *func_020a1740(u16 id);
s32 Unk02e000_GetRecordUnk1e(u32 id);
void Unk0ddeb0_Unk_0ddf0c(void *obj);
CampStatusCell *Unk038fbc_Unk_039160(CampStatusGrid *grid, int x, int y);
CampStatusWorkArea *Unk02e000_GetWorkArea(void);
int Unk0e651c_TestFlag(u32 set, u32 bit);
void Unk0e651c_SetFlag(u32 set, u32 bit, int value);
void ScanVisor_Unk_0a2ab0(void);
void ScanVisor_Unk_0a2ae8(u32 a, int b);
u32 CampStatus_GetUnkField1c(CampStatusWork *work);
u32 CampStatus_GetUnkField7494(CampStatusTableWork *work);
/* Read the 49-byte table at data_0213c60c; an out-of-range index reads entry 0. */
extern u8 data_0213c60c[49];
extern u8 data_021507f4[];
int func_02013c3c();
int func_02051610();
int func_0205b444();
void Unk05b82c_Unk_05b82c();
void func_020ca5a4();
void func_020119a0();
/* Callback table filled by CampStatus_Unk_0d3624. */
typedef struct CampStatusOps {
    u32 size;
    u32 unk_04;
    u32 unk_08;
    void (*fn_0c)();
    void (*fn_10)();
    void (*fn_14)();
    void (*fn_18)();
    void (*fn_1c)();
    void (*fn_20)();
} CampStatusOps;
/* Per-frame (x, y) offset. */
typedef struct CampStatusOffset {
    s8 x;
    s8 y;
} CampStatusOffset;
/* Frame record returned by func_020616c0. */
typedef struct CampStatusFrame {
    s32 index;
    u32 unk_04;
    CampStatusOffset *offsets;
} CampStatusFrame;
/* 12-byte task state run by CampStatus_Unk_0d3510. */
typedef struct CampStatusTimer {
    s32 count;
    s32 limit;
    u32 unk_08;
} CampStatusTimer;
/* Entry returned by func_020a1428. */
typedef struct CampStatusEntry {
    u16 unk_00;
    u8 unk_02;
    u8 unk_03;                  /* +0x03: level (see CampStatus_CalcMaxHp) */
    u8 unk_04;
    u8 kind;                    /* +0x05: 4 and 5 get their own colours */
    u8 pad_06[0x4];
    u16 pad_0a_0 : 1;           /* +0x0a: three small values */
    u16 unk_0a_1 : 4;
    u16 unk_0a_5 : 3;
    u16 unk_0a_8 : 3;
    u16 pad_0a_b : 5;
    u8 unk_0c;
    u8 pad_0d;
    u8 unk_0e;
    u8 pad_0f[0xb];
    u8 unk_1a;                  /* +0x1a..+0x1e: the five stats, in CampStatusStats order */
    u8 unk_1b;
    u8 unk_1c;
    u8 unk_1d;
    u8 unk_1e;
    u8 pad_1f[0xf];
    u16 unk_002e[6];            /* +0x2e: id list, 0-terminated */
    CampStatusStateWord unk_003a[8];  /* +0x3a: per-slot base words for func_020dd364 */
    u8 pad_004a[0x16];
    u16 unk_0060;               /* +0x60: frame/delay value copied to unk_000c */
} CampStatusEntry;
void CampStatus_Unk_0d5644();
void CampStatus_Unk_0d5d44();
void CampStatus_Unk_0d6120();
void CampStatus_Unk_0d6948();
void CampStatus_Unk_0d6a24();
void func_020d3680();
int func_02061698(void *obj);
CampStatusFrame *func_020616c0(void *obj);
void func_020614b0(u32 *handle);
void *func_020611dc();
void func_020615ec(u32 *handle, void *task);
s32 Unk06ae94_Unk_06aeec(void *obj);
u32 Unk06ae94_Unk_06aed4(void *obj);
void Unk09d060_Unk_09d170(void *task);
void CampStatus_Unk_0dde3c(void *obj, u32 a, u32 b, const u32 *ids, u32 n);
void Unk065e88_SetFlag3a(CampStatusObj *obj, int value);
void func_0205cac0(CampStatusLink *link);
void func_0205c6f8(CampStatusLink *link);
CampStatusEntry *func_020a1428(int id);
void func_02057dcc(u32 a, u32 b, u32 c, u32 d);
u32 func_020445f4(u32 a, u32 b);
void func_02063920(void);
u32 func_0204fed8(u32 tab, u32 id);
u32 func_02063a30(u32 v);
void func_02061f10();
int func_02053824(u32 player, u32 mask);
int func_02053800(u32 player, u32 mask);
void Unk0a0ce4_Unk_0a0da4(u32 se);
int Unk0e8228_IsSet_data_02176cdc(void);
int Unk0e7ac4_Unk_0e8060(void);
void Unk0e7ac4_Unk_0e8198(void);
void CampStatus_Unk_0dbf6c(CampStatusWork *work);
void CampStatus_Unk_0dc540(CampStatusWork *work);
void CampStatus_Unk_0db548(CampStatusWork *work);
void CampStatus_Unk_0dba84(CampStatusWork *work, u16 id);
extern u8 data_02150824[];
int CampStatus_GetTableByte();
int Unk0e651c_Unk_0e666c(u32 flag);
/* 24-byte draw record copied out of func_0205e318 and passed to func_0205e048. */
typedef struct CampStatusDrawParam {
    u32 unk_00;
    u32 unk_04;
    s16 unk_08;
    s16 unk_0a;                 /* +0x0a: y, moved by the scrollbar in CampStatus_Unk_0d6120 */
    s16 unk_0c;
    s16 unk_0e;                 /* +0x0e: height, set by the scrollbar in CampStatus_Unk_0d6120 */
    u32 pad_10_0 : 2;
    u32 alpha : 8;              /* +0x10 bits 2..9: overlay alpha set by CampStatus_Unk_0d9d54 */
    u32 pad_10_a : 22;
    u32 unk_14;
} CampStatusDrawParam;
int Unk02ee5c_GetRecordFlagB(u16 id);
void *func_0205e318(u32 obj, u32 idx);
void func_02008904(const void *src, void *dst, u32 size);
void func_0205e048(int screen, u32 obj, CampStatusDrawParam *param, int x, int y, float sx, float sy, int rot, float alpha, int prio, int a);
/* Eight icon ids copied from data_0213c5b0. */
typedef struct CampStatusIds8 {
    u32 v[8];
} CampStatusIds8;
extern const CampStatusIds8 data_0213c5b0;
u32 Unk0c855c_Unk_0ca690(u32 id);
void CampStatus_Unk_0db824(CampStatusWork *work);
void CampStatus_Unk_0dba84(CampStatusWork *work, u16 id);
void CampStatus_Unk_0dbbbc(CampStatusWork *work, u16 id);
void CampStatus_Unk_0dbd04(CampStatusWork *work, u32 id);
void CampStatus_Unk_0dbdac(CampStatusWork *work, u32 id);
void CampStatus_Unk_0dbf24(CampStatusWork *work, u32 id);
/* Like func_020dc240 for record unk_00da: its entry byte on unk_00bc, the id on unk_00c0, and
 * the id list func_020a18c8 writes to unk_00dc (up to 6) on unk_00c4. */
/* Like func_020dc2ec, but needs the saved record for unk_00da; the id list comes from the
 * entry (+0x2e) when unk_025c is set, else from the saved record (+0x10). */
int Unk0a23f4_Unk_0a246c(void);
int Unk0a23f4_Unk_0a2490(void);
int Unk0a23f4_Unk_0a2448(void);
void func_02034dd0(void);
int ScanVisor_GetConst20(void);
int func_020a03cc(void);
int Unk09a268_FindEntry(u8 *w, u32 id, u32 sub);
void func_02058b14(u8 *table, s32 i, u32 v);
int func_02052728(void);
void func_02034b7c(u16 id, int x, int y, u32 v, u32 a, u32 b, u32 c, u32 d);
void func_02065bc0(void);
int func_020654cc(void);
void func_0206597c(u32 v);
int func_02065cd0(void);
void func_02065c58(void);
void func_0205264c(u32 a, u32 b, u32 c, u32 d, u32 e);
void ScanVisor_Unk_0a2b7c(void);
void ScanVisor_Unk_0a2920(u32 a);
void GameState_ClearRootUnk60(void);
s32 func_020dd364(CampStatusStateWord w, const u16 *ids, s32 kind);
u32 func_020b8144(u16 id, u8 level);
void CampStatus_Unk_0da670(u32 a, u32 b);
void CampStatus_Unk_0da0e0(CampStatusWork *work, const CampStatusStats *cur, const CampStatusStats *next,
                           const CampStatusStats *add, u32 arg5);
void func_020da2cc(s32 hp, s32 mp, const s16 *ref, const s16 *max, const s16 *prev, s32 mode);
void CampStatus_Unk_0ddb9c(int id);

/* Read the unidentified work word at +0x1c; no caller evidence for a better name. */

/* Records reached from func_020a2250's result. */
typedef struct CampStatusPos {
    u8 pad_0000[0x6];
    s16 unk_06;
} CampStatusPos;
typedef struct CampStatusDemonData {
    u8 pad_0000[0x18c];
    CampStatusPos *unk_018c;
} CampStatusDemonData;
extern char data_021506f8[];
extern char data_02150728[];
int func_0205c704(CampStatusLink *link);
void func_0205c41c(CampStatusLink *link, u32 v);
int func_020537b8(u32 port, u32 mask);
int func_020537dc(u32 port, u32 mask);
int func_0205ca48(CampStatusLink *link);
u32 Unk0a163c_Thunk_020a208c(u8 *obj);
void Unk05ae50_Unk_05afd8(u32 v);
CampStatusObj *func_020a22e0(u8 *obj, u16 id, u32 a);
CampStatusDemonData *func_020a2250(u8 *obj, u16 id);
void func_0205caa8(CampStatusLink *link, u32 v);
int func_02050074(int first, int last);
void Unk065e88_SetUnkFieldsc_10(CampStatusObj *obj, u32 v, u32 w);

void func_02057524(u32 v);
void func_02057534(void);
u32 func_020ddf7c(s32 t);
s32 func_02061a04(u32 a, const u16 *text, u32 c);
void CampStatus_Unk_0d78bc(CampStatusWork *work);
void func_020d80cc(CampStatusWork *work, CampStatusUnit *unit);
void CampStatus_Unk_0d8e3c(CampStatusWork *work);
void CampStatus_Unk_0d9388(CampStatusWork *work, CampStatusUnit *unit);
void CampStatus_Unk_0d9830(CampStatusWork *work);
void CampStatus_Unk_0d6e10(CampStatusWork *work);
void CampStatus_Unk_0d71bc(CampStatusWork *work);
void CampStatus_Unk_0d730c(CampStatusWork *work);
void CampStatus_Unk_0d7680(CampStatusWork *work);
void CampStatus_Unk_0d8d60(CampStatusWork *work);
void CampStatus_Unk_0d9d54(u16 id);
void CampStatus_Unk_0ddb9c(int id);

extern char data_02150758[];
extern char data_0215075c[];
extern char data_02150760[];
extern char data_02150768[];
u32 func_020b80c8(u8 level);
s32 Unk09974c_Unk_099cc4(CampStatusInfo *info);
void CampStatus_Unk_0dd910(void);
void CampStatus_Unk_0db478(u32 obj, u32 obj2, u32 idx);
void CampStatus_Unk_0da97c(u32 obj, s32 a, s32 b, s32 mode, u8 slot);
void CampStatus_Unk_0da8c4(void *obj, const u16 *ids, s32 sel);
CampStatusStateWord CampStatus_Unk_0dd500(const u16 *ids, s32 i, s32 extra);

/* Growth data returned (by value) from func_020b8804 for a unit id. */
typedef struct CampStatusBase {
    u8 hpRate;                  /* +0x00: percent of (Vi * 3) added to max HP */
    u8 mpRate;                  /* +0x01: percent of (Ma * 2) added to max MP */
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
    u16 hpBase;                 /* +0x08 */
    u16 mpBase;                 /* +0x0a */
} CampStatusBase;
typedef struct CampStatusGrowth {
    u16 v[6];
} CampStatusGrowth;
CampStatusBase func_020b8804(u16 id);
void func_0209835c(CampStatusStats *stats, const u16 *ids);


extern char data_02150794[];
extern char data_02150798[];
extern char data_0215079c[];
extern char data_021507a4[];

extern char data_021507ec[];
extern char data_021507f0[];
u8 CampStatus_Unk_0db214(s32 t);
u8 CampStatus_Unk_0db2dc(s32 t);

extern const s16 data_0212629c[];
extern s32 data_02156de4[];
extern u32 data_02156d28[];
/* Build shared basis state from two borrowed three-word vectors. */
void func_02058724(s32 *position, s32 *axis);
/* Supply the existing projection provider with its five fixed-point parameters. */
void func_020586d0(s32 a, s32 b, s32 c, s32 d, s32 e);
/* Borrow both vectors for the existing rendering-state provider. */
void func_02057494(const s32 *position, const s32 *axis);
/* Borrow a three-component translation and invalidate dependent cached state. */
void func_02022468(const s32 *translation);
/* Fill nine caller-owned matrix words from Q12 direction components. */
void func_02000edc(s32 *matrix, s32 x, s32 z);
/* Borrow a nine-word matrix and the shared output matrix storage. */
void func_020087dc(const s32 *matrix, s32 *out);
/* Invoke the existing shared-state update before record submission. */
void func_0202242c(void);
/* Submit one borrowed 92-byte record without transferring ownership. */
void func_02022d40(void *record);
/* Restore provider rendering state after record submission. */
void func_020572d8(void);
/* Invoke the existing shared rendering-state provider. */
void func_020222d8(void);
/* Invoke the existing rendering provider before texture-matrix setup. */
void func_020251c8(void);
/* Initialize sixteen caller-owned fixed-point matrix entries. */
void func_02001784(s32 *matrix);
/* Borrow sixteen fixed-point entries to load the texture matrix. */
void func_02004600(const s32 *matrix);
/* Borrowed formatting strings for the current/max HP/MP display. */
extern char data_021507a8[];
extern char data_021507ac[];
extern char data_021507b0[];
extern char data_021507b4[];
extern char data_021507b8[];
extern char data_021507bc[];
extern char data_021507c0[];
extern char data_021507c4[];
extern char data_021507c8[];

/* Event payload helper: bit i of flags selects values[i]. */
static inline int CampStatus_ReadPayload(CampStatusRequest *p, int index, u32 *out)
{
    u8 flags;
    u32 word;
    if (p == 0) return 0;
    flags = p->flags[index / 8];
    word = p->values[index];
    if (flags & (1 << (index % 8))) {
        *(volatile u32 *)out = word;
        return 1;
    }
    return 0;
}
CampStatusUnit *Unk02e000_GetAreaRecord(int i);
u32 Unk09974c_Unk_0999d4(int id);
void Unk0bc1a8_SetFlag1Inv(void *p, int on);
void Unk0bc1a8_Unk_0bc504(void *p, u32 on);
void Unk0a163c_Unk_0a1ae0(u8 *obj);
void Unk0a163c_Unk_0a21f8(u8 *obj);
void func_020a19b4(u8 *obj, u32 v);
void func_020a1a24(u8 *obj);
void func_020a1b68(u8 *obj, u32 id, u32 mode);
u8 *func_020e68f0(u32 id);
void func_0209846c(u16 *output, const u16 *ids);
void func_020b875c(CampStatusGrowth *values, u32 index);
void func_020b89c4(u32 level, CampStatusStats *block, CampStatusGrowth values);
void func_020bcbc4(u32 slot, CampStatusRequest *req);
void func_020e7f44(u32 a, u32 b, u32 c, u32 d);
void func_02008848(void *dst, u32 value, u32 size);
void CampStatus_Unk_0dc6c0(void);
void CampStatus_Unk_0dc184(CampStatusWork *work);
void CampStatus_Unk_0dc240(CampStatusWork *work);
void CampStatus_Unk_0dc2ec(CampStatusWork *work);
void CampStatus_Unk_0dc3b8(CampStatusWork *work);
void CampStatus_Unk_0dc4a8(CampStatusWork *work);
void CampStatus_Unk_0dc5dc(const CampStatusStats *a, const CampStatusStats *b, CampStatusStats *out);
void CampStatus_Unk_0dca50(CampStatusWork *work);
/* Four-word constant id table copied into the selection ids. */
typedef struct CampStatusIds4 {
    u32 v[4];
} CampStatusIds4;
extern const CampStatusIds4 data_0213c580;

#endif
