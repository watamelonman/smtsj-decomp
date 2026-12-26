# M1-T1140 scratch candidates (non-production)

These are experimental C reconstructions, **not** compiled production code. The
original delink still supplies four of the five functions (`func_020c6888` is now
in the TU; see the main function doc). Each body was reconstructed from the ARM
instructions, compiled with MWCC 2.0/sp1p5 using the project flags, and compared
with `build/delinks/src/game/unit_020bd5f0.o`. No assembly or instruction data is
embedded here.

Note: the `func_020c0d48` block below lost the tail of its `Unk0bd5f0_GetParam`
helper and the `func_020c5dc0` block lost its opening lines when this artifact was
rewritten; the `func_020c0d48` body in `wip/c0d48_near.c` is complete, and the
`func_020c5dc0` first draft was not retained. Blocks 3-5 (`6888`, `bf240`,
`c5094`) are complete.

Measurements and the failed source-level experiments are summarised in
[the attempt-2 log](game-unit-020bd5f0-attempt2.md). Use:

```sh
python3 tools/hand/cmp.py <function> /tmp/candidate.c
./objdiff-cli diff -1 build/delinks/src/game/unit_020bd5f0.o -2 /tmp/handwork/c/t.o <function> -o /tmp/candidate-diff.json
```

`cmp.py` checks exact instructions and relocation targets; an objdiff percentage
alone does not prove equality. Append the shared context and one candidate to a
copy of `src/game/unit_020bd5f0.c`. The message candidates use
`func_020c6888(void *, const void *)` / `func_020c0d48(void *, const void *)`;
cast those addresses in `func_020c2578` / `func_020bd9c4` to the descriptor's
existing `void (*)(void *)` slots. The casts describe stored callback addresses;
they do not invoke them.

## Shared context

```c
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
```

## func_020c0d48: one scheduler swap at +0x250

The draft compiles to the ROM's 1,740 bytes and 435 instructions. The only
difference is the order of two adjacent kind-6 instructions: the ROM stores
`p->unk_000c = 37` before materialising `&box.tmp`; MWCC emits the address
first. Every other instruction and relocation matches. The body below is the
closest measured draft. Message layout: kind word at +0, mask byte at +4 whose
bit k marks `value[k]` at +8+4k.

