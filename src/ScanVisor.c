/*
 * ScanVisor.c (file name from an assert string in this TU); presumably the
 * in-dungeon scan visor UI.
 * Small getters/setters and constant queries.
 */
typedef signed int s32;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long long u64;
typedef signed long long s64;
#define FIELD(T, p, off) (*(T *)((u8 *)(p) + (off)))
typedef unsigned int u32;


/* Scan visor UI object (name from assert). Named fields from matched accessors. */
typedef struct ScanVisor {
    u32 mode;                   /* +0x00: 0..3, selects the draw path */
    s32 unk_0004;               /* +0x04: percentage fed to the angle maths */
    u32 unk_0008;               /* +0x08 */
    u32 unk_000c;               /* +0x0c */
    u32 unk_0010;               /* +0x10 */
    u32 field14;                /* +0x14 */
    u8  pad_0018[0x4];
    u32 rangeA;                 /* +0x1C */
    u32 rangeB;                 /* +0x20 */
    u32 unk_0024;               /* +0x24 */
    u32 unk_0028;               /* +0x28 */
    u32 unk_002c;               /* +0x2c */
    u32 unk_0030;               /* +0x30 */
    u8  pad_0034[0x0c];
    u32 unk_0040;               /* +0x40 */
    u8  pad_0044[0x18];
    u32 unk_005c;               /* +0x5C */
    u8  pad_0060[0x138];
    u32 unk_0198;               /* +0x198 */
    u8  pad_019c[0x20];
    u32 unk_01bc;               /* +0x1BC */
    u32 slots[16];              /* +0x1C0 */
    u8  pad_0200[0x4c];
    u32 unk_024c;               /* +0x24C */
} ScanVisor;

/* One 52-byte entry of the seven-entry scan list starting at +0x20. The
 * leading word marks occupancy; other users of this layout are FindSlotByKey,
 * AnySlotField14 and AllSlotsF28Is80. */
typedef struct ScanVisorSlot {
    u32 active;                 /* +0x00: nonzero while the entry is occupied */
    u32 key;                    /* +0x04: record id from data_0214ce2c */
    u32 field08;                /* +0x08: first column draw id */
    u32 field0c;                /* +0x0c: second column draw id */
    s32 unk_0010;               /* +0x10: selects one of two draw colours */
    u32 field14;                /* +0x14: nonzero while the record is shown */
    u8  field18;                /* +0x18: vertical row index */
    u8  pad_19[3];
    s32 f28;                    /* +0x1c: range value compared against 80 */
    u32 field20;                /* +0x20: draw base coordinate */
    s32 unk_0024;               /* +0x24: signed range step */
    u8  pad_28[0x4];
    u32 field2c;                /* +0x2c: first column offset, subtracted */
    u32 field30;                /* +0x30: second column offset, subtracted */
} ScanVisorSlot;

/* The scan-slot list that lives at ScanVisor+0x24c. Declaration order mirrors
 * the observed layout; gaps are opaque. The seven 52-byte records at +0x20 and
 * the per-record handles at +0x1c0 are indexed differently, so keep them as
 * separate members. */
typedef struct ScanVisorList {
    u32 image;
    u8 pad_04[0x18];
    u8  count;                  /* +0x1c: occupied-slot count */
    u8  pad_1d[3];
    ScanVisorSlot slots7[7];    /* +0x20: seven 52-byte slot records */
    u32 unk_018c;               /* +0x18c */
    u32 unk_0190;               /* +0x190 */
    s32 unk_0194;               /* +0x194: state countdown */
    u32 unk_0198;               /* +0x198: state, 0..3 */
    u32 unk_019c[7];            /* +0x19c: per-record flags, indexed by id */
    s32 unk_01b8;               /* +0x1b8: refresh countdown */
    u32 unk_01bc;               /* +0x1bc: nonzero while a range refresh runs */
    u32 handles[16];            /* +0x1c0: per-record slot values */
} ScanVisorList;

void func_0205de40(s32 layer, u32 image, s32 index, s32 x, s32 y, float sx,
                   float sy, int rot, float alpha, int prio);
void func_02057ddc(int a);
void func_02057df8(void);
extern u8 data_0214ce20[];

void Unk0fc584_SetDir(void);

/** No-op draw callback: original 0x020a34a4 is only bx lr; Draw passes sv. */
void ScanVisor_Nop_0a34a4(ScanVisor *sv) { }

/** No-op draw callback: original 0x020a34a8 is only bx lr; Draw passes sv. */
void ScanVisor_Nop_0a34a8(ScanVisor *sv) { }

/** Return the fixed query value; original 0x020a2bb0 moves immediate 20 into r0. */
int ScanVisor_GetConst20(void) { return 20; }

/** Return the fixed query value; original 0x020a4e40 moves immediate 6 into r0. */
int ScanVisor_GetConst6(void) { return 6; }

/** Read word +0x14 from a valid object (ldr at 0x020a45f8); meaning unknown. */
u32 ScanVisor_Unk_0a45f8(ScanVisor *sv) { return sv->field14; }

/** Forward the no-argument call; original 0x020a28e8 branches through the
 * Unk0fc584_SetDir literal relocation, without a local stack frame. */
void ScanVisor_Thunk_020fc6b8(void) { Unk0fc584_SetDir(); }

/** Read the caller-selected word from a valid object, without bounds checks.
 * Original 0x020a42b8 adds index * 4 then loads +0x1c0 (the slot table). */
u32 ScanVisor_GetSlot(ScanVisorList *list, int index) { return list->handles[index]; }

/** Store the caller's pair in a valid record; original 0x020a43dc writes
 * +0x1c then +0x20. Range units and ordering constraints remain unknown. */
void ScanVisor_SetRange(ScanVisor *sv, u32 a, u32 b) {
    sv->rangeA = a;
    sv->rangeB = b;
}



/* Store a caller-supplied value pair in the slot record at +0x24/+0x28.
 * Original 0x020a43e8: str r1,[r0,#36]; str r2,[r0,#40]; bx lr. Callers
 * pass slot records and either (8, 0) or (0, 0); the value units are unknown. */
void ScanVisor_SetUnkFields24_28(ScanVisorSlot *slot, u32 a, u32 b) {
    slot->unk_0024 = a;
    FIELD(u32, slot, 0x28) = b;
}


/* Set the word at +0x1bc to 1. Original 0x020a4904: mov r1,#1;
 * str r1,[r0,#444]; bx lr. Callers pass the list object at base+0x24c. */
void ScanVisor_Unk_0a4904(ScanVisor *sv)
{
  sv->unk_01bc = 1;
}


/* Reset the word at +0x198 to 0. Original 0x020a4988: mov r1,#0;
 * str r1,[r0,#408]; bx lr. Callers pass the list object at base+0x24c. */
void ScanVisor_ClearUnkField198(ScanVisor *sv)
{
  sv->unk_0198 = 0;
}

int ScanVisor_AnySlotField14(u8 *p);
/* Borrow the list pointer and return the callee's 0/1 query result. Original
 * 0x020a49cc tail-branches to 0x020a4600; the caller at 0x020a35bc passes
 * base+0x24c and compares the returned r0 with zero at 0x020a35c4. */
int ScanVisor_Thunk_020a4600(u8 *p) { return ScanVisor_AnySlotField14(p); }

extern u32 data_02176b04[];
/* Return the word at data_02176b04 (bss). Original 0x020a2cfc: ldr r0,
 * literal; ldr r0,[r0]; bx lr. Callers null-check the result before using
 * it as the work-object base. */
u32 ScanVisor_Get_data_02176b04(void)
{
  return *data_02176b04;
}

void ScanVisor_Unk_0a4a44(ScanVisor *list);
/* Forward the list at base+0x24c to ScanVisor_Unk_0a4a44. Original
 * 0x020a3620: ldr ip,[pc,#4]; add r0,r0,#588; bx ip. */
void ScanVisor_Unk_0a3620(ScanVisor *sv)
{
  ScanVisor_Unk_0a4a44((ScanVisor *)((u8 *)sv + 0x24c));
}


/* Clear the two words at +0x10 and +0x14. Original 0x020a465c: mov r1,#0;
 * str r1,[r0,#16]; str r1,[r0,#20]; bx lr. ScanVisor_SetById passes the
 * idle slot record returned by ScanVisor_FindSlotByKey. */
void ScanVisor_Unk_0a465c(ScanVisor *sv)
{
  sv->unk_0010 = 0;
  sv->field14 = 0;
}

void ScanVisor_Unk_0a4950(int arg0,u32 arg1,int arg2);
/* Forward the list object at base+0x24c to ScanVisor_Unk_0a4950 with
 * arguments (1, 1). Original 0x020a4a30: ldr ip,[pc,#8]; mov r1,#1;
 * mov r2,r1; bx ip; .word 0x020a4950. The callee owns all stores. */
void ScanVisor_Unk_0a4a30(u32 obj)
{
  ScanVisor_Unk_0a4950(obj,1,1);
}



/* Mark a slot record as active: store 1 at +0x14 unconditionally and, when
 * `on` is non-zero, store 13 at +0x10 first. Original 0x020a4644: cmp r1,#0;
 * movne r1,#13; strne r1,[r0,#16]; mov r1,#1; str r1,[r0,#20]; bx lr.
 * ScanVisor_SetById supplies a valid slot from ScanVisor_FindSlotByKey and
 * passes its own `on` flag here after the SE-28 call. */
void ScanVisor_Unk_0a4644(ScanVisor *sv, int on)
{
  if (on != 0) {
    sv->unk_0010 = 0xd;
  }
  sv->field14 = 1;
  return;
}

int Unk0c855c_Unk_0c9d8c();
/* Forward the work object's +0x78 sub-object to Unk0c855c_Unk_0c9d8c. The
 * work object comes from ScanVisor_Get_data_02176b04; when it is null the
 * helper returns without calling. Original 0x020a2a1c: load the bss word,
 * test it, add 0x78 and branch-link to the external callee. */
void ScanVisor_Unk_0a2a1c(void)
{
  int tmp1;
  tmp1 = ScanVisor_Get_data_02176b04();
  if (tmp1 == 0) {
    return;
  }
  Unk0c855c_Unk_0c9d8c(tmp1 + 0x78);
  return;
}


/* Apply the fixed (1, 1) state update to the visor list at work+0x24c through
 * ScanVisor_Unk_0a4a30. The work object comes from
 * ScanVisor_Get_data_02176b04; a null work object makes this a no-op. Original
 * 0x020a2ab0: load the bss word, test it, add 0x24c and branch-link. */
void ScanVisor_Unk_0a2ab0(void)
{
  int tmp1;
  tmp1 = ScanVisor_Get_data_02176b04();
  if (tmp1 == 0) {
    return;
  }
  ScanVisor_Unk_0a4a30(tmp1 + 0x24c);
  return;
}


