/*
 * src/CampStatus.c: matched functions (see docs). Bodies marked 'decompiler-derived' were
 * lifted from Ghidra output and cleaned; field meanings are not known yet.
 */
#include "CampStatus.h"
/* Draw the five stat rows (order +4, +8, +5, +6, +7) via CampStatus_Unk_0dab5c, with the add values
 * when add is given. The first time all ten shown values equal unk_0118, set unk_0114 and
 * call func_020bc9f4(3, 0) / func_020bcacc(unk_0014, 0). */
void CampStatus_Unk_0da0e0(CampStatusWork *work, const CampStatusStats *cur, const CampStatusStats *next,
                   const CampStatusStats *add, u32 arg5)
{
    if (add == 0) {
        CampStatus_Unk_0dab5c(work, cur->unk_04, next->unk_04, 0, 0, arg5);
        CampStatus_Unk_0dab5c(work, cur->unk_08, next->unk_08, 0, 1, arg5);
        CampStatus_Unk_0dab5c(work, cur->unk_05, next->unk_05, 0, 2, arg5);
        CampStatus_Unk_0dab5c(work, cur->unk_06, next->unk_06, 0, 3, arg5);
        CampStatus_Unk_0dab5c(work, cur->unk_07, next->unk_07, 0, 4, arg5);
    } else {
        CampStatus_Unk_0dab5c(work, cur->unk_04, next->unk_04, add->unk_04, 0, arg5);
        CampStatus_Unk_0dab5c(work, cur->unk_08, next->unk_08, add->unk_08, 1, arg5);
        CampStatus_Unk_0dab5c(work, cur->unk_05, next->unk_05, add->unk_05, 2, arg5);
        CampStatus_Unk_0dab5c(work, cur->unk_06, next->unk_06, add->unk_06, 3, arg5);
        CampStatus_Unk_0dab5c(work, cur->unk_07, next->unk_07, add->unk_07, 4, arg5);
    }
    if (work->unk_0114 != 0) {
        return;
    }
    if (work->unk_0118[0] == cur->unk_04 && work->unk_0118[1] == cur->unk_08 &&
        work->unk_0118[2] == cur->unk_05 && work->unk_0118[3] == cur->unk_06 &&
        work->unk_0118[4] == cur->unk_07 && work->unk_0118[5] == next->unk_04 &&
        work->unk_0118[6] == next->unk_08 && work->unk_0118[7] == next->unk_05 &&
        work->unk_0118[8] == next->unk_06 && work->unk_0118[9] == next->unk_07) {
        work->unk_0114 = 1;
        func_020bc9f4(3, 0);
        func_020bcacc(work->unk_0014, 0);
    }
}
u32 CampStatus_GetUnkField1c(CampStatusWork *work) { return work->unk_001c; }
int CampStatus_GetTableByte(u32 i)
{
    if (i >= 49) {
        i = 0;
    }
    return data_0213c60c[i];
}
/* Read the cached word at +0x7494 (shape only; purpose not evidenced). */
u32 CampStatus_GetUnkField7494(CampStatusTableWork *work)
{
  return work->unk_7494;
}
/* decompiler-derived */
int CampStatus_Unk_0d34e4(int *arg0,int arg1)
{
  if (arg1 < arg0[7]) {
    return *arg0 + *(int *)(arg0[6] + arg1 * 4) * 2;
  }
  return 0;
}
/* decompiler-derived */
void CampStatus_Unk_0d3510(int *arg0)
{
  int value;
  value = *arg0;
  *arg0 = value + 1;
  if (value + 1 < arg0[1]) {
    return;
  }
  arg0[2] = 0;
  func_02061424();
}
/* Start a 12-byte CampStatus_Unk_0d3510 task for obj and return the handle from func_020614b0. */
u32 CampStatus_Unk_0d353c(void *obj)
{
    u32 handle;
    CampStatusTimer *t;
    func_020614b0(&handle);
    t = func_020611dc(CampStatus_Unk_0d3510, 0, 0, 0, 12, 0, 0, 0);
    if (t != 0) {
        t->count = 0;
        t->limit = Unk06ae94_Unk_06aeec(obj);
        t->unk_08 = Unk06ae94_Unk_06aed4(obj);
        Unk09d060_Unk_09d170(t);
        func_020615ec(&handle, t);
    }
    return handle;
}
/* Read the current (x, y) offset pair of obj's frame, if it has one. Returns 0 when
 * func_02061698 says obj is not active (outputs stay 0), otherwise 1. */