```c

typedef struct Unk0bd5f0ValTmp { u32 tmp; u32 value; } Unk0bd5f0ValTmp;
typedef struct Unk0bd5f0MsgParams { u8 mask; u8 pad_0001[0x3]; u32 value[8]; } Unk0bd5f0MsgParams;
typedef struct Unk0bd5f0Msg { u32 kind; Unk0bd5f0MsgParams params; } Unk0bd5f0Msg;
typedef struct Unk0bd5f0Global0c { u8 pad_0000[0xc]; u32 unk_000c; } Unk0bd5f0Global0c;
extern Unk0bd5f0Global0c data_0213c4fc;
void Unk0bc1a8_SetFlag1Inv(void *work, u32 on);
void Unk0bc1a8_Unk_0bc504(void *work, u32 mode);
void func_020c1770(Unk0bd5f0List *p);
void func_020c1af4(Unk0bd5f0List *obj);
static inline int Unk0bd5f0_GetParam(const Unk0bd5f0MsgParams *params, int bit, u32 *out)
{
    u32 v;
    if (params == 0) return 0;

/* Message callback of the kind-0 screen object (descriptor +0x20, set by
   func_020bd9c4). Kinds 0..4 update the state words at +0/+4/+8/+0xc from the
   message values, and kind 3 then re-posts the matching kind-3 input descriptor
   through func_020bcbc4. */
void func_020c0d48(void *obj, const void *message)
{
    Unk0bd5f0List *p = obj;
    const Unk0bd5f0Msg *msg = message;
    const Unk0bd5f0MsgParams *params;
    Unk0bd5f0ValTmp box;
    Unk0bd5f0InputDescriptor desc;
    int i;

    { s32 addr = (s32)&box.value; *(u32 *)addr = 0; }
    params = &msg->params;
    switch (msg->kind) {
    case 0:
        p->unk_0000 = 13;
        p->unk_0008 = 25;
        return;
    case 3:
        p->unk_0000 = 17;
        if (!Unk0bd5f0_GetParam(params, 0, &box.value)) return;
        if (box.value != 3 && box.value != 7 && p->unk_000c != 38) {
            s32 n = p->unk_003c.unk_0008;
            func_020bcfc4(&p->unk_0020, 0);
            func_020bcfc4(&p->unk_003c, 0);
            if (n > 0) func_020c1770(p);
        }
        if (box.value == 2) {
            if (Unk0bd5f0_GetParam(params, 3, &box.value)) {
                if (box.value == 1) {
                    p->unk_0008 = 26;
                    p->unk_000c = 30;
                } else if (box.value == 2) {
                    p->unk_0008 = 25;
                    p->unk_000c = 31;
                    func_020bcfc4(&p->unk_0020, 1);
                } else if (box.value == 3) {
                    p->unk_0008 = 25;
                    p->unk_000c = 32;
                    func_020bcfc4(&p->unk_0020, 1);
                } else if (box.value == 4) {
                    p->unk_0008 = 27;
                    p->unk_000c = 33;
                    if (Unk0bd5f0_GetParam(params, 4, &box.value)) p->unk_00d0 = box.value;
                } else if (box.value == 5) {
                    p->unk_0008 = 25;
                    p->unk_000c = 34;
                    if (Unk0bd5f0_GetParam(params, 4, &box.value)) {
                        func_020bcfc4(&p->unk_0020, 0);
                        p->unk_00d0 = box.value;
                    }
                } else if (box.value == 6) {
                    if (p->unk_000c != 38) {
                        func_020c1990(-1);
                        Unk0bd5f0_Unk_0c7fbc();
                        p->unk_0008 = 25;
                    }
                    { u32 v = data_0213c4fc.unk_000c; p->unk_000c = 37; box.tmp = v; }
                    Unk0bd5f0_Unk_0c7f70(12, 9, &box.tmp, 1);
                } else if (box.value == 7) {
                    p->unk_0008 = 27;
                    p->unk_000c = 35;
                    if (Unk0bd5f0_GetParam(params, 4, &box.value)) p->unk_00dc = box.value;
                } else if (box.value == 8) {
                    p->unk_0008 = 25;
                    p->unk_000c = 36;
                    if (Unk0bd5f0_GetParam(params, 4, &box.value)) {
                        func_020bcfc4(&p->unk_0020, 0);
                        func_020bcfc4(&p->unk_003c, 0);
                        func_020c1af4(p);
                        p->unk_00dc = box.value;
                    }
                } else {
                    p->unk_0008 = 25;
                    p->unk_000c = 28;
                }
            }
            for (i = 0; i < 2; i++) desc.flags[i] = 0;
            for (i = 0; i < 16; i++) desc.slots[i] = 0;
            if (p->unk_000c == 33) {
                desc.slots[1] = 1;
                desc.flags[0] |= 2;
                func_020bcbc4(3, &desc);
            } else if (p->unk_000c == 35) {
                desc.slots[1] = 2;
                desc.flags[0] |= 2;
                desc.slots[7] = p->unk_00d4;
                desc.flags[0] |= 0x80;
                func_020bcbc4(3, &desc);
            } else if (p->unk_0008 == 25) {
                s32 index = p->unk_0020.unk_0010;
                if (index == 0) {
                    desc.slots[1] = 1;
                    desc.flags[0] |= 2;
                } else {
                    Unk0bd5f0WorkArea *wa = (Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea();
                    desc.slots[1] = 2;
                    desc.flags[0] |= 2;
                    desc.slots[7] = (wa->unk_0354 - 1)[index];
                    desc.flags[0] |= 0x80;
                }
                func_020bcbc4(3, &desc);
            } else if (p->unk_0008 == 26) {
                s32 index = p->unk_003c.unk_0010;
                Unk0bd5f0WorkArea *wa = (Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea();
                desc.slots[1] = 2;
                desc.flags[0] |= 2;
                desc.slots[7] = wa->unk_0348[index];
                desc.flags[0] |= 0x80;
                func_020bcbc4(3, &desc);
            }
        }
        if (box.value != 7) return;
        if (!Unk0bd5f0_GetParam(params, 3, &box.value)) return;
        if (box.value != 0) return;
        p->unk_0000 = 11;
        Unk0a0ce4_Unk_0a0da4(35);
        return;
    case 2:
        if (Unk0bd5f0_GetParam(params, 2, &box.value) && box.value == 1) {
            p->unk_0000 = 14;
            Unk0bc1a8_SetFlag1Inv(p, 0);
            return;
        }
        p->unk_0000 = 13;
        Unk0bc1a8_SetFlag1Inv(p, 1);
        if (Unk0bd5f0_GetParam(params, 3, &box.value) && (box.value == 11 || box.value == 6)) {
            func_020c1414(p, p->unk_00ac);
            func_020c1770(p);
        }
        if (!Unk0bd5f0_GetParam(params, 1, &box.value)) return;
        if (box.value == 1) p->unk_0000 = 16;
        return;
    case 1:
        Unk0bc1a8_Unk_0bc504(p, 0);
        return;
    case 4:
        if (!Unk0bd5f0_GetParam(params, 7, &box.value)) return;
        if (box.value == 1) {
            p->unk_0000 = 4;
            p->unk_0004 = 13;
            p->unk_006c[0] = 150;
            p->unk_006c[1] = 150;
            p->unk_006c[2] = 150;
            p->unk_006c[3] = 150;
            p->unk_006c[4] = 150;
            p->unk_0064 = 1;
            p->unk_00a4 = 0;
            p->unk_009c = 0;
        } else if (box.value == 6) {
            p->unk_0000 = 4;
            p->unk_0004 = 13;
            p->unk_006c[5] = 150;
            p->unk_006c[6] = 150;
            p->unk_006c[7] = 150;
            p->unk_006c[8] = 150;
            p->unk_006c[9] = 150;
            p->unk_006c[10] = 150;
            p->unk_006c[11] = 150;
            p->unk_0068 = 6;
            p->unk_00a8 = 0;
            p->unk_00a0 = 0;
        }
        return;
    }
}
```

## func_020c5dc0: 99.80%, 21 register-allocation differences

This is the first complete C draft of the kind-3 drawing callback. Later
loop-form trials reduced the differences to 21 instructions in the visible-row
loop but never changed the index/pointer register assignment (ROM: index r7,
row/coordinates r4/r5/r6; MWCC: index r4, r5/r6/r7 for derived values). The
block below also includes the type views and helpers that draft introduced.