/* Clear the visor list's +0x198 word through ScanVisor_ClearUnkField198. The
 * list lives at work+0x24c and the work object comes from
 * ScanVisor_Get_data_02176b04; a null work object makes this a no-op. Original
 * 0x020a2acc: load the bss word, test it, add 0x24c and branch-link. */
void ScanVisor_Unk_0a2acc(void)
{
  int tmp1;
  tmp1 = ScanVisor_Get_data_02176b04();
  if (tmp1 == 0) {
    return;
  }
  ScanVisor_ClearUnkField198((ScanVisor *)(tmp1 + 0x24c));
  return;
}

int Unk0fd268_SetDir();
/* Forward the caller's direction value to Unk0fd268_SetDir only when the work
 * object from ScanVisor_Get_data_02176b04 exists. Original 0x020a27e0 stores
 * the argument in r4 across the getter call, then forwards it; callers pass 0
 * (ScanVisor_Unk_0a2660) or the same value used by the sibling 0x020a2800
 * (ScanVisor_Unk_0a273c). */
void ScanVisor_Unk_0a27e0(u32 arg0)
{
  int tmp1;
  tmp1 = ScanVisor_Get_data_02176b04();
  if (tmp1 == 0) {
    return;
  }
  Unk0fd268_SetDir(arg0);
  return;
}

int Unk0fd268_Unk_0fd3f0();
/* Forward the caller's value to Unk0fd268_Unk_0fd3f0 only when the work object
 * from ScanVisor_Get_data_02176b04 exists. Original 0x020a2800 stores the
 * argument in r4 across the getter call, then forwards it; ScanVisor_Unk_0a273c
 * passes the same value it gives the sibling helper at 0x020a27e0. */
void ScanVisor_Unk_0a2800(u32 arg0)
{
  int tmp1;
  tmp1 = ScanVisor_Get_data_02176b04();
  if (tmp1 == 0) {
    return;
  }
  Unk0fd268_Unk_0fd3f0(arg0);
  return;
}


int Unk0a7d54_Unk_0a8b44(u32 object);
/* Forward work+0x428 to Unk0a7d54_Unk_0a8b44 when work exists.
 * Original 0x020a2b18 null-checks the getter result before adding 0x28
 * and 0x400; the borrowed sub-object remains owned by the work provider. */
void ScanVisor_Unk_0a2b18(void)
{
  int tmp1;
  tmp1 = ScanVisor_Get_data_02176b04();
  if (tmp1 == 0) {
    return;
  }
  Unk0a7d54_Unk_0a8b44(tmp1 + 0x428);
  return;
}

int Unk0a7d54_Unk_0a8b70(u32 object);
/* Forward work+0x428 to Unk0a7d54_Unk_0a8b70 when work exists.
 * Original 0x020a2b38 null-checks the getter result before the two adds
 * and call; the sub-object semantics remain unknown. */
void ScanVisor_Unk_0a2b38(void)
{
  int tmp1;
  tmp1 = ScanVisor_Get_data_02176b04();
  if (tmp1 == 0) {
    return;
  }
  Unk0a7d54_Unk_0a8b70(tmp1 + 0x428);
  return;
}

int func_020c9bd8(u32 object, u32 value);
/* Forward the caller value and borrowed work+0x78 to func_020c9bd8.
 * Original 0x020a29a0 preserves r0 across the getter, passes it in r1,
 * and returns without calling if the work pointer is null. */
void ScanVisor_Unk_0a29a0(u32 arg0)
{
  int tmp1;
  tmp1 = ScanVisor_Get_data_02176b04();
  if (tmp1 == 0) {
    return;
  }
  func_020c9bd8(tmp1 + 0x78,arg0);
  return;
}

int Unk0c855c_Unk_0c9c5c(u32 object, u32 value);
/* Forward the caller value and borrowed work+0x78 to
 * Unk0c855c_Unk_0c9c5c. Original 0x020a29c4 preserves the argument in
 * r4 across the getter and skips the call for null work; units unknown. */
void ScanVisor_Unk_0a29c4(u32 arg0)
{
  int tmp1;
  tmp1 = ScanVisor_Get_data_02176b04();
  if (tmp1 == 0) {
    return;
  }
  Unk0c855c_Unk_0c9c5c(tmp1 + 0x78,arg0);
  return;
}

void ScanVisor_Unk_0a4a18(u32 list, u32 id);
/* Clear the slot selected by the caller id on the list at work+0x24c.
 * Original 0x020a2a8c forwards the id in r1 to ScanVisor_Unk_0a4a18,
 * whose lookup and clear establish this behavior. Null work is a no-op. */
void ScanVisor_Unk_0a2a8c(u32 arg0)
{
  int tmp1;
  tmp1 = ScanVisor_Get_data_02176b04();
  if (tmp1 == 0) {
    return;
  }
  ScanVisor_Unk_0a4a18(tmp1 + 0x24c,arg0);
  return;
}

void ScanVisor_SetById(u32 list, u32 id, int on);
/* Activate the caller-selected slot on the list at work+0x24c.
 * Original 0x020a2a38 forwards the id in r1 and fixed 1 in r2 to
 * ScanVisor_SetById; null work returns without calling. */
void ScanVisor_Unk_0a2a38(u32 arg0)
{
  int tmp1;
  tmp1 = ScanVisor_Get_data_02176b04();
  if (tmp1 == 0) {
    return;
  }
  ScanVisor_SetById(tmp1 + 0x24c,arg0,1);
  return;
}


int Unk0fd9f0_SetDir();
/* Forward the caller's value to Unk0fd9f0_SetDir only when the work object
 * exists and its +0x00 mode word is 1. Original 0x020a28f4: load the work
 * word, return on null, load [work], compare against 1, return on mismatch,
 * then move the saved argument to r0 and call. The value units are unknown. */
void ScanVisor_Unk_0a28f4(u32 arg0)
{
  u32 *work;
  work = (u32 *)ScanVisor_Get_data_02176b04();
  if (work == 0) {
    return;
  }
  if (work[0] != 1) {
    return;
  }
  Unk0fd9f0_SetDir(arg0);
  return;
}


/* Activate the caller-selected slot on the list at work+0x24c. Original
 * 0x020a2a60: save both arguments, load the work word, return on null, then
 * add 0x24c and call ScanVisor_SetById(id, on). The caller at
 * unit_0202f2a8 passes (i, mode), matching the SetById contract. */
void ScanVisor_Unk_0a2a60(u32 id,u32 on)
{
  u32 *work;
  work = (u32 *)ScanVisor_Get_data_02176b04();
  if (work == 0) {
    return;
  }
  ScanVisor_SetById((u32)((u8 *)work + 0x24c),id,on);
  return;
}


/* Return the first free 52-byte entry among the seven starting at +0x20, or
 * null when all seven are occupied. Original 0x020a42c4: add 0x20, then loop
 * seven times over [entry] != 0 with +52 per entry and return the pointer.
 * ScanVisor_Unk_0a42f0 uses the result to fill a new entry. */
ScanVisorSlot *ScanVisor_Unk_0a42c4(int base)
{
  ScanVisorSlot *entry;
  int i;
  entry = (ScanVisorSlot *)((u8 *)base + 0x20);
  i = 0;
  do {
    if (entry->active == 0) {
      return entry;
    }
    i = i + 1;
    entry++;
  } while (i < 7);
  return 0;
}


int Unk0a7d54_Unk_0a8b00(u32 object, u32 a, u32 b);
/* Forward two opaque values to borrowed work+0x428 when work exists.
 * Original 0x020a2ae8 preserves both arguments across the getter and calls
 * Unk0a7d54_Unk_0a8b00; a null work pointer returns without calling. */
void ScanVisor_Unk_0a2ae8(u32 arg0,u32 arg1)
{
  int work;
  work = ScanVisor_Get_data_02176b04();
  if (work == 0) {
    return;
  }
  Unk0a7d54_Unk_0a8b00(work + 0x428,arg0,arg1);
  return;
}

int func_020c9cbc(u32 object, u32 a, u32 b, u32 c);
/* Forward three opaque values to borrowed work+0x78 when work exists.
 * Original 0x020a29e8 preserves r0-r2 across the getter, then supplies them
 * as r1-r3 to func_020c9cbc; null work is a no-op. */
void ScanVisor_Unk_0a29e8(u32 arg0,u32 arg1,u32 arg2)
{
  int work;
  work = ScanVisor_Get_data_02176b04();
  if (work == 0) {
    return;
  }
  func_020c9cbc(work + 0x78,arg0,arg1,arg2);
  return;
}

int ScanVisor_Unk_0a2b58(void);
int Unk0a7d54_Unk_0a8c40(u32 object);
/* Call the +0x428 helper and clear the list field only when work exists
 * and ScanVisor_Unk_0a2b58 returns nonzero. Original 0x020a2b7c calls
 * Unk0a7d54_Unk_0a8c40 before ClearUnkField198 on work+0x24c. */
void ScanVisor_Unk_0a2b7c(void)
{
  int work;
  int ready;
  work = ScanVisor_Get_data_02176b04();
  if (work == 0) {
    return;
  }
  ready = ScanVisor_Unk_0a2b58();
  if (ready == 0) {
    return;
  }
  Unk0a7d54_Unk_0a8c40(work + 0x428);
  ScanVisor_ClearUnkField198((ScanVisor *)(work + 0x24c));
  return;
}

void func_020a4370(ScanVisorSlot *entry);
/* Visit occupied entries in the borrowed seven-slot list. Original
 * 0x020a4544 starts at +0x20, advances 52 bytes and calls func_020a4370
 * only for a nonzero leading word; the caller must supply the full list. */
void ScanVisor_Unk_0a4544(u8 *list)
{
  int i;
  ScanVisorSlot *entry = (ScanVisorSlot *)(list + 0x20);
  i = 0;
  do {
    if (entry->active != 0) {
      func_020a4370(entry);
    }
    i = i + 1;
    entry++;
  } while (i < 7);
}


/* Select the work words at +0x2c/+0x34; null work is a no-op.
 * Original 0x020a27a8 stores zero at +0x2c for a nonzero argument, otherwise
 * stores 0x51 at +0x2c and zero at +0x34. Value units remain unknown. */
void ScanVisor_Unk_0a27a8(int arg0)
{
  int work;
  work = ScanVisor_Get_data_02176b04();
  if (work == 0) {
    return;
  }
  if (arg0 == 0) {
    *(u32 *)(work + 0x2c) = 0x51;
    *(u32 *)(work + 0x34) = 0;
    return;
  }
  *(u32 *)(work + 0x2c) = 0;
  return;
}