int CampStatus_Unk_0d35c0(void *obj, s32 *x, s32 *y)
{
    CampStatusFrame *f;
    *x = 0;
    *y = 0;
    if (func_02061698(obj) == 0) {
        return 0;
    }
    f = func_020616c0(obj);
    if (f->offsets != 0) {
        CampStatusOffset *o = &f->offsets[f->index];
        *x = o->x;
        *y = o->y;
    }
    return 1;
}
/* Fill the module's callback table: work size 620, then the six handlers (0x0c..0x20). */
void CampStatus_Unk_0d3624(CampStatusOps *o)
{
    o->size = 620;
    o->unk_04 = 4;
    o->fn_0c = CampStatus_Unk_0d5644;
    o->fn_10 = CampStatus_Unk_0d5d44;
    o->fn_14 = CampStatus_Unk_0d6120;
    o->fn_18 = CampStatus_Unk_0d6948;
    o->fn_1c = CampStatus_Unk_0d6a24;
    o->fn_20 = func_020d3680;
}
void CampStatus_Copy12c(void *src);
void CampStatus_Copy168(const CampStatusPairs6 *src);
void CampStatus_Copy176(const CampStatusPairs5 *src);
void func_020d3680(CampStatusWork *work, CampStatusEvent *event)
{
    CampStatusRequest req;
    u32 ids1[6];
    u8 buf1[60];
    CampStatusSavedRecord rec;
    u32 ids10[4];
    CampStatusGrowth copy;
    u32 ids3[3];
    u16 ids6[6];
    u32 ids19[3];
    u8 buf2[60];
    CampStatusGrowth values;
    CampStatusPlayer *player;
    s16 hpBonus;
    s16 mpBonus;
    CampStatusRequest *payload;
    u8 oldMode;
    payload = &event->payload;
    work->unk_01a0 = 0;
    work->unk_00f8 = 1;
    work->unk_01ac = 0;
    work->unk_01b0 = 0;
    u32 value[1] = {0};
    switch (event->kind) {
    case 0:
        if (CampStatus_ReadPayload(payload, 5, value) && value[0] == 1) {
            work->unk_018c = 1;
            Unk05b82c_Unk_05b82c(0x39);
            work->unk_001c = func_0205dcd4(data_021506a4, 1);
        }
        CampStatus_Unk_0dc6c0();
        if (CampStatus_ReadPayload(payload, 3, value)) {
            work->unk_0014 = value[0];
        } else {
            work->unk_0014 = 0xffff;
        }
        if (CampStatus_ReadPayload(payload, 4, value) && value[0] == 0x1b) {
            u32 i;
            work->unk_00f4 = 1;
            work->unk_0114 = 1;
            for (i = 0; i < 10; i++) {
                work->unk_00fc[i] = 0;
            }
            work->unk_0110 = 1.0f;
            func_0205c408(work->unk_0024[2]->link, 2);
            func_0205c6e0(work->unk_0024[2]->link);
            Unk065e88_SetFlag3a(work->unk_0024[2], 1);
            work->unk_0024[2]->unk_0024 = 3;
        }
        break;
    case 3:
        if (CampStatus_ReadPayload(payload, 3, value)) {
            if (value[0] == 12) {
                if (CampStatus_ReadPayload(payload, 1, value)) {
                    work->unk_0014 = value[0];
                }
                work->unk_0008 = 1;
                work->unk_00e8 = 1;
                work->unk_00f0 = 0;
                if (work->unk_0000 == 0xf) {
                    work->unk_00f0 = work->unk_00f1;
                }
                CampStatus_Unk_0dbf6c(work);
                Unk0a0ce4_Unk_0a0da4(9);
                if (work->unk_0268 != 0) {
                    Unk065e88_SetFlag3a(work->unk_0024[21], 0);
                }
                if (Unk0e8228_IsSet_data_02176cdc() != 0 && Unk0e7ac4_Unk_0e8060() == 0) {
                    func_020e7f44(0, 0, 0, 0xc);
                }
            }
            else if (value[0] == 4) {
                if (CampStatus_ReadPayload(payload, 1, value)) {
                    work->unk_0014 = value[0];
                }
                work->unk_0008 = 1;
                work->unk_01a0 = 1;
                work->unk_00f0 = 0;
                CampStatus_Unk_0dc4a8(work);
                CampStatus_Unk_0dc540(work);
                work->unk_00f8 = 0;
                work->unk_00fc[8] = 0x3c;
                Unk0a0ce4_Unk_0a0da4(9);
                func_020e7f44(0, 0, 0, 0xc);
            }
            else if (value[0] == 5 || value[0] == 8) {
                work->unk_0000 = (u8)value[0];
                if (CampStatus_ReadPayload(payload, 1, value)) {
                    work->unk_0014 = value[0];
                }
                work->unk_024a = -1;
                work->unk_0008 = 0;
                work->unk_00e8 = 0;
                Unk065e88_SetFlag3a(work->unk_0084[0].obj, 0);
                Unk065e88_SetFlag3a(work->unk_0084[1].obj, 0);
                work->unk_0084[0].unk_14 = 0;
                work->unk_0084[1].unk_14 = 0;
                work->unk_0004 = 0;
                work->unk_00f4 = 0;
                work->unk_00fc[1] = -0xa0;
                work->unk_00fc[8] = 0x3c;
                Unk065e88_SetFlag3a(work->unk_0024[11], 1);
                func_0205cac0(work->unk_0024[11]->link);
                if (work->unk_0000 == 8) {
                    work->unk_00da = 0;
                } else {
                    Unk05ae50_Unk_05afd8(0x8000);
                    func_020a19b4(work->unk_01b4, 1);
                    FIELD(u32, work->unk_01b4, 0xc) = 0;
                    func_020a1a24(work->unk_01b4);
                    if (work->unk_0250 != 0) {
                        func_020a1b68(work->unk_01b4, work->unk_00cc->unk_0036, 0);
                    } else {
                        func_020a1b68(work->unk_01b4, work->unk_00da, 0);
                    }
                    Unk0a163c_Unk_0a21f8(work->unk_01b4);
                }
            }

            work->unk_01a4 = 1;
        }
        break;
    case 2:
        if (CampStatus_ReadPayload(payload, 2, value) && value[0] == 1) {
            if (work->unk_0084[0].obj != 0) {
                Unk065e88_SetFlag3a(work->unk_0084[0].obj, 0);
                Unk065e88_SetFlag3a(work->unk_0084[1].obj, 0);
            }
            if (work->unk_0024[2] != 0) {
                Unk065e88_SetFlag3a(work->unk_0024[2], 0);
            }
            Unk0bc1a8_SetFlag1Inv(work, 0);
            work->unk_0084[0].unk_14 = 0;
            work->unk_0084[1].unk_14 = 0;
        } else {
            Unk0bc1a8_SetFlag1Inv(work, 1);
            if (work->unk_0084[0].obj != 0) {
                Unk065e88_SetFlag3a(work->unk_0084[0].obj, 1);
            }
            if (work->unk_0024[2] != 0) {
                Unk065e88_SetFlag3a(work->unk_0024[2], 1);
            }
        }
        break;
    case 1:
        Unk0bc1a8_Unk_0bc504(work, 0);
        break;
    case 4:
        if (CampStatus_ReadPayload(payload, 1, value)) {
            oldMode = work->unk_0000;
            work->unk_0008 = 0;
            work->unk_00e8 = 0;
            work->unk_000e = 0;
            if (value[0] == 1) {
                oldMode = work->unk_0000;
                work->unk_0000 = (u8)value[0];
                work->unk_0004 = 0;
                u32 zero = work->unk_0004;
                work->unk_0008 = 1;
                __builtin__clear(ids1, sizeof(ids1));
                if (work->unk_024c != zero) {
                    CampStatus_Unk_0dde3c(work->unk_00b8, 0xd, 0, ids1, 1);
                    work->unk_024c = ids1[0];
                }
                if (work->unk_024a != 0) {
                    work->unk_024a = 0;
                    CampStatus_Unk_0dc184(work);
                    Unk065e88_SetFlag3a(work->unk_0084[0].obj, 0);
                    Unk065e88_SetFlag3a(work->unk_0084[1].obj, 0);
                    func_02053000(work->unk_0084[0].tex);
                    work->unk_0084[0].tex = 0;
                    work->unk_0084[0].obj->unk_0028 = -1;
                    work->unk_0084[0].obj->scale = 1.0f;
                    work->unk_0084[0].unk_14 = 1;
                    work->unk_000c = 0;
                } else {
                    if (oldMode != work->unk_0000) {
                        CampStatus_Unk_0dc184(work);
                    }
                    work->unk_0004 = 1;
                }
                break;
            }
            else if (value[0] == 14) {
                u32 icon14[1];
                u32 *picon = icon14;
                work->unk_0000 = (u8)value[0];
                icon14[0] = data_0213c568[2];
                if (work->unk_024c != icon14[0]) {
                    CampStatus_Unk_0dde3c(work->unk_00b8, 0xd, 0, picon, 1);
                    work->unk_024c = icon14[0];
                }
                CampStatus_Unk_0dc5dc(&Unk02e000_Thunk_0202e788()->unk_0012,
                    (CampStatusStats *)&work->unk_0176, &work->unk_0180);
                CampStatus_Unk_0dc184(work);
                Unk065e88_SetFlag3a(work->unk_0084[0].obj, 0);
                Unk065e88_SetFlag3a(work->unk_0084[1].obj, 0);
                func_02053000(work->unk_0084[0].tex);
                work->unk_0084[0].tex = 0;
                work->unk_0084[0].unk_14 = 0;
                work->unk_0004 = 1;
                break;
            }
            else if (value[0] == 2 || value[0] == 11 || value[0] == 21 || value[0] == 22) {
                CampStatusEntry *entry;
                oldMode = work->unk_0000;
                work->unk_0000 = (u8)value[0];
                work->unk_0004 = 0;
                work->unk_0174 = -1;
                work->unk_0250 = 0;
                if (work->unk_0000 == 0x16) {
                    work->unk_0000 = 0xb;
                    value[0] = 0xb;
                    work->unk_0250 = 1;
                }
                u32 areaIndex[1] = {0};
                CampStatus_ReadPayload(payload, 7, areaIndex);
                work->unk_0084[0].obj->unk_0028 = -1;
                work->unk_0084[0].obj->scale = 1.0f;
                if (value[0] == 0xb) {
                    work->unk_00cc = (CampStatusUnit *)work->unk_012c;
                    player = Unk02e000_Thunk_0202e788();
                    if ((((Unk0e651c_Unk_0e666c(0x400) == 0 || work->unk_0250 != 0) &&
                          player->unk_006e < work->unk_00cc->unk_0038) ||
                         work->unk_0260 != 0)) {
                        work->unk_0084[0].obj->unk_0028 = 0x5a5a5aff;
                        work->unk_0084[0].obj->scale = 0.5f;
                        work->unk_0260 = 0;
                    }
                    u32 entryId[1] = {0};
                    if (CampStatus_ReadPayload(payload, 3, entryId) && entryId[0] != 0) {
                        CampStatusWorkArea *area = Unk02e000_GetWorkArea();
                        int i;
                        int count = area->count;
                        for (i = 0; i < count; i++) {
                            s8 idx = area->indices[i];
                            if (idx < 0) {
                                continue;
                            }
                            if (work->unk_00cc->unk_0036 == area->records[idx].unk_0036) {
                                work->unk_0174 = idx;
                                break;
                            }
                        }
                    }
                } else {
                    if (areaIndex[0] >= 0xc) {
                        func_02008848(buf1, 0, 0x3c);
                        CampStatus_Copy168((CampStatusPairs6 *)(buf1 + 0x28));
                        CampStatus_Copy12c(buf1);
                        work->unk_00cc = (CampStatusUnit *)work->unk_012c;
                        work->unk_024a = -1;
                        work->unk_0008 = 1;
                        work->unk_0084[0].unk_14 = 0;
                        Unk065e88_SetFlag3a(work->unk_0084[0].obj, 0);
                        goto case4_end;
                    }
                    work->unk_00cc = Unk02e000_GetAreaRecord(areaIndex[0]);
                    if (work->unk_00cc->unk_0034 == 1 && work->unk_0000 != 0x15) {
                        work->unk_0084[0].obj->unk_0028 = 0x5a5a5aff;
                    }
                }
                entry = func_020a1428(work->unk_00cc->unk_0036);
                {
                    u16 id = work->unk_00cc->unk_0036;
                    if (id == 0) {
                        work->unk_0084[0].unk_14 = 0;
                        Unk065e88_SetFlag3a(work->unk_0084[0].obj, 0);
                        work->unk_0008 = 1;
                    } else if (work->unk_024a != id) {
                        work->unk_024a = id;
                        CampStatus_Unk_0dc240(work);
                        Unk065e88_SetFlag3a(work->unk_0084[0].obj, 0);
                        Unk065e88_SetFlag3a(work->unk_0084[1].obj, 0);
                        func_02053000(work->unk_0084[0].tex);
                        work->unk_0084[0].tex = 0;
                        work->unk_000c = entry->unk_0060;
                        if (work->unk_000c < 0) {
                            work->unk_0084[0].unk_14 = 0;
                        } else {
                            work->unk_0084[0].unk_14 = 1;
                        }
                    } else {
                        if (oldMode != work->unk_0000) {
                            CampStatus_Unk_0dc240(work);
                        }
                        work->unk_0004 = 1;
                        work->unk_0008 = 1;
                    }
                }
                break;
            }
            else if (value[0] == 15) {
                work->unk_0000 = (u8)value[0];
                u32 index15[1] = {0};
                CampStatus_ReadPayload(payload, 7, index15);
                work->unk_00cc = Unk02e000_GetAreaRecord(index15[0]);
                func_020a1428(work->unk_00cc->unk_0036);
                if (work->unk_00cc->unk_0036 == 0) {
                    Unk065e88_SetFlag3a(work->unk_0084[0].obj, 0);
                } else {
                    u32 icon15[1];
                    u32 *picon15 = icon15;
                    icon15[0] = data_0213c568[5];
                    if (work->unk_024c != icon15[0]) {
                        CampStatus_Unk_0dde3c(work->unk_00b8, 0xd, 0, picon15, 1);
                        work->unk_024c = icon15[0];
                    }
                    CampStatus_Unk_0dc5dc((CampStatusStats *)((u8 *)work->unk_00cc + 0xa),
                        (CampStatusStats *)&work->unk_0176, &work->unk_0180);
                    CampStatus_Unk_0dc240(work);
                    Unk065e88_SetFlag3a(work->unk_0084[0].obj, 0);
                    Unk065e88_SetFlag3a(work->unk_0084[1].obj, 0);
                    func_02053000(work->unk_0084[0].tex);
                    work->unk_0084[0].tex = 0;
                    work->unk_0084[0].unk_14 = 0;
                    work->unk_0004 = 1;
                    CampStatus_Copy168((CampStatusPairs6 *)work->unk_00cc->unk_0028);
                }
                break;
            }
            else if (value[0] == 20) {
                u32 old25c;
                CampStatusEntry *entry;
                u8 oldMode;
                oldMode = work->unk_0000;
                work->unk_0000 = (u8)value[0];
                work->unk_0250 = 0;
                work->unk_0004 = 0;
                u32 id20[1] = {0};
                CampStatus_ReadPayload(payload, 7, id20);
                work->unk_00da = (u16)id20[0];
                old25c = work->unk_025c;
                work->unk_025c = 0;
                if (CampStatus_ReadPayload(payload, 6, id20)) {
                    work->unk_025c = 1;
                }
                if (work->unk_00da == 0 || Unk02e000_SetRecord(work->unk_00da, &rec) == 0) {
                    work->unk_0084[0].unk_14 = 0;
                    Unk065e88_SetFlag3a(work->unk_0084[0].obj, 0);
                    work->unk_0008 = 1;
                    work->unk_024a = -1;
                } else {
                    entry = func_020a1428(work->unk_00da);
                    if (work->unk_024a != work->unk_00da) {
                        work->unk_024a = work->unk_00da;
                        CampStatus_Unk_0dc3b8(work);
                        Unk065e88_SetFlag3a(work->unk_0084[0].obj, 0);
                        Unk065e88_SetFlag3a(work->unk_0084[1].obj, 0);
                        func_02053000(work->unk_0084[0].tex);
                        work->unk_0084[0].tex = 0;
                        work->unk_0084[0].obj->unk_0028 = -1;
                        work->unk_0084[0].obj->scale = 1.0f;
                        if (work->unk_0260 != 0) {
                            work->unk_0084[0].obj->unk_0028 = 0x5a5a5aff;
                            work->unk_0084[0].obj->scale = 0.5f;
                            work->unk_0260 = 0;
                        }
                        work->unk_000c = entry->unk_0060;
                        if (work->unk_000c < 0) {
                            work->unk_0084[0].unk_14 = 0;
                        } else {
                            work->unk_0084[0].unk_14 = 1;
                        }
                    } else {
                        if (old25c != work->unk_025c || oldMode != work->unk_0000) {
                            CampStatus_Unk_0dc3b8(work);
                        }
                        work->unk_0004 = 1;
                        work->unk_0008 = 1;
                    }
                }
                break;
            }
            else if (value[0] == 3) {
                CampStatusEntry *entry;
                CampStatusRecordSet *rs;
                oldMode = work->unk_0000;
                work->unk_0000 = (u8)value[0];
                work->unk_0004 = 0;
                u32 id3[1] = {0};
                CampStatus_ReadPayload(payload, 7, id3);
                work->unk_00da = (u16)id3[0];
                entry = func_020a1428(work->unk_00da);
                rs = func_020a1740(work->unk_00da);
                if (work->unk_00da == 0) {
                    work->unk_0084[0].unk_14 = 0;
                    Unk065e88_SetFlag3a(work->unk_0084[0].obj, 0);
                    work->unk_0008 = 1;
                    work->unk_024a = -1;
                } else {
                    work->unk_0264 = 0;
                    if (rs->unk_16_2) {
                        work->unk_0264 = 1;
                    }
                    if (work->unk_024a != work->unk_00da) {
                        work->unk_024a = work->unk_00da;
                        CampStatus_Unk_0dc2ec(work);
                        Unk065e88_SetFlag3a(work->unk_0084[0].obj, 0);
                        Unk065e88_SetFlag3a(work->unk_0084[1].obj, 0);
                        func_02053000(work->unk_0084[0].tex);
                        work->unk_0084[0].tex = 0;
                        work->unk_0084[0].obj->unk_0028 = -1;
                        work->unk_0084[0].obj->scale = 1.0f;
                        work->unk_000c = entry->unk_0060;
                        if (work->unk_000c < 0) {
                            work->unk_0084[0].unk_14 = 0;
                        } else {
                            work->unk_0084[0].unk_14 = 1;
                        }
                    } else {
                        if (oldMode != work->unk_0000) {
                            CampStatus_Unk_0dc2ec(work);
                        }
                        work->unk_0004 = 1;
                        work->unk_0008 = 1;
                    }
                }
                break;
            }
            else if (value[0] == 10) {
                CampStatusEntry *entry;
                u8 *rec;
                u16 newId;
                u32 i;
                oldMode = work->unk_0000;
                work->unk_0000 = (u8)value[0];
                work->unk_0004 = 0;
                work->unk_0008 = 1;
                CampStatus_ReadPayload(payload, 7, value);
                work->unk_00d0 = (u16)value[0];
                func_02008644(0, work->unk_00d2, 8);
                if ((s32)(work->unk_00d0 + 0xfffffe66) <= 0) {
                    work->unk_0084[0].unk_14 = 0;
                    Unk065e88_SetFlag3a(work->unk_0084[0].obj, 0);
                    work->unk_024a = -1;
                } else {
                    rec = func_020e68f0(work->unk_00d0);
                    {
                        u32 count = 4;
                        u8 *dst = (u8 *)&work->unk_00d0;
                        do {
                            u8 v0 = rec[0];
                            u8 v1 = rec[1];
                            rec += 2;
                            dst[0] = v0;
                            dst[1] = v1;
                            dst += 2;
                        } while (--count);
                    }
                    entry = func_020a1428((u16)(work->unk_00d0 + 0xfffffe66));
                    work->unk_0248 = (u16)Unk09974c_Unk_0999d4(work->unk_00d0);
                    newId = work->unk_0248;
                    if (newId != 0xffff) {
                        for (i = 0; i < 4; i++) {
                            if (work->unk_00d2[i] == 0) {
                                work->unk_00d2[i] = newId;
                                break;
                            }
                        }
                    }
                    *(CampStatusIds4 *)ids10 = data_0213c580;
                    if (work->unk_024c != ids10[0]) {
                        CampStatus_Unk_0dde3c(work->unk_00b8, 0xd, 0, ids10, 1);
                        work->unk_024c = ids10[0];
                    }
                    if (entry->unk_0060 == 0) {
                        Unk065e88_SetFlag3a(work->unk_0084[0].obj, 0);
                        Unk065e88_SetFlag3a(work->unk_0084[1].obj, 0);
                    } else if (work->unk_024a != work->unk_00d0 + 500) {
                        work->unk_024a = work->unk_00d0 + 500;
                        ids10[0] = work->unk_00d0;
                        CampStatus_Unk_0dde3c(work->unk_00c0, 6, 0, ids10, 1);
                        for (i = 0; i < 4; i++) {
                            if (work->unk_00d2[i] == 0) {
                                break;
                            }
                            ids10[i] = work->unk_00d2[i];
                        }
                        CampStatus_Unk_0dde3c(work->unk_00c4, 10, 0, ids10, i);
                        Unk065e88_SetFlag3a(work->unk_0084[0].obj, 0);
                        Unk065e88_SetFlag3a(work->unk_0084[1].obj, 0);
                        func_02053000(work->unk_0084[0].tex);
                        work->unk_0084[0].tex = 0;
                        func_02053000(work->unk_0084[1].tex);
                        work->unk_0084[1].tex = 0;
                        work->unk_0084[0].obj->unk_0028 = 0x5a5a5aff;
                        work->unk_0084[0].obj->scale = 1.0f;
                        work->unk_000c = entry->unk_0060;
                        if (work->unk_000c < 0) {
                            work->unk_0084[0].unk_14 = 0;
                        } else {
                            work->unk_0084[0].unk_14 = 1;
                        }
                        work->unk_0084[1].unk_14 = CampStatus_Unk_0db394(&work->unk_0084[1], entry->unk_02);
                    } else {
                        if (oldMode != work->unk_0000) {
                            for (i = 0; i < 4; i++) {
                                if (work->unk_00d2[i] == 0) {
                                    break;
                                }
                                ids10[i] = work->unk_00d2[i];
                            }
                            CampStatus_Unk_0dde3c(work->unk_00c4, 10, 0, ids10, i);
                        }
                        work->unk_0004 = 1;
                        work->unk_0008 = 1;
                    }
                }
                break;
            }
            else if (value[0] == 24) {
                if (work->unk_024a == 0) {
                    work->unk_0000 = 2;
                }
                Unk065e88_SetFlag3a(work->unk_0084[0].obj, 0);
                Unk065e88_SetFlag3a(work->unk_0084[1].obj, 0);
                work->unk_0084[0].unk_14 = 0;
                work->unk_0084[1].unk_14 = 0;
                work->unk_024a = -1;
                work->unk_0004 = 0;
                work->unk_0008 = 0;
                Unk0ddeb0_Unk_0ddf0c(work->unk_00c8);
            }
            else if (value[0] == 25) {
                CampStatus_ReadPayload(payload, 7, value);
                if (work->unk_024c != value[0]) {
                    CampStatus_Unk_0dde3c(work->unk_00b8, 0xd, 0, value, 1);
                    work->unk_024c = value[0];
                }
            }
            else if (value[0] == 16) {
                work->unk_00ec = 1;
                CampStatus_ReadPayload(payload, 7, value);
                work->unk_00f1 = (u8)value[0];
                func_0205c6e0(work->unk_007c);
            }
            else if (value[0] == 17) {
                work->unk_00ec = 0;
                if (work->unk_0000 == 0xf) {
                    CampStatus_Unk_0dc240(work);
                }
            }
            else if (value[0] == 18) {
                CampStatusPlayer *p;
                CampStatusInfo *info;
                CampStatusInfo *other;
                int i;
                work->unk_0000 = (u8)value[0];
                work->unk_0008 = 1;
                p = Unk02e000_Thunk_0202e788();
                CampStatus_ReadPayload(payload, 7, value);
                func_02008904(&p->unk_0008, &work->unk_0180, 0xa);
                work->unk_019c = p->unk_001c;
                work->unk_019e = p->unk_001e;
                work->unk_0190 = value[0];
                info = Unk09974c_Unk_099c60(work->unk_0190);
                hpBonus = 0;
                mpBonus = 0;
                for (i = 0; i < 4; i++) {
                    u32 key;
                    if (i == 0) {
                        if (info != 0 && info->unk_0002 == 3) continue;
                        key = p->unk_0000[0];
                    }
                    if (i == 1) {
                        if (info != 0 && info->unk_0002 == 4) continue;
                        key = p->unk_0000[1];
                    }
                    if (i == 2) {
                        if (info != 0 && info->unk_0002 == 5) continue;
                        key = p->unk_0000[2];
                    }
                    if (i == 3) {
                        if (info != 0 && info->unk_0002 == 6) continue;
                        key = p->unk_0000[3];
                    }
                    if (key != 0) {
                        other = Unk09974c_Unk_099c60(key);
                        if (info->unk_0002 == other->unk_0002) {
                            other = info;
                        }
                        if (other != 0) {
                            work->unk_0180.unk_04 += other->unk_0010;
                            work->unk_0180.unk_05 += other->unk_0011;
                            work->unk_0180.unk_06 += other->unk_0012;
                            work->unk_0180.unk_07 += other->unk_0013;
                            work->unk_0180.unk_08 += other->unk_0014;
                            hpBonus = (s16)(hpBonus + other->unk_0015);
                            mpBonus = (s16)(mpBonus + other->unk_0016);
                        }
                    }
                }
                if (info != 0) {
                    work->unk_0180.unk_04 += info->unk_0010;
                    work->unk_0180.unk_05 += info->unk_0011;
                    work->unk_0180.unk_06 += info->unk_0012;
                    work->unk_0180.unk_07 += info->unk_0013;
                    work->unk_0180.unk_08 += info->unk_0014;
                    hpBonus = (s16)(hpBonus + info->unk_0015);
                    mpBonus = (s16)(mpBonus + info->unk_0016);
                }
                if (work->unk_0180.unk_04 <= 0) work->unk_0180.unk_04 = 1;
                if (work->unk_0180.unk_05 <= 0) work->unk_0180.unk_05 = 1;
                if (work->unk_0180.unk_06 <= 0) work->unk_0180.unk_06 = 1;
                if (work->unk_0180.unk_07 <= 0) work->unk_0180.unk_07 = 1;
                if (work->unk_0180.unk_08 <= 0) work->unk_0180.unk_08 = 1;
                if (work->unk_0180.unk_04 > 99) work->unk_0180.unk_04 = 99;
                if (work->unk_0180.unk_05 > 99) work->unk_0180.unk_05 = 99;
                if (work->unk_0180.unk_06 > 99) work->unk_0180.unk_06 = 99;
                if (work->unk_0180.unk_07 > 99) work->unk_0180.unk_07 = 99;
                if (work->unk_0180.unk_08 > 99) work->unk_0180.unk_08 = 99;
                func_020b875c(&values, p->unk_006f);
                copy.v[0] = values.v[0];
                copy.v[1] = values.v[1];
                copy.v[2] = values.v[2];
                copy.v[3] = values.v[3];
                copy.v[4] = values.v[4];
                copy.v[5] = values.v[5];
                func_020b89c4(p->unk_006e, &work->unk_0180, copy);
                work->unk_0180.unk_00 += hpBonus;
                work->unk_0180.unk_02 += mpBonus;
                func_02008904(p, &work->unk_0194, 8);
                if (info->unk_0002 == 3) work->unk_0194[0] = (u16)value[0];
                if (info->unk_0002 == 4) work->unk_0194[1] = (u16)value[0];
                if (info->unk_0002 == 5) work->unk_0194[2] = (u16)value[0];
                if (info->unk_0002 == 6) work->unk_0194[3] = (u16)value[0];
                if (info->unk_0002 == 4) {
                    u32 j;
                    for (j = 0; j < 3; j++) {
                        if (info->unk_0040[j] == 0) {
                            break;
                        }
                        ids3[j] = info->unk_0040[j];
                    }
                    CampStatus_Unk_0dde3c(work->unk_00c4, 10, 0, ids3, j);
                }
                for (i = 0; i < 6; i++) {
                    ids6[i] = 0;
                }
                func_0209846c(ids6, work->unk_0194);
                func_0209835c(&work->unk_0180, ids6);
                if (work->unk_019c > work->unk_0180.unk_00) {
                    work->unk_019c = work->unk_0180.unk_00;
                }
                if (work->unk_019e > work->unk_0180.unk_02) {
                    work->unk_019e = work->unk_0180.unk_02;
                }
                break;
            }
            else if (value[0] == 19) {
                CampStatusInfo *info;
                u32 i;
                work->unk_0000 = 1;
                if (work->unk_0194[1] != Unk02e000_Thunk_0202e788()->unk_0000[1]) {
                    info = Unk09974c_Unk_099c60(Unk02e000_Thunk_0202e788()->unk_0000[1]);
                    for (i = 0; i < 3; i++) {
                        if (info->unk_0040[i] == 0) {
                            break;
                        }
                        ids19[i] = info->unk_0040[i];
                    }
                    CampStatus_Unk_0dde3c(work->unk_00c4, 10, 0, ids19, i);
                }
                CampStatus_Unk_0db824(work);
                work->unk_0008 = 1;
                break;
            }
            else if (value[0] == 13) {
                CampStatus_Unk_0dca50(work);
                work->unk_00fc[0] = 0;
            }
            else if (value[0] == 26) {
                work->unk_0254 = 1;
                work->unk_0008 = 1;
                Unk065e88_SetFlag3a(work->unk_0024[18], 1);
                func_0205cac0(work->unk_0024[18]->link);
            }
            else if (value[0] == 7) {
                int i;
                if (work->unk_0000 != 8) {
                    if (FIELD(u32, work->unk_01b4, 0) != 0) {
                        Unk0a163c_Unk_0a1ae0(work->unk_01b4);
                    }
                    if (work->unk_0244 != 0) {
                        func_02061424(work->unk_0244);
                        work->unk_0244 = 0;
                    }
                }
                for (i = 11; i <= 17; i++) {
                    Unk065e88_SetFlag3a(work->unk_0024[i], 0);
                    func_0205c6f8(work->unk_0024[i]->link);
                }
                work->unk_0000 = 7;
                work->unk_00da = 0;
                func_02008848(buf2, 0, 0x3c);
                CampStatus_Copy168((CampStatusPairs6 *)(buf2 + 0x28));
                CampStatus_Copy12c(buf2);
                work->unk_00cc = (CampStatusUnit *)work->unk_012c;
                work->unk_024a = -1;
                break;
            }
            else if (value[0] == 9) {
                work->unk_0000 = 5;
                work->unk_0250 = 0;
                work->unk_0258 = 0;
                u32 id9[1] = {0};
                if (CampStatus_ReadPayload(payload, 7, id9)) {
                    work->unk_00da = (u16)id9[0];
                    CampStatus_Unk_0dc3b8(work);
                } else {
                    work->unk_0250 = 1;
                    work->unk_00cc = (CampStatusUnit *)work->unk_012c;
                    if (Unk02e000_Thunk_0202e788()->unk_006e < work->unk_00cc->unk_0038) {
                        work->unk_0084[0].obj->unk_0028 = 0x5a5a5aff;
                        work->unk_0084[0].obj->scale = 0.5f;
                    }
                    CampStatus_Unk_0dc240(work);
                }
                work->unk_024a = -1;
                work->unk_0008 = 0;
                work->unk_00e8 = 0;
                Unk065e88_SetFlag3a(work->unk_0084[0].obj, 0);
                Unk065e88_SetFlag3a(work->unk_0084[1].obj, 0);
                work->unk_0084[0].unk_14 = 0;
                work->unk_0084[1].unk_14 = 0;
                work->unk_0004 = 0;
                Unk05ae50_Unk_05afd8(0x8000);
                func_020a19b4(work->unk_01b4, 1);
                FIELD(u32, work->unk_01b4, 0xc) = 0;
                func_020a1a24(work->unk_01b4);
                if (work->unk_0250 != 0) {
                    func_020a1b68(work->unk_01b4, work->unk_00cc->unk_0036, 0);
                } else {
                    func_020a1b68(work->unk_01b4, work->unk_00da, 0);
                }
                Unk0a163c_Unk_0a21f8(work->unk_01b4);
                work->unk_00f4 = 0;
                work->unk_00fc[1] = -0xa0;
                work->unk_00fc[8] = 0x3c;
                Unk065e88_SetFlag3a(work->unk_0024[11], 1);
                func_0205cac0(work->unk_0024[11]->link);
                break;
            }
            else if (value[0] == 23) {
                int i, j;
                u32 present[1] = {0};
                if (work->unk_0000 != 8) {
                    Unk0a163c_Unk_0a1ae0(work->unk_01b4);
                    func_02061424(work->unk_0244);
                    work->unk_0244 = 0;
                }
                CampStatus_Unk_0dca50(work);
                for (i = 0; i < 2; i++) req.flags[i] = 0;
                for (j = 0; j < 16; j++) req.values[j] = 0;
                if (work->unk_0250 != 0) {
                    req.values[1] = 0x16;
                    req.flags[0] |= 2;
                } else {
                    req.values[1] = 0x14;
                    req.flags[0] |= 2;
                    req.values[7] = work->unk_00da;
                    req.flags[0] |= 0x80;
                    if (CampStatus_ReadPayload(payload, 6, present)) {
                        req.values[6] = 1;
                        req.flags[0] |= 0x40;
                    }
                }
                func_020bcbc4(3, &req);
                for (i = 11; i <= 17; i++) {
                    Unk065e88_SetFlag3a(work->unk_0024[i], 0);
                    func_0205c6f8(work->unk_0024[i]->link);
                }
                break;
            }
            else if (value[0] == 8) {
                work->unk_0000 = 8;
                work->unk_0250 = 0;
                work->unk_0258 = 1;
                work->unk_00da = 0;
                work->unk_024a = -1;
                work->unk_0008 = 0;
                work->unk_00e8 = 0;
                Unk065e88_SetFlag3a(work->unk_0084[0].obj, 0);
                Unk065e88_SetFlag3a(work->unk_0084[1].obj, 0);
                work->unk_0084[0].unk_14 = 0;
                work->unk_0084[1].unk_14 = 0;
                work->unk_0004 = 0;
                work->unk_00f4 = 0;
                work->unk_00fc[1] = -0xa0;
                work->unk_00fc[8] = 0x3c;
                Unk065e88_SetFlag3a(work->unk_0024[11], 1);
                func_0205cac0(work->unk_0024[11]->link);
            }

            case4_end: ;
        }
        break;
    }
    if (event->kind == 4) {
        CampStatus_Unk_0db548(work);
    }
}
void CampStatus_Unk_0d51cc(void)
{
    int i;
    for (i = 59; i <= 64; i++) {
        Unk05b82c_Unk_05b82c(i);
    }
    func_020ca5a4(0);
    func_020ca5a4(2);
}
/* Handler 0x0c of the CampStatus_Unk_0d3624 table: per-frame update. Slides the panels in and
 * fades in (unk_0110) until every offset is 0, then starts object [2]; loads and shows the
 * bust-up textures; handles the overlay animation, the top-panel slide and its request, the two
 * tab toggles (keys 0x200/0x100), mode 5's object, and in modes 6/8 the random idle animation. */