```c
    func_020516d0(rows);
    return out;
}

extern void func_02057e58(u32 a, u32 b, u32 c);
extern void func_02057eb8(s32 value);
extern void func_02057fd8(void);
extern void func_02057524(s32 mode);
extern void func_02057534(void);
extern void func_02057d54(u32 color, s32 x, s32 y, s32 w, s32 h, u32 order);
extern void CampStatus_Unk_0ddc20(void *obj, Unk0bd5f0SubObj *sub, u32 *ids, s32 x, float alpha);
extern void func_0205dee8(u32 layer, void *obj, u32 id, s32 x, s32 y, float sx, float sy, u32 rot,
                          float alpha, u32 order);
extern void func_02060dd4(u16 *dest, void *source, u32 a, u32 index, u32 group);
extern void func_02059f70(void *handle, u32 a, s32 x, s32 y, const u16 *text, u32 b, u32 order);
extern void func_020a9fd8(u32 layer, s32 x, s32 y, u32 a, u32 b, u32 order, const u16 *format, ...);
extern u32 func_0209993c(u32 id);
extern s32 func_02061a04(u32 bank, const u16 *text, s32 spacing);
extern u32 func_020ddf38(u32 value);
extern void Unk0bcef4_Unk_0bd470(void *row);
int Unk0bc1a8_IsSlotEmptyOrFlag8(int i);
extern const u32 data_02150594[], data_0215059c[];
extern const u16 data_02150590[], data_02150598[], data_021505a0[];
/* Only the word at +0x18 is read (brightness source for the cursor bar). */
typedef struct Unk0bd5f0Global {
    u8 pad_0000[0x18];
    u32 unk_0018;
} Unk0bd5f0Global;
extern Unk0bd5f0Global data_0215f05c;

/* Draws the two header strings of the kind-3 screen from its label source at +0x108. */
static inline void Unk0bd5f0_DrawHeader(Unk0bd5f0SelectObj *p, u16 *buf)
{
    func_02060dd4(buf, p->unk_0108, 0, 0, 25);
    func_02059f70(*(void **)p->unk_0108, 0, 1, 152, buf, 0, 3);
    func_02060dd4(buf, p->unk_0108, 0, 1, 25);
    func_02059f70(*(void **)p->unk_0108, 0, 1, 164, buf, 0, 3);
}

/* Draw callback of the kind-3 select screen (descriptor +0x18, installed by func_020c2578).
   Draws each visible row (frame, icon, name and, for selectors 3/5/6/8/25 and 9, the extra
   value columns), the selector-22 label, the scroll bar, the state-dependent header and
   cursor (states 24, 22 and 4) and the optional message line at +0x114. */
void func_020c5dc0(Unk0bd5f0SelectObj *p)
{
    u16 buf[8];
    s32 i;
    s32 cur;

    if (p->unk_0000 == 0) return;
    if (p->unk_016c != 0) return;
    func_02057e58(3, 10, 10);
    func_02057e58(4, 3, 7);
    func_02057eb8(3);
    CampStatus_Unk_0ddc20(p->unk_003c, &p->unk_0044, p->unk_00c0, p->unk_0118, p->unk_0120);
    for (i = 0; i < p->unk_0044.unk_0000; i++) {
        func_02057eb8(4);
        func_02057fd8();
        func_02057df8();
        if (Unk0bd5f0_IsSpecialId(p->unk_0110) || p->unk_00c0[i] != 0) {
            func_0205dee8(2, p->unk_003c, 8, p->unk_0118, i * 13, 1.0f, 1.0f, 0, p->unk_0120, 3);
        } else {
            func_0205dee8(2, p->unk_003c, 10, p->unk_0118, i * 13, 1.0f, 1.0f, 0, p->unk_0120, 3);
        }
        func_02057fd8();
        if (Unk0bd5f0_IsSpecialId(p->unk_0110)) {
            func_02057ddc(-1);
        } else {
            Unk0bcef4_Unk_0bd470(&p->unk_0060[i * 12]);
        }
        if (p->unk_0110 != 9 || p->unk_0148[i] != 0) {
            func_02060dd4(buf, p->unk_0104, 0, i, 12);
            func_02059f70(*(void **)p->unk_0104, 0, p->unk_0118 + 1, i * 13 + 35, buf, 0, 10);
        }
        switch (p->unk_0110) {
        case 3:
        case 8:
        case 5:
        case 6:
        case 25:
            if (p->unk_0148[i] != 0) {
                u32 color;
                func_02057df8();
                func_02057fd8();
                func_0205dee8(2, p->unk_003c, 13, p->unk_0118, i * 13, 1.0f, 1.0f, 0, 1.0f, 9);
                func_02057e18(31);
                func_020a9fd8(2, p->unk_0118 + 88, i * 13 + 40, 0, 1, 10, data_02150590);
                color = func_020a9e14(2, data_02150594);
                func_020a9fd8(2, p->unk_0118 + 93, i * 13 + 40, 2, color, 10, data_02150598,
                              func_0209993c(p->unk_0148[i]));
            }
            break;
        }
        if (p->unk_0110 == 9 && p->unk_0148[i] != 0) {
            Unk0bd5f0IdInfo *info = func_020cb1a0(p->unk_0148[i]);
            if (info != NULL) {
                u32 color;
                func_02057df8();
                func_02057fd8();
                func_0205dee8(2, p->unk_003c, 13, p->unk_0118, i * 13, 1.0f, 1.0f, 0, 1.0f, 9);
                func_02057fd8();
                func_02057e18(31);
                func_0205dee8(2, p->unk_003c, 15, p->unk_0118, i * 13, 1.0f, 1.0f, 0, 1.0f, 10);
                func_02057e18(31);
                color = func_020a9e14(2, data_0215059c);
                func_020a9fd8(2, p->unk_0118 + 89, i * 13 + 40, 2, color, 10, data_021505a0,
                              info->unk_0022);
            }
        }
    }
    if (p->unk_0110 == 22) {
        s32 x;
        func_02057524(2);
        func_02057df8();
        func_02057fd8();
        func_02057e18((s32)(u32)(248.0f * p->unk_0188->unk_0020) >> 3 & 0xff);
        x = p->unk_0188->unk_0000->unk_0014;
        Unk0ddeb0_Unk_0ddeb0(p->unk_010c,
                             x + 128 + (108 - func_02061a04(p->unk_010c->unk_0028, p->unk_010c->unk_0014,
                                                            p->unk_010c->unk_0035)) / 2,
                             8, 0, 10, 21);
        func_02057e18(31);
        if (p->unk_0194 != 0) {
            func_02057fd8();
            func_02057ddc(0xffffff);
            func_0205dee8(2, p->unk_003c, 72, x, 0, 1.0f, 1.0f, 0, p->unk_0120, 4);
            func_0205dee8(2, p->unk_003c, 73, x, 0, 1.0f, 1.0f, 0, p->unk_0120, 4);
            func_02057df8();
        }
        func_02057534();
    }
    func_02057df8();
    func_02057fd8();
    {
        u32 visible = p->unk_0044.unk_0000;
        u32 total = p->unk_0044.unk_0004;
        u32 height = visible * 13 - 1;
        u32 size;
        if (total < visible) total = visible;
        size = height * ((visible << 12) / total);
        func_02058f10(2, 7430, p->unk_0118,
                      (height - (size >> 12)) * ((p->unk_0044.unk_0008 << 12) / (total - visible)) >> 12, 1,
                      size >> 12, 3);
    }
    cur = p->unk_0044.unk_0010 - p->unk_0044.unk_0008;
    if (p->unk_0000 == 24 && !Unk0bc1a8_IsSlotEmptyOrFlag8(2)) {
        func_02057df8();
        Unk0bd5f0_DrawHeader(p, buf);
        if (p->unk_00c0[cur] != 0 || Unk0bd5f0_IsSpecialId(p->unk_0110)) {
            func_0205dee8(2, p->unk_003c, 9, 0, cur * 13, 1.0f, 1.0f, 0, 1.0f, 4);
        }
        func_02057fd8();
        func_02057e18(func_020ddf38(data_0215f05c.unk_0018));
        func_02058f10(2, 7429, 0, cur * 13, 103, 12, 5);
        func_02057e18(31);
    } else if (p->unk_0000 == 22) {
        u8 sel = p->unk_0110;
        if (sel == 3 || sel == 15 || sel == 11 || sel == 12 || sel == 13 || sel == 7 ||
            (sel == 25 && p->unk_0184 != 0)) {
            func_02057df8();
            Unk0bd5f0_DrawHeader(p, buf);
        }
        sel = p->unk_0110;
        if ((sel == 9 && p->unk_0008 == 1) || sel == 3 || sel == 15 || sel == 11 || sel == 12 ||
            sel == 13 || sel == 7 || (sel == 25 && p->unk_0184 != 0)) {
            func_02057df8();
            func_0205dee8(2, p->unk_003c, 9, 0, cur * 13, 1.0f, 1.0f, 0, 1.0f, 4);
        }
    } else if (p->unk_0000 == 4) {
        u8 level;
        func_02057df8();
        Unk0bd5f0_DrawHeader(p, buf);
        level = p->unk_01bc * 24 / 16;
        if (level >= 1) {
            func_02057524(6);
            func_02057fd8();
            func_02057e18(level);
            func_02057d54(0, 0, 0, 256, 192, 21);
            func_02057e18(31);
            func_02057df8();
            func_02057534();
        }
    }
    if (p->unk_0000 != 24 && p->unk_0180 == 0 && p->unk_0110 == 9) {
        func_020c83a0();
    }
    if (p->unk_0114 >= 0) {
        func_02057e18(31);
        func_02057fd8();
        func_02057df8();
        func_02060dd4(buf, p->unk_0100, 0, 0, 12);
        func_02059f70(*(void **)p->unk_0100, 0, p->unk_0114 + 3, -2, buf, 0, 10);
    }
    func_02057eb8(-1);
}
```