/* Null work is a no-op. Original 0x020a284c stores zero at work+0x14
 * for nonzero on; zero on stores -54 at +0x14 and zero at +0x1c.
 * The stores establish field behavior only; units remain unknown. */
void ScanVisor_Unk_0a284c(int on)
{
  int work;
  work = ScanVisor_Get_data_02176b04();
  if (work == 0) {
    return;
  }
  if (on == 0) {
    *(u32 *)(work + 0x14) = 0xffffffca;
    *(u32 *)(work + 0x1c) = 0;
    return;
  }
  *(u32 *)(work + 0x14) = 0;
  return;
}


/* Null work is a no-op. Original 0x020a28b0 stores zero at work+0x210
 * for nonzero on; zero on stores 50 at +0x210 and zero at +0x214.
 * Field units remain unknown. */
void ScanVisor_Unk_0a28b0(int on)
{
  int work;
  work = ScanVisor_Get_data_02176b04();
  if (work == 0) {
    return;
  }
  if (on == 0) {
    *(u32 *)(work + 0x210) = 0x32;
    *(u32 *)(work + 0x214) = 0;
    return;
  }
  *(u32 *)(work + 0x210) = 0;
  return;
}

void ScanVisor_SetField34(int on);
void ScanVisor_SetRangeA(int on);
void ScanVisor_SetField214(int on);
void ScanVisor_Unk_0a4864(int list);
/* Apply four zero-argument updates, then refresh the borrowed list at
 * work+0x24c. Original 0x020a2660 preserves work across the four calls
 * in the order below; null work returns before any update. */
void ScanVisor_Unk_0a2660(void)
{
  int work;
  work = ScanVisor_Get_data_02176b04();
  if (work == 0) {
    return;
  }
  ScanVisor_SetField34(0);
  ScanVisor_Unk_0a27e0(0);
  ScanVisor_SetRangeA(0);
  ScanVisor_SetField214(0);
  ScanVisor_Unk_0a4864(work + 0x24c);
  return;
}

void ScanVisor_Unk_0a2950(int on);
/* Forward one opaque value through five helpers in the order below.
 * Original 0x020a273c preserves it in r4 across the calls and returns
 * without calling when the work getter is null. */
void ScanVisor_Unk_0a273c(u32 value)
{
  int work;
  work = ScanVisor_Get_data_02176b04();
  if (work == 0) {
    return;
  }
  ScanVisor_Unk_0a27a8(value);
  ScanVisor_Unk_0a2800(value);
  ScanVisor_Unk_0a284c(value);
  ScanVisor_Unk_0a28b0(value);
  ScanVisor_Unk_0a2950(value);
  return;
}




int Unk02e000_Unk_02e0cc();
int Unk05ae50_Unk_05af2c();
int func_0205bb68();
int func_0205ddb4();
int Unk0a7d54_Unk_0a8bac();
int func_020c8f08();
int Unk0c855c_Unk_0ca648();
int Unk0fc584_Unk_0fc6a0();
int Unk0fd9f0_Unk_0fda14();
void ScanVisor_Unk_0a4864(int list);
void ScanVisor_Unk_0a4910(int list);
void ScanVisor_Unk_0a48b4(int list);
/* Select the work object's +0x34 value: -3 for on, 3 for off. Original
 * 0x020a277c: getter, null return, then cmp r4,#0 with mvnne #2 / moveq #3
 * before storing +0x34. The callers in unit_0203c474 use the flag pair to
 * switch this field, and the configured symbol keeps the Field34 name. */
void ScanVisor_SetField34(int on)
{
    u8 *work = (u8 *)ScanVisor_Get_data_02176b04();
    if (work == 0) {
        return;
    }
    if (on) {
        FIELD(s32, work, 52) = -3;
    } else {
        FIELD(s32, work, 52) = 3;
    }
}

/* Select the work object's +0x1c value: 2 for on, -2 for off. Original
 * 0x020a2820: getter, null return, then cmp r4,#0 with movne #2 / mvneq #1
 * (the encoded -2) before storing +0x1c. unit_0203c474 calls both arms. */
void ScanVisor_SetRangeA(int on)
{
    u8 *work = (u8 *)ScanVisor_Get_data_02176b04();
    if (work == 0) {
        return;
    }
    if (on) {
        FIELD(s32, work, 28) = 2;
    } else {
        FIELD(s32, work, 28) = -2;
    }
}

/* Select the work object's +0x214 value: -3 for on, 3 for off. Original
 * 0x020a2884: getter, null return, then cmp r4,#0 with mvnne #2 / moveq #3
 * before storing +0x214. unit_0203c474 calls both arms. */
void ScanVisor_SetField214(int on)
{
    u8 *work = (u8 *)ScanVisor_Get_data_02176b04();
    if (work == 0) {
        return;
    }
    if (on) {
        FIELD(s32, work, 532) = -3;
    } else {
        FIELD(s32, work, 532) = 3;
    }
}

/* Toggle the list at work+0x24c: on selects ScanVisor_Unk_0a4904, which sets
 * the list's +0x1bc word to 1; off selects ScanVisor_Unk_0a4864, which writes
 * (8, 0) into the +0x24/+0x28 fields of every occupied entry and then stores 0
 * at +0x1bc. Original 0x020a2920 is 48 bytes: getter, null return, add 0x24c,
 * then either branch-linked helper. Callers in CampStatus and several game
 * units pass 0/1 as an enable flag. */
void ScanVisor_Unk_0a2920(int on)
{
    u8 *work = (u8 *)ScanVisor_Get_data_02176b04();
    if (work == 0) {
        return;
    }
    if (on) {
        ScanVisor_Unk_0a4904((ScanVisor *)(work + 588));
    } else {
        ScanVisor_Unk_0a4864((int)(work + 588));
    }
}

/* Select one of two list helpers on borrowed work+0x24c; null work is a
 * no-op. Original 0x020a2950 calls 0x020a4910 for nonzero on and
 * 0x020a48b4 otherwise. Their higher-level purpose is not established. */
void ScanVisor_Unk_0a2950(int on)
{
    u8 *work = (u8 *)ScanVisor_Get_data_02176b04();
    if (work == 0) {
        return;
    }
    if (on) {
        ScanVisor_Unk_0a4910((int)(work + 588));
    } else {
        ScanVisor_Unk_0a48b4((int)(work + 588));
    }
}

typedef struct ScanVisorEnt20 {
    u32 id;
    u8 pad_04[0x10];
} ScanVisorEnt20;

typedef struct ScanVisorBits {
    u32 word;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b67 : 2;
} ScanVisorBits;

extern u8 data_0214ce2c[];

int Unk0c855c_Unk_0c9bac();
int Unk0a7d54_Unk_0a8c04(u8 *object);
void Unk0c855c_Unk_0c9890(u8 *object, int value);
int func_020c9db4(u8 *object, u32 a, u32 b, u32 c);
int func_020c9eb0(u8 *object, u32 a, u32 b);
void func_020616ec(u32 object, int value);
int func_02057eb8();
void func_020a43f4(ScanVisorSlot *slot, u32 arg1);
/* Query the work object's +0x78 sub-object through Unk0c855c_Unk_0c9bac and
 * return its integer result. A null work object from
 * ScanVisor_Get_data_02176b04 returns 1 without calling. Original 0x020a2980:
 * moveq r0,#1 then pop, otherwise add 0x78 and branch-link. */
int ScanVisor_Unk_0a2980(void)
{
    u8 *v = (u8 *)ScanVisor_Get_data_02176b04();
    if (v == 0) {
        return 1;
    }
    return Unk0c855c_Unk_0c9bac(v + 120);
}

/* Return 1 for null work, otherwise return the query on borrowed work+0x428.
 * Original 0x020a2b58 uses moveq r0,#1 on the null path and forwards
 * the non-null sub-object to Unk0a7d54_Unk_0a8c04. */
int ScanVisor_Unk_0a2b58(void)
{
    u8 *v = (u8 *)ScanVisor_Get_data_02176b04();
    if (v == 0) {
        return 1;
    }
    return Unk0a7d54_Unk_0a8c04(v + 40 + 1024);
}

/* Clear the leading word and flag bits 0..4 and 6..7, preserving bit 5.
 * Original 0x020a2bb8 uses byte read/modify/write operations at +4; callers
 * supply writable flag storage, and the bit meanings remain unknown. */
void ScanVisor_ResetBits(ScanVisorBits *p)
{
    p->word = 0;
    p->b0 = 0;
    p->b1 = 0;
    p->b2 = 0;
    p->b3 = 0;
    p->b4 = 0;
    p->b67 = 0;
}

/* Release the four nonzero provider handles, tear down sub-objects, then
 * clear the global work word. Evidence: original 020a2e5c handle loads
 * before 0205ddb4 calls and final store to data_02176b04. Storage is borrowed. */
void ScanVisor_Unk_0a2e5c(ScanVisor *sv)
{
  int tmp1;
  if (sv->unk_0008 != 0) {
    func_0205ddb4(sv->unk_0008);
    sv->unk_0008 = 0;
  }
  if (sv->unk_0024 != 0) {
    func_0205ddb4(sv->unk_0024);
    sv->unk_0024 = 0;
  }
  if (sv->unk_0040 != 0) {
    func_0205ddb4(sv->unk_0040);
    sv->unk_0040 = 0;
  }
  sv->unk_005c = 0;
  if (sv->unk_024c != 0) {
    func_0205ddb4(sv->unk_024c);
    sv->unk_024c = 0;
  }
  Unk0a7d54_Unk_0a8bac((u8 *)sv + 0x428);
  Unk0fc584_Unk_0fc6a0();
  Unk0fd268_Unk_0fd3ac();
  Unk0fd9f0_Unk_0fda14();
  func_020c8f08((u8 *)sv + 0x78);
  tmp1 = 0;
  do {
    func_0205bb68();
    tmp1 = tmp1 + 1;
  } while (tmp1 < 10);
  func_0205bb68();
  func_0205bb68();
  func_0205bb68();
  func_0205bb68();
  Unk0c855c_Unk_0ca648(2);
  Unk02e000_Unk_02e0cc();
  Unk05ae50_Unk_05af2c(0xc2);
  func_0205bb68();
  *data_02176b04 = 0;
  return;
}

extern u8 data_0214cddc[];
extern u8 data_0214cdf0[];
extern u8 data_0214ce08[];
int func_0205dcd4();
int func_020c8ce0();
/* Load Visor/e_appearance and search_parts01/02: the three path strings at
 * data_0214cddc/cdf0/ce08 support the configured name. Original 020a370c
 * stores provider handles at +8/+24/+24c, then initializes borrowed +78.
 * arg0 must be writable work storage; arg1 is the opaque provider option. */