void CampStatus_Unk_0d5644(CampStatusWork *work)
{
    CampStatusRequest req;
    s32 i;
    if (func_02052728() != 0) {
        return;
    }
    if (work->unk_00f4 == 0) {
        if (work->unk_00fc[0] < 0) {
            work->unk_00fc[0]++;
            work->unk_0024[21]->unk_0010 = work->unk_00fc[0];
        }
        if (work->unk_00fc[1] < 0) {
            work->unk_00fc[1] += 16;
        }
        if (work->unk_00fc[2] < 0) {
            work->unk_00fc[2] += 16;
        }
        if (work->unk_00fc[3] < 0) {
            work->unk_00fc[3] += 16;
        }
        if (work->unk_00fc[4] < 0) {
            work->unk_00fc[4] += 16;
        }
        if (work->unk_00fc[5] < 0) {
            work->unk_00fc[5] += 16;
        }
        if (work->unk_00fc[6] < 0) {
            work->unk_00fc[6] += 16;
        }
        if (work->unk_00fc[7] > 0) {
            work->unk_00fc[7] -= 8;
        }
        if (work->unk_00fc[8] > 0) {
            work->unk_00fc[8] -= 6;
        }
        if (work->unk_00fc[9] < 0) {
            work->unk_00fc[9] += 8;
        }
        for (i = 0; i < 10; i++) {
            if (work->unk_00fc[i] != 0) {
                break;
            }
        }
        if (work->unk_0010 < 10) {
            work->unk_0110 = ++work->unk_0010 / 10.0f;
        }
        if (i == 10 && work->unk_0010 >= 10) {
            work->unk_00f4 = 1;
            work->unk_0010 = 0;
            work->unk_0110 = 1.0f;
            func_0205c408(work->unk_0024[2]->link, 2);
            func_0205c6e0(work->unk_0024[2]->link);
            work->unk_0024[2]->unk_0030 = 6;
            work->unk_0024[2]->unk_0024 = 10;
        }
    }
    if (work->unk_0114 != 0) {
        work->unk_0010++;
    }
    if (work->unk_0084[0].unk_14 != 0) {
        if (work->unk_000c == 0) {
            if (work->unk_000e < 1) {
                work->unk_000e++;
            } else {
                char path[64];
                func_02013c3c(path, data_021506f8, 1);
                work->unk_0084[0].tex = func_02051610(path);
                func_0205b444(work->unk_0084[0].unk_08, work->unk_0084[0].tex);
                work->unk_000c = -1;
                work->unk_000e = 0;
            }
        } else if (work->unk_000c > 0) {
            if (work->unk_000e < 1) {
                work->unk_000e++;
            } else {
                char path[64];
                func_02013c3c(path, data_02150728, work->unk_000c);
                work->unk_0084[0].tex = func_02051610(path);
                func_0205b444(work->unk_0084[0].unk_08, work->unk_0084[0].tex);
                work->unk_000c = -1;
                work->unk_000e = 0;
            }
        } else if (work->unk_0084[0].unk_08->unk_59 != 0) {
            func_0205c408(work->unk_0084[0].obj->link, 0);
            func_0205cac0(work->unk_0084[0].obj->link);
            Unk065e88_SetFlag3a(work->unk_0084[0].obj, 1);
            work->unk_0084[1].obj->unk_0030 = 2;
            work->unk_0084[0].obj->unk_0024 = 1;
            work->unk_0084[0].unk_14 = 0;
            work->unk_0004 = 1;
            work->unk_0008 = 1;
        }
    }
    if (work->unk_0084[1].unk_14 != 0) {
        if (work->unk_0084[1].unk_08->unk_59 != 0 && work->unk_0084[0].unk_14 == 0) {
            func_0205c408(work->unk_0084[1].obj->link, 1);
            func_0205cac0(work->unk_0084[1].obj->link);
            Unk065e88_SetFlag3a(work->unk_0084[1].obj, 1);
            work->unk_0084[1].obj->unk_0030 = 2;
            work->unk_0084[1].obj->unk_0024 = 2;
            work->unk_0084[1].unk_14 = 0;
            Unk065e88_SetUnkFieldsc_10(work->unk_0084[1].obj, work->unk_0084[0].obj->link->unk_0014, 0);
            work->unk_0084[1].obj->link->unk_0028 = work->unk_0084[0].obj->link->unk_0028;
        }
    } else if (work->unk_0000 == 10 && work->unk_0004 != 0) {
        s32 frame = work->unk_0084[0].obj->link->unk_0014;
        Unk065e88_SetUnkFieldsc_10(work->unk_0084[1].obj, frame, 0);
        if (frame > 0) {
            work->unk_0084[1].obj->link->unk_0028 = work->unk_0084[0].obj->link->unk_0028;
        }
    }
    if (work->unk_00ec != 0 && func_0205c704(work->unk_007c) == 0) {
        func_0205c408(work->unk_007c, 6);
        func_0205c41c(work->unk_007c, 0);
        func_0205c6e0(work->unk_007c);
    }
    if (work->unk_00f8 == 0) {
        if (work->unk_00fc[8] > 0) {
            work->unk_00fc[8] -= 6;
        }
        if (work->unk_00fc[8] <= 0) {
            work->unk_00fc[8] = 0;
            work->unk_00f8 = 1;
            if (work->unk_01a0 == 0) {
                for (i = 0; i < 2; i++) {
                    req.flags[i] = 0;
                }
                for (i = 0; i < 16; i++) {
                    req.values[i] = 0;
                }
                req.values[0] = 3;
                req.flags[0] |= 1;
                func_020bc9f4(3, &req);
                func_020bcacc(work->unk_0014, &req);
            }
        }
    }
    if (work->unk_01a8 != 0) {
        if (func_020537b8(0, 0x200)) {
            work->unk_01ac = 1;
        } else if (func_020537dc(0, 0x200)) {
            work->unk_01ac = 0;
        }
        if (func_020537b8(0, 0x100)) {
            work->unk_01b0 = 1;
        } else if (func_020537dc(0, 0x100)) {
            work->unk_01b0 = 0;
        }
    }
    if (work->unk_0254 != 0 && func_0205ca48(work->unk_0024[18]->link) == 0) {
        Unk065e88_SetFlag3a(work->unk_0024[18], 0);
        work->unk_0254 = 0;
    }
    if (work->unk_0000 == 5 && (work->unk_0258 = Unk0a163c_Thunk_020a208c(work->unk_01b4)) != 0) {
        Unk05ae50_Unk_05afd8(0x18000);
        if (work->unk_0250 != 0) {
            work->unk_0244 = func_020a22e0(work->unk_01b4, work->unk_00cc->unk_0036, 1);
        } else {
            work->unk_0244 = func_020a22e0(work->unk_01b4, work->unk_00da, 1);
        }
        if (work->unk_0244 != 0) {
            CampStatusDemonData *d;
            func_0205c408(work->unk_0244->link, 0);
            func_0205c41c(work->unk_0244->link, 0);
            func_0205cac0(work->unk_0244->link);
            Unk065e88_SetFlag3a(work->unk_0244, 1);
            work->unk_0244->unk_0024 = 8;
            work->unk_0244->unk_0030 = 2;
            if (work->unk_0250 != 0) {
                d = func_020a2250(work->unk_01b4, work->unk_00cc->unk_0036);
            } else {
                d = func_020a2250(work->unk_01b4, work->unk_00da);
            }
            work->unk_0244->unk_0008 = d->unk_018c->unk_06 + 8;
            work->unk_0244->unk_0004 = 64;
            func_0205caa8(work->unk_0084[0].obj->link, 0);
            work->unk_0000 = 6;
        }
    }
    if (work->unk_0000 != 6 && work->unk_0000 != 8) {
        return;
    }
    if (work->unk_0000 == 6) {
        work->unk_0244->unk_000c = work->unk_0084[0].obj->link->unk_0014;
    }
    {
        s32 pick = func_02050074(1, 99);
        for (i = 12; i <= 17; i++) {
            if (pick == i && func_0205ca48(work->unk_0024[i]->link) == 0) {
                Unk065e88_SetFlag3a(work->unk_0024[i], 1);
                func_0205cac0(work->unk_0024[i]->link);
            }
        }
    }
}
/* Handler 0x10 of the CampStatus_Unk_0d3624 table: per-frame input. With unk_00e8 set, move
 * the 3x2 cursor unk_00f0 (keys 0x40/0x80 change rows except in modes 1 and 18, 0x20/0x10
 * columns) and confirm with 0x800 or 2; otherwise (unk_01a0 and unk_00f8 set) move between the
 * two columns of the record and confirm with 0x400 or 2. */
void CampStatus_Unk_0d5d44(CampStatusWork *work)
{
    CampStatusRequest req;
    u32 ids[6];
    s8 old;
    s32 i;
    u32 n;
    if (work->unk_00f4 == 0) {
        return;
    }
    if (work->unk_01a4 != 0) {
        work->unk_01a4 = 0;
        return;
    }
    if (work->unk_00e8 != 0) {
        old = work->unk_00f0;
        if (work->unk_0000 != 1 && work->unk_0000 != 18) {
            if (func_02053824(0, 0x40)) {
                work->unk_00f0 -= 3;
                if (work->unk_00f0 < 0) {
                    work->unk_00f0 += 6;
                }
            } else if (func_02053824(0, 0x80)) {
                work->unk_00f0 += 3;
                if (work->unk_00f0 > 5) {
                    work->unk_00f0 -= 6;
                }
            }
        }
        if (func_02053824(0, 0x20)) {
            work->unk_00f0--;
            if (work->unk_00f0 < 0 || work->unk_00f0 == 2) {
                work->unk_00f0 += 3;
            }
        } else if (func_02053824(0, 0x10)) {
            work->unk_00f0++;
            if (work->unk_00f0 == 3 || work->unk_00f0 == 6) {
                work->unk_00f0 -= 3;
            }
        }
        if (old != work->unk_00f0) {
            work->unk_0008 = 1;
            CampStatus_Unk_0dbf6c(work);
            Unk0a0ce4_Unk_0a0da4(0);
            return;
        }
        if (func_02053800(0, 0x800) == 0 && func_02053800(0, 2) == 0) {
            return;
        }
        for (i = 0; i < 2; i++) {
            req.flags[i] = 0;
        }
        for (i = 0; i < 16; i++) {
            req.values[i] = 0;
        }
        req.values[0] = 3;
        req.flags[0] |= 1;
        work->unk_00e8 = 0;
        func_020bc9f4(3, &req);
        func_020bcacc(work->unk_0014, &req);
        work->unk_0004 = 0;
        CampStatus_Unk_0db548(work);
        work->unk_0004 = 1;
        Unk0a0ce4_Unk_0a0da4(10);
        if (work->unk_0268 != 0) {
            Unk065e88_SetFlag3a(work->unk_0024[21], 1);
        }
        if (Unk0e8228_IsSet_data_02176cdc() == 0) {
            return;
        }
        if (Unk0e7ac4_Unk_0e8060() != 0) {
            return;
        }
        Unk0e7ac4_Unk_0e8198();
        return;
    }
    if (work->unk_01a0 == 0 || work->unk_00f8 == 0) {
        return;
    }
    old = work->unk_00f0;
    if (func_02053824(0, 0x20)) {
        work->unk_00f0--;
        if (work->unk_00f0 < 0 || work->unk_00f0 == 2) {
            work->unk_00f0 += 3;
        }
    } else if (func_02053824(0, 0x10)) {
        work->unk_00f0++;
        if (work->unk_00f0 == 3 || work->unk_00f0 == 6) {
            work->unk_00f0 -= 3;
        }
    }
    if (old != work->unk_00f0) {
        work->unk_0008 = 1;
        CampStatus_Unk_0dc540(work);
        Unk0a0ce4_Unk_0a0da4(0);
        return;
    }
    if (func_02053800(0, 0x400) == 0 && func_02053800(0, 2) == 0) {
        return;
    }
    work->unk_01a0 = 0;
    work->unk_00f8 = 0;
    work->unk_00fc[8] = 60;
    func_02008644(0, work->unk_00dc, 12);
    if (func_020a18c8(work->unk_00da, work->unk_00dc, 6) != 0) {
        for (n = 0; n < 6; n++) {
            if (work->unk_00dc[n] == 0) {
                break;
            }
            ids[n] = work->unk_00dc[n];
        }
        CampStatus_Unk_0dde3c(work->unk_00c4, 10, 0, ids, n);
    }
    CampStatus_Unk_0dba84(work, work->unk_00da);
    Unk0a0ce4_Unk_0a0da4(10);
    Unk0e7ac4_Unk_0e8198();
}
/* Handler 0x14 of the CampStatus_Unk_0d3624 table: draw the screen. Common frame and the two
 * optional tabs (unk_01a8), then the page for the screen mode in unk_0000, then the title text
 * on unk_00b8 (centred in 108 px unless unk_0268 pins it at unk_00fc[9]). */
void CampStatus_Unk_0d6120(CampStatusWork *work)
{
    CampStatusDrawParam param;
    if (work->unk_018c != 0 && func_020523a8() == 0) {
        return;
    }
    func_02057eb8(-1);
    func_02057fd8();
    func_02057df8();
    func_02057524(4);
    func_02057e18(31);
    func_0205dee8(2, work->unk_0018, 0, 0, work->unk_00fc[0], 1.0f, 1.0f, 0, work->unk_0110, 2);
    if (work->unk_01a8 != 0) {
        func_02057fd8();
        func_02057ddc(0x00ffffff);
        func_0205dee8(2, work->unk_0018, 1, 0, work->unk_00fc[0], 1.0f, 1.0f, 0, work->unk_0110, 3);
        func_0205dee8(2, work->unk_0018, 2, 0, work->unk_00fc[0], 1.0f, 1.0f, 0, work->unk_0110, 3);
        func_02057fd8();
        func_02057df8();
        if (work->unk_01ac == 0) {
            if (work->unk_0110 == 1.0f) {
                func_02057e18(func_020ddf7c(data_0215f05c.unk_0018));
            }
            func_02058e9c(2, 0x1e80, 0, work->unk_00fc[0], 1.0f, 0, 4);
            func_02057e18(31);
        }
        if (work->unk_01b0 == 0) {
            if (work->unk_0110 == 1.0f) {
                func_02057e18(func_020ddf7c(data_0215f05c.unk_0018));
            }
            func_02058e9c(0x1002, 0x1e82, 0, work->unk_00fc[0], 1.0f, 0, 4);
            func_02057e18(31);
        }
    }
    switch (work->unk_0000) {
    case 1:
    case 14:
    case 18:
        CampStatus_Unk_0d6e10(work);
        CampStatus_Unk_0d71bc(work);
        if (work->unk_0004 != 0 && work->unk_00f4 != 0) {
            CampStatus_Unk_0d78bc(work);
        }
        break;
    case 2:
    case 11:
    case 15:
        CampStatus_Unk_0d6e10(work);
        CampStatus_Unk_0d730c(work);
        if (work->unk_00f4 == 0) {
            break;
        }
        if (work->unk_0004 != 0 && work->unk_00cc->unk_0036 != 0) {
            func_020d80cc(work, work->unk_00cc);
            CampStatus_Unk_0d9d54(work->unk_00cc->unk_0036);
        } else
        if (work->unk_0008 != 0 && work->unk_00e8 == 0) {
            func_02057df8();
            Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 168, 0, 23, 10);
            Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 180, 1, 23, 10);
        }
        break;
    case 10:
        CampStatus_Unk_0d7680(work);
        if (work->unk_0004 != 0 && work->unk_00f4 != 0) {
            CampStatus_Unk_0d8d60(work);
        }
        break;
    case 20:
        CampStatus_Unk_0d6e10(work);
        CampStatus_Unk_0d730c(work);
        if (work->unk_00f4 == 0) {
            break;
        }
        if (work->unk_0004 != 0 && work->unk_00da != 0) {
            CampStatus_Unk_0d8e3c(work);
            CampStatus_Unk_0d9d54(work->unk_00da);
        } else
        if (work->unk_0008 != 0 && work->unk_00e8 == 0) {
            func_02057df8();
            Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 168, 0, 23, 10);
            Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 180, 1, 23, 10);
        }
        break;
    case 21:
        CampStatus_Unk_0d6e10(work);
        CampStatus_Unk_0d730c(work);
        if (work->unk_00f4 == 0) {
            break;
        }
        if (work->unk_0004 != 0 && work->unk_00cc->unk_0036 != 0) {
            CampStatus_Unk_0d9388(work, work->unk_00cc);
            CampStatus_Unk_0d9d54(work->unk_00cc->unk_0036);
        } else
        if (work->unk_0008 != 0 && work->unk_00e8 == 0) {
            func_02057df8();
            Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 168, 0, 23, 10);
            Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 180, 1, 23, 10);
        }
        break;
    case 3:
        CampStatus_Unk_0d6e10(work);
        CampStatus_Unk_0d730c(work);
        if (work->unk_00f4 == 0) {
            break;
        }
        if (work->unk_0004 != 0 && work->unk_00da != 0) {
            CampStatus_Unk_0d9830(work);
            if (work->unk_0264 == 0) {
                CampStatus_Unk_0d9d54(work->unk_00da);
            }
        } else
        if (work->unk_0008 != 0 && work->unk_00e8 == 0) {
            func_02057df8();
            Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 168, 0, 23, 10);
            Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 180, 1, 23, 10);
        }
        break;
    case 5:
    case 6:
    case 8: {
        s32 pages;
        func_02057df8();
        func_02057dcc(0x052f62ff, 0x052f62ff, 0x186bdeff, 0x186bdeff);
        func_02057fd8();
        func_0205dee8(2, work->unk_0018, 54, work->unk_00fc[1], 0, 1.0f, 1.0f, 0, work->unk_0110, 2);
        func_02057df8();
        func_02057fd8();
        func_0205dee8(2, work->unk_0018, 55, work->unk_00fc[1], 0, 1.0f, 1.0f, 0, work->unk_0110, 3);
        func_02008904(func_0205e318(work->unk_0018, 130), &param, sizeof(param));
        /* scrollbar: 145 px track, one page per 12 entries */
        if (work->unk_0240 < 1) {
            work->unk_0240 = 1;
        }
        pages = (work->unk_0240 - 1) / 12 + 1;
        if (pages < 1) {
            pages = 1;
        }
        param.unk_0e = (0x1000 / pages * 145) >> 12;
        param.unk_0a += (s16)(((145 - param.unk_0e) * ((work->unk_0241 / 12 << 12) / (pages - 1))) >> 12);
        func_0205e048(2, work->unk_0018, &param, work->unk_00fc[1], 0, 1.0f, 1.0f, 0, work->unk_0110, 4, 0);
        func_0205dee8(2, work->unk_0018, 57, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 4);
        if (work->unk_0000 != 8 && work->unk_00f4 != 0 && (work->unk_00da != 0 || work->unk_0250 != 0)) {
            if (work->unk_0250 != 0) {
                CampStatus_Unk_0ddb9c(work->unk_00cc->unk_0036);
            } else {
                CampStatus_Unk_0ddb9c(work->unk_00da);
            }
            Unk0ddeb0_Unk_0ddeb0(work->unk_00bc, 2, 15, 0, 5, 10);
            Unk0ddeb0_Unk_0ddeb0(work->unk_00c0, 42, 15, 0, 8, 10);
        }
        break;
    }
    }
    func_02057fd8();
    func_02057df8();
    {
        s32 x = (108 - func_02061a04(work->unk_00b8->unk_0028, work->unk_00b8->unk_0014, 0)) / 2;
        if (work->unk_0268 != 0) {
            x = work->unk_00fc[9];
        }
        Unk0ddeb0_Unk_0ddeb0(work->unk_00b8, x + 2, work->unk_00fc[0] - 2, 0, 11, 10);
    }
    func_02057534();
}
/* Handler 0x18 of the CampStatus_Unk_0d3624 table: when unk_018c is set and func_020523a8()
 * is 1, draw six grey gradient bars (frame 0, 32 px apart), then run CampStatus_Unk_0d6120. */
void CampStatus_Unk_0d6948(CampStatusWork *work)
{
    int i;
    if (work->unk_018c == 0) {
        return;
    }
    if (func_020523a8() != 1) {
        return;
    }
    func_02057eb8(-1);
    func_02057fd8();
    func_02057df8();
    for (i = 0; i < 6; i++) {
        /* bar i fades from shade i (top) to shade i + 1 (bottom); shade n = 25 + 38 * n */
        u32 top = CAMP_GREY(i * 38 + 25);
        u32 bottom = CAMP_GREY((i + 1) * 38 + 25);
        func_02057dcc(top, bottom, bottom, top);
        func_0205dee8(2, work->unk_001c, 0, 0, i * 32, 1.0f, 1.0f, 0, 1.0f, 0);
    }
    CampStatus_Unk_0d6120(work);
}
/* Handler 0x1c of the CampStatus_Unk_0d3624 table: release everything the screen created
 * (resources, objects, both bust-ups, the six text objects) and unload groups 14, 13, 10. */