## func_020c6888: 99.659966%, one adjacent swap

```c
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
                if (*(s32 *)((u8 *)p + 8) == 0) {
                    p->unk_0110 = 1; func_020c7304(p); restoreRow(p);
                    func_020c72a4(p->unk_0108, p->unk_0110, (u8)(p->unk_0044.unk_0010 + 100));
                    func_020e7f44(0, 14, 9, 12);
                    setDesc(&desc, 1, 1); func_020bcbc4(3, &desc);
                } else if (*(s32 *)((u8 *)p + 8) == 1) {
                    *(s32 *)((u8 *)p + 8) = 0; refreshRows(p); restoreRow(p);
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
                if ((u8)(((u8 *)record)[2] + 253) <= 1) func_0204faf0(1, Unk09974c_Unk_099cc4(record));
                else func_0204faf0(1, (*(u32 *)((u8 *)record + 4) << 12) >> 22);
                CampStatus_Unk_0dde3c(p->unk_0108, 7, 0, &p->unk_0148[p->unk_0044.unk_0010 - p->unk_0044.unk_0008], 1);
                func_020e7f44(0, 8, 9, 12);
            } else {
                s32 i;
                for (i = 0; i < *(s32 *)((u8 *)p + 0x48); i++) {
                    if (p->unk_00c0[i] && p->unk_0044.unk_0010 - p->unk_0044.unk_0008 == 0) {
                        func_020bcfc4(&p->unk_0044, i); break;
                    }
                }
                func_0204faf0(10, p->unk_0148[p->unk_0044.unk_0010 - p->unk_0044.unk_0008]);
                CampStatus_Unk_0dde3c(p->unk_0108, 10, 1, &p->unk_0148[p->unk_0044.unk_0010 - p->unk_0044.unk_0008], 1);
                func_020e7f44(0, 0, 9, 12);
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
```