void ScanVisor_LoadSearchParts(int arg0,u32 arg1)
{
  u32 tmp1;
  tmp1 = func_0205dcd4(data_0214cddc);
  ((ScanVisor *)arg0)->unk_0008 = tmp1;
  tmp1 = func_0205dcd4(data_0214cdf0,arg1);
  ((ScanVisor *)arg0)->unk_0024 = tmp1;
  tmp1 = func_0205dcd4(data_0214ce08,arg1);
  ((ScanVisor *)arg0)->unk_024c = tmp1;
  func_020c8ce0(arg0 + 0x78,arg1);
}

int func_02057eb8();
void ScanVisor_Unk_0a4578();
void func_020a4a70(ScanVisorList *list);

/* Refresh the list: call ScanVisor_Unk_0a4578 first, then, only when the
 * list's +0x198 word is non-zero, call func_02057eb8(1) and func_020a4a70 on
 * the same list. Original 0x020a4a44: zero-argument first call, load
 * [list+0x198], pop on zero, else two branch-linked calls. The caller at
 * 0x020a3620 passes the visor's list at base+0x24c; the list's meaning beyond
 * that word is unknown. */
void ScanVisor_Unk_0a4a44(ScanVisor *list)
{
  ScanVisor_Unk_0a4578();
  if (list->unk_0198 == 0) {
    return;
  }
  func_02057eb8(1);
  func_020a4a70((ScanVisorList *)list);
}

/* Store the caller value at list+0x190. Original 0x020a4950 stores
 * (1, GetConst6()) at +0x198/+0x194 for nonzero on, otherwise (2, 4096).
 * Caller supplies a valid writable list; state units remain unknown. */
void ScanVisor_Unk_0a4950(int list,u32 value,int on)
{
  u32 count;
  *(u32 *)(list + 400) = value;
  if (on != 0) {
    ((ScanVisor *)list)->unk_0198 = 1;
    count = ScanVisor_GetConst6();
    *(u32 *)(list + 0x194) = count;
    return;
  }
  ((ScanVisor *)list)->unk_0198 = 2;
  *(u32 *)(list + 0x194) = 0x1000;
}

/* Apply (8, 0) to occupied slots through SetUnkFields24_28, then clear
 * list+0x1bc. Original 0x020a4864 scans seven 52-byte slots at +0x20.
 * Requires a writable list; the field values have no established units. */
void ScanVisor_Unk_0a4864(int list)
{
  int index;
  int *slot;
  index = 0;
  slot = (int *)(list + 0x20);
  do {
    if (*slot != 0) {
      ScanVisor_SetUnkFields24_28((ScanVisorSlot *)slot,8,0);
    }
    index = index + 1;
    slot = slot + 0xd;
  } while (index < 7);
  ((ScanVisor *)list)->unk_01bc = 0;
}

/* Apply (0, 0) through SetRange to each occupied slot. Original
 * 0x020a4910 scans seven 52-byte slots at list+0x20; it does not change
 * list+0x1bc. Requires a valid writable list; range units are unknown. */
void ScanVisor_Unk_0a4910(int list)
{
  int index;
  int *slot;
  index = 0;
  slot = (int *)(list + 0x20);
  do {
    if (*slot != 0) {
      ScanVisor_SetRange((ScanVisor *)slot, (u32)0, (u32)0);
    }
    index = index + 1;
    slot = slot + 0xd;
  } while (index < 7);
}

/* Apply (80, 0) through SetRange to occupied slots, then clear
 * list+0x1bc. Original 0x020a48b4 scans seven 52-byte slots at +0x20.
 * Requires a writable list; range units are unknown. */
void ScanVisor_Unk_0a48b4(int list)
{
  int index;
  int *slot;
  index = 0;
  slot = (int *)(list + 0x20);
  do {
    if (*slot != 0) {
      ScanVisor_SetRange((ScanVisor *)slot, (u32)0x50, (u32)0);
    }
    index = index + 1;
    slot = slot + 0xd;
  } while (index < 7);
  *(u32 *)(list + 0x1bc) = 0;
}

int ScanVisor_FindEnt20(u32 id);
/* Allocate a free slot, mark it occupied and copy key metadata from FindEnt20.
 * Original 020a42f0 copies list byte +1c to slot +18 and table words
 * +c/+10/+4/+8 to +8/+c/+2c/+30, then sets (80,0) and (0,0).
 * Returns borrowed slot storage or null when full; the key must exist in
 * the metadata table, since the original does not check that lookup. */
u32 * ScanVisor_Unk_0a42f0(int arg0,u32 arg1)
{
  u32 *v1;
  int tmp2;
  v1 = (u32 *)ScanVisor_Unk_0a42c4((int)arg0);
  if (v1 != (u32 *)0x0) {
    *v1 = 1;
    *(u8 *)(v1 + 6) = *(u8 *)(arg0 + 0x1c);
    v1[1] = arg1;
    tmp2 = ScanVisor_FindEnt20(arg1);
    v1[2] = *(u32 *)(tmp2 + 0xc);
    v1[3] = *(u32 *)(tmp2 + 0x10);
    v1[0xb] = *(u32 *)(tmp2 + 4);
    v1[0xc] = *(u32 *)(tmp2 + 8);
    ScanVisor_SetRange((ScanVisor *)v1, (u32)0x50, (u32)0);
    ScanVisor_SetUnkFields24_28((ScanVisorSlot *)v1,0,0);
    return v1;
  }
  return (u32 *)0x0;
}

void func_020580ec(int on);
void func_02057e18(int a);

void func_02057524(int a);
void func_02057e58(int a, int b, int c);
void ScanVisor_Unk_0a3254(ScanVisor *sv);
void func_020a32cc(ScanVisor *sv);
void func_020a34ac(ScanVisor *sv);
void Unk0a7d54_Unk_0a8ad0(void *p);
void func_020572d8(void);
s8 ScanVisor_Unk_0a3274(void);

/* Draw the visor layers for borrowed work. Evidence: original 020a3114
 * submits layers 2 for modes 1/3 and 1 for 0/2 to 02057e58, then
 * invokes the matching draw callbacks before restoring 020580ec(1). */
void ScanVisor_Draw(ScanVisor *sv)
{
    func_020580ec(0);
    func_02057e18(31);
    func_02057ddc(-1);
    func_02057524(4);
    switch (sv->mode) {
    case 1:
    case 3:
        func_02057e58(2, 48, 10);
        func_02057eb8(2);
        ScanVisor_Unk_0a3254(sv);
        func_02057eb8(2);
        ScanVisor_Nop_0a34a4(sv);
        func_02057eb8(2);
        ScanVisor_Nop_0a34a8(sv);
        func_02057eb8(2);
        func_020a34ac(sv);
        func_02057eb8(-1);
        break;
    case 0:
    case 2:
        func_02057e58(1, 40, 10);
        func_02057eb8(1);
        func_020a32cc(sv);
        func_02057eb8(1);
        ScanVisor_Unk_0a3254(sv);
        func_02057eb8(1);
        ScanVisor_Nop_0a34a4(sv);
        func_02057eb8(1);
        ScanVisor_Nop_0a34a8(sv);
        func_02057eb8(1);
        func_020a34ac(sv);
        func_02057eb8(1);
        Unk0a7d54_Unk_0a8ad0((u8 *)sv + 0x428);
        func_02057eb8(1);
        ScanVisor_Unk_0a3620(sv);
        func_02057eb8(-1);
        break;
    }
    func_020572d8();
    func_020580ec(1);
}

ScanVisor *ScanVisor_FindSlotByKey(u32 list, u32 id);
void Unk0a0ce4_Unk_0a0da4(int se);

/* For a valid borrowed visor, call Unk0c855c_Unk_0c9890 on +0x78 with
 * value 12 only while signed word +0x210 is below 50. Original 0x020a3254
 * uses ldr/cmp #50/popge; neither the threshold units nor meaning is known. */
void ScanVisor_Unk_0a3254(ScanVisor *p)
{
    if (FIELD(s32, p, 528) >= 50) {
        return;
    }
    Unk0c855c_Unk_0c9890((u8 *)p + 120, 12);
}

int GameState_Exists(void);
void *Unk02e000_GetWorkArea(void);

/* Query signed work fields +af2/+af4: original 020a3274 multiplies the
 * first by 100 with signed-16 truncation, divides by the positive second,
 * caps at 99 and returns a signed byte. Missing game state or a nonpositive
 * denominator returns zero; the borrowed provider work must otherwise exist. */
s8 ScanVisor_Unk_0a3274(void)
{
    u8 *w;
    s16 a;
    s16 b;
    s32 r;
    if (GameState_Exists() == 0) {
        return 0;
    }
    w = (u8 *)Unk02e000_GetWorkArea();
    b = *(s16 *)(w + 2804);
    a = (s16)(*(s16 *)(w + 2802) * 100);
    if (b <= 0) {
        return 0;
    }
    r = a / b;
    if (r >= 100) {
        r = 99;
    }
    return r;
}

/* Submit the work+0x78 provider result with three opaque caller values.
 * Original 0x020a3760 reloads data_02176b04 after func_020c9db4 before
 * calling func_020616ec; valid work is required, with no null guard. */
void ScanVisor_Unk_0a3760(u32 a, u32 b, u32 c)
{
    func_020616ec(*data_02176b04, func_020c9db4((u8 *)*data_02176b04 + 120, a, b, c));
}

/* Submit the +0x78 provider result to func_020616ec on the current work.
 * Original 0x020a379c reloads data_02176b04 after func_020c9eb0, so that
 * provider may change the work pointer. Both providers require valid work. */
void ScanVisor_Unk_0a379c(u32 a, u32 b)
{
    func_020616ec(*data_02176b04, func_020c9eb0((u8 *)*data_02176b04 + 120, a, b));
}

/* Find the first matching ID in the six borrowed 20-byte records, or zero.
 * Original 0x020a4284 loads data_0214ce2c and compares each leading word;
 * the configured FindEnt20 name describes this observed table traversal. */
int ScanVisor_FindEnt20(u32 id)
{
    u32 j;
    ScanVisorEnt20 *e = (ScanVisorEnt20 *)data_0214ce2c;
    for (j = 0; j < 6; j++, e++) {
        if (id == e->id) {
            return (int)e;
        }
    }
    return 0;
}

/* For each occupied slot, call func_02057eb8(2), then func_020a43f4
 * with the current leading list word. Original 0x020a4578 reloads that
 * word after the first call; the seven borrowed slots start at +0x20. */
void ScanVisor_Unk_0a4578(u32 *p)
{
    int j;
    ScanVisorSlot *e = (ScanVisorSlot *)((u8 *)p + 32);
    for (j = 0; j < 7; j++, e++) {
        if (e->active != 0) {
            func_02057eb8(2);
            func_020a43f4(e, p[0]);
        }
    }
}