void CampStatus_Unk_0d6a24(CampStatusWork *work)
{
    int i;
    for (i = 59; i <= 64; i++) {
        func_0205bb68();
    }
    if (work->unk_0018 != 0) {
        func_0205ddb4(work->unk_0018);
        work->unk_0018 = 0;
    }
    if (work->unk_0020 != 0) {
        func_0205c368(work->unk_0020);
        work->unk_0020 = 0;
    }
    if (work->unk_018c != 0) {
        func_0205bb68();
        if (work->unk_001c != 0) {
            func_0205ddb4(work->unk_001c);
            work->unk_001c = 0;
        }
    }
    func_02061424(work->unk_0024[2]);
    work->unk_0024[2] = 0;
    func_02061424(work->unk_0024[18]);
    work->unk_0024[18] = 0;
    for (i = 11; i <= 17; i++) {
        func_02061424(work->unk_0024[i]);
        work->unk_0024[i] = 0;
    }
    func_02061424(work->unk_0024[21]);
    work->unk_0024[21] = 0;
    if (work->unk_007c != 0) {
        func_0205c3dc(work->unk_007c);
        work->unk_007c = 0;
    }
    if (work->unk_0080 != 0) {
        func_0205ddb4(work->unk_0080);
        work->unk_0080 = 0;
    }
    func_0205bb68();
    Unk0c855c_Unk_0ca648(0);
    Unk0c855c_Unk_0ca648(2);
    func_0205bb68();
    func_02053000(work->unk_0084[0].tex);
    work->unk_0084[0].tex = 0;
    if (work->unk_0084[0].res != 0) {
        func_0205ddb4(work->unk_0084[0].res);
        work->unk_0084[0].res = 0;
    }
    if (work->unk_0084[0].anim != 0) {
        func_0205c368(work->unk_0084[0].anim);
        work->unk_0084[0].anim = 0;
    }
    func_02061424(work->unk_0084[0].obj);
    work->unk_0084[0].obj = 0;
    func_0205bb68();
    func_02053000(work->unk_0084[1].tex);
    work->unk_0084[1].tex = 0;
    if (work->unk_0084[1].res != 0) {
        func_0205ddb4(work->unk_0084[1].res);
        work->unk_0084[1].res = 0;
    }
    if (work->unk_0084[1].anim != 0) {
        func_0205c368(work->unk_0084[1].anim);
        work->unk_0084[1].anim = 0;
    }
    func_02061424(work->unk_0084[1].obj);
    work->unk_0084[1].obj = 0;
    func_020629c4(work->unk_00b4);
    if (work->unk_00b4 != 0) {
        work->unk_00b4 = 0;
    }
    func_020629c4(work->unk_00b8);
    if (work->unk_00b8 != 0) {
        work->unk_00b8 = 0;
    }
    func_020629c4(work->unk_00bc);
    if (work->unk_00bc != 0) {
        work->unk_00bc = 0;
    }
    func_020629c4(work->unk_00c0);
    if (work->unk_00c0 != 0) {
        work->unk_00c0 = 0;
    }
    func_020629c4(work->unk_00c4);
    if (work->unk_00c4 != 0) {
        work->unk_00c4 = 0;
    }
    func_020629c4(work->unk_00c8);
    if (work->unk_00c8 != 0) {
        work->unk_00c8 = 0;
    }
    Unk044394_Unk_044534(14);
    Unk044394_Unk_044534(13);
    Unk044394_Unk_044534(10);
}
void CampStatus_Copy12c(void *src)
{
    func_020119a0((u8 *)data_02176be4 + 300, src, 60);
}
/* Copy six byte pairs into the shared work at +0x168. */
void CampStatus_Copy168(const CampStatusPairs6 *src)
{
    data_02176be4->unk_0168 = *src;
}
/* Copy five byte pairs into the shared work at +0x176. */
void CampStatus_Copy176(const CampStatusPairs5 *src)
{
    data_02176be4->unk_0176 = *src;
}
/* Load bust-up texture "st_bu_en%03d" (data_021507f4) number n into b->tex and bind it to
 * b->unk_08 (func_0205b444). Always returns 1. */
u32 CampStatus_Unk_0db338(CampStatusBustUp *b, u32 n)
{
  char path[64];
  func_02013c3c(path, data_021507f4, n);
  b->tex = func_02051610(path);
  func_0205b444(b->unk_08, b->tex);
  return 1;
}
/* Same for "st_bu_mt%03d" (data_02150824), numbered through CampStatus_GetTableByte(i). */
u32 CampStatus_Unk_0db394(CampStatusBustUp *b, u32 i)
{
  char path[64];
  func_02013c3c(path, data_02150824, CampStatus_GetTableByte(i));
  b->tex = func_02051610(path);
  func_0205b444(b->unk_08, b->tex);
  return 1;
}
/* decompiler-derived */
int CampStatus_Unk_0dd88c(int arg0,int arg1)
{
  int tmp1;
  tmp1 = arg0;
  if ((arg1 == 2) && (arg0 == 0 || arg0 == 2)) {
    tmp1 = 2;
  }
  if ((arg1 == 5) && ((arg0 == 0 || arg0 == 2) || arg0 == 5)) {
    tmp1 = 5;
  }
  if ((arg1 == 1) && (((arg0 == 0 || arg0 == 2) || arg0 == 5) || arg0 == 1)) {
    tmp1 = 1;
  }
  if ((arg1 == 3) &&
     ((((arg0 == 0 || arg0 == 2) || arg0 == 5) || arg0 == 1) || arg0 == 3)) {
    tmp1 = 3;
  }
  if ((arg1 == 4) && (arg0 != 4)) {
    tmp1 = 4;
  }
  return tmp1;
}
/* decompiler-derived: frames 0x10..0x12 of obj at (x, 0), alpha a. */
void CampStatus_Unk_0ddd2c(u32 obj, int x, float alpha)
{
  func_0205dee8(2, obj, 0x10, x, 0, 1.0f, 1.0f, 0, alpha, 2);
  func_02057fd8();
  func_0205dee8(2, obj, 0x11, x, 0, 1.0f, 1.0f, 0, alpha, 3);
  func_02057fd8();
  func_0205dee8(2, obj, 0x12, x, 0, 1.0f, 1.0f, 0, alpha, 4);
}
/* Draw frames 0x2b..0x2f using the shared vertical offset; the final
 * frame uses full opacity and layer 3, as established by the draw calls. */