## func_020bf240: 99.45491%, state-8 scheduling

```c
/* Borrowed kind-0 view; signed transition coordinates and selection sentinels
   follow the signed comparisons in the original update callback. */
typedef struct ListUpdate {
    s32 state, next, mode, kind;
    void *res[2];
    Unk0bd5f0Anim *anim[2];
    Unk0bd5f0SubObj left, right;
    s32 last, other, count, leftMode, rightMode;
    s32 positions[12];
    s32 tickLeft, tickRight, timerLeft, timerRight;
    void *text[3];
    s32 first, flag, selectedLeft, selectedRight, selectedOther;
    u8 fade; u8 pad[3];
    s32 id, index, savedRow, otherId, savedMode, refresh;
    s16 baseValue[3];
    s16 valueA[12], valueB[12]; u16 valueC[12];
} ListUpdate;
typedef struct GlobalWord { u32 value; } GlobalWord;
extern GlobalWord data_0213c4fc;
s32 func_02052728(void);
void CampStatus_Unk_0dd308(s32 *positions, s32 step, s32 count, s32 *tick, s32 *timer);
void func_02096958(s32 index);
void func_020bcacc(u32 kind, Unk0bd5f0InputDescriptor *d);
void func_020bc9f4(u32 kind, Unk0bd5f0InputDescriptor *d);
s32 func_0205ca48(void *animation);
s32 func_0209993c(s32 id);
/* Kind-0 descriptor update: advances row transitions, restores selections after
   animations, posts synchronous descriptors and caches mapped record values. */
void func_020bf240(void *obj)
{
    ListUpdate *p = obj;
    switch (p->state) {
    case 4: {
        s32 i;
        if (func_02052728()) break;
        if (p->leftMode == 1) CampStatus_Unk_0dd308(p->positions, -15, 5, &p->tickLeft, &p->timerLeft);
        if (p->rightMode == 6) CampStatus_Unk_0dd308(p->positions + 5, -15, 7, &p->tickRight, &p->timerRight);
        for (i = 0; i < 12; i++) if (p->positions[i] > 0) break;
        if (i == 12 && p->tickLeft >= 10 && p->tickRight >= 10) p->state = p->next;
        break;
    }
    case 15:
        if (++p->fade > 16) p->fade = 16;
        break;
    case 7: case 9: case 11: {
        Unk0bd5f0WorkArea *w;
        s32 row;
        if (p->selectedLeft >= 0 && ((s32 *)((u8 *)p + 0x70))[p->selectedLeft] < 150) ((s32 *)((u8 *)p + 0x70))[p->selectedLeft] += 15;
        if (p->selectedRight >= 0 && ((s32 *)((u8 *)p + 0x84))[p->selectedRight] < 150) ((s32 *)((u8 *)p + 0x84))[p->selectedRight] += 15;
        if (p->selectedOther >= 0 && ((s32 *)((u8 *)p + 0x84))[p->selectedOther] < 150) ((s32 *)((u8 *)p + 0x84))[p->selectedOther] += 15;
        if (p->selectedLeft >= 0 && ((s32 *)((u8 *)p + 0x70))[p->selectedLeft] < 150) break;
        if (p->selectedRight >= 0 && ((s32 *)((u8 *)p + 0x84))[p->selectedRight] < 150) break;
        if (p->selectedOther >= 0 && ((s32 *)((u8 *)p + 0x84))[p->selectedOther] < 150) break;
        w = (Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea();
        row = p->right.unk_0010;
        if (p->state == 7) {
            ((s8 *)w + 0x353)[p->selectedLeft] = w->unk_0348[row];
            p->state = 8; func_020c1414(obj, p->text[0]);
        }
        if (p->state == 9) {
            Unk0bd5f0InputDescriptor d;
            ((s8 *)w + 0x353)[p->selectedLeft] = -1;
            p->state = 10; func_020c1414(obj, p->text[0]);
            clearDesc(&d); setDesc(&d, 1, 2); setDesc(&d, 7, 12); func_020bcbc4(3, &d);
        }
        if (p->state == 11) {
            Unk0bd5f0InputDescriptor d;
            p->state = 12;
            clearDesc(&d); setDesc(&d, 1, 2); setDesc(&d, 7, 12); func_020bcbc4(3, &d);
        }
        break;
    }
    case 8: case 10: case 12:
        if (p->selectedLeft >= 0 && ((s32 *)((u8 *)p + 0x70))[p->selectedLeft] > 0) ((s32 *)((u8 *)p + 0x70))[p->selectedLeft] -= 15;
        if (p->selectedRight >= 0 && ((s32 *)((u8 *)p + 0x84))[p->selectedRight] > 0) ((s32 *)((u8 *)p + 0x84))[p->selectedRight] -= 15;
        if (p->selectedOther >= 0 && ((s32 *)((u8 *)p + 0x84))[p->selectedOther] > 0) ((s32 *)((u8 *)p + 0x84))[p->selectedOther] -= 15;
        if (p->selectedLeft >= 0 && ((s32 *)((u8 *)p + 0x70))[p->selectedLeft] > 0) break;
        if (p->selectedRight >= 0 && ((s32 *)((u8 *)p + 0x84))[p->selectedRight] > 0) break;
        if (p->selectedOther >= 0 && ((s32 *)((u8 *)p + 0x84))[p->selectedOther] > 0) break;
        if (p->state == 8) {
            u32 value;
            u32 saved = data_0213c4fc.value;
            p->state = 22; p->fade = 0;
            value = saved;
            Unk0bd5f0_Unk_0c7f70(12, 11, &value, 1);
            Unk0a0ce4_Unk_0a0da4(33);
        }
        if (p->state == 10) { p->state = 17; p->mode = 25; p->kind = 31; }
        if (p->state == 12) {
            s32 first = p->right.unk_0008;
            Unk0bd5f0WorkArea *w = (Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea();
            func_02096958(*((s8 *)(p->selectedRight + (s32)w) + first + 0x348));
            func_020c1770(obj); func_020c1414(obj, p->text[0]);
            p->state = 17; p->kind = 32;
            if (p->selectedLeft >= 0) func_020bcfc4(&p->right, 0);
            if (p->mode == 26) {
                if (*(s32 *)((u8 *)&p->right + 4) <= 0) p->mode = 25;
                else {
                    Unk0bd5f0InputDescriptor d;
                    clearDesc(&d); setDesc(&d, 1, 2);
                    setDesc(&d, 7, ((Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea())->unk_0348[0]);
                    func_020bcbc4(3, &d);
                }
            }
            if (p->count <= 0) {
                Unk0bd5f0InputDescriptor d;
                clearDesc(&d); setDesc(&d, 3, 9); func_020bcacc(2, &d);
                clearDesc(&d); func_020bc9f4(1, &d);
                Unk0a0ce4_Unk_0a0da4(2);
            }
        }
        break;
    case 22:
        if (++p->fade > 16) {
            p->state = 17; p->mode = 26; p->kind = 30; p->flag = 1; p->last = -1;
        }
        break;
    case 23:
        if (p->kind == 36) {
            if (func_0205ca48(p->anim[0]->unk_0000)) break;
            p->refresh = 1;
            if (Unk0f90dc_Unk_0f90dc(p->index, p->otherId)) {
                Unk065e88_SetFlag3a(p->anim[0], 0); p->state = 17;
            } else {
                Unk0bd5f0InputDescriptor d;
                func_020c1990((s16)p->index); p->kind = 38;
                if (p->savedMode == 25) { p->mode = 25; func_020bcfc4(&p->left, p->savedRow); }
                else if (p->savedMode == 26) { p->mode = 26; func_020bcfc4(&p->left, 3); func_020bcfc4(&p->right, p->savedRow); }
                func_020c1d88(obj);
                clearDesc(&d); setDesc(&d, 3, 9); func_020bcacc(2, &d);
                clearDesc(&d); setDesc(&d, 1, 1); func_020bc9f4(1, &d);
            }
            func_020c1b94(obj); func_020c1c4c(obj);
        } else if (p->kind == 34) {
            if (func_0205ca48(p->anim[0]->unk_0000)) break;
            p->refresh = 1;
            if (func_0209993c(p->id) > 0) { Unk065e88_SetFlag3a(p->anim[0], 0); p->state = 17; }
            else {
                Unk0bd5f0InputDescriptor d;
                clearDesc(&d); setDesc(&d, 3, 10); func_020bcacc(2, &d); func_020bc9f4(1, &d);
            }
            func_020c1b94(obj); func_020c1c4c(obj);
        }
        break;
    case 24:
        if (p->kind == 35) {
            if (func_0205ca48(p->anim[1]->unk_0000)) break;
            p->refresh = 1;
            if (Unk0f90dc_Unk_0f90dc(p->index, p->otherId)) {
                Unk065e88_SetFlag3a(p->anim[1], 0); p->state = 17;
            } else {
                Unk0bd5f0InputDescriptor d;
                func_020c1990((s16)p->index); p->kind = 38;
                if (p->savedMode == 25) { p->mode = 25; func_020bcfc4(&p->left, p->savedRow); }
                else if (p->savedMode == 26) { p->mode = 26; func_020bcfc4(&p->left, 3); func_020bcfc4(&p->right, p->savedRow); }
                func_020c1d88(obj);
                clearDesc(&d); setDesc(&d, 3, 9); func_020bcacc(2, &d);
                clearDesc(&d); setDesc(&d, 1, 1); func_020bc9f4(1, &d);
            }
            func_020c1b94(obj); func_020c1c4c(obj);
        } else if (p->kind == 33) {
            if (func_0205ca48(p->anim[1]->unk_0000)) break;
            p->refresh = 1;
            if (func_0209993c(p->id) > 0) { Unk065e88_SetFlag3a(p->anim[1], 0); p->state = 17; }
            else {
                Unk0bd5f0InputDescriptor d;
                clearDesc(&d); setDesc(&d, 3, 10); func_020bcacc(2, &d); func_020bc9f4(1, &d);
            }
            func_020c1b94(obj); func_020c1c4c(obj);
        }
        break;
    }
    if (p->refresh) {
        Unk0bd5f0WorkArea *w = (Unk0bd5f0WorkArea *)Unk02e000_GetWorkArea();
        s32 i;
        p->baseValue[0] = w->unk_001c;
        p->baseValue[1] = w->unk_001e;
        p->baseValue[2] = *(u16 *)((u8 *)w + 0x6c);
        for (i = 0; i < 12; i++) {
            if (w->unk_0348[i] >= 0) {
                p->valueA[w->unk_0348[i]] = w->unk_0078[w->unk_0348[i]].unk_001a;
                p->valueB[w->unk_0348[i]] = w->unk_0078[w->unk_0348[i]].unk_001c;
                p->valueC[w->unk_0348[i]] = w->unk_0078[w->unk_0348[i]].unk_0030;
            }
        }
    }
}
```