/* Borrow the first occupied slot whose key matches, or return null.
 * Original 0x020a45c0 scans seven 52-byte records at list+0x20, testing
 * +0x00 occupancy and +0x04 key; this supports the configured name. */
ScanVisor *ScanVisor_FindSlotByKey(u32 p, u32 k)
{
    int j;
    ScanVisorSlot *e = (ScanVisorSlot *)((u8 *)p + 32);
    for (j = 0; j < 7; j++, e++) {
        if (e->active != 0 && e->key == k) {
            return (ScanVisor *)e;
        }
    }
    return 0;
}

/* Return whether any occupied slot has nonzero +0x14. Original
 * 0x020a4600 calls the +0x14 accessor on seven 52-byte slots at +0x20;
 * these observed loads support the configured query name. */
int ScanVisor_AnySlotField14(u8 *p)
{
    int j;
    ScanVisorSlot *e = (ScanVisorSlot *)((u8 *)p + 32);
    for (j = 0; j < 7; j++, e++) {
        if (e->active != 0 && ScanVisor_Unk_0a45f8((ScanVisor *)e) != 0) {
            return 1;
        }
    }
    return 0;
}

/* Return 1 when every occupied slot has word +0x1c equal to 80.
 * Original 0x020a4994 visits seven 52-byte entries at list+0x20; empty
 * slots are ignored, so an empty list also returns 1. F28 denotes decimal 28. */
int ScanVisor_AllSlotsF28Is80(u8 *p)
{
    int j;
    ScanVisorSlot *e = (ScanVisorSlot *)((u8 *)p + 32);
    for (j = 0; j < 7; j++, e++) {
        if (e->active != 0 && e->f28 != 80) {
            return 0;
        }
    }
    return 1;
}

/* Find the caller ID and activate its slot only when +0x14 is zero.
 * Original 0x020a49d8 calls FindSlotByKey and the +0x14 accessor, then
 * calls Unk0a0ce4_Unk_0a0da4(28) for nonzero on before applying on.
 * A missing or already active slot is unchanged; the list is borrowed. */
void ScanVisor_SetById(u32 list, u32 id, int on)
{
    ScanVisor *sv = ScanVisor_FindSlotByKey(list, id);
    if (sv == 0) {
        return;
    }
    if (ScanVisor_Unk_0a45f8(sv) != 0) {
        return;
    }
    if (on != 0) {
        Unk0a0ce4_Unk_0a0da4(28);
    }
    ScanVisor_Unk_0a4644(sv, on);
}

/* Look up the slot whose key is `id` inside the list at work+0x24c, then clear
 * its +0x10/+0x14 words through ScanVisor_Unk_0a465c (deactivate it). A missing
 * slot leaves the list untouched. Original 0x020a4a18: branch-link to
 * ScanVisor_FindSlotByKey, test r0, then branch-link to 0x020a465c. The caller
 * at 0x020a2a8c passes work+0x24c and its own id argument. */
void ScanVisor_Unk_0a4a18(u32 list, u32 id)
{
    ScanVisor *sv = ScanVisor_FindSlotByKey(list, id);
    if (sv == 0) {
        return;
    }
    ScanVisor_Unk_0a465c(sv);
}


s8 *Unk0a6174_Unk_0a6a88(void *records, int x, int y);
void func_02034dd0(void);
void Unk118b04_Unk_118e50(int id, int on);
/* Query the record at signed coordinates work+0x7482/+0x7483. Original
 * 0x020a3ac0 passes work+0x5508 to the provider and tests its signed first
 * byte against 1; on equality it calls 02034dd0, then 118e50(6, 1).
 * Requires valid borrowed work and provider record; returns a 0/1 result. */
int func_020a3ac0(u8 *work)
{
    s8 *record = Unk0a6174_Unk_0a6a88(work + 0x5508,
        *(s8 *)(work + 0x7482), *(s8 *)(work + 0x7483));
    if (*record != 1) {
        return 0;
    }
    func_02034dd0();
    Unk118b04_Unk_118e50(6, 1);
    return 1;
}

/* Borrowed prefix: the caller owns the counter updated at +4. */
typedef struct ScanVisorCounter {
    u32 unk_00;
    s32 counter;
} ScanVisorCounter;

/* List initialization view; array extents follow the seven-iteration loops. */
typedef struct ScanVisorListInit {
    u8 pad_00[0x1c];
    u8 field1c;
    u8 pad_1d[0x16f];
    u32 field18c;
    u32 field190;
    u32 field194;
    u32 field198;
    u32 values[7];
    u32 field1b8;
    u32 field1bc;
    u32 handles[7];
} ScanVisorListInit;

void func_020a3008(ScanVisorCounter *p, int a, int b, int c, int d);
u32 func_02098860(int index);

/* Return an 8-bit scale derived from GetConst6: original 020a4df0
 * computes ((50 * value / count + 50) * 31) / 100, with minimum 1.
 * Equal value/count returns 31 directly; caller must avoid signed overflow. */
u32 func_020a4df0(s32 value)
{
    s32 count = ScanVisor_GetConst6();
    u8 result;
    if (value == count) {
        return 31;
    }
    result = ((50 * value / count + 50) * 31) / 100;
    if (result == 0) {
        result = 1;
    }
    return result;
}

/* Submit (0,-54,0,0), then advance the borrowed +4 counter by one or
 * two according to the 020a3274 query's >=75 threshold. Original 020a30b4
 * wraps at 65535; neither the counter units nor provider semantics are known. */
void func_020a30b4(ScanVisorCounter *p)
{
    func_020a3008(p, 0, -54, 0, 0);
    p->counter++;
    if (ScanVisor_Unk_0a3274() >= 75) {
        p->counter++;
    }
    if (p->counter >= 65535) {
        p->counter = 0;
    }
}

/* Initialize borrowed list state and obtain seven indexed handles. Original
 * 020a466c stores +18c/+190/+198/+194/+1c/+1b8/+1bc in that order,
 * then clears seven words at +19c before calling the provider for +1c0. */
void func_020a466c(ScanVisorListInit *p)
{
    int i;
    p->field18c = 0;
    p->field190 = 0;
    p->field198 = 0;
    p->field194 = 0;
    p->field1c = 0;
    p->field1b8 = 0;
    p->field1bc = 1;
    for (i = 0; i < 7; i++) {
        p->values[i] = 0;
    }
    for (i = 0; i < 7; i++) {
        p->handles[i] = func_02098860(i);
    }
}

/* Apply enabled flags in byte +4 in the original 020a2c90 order: bits
 * 4,1,5,0 request the four existing work setters. Storage is borrowed;
 * reload each flag after the preceding call, which may change that storage. */
void func_020a2c90(ScanVisorBits *p)
{
    if (p->b4) ScanVisor_SetField214(1);
    if (p->b1) ScanVisor_SetField34(1);
    if (p->b5) ScanVisor_Unk_0a27e0(1);
    if (p->b0) ScanVisor_SetRangeA(1);
}

/* Tick a borrowed slot: original 020a4370 decrements positive +10, then
 * adds signed +24 to +1c, clamping to [0,80] and stopping at either end.
 * The existing caller ignores the return register. */
void func_020a4370(ScanVisorSlot *entry)
{
    ScanVisor *p = (ScanVisor *)entry;
    if ((s32)p->unk_0010 > 0) p->unk_0010--;
    if ((s32)p->unk_0024 > 0) {
        p->rangeA += p->unk_0024;
        if ((s32)p->rangeA >= 80) {
            p->rangeA = 80;
            p->unk_0024 = 0;
        }
    }
    if ((s32)p->unk_0024 < 0) {
        p->rangeA += p->unk_0024;
        if ((s32)p->rangeA <= 0) {
            p->rangeA = 0;
            p->unk_0024 = 0;
        }
    }
}

/* Apply the caller flag to mode-selected setters. Original 020a269c reads
 * the global work mode; missing work and modes outside 0..3 do nothing. */
void func_020a269c(int on)
{
    ScanVisor *sv = (ScanVisor *)ScanVisor_Get_data_02176b04();
    if (sv == 0) return;
    switch (sv->mode) {
    case 0:
    case 2:
        ScanVisor_SetField34(on);
        ScanVisor_Unk_0a27e0(on);
        ScanVisor_SetRangeA(on);
        ScanVisor_SetField214(on);
        ScanVisor_Unk_0a2920(on);
        break;
    case 1:
        ScanVisor_SetField34(on);
        ScanVisor_Unk_0a27e0(on);
        ScanVisor_SetField214(on);
        ScanVisor_Unk_0a28f4(on);
        break;
    case 3:
        ScanVisor_SetField34(on);
        ScanVisor_Unk_0a27e0(on);
        ScanVisor_SetField214(on);
        break;
    }
}

int Unk0a23f4_IsField210Zero(void);
int Unk0a23f4_IsField2cZero(void);
int Unk0a23f4_Thunk_020fd428(void);
int Unk0a23f4_IsField14Zero(void);
/* Snapshot the mode and four query bits into caller-owned flags, preserving
 * other bits. Original 020a2c00 stores mode at +0 then bits 4,1,5,0 at +4;
 * absent global work leaves the entire destination unchanged. */
void func_020a2c00(ScanVisorBits *p)
{
    ScanVisor *sv = (ScanVisor *)ScanVisor_Get_data_02176b04();
    if (sv == 0) return;
    p->word = sv->mode;
    p->b4 = (u8)Unk0a23f4_IsField210Zero();
    p->b1 = (u8)Unk0a23f4_IsField2cZero();
    p->b5 = (u8)Unk0a23f4_Thunk_020fd428();
    p->b0 = (u8)Unk0a23f4_IsField14Zero();
}

/* Advance the signed coordinates at +8/+c by velocities +10/+14, clamp
 * to the caller bounds and stop each completed direction. Original
 * 020a3008 separately processes negative then positive velocities;
 * caller owns writable storage and must avoid signed overflow. */
void func_020a3008(ScanVisorCounter *p, int a, int b, int c, int d)
{
    if (FIELD(s32,p,16) < 0) {
        FIELD(s32,p,8) += FIELD(s32,p,16);
        if (FIELD(s32,p,8) <= a) {
            FIELD(s32,p,8) = a;
            FIELD(s32,p,16) = 0;
        }
    }
    if (FIELD(s32,p,20) < 0) {
        FIELD(s32,p,12) += FIELD(s32,p,20);
        if (FIELD(s32,p,12) <= b) {
            FIELD(s32,p,12) = b;
            FIELD(s32,p,20) = 0;
        }
    }
    if (FIELD(s32,p,16) > 0) {
        FIELD(s32,p,8) += FIELD(s32,p,16);
        if (FIELD(s32,p,8) >= c) {
            FIELD(s32,p,8) = c;
            FIELD(s32,p,16) = 0;
        }
    }
    if (FIELD(s32,p,20) > 0) {
        FIELD(s32,p,12) += FIELD(s32,p,20);
        if (FIELD(s32,p,12) >= d) {
            FIELD(s32,p,12) = d;
            FIELD(s32,p,20) = 0;
        }
    }
}