void CampStatus_Unk_0d71bc(CampStatusWork *work)
{
  func_02057fd8();
  func_02057df8();
  func_0205dee8(2, work->unk_0018, 0x2b, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
  func_0205dee8(2, work->unk_0018, 0x2c, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
  func_0205dee8(2, work->unk_0018, 0x2d, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
  func_02057e18(0x1f);
  func_0205dee8(2, work->unk_0018, 0x2e, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
  func_0205dee8(2, work->unk_0018, 0x2f, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, 1.0f, 3);
}
/* Draw frames 5 and 0x41 with the shared horizontal offset and frames
 * 0x21..0x27 with the shared vertical offset and opacity; finish by setting
 * opacity to 0x1f for subsequent draws. Frame IDs and offsets follow the draw calls. */
void CampStatus_Unk_0d7680(CampStatusWork *work)
{
  func_02057fd8();
  func_02057df8();
  func_0205dee8(2, work->unk_0018, 5, work->unk_00fc[1], 0, 1.0f, 1.0f, 0, work->unk_0110, 2);
  func_0205dee8(2, work->unk_0018, 0x41, work->unk_00fc[1], 0, 1.0f, 1.0f, 0, work->unk_0110, 3);
  func_0205dee8(2, work->unk_0018, 0x22, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
  func_0205dee8(2, work->unk_0018, 0x23, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
  func_0205dee8(2, work->unk_0018, 0x24, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
  func_0205dee8(2, work->unk_0018, 0x25, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
  func_0205dee8(2, work->unk_0018, 0x26, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
  func_0205dee8(2, work->unk_0018, 0x27, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
  func_0205dee8(2, work->unk_0018, 0x21, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
  func_02057e18(0x1f);
}
int CampStatus_IsUnkF4F8Set(void)
{
    CampStatusWork *w = data_02176be4;
    return w->unk_00f4 != 0 && w->unk_00f8 != 0;
}
/* Read the unidentified word at +0x1a8 in the shared work. */
u32 CampStatus_GetUnk1a8(void)
{
    return data_02176be4->unk_01a8;
}
/* Write the unidentified word at +0x1a8 in the shared work. */
void CampStatus_SetUnk1a8(u32 value)
{
    data_02176be4->unk_01a8 = value;
}
/* Read the unidentified word at +0x258 in the shared work. */
u32 CampStatus_GetUnk258(void)
{
    return data_02176be4->unk_0258;
}
/* Raise the mode flag at +0x260; see CampStatus_ResetAnim for the clear. */
void CampStatus_SetUnk260(void)
{
    data_02176be4->unk_0260 = 1;
}
void CampStatus_ResetAnim(void)
{
    data_02176be4->unk_0260 = 0;
    data_02176be4->unk_0084[0].obj->unk_0028 = -1;
    data_02176be4->unk_0084[0].obj->scale = 1.0f;
}
void CampStatus_SetUnk240(u8 a, u8 b)
{
    data_02176be4->unk_0240 = a;
    data_02176be4->unk_0241 = b;
}
void CampStatus_GetLinkUnk14(u32 *out)
{
    *out = data_02176be4->unk_0024[2]->link->unk_0014;
}
/* Draw the main status panel: frames 5, 7, 8, 12-14 and the eight icons of data_0213c5b0 at
 * x unk_00fc[1], the five row frames 15-19 at x unk_00fc[2..6], frame 33 at y unk_00fc[8], then the
 * five row labels of unk_00b4. */
void CampStatus_Unk_0d6e10(CampStatusWork *work)
{
    CampStatusIds8 icons;
    int i;
    func_02057fd8();
    func_02057df8();
    func_0205dee8(2, work->unk_0018, 5, work->unk_00fc[1], 0, 1.0f, 1.0f, 0, work->unk_0110, 2);
    func_02057e18(31);
    func_0205dee8(2, work->unk_0018, 7, work->unk_00fc[1], 0, 1.0f, 1.0f, 0, work->unk_0110, 2);
    func_0205dee8(2, work->unk_0018, 8, work->unk_00fc[1], 0, 1.0f, 1.0f, 0, work->unk_0110, 2);
    func_0205dee8(2, work->unk_0018, 12, work->unk_00fc[1], 0, 1.0f, 1.0f, 0, work->unk_0110, 2);
    func_0205dee8(2, work->unk_0018, 13, work->unk_00fc[1], 0, 1.0f, 1.0f, 0, work->unk_0110, 2);
    func_02057e18(31);
    func_0205dee8(2, work->unk_0018, 14, work->unk_00fc[1], 0, 1.0f, 1.0f, 0, work->unk_0110, 2);
    icons = data_0213c5b0;
    for (i = 0; i < 8; i++) {
        func_02058e9c(2, Unk0c855c_Unk_0ca690(icons.v[i]), work->unk_00fc[1] + (i * 14 + 5), 53, work->unk_0110, 0, 3);
    }
    func_0205dee8(2, work->unk_0018, 15, work->unk_00fc[2], 0, 1.0f, 1.0f, 0, work->unk_0110, 2);
    func_0205dee8(2, work->unk_0018, 16, work->unk_00fc[3], 0, 1.0f, 1.0f, 0, work->unk_0110, 2);
    func_0205dee8(2, work->unk_0018, 17, work->unk_00fc[4], 0, 1.0f, 1.0f, 0, work->unk_0110, 2);
    func_0205dee8(2, work->unk_0018, 18, work->unk_00fc[5], 0, 1.0f, 1.0f, 0, work->unk_0110, 2);
    func_0205dee8(2, work->unk_0018, 19, work->unk_00fc[6], 0, 1.0f, 1.0f, 0, work->unk_0110, 2);
    func_0205dee8(2, work->unk_0018, 33, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
    func_02057e18(31);
    func_02057fd8();
    for (i = 0; i <= 4; i++) {
        Unk0ddeb0_Unk_0ddeb0(work->unk_00b4, work->unk_00fc[i + 2] + 4, i * 11 + 82, i, 2, 10);
    }
}
/* Draw the top panel (frames 53, 50-52 when unk_01a0 is set, else 34-39) at y unk_00fc[8], then,
 * when unk_0004 is set (and not mode 3 with unk_0264 set), frames 26/27 at x unk_00fc[7] and
 * frame 67 when flag 0x706 is set. */
void CampStatus_Unk_0d730c(CampStatusWork *work)
{
    func_02057fd8();
    func_02057df8();
    if (work->unk_01a0 != 0) {
        func_0205dee8(2, work->unk_0018, 53, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
        func_0205dee8(2, work->unk_0018, 50, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
        func_0205dee8(2, work->unk_0018, 51, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
        func_0205dee8(2, work->unk_0018, 52, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
    } else {
        func_0205dee8(2, work->unk_0018, 34, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
        func_0205dee8(2, work->unk_0018, 35, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
        func_0205dee8(2, work->unk_0018, 36, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
        func_0205dee8(2, work->unk_0018, 37, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
        func_0205dee8(2, work->unk_0018, 38, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
        func_0205dee8(2, work->unk_0018, 39, 0, work->unk_00fc[8], 1.0f, 1.0f, 0, work->unk_0110, 2);
    }
    func_02057e18(31);
    if (work->unk_0004 == 0) {
        return;
    }
    if (work->unk_0000 == 3 && work->unk_0264 != 0) {
        return;
    }
    func_0205dee8(2, work->unk_0018, 26, work->unk_00fc[7], 0, 1.0f, 1.0f, 0, work->unk_0110, 2);
    func_0205dee8(2, work->unk_0018, 27, work->unk_00fc[7], 0, 1.0f, 1.0f, 0, work->unk_0110, 2);
    if (Unk0e651c_Unk_0e666c(0x706) == 0) {
        return;
    }
    func_0205dee8(2, work->unk_0018, 67, work->unk_00fc[7], 0, 1.0f, 1.0f, 0, work->unk_0110, 2);
}
/* Draw the labels on unk_00c0 (grey when Unk09974c_Unk_0998d8(unk_00d0) is 0), the list on
 * unk_00c4 (CampStatus_Unk_0da710, selection unk_00f0 when unk_00e8 is set, else -1) and, when unk_0008
 * is set, two more labels on unk_00c8. */
/* Player page (modes 1, 14, 18): stats and HP/MP against the compared values (mode 14: base
 * vs current vs unk_0180, mode 18: current vs candidate), level line, the attack/defence lines
 * with the item bonuses, the eight slot states (mode 18 marks changed ones in orange) and the
 * id grid. */
void CampStatus_Unk_0d78bc(CampStatusWork *work)
{
    CampStatusPlayer *p;
    CampStatusStateWord w0;
    CampStatusStateWord w1;
    CampStatusStateWord w;
    CampStatusInfo *info;
    s32 s0;
    s32 s1;
    s32 i;
    func_02057fd8();
    func_02057df8();
    CampStatus_Unk_0dd910();
    Unk0ddeb0_Unk_0ddeb0(work->unk_00bc, 2, 15, 0, 5, 10);
    Unk0ddeb0_Unk_0ddeb0(work->unk_00c0, 42, 15, 0, 8, 10);
    func_02057df8();
    p = Unk02e000_Thunk_0202e788();
    if (work->unk_0000 == 14) {
        CampStatus_Unk_0da0e0(work, &p->unk_0008, &p->unk_0012, &work->unk_0180, 2);
    } else if (work->unk_0000 == 18) {
        CampStatus_Unk_0da0e0(work, &p->unk_0012, &work->unk_0180, 0, 1);
    } else {
        CampStatus_Unk_0da0e0(work, &p->unk_0008, &p->unk_0012, 0, 0);
    }
    if (work->unk_0000 == 14) {
        func_020da2cc(p->unk_001c, p->unk_001e, &p->unk_0008.unk_00, &p->unk_0012.unk_00, &work->unk_0180.unk_00, 2);
    } else if (work->unk_0000 == 18) {
        func_020da2cc(work->unk_019c, work->unk_019e, &p->unk_0012.unk_00, &work->unk_0180.unk_00, 0, 1);
    } else {
        func_020da2cc(p->unk_001c, p->unk_001e, &p->unk_0008.unk_00, &p->unk_0012.unk_00, 0, 0);
    }
    if (work->unk_0000 == 14) {
        char *width;
        func_02057ddc(0x8cff4a00);
        func_020a9fd8(1, 24, 27, 2, func_020a9e14(1, data_02150758), 10, data_0215075c, p->unk_006e);
        width = func_020a9e14(1, data_02150760, 0);
        func_020a9fd8(1, 86, 27, 2, width, 10, data_02150768, func_020b80c8(p->unk_006e) - p->unk_0020);
        func_02057df8();
    } else {
        CampStatus_Unk_0da670(p->unk_006e, func_020b80c8(p->unk_006e) - p->unk_0020);
    }
    CampStatus_Unk_0db478(work->unk_0018, work->unk_0080, p->unk_006c);
    if (work->unk_0000 == 18) {
        CampStatusInfo *n0;
        CampStatusInfo *n1;
        CampStatusInfo *o0;
        CampStatusInfo *o1;
        s32 oldv;
        s32 newv;
        u32 id;
        n0 = Unk09974c_Unk_099c60(work->unk_0194[0]);
        o0 = Unk09974c_Unk_099c60(p->unk_0000[0]);
        oldv = 0;
        newv = 0;
        if (o0 != 0) {
            oldv += Unk09974c_Unk_099cc4(o0);
        }
        if (n0 != 0) {
            newv += Unk09974c_Unk_099cc4(n0);
        }
        CampStatus_Unk_0da97c(work->unk_0018, (s16)(oldv + p->unk_0012.unk_04), (s16)(newv + work->unk_0180.unk_04), 1, 0);
        n0 = Unk09974c_Unk_099c60(work->unk_0194[1]);
        o0 = Unk09974c_Unk_099c60(p->unk_0000[1]);
        oldv = 0;
        newv = 0;
        if (o0 != 0) {
            oldv += Unk09974c_Unk_099cc4(o0);
        }
        if (n0 != 0) {
            newv += Unk09974c_Unk_099cc4(n0);
        }
        CampStatus_Unk_0da97c(work->unk_0018, (s16)(oldv + p->unk_0012.unk_04), (s16)(newv + work->unk_0180.unk_04), 1, 1);
        n0 = Unk09974c_Unk_099c60(work->unk_0194[2]);
        n1 = Unk09974c_Unk_099c60(work->unk_0194[3]);
        o0 = Unk09974c_Unk_099c60(p->unk_0000[2]);
        o1 = Unk09974c_Unk_099c60(p->unk_0000[3]);
        oldv = 0;
        newv = 0;
        if (o0 != 0) {
            oldv += o0->unk_04_10;
        }
        if (o1 != 0) {
            oldv += o1->unk_04_10;
        }
        if (n0 != 0) {
            newv += n0->unk_04_10;
        }
        if (n1 != 0) {
            newv += n1->unk_04_10;
        }
        CampStatus_Unk_0da97c(work->unk_0018, (s16)(oldv + p->unk_0012.unk_05), (s16)(newv + work->unk_0180.unk_05), 1, 2);
        id = work->unk_0190;
        for (i = 0; i <= 7; i++) {
            w0 = CampStatus_Unk_0dd500(p->unk_0000, i, 0);
            s0 = func_020dd364(w0, 0, i);
            w1 = CampStatus_Unk_0dd500(p->unk_0000, i, id);
            s1 = func_020dd364(w1, 0, i);
            if (s0 != s1) {
                func_02057ddc(0xff942100);
            } else {
                func_02057df8();
            }
            Unk0ddeb0_Unk_0ddeb0(work->unk_00b4, i * 14 + 7, 67, s1 + 5, 2, 10);
        }
    } else {
        s32 j;
        CampStatusInfo *o0;
        CampStatusInfo *o1;
        s32 v;
        o0 = Unk09974c_Unk_099c60(p->unk_0000[0]);
        if (o0 != 0) {
            CampStatus_Unk_0da97c(work->unk_0018, (s16)(p->unk_0012.unk_04 + Unk09974c_Unk_099cc4(o0)), 0, 0, 0);
        } else {
            CampStatus_Unk_0da97c(work->unk_0018, p->unk_0012.unk_04, 0, 0, 0);
        }
        o0 = Unk09974c_Unk_099c60(p->unk_0000[1]);
        if (o0 != 0) {
            CampStatus_Unk_0da97c(work->unk_0018, (s16)(p->unk_0012.unk_04 + Unk09974c_Unk_099cc4(o0)), 0, 0, 1);
        } else {
            CampStatus_Unk_0da97c(work->unk_0018, 0, 0, 0, 1);
        }
        o0 = Unk09974c_Unk_099c60(p->unk_0000[2]);
        o1 = Unk09974c_Unk_099c60(p->unk_0000[3]);
        v = 0;
        if (o0 != 0) {
            v += o0->unk_04_10;
        }
        if (o1 != 0) {
            v += o1->unk_04_10;
        }
        CampStatus_Unk_0da97c(work->unk_0018, (s16)(v + p->unk_0012.unk_05), 0, 0, 2);
        for (j = 0; j <= 7; j++) {
            w = CampStatus_Unk_0dd500(p->unk_0000, j, 0);
            Unk0ddeb0_Unk_0ddeb0(work->unk_00b4, j * 14 + 7, 67, func_020dd364(w, 0, j) + 5, 2, 10);
        }
    }
    if (p->unk_0000[1] != 0 && (info = Unk09974c_Unk_099c60(p->unk_0000[1])) != 0) {
        CampStatus_Unk_0da8c4(work->unk_00c4, info->unk_0040, work->unk_00e8 != 0 ? work->unk_00f0 : -1);
    }
    if (work->unk_0008 == 0) {
        return;
    }
    func_02057df8();
    if (work->unk_00e8 == 0 && work->unk_0000 == 18) {
        info = Unk09974c_Unk_099c60(work->unk_0190);
        if (info == 0) {
            return;
        }
        if (info->unk_0002 == 3) {
            func_02057ddc(0xff942100);
            Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 168, 0, 23, 10);
            func_02057df8();
            Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 180, 1, 23, 10);
            return;
        }
        if (info->unk_0002 == 4) {
            Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 168, 0, 23, 10);
            func_02057ddc(0xff942100);
            Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 180, 1, 23, 10);
            return;
        }
        Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 168, 0, 23, 10);
        Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 180, 1, 23, 10);
        return;
    }
    Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 168, 0, 23, 10);
    Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 180, 1, 23, 10);
}
void CampStatus_Unk_0d8d60(CampStatusWork *work)
{
    if (Unk09974c_Unk_0998d8(work->unk_00d0) == 0) {
        func_02057ddc(0x7b7b7bff);
    } else {
        func_02057df8();
    }
    Unk0ddeb0_Unk_0ddeb0(work->unk_00c0, 42, 14, 0, 8, 10);
    func_02057df8();
    CampStatus_Unk_0da710(work->unk_00c4, work->unk_00d2, 0, work->unk_00e8 != 0 ? work->unk_00f0 : -1);
    if (work->unk_0008 == 0) {
        return;
    }
    func_02057df8();
    Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 168, 0, 23, 10);
    Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 180, 1, 23, 10);
}
/* Max HP for a level and Vi stat (capped at 999). Shared by the unit pages; the formula is
 * read from CampStatus_Unk_0d8e3c / CampStatus_Unk_0d9388 (hpBase + 6 per level + hpRate% of Vi * 3). */
static inline u16 CampStatus_CalcMaxHp(u8 level, u8 vi, CampStatusBase base)
{
    u16 r;
    s32 v = base.hpBase + (level * 6 + base.hpRate * (vi * 3) / 100);
    if (v > 999) {
        r = 999;
    } else {
        r = v;
    }
    return r;
}
/* Max MP for a level and Ma stat (capped at 999): mpBase + 3 per level + mpRate% of Ma * 2. */
static inline u16 CampStatus_CalcMaxMp(u8 level, u8 ma, CampStatusBase base)
{
    u16 r;
    s32 v = base.mpBase + (level * 3 + base.mpRate * (ma * 2) / 100);
    if (v > 999) {
        r = 999;
    } else {
        r = v;
    }
    return r;
}
/* Unit page (mode 20): stats, HP/MP bars and level line of unit unk_00da, from its entry
 * (unk_025c set) or from its saved record, then the eight slot states and the id grid. */
void CampStatus_Unk_0d8e3c(CampStatusWork *work)
{
    CampStatusStats stats;
    CampStatusBase base;
    CampStatusSavedRecord rec;
    CampStatusStats stats2;
    CampStatusBase base2;
    CampStatusEntry *e;
    CampStatusEntry *e2;
    s32 i;
    func_02057fd8();
    CampStatus_Unk_0ddb9c(work->unk_00da);
    Unk0ddeb0_Unk_0ddeb0(work->unk_00bc, 2, 15, 0, 5, 10);
    Unk0ddeb0_Unk_0ddeb0(work->unk_00c0, 42, 15, 0, 8, 10);
    func_02057df8();
    if (work->unk_025c != 0) {
        e = func_020a1428(work->unk_00da);
        stats.unk_04 = e->unk_1a;
        stats.unk_05 = e->unk_1b;
        stats.unk_06 = e->unk_1c;
        stats.unk_07 = e->unk_1d;
        stats.unk_08 = e->unk_1e;
        CampStatus_Unk_0da0e0(work, &stats, &stats, 0, 0);
        /* stored through a pointer: the call result goes to a temporary first, as in the ROM */
    { CampStatusBase *p = &base; *p = func_020b8804(work->unk_00da); }
        stats.unk_00 = CampStatus_CalcMaxHp(e->unk_03, e->unk_1b, base);
        stats.unk_02 = CampStatus_CalcMaxMp(e->unk_03, e->unk_1e, base);
        func_0209835c(&stats, e->unk_002e);
        func_020da2cc(stats.unk_00, stats.unk_02, &stats.unk_00, &stats.unk_00, 0, 0);
        CampStatus_Unk_0da670(e->unk_03, func_020b8144(work->unk_00da, e->unk_03));
        e2 = func_020a1428(work->unk_00da);
        for (i = 0; i <= 7; i++) {
            Unk0ddeb0_Unk_0ddeb0(work->unk_00b4, i * 14 + 7, 67, func_020dd364(e2->unk_003a[i], e->unk_002e, i) + 5, 2, 10);
        }
        CampStatus_Unk_0da710(work->unk_00c4, e->unk_002e, 0, work->unk_00e8 != 0 ? work->unk_00f0 : -1);
    } else {
        CampStatusEntry *e3;
        s32 j;
        Unk02e000_SetRecord(work->unk_00da, &rec);
        stats2.unk_04 = rec.unk_0001;
        stats2.unk_05 = rec.unk_0003;
        stats2.unk_06 = rec.unk_0004;
        stats2.unk_07 = rec.unk_0005;
        stats2.unk_08 = rec.unk_0002;
        CampStatus_Unk_0da0e0(work, &stats2, &stats2, 0, 0);
        { CampStatusBase *p = &base2; *p = func_020b8804(work->unk_00da); }
        stats2.unk_00 = CampStatus_CalcMaxHp(rec.unk_0000, rec.unk_0003, base2);
        stats2.unk_02 = CampStatus_CalcMaxMp(rec.unk_0000, rec.unk_0002, base2);
        func_0209835c(&stats2, rec.unk_0010);
        func_020da2cc(stats2.unk_00, stats2.unk_02, &stats2.unk_00, &stats2.unk_00, 0, 0);
        CampStatus_Unk_0da670(rec.unk_0000, func_020b8144(work->unk_00da, rec.unk_0000) - rec.unk_0020);
        e3 = func_020a1428(work->unk_00da);
        for (j = 0; j <= 7; j++) {
            Unk0ddeb0_Unk_0ddeb0(work->unk_00b4, j * 14 + 7, 67, func_020dd364(e3->unk_003a[j], rec.unk_0010, j) + 5, 2, 10);
        }
        CampStatus_Unk_0da710(work->unk_00c4, rec.unk_0010, 0, work->unk_00e8 != 0 ? work->unk_00f0 : -1);
    }
    if (work->unk_0008 == 0) {
        return;
    }
    if (work->unk_00e8 != 0 || work->unk_01a0 != 0) {
        func_02057df8();
    } else {
        CampStatus_Unk_0ddb9c(work->unk_00da);
    }
    Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 168, 0, 23, 10);
    func_02057df8();
    Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 180, 1, 23, 10);
}
/* Unit compare page (mode 21): the unit's stats against its saved record (max HP/MP from
 * CampStatus_CalcMaxHp/Mp, current HP/MP clamped to the new maxima), level and exp lines
 * coloured by the change, and the eight slot states (changed ones in orange). */
void CampStatus_Unk_0d9388(CampStatusWork *work, CampStatusUnit *unit)
{
    CampStatusSavedRecord rec;
    CampStatusStats stats;
    CampStatusBase base;
    CampStatusEntry *e;
    char *width;
    s32 s0;
    s32 s1;
    s32 i;
    func_02057fd8();
    CampStatus_Unk_0ddb9c(work->unk_00cc->unk_0036);
    Unk0ddeb0_Unk_0ddeb0(work->unk_00bc, 2, 15, 0, 5, 10);
    Unk0ddeb0_Unk_0ddeb0(work->unk_00c0, 42, 15, 0, 8, 10);
    func_02057df8();
    Unk02e000_SetRecord(unit->unk_0036, &rec);
    /* stored through a pointer: the call result goes to a temporary first, as in the ROM */
    { CampStatusBase *p = &base; *p = func_020b8804(unit->unk_0036); }
    stats.unk_00 = CampStatus_CalcMaxHp(rec.unk_0000, rec.unk_0003, base);
    stats.unk_02 = CampStatus_CalcMaxMp(rec.unk_0000, rec.unk_0002, base);
    stats.unk_04 = rec.unk_0001;
    stats.unk_05 = rec.unk_0003;
    stats.unk_06 = rec.unk_0004;
    stats.unk_07 = rec.unk_0005;
    stats.unk_08 = rec.unk_0002;
    func_0209835c(&stats, rec.unk_0010);
    if (unit->unk_001e > unit->unk_000a.unk_00) {
        unit->unk_001e = unit->unk_000a.unk_00;
    }
    if (unit->unk_0020 > unit->unk_000a.unk_02) {
        unit->unk_0020 = unit->unk_000a.unk_02;
    }
    CampStatus_Unk_0da0e0(work, &unit->unk_0000, &unit->unk_000a, &stats, 3);
    func_020da2cc(unit->unk_000a.unk_00, unit->unk_000a.unk_02, &unit->unk_0000.unk_00, &unit->unk_000a.unk_00, &stats.unk_00, 3);
    func_02057df8();
    if (unit->unk_0038 > rec.unk_0000) {
        func_02057ddc(0x8cff4a00);
    } else if (unit->unk_0038 < rec.unk_0000) {
        func_02057ddc(0xff290000);
    }
    func_020a9fd8(1, 24, 27, 2, func_020a9e14(1, data_02150794), 10, data_02150798, unit->unk_0038);
    func_02057df8();
    if (unit->unk_0038 > rec.unk_0000 || (unit->unk_0038 == rec.unk_0000 && unit->unk_0024 > rec.unk_0020)) {
        func_02057ddc(0x8cff4a00);
    } else if (unit->unk_0038 < rec.unk_0000 || (unit->unk_0038 == rec.unk_0000 && unit->unk_0024 < rec.unk_0020)) {
        func_02057ddc(0xff290000);
    }
    width = func_020a9e14(1, data_0215079c, 0);
    func_020a9fd8(1, 86, 27, 2, width, 10, data_021507a4, func_020b8144(unit->unk_0036, unit->unk_0038) - unit->unk_0024);
    func_02057df8();
    e = func_020a1428(unit->unk_0036);
    for (i = 0; i <= 7; i++) {
        s0 = func_020dd364(e->unk_003a[i], unit->unk_0028, i);
        s1 = func_020dd364(e->unk_003a[i], rec.unk_0010, i);
        if (s0 != s1) {
            func_02057ddc(0xff942100);
        } else {
            func_02057df8();
        }
        Unk0ddeb0_Unk_0ddeb0(work->unk_00b4, i * 14 + 7, 67, s0 + 5, 2, 10);
    }
    CampStatus_Unk_0da710(work->unk_00c4, rec.unk_0010, unit->unk_0028, work->unk_00e8 != 0 ? work->unk_00f0 : -1);
    if (work->unk_0008 == 0) {
        return;
    }
    if (work->unk_00e8 != 0 || work->unk_01a0 != 0) {
        func_02057df8();
    } else {
        CampStatus_Unk_0ddb9c(work->unk_00cc->unk_0036);
    }
    Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 168, 0, 23, 10);
    func_02057df8();
    Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 180, 1, 23, 10);
}
/* Record page (mode 3): stats, HP/MP bars and level line of record unk_00da from
 * func_020a1740, the eight slot states (slot icons while the gauge is below unk_005b),
 * and either three record entries with the pulsing cursor (unk_01a0), the empty grid,
 * or the id grid. */
void CampStatus_Unk_0d9830(CampStatusWork *work)
{
    CampStatusRecordSet *rs;
    CampStatusStats stats;
    s32 i;
    func_02057fd8();
    CampStatus_Unk_0ddb9c(work->unk_00da);
    Unk0ddeb0_Unk_0ddeb0(work->unk_00bc, 2, 15, 0, 5, 10);
    Unk0ddeb0_Unk_0ddeb0(work->unk_00c0, 42, 15, 0, 8, 10);
    func_02057df8();
    rs = func_020a1740(work->unk_00da);
    stats.unk_00 = rs->unk_0004;
    stats.unk_02 = rs->unk_0008;
    stats.unk_04 = rs->unk_000c[0];
    stats.unk_05 = rs->unk_000c[1];
    stats.unk_06 = rs->unk_000c[2];
    stats.unk_07 = rs->unk_000c[3];
    stats.unk_08 = rs->unk_000c[4];
    CampStatus_Unk_0da0e0(work, &stats, &stats, 0, 0);
    if (rs->unk_16_1) {
        func_020da2cc(stats.unk_00, stats.unk_02, &stats.unk_00, &stats.unk_00, 0, 4);
    } else {
        func_020da2cc(stats.unk_00, stats.unk_02, &stats.unk_00, &stats.unk_00, 0, 0);
    }
    CampStatus_Unk_0da670(rs->unk_0002, func_020b8144(rs->unk_0000, rs->unk_0002));
    for (i = 0; i <= 7; i++) {
        if (Unk02e000_GetRecordUnk1e(work->unk_00da) < rs->unk_005b) {
            Unk0ddeb0_Unk_0ddeb0(work->unk_00b4, i * 14 + 7, 67, 11, 1, 10);
        } else {
            Unk0ddeb0_Unk_0ddeb0(work->unk_00b4, i * 14 + 7, 67, func_020dd364(rs->unk_0022[i], work->unk_00dc, i) + 5, 2, 10);
        }
    }
    if (work->unk_00f8 == 0) {
        return;
    }
    if (work->unk_01a0 != 0) {
        s32 n = 0;
        s32 k;
        s8 len;
        s32 j;
        for (k = 0; k < 3; k++) {
            if (Unk02e000_GetRecordUnk1e(work->unk_00da) < 100) {
                if (rs->rec[k].id != 0) {
                    n++;
                }
                Unk0ddeb0_Unk_0ddeb0(work->unk_00b4, k * 85 + 4, 155, 11, 1, 10);
                Unk0ddeb0_Unk_0ddeb0(work->unk_00b4, k * 85 + 14, 155, 11, 1, 10);
                Unk0ddeb0_Unk_0ddeb0(work->unk_00b4, k * 85 + 24, 155, 11, 1, 10);
            } else if (rs->rec[k].id != 0) {
                Unk0ddeb0_Unk_0ddeb0(work->unk_00c4, n * 85 + 4, 155, n + 1, 8, 10);
                n++;
            }
        }
        len = 0;
        for (j = 0; j < 10; j++) {
            if (work->unk_00c4->unk_0014[j] == 0x8001) {
                break;
            }
            len++;
        }
        Unk0ddeb0_Unk_0ddeb0(work->unk_00c4, 128 - len * 10 / 2, 142, 0, 10, 10);
        func_02057fd8();
        func_02057df8();
        func_02057e18(CampStatus_Unk_0db288(data_0215f05c.unk_0018));
        func_02058f10(2, 0x1dd4, (work->unk_00f0 % 3) * 85, 13, 83, 12, 9);
        func_02057e18(31);
    } else if (Unk02e000_GetRecordUnk1e(work->unk_00da) < rs->unk_005b) {
        /* "???" in every grid slot: x0..x2 are the three glyph columns of slot k */
        s32 row;
        s32 k;
        s32 x0;
        s32 x1;
        s32 x2;
        s32 y;
        for (row = 0, y = 140; row < 2; row++, y += 13) {
            for (k = 0, x0 = 4, x1 = 14, x2 = 24; k < 3; x0 += 85, x1 += 85, x2 += 85, k++) {
                Unk0ddeb0_Unk_0ddeb0(work->unk_00b4, x0, y, 11, 1, 10);
                Unk0ddeb0_Unk_0ddeb0(work->unk_00b4, x1, y, 11, 1, 10);
                Unk0ddeb0_Unk_0ddeb0(work->unk_00b4, x2, y, 11, 1, 10);
            }
        }
    } else {
        CampStatus_Unk_0da710(work->unk_00c4, work->unk_00dc, 0, work->unk_00e8 != 0 ? work->unk_00f0 : -1);
    }
    if (work->unk_0008 == 0) {
        return;
    }
    if (work->unk_00e8 != 0 || work->unk_01a0 != 0) {
        func_02057df8();
    } else {
        CampStatus_Unk_0ddb9c(work->unk_00da);
    }
    Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 168, 0, 23, 10);
    func_02057df8();
    Unk0ddeb0_Unk_0ddeb0(work->unk_00c8, 13, 180, 1, 23, 10);
}
/* Draw the 0..100 gauge of record id as a 60-pixel bar (value * 6 / 10) split at the two
 * marks unk_005a/unk_005b (pieces 0x1dc1..0x1dc3, mark ticks 0x1dc4), or the full-gauge frame
 * 32 at 100. With flag 0x706 and Unk02ee5c_GetRecordFlagB(id), add frame 69 and the blinking
 * overlay (alpha ramp over a 28-tick cycle). */
void CampStatus_Unk_0d9d54(u16 id)
{
    CampStatusRecordSet *rs;
    s32 filled;
    u16 markA;
    u16 markB;
    s16 w0;
    s16 w1;
    s16 w2;
    CampStatusDrawParam param;
    s32 t;
    func_02057df8();
    rs = func_020a1740(id);
    filled = (Unk02e000_GetRecordUnk1e(id) << 12) / 10 * 6 >> 12;
    markA = (rs->unk_005a << 12) / 10 * 6 >> 12;
    markB = (rs->unk_005b << 12) / 10 * 6 >> 12;
    if (filled <= 0) {
        return;
    }
    if (Unk02e000_GetRecordUnk1e(id) >= 100) {
        func_0205de40(2, data_02176be4->unk_0018, 32, 0, 0, 1.0f, 1.0f, 0, 1.0f, 3);
    } else {
        if (filled < markA) {
            w0 = filled;
        } else {
            w0 = markA - 1;
            func_02058f10(2, 0x1dc4, markA + 193, 135, 1, 3, 3);
        }
        if (filled >= markB) {
            w1 = markB - markA - 1;
            func_02058f10(2, 0x1dc4, markB + 193, 135, 1, 3, 3);
        } else {
            w1 = filled - markA;
        }
        w2 = filled - markB;
        if (w0 > 0) {
            func_02058f10(2, 0x1dc1, 0, 0, w0, 3, 3);
        }
        if (w1 > 0) {
            func_02058f10(2, 0x1dc2, markA, 0, w1, 3, 3);
        }
        if (w2 > 0) {
            func_02058f10(2, 0x1dc3, markB, 0, w2, 3, 3);
        }
    }
    if (Unk0e651c_Unk_0e666c(0x706) == 0) {
        return;
    }
    if (Unk02ee5c_GetRecordFlagB(id) == 0) {
        return;
    }
    func_0205de40(2, data_02176be4->unk_0018, 69, 0, 0, 1.0f, 1.0f, 0, 1.0f, 3);
    func_02008904(func_0205e318(data_02176be4->unk_0018, 148), &param, sizeof(param));
    t = data_0215f05c.unk_0018 % 28;
    if (t % 2 == 1) {
        t++;
    }
    if (t >= 28) {
        t = 0;
    }
    if (t < 8) {
        param.alpha = (0xff000 - t * 0x1fe00) >> 12;
    } else {
        param.alpha = ((t - 8) * 0xcc00) >> 12;
    }
    func_0205e048(2, data_02176be4->unk_0018, &param, 0, 0, 1.0f, 1.0f, 0, 1.0f, 5, 1);
    func_02057e18(31);
}
/* Draw two numbers (a at x 24, b at x 86, y 27) with func_020a9fd8, after resetting the colour. */
void CampStatus_Unk_0da670(u32 a, u32 b)
{
    func_02057df8();
    func_020a9fd8(1, 24, 27, 2, func_020a9e14(1, data_021507cc), 10, data_021507d0, a);
    func_020a9fd8(1, 86, 27, 2, func_020a9e14(1, data_021507d4, 0), 10, data_021507dc, b);
}
/* Draw the six slots of a 3x2 grid on obj (x 4 + 85 * col, y 140 + 13 * row) with a pulsing
 * cursor at sel when sel >= 0. With ref, each ref id not found in ids is drawn in orange
 * (0xff942100); empty slots are skipped. */
void CampStatus_Unk_0da710(void *obj, const u16 *ids, const u16 *ref, s32 sel)
{
    s32 row;
    s32 col;
    s32 k;
    s32 b;                      /* row * 3: index of the row's first slot */
    s32 x;
    s32 y;
    if (sel >= 0) {
        func_02057fd8();
        func_02057df8();
        func_02057e18(CampStatus_Unk_0db288(data_0215f05c.unk_0018));
        func_02058f10(2, 0x1dd4, (sel % 3) * 85, (sel / 3) * 13, 83, 12, 9);
        func_02057e18(31);
    }
    func_02057fd8();
    for (row = 0, b = 0, y = 140; row < 2; row++, b += 3, y += 13) {
        for (col = 0, x = 4; col < 3; x += 85, col++) {
            func_02057df8();
            if (ref != 0) {
                for (k = 0; k < 6; k++) {
                    if (ids[k] == ref[b + col]) {
                        break;
                    }
                }
                if (k == 6) {
                    func_02057ddc(0xff942100);
                }
                if (ref[b + col] != 0) {
                    Unk0ddeb0_Unk_0ddeb0(obj, x, y, col + b, 8, 10);
                }
            } else if (ids != 0) {
                if (ids[b + col] != 0) {
                    Unk0ddeb0_Unk_0ddeb0(obj, x, y, col + b, 8, 10);
                }
            }
        }
    }
}
/* When sel >= 0, draw the pulsing cursor bar at row sel (85 px per row, alpha from the
 * CampStatus_Unk_0db288 ramp); then draw the three slots of obj. */
void CampStatus_Unk_0da8c4(void *obj, const u16 *ids, s32 sel)
{
    s32 i;
    if (sel >= 0) {
        func_02057df8();
        func_02057e18(CampStatus_Unk_0db288(data_0215f05c.unk_0018));
        func_02058f10(2, 0x1dd4, sel * 85, 13, 83, 12, 9);
        func_02057e18(31);
    }
    func_02057fd8();
    for (i = 0; i < 3; i++) {
        func_02057df8();
        Unk0ddeb0_Unk_0ddeb0(obj, i * 85 + 4, 153, i, 8, 10);
    }
}
/* Draw value b (mode 1) or a (other modes) in slot `slot` with the compare colour from
 * CampStatus_Unk_0db3e0; in mode 1 a bobbing arrow (frame 48 up / 49 down, 24-tick cycle)
 * shows whether b is above or below a. */
void CampStatus_Unk_0da97c(u32 obj, s32 a, s32 b, s32 mode, u8 slot)
{
    char *width = func_020a9e14(1, data_021507e0);
    CampStatus_Unk_0db3e0(a, b, 0, mode);
    if (mode == 1) {
        func_020a9fd8(1, slot * 85 + 64, 143, 2, width, 10, data_021507e4, b);
        if (b > a) {
            s32 t = data_0215f05c.unk_0018 % 24;
            s32 dy;
            if (t < 6) {
                dy = 0;
            } else if (t < 12) {
                dy = -1;
            } else if (t < 18) {
                dy = -2;
            } else {
                dy = -1;
            }
            func_0205dee8(2, obj, 48, slot * 85, dy, 1.0f, 1.0f, 0, 1.0f, 4);
        } else if (b < a) {
            s32 t = data_0215f05c.unk_0018 % 24;
            s32 dy;
            if (t < 6) {
                dy = -2;
            } else if (t < 12) {
                dy = -1;
            } else if (t < 18) {
                dy = 0;
            } else {
                dy = -1;
            }
            func_0205dee8(2, obj, 49, slot * 85, dy, 1.0f, 1.0f, 0, 1.0f, 4);
        }
    } else {
        func_020a9fd8(1, slot * 85 + 64, 143, 2, width, 10, data_021507e8, a);
    }
    func_02057df8();
}
/* Draw one stat row (row 0-4, 11 px apart): label frame 20, the value next in the compare colour,
 * and its bar. While unk_0114 is clear the bar animates towards cur/next (steps of a fifth of the
 * distance, at least 3); afterwards mode 2 shows the gain add blinking, mode 3 and the default
 * show the change with an arrow (resource 0x1f00). */
void CampStatus_Unk_0dab5c(CampStatusWork *work, s16 cur, s32 next, s32 add, u8 row, u32 mode)
{
    char *width = func_020a9e14(1, data_021507ec);
    s32 y = row * 11;
    func_0205dee8(2, work->unk_0018, 20, 0, y, 1.0f, 1.0f, 0, 1.0f, 4);
    CampStatus_Unk_0db3e0(cur, next, add, mode);
    func_020a9fd8(1, 17, y + 84, 2, width, 10, data_021507f0, next);
    func_02057df8();
    if (work->unk_0114 == 0) {
        if (work->unk_0118[row] < cur) {
            if (cur > 15) {
                work->unk_0118[row] += cur / 5;
            } else {
                work->unk_0118[row] += 3;
            }
            if (work->unk_0118[row] >= cur) {
                work->unk_0118[row] = cur;
                work->unk_0118[row + 5] = cur;
            }
        } else if (next > cur) {
            if (work->unk_0118[row + 5] < next) {
                s32 d = next - cur;
                if (d > 15) {
                    work->unk_0118[row + 5] += d / 5;
                } else {
                    work->unk_0118[row + 5] += 3;
                }
                if (work->unk_0118[row + 5] > next) {
                    work->unk_0118[row + 5] = next;
                }
            }
            func_02058f10(2, 0x1dba, work->unk_0118[row], y, work->unk_0118[row + 5] - work->unk_0118[row], 5, 5);
        } else if (next < cur) {
            if (work->unk_0118[row + 5] > next) {
                s32 d = cur - next;
                if (d > 15) {
                    work->unk_0118[row + 5] -= d / 5;
                } else {
                    work->unk_0118[row + 5] -= 3;
                }
                if (work->unk_0118[row + 5] < next) {
                    work->unk_0118[row + 5] = next;
                }
            }
            func_02058f10(2, 0x1dbb, work->unk_0118[row + 5], y, work->unk_0118[row] - work->unk_0118[row + 5], 5, 5);
        }
        func_02058f10(2, 0x1db9, 0, y, work->unk_0118[row], 5, 4);
        return;
    }
    if (mode == 2) {
        if (next > cur) {
            func_02058f10(2, 0x1db9, 0, row * 11, cur - add, 5, 4);
            func_02058f10(2, 0x1dba, cur, row * 11, next - cur, 5, 4);
        } else if (next < cur) {
            func_02058f10(2, 0x1db9, 0, row * 11, next - add, 5, 4);
            func_02058f10(2, 0x1dbb, next, row * 11, cur - next, 5, 4);
        } else {
            func_02058f10(2, 0x1db9, 0, y, cur - add, 5, 4);
        }
        if (add <= 0) {
            return;
        }
        func_02057e18(CampStatus_Unk_0db2dc(work->unk_0010));
        if (next < cur) {
            func_02058f10(2, 0x1dbc, next - add, y, add, 5, 5);
        } else {
            func_02058f10(2, 0x1dbc, cur - add, y, add, 5, 5);
        }
        func_02057e18(31);
        return;
    }
    if (mode == 3) {
        if (next > add) {
            func_02058f10(2, 0x1db9, 0, row * 11, add, 5, 4);
            func_02058f10(2, 0x1dba, add, row * 11, next - add, 5, 4);
        } else if (next < add) {
            func_02058f10(2, 0x1db9, 0, row * 11, next, 5, 4);
            func_02058f10(2, 0x1dbb, next, row * 11, add - next, 5, 4);
        } else {
            func_02058f10(2, 0x1db9, 0, y, add, 5, 4);
        }
        func_02057fd8();
        func_02057e18(CampStatus_Unk_0db214(work->unk_0010));
        func_02058e9c(2, 0x1f00, next, y, 1.0f, 0, 5);
        func_02057e18(31);
        return;
    }
    if (next > cur) {
        func_02058f10(2, 0x1db9, 0, row * 11, cur, 5, 4);
        func_02058f10(2, 0x1dba, cur, row * 11, next - cur, 5, 4);
    } else if (next < cur) {
        func_02058f10(2, 0x1db9, 0, row * 11, next, 5, 4);
        func_02058f10(2, 0x1dbb, next, row * 11, cur - next, 5, 4);
    } else {
        func_02058f10(2, 0x1db9, 0, y, cur, 5, 4);
    }
    func_02057fd8();
    func_02057e18(CampStatus_Unk_0db214(work->unk_0010));
    func_02058e9c(2, 0x1f00, next, y, 1.0f, 0, 5);
    func_02057e18(31);
}
/* Triangle-ish ramp over a 120-tick period: 11 rising to 31 over ticks 0..45, hold 31 to 74,
 * then fall back (4.12 fixed point, slope 0x71c). */
u8 CampStatus_Unk_0db214(s32 t)
{
    s32 r = t % 120;
    s32 v = 0xb000;
    if (r <= 45) {
        v += r * 0x71c;
        return v >> 12;
    }
    if (r < 75) {
        return 31;
    }
    v += 0x14000 - (r - 75) * 0x71c;
    return v >> 12;
}
/* Ramp over a 50-tick period: 31 falling to 16 over ticks 0..40, then back up (4.12 fixed point). */
u8 CampStatus_Unk_0db288(s32 t)
{
    s32 r = t % 50;
    s32 v = 0x1f000;
    if (r <= 40) {
        v -= r * 0x600;
    } else {
        v -= 0xf000 - (r - 40) * 0x1800;
    }
    return v >> 12;
}

/* Ramp over a 40-tick period: 18 rising to 31 over ticks 0..10, then falling (4.12 fixed point). */
u8 CampStatus_Unk_0db2dc(s32 t)
{
    s32 r = t % 40;
    s32 v;
    if (r <= 10) {
        v = 0x12000;
        v += r * 0x13d7;
    } else {
        v = 0x1f000 - (r - 10) * 0x6ee;
    }
    return v >> 12;
}

/* Set the text colour for a compared value: mode 1 compares b against a, mode 3 b against c
 * (green 0x8cff4a00 when larger, red 0xff290000 when smaller), mode 2 is green when c > 0.
 * Equal values (and other modes) keep the default colour from func_02057df8. */
void CampStatus_Unk_0db3e0(s32 a, s32 b, s32 c, s32 mode)
{
    func_02057df8();
    if (mode == 1) {
        if (b > a) {
            func_02057ddc(0x8cff4a00);
        } else if (b < a) {
            func_02057ddc(0xff290000);
        }
        return;
    }
    if (mode == 2) {
        if (c > 0) {
            func_02057ddc(0x8cff4a00);
        }
        return;
    }
    if (mode == 3) {
        if (b > c) {
            func_02057ddc(0x8cff4a00);
        } else if (b < c) {
            func_02057ddc(0xff290000);
        }
    }
}

/* For a non-zero idx: draw frame 6 of obj, the resource for Unk0ddeb0_Unk_0ddfd8(idx) at
 * (109, 13), and frame data_0213c600[idx] of obj2. */
void CampStatus_Unk_0db478(u32 obj, u32 obj2, u32 idx)
{
    if (idx == 0) {
        return;
    }
    func_0205dee8(2, obj, 6, 0, 0, 1.0f, 1.0f, 0, 1.0f, 2);
    func_02057e18(31);
    func_02057df8();
    func_02058e9c(2, Unk0ca69c_Unk_0ca6a4(Unk0ddeb0_Unk_0ddfd8(idx)), 109, 13, 1.0f, 0, 3);
    func_0205de40(2, obj2, data_0213c600[idx], 0, 0, 1.0f, 1.0f, 0, 1.0f, 3);
}

/* Refresh the icon line on unk_00c8 for the current screen mode: with unk_024a < 0 only the
 * placeholder icons (CampStatus_Unk_0dbf24) or a clear; otherwise the per-mode detail
 * helpers. */
void CampStatus_Unk_0db548(CampStatusWork *work)
{
    if (work->unk_024a < 0) {
        if (work->unk_0008 != 0) {
            switch (work->unk_0000) {
            case 2:
                if (work->unk_00cc->unk_0036 == 0) {
                    CampStatus_Unk_0dbf24(work, 9);
                } else {
                    Unk0ddeb0_Unk_0ddf0c(work->unk_00c8);
                }
                break;
            case 11:
                if (work->unk_00cc->unk_0036 == 0) {
                    if (work->unk_0250 != 0) {
                        CampStatus_Unk_0dbf24(work, 10);
                    } else {
                        CampStatus_Unk_0dbf24(work, 8);
                    }
                } else {
                    Unk0ddeb0_Unk_0ddf0c(work->unk_00c8);
                }
                break;
            case 21:
                if (work->unk_00cc->unk_0036 == 0) {
                    CampStatus_Unk_0dbf24(work, 9);
                } else {
                    Unk0ddeb0_Unk_0ddf0c(work->unk_00c8);
                }
                break;
            case 20:
                if (work->unk_00da == 0) {
                    CampStatus_Unk_0dbf24(work, 9);
                } else {
                    Unk0ddeb0_Unk_0ddf0c(work->unk_00c8);
                }
                break;
            case 3:
                if (work->unk_00da == 0) {
                    CampStatus_Unk_0dbf24(work, 9);
                } else {
                    Unk0ddeb0_Unk_0ddf0c(work->unk_00c8);
                }
                break;
            default:
                Unk0ddeb0_Unk_0ddf0c(work->unk_00c8);
                break;
            }
        } else {
            Unk0ddeb0_Unk_0ddf0c(work->unk_00c8);
        }
    } else if (work->unk_0004 == 0) {
        switch (work->unk_0000) {
        case 0:
            break;
        case 1:
            CampStatus_Unk_0db824(work);
            break;
        case 2:
            if (work->unk_00cc->unk_0036 == 0) {
                CampStatus_Unk_0dbf24(work, 9);
            } else {
                CampStatus_Unk_0dba84(work, work->unk_00cc->unk_0036);
            }
            break;
        case 11:
            if (work->unk_00cc->unk_0036 == 0) {
                if (work->unk_0250 != 0) {
                    CampStatus_Unk_0dbf24(work, 10);
                } else {
                    CampStatus_Unk_0dbf24(work, 8);
                }
            } else {
                CampStatus_Unk_0dba84(work, work->unk_00cc->unk_0036);
            }
            break;
        case 21:
            if (work->unk_00cc->unk_0036 == 0) {
                CampStatus_Unk_0dbf24(work, 9);
            } else {
                CampStatus_Unk_0dba84(work, work->unk_00cc->unk_0036);
            }
            break;
        case 20:
            if (work->unk_00da == 0) {
                CampStatus_Unk_0dbf24(work, 9);
            } else {
                CampStatus_Unk_0dba84(work, work->unk_00da);
            }
            break;
        case 3:
            if (work->unk_00da == 0) {
                CampStatus_Unk_0dbf24(work, 9);
            } else {
                CampStatus_Unk_0dbbbc(work, work->unk_00da);
            }
            break;
        case 10:
            CampStatus_Unk_0dbd04(work, work->unk_0248);
            break;
        case 18:
            CampStatus_Unk_0dbdac(work, (u16)work->unk_0190);
            break;
        }
    } else if (work->unk_0000 == 18) {
        CampStatus_Unk_0dbdac(work, (u16)work->unk_0190);
    }
}

/* For both player ids (+0x00, +0x02): pick icon 1/0 (resp. 3/2) by whether the record's two
 * nibbles differ and run CampStatus_Unk_0db910 on it; show both icons on unk_00c8 only when both ids
 * are set, else clear it. */
void CampStatus_Unk_0db824(CampStatusWork *work)
{
    u32 icons[2] = {0, 0};
    CampStatusPlayer *p = Unk02e000_Thunk_0202e788();
    CampStatusInfo *info;
    if (p->unk_0000[0] != 0 && (info = Unk09974c_Unk_099c60(p->unk_0000[0])) != 0) {
        if (info->lo != info->hi) {
            icons[0] = 1;
        } else {
            icons[0] = 0;
        }
        CampStatus_Unk_0db910(info);
    }
    if (p->unk_0000[1] != 0 && (info = Unk09974c_Unk_099c60(p->unk_0000[1])) != 0) {
        if (info->lo != info->hi) {
            icons[1] = 3;
        } else {
            icons[1] = 2;
        }
        CampStatus_Unk_0db910(info);
    }
    if (p->unk_0000[0] != 0 && p->unk_0000[1] != 0) {
        CampStatus_Unk_0dde3c(work->unk_00c8, 14, 0, icons, 2);
        return;
    }
    Unk0ddeb0_Unk_0ddf0c(work->unk_00c8);
}

/* Push info's values into the slots via func_0204fcb0/func_0204faf0: entries of groups (14, 1),
 * (14, 2) and (14, 3) go to slots 1-3 when unk_0002 is 3 and to slots 4-6 when it is 4; the
 * nibbles go through func_0204faf0 (the high one only when it differs). */
void CampStatus_Unk_0db910(CampStatusInfo *info)
{
    u32 v;
    if (info == 0) {
        return;
    }
    v = func_0204fed8(func_020445f4(14, 1), info->unk_0009);
    if (info->unk_0002 == 3) {
        func_0204fcb0(1, v);
    }
    if (info->unk_0002 == 4) {
        func_0204fcb0(4, v);
    }
    if (info->unk_0002 == 3) {
        func_0204faf0(1, info->lo);
        if (info->lo != info->hi) {
            func_0204faf0(2, info->hi);
        }
    }
    if (info->unk_0002 == 4) {
        func_0204faf0(3, info->lo);
        if (info->lo != info->hi) {
            func_0204faf0(4, info->hi);
        }
    }
    v = func_0204fed8(func_020445f4(14, 2), info->unk_04_20);
    if (info->unk_0002 == 3) {
        func_0204fcb0(2, v);
    }
    if (info->unk_0002 == 4) {
        func_0204fcb0(5, v);
    }
    v = func_0204fed8(func_020445f4(14, 3), info->unk_000b);
    if (info->unk_0002 == 3) {
        func_0204fcb0(3, v);
    }
    if (info->unk_0002 == 4) {
        func_0204fcb0(6, v);
    }
}

/* Fill slots 1-5 from entry id's values (groups (14, 1..4)) and show icon data_0213c568[4] on
 * unk_00c8, or icon 5 when the two 3-bit values at +0x0a differ. */
void CampStatus_Unk_0dba84(CampStatusWork *work, u16 id)
{
    u32 icon = data_0213c568[4];
    CampStatusEntry *e = func_020a1428(id);
    u32 tab = func_020445f4(14, 4);
    func_0204fcb0(4, func_0204fed8(tab, e->unk_04));
    func_0204fcb0(5, func_0204fed8(tab, e->kind));
    func_0204fcb0(1, func_0204fed8(func_020445f4(14, 1), e->unk_0a_1));
    func_0204faf0(1, e->unk_0a_5);
    if (e->unk_0a_5 != e->unk_0a_8) {
        icon = 5;
        func_0204faf0(2, e->unk_0a_8);
    }
    func_0204fcb0(2, func_0204fed8(func_020445f4(14, 2), e->unk_0c));
    func_0204fcb0(3, func_0204fed8(func_020445f4(14, 3), e->unk_0e));
    CampStatus_Unk_0dde3c(work->unk_00c8, 14, 0, &icon, 1);
}

/* Like CampStatus_Unk_0dba84, but slots 1-3 and the icon test come from func_020a1740(id) (+0x16..+0x1a)
 * and the default icon is data_0213c568[1]. */
void CampStatus_Unk_0dbbbc(CampStatusWork *work, u16 id)
{
    u32 icon = data_0213c568[1];
    CampStatusEntry *e = func_020a1428(id);
    CampStatusRecordSet *rs = func_020a1740(id);
    u32 tab = func_020445f4(14, 4);
    func_0204fcb0(4, func_0204fed8(tab, e->unk_04));
    func_0204fcb0(5, func_0204fed8(tab, e->kind));
    func_0204fcb0(1, func_0204fed8(func_020445f4(14, 1), rs->unk_16_5));
    func_0204faf0(1, rs->unk_16_9);
    if (rs->unk_16_9 != rs->unk_16_c) {
        icon = 5;
        func_0204faf0(2, rs->unk_16_c);
    }
    func_0204fcb0(2, func_0204fed8(func_020445f4(14, 2), rs->unk_0018));
    func_0204fcb0(3, func_0204fed8(func_020445f4(14, 3), rs->unk_001a));
    CampStatus_Unk_0dde3c(work->unk_00c8, 14, 0, &icon, 1);
}

/* Show icon data_0213c568[3] on unk_00c8 when Unk09974c_Unk_0998d8(unk_00d0) is 0; otherwise
 * show data_0213c568[0], or 7 after func_0204faf0(10, id) when id is not 0xffff. */
void CampStatus_Unk_0dbd04(CampStatusWork *work, u32 id)
{
    u32 other;
    u32 icon;
    if (Unk09974c_Unk_0998d8(work->unk_00d0) == 0) {
        other = data_0213c568[3];
        CampStatus_Unk_0dde3c(work->unk_00c8, 14, 0, &other, 1);
        return;
    }
    icon = data_0213c568[0];
    if (id != 0xffff) {
        icon = 7;
        func_0204faf0(10, id);
    }
    CampStatus_Unk_0dde3c(work->unk_00c8, 14, 0, &icon, 1);
}

/* Icons for record id: unk_0002 3 fills the first icon from it and the second from the
 * player's +0x02 record, 4 the other way round (player's +0x00 record); both then go to
 * unk_00c8. Other values fall back to CampStatus_Unk_0db824. */
void CampStatus_Unk_0dbdac(CampStatusWork *work, u32 id)
{
    u32 icons[2] = {0, 0};
    CampStatusPlayer *p = Unk02e000_Thunk_0202e788();
    CampStatusInfo *info = Unk09974c_Unk_099c60(id);
    if (info == 0) {
        return;
    }
    if (info->unk_0002 == 3) {
        if (info->lo != info->hi) {
            icons[0] = 1;
        } else {
            icons[0] = 0;
        }
        CampStatus_Unk_0db910(info);
        if (p->unk_0000[1] != 0 && (info = Unk09974c_Unk_099c60(p->unk_0000[1])) != 0) {
            if (info->lo != info->hi) {
                icons[1] = 3;
            } else {
                icons[1] = 2;
            }
            CampStatus_Unk_0db910(info);
        }
        CampStatus_Unk_0dde3c(work->unk_00c8, 14, 0, icons, 2);
        return;
    }
    if (info->unk_0002 == 4) {
        if (info->lo != info->hi) {
            icons[1] = 3;
        } else {
            icons[1] = 2;
        }
        CampStatus_Unk_0db910(info);
        if (p->unk_0000[0] != 0 && (info = Unk09974c_Unk_099c60(p->unk_0000[0])) != 0) {
            if (info->lo != info->hi) {
                icons[0] = 1;
            } else {
                icons[0] = 0;
            }
            CampStatus_Unk_0db910(info);
        }
        CampStatus_Unk_0dde3c(work->unk_00c8, 14, 0, icons, 2);
        return;
    }
    CampStatus_Unk_0db824(work);
}

/* For ids 8..10 only: show entry id of group (14, 0) on work->unk_00c8 via CampStatus_Unk_0dde3c. */
void CampStatus_Unk_0dbf24(CampStatusWork *work, u32 id)
{
    u32 ids[1];
    if (id < 8) {
        return;
    }
    if (id > 10) {
        return;
    }
    ids[0] = id;
    CampStatus_Unk_0dde3c(work->unk_00c8, 14, 0, ids, 1);
}

/* Pick the id of the selected list entry for the current screen mode (unk_0000) and show it
 * (group 10) on unk_00c8, or clear unk_00c8 when there is none. */
void CampStatus_Unk_0dbf6c(CampStatusWork *work)
{
    CampStatusSavedRecord rec;
    u32 id;
    CampStatusPlayer *p;
    CampStatusInfo *info;
    u8 mode = work->unk_0000;
    if (mode == 1) {
        p = Unk02e000_Thunk_0202e788();
        if (p->unk_0000[1] != 0 && (info = Unk09974c_Unk_099c60(p->unk_0000[1])) != 0) {
            id = info->unk_0040[work->unk_00f0];
        }
    } else if (mode == 18) {
        info = Unk09974c_Unk_099c60(work->unk_0190);
        if (info != 0 && info->unk_0002 == 4) {
            id = info->unk_0040[work->unk_00f0];
        } else {
            p = Unk02e000_Thunk_0202e788();
            if (p->unk_0000[1] != 0 && (info = Unk09974c_Unk_099c60(p->unk_0000[1])) != 0) {
                id = info->unk_0040[work->unk_00f0];
            }
        }
    } else if (mode == 2 || mode == 11 || mode == 15 || mode == 21) {
        id = work->unk_00cc->unk_0028[work->unk_00f0];
    } else if (mode == 10) {
        if (work->unk_00f0 >= 4) {
            id = 0;
        } else {
            id = work->unk_00d2[work->unk_00f0];
        }
    } else if (work->unk_00ec != 0) {
        if (work->unk_00e8 != 0) {
            id = work->unk_00cc->unk_0028[work->unk_00f0];
        } else {
            id = work->unk_00cc->unk_0028[work->unk_00f1];
        }
    } else if (mode == 20) {
        id = 0;
        if (work->unk_00da != 0 && Unk02e000_SetRecord(work->unk_00da, &rec) != 0) {
            if (work->unk_025c != 0) {
                id = func_020a1428(work->unk_00da)->unk_002e[work->unk_00f0];
            } else {
                id = rec.unk_0010[work->unk_00f0];
            }
        }
    } else if (mode == 3) {
        id = work->unk_00dc[work->unk_00f0];
    }
    if (id != 0) {
        func_0204faf0(10, id);
        CampStatus_Unk_0dde3c(work->unk_00c8, 10, 1, &id, 1);
        return;
    }
    Unk0ddeb0_Unk_0ddf0c(work->unk_00c8);
}

/* Show icon 43 on unk_00bc, the player's text (+0x48) on unk_00c0, and the 0-terminated id
 * list (up to 3) of the player's second record on unk_00c4. */
void CampStatus_Unk_0dc184(CampStatusWork *work)
{
    CampStatusPlayer *p = Unk02e000_Thunk_0202e788();
    u32 ids[3];
    CampStatusInfo *info;
    u32 i;
    ids[0] = 43;
    CampStatus_Unk_0dde3c(work->unk_00bc, 18, 0, ids, 1);
    func_02061f10(work->unk_00c0, -1, 0, 0, p->unk_0048);
    if (p->unk_0000[1] == 0) {
        return;
    }
    info = Unk09974c_Unk_099c60(p->unk_0000[1]);
    if (info == 0) {
        return;
    }
    for (i = 0; i < 3; i++) {
        if (info->unk_0040[i] == 0) {
            break;
        }
        ids[i] = info->unk_0040[i];
    }
    CampStatus_Unk_0dde3c(work->unk_00c4, 10, 0, ids, i);
}

/* Show the unit's entries: the byte at +2 of its func_020a1428 entry on unk_00bc, its id on
 * unk_00c0, and its 0-terminated id list (up to 6) on unk_00c4. */
void CampStatus_Unk_0dc240(CampStatusWork *work)
{
    u32 ids[6];
    u32 i;
    ids[0] = func_020a1428(work->unk_00cc->unk_0036)->unk_02;
    CampStatus_Unk_0dde3c(work->unk_00bc, 18, 0, ids, 1);
    ids[0] = work->unk_00cc->unk_0036;
    CampStatus_Unk_0dde3c(work->unk_00c0, 18, 1, ids, 1);
    for (i = 0; i < 6; i++) {
        if (work->unk_00cc->unk_0028[i] == 0) {
            break;
        }
        ids[i] = work->unk_00cc->unk_0028[i];
    }
    CampStatus_Unk_0dde3c(work->unk_00c4, 10, 0, ids, i);
}

/* Like CampStatus_Unk_0dc240 for record unk_00da: its entry byte on unk_00bc, the id on unk_00c0, and
 * the id list func_020a18c8 writes to unk_00dc (up to 6) on unk_00c4. */
void CampStatus_Unk_0dc2ec(CampStatusWork *work)
{
    u32 ids[6];
    u32 i;
    ids[0] = func_020a1428(work->unk_00da)->unk_02;
    CampStatus_Unk_0dde3c(work->unk_00bc, 18, 0, ids, 1);
    ids[0] = work->unk_00da;
    CampStatus_Unk_0dde3c(work->unk_00c0, 18, 1, ids, 1);
    func_02008644(0, work->unk_00dc, 12);
    if (func_020a18c8(work->unk_00da, work->unk_00dc, 6) == 0) {
        return;
    }
    for (i = 0; i < 6; i++) {
        if (work->unk_00dc[i] == 0) {
            break;
        }
        ids[i] = work->unk_00dc[i];
    }
    CampStatus_Unk_0dde3c(work->unk_00c4, 10, 0, ids, i);
}

/* Like CampStatus_Unk_0dc2ec, but needs the saved record for unk_00da; the id list comes from the
 * entry (+0x2e) when unk_025c is set, else from the saved record (+0x10). */
void CampStatus_Unk_0dc3b8(CampStatusWork *work)
{
    CampStatusSavedRecord rec;
    u32 ids[6];
    CampStatusEntry *e = func_020a1428(work->unk_00da);
    u32 i;
    if (Unk02e000_SetRecord(work->unk_00da, &rec) == 0) {
        return;
    }
    ids[0] = e->unk_02;
    CampStatus_Unk_0dde3c(work->unk_00bc, 18, 0, ids, 1);
    ids[0] = work->unk_00da;
    CampStatus_Unk_0dde3c(work->unk_00c0, 18, 1, ids, 1);
    if (work->unk_025c != 0) {
        for (i = 0; i < 6; i++) {
            if (e->unk_002e[i] == 0) {
                break;
            }
            ids[i] = e->unk_002e[i];
        }
    } else {
        for (i = 0; i < 6; i++) {
            if (rec.unk_0010[i] == 0) {
                break;
            }
            ids[i] = rec.unk_0010[i];
        }
    }
    CampStatus_Unk_0dde3c(work->unk_00c4, 10, 0, ids, i);
}

/* On unk_00c4: entry 201 of group (12, 0), then each non-zero record id (up to 3) of
 * func_020a1740(unk_00da) from group (6, 0). */
void CampStatus_Unk_0dc4a8(CampStatusWork *work)
{
    u32 tabA = func_020445f4(6, 0);
    u32 tabB = func_020445f4(12, 0);
    CampStatusRecordSet *rs = func_020a1740(work->unk_00da);
    u32 last;
    u32 i;
    func_02063920();
    last = func_02063a30(func_0204fed8(tabB, 201));
    if (rs != 0) {
        for (i = 0; i < 3; i++) {
            if (rs->rec[i].id != 0) {
                last = func_02063a30(func_0204fed8(tabA, rs->rec[i].id));
            }
        }
    }
    func_02061f10(work->unk_00c4, -1, 0, 0, last);
}

/* When unk_01a0 is set: show the selected record id (group 7) on unk_00c8 if the record exists
 * and Unk02e000_GetRecordUnk1e(unk_00da) is at least 100, else clear it via Unk0ddeb0_Unk_0ddf0c. */
void CampStatus_Unk_0dc540(CampStatusWork *work)
{
    CampStatusRecordSet *rs;
    u32 ids[1];
    if (work->unk_01a0 == 0) {
        return;
    }
    rs = func_020a1740(work->unk_00da);
    if (rs != 0 && rs->rec[work->unk_00f0].id != 0 && Unk02e000_GetRecordUnk1e(work->unk_00da) >= 100) {
        ids[0] = rs->rec[work->unk_00f0].id;
        CampStatus_Unk_0dde3c(work->unk_00c8, 7, 0, ids, 1);
        return;
    }
    Unk0ddeb0_Unk_0ddf0c(work->unk_00c8);
}

/* out = a - b field by field, each clamped at 0. */
void CampStatus_Unk_0dc5dc(const CampStatusStats *a, const CampStatusStats *b, CampStatusStats *out)
{
    out->unk_00 = a->unk_00 - b->unk_00;
    if (out->unk_00 < 0) {
        out->unk_00 = 0;
    }
    out->unk_02 = a->unk_02 - b->unk_02;
    if (out->unk_02 < 0) {
        out->unk_02 = 0;
    }
    out->unk_04 = a->unk_04 - b->unk_04;
    if (out->unk_04 < 0) {
        out->unk_04 = 0;
    }
    out->unk_08 = a->unk_08 - b->unk_08;
    if (out->unk_08 < 0) {
        out->unk_08 = 0;
    }
    out->unk_05 = a->unk_05 - b->unk_05;
    if (out->unk_05 < 0) {
        out->unk_05 = 0;
    }
    out->unk_06 = a->unk_06 - b->unk_06;
    if (out->unk_06 < 0) {
        out->unk_06 = 0;
    }
    out->unk_07 = a->unk_07 - b->unk_07;
    if (out->unk_07 < 0) {
        out->unk_07 = 0;
    }
}

/* Build object [2] and both bust-ups (resource, animation, descriptor, texture, object) in the
 * shared work; objects use mode 0 when unk_018c is set, else 1. With unk_00f4 set, object [2]
 * starts on sequence 2. */
void CampStatus_Unk_0dc6c0(void)
{
    CampStatusDesc desc0;
    CampStatusDesc desc1;
    u32 mode = 1;
    if (data_02176be4->unk_018c != 0) {
        mode = 0;
    }
    data_02176be4->unk_0024[2] = Unk065e88_Call_02065fc0(data_02176be4->unk_0018, data_02176be4->unk_0020, mode, 0);
    if (data_02176be4->unk_00f4 != 0) {
        func_0205c408(data_02176be4->unk_0024[2]->link, 2);
        func_0205c6e0(data_02176be4->unk_0024[2]->link);
        data_02176be4->unk_0024[2]->unk_0030 = 6;
        data_02176be4->unk_0024[2]->unk_0024 = 10;
    }
    data_02176be4->unk_0084[0].res = func_0205dcd4(data_02150854, 0);
    data_02176be4->unk_0084[0].anim = func_0205c2c4(data_0215086c);
    desc0 = data_0213c590;
    data_02176be4->unk_0084[0].unk_08 = func_0205ba28(&desc0, data_02150884, 0x144c);
    func_0205de30(data_02176be4->unk_0084[0].res, 0, data_02176be4->unk_0084[0].unk_08);
    data_02176be4->unk_0084[0].unk_14 = CampStatus_Unk_0db338(&data_02176be4->unk_0084[0], 0);
    data_02176be4->unk_0084[0].obj = Unk065e88_Call_02065fc0(data_02176be4->unk_0084[0].res, data_02176be4->unk_0084[0].anim, mode, 0);
    data_02176be4->unk_0084[0].unk_14 = 0;
    data_02176be4->unk_0084[1].res = func_0205dcd4(data_02150894, 0);
    data_02176be4->unk_0084[1].anim = func_0205c2c4(data_021508ac);
    desc1 = data_0213c5a0;
    data_02176be4->unk_0084[1].unk_08 = func_0205ba28(&desc1, data_021508c4, 0x1458);
    func_0205de30(data_02176be4->unk_0084[1].res, 1, data_02176be4->unk_0084[1].unk_08);
    data_02176be4->unk_0084[1].unk_14 = CampStatus_Unk_0db394(&data_02176be4->unk_0084[1], 0);
    data_02176be4->unk_0084[1].obj = Unk065e88_Call_02065fc0(data_02176be4->unk_0084[1].res, data_02176be4->unk_0084[1].anim, mode, 0);
    data_02176be4->unk_0084[1].unk_14 = 0;
}

/* Release the shared work's resources (two sets of three handles plus three tasks) and clear
 * each field. */
void CampStatus_Unk_0dc908(void)
{
    func_0205bb68();
    func_02053000(data_02176be4->unk_0084[1].tex);
    data_02176be4->unk_0084[1].tex = 0;
    if (data_02176be4->unk_0084[1].res != 0) {
        func_0205ddb4(data_02176be4->unk_0084[1].res);
        data_02176be4->unk_0084[1].res = 0;
    }
    if (data_02176be4->unk_0084[1].anim != 0) {
        func_0205c368(data_02176be4->unk_0084[1].anim);
        data_02176be4->unk_0084[1].anim = 0;
    }
    func_02061424(data_02176be4->unk_0084[1].obj);
    data_02176be4->unk_0084[1].obj = 0;
    func_0205bb68();
    func_02053000(data_02176be4->unk_0084[0].tex);
    data_02176be4->unk_0084[0].tex = 0;
    if (data_02176be4->unk_0084[0].res != 0) {
        func_0205ddb4(data_02176be4->unk_0084[0].res);
        data_02176be4->unk_0084[0].res = 0;
    }
    if (data_02176be4->unk_0084[0].anim != 0) {
        func_0205c368(data_02176be4->unk_0084[0].anim);
        data_02176be4->unk_0084[0].anim = 0;
    }
    func_02061424(data_02176be4->unk_0084[0].obj);
    data_02176be4->unk_0084[0].obj = 0;
    func_02061424(data_02176be4->unk_0024[2]);
    data_02176be4->unk_0024[2] = 0;
}

/* Reset the flag at +0xf4 and the ten s16 values at +0xfc..+0x10e to their start values. */
void CampStatus_Unk_0dca50(CampStatusWork *work)
{
    work->unk_00f4 = 0;
    work->unk_00fc[0] = -12;
    work->unk_00fc[1] = -160;
    work->unk_00fc[2] = -224;
    work->unk_00fc[3] = -288;
    work->unk_00fc[4] = -352;
    work->unk_00fc[5] = -416;
    work->unk_00fc[6] = -480;
    work->unk_00fc[7] = 80;
    work->unk_00fc[8] = 60;
    work->unk_00fc[9] = 0;
}

void CampStatus_Unk_0dcaac(void)
{
    data_02176be4->unk_00f4 = 0;
    data_02176be4->unk_00fc[9] = -80;
}

/* Store on at +0x268, then switch the unk_0078 object on (flag 0x3a set + func_0205cac0, only
 * if not already set) or off (func_0205c6f8 + flag cleared). */
void CampStatus_Unk_0dcad4(s32 on)
{
    CampStatusObj *obj;
    data_02176be4->unk_0268 = on;
    obj = data_02176be4->unk_0024[21];
    if (on != 0) {
        if (obj->flag_3a != 0) {
            return;
        }
        Unk065e88_SetFlag3a(obj, 1);
        func_0205cac0(data_02176be4->unk_0024[21]->link);
        return;
    }
    func_0205c6f8(obj->link);
    Unk065e88_SetFlag3a(data_02176be4->unk_0024[21], 0);
}

/* Rounded Q12 multiplication preserves the provider's fixed-point units. */
static inline s32 CampStatus_MulQ12(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}
/* Angles wrap in a signed full-turn domain before indexing the Q12 table. */
static inline u16 CampStatus_WrapAngle(s32 angle)
{
    angle %= 0x10000;
    if (angle < 0) {
        angle += 0x10000;
    }
    return (u16)angle;
}

/* Table entries alternate sine and cosine samples at sixteen angle-unit intervals. */
static inline s32 CampStatus_Cos(s32 angle)
{
    return data_0212629c[2 * (CampStatus_WrapAngle(angle) >> 4) + 1];
}
/* Use the paired sine sample for the other horizontal coordinate. */
static inline s32 CampStatus_Sin(s32 angle)
{
    return data_0212629c[2 * (CampStatus_WrapAngle(angle) >> 4)];
}

/* Handler 4 of table 0x0213c1d8: in states 3 and 4, construct a rotated
 * position from the object's Q12 radius and angle, apply the movement direction,
 * and submit the map-selected 92-byte record. Storage remains provider-owned. */
void func_020dd0a4(CampStatusTableWork *work)
{
    s32 position[3];
    CampStatusTransform *obj;
    u8 index;
    s32 x, z;
    s32 offset, radius, sample, base;
    if (work->unk_7481 < 3) return;
    if (work->unk_7481 > 4) return;
    obj = (CampStatusTransform *)work->unk_0000;
    index = work->unk_03e4->unk_0007 + 7;
    radius = obj->radius;
    sample = CampStatus_Cos(obj->angle);
    base = obj->position[0];
    offset = CampStatus_MulQ12(radius, sample);
    position[0] = base + offset;
    position[1] = obj->position[1];
    radius = obj->radius;
    sample = CampStatus_Sin(obj->angle);
    base = obj->position[2];
    offset = CampStatus_MulQ12(radius, sample);
    position[2] = base + offset;
    func_02058724(position, obj->unk_88);
    func_020586d0(0x579, 0xf09, 0x1555, 0x1000, 0x190000);
    func_02057494(position, obj->unk_88);
    s32 translation[3] = {0};
    translation[0] = FIELD(s32, (void *)work->unk_0000, 0x70);
    translation[2] = FIELD(s32, (void *)work->unk_0000, 0x78);
    func_02022468(translation);
    x = 0;
    z = 0x1000;
    switch (Unk02e000_GetWorkArea()->unk_0358) {
    case 0: z = 0x1000; break;
    case 3: x = z; z = 0; break;
    case 2: x = 0; z = -0x1000; break;
    case 1: x = z; x = -x; z = 0; break;
    }
    {
        s32 zero[9] = {0};
        *(volatile u32 *)0x04000444 = 0;
        func_02000edc(zero, x, z);
        func_020087dc(zero, data_02156de4);
    }
    data_02156d28[0x3f] &= ~0xa4;
    func_0202242c();
    func_02022d40((u8 *)work + 0x41c + index * 92);
    *(volatile u32 *)0x04000448 = 1;
    func_020572d8();
    func_02057df8();
    func_020222d8();
    func_020251c8();
    {
        s32 matrix4[16];
        func_02001784(matrix4);
        func_02004600(matrix4);
    }
}

void CampStatus_Unk_0dd308(s32 *v, s32 add, int n, s32 *cnt, float *out)
{
    int i;
    for (i = 0; i < n; i++) {
        if (v[i] > 0) {
            v[i] += add;
        }
    }
    if (*cnt >= 10) {
        return;
    }
    (*cnt)++;
    *out = *cnt / 10.0f;
}

/* Set the unidentified flag at +0x250; neutral name kept from symbols.txt. */
void func_020dcb44(void)
{
    data_02176be4->unk_0250 = 1;
}

/* Handler 2 of the table at 0x0213c1d8: look up the cell at (unk_7482, unk_7483); if its 4-bit
 * flag number n is non-zero and work-area flag n + 55 is not set yet, set it, call
 * ScanVisor_Unk_0a2ab0 and start the 60-tick unk_7484 timer. Always ends with
 * ScanVisor_Unk_0a2ae8(3, 2) and returns 1. */
int CampStatus_Unk_0dcb68(CampStatusTableWork *work)
{
    CampStatusCell *c = Unk038fbc_Unk_039160(&work->unk_0240, work->unk_7482, work->unk_7483);
    u32 n;
    work->unk_7484 = 0;
    if (c != 0 && (n = c->flag) != 0) {
        if (Unk0e651c_TestFlag(Unk02e000_GetWorkArea()->unk_035c, n + 55) == 0) {
            Unk0e651c_SetFlag(Unk02e000_GetWorkArea()->unk_035c, n + 55, 1);
            ScanVisor_Unk_0a2ab0();
            work->unk_7484 = 60;
        }
    }
    ScanVisor_Unk_0a2ae8(3, 2);
    return 1;
}

/* Handler 3 of the table at 0x0213c1d8: step the event state machine in unk_7481 (0-8, and 100
 * for the cancel path) once per call; returns 1 when it has finished. */
int CampStatus_Unk_0dcc00(CampStatusTableWork *work)
{
    int done = 0;
    switch (work->unk_7481) {
    case 0:
        if (Unk0a23f4_Unk_0a246c() == 1) {
            work->unk_7481++;
        }
        break;
    case 1:
        if (--work->unk_7484 <= 0) {
            func_02034dd0();
            work->unk_7484 = 0;
            work->unk_7481++;
        }
        break;
    case 2:
        work->unk_7484++;
        if (ScanVisor_GetConst20() < work->unk_7484 && func_020a03cc() == 1) {
            work->unk_7484 = 0;
            work->unk_7481 = 100;
            break;
        }
        if (Unk0a23f4_Unk_0a2490() == 1) {
            u8 id = work->unk_03e4->unk_0007 + 7;
            s32 e0 = Unk09a268_FindEntry(work->unk_0004, id, 0);
            s32 e1 = Unk09a268_FindEntry(work->unk_0004, id, 1);
            s32 e2 = Unk09a268_FindEntry(work->unk_0004, id, 2);
            if (e0 > -1) {
                func_02058b14(work->unk_24a8, e0, 0);
            }
            if (e1 > -1) {
                func_02058b14(work->unk_24a8, e1, 0);
            }
            if (e2 > -1) {
                func_02058b14(work->unk_24a8, e2, 0);
            }
            work->unk_7484 = 0;
            work->unk_7481++;
        }
        break;
    case 3:
        if (func_020a03cc() == 1) {
            work->unk_7481 = 100;
            break;
        }
        if (Unk0a23f4_Unk_0a2448() == 0) {
            work->unk_7484 = 0;
            work->unk_7481++;
        }
        break;
    case 4:
        if (func_02052728() == 0 && ++work->unk_7484 > 5) {
            CampStatusWorkArea *area;
            work->unk_7494 = 1;
            area = Unk02e000_GetWorkArea();
            func_02034b7c(area->unk_035c, area->unk_0364, area->unk_0365, area->unk_0358, 4, 1, 0, 0);
            work->unk_7484 = 0;
            work->unk_7481++;
        }
        break;
    case 5:
        if (work->unk_7440 != 0) {
            func_02065bc0();
            work->unk_7484 = 0;
            work->unk_7481++;
        }
        break;
    case 6:
        if (func_020654cc() == 1) {
            u8 v = 0;
            CampStatusWorkArea *a = Unk02e000_GetWorkArea();
            CampStatusWorkArea *b = Unk02e000_GetWorkArea();
            CampStatusCell *c = Unk038fbc_Unk_039160(&work->unk_0240, a->unk_0364, b->unk_0365);
            u32 n;
            if (c != 0 && (n = c->flag) != 0) {
                v = work->unk_0240.info->unk_0010[n - 1];
            }
            func_0204faf0(1, v);
            func_0206597c(6);
            work->unk_7484 = 0;
            work->unk_7481++;
        }
        break;
    case 7:
        if (func_02065cd0() == 1) {
            func_02065c58();
            work->unk_7484 = 0;
            work->unk_7481++;
        }
        break;
    case 8:
        if (func_020654cc() == 1) {
            done = 1;
        }
        break;
    case 100: {
        u8 id;
        s32 e0;
        s32 e1;
        s32 e2;
        func_0205264c(2, 4, 31, 1, 2);
        ScanVisor_Unk_0a2b7c();
        ScanVisor_Unk_0a2920(1);
        GameState_ClearRootUnk60();
        id = work->unk_03e4->unk_0007 + 7;
        e0 = Unk09a268_FindEntry(work->unk_0004, id, 0);
        e1 = Unk09a268_FindEntry(work->unk_0004, id, 1);
        e2 = Unk09a268_FindEntry(work->unk_0004, id, 2);
        if (e0 > -1) {
            func_02058b14(work->unk_24a8, e0, 80);
        }
        if (e1 > -1) {
            func_02058b14(work->unk_24a8, e1, 80);
        }
        if (e2 > -1) {
            func_02058b14(work->unk_24a8, e2, 80);
        }
        work->unk_7481 = 4;
        break;
    }
    default:
        done = 1;
        break;
    }
    return done;
}

/* Start with the packed state and apply the six supplied IDs in order. The ID
 * comparisons in the original establish the overrides; their gameplay names
 * remain unknown. A null ID list preserves the caller's packed state. */
s32 func_020dd364(CampStatusStateWord w, const u16 *ids, s32 kind)
{
    s32 state = w.state;
    if (ids == 0) {
        return state;
    }

    if (kind == 6) {
        s32 i;
        for (i = 0; i < 6; i++) {
            if (ids[i] == 377) {
                if (state == 0 || state == 2) {
                    state = 5;
                }
            }
            if (ids[i] == 378) {
                if (state == 0 || state == 2 || state == 5) {
                    state = 1;
                }
            }
        }
        return state;
    }
    if (kind == 7) {
        s32 i;
        for (i = 0; i < 6; i++) {
            if (ids[i] == 375) {
                if (state == 0 || state == 2) {
                    state = 5;
                }
            }
            if (ids[i] == 376) {
                if (state == 0 || state == 2 || state == 5) {
                    state = 1;
                }
            }
        }
        return state;
    }
    s32 i;
    for (i = 0; i < 6; i++) {
        if (ids[i] == kind * 4 + 351) {
            if (state == 0 || state == 2) {
                state = 5;
            }
        }
        if (ids[i] == kind * 4 + 352) {
            if (state == 0 || state == 2 || state == 5) {
                state = 1;
            }
        }
        if (ids[i] == kind * 4 + 353) {
            if (state == 0 || state == 2 || state == 5 || state == 1) {
                state = 3;
            }
        }
        if (ids[i] == kind * 4 + 354) {
            if (state != 4) {
                state = 4;
            }
        }
    }
    return state;
}

/* Sum slot i of up to five records: the four ids[0..3] (each skipped when extra falls in that
 * id's 50-wide block starting at 211, 261, 311, 361) and extra itself. The total starts at 100;
 * the state codes merge through CampStatus_Unk_0dd88c, and slot 6 turns state 0/5 into 1. */
CampStatusStateWord CampStatus_Unk_0dd500(const u16 *ids, s32 i, s32 extra)
{
    CampStatusStateWord w;
    CampStatusInfo *info;
    w.value = 100;
    w.state = 0;
    info = Unk09974c_Unk_099c60(ids[0]);
    if (info != 0 && (extra < 211 || extra > 260)) {
        w.value += info->unk_0018[i].value;
        w.state = (u16)CampStatus_Unk_0dd88c(w.state, info->unk_0018[i].state);
    }
    info = Unk09974c_Unk_099c60(ids[1]);
    if (info != 0 && (extra < 261 || extra > 310)) {
        w.value += info->unk_0018[i].value;
        w.state = (u16)CampStatus_Unk_0dd88c(w.state, info->unk_0018[i].state);
    }
    info = Unk09974c_Unk_099c60(ids[2]);
    if (info != 0 && (extra < 311 || extra > 360)) {
        w.value += info->unk_0018[i].value;
        w.state = (u16)CampStatus_Unk_0dd88c(w.state, info->unk_0018[i].state);
    }
    info = Unk09974c_Unk_099c60(ids[3]);
    if (info != 0 && (extra < 361 || extra > 410)) {
        w.value += info->unk_0018[i].value;
        w.state = (u16)CampStatus_Unk_0dd88c(w.state, info->unk_0018[i].state);
    }
    if (extra != 0 && (info = Unk09974c_Unk_099c60(extra)) != 0) {
        w.value += info->unk_0018[i].value;
        w.state = (u16)CampStatus_Unk_0dd88c(w.state, info->unk_0018[i].state);
    }
    if (i == 6 && (w.state == 0 || w.state == 5)) {
        w.state = 1;
    }
    return w;
}

/* Colour for the player's line by tier (4, 5, other): the first colour when status +0x6c is
 * 1 or 7 or +0x1c is not positive, the second otherwise (default colour for other tiers). */
void CampStatus_Unk_0dd910(void)
{
    s32 tier = Unk02ee5c_GetTierFromField70();
    CampStatusPlayer *p = Unk02e000_Thunk_0202e788();
    if (tier == 4) {
        if (p->unk_006c == 1 || p->unk_006c == 7 || p->unk_001c <= 0) {
            func_02057ddc(0x18525aff);
        } else {
            func_02057ddc(0x39dccbff);
        }
        return;
    }
    if (tier == 5) {
        if (p->unk_006c == 1 || p->unk_006c == 7 || p->unk_001c <= 0) {
            func_02057ddc(0x5a3129ff);
        } else {
            func_02057ddc(0xff7b63ff);
        }
        return;
    }
    if (p->unk_006c == 1 || p->unk_006c == 7 || p->unk_001c <= 0) {
        func_02057ddc(0x7b7b7bff);
    } else {
        func_02057df8();
    }
}

/* Colour for a unit's line: grey for an empty entry; for kinds 4 and 5 the first colour when
 * status +0x34 is 1 or 7 or +0x1e is not positive, the second otherwise; other kinds grey or
 * the default colour. */
void CampStatus_Unk_0dd9d8(CampStatusUnit *unit)
{
    CampStatusEntry *e = func_020a1428(unit->unk_0036);
    if (e->unk_00 == 0) {
        func_02057dcc(0x7b7b7bff, 0x7b7b7bff, 0x7b7b7bff, 0x7b7b7bff);
        return;
    }
    if (e->kind == 4) {
        if (unit->unk_0034 == 1 || unit->unk_0034 == 7 || unit->unk_001e <= 0) {
            func_02057dcc(0x18525aff, 0x18525aff, 0x18525aff, 0x18525aff);
        } else {
            func_02057dcc(0x39dccbff, 0x39dccbff, 0x39dccbff, 0x39dccbff);
        }
        return;
    }
    if (e->kind == 5) {
        if (unit->unk_0034 == 1 || unit->unk_0034 == 7 || unit->unk_001e <= 0) {
            func_02057dcc(0x5a3129ff, 0x5a3129ff, 0x5a3129ff, 0x5a3129ff);
        } else {
            func_02057dcc(0xff7b63ff, 0xff7b63ff, 0xff7b63ff, 0xff7b63ff);
        }
        return;
    }
    if (unit->unk_0034 == 1 || unit->unk_0034 == 7 || unit->unk_001e <= 0) {
        func_02057dcc(0x7b7b7bff, 0x7b7b7bff, 0x7b7b7bff, 0x7b7b7bff);
    } else {
        func_02057df8();
    }
}

/* Like CampStatus_Unk_0ddb9c with the unit's id: grey for an empty entry, own colours for
 * kinds 4 and 5, grey otherwise. */
void CampStatus_Unk_0ddb04(CampStatusUnit *unit)
{
    CampStatusEntry *e = func_020a1428(unit->unk_0036);
    if (e->unk_00 == 0) {
        func_02057dcc(0x7b7b7bff, 0x7b7b7bff, 0x7b7b7bff, 0x7b7b7bff);
        return;
    }
    if (e->kind == 4) {
        func_02057dcc(0x18525aff, 0x18525aff, 0x18525aff, 0x18525aff);
        return;
    }
    if (e->kind == 5) {
        func_02057dcc(0x5a3129ff, 0x5a3129ff, 0x5a3129ff, 0x5a3129ff);
        return;
    }
    func_02057dcc(0x7b7b7bff, 0x7b7b7bff, 0x7b7b7bff, 0x7b7b7bff);
}

/* Pick the four-corner colour for entry id: grey when its first u16 is 0, otherwise by the
 * kind byte at +5 (4 and 5 get their own colours, anything else the default via func_02057df8). */
void CampStatus_Unk_0ddb9c(int id)
{
    CampStatusEntry *e = func_020a1428(id);
    if (e->unk_00 == 0) {
        func_02057dcc(0x7b7b7bff, 0x7b7b7bff, 0x7b7b7bff, 0x7b7b7bff);
        return;
    }
    if (e->kind == 4) {
        func_02057dcc(0x39dccbff, 0x39dccbff, 0x39dccbff, 0x39dccbff);
        return;
    }
    if (e->kind == 5) {
        func_02057dcc(0xff7b63ff, 0xff7b63ff, 0xff7b63ff, 0xff7b63ff);
        return;
    }
    func_02057df8();
}

/* Draw a frame of height *rows * 13 at x: top piece (frame 5), two strips (resources 0x1d01
 * and 0x1d00), bottom piece (frame 6) at the last row. */
void CampStatus_Unk_0ddc20(u32 obj, const s32 *rows, u32 unused, int x, float alpha)
{
    func_02057fd8();
    func_0205dee8(2, obj, 5, x, 0, 1.0f, 1.0f, 0, alpha, 2);
    func_02058f10(2, 0x1d01, x, 0, 99, *rows * 13 - 1, 2);
    func_02058f10(2, 0x1d00, x, 0, 8, *rows * 13 - 1, 2);
    func_0205dee8(2, obj, 6, x, (*rows - 1) * 13, 1.0f, 1.0f, 0, alpha, 2);
}

/* Draw frame 26 of obj at (x, 0) with the given alpha, prio 2 (func_0205dee8). */
void CampStatus_Unk_0dddf4(u32 obj, int x, float alpha)
{
    func_0205dee8(2, obj, 0x1a, x, 0, 1.0f, 1.0f, 0, alpha, 2);
}

/* Look up group (a, b) and, after func_02063920, run each of the n ids through func_0204fed8 and
 * func_02063a30; the last result goes to func_02061f10 for obj. Does nothing when n is 0. */
void CampStatus_Unk_0dde3c(void *obj, u32 a, u32 b, const u32 *ids, u32 n)
{
    u32 last;
    u32 tab;
    u32 i;
    if (n == 0) {
        return;
    }
    tab = func_020445f4(a, b);
    func_02063920();
    for (i = 0; i < n; i++) {
        last = func_02063a30(func_0204fed8(tab, ids[i]));
    }
    func_02061f10(obj, -1, 0, 0, last);
}

/* Draw HP/MP current and maximum values and their 52-pixel gauges. Evidence:
 * callers pass the first two signed stat halfwords; mode 4 uses alternate text.
 * All three stat pairs are borrowed; prev may be null, ref and max must exist. */
void func_020da2cc(s32 hp, s32 mp, const s16 *ref, const s16 *max, const s16 *prev, s32 mode)
{
    char *width = func_020a9e14(1, data_021507a8);
    s16 prevHp; /* See DEC-538 for the asymmetric previous-value locals. */
    s32 prevMp;
    u8 bar;
    u32 icon;
    if (prev == 0) {
        prevHp = -1;
        prevMp = -1;
    } else {
        prevHp = prev[0];
        prevMp = prev[1];
    }
    func_02057df8();
    if (mode == 2 || mode == 3) {
        CampStatus_Unk_0db3e0(ref[0], max[0], prevHp, mode);
    }
    if (hp < max[0] / 5) {
        func_02057dcc(0xef182100, 0xef182100, 0xef182100, 0xef182100);
    }
    if (mode == 4) {
        func_020a9fd8(1, 19, 37, 0, 0, 10, data_021507ac);
    } else {
        func_020a9fd8(1, 19, 37, 2, width, 10, data_021507b0, hp);
    }
    func_02057df8();
    if (mode == 2 || mode == 3) {
        CampStatus_Unk_0db3e0(ref[1], max[1], prevMp, mode);
    }
    if (mode == 4) {
        func_020a9fd8(1, 83, 37, 0, 0, 10, data_021507b4);
    } else {
        func_020a9fd8(1, 83, 37, 2, width, 10, data_021507b8, mp);
    }
    if (mode == 4) {
        func_02057df8();
        func_020a9fd8(1, 42, 37, 0, 0, 10, data_021507bc);
        func_020a9fd8(1, 106, 37, 0, 0, 10, data_021507c0);
    } else {
        CampStatus_Unk_0db3e0(ref[0], max[0], prevHp, mode);
        func_020a9fd8(1, 42, 37, 2, width, 10, data_021507c4, max[0]);
        CampStatus_Unk_0db3e0(ref[1], max[1], prevMp, mode);
        func_020a9fd8(1, 106, 37, 2, width, 10, data_021507c8, max[1]);
    }
    func_02057df8();
    if (hp > 0) {
        s32 maximum = max[0];
        bar = (0x34000 / ((maximum << 12) / hp)) % 53;
        if (hp < maximum / 5) {
            icon = 0x1d92;
        } else {
            icon = 0x1d90;
        }
        if (bar == 0) {
            bar = 1;
        }
        func_02058f10(2, icon, 0, 0, bar, 3, 4);
    }
    if (mp > 0) {
        bar = (0x34000 / ((max[1] << 12) / mp)) % 53;
        if (bar == 0) {
            bar = 1;
        }
        func_02058f10(2, 0x1d91, 0, 0, bar, 3, 4);
    }
}
