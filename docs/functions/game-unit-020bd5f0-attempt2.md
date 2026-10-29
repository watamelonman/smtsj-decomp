# M1-T1140 attempt 2: complete nonmatching scratch candidates

These are experiments, **not matched production implementations**. The original
delink remains active for all three functions. Each body was reconstructed in
full from the original ARM instructions, compiled with MWCC 2.0/sp1p5 using the
project flags, and compared against `build/delinks/src/game/unit_020bd5f0.o`.
No assembly or instruction data is embedded in these candidates.

To reconstruct a candidate, copy `src/game/unit_020bd5f0.c` to a temporary file,
append the shared context below, then append exactly one candidate. For the
message candidate only, change its earlier declaration to
`extern void func_020c6888(void *, const void *);` and explicitly cast its
assignment in `func_020c2578` to the descriptor's existing `void (*)(void *)`
slot. That cast describes stored callback addresses; it does not invoke one.
Do not replace the production source with a candidate until it matches.

Compile/compare a reconstructed temporary file with:

```sh
python3 tools/hand/cmp.py func_020c6888 /tmp/candidate.c
./objdiff-cli diff -1 build/delinks/src/game/unit_020bd5f0.o -2 /tmp/handwork/c/t.o func_020c6888 -o /tmp/candidate-diff.json
```

Substitute the selected function name for each command. `cmp.py` tests exact
instructions and relocation targets; the objdiff percentage alone does not
prove equality. The shared context's inline helpers reproduce the two-byte
mask/sixteen-slot initialization and the observed row-stack restoration.
The type views are borrowed observations, not established domain identities.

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

## func_020c6888: 2,588 bytes, objdiff 99.659966%

The initial complete candidate was 2,532 bytes. Splitting message-4 values 1
and 2 into separate arms gave 2,576 bytes. The outgoing kind-6 provider actually
receives a third pointer argument in r2; supplying `&next` preserved its mask
stores and restored the original 2,588-byte size. Explicit selector branches
and the unsigned-byte `+253` classification then matched all but two words.

The best candidate differs only at offsets +0x7b8/+0x7bc: the ROM computes
its selected-id address before loading the output object, whereas MWCC loads
the output object first. Both orders produce the same arguments, but they fail
exact matching. Trials using an explicit selected-id pointer, pointer addition,
byte-offset address arithmetic, signed/unsigned index fields and casts,
volatile output loads, borrowed text/byte/word pointer types, scalar provider
parameter types, inline submission wrappers with reordered parameters, and
moving the collector definition after the dispatcher retained this swap or
introduced further differences. Nothing from those trials is installed.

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

## func_020bf240: 2,972 bytes, objdiff 99.45491%

The first complete body was 3,028 bytes (95.55855%). Accessing the transition
banks at +0x70/+0x84 before indexing removed twelve unnecessary index additions;
indexing the signed mapping at +0x353 avoided two further subtractions.
Moving the selected-row read before the state-7 test and preserving the pointer
addition order in the state-12 lookup reproduced those instruction sequences.
The resulting body has the original 552-byte stack frame and 2,972-byte size.

Remaining differences are in the state-8 arm near +0x440: the global-pointer
load, global-word load, state store and fade-byte store are scheduled/allocated
differently. Trials covered local global pointers versus local saved words,
initialization before/between/after the state/fade assignments, array globals
of byte/word/signed-word/pointer types, and volatile combinations for those
three accesses. None reproduced the original sequence. The descriptor branches,
selection restoration and final twelve-record cache loop otherwise compare
instruction-for-instruction, including their relocation targets.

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

## func_020c5094: 3,328 bytes, objdiff 98.30605%

The complete switch covers states 1..5, 8..12 and 14..20 plus the unconditional
countdown and subobject update. The float division, inclusive 64-entry search,
resource-slot operations, temporary halfword buffers, selection restoration and
fade saturation are implemented. It compiles with a 724-byte local stack frame;
the ROM reserves 768 bytes and also pushes r3 for alignment.

The original keeps eleven four-byte setter temporaries at sp+0..40; the value
setter used here eliminates them. For example, state 2's slot-7 values 2 and 4
are separately stored at sp+40 and sp+36 in the original, then copied into the
outgoing descriptor. The candidate only writes the descriptor. A second full
compile replaced each constant-valued setter with a typed `const u32 *`
setter fed by its own initialized local; MWCC still eliminated the locals
and produced the same 3328-byte body and 98.30605% result. This accounts
for the 44-byte frame and body-size differences and shifts every descriptor
and halfword-buffer offset. The float-transition and restoration instruction
sequences agree after accounting for offsets. A human scratch should first
recover the setter's address-escape contract; adding unused padding or stores
would conceal rather than resolve that missing source-level contract.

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