void func_020c9234(u8 *p, int a, int b);
void func_020a46d0(ScanVisorList *list);
void func_020a8658(u8 *p, u8 *list);
/* Tick borrowed work's +4 counter, wrapping at 65535, and dispatch the
 * mode-specific sub-object updates. Evidence: original 020a2f3c switch
 * uses +24/+8/+78/+24c/+428; unsupported modes only tick the counter. */
void func_020a2f3c(ScanVisorCounter *p)
{
    p->counter++;
    if (p->counter >= 65535) p->counter = 0;
    switch (p->unk_00) {
    case 0:
    case 2:
        func_020a3008((ScanVisorCounter *)((u8 *)p + 36),0,0,81,0);
        func_020a30b4((ScanVisorCounter *)((u8 *)p + 8));
        func_020c9234((u8 *)p + 120,0,50);
        func_020a46d0((ScanVisorList *)((u8 *)p + 588));
        func_020a8658((u8 *)p + 40 + 1024,(u8 *)p + 588);
        break;
    case 1:
    case 3:
        func_020a3008((ScanVisorCounter *)((u8 *)p + 36),0,0,81,0);
        func_020c9234((u8 *)p + 120,0,50);
        break;
    }
}

/* Four-word provider descriptor copied to the stack by original 020a3664;
 * no meaning or ownership of its words is established. */
typedef struct ScanVisorDescriptor {
    u32 words[4];
} ScanVisorDescriptor;
extern u32 data_0214cda8[];
extern ScanVisorDescriptor data_0213c3b8;
extern u8 data_0214cdd0[];
u32 Unk05b82c_Unk_05b82c(u32 id);
u32 func_0205ba28(ScanVisorDescriptor *descriptor, u8 *name, int value);
void func_020ca5a4(int value);
void Unk05ae50_Unk_05ae50(int id);
u8 *Unk02e000_GetAddr_data_02140ac8(void);
u32 func_0205b97c(int id);

/* Acquire ten indexed resources and four handles at +d0 with 0x60 stride,
 * using ID 192 for the first handle except in mode 3. Evidence: original
 * 020a3630 table loop and descriptor-copy calls. Caller owns writable work;
 * provider-owned global storage receives ID 194's handle at +1244. */
void func_020a3630(ScanVisor *sv)
{
    u32 *ids;
    ScanVisorDescriptor descriptor;
    int i;
    int j;
    u8 *cursor;
    u8 *global;
    Unk02e000_Unk_02e0cc();
    ids = data_0214cda8;
    for (i = 0; i < 10; i++) Unk05b82c_Unk_05b82c(ids[i]);
    descriptor = data_0213c3b8;
    cursor = (u8 *)sv;
    for (j = 0; j < 4; j++) {
        if (j == 0 && sv->mode != 3) {
            FIELD(u32,cursor,208) = Unk05b82c_Unk_05b82c(192);
        } else {
            FIELD(u32,cursor,208) = func_0205ba28(&descriptor,data_0214cdd0,0x664);
        }
        cursor += 96;
    }
    func_020ca5a4(2);
    Unk02e000_Unk_02e0cc();
    Unk05ae50_Unk_05ae50(194);
    global = Unk02e000_GetAddr_data_02140ac8();
    FIELD(u32,global,0x1244) = func_0205b97c(194);
}

ScanVisor *func_020611dc(void (*update)(ScanVisorCounter *),
                       void (*draw)(ScanVisor *), int zero,
                       void (*release)(ScanVisor *), int size, int kind,
                       int option, int enabled);
void func_020a85ac(u8 *p);
void Unk0fd268_Unk_0fd380(int mode);
void Unk0fd9f0_Unk_0fd9f0(void);
void Unk0fc584_Unk_0fc674(int value);

/* Allocate 0x970 bytes with update/draw/release callbacks and initialize the
 * mode-dependent sub-objects. Evidence: original 020a2d0c callback literals,
 * work-size stack argument and stores. Returns null on allocation failure;
 * the task provider owns the allocation published in data_02176b04. */
ScanVisor *func_020a2d0c(u32 mode)
{
    ScanVisor *sv = func_020611dc(func_020a2f3c,ScanVisor_Draw,0,
                               ScanVisor_Unk_0a2e5c,0x970,3,0,1);
    if (sv == 0) return 0;
    *data_02176b04 = (u32)sv;
    sv->mode = mode;
    func_020a85ac((u8 *)sv + 40 + 1024);
    if (sv->mode == 0 || sv->mode == 2) Unk0fd268_Unk_0fd380(0);
    else Unk0fd268_Unk_0fd380(1);
    func_020a3630(sv);
    ScanVisor_LoadSearchParts((int)sv,1);
    func_020a466c((ScanVisorListInit *)((u8 *)sv + 588));
    switch (sv->mode) {
    case 0:
    case 2:
        sv->field14 = -54;
        ScanVisor_SetRangeA(1);
        break;
    case 1:
        Unk0fd9f0_Unk_0fd9f0();
    case 3:
        ScanVisor_Unk_0a48b4((int)sv + 588);
        sv->field14 = -10;
        FIELD(s32,sv,12) = 100;
        break;
    }
    Unk0fc584_Unk_0fc674(0);
    FIELD(s32,sv,44) = 81;
    FIELD(s32,sv,52) = -3;
    FIELD(s32,sv,528) = 50;
    FIELD(s32,sv,532) = -3;
    ScanVisor_Unk_0a27e0(1);
    if (sv->mode == 2) func_020a269c(0);
    return sv;
}



/* Draw one scan slot's two columns. The original 020a43f4 maps the +0x1c
 * range through the eleven-entry data_0214ce20 scale table when it lies in
 * 0..79, picks a colour from +0x10 modulo four, and submits both columns to
 * func_0205de40. The 0x3f800000/0x3f4ccccd stack words are the float bit
 * patterns 1.0 and 0.8; their units are not established, so keep them as raw
 * argument words. `arg1` is the caller's draw handle. */
void func_020a43f4(ScanVisorSlot *slot, u32 arg1)
{
    u32 color;
    s32 range;
    u32 pos;
    float white;
    float scale;

    color = slot->field14;
    range = slot->f28;
    pos = slot->field20;
    white = 1.0f;
    scale = (color != 0) ? white : 0.8f;
    if (range > 0 && range < 80) {
        range = data_0214ce20[(range * 10) / 80];
    }
    if (color != 0 && (slot->unk_0010 % 4) < 2) {
        func_02057ddc(0x299ce700);
    } else {
        func_02057ddc(0x10314a00);
    }
    func_0205de40(2, arg1, slot->field08, range,
                  pos + 29 + slot->field18 * 10 - slot->field2c,
                  white, white, 0, scale, 12);
    if (color != 0) {
        func_02057ddc(-1);
        func_0205de40(2, arg1, slot->field0c, range,
                      pos + 28 + slot->field18 * 10 - slot->field30,
                      white, white, 0, scale, 12);
    }
    func_02057df8();
}

/* Refresh the scan list: when its +0x1b8 countdown is nonzero only advance
 * it, otherwise try to activate one inactive record from the six-entry
 * data_0214ce2c table into the seven-slot array, stop a finishing range step,
 * then run the +0x198 countdown state machine. Evidence is the original
 * 020a46d0 control flow and its table/array indexes; gameplay units unknown. */
void func_020a46d0(ScanVisorList *list)
{
    u32 i;
    int found;
    ScanVisorEnt20 *entry;
    ScanVisorSlot *slot;
    int j;

    if (list->unk_01b8 > 0) {
        list->unk_01b8--;
    } else {
        i = 0;
        entry = (ScanVisorEnt20 *)data_0214ce2c;
        for (; i < 6; i++, entry++) {
            if (list->unk_019c[entry->id] != 1 &&
                ScanVisor_GetSlot(list, entry->id) != 0) {
                ScanVisor_Unk_0a42f0((int)list, entry->id);
                list->unk_019c[entry->id] = 1;
                list->count++;
                break;
            }
        }
        if (list->unk_01bc != 0) {
            found = 0;
            slot = list->slots7;
            for (j = 0; j < 7; j++, slot++) {
                if (slot->active != 0 && slot->f28 > 0 && slot->unk_0024 >= 0) {
                    ScanVisor_SetUnkFields24_28(slot, 0xfffffff8, 0);
                    found = 1;
                    break;
                }
            }
            if (found == 0) {
                list->unk_01bc = 0;
            }
        }
        list->unk_01b8 = 1;
    }
    ScanVisor_Unk_0a4544((u8 *)list);
    switch (list->unk_0198) {
    case 1:
        list->unk_0194--;
        if (list->unk_0194 >= 1) {
            return;
        }
        list->unk_0194 = 300;
        list->unk_0198 = 2;
        return;
    case 2:
        list->unk_0194--;
        if (list->unk_0194 >= 1) {
            return;
        }
        list->unk_0194 = ScanVisor_GetConst6();
        list->unk_0198 = 3;
        return;
    case 3:
        list->unk_0194--;
        if (list->unk_0194 < 1) {
            list->unk_0194 = 0;
            list->unk_0198 = 0;
        }
        return;
    }
}

/* Draw the visor's percentage gauge and its animated marker. Evidence:
 * original 020a32cc draws the static bar, picks the colour from the
 * ScanVisor_Unk_0a3274 percentage thresholds 25/50/75, and then, except for
 * modes 1/3, derives the marker offset and alpha from +0x0c modulo 160.
 * The 100.0f divisor and the /100 scale are normalised alpha units. The
 * sx/sy 1.0f argument is held in a local while alpha appears both as that
 * local and as a literal (the ROM rematerialises it), so keep the two forms. */