## func_020c5094: 98.30605%, missing setter temporaries

```c
s32 Unk02f078_GetEntry5e12Bit0(s32 index);
void func_0205cac0(void *animation);
void Unk0bc1a8_Unk_0bc9b4(u32 slot, u32 flag);
s32 Unk0bc1a8_IsSlotEmpty(u32 slot);
s32 func_0209b720(void);
s32 func_0203546c(u16 *out, u32 capacity, u16 id);
s32 Unk02f2a8_Unk_03550c(u16 *out, u32 capacity, u16 id);
void *Unk0cb32c_Unk_0cb54c(void);
extern u8 data_02176bb8[];
void CampStatus_Unk_0d51cc(void);
void Unk0e7ac4_Unk_0e8000(u32 value);
void func_0205e53c(u32 value);
void Unk0bc1a8_SetFlag4Inv(void *obj, u32 flag);
void Unk0bcef4_Unk_0bd388(void *dest, Unk0bd5f0SubObj *source);
/* Kind-3 descriptor update; owns stack descriptors only during synchronous
   calls and borrows its screen allocation, including fade byte +0x1bc. */
void func_020c5094(void *obj)
{
    Unk0bd5f0SelectObj *p = obj;
    switch (p->unk_0000) {
    case 20:
        if (func_02052728()) break;
        if (p->unk_0114 < 0) p->unk_0114 += 11;
        if (p->unk_0118 < 0) p->unk_0118 += 11;
        if (p->unk_011c < 10) {
            p->unk_011c++;
            *(float *)&p->unk_0120 = (float)p->unk_011c / 10.0f;
        }
        if (p->unk_0118 >= 0 && p->unk_0114 >= 0 && p->unk_011c >= 10) {
            p->unk_0000 = p->unk_0004;
            if (p->unk_0180) p->unk_0180 = 0;
            if (p->unk_0110 == 16) {
                s32 i;
                for (i = 0; i < 64; i++) {
                    if (Unk02f078_GetEntry5e12Bit0(i)) {
                        Unk065e88_SetFlag3a(p->unk_019c, 1);
                        func_0205cac0(p->unk_019c->unk_0000); break;
                    }
                }
            }
        }
        break;
    case 1:
        if (func_02052728()) break;
        Unk0bc1a8_Unk_0bc9b4(0, 0); Unk0bc1a8_Unk_0bc9b4(1, 0);
        Unk0bc1a8_Unk_0bc9b4(3, 0); Unk0bc1a8_Unk_0bc9b4(10, 0);
        Unk0bc1a8_Unk_0bc504(p, 0);
        break;
    case 5: {
        Unk0bd5f0InputDescriptor d;
        if (func_02052728()) break;
        clearDesc(&d);
        if (p->unk_0110 == 21) {
            func_020e7f44(6, 8, 0, 12);
            setDesc(&d, 3, 2); Unk0bc1a8_Unk_0bc928(6, 2, &d);
            Unk0bd5f0_Unk_0c8510((Unk0bd5f0Obj *)p, 6);
        } else {
            switch (p->unk_0044.unk_0010) {
            case 0: p->unk_0110 = 19; func_020e7f44(2, 8, 9, 12); setDesc(&d, 3, 0); break;
            case 1: p->unk_0110 = 20; func_020e7f44(3, 8, 9, 12); setDesc(&d, 3, 1); break;
            }
            Unk0bc1a8_Unk_0bc928(6, 2, &d);
            Unk0bd5f0_Unk_0c8510((Unk0bd5f0Obj *)p, 6);
        }
        break;
    }
    case 2: {
        Unk0bd5f0InputDescriptor d;
        if (func_02052728()) break;
        clearDesc(&d);
        switch (p->unk_0044.unk_0010) {
        case 0: setDesc(&d, 7, 2); func_020e7f44(1, 8, 9, 12); break;
        case 1: setDesc(&d, 7, 4); func_020e7f44(0, 8, 9, 12); break;
        }
        func_020bcbc4(11, &d);
        clearDesc(&d); setDesc(&d, 2, 1);
        func_020bc9f4(0, &d); func_020bc9f4(2, &d); func_020bc9f4(1, &d);
        break;
    }
    case 3: if (!func_02052728()) p->unk_0000 = p->unk_0004; break;
    case 8: {
        Unk0bd5f0InputDescriptor d;
        if (func_02052728()) break;
        clearDesc(&d); setDesc(&d, 2, 1); setDesc(&d, 3, 1);
        func_020bc9f4(0, &d); func_020bc9f4(2, &d); func_020bc9f4(1, &d); func_020bc9f4(3, &d);
        Unk0bc1a8_Unk_0bc9b4(10, 0);
        if (!p->unk_0170) Unk0bc1a8_Unk_0bc9b4(3, 0);
        p->unk_0000 = 9;
        break;
    }
    case 9: {
        Unk0bd5f0InputDescriptor d;
        s32 kind;
        u16 first[16], second[6];
        if (!Unk0bc1a8_IsSlotEmpty(10)) break;
        clearDesc(&d);
        kind = func_0209b720();
        if (kind == 1) {
            func_02008644(0, first, 32); func_02008644(0, second, 12);
            if (func_0203546c(first, 16, *(u16 *)((u8 *)Unk02e000_GetWorkArea() + 0x35c))) setDesc(&d, 7, (u32)first);
            if (Unk02f2a8_Unk_03550c(second, 6, *(u16 *)((u8 *)Unk02e000_GetWorkArea() + 0x35c))) setDesc(&d, 8, (u32)second);
        } else if (kind == 2) setDesc(&d, 7, (u32)Unk0cb32c_Unk_0cb54c());
        else setDesc(&d, 7, (u32)data_02176bb8);
        Unk0bc1a8_Unk_0bc928(36, 2, &d);
        break;
    }
    case 10: {
        Unk0bd5f0InputDescriptor d;
        if (!Unk0bc1a8_IsSlotEmpty(10)) break;
        if (p->unk_0170) {
            p->unk_0000 = 22; p->unk_0170 = 0;
            Unk0bc1a8_Unk_0bc9b4(0, 0); Unk0bc1a8_Unk_0bc9b4(1, 0);
            Unk0bc1a8_Unk_0bc9b4(3, 0); Unk0bc1a8_Unk_0bc9b4(10, 0);
            Unk0bc1a8_Unk_0bc504(p, 0);
            break;
        }
        func_020bc9f4(0, 0); func_020bc9f4(1, 0); CampStatus_Unk_0d51cc();
        clearDesc(&d); setDesc(&d, 3, 2); setDesc(&d, 5, 0);
        Unk0bc1a8_Unk_0bc928(3, 0, &d); Unk0bc1a8_Unk_0bc928(10, 0, 0);
        func_020bc9f4(3, 0); func_020bc9f4(10, 0);
        clearDesc(&d); setDesc(&d, 1, 1); func_020bcbc4(3, &d);
        func_020e7f44(0, 0, 9, 12);
        clearDesc(&d); setDesc(&d, 1, 1); func_020bcbc4(10, &d);
        func_020525cc(0); p->unk_0000 = 11;
        break;
    }
    case 11:
        if (!func_02052728()) { p->unk_0000 = 22; restoreRow(p); refreshRows(p); }
        break;
    case 12: {
        Unk0bd5f0InputDescriptor d;
        if (func_02052728()) break;
        clearDesc(&d); setDesc(&d, 2, 1); setDesc(&d, 3, 1);
        func_020bc9f4(0, &d); func_020bc9f4(2, &d); func_020bc9f4(1, &d); func_020bc9f4(3, &d);
        clearDesc(&d); setDesc(&d, 3, 0); Unk0bc1a8_Unk_0bc928(38, 2, &d);
        p->unk_0000 = 13;
        break;
    }
    case 14: {
        Unk0bd5f0InputDescriptor d;
        func_020bc9f4(0, 0); func_020bc9f4(1, 0); func_020bc9f4(3, 0); func_020bc9f4(10, 0);
        func_020e7f44(0, 14, 9, 12); Unk0e7ac4_Unk_0e8000(1);
        clearDesc(&d); setDesc(&d, 1, 1); func_020bcbc4(10, &d);
        func_020525cc(0); p->unk_0000 = 15; func_0205e53c(0);
        break;
    }
    case 15: if (!func_02052728()) p->unk_0000 = 24; break;
    case 16: {
        Unk0bd5f0InputDescriptor d;
        if (func_02052728()) break;
        clearDesc(&d); setDesc(&d, 2, 1); setDesc(&d, 3, 1);
        func_020bc9f4(0, &d); func_020bc9f4(2, &d); func_020bc9f4(1, &d); func_020bc9f4(3, &d);
        Unk0bc1a8_Unk_0bc9b4(10, 0); Unk0bc1a8_Unk_0bc9b4(3, 0);
        p->unk_0000 = 17;
        break;
    }
    case 17: {
        Unk0bd5f0InputDescriptor d;
        if (!Unk0bc1a8_IsSlotEmpty(10)) break;
        clearDesc(&d); setDesc(&d, 3, 0); Unk0bc1a8_Unk_0bc928(40, 2, &d);
        break;
    }
    case 18: {
        Unk0bd5f0InputDescriptor d;
        if (!Unk0bc1a8_IsSlotEmpty(40) || !Unk0bc1a8_IsSlotEmpty(10)) break;
        func_020bc9f4(0, 0); func_020bc9f4(1, 0); CampStatus_Unk_0d51cc();
        clearDesc(&d); setDesc(&d, 3, 2); setDesc(&d, 5, 0);
        Unk0bc1a8_Unk_0bc928(3, 0, &d); Unk0bc1a8_Unk_0bc928(10, 0, 0);
        func_020bc9f4(3, 0); func_020bc9f4(10, 0);
        clearDesc(&d); setDesc(&d, 1, 1); func_020bcbc4(3, &d);
        func_020e7f44(0, 0, 9, 12);
        clearDesc(&d); setDesc(&d, 1, 1); func_020bcbc4(10, &d);
        p->unk_01a0 = 0; func_020525cc(0); p->unk_0000 = 19;
        break;
    }
    case 19:
        if (!func_02052728()) { p->unk_0000 = 22; restoreRow(p); refreshRows(p); }
        break;
    case 4:
        if (++*((u8 *)p + 0x1bc) > 16) *((u8 *)p + 0x1bc) = 16;
        break;
    }
    if (p->unk_01a4 && --p->unk_01a4 == 0) Unk0bc1a8_SetFlag4Inv(p, 1);
    Unk0bcef4_Unk_0bd388(p->unk_0060, &p->unk_0044);
}
```