void func_020a32cc(ScanVisor *sv)
{
    s32 x;
    s32 y;
    s32 pct;
    s32 v;
    s32 a;
    s32 b;
    s32 c;
    s32 off;
    float alpha;
    u32 color;
    float one;

    x = sv->unk_0010;
    y = sv->field14;
    one = 1.0f;
    func_0205de40(2, sv->unk_0008, 0, x, y, one, one, 0, one, 12);
    pct = ScanVisor_Unk_0a3274();
    if (pct < 25) {
        color = 0x00aeef00;
    } else if (pct < 50) {
        color = 0xffce4c00;
    } else if (pct < 75) {
        color = 0xf2652200;
    } else {
        color = 0xed1c2400;
    }
    func_02057ddc(color);
    func_0205de40(2, sv->unk_0008, 1, x, y, one, one, 0, 1.0f, 12);
    if (sv->mode == 1 || sv->mode == 3) {
        func_02057df8();
        return;
    }
    func_0205de40(2, sv->unk_0008, 2, x, y, one, one, 0, 1.0f, 13);
    func_02057df8();
    v = sv->unk_000c;
    a = v % 160;
    b = 80 - a;
    if (b < 0) {
        b = -b;
    }
    off = (b * 42) / 80 - 21;
    c = (a + 40) % 80;
    c = 40 - c;
    if (c < 0) {
        c = -c;
    }
    c = (c * 80) / 40;
    alpha = (float)(c + 20) / 100.0f;
    func_0205de40(2, sv->unk_0008, 3, x + off, y, one, one, 0, alpha, 14);
}

/* Draw the slot list's static two-column background. Evidence: original
 * 020a34ac converts +0x04 through (percent * 360 / 100) % 360 for the final
 * rotated draw, submits four layers through func_0205de40 and picks the
 * layer 1/2 index from the mode switch. The 0xffce39ff/0x21a5ffff colours
 * come from the any-slot +0x14 query. Coordinates +0x2c/+0x30 are opaque. */
void func_020a34ac(ScanVisor *sv)
{
    s32 x;
    s32 y;
    s32 angle;
    u32 layer;
    float one;

    angle = (sv->unk_0004 * 360) / 100;
    x = sv->unk_002c;
    y = sv->unk_0030;
    angle = angle % 360;
    one = 1.0f;
    func_0205de40(2, sv->unk_0024, 4, x, y, one, one, 0, one, 12);
    func_0205de40(2, sv->unk_0024, 0, x, y, one, one, 0, one, 14);
    func_02057ddc(0x299ce700);
    layer = 1;
    switch (sv->mode) {
    case 0:
    case 2:
        layer = 1;
        break;
    case 1:
    case 3:
        layer = 2;
        break;
    }
    func_0205de40(2, sv->unk_0024, layer, x, y, one, one, 0, one, 15);
    func_02057ddc(ScanVisor_Thunk_020a4600((u8 *)sv + 0x24c) != 0
                  ? 0xffce39ff : 0x21a5ffff);
    func_0205de40(2, sv->unk_0024, 3, x, y, one, one, angle, one, 15);
    func_02057df8();
}

/* Text descriptors are 84 bytes; each message is a fixed 32-byte field. */
typedef struct ScanVisorText {
    u8 pad[20];
    s8 first[32];
    s8 second[32];
} ScanVisorText;

/* Borrowed interaction work; offsets are established by 020a37d0/3b04/3ff0. */
typedef struct ScanVisorWork {
    u8 *camera;
    u8 map[0x3e0];
    u8 *resource;
    u8 pad_3e8[0x20c0];
    struct {
        u8 *animation;
        u8 pad[20];
    } animations[16];
    u8 pad_2628[0xb14];
    ScanVisorText *text;
    u8 pad_3140[0x23c8];
    u8 records[0x1f79];
    s8 state;
    s8 x;
    s8 y;
    s32 frame;
    u8 pad_7488[12];
    s32 show;
    u8 *message;
} ScanVisorWork;

u8 *Unk02e000_Unk_02e8b8(void);
u8 *Unk0a6174_Unk_0a6aac(u8 *table, u32 index);
s32 Unk04bb9c_GetCtxUnka20(void);
void Unk0e5fb8_Unk_0e631c(s32 id, s32 state);

void func_0209a4fc(void *work, u8 id);
void func_0209a588(void *work, u8 id, s8 a, s8 b, s8 c, s32 tick);
s32 Unk09a268_FindEntry(void *work, u8 id, s32 kind);
s32 func_020a03cc(void);
s32 Unk0a23f4_Unk_0a2490(void);
s32 Unk0a23f4_Unk_0a2448(void);
s32 func_02052728(void);
void func_02034e90(void);
void func_0204c5f8(s32 x, s32 y);
void func_0204c780(s32 x, s32 y);
void func_02065bc0(void);
s32 func_020654cc(void);
void func_0204faf0(s32 a, s32 b);
s32 func_0209a23c(u32 id);
s32 Unk09974c_Unk_09a1e4(u32 id);
void func_0206597c(s32 id);
s32 func_02065cd0(void);
void func_02099a28(u32 id, u32 value);
void func_020659a4(u32 id, u32 value);
void func_02065c30(void);
void func_020a6a08(void *records, u8 *table, s32 x, s32 y);
void func_0205264c(s32 a, s32 b, s32 c, s32 d, s32 e);
void GameState_ClearRootUnk60(void);

/* Advance the selected record's interaction state at work+0x7481.
 * Evidence: 020a3b04 calls the record/animation providers, clamps the frame
 * counter +0x7484, and sequences states 0..6/100. Returns one when finished;
 * work and the provider's selected record must remain valid throughout. */
s32 func_020a3b04(ScanVisorWork *work) {
    s8 *entry = Unk0a6174_Unk_0a6a88(work->records, work->x, work->y);
    u8 *record = Unk0a6174_Unk_0a6aac(Unk02e000_Unk_02e8b8(), (u8)entry[1]);
    s32 done = 0, ended = 0, index, context, kind;
    u8 id = (u8)(FIELD(u8, work->resource, 7) + (record[9] - 1));
    s8 late;
    func_0209a4fc(work->map, id);
    late = work->state >= 6 ? 1 : 0;
    func_0209a588(work->map, id, late, late, late, work->frame);
    index = Unk09a268_FindEntry(work->map, id, 0);
    if (index != -1 && work->state > 0) {
        u8 *animation;
        work->frame++;
        if (work->state < 6) {
            animation = work->animations[index].animation;
            if (animation) {
                s32 frames =
                    (s32)(FIELD(u16, FIELD(u8 *, animation, 8), 4) << 12) >> 12;
                if (frames <= work->frame)
                    work->frame = 0;
            }
        } else {
            animation = work->animations[index].animation;
            if (animation &&
                work->frame >=
                    ((s32)(FIELD(u16, FIELD(u8 *, animation, 8), 4) << 12) >> 12)) {
                work->frame =
                    ((s32)(FIELD(u16, FIELD(u8 *, animation, 8), 4) << 12) >> 12) - 1;
                ended = 1;
            }
        }
    }
    switch (work->state) {
    case 0:
        work->frame++;
        if (ScanVisor_GetConst20() < work->frame && func_020a03cc() == 1) {
            work->frame = 0;
            work->state = 100;
            break;
        }
        if (Unk0a23f4_Unk_0a2490() == 1)
            work->state++;
        break;
    case 1:
        if (func_020a03cc() == 1) {
            work->state = 100;
            break;
        }
        if (Unk0a23f4_Unk_0a2448() == 0)
            work->state++;
        break;
    case 2:
        if (func_02052728() != 0)
            break;
        func_02034e90();
        func_0204c5f8(work->x, work->y);
        context = Unk04bb9c_GetCtxUnka20();
        if (context == FIELD(u16, Unk02e000_GetWorkArea(), 0x35c))
            func_0204c780(work->x, work->y);
        if (FIELD(s16, record, 4) >= 0)
            Unk0e5fb8_Unk_0e631c(FIELD(s16, record, 4), 3);
        func_02065bc0();
        work->state++;
        break;
    case 3:
        if (func_020654cc() != 1)
            break;
        switch (record[9]) {
        case 1:
            kind = 1;
            break;
        case 3:
            kind = 2;
            break;
        case 5:
            kind = 3;
            break;
        default:
            kind = 26;
            break;
        }
        func_0204faf0(1, kind);
        if (func_0209a23c(FIELD(u16, record, 6)) != 0) {
            func_0206597c(72);
            Unk0a0ce4_Unk_0a0da4(83);
        } else if (Unk09974c_Unk_09a1e4(FIELD(u16, record, 6)) != 0) {
            func_0206597c(70);
            Unk0a0ce4_Unk_0a0da4(83);
        } else
            func_0206597c(71);
        work->state++;
        break;
    case 4:
        if (func_02065cd0() != 1)
            break;
        func_02099a28(FIELD(u16, record, 6), record[8]);
        func_020659a4(FIELD(u16, record, 6), record[8]);
        work->state++;
        break;
    case 5:
        if (func_02065cd0() != 1)
            break;
        func_02065c30();
        work->frame = 0;
        Unk0a0ce4_Unk_0a0da4(30);
        work->state++;
        break;
    case 6:
        if (func_020654cc() != 1 || ended != 1)
            break;
        if (FIELD(s16, record, 4) > -1) {
            ScanVisorText *text = work->text;
            text += FIELD(s16, record, 4);
            s32 j;
            for (j = 0; j < 32; j++) {
                s32 ch = text->second[j];
                if (j == 0) {
                    if (ch != 48) {
                        work->message = (u8 *)text->second;
                        break;
                    }
                } else if (ch != 0) {
                    work->message = (u8 *)text->second;
                    break;
                }
            }
        }
        func_020a6a08(work->records, Unk02e000_Unk_02e8b8(), work->x, work->y);
        func_0209a4fc(work->map, id);
        done = 1;
        break;
    case 100:
        func_0205264c(2, 4, 31, 1, 2);
        ScanVisor_Unk_0a2b7c();
        ScanVisor_Unk_0a2920(1);
        GameState_ClearRootUnk60();
        work->state = 2;
        break;
    default:
        done = 1;
        break;
    }
    return done;
}

s32 Unk_InterpolateLinear(s32 start, s32 end, s32 duration, s32 elapsed);
/* SDK sine/cosine table at its original fixed address. */
extern const s16 data_0212629c[];
#define SCAN_TRIG_TABLE data_0212629c

/* Sixteen-byte record prefix used by the neighborhood provider. */
typedef struct ScanVisorRecord {
    s32 state;
    s16 textIndex;
    u16 id;
    u8 value, kind, pad[3], available, visible, tail;
} ScanVisorRecord;

/* Three signed 20.12 coordinates; passed by address to the geometry helpers. */
typedef struct ScanVisorVector { s32 x,y,z; } ScanVisorVector;
extern ScanVisorVector data_0213c3c8;
extern u8 data_02156de4[];
/* Borrowed geometry state; only the flag word at +0xfc is observed here. */
typedef struct { u8 pad[0xfc]; u32 flags; } ScanVisorDrawState;
extern ScanVisorDrawState data_02156d28;
void func_02058724(ScanVisorVector *position,void *rotation);
void func_020586d0(s32 a,s32 b,s32 c,s32 d,s32 e);
void func_02057494(ScanVisorVector *position,void *rotation);
void func_02022468(ScanVisorVector *position);
void func_02000edc(s32 *matrix,s32 y,s32 z);
void func_020087dc(s32 *matrix,void *destination);
void func_0202242c(void);
void func_02022d40(void *descriptor);
void func_020572d8(void);
void func_020222d8(void);
void func_020251c8(void);
void func_02001784(s32 *matrix);
void func_02004600(s32 *matrix);


void *Unk02f2a8_Unk_034970(void *work, int x, int y);
u8 *Unk038fbc_Unk_039160(void *record, int x, int y);
s32 func_020987ac(s32 kind, u32 id);
void func_0204c698(s32 id, s16 x, s16 y);
void func_0204c4cc(s16 x, s16 y);

/* Refresh visibility in the bounded Manhattan-radius-three neighborhood.
 * Evidence: 020a37d0 saves sixteen +0x0e flags, visits provider records,
 * activates newly visible entries and publishes their first text field.
 * Returns one if any eligible entry is found; all provider storage is borrowed. */
s32 func_020a37d0(ScanVisorWork *work)
{
    typedef struct
    {
        u8 pad[14];
        u8 flag;
        u8 tail;
    } FlagRecord;
    u8 *table = Unk02e000_Unk_02e8b8();
    s32 old[16] = {0};

    s32 found = 0;
    s32 i, dy, x, y, dx, end;
    for (i = 0; i < 16; i++)
    {
        old[i] = ((FlagRecord *)table)[i].flag;
        ((FlagRecord *)table)[i].flag = 0;
    }
    for (dy = -3; dy <= 3; dy++)
    {
        y = dy + FIELD(s8, Unk02e000_GetWorkArea(), 0x365);
        if (y < 0)
            continue;
        if (y >= 40)
            break;
        dx = (dy >= 0 ? dy : -dy) - 3;
        end = 3 - (dy >= 0 ? dy : -dy);
        for (; dx <= end; dx++)
        {
            u8 *cell;
            ScanVisorRecord *record;
            s8 *entry;
            s32 context, kind;
            x = dx + FIELD(s8, Unk02e000_GetWorkArea(), 0x364);
            if (x < 0)
                continue;
            if (x >= 45)
                break;
            cell = Unk038fbc_Unk_039160(Unk02f2a8_Unk_034970(work->map, x, y), x, y);
            if (cell && ((FIELD(u32, cell, 4) << 16) >> 28) != 0 && work->show == 0)
                continue;
            entry = Unk0a6174_Unk_0a6a88(work->records, x, y);
            if (entry[0] != 1)
                continue;
            record = (ScanVisorRecord *)Unk0a6174_Unk_0a6aac(table, (u8)entry[1]);
            if (record->available != 1)
                continue;
            if (func_020987ac(1, record->kind) != 1)
                continue;
            record->visible = 1;
            found = 1;
            if (old[(u8)entry[1]] != 0)
                continue;
            ScanVisor_Unk_0a2a8c(1);
            if (record->state >= 2)
                continue;
            if (record->textIndex >= 0)
                Unk0e5fb8_Unk_0e631c(record->textIndex, 2);
            record->state = 2;
            ScanVisor_Unk_0a2ab0();
            context = Unk04bb9c_GetCtxUnka20();
            if (context == FIELD(u16, Unk02e000_GetWorkArea(), 0x35c))
            {
                kind = 2;
                switch (record->kind)
                {
                case 1:
                    break;
                case 3:
                    kind = 21;
                    break;
                case 5:
                    kind = 22;
                    break;
                }
                func_0204c698(kind, (s16)x, (s16)y);
                func_0204c4cc((s16)x, (s16)y);
            }
            {
                u8 *text;
                s32 j;
                if (record->textIndex > -1)
                {
                    text = (u8 *)work->text + record->textIndex * 84;
                    for (j = 0; j < 32; j++)
                    {
                        if (j == 0)
                        {
                            if (FIELD(s8, text + j, 20) != 48)
                            {
                                work->message = text + 20;
                                break;
                            }
                        }
                        else if (FIELD(s8, text + j, 20) != 0)
                        {
                            work->message = text + 20;
                            break;
                        }
                    }
                }
            }
        }
    }
    return found;
}

/* Wrap signed phase units to the SDK's unsigned full-turn range. */
static inline u16 ScanVisor_WrapPhase(s32 angle)
{
    angle %= 65536;
    if (angle < 0)
        angle += 65536;
    return (u16)angle;
}

/* Draw the selected interaction descriptor while its state is nonzero.
 * Evidence: 020a3ff0 projects the camera-relative position with rounded
 * 20.12 products, translates by the direction word, submits the selected
 * 92-byte descriptor, and restores geometry state. Provider storage is borrowed. */
void func_020a3ff0(ScanVisorWork *work)
{
    ScanVisorVector position, translation;
    u8 *camera, *record;
    s8 *entry;
    u8 id;
    if (work->state == 0)
        return;
    entry = Unk0a6174_Unk_0a6a88(work->records, work->x, work->y);
    record = Unk0a6174_Unk_0a6aac(Unk02e000_Unk_02e8b8(), (u8)entry[1]);
    camera = work->camera;
    id = (u8)(FIELD(u8, work->resource, 7) + (record[9] - 1));
    {
        s32 distance = FIELD(s32, camera, 0x98);
        s32 trig =
            SCAN_TRIG_TABLE[(ScanVisor_WrapPhase(FIELD(u16, camera, 0x94)) >> 4) * 2 + 1];
        s32 coord = FIELD(s32, camera, 0x7c);
        position.x = coord + (s32)(((s64)distance * trig + 0x800) >> 12);
    }
    position.y = FIELD(s32, camera, 0x80);
    {
        s32 distance = FIELD(s32, camera, 0x98);
        s32 trig =
            SCAN_TRIG_TABLE[(ScanVisor_WrapPhase(FIELD(u16, camera, 0x94)) >> 4) * 2];
        s32 coord = FIELD(s32, camera, 0x84);
        position.z = coord + (s32)(((s64)distance * trig + 0x800) >> 12);
    }
    func_02058724(&position, camera + 0x88);
    func_020586d0(0x579, 0xf09, 0x1555, 0x1000, 0x190000);
    func_02057494(&position, camera + 0x88);
    translation = data_0213c3c8;
    translation.x = FIELD(s32, work->camera, 0x70);
    translation.z = FIELD(s32, work->camera, 0x78);
    switch (FIELD(u32, Unk02e000_GetWorkArea(), 0x358))
    {
    case 1:
        translation.x += 0x1000;
        break;
    case 2:
        translation.z += 0x1000;
        break;
    case 3:
        translation.x -= 0x1000;
        break;
    case 0:
        translation.z -= 0x1000;
        break;
    }
    func_02022468(&translation);
    {
        s32 zero[9] = {0};
        *(volatile u32 *)0x04000444 = 0;
        func_02000edc(zero, 0, 0x1000);
        func_020087dc(zero, data_02156de4);
    }
    data_02156d28.flags &= ~0xa4;
    func_0202242c();
    func_02022d40(((u8 *)work + 0x41c) + id * 92);
    *(volatile u32 *)0x04000448 = 1;
    func_020572d8();
    func_02057df8();
    func_020222d8();
    func_020251c8();
    s32 saved[16];
    func_02001784(saved);
    func_02004600(saved);
}

/* Keep signed and unsigned integer-to-float conversions distinct: the original
 * transition draw calls _fflt for the signed interpolation result and _ffltu for
 * the unsigned scale result. */
static inline float ScanVisor_ToFloatS32(s32 value)
{
    return (float)value;
}

/* See ScanVisor_ToFloatS32: preserves the unsigned conversion used for alpha. */
static inline float ScanVisor_ToFloatU32(u32 value)
{
    return (float)value;
}

/* Draw the transition layers and the state-2 sine pulse.
 * Evidence: 020a4a70 selects colors by +0x190 and uses the +0x194 countdown
 * for interpolation and SDK sine-table opacity. The list owns its image.
 */
void func_020a4a70(ScanVisorList *list)
{
    s32 index;
    float scale, alpha, converted;
    u16 phase;
    s32 elapsed, offset, angle;
    switch (list->unk_0190)
    {
    case 1:
        func_02057ddc(0xfa8d1e00);
        break;
    case 2:
        func_02057ddc(0xff000000);
        break;
    case 3:
        func_02057ddc(0x2ae6b200);
        break;
    }
    if (list->unk_0198 == 2)
    {
        func_0205de40(2, list->image, 14, 0, 0, 1.0f, 1.0f, 0, 1.0f, 13);
    }
    else
    {
        elapsed = list->unk_0194;
        if (list->unk_0198 == 1)
            elapsed = ScanVisor_GetConst6() - elapsed;
        scale =
            ScanVisor_ToFloatS32(
                Unk_InterpolateLinear(0, 100, ScanVisor_GetConst6(), elapsed)) /
            100.0f;
        converted = ScanVisor_ToFloatU32(func_020a4df0(elapsed));
        alpha = converted / 31.0f;
        func_0205de40(2, list->image, 20, 0, 0, scale, 1.0f, 0, alpha, 13);
        offset =
            ((100 - Unk_InterpolateLinear(0, 100, ScanVisor_GetConst6(), elapsed)) * 40) /
            100;
        func_0205de40(2, list->image, 18, offset, 0, 1.0f, 1.0f, 0, alpha, 12);

        func_0205de40(2, list->image, 21, -offset, 0, 1.0f, 1.0f, 0, alpha, 12);
        if (offset < 32)
        {
            func_0205de40(2, list->image, 19, offset, 0, 1.0f, 1.0f, 0, alpha, 12);
            func_0205de40(2, list->image, 22, -offset, 0, 1.0f, 1.0f, 0, alpha, 12);
        }
    }
    if (list->unk_0198 != 2)
        return;
    angle = ((list->unk_0194 * 9) / 4) % 180;
    phase = (u16)(((s64)(angle << 12) * 0xb60b60b60bLL + 0x80000000000LL) >> 44);
    alpha = (float)(u32)(((SCAN_TRIG_TABLE[(phase >> 4) * 2] * 60) >> 12) + 40) / 100.0f;
    index = 15;
    switch (list->unk_0190)
    {
    case 1:
        func_02057ddc(0xffce4c00);
        index = 15;
        break;
    case 2:
        func_02057ddc(0xfa8d1e00);
        index = 16;
        break;
    case 3:
        func_02057ddc(0x2ae6b200);
        index = 17;
        break;
    }
    func_0205de40(2, list->image, index, 0, 0, 1.0f, 1.0f, 0, alpha, 14);
    func_02057df8();
}
