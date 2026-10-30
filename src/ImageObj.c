/*
 * src/ImageObj.c: matched functions (see docs). Bodies marked 'decompiler-derived' were
 * lifted from Ghidra output and cleaned; field meanings are not known yet.
 */
typedef unsigned int u32; typedef signed int s32; typedef unsigned short u16; typedef signed short s16;
typedef unsigned char u8; typedef signed char s8; typedef unsigned long long u64; typedef signed long long s64;
#define FIELD(T, p, off) (*(T *)((u8 *)(p) + (off)))

/* Object passed as the first argument in this file (layout from field accesses; names unknown). */
typedef struct ImageObjWork {
    u32 unk_0000;
    s32 UnkField0004;
    u8 unk_0008[0x8];
    s32 unk_0010;               /* nonzero while loaded */
    u8 unk_0014[0x8];
    s32 UnkField001c;
    u8 unk_0020[0xc];
    s32 UnkField002c;
    u8 unk_0030[0x4];
    u8 unk_0034[4];             /* sub-object released by Unk0a163c_Unk_0a1ae0 */
} ImageObjWork;

/* Per-slot effect object reached through the singleton table. Field meanings are
 * unknown; the offsets come from the original loads and stores. */
typedef struct ImageObjNode {
    u32 kind;
    u32 state;
    u32 previous;
    s32 tick;                 /* wraps at 65535 in 020780f4 */
    u32 unk_10;
    s32 unk_14, unk_18, unk_1c, unk_20;
    s32 x;
    s32 y;
    u32 unk_2c;
    s32 unk_30;
    s32 unk_34;
    s8 unk_38;
    u8 pad_39[3];
    u32 unk_3c;
    u32 unk_40;
    u16 unk_44;
    u8 pad_46[2];
    u32 unk_48;
    s32 unk_4c;
    u32 unk_50;
    s32 unk_54;
    u8 unk_58[8];
    u32 unk_60;
    u32 unk_64;
    u32 unk_68;
    u32 unk_6c;
    u32 unk_70;
} ImageObjNode;


extern u32 data_0217231c[];
void ImageObj_Unk_0775a0(void);
void ImageObj_Unk_077620(void);
void ImageObj_Unk_077640(void);
void ImageObj_Release(ImageObjWork *work);
int func_02079238(u32 slot, s32 value);

u32 ImageObj_Get_data_0217231c(void);
void ImageObj_Unk_0775d8(void);
void ImageObj_Unk_07784c(u32 arg0);
void ImageObj_Unk_077880(int arg0);
void ImageObj_Unk_0778d4(int arg0);
u32 ImageObj_Unk_0778e8(int arg0);
void ImageObj_Unk_07916c(ImageObjWork *work);
void ImageObj_Unk_0772f8(ImageObjWork *work);

/* Returns the singleton word: 02077218 loads through data_0217231c. */
u32 ImageObj_Get_data_0217231c(void)
{
  return *data_0217231c;
}

/* Runs the three maintenance helpers in the order of BLs at 020775dc..020775e4. */
void ImageObj_Unk_0775d8(void)
{
  ImageObj_Unk_077620();
  ImageObj_Unk_0775a0();
  ImageObj_Unk_077640();
}

/* Forwards value to slot 0; MOV operands at 02077850..02077854 are the evidence. */
void ImageObj_Unk_07784c(u32 arg0)
{
  func_02079238(0,arg0);
}

/* Forwards value + 1 to slot 1, as encoded at 02077884..02077888. */
void ImageObj_Unk_077880(int arg0)
{
  func_02079238(1,arg0 + 1);
}

/* Forwards value + 3 to slot 2, as encoded at 020778d8..020778dc. */
void ImageObj_Unk_0778d4(int arg0)
{
  func_02079238(2,arg0 + 3);
}

/* Reads the indexed word at singleton + 4; caller supplies a valid live table index.
 * Evidence: shifted ADD and LDR at 020778f4..020778f8. */
u32 ImageObj_Unk_0778e8(int arg0)
{
  int value;
  value = ImageObj_Get_data_0217231c();
  return *(u32 *)(value + arg0 * 4 + 4);
}

/* In state 1, sets field 1c to 256 minus field 2c (0207916c..0207917c).
 * The work pointer must be valid; field semantics remain unknown. */
void ImageObj_Unk_07916c(ImageObjWork *work)
{
  if (work->UnkField0004 == 1) {
    work->UnkField001c = 0x100 - work->UnkField002c;
  }
}

/* Forwards the live work pointer to Release, then clears the singleton.
 * Evidence: BL at 020772fc preserves incoming r0; STR at 02077308 clears the word. */
void ImageObj_Unk_0772f8(ImageObjWork *work)
{
  ImageObj_Release(work);
  *data_0217231c = 0;
}



/* Tests singleton word +0x14 against 4 (LDR/CMP at 02079030..02079034).
 * Requires a live singleton; the state meaning is not established. */
int ImageObj_Unk_079028(void)
{
  int value;
  value = ImageObj_Get_data_0217231c();
  return *(int *)(value + 0x14) == 4;
}


/* If the singleton exists, sets words +0xc0 and +0xc4 to one.
 * Evidence: conditional stores at 020773cc..020773d0; flag meanings are unknown. */
void ImageObj_Unk_0773bc(void)
{
  int value;
  value = *data_0217231c;
  if (value != 0) {
    *(u32 *)(value + 0xc0) = 1;
    *(u32 *)(value + 0xc4) = 1;
  }
}

void ImageObj_Unk_0791a8(u32 arg0,int arg1,u32 arg2,u32 arg3);
/* Forwards the two supplied words to 0791a8 with slot and final flag zero.
 * Evidence: register moves at 02077830..02077840. */
void ImageObj_Unk_07782c(u32 arg0,u32 arg1)
{
  ImageObj_Unk_0791a8(0,arg0,arg1,0);
}


/* Forwards to slot one with the second value incremented and final flag zero.
 * Evidence: ADD/MOV operands at 0207786c..02077874. */
void ImageObj_Unk_077860(u32 arg0,int arg1)
{
  ImageObj_Unk_0791a8(1,arg0,arg1 + 1,0);
}


/* Forwards to slot two with the second value plus three and final flag zero.
 * Evidence: ADD/MOV operands at 020778a0..020778a8. */
void ImageObj_Unk_077894(u32 arg0,int arg1)
{
  ImageObj_Unk_0791a8(2,arg0,arg1 + 3,0);
}


/* Forwards to slot two with the second value plus three and final flag one.
 * Evidence: ADD/MOV operands at 020778c0..020778c8. */
void ImageObj_Unk_0778b4(u32 arg0,int arg1)
{
  ImageObj_Unk_0791a8(2,arg0,arg1 + 3,1);
}

int func_02061424(u32 handle);
/* Passes a nonzero indexed singleton word to func_02061424.
 * Evidence: LDR into r0 at 02079194 and BL at 020791a0.
 * Requires a live singleton and valid index; the original checks only the word. */
void ImageObj_Unk_079184(int arg0)
{
  u32 *table = (u32 *)ImageObj_Get_data_0217231c();
  u32 handle = *(table + arg0 + 1);
  if (handle == 0) {
    return;
  }
  func_02061424(handle);
}


void ImageObj_Unk_077554(int slot);
/* If the singleton exists, visits slots zero through two in order.
 * Evidence: accessor BL at 020775f0 and loop bound CMP at 02077614. */
void ImageObj_Unk_0775ec(void)
{
  int value1;
  int value2;
  value1 = ImageObj_Get_data_0217231c();
  if (value1 == 0) {
    return;
  }
  value2 = 0;
  do {
    if (value1 != 0) {
      ImageObj_Unk_077554(value2);
    }
    value2 = value2 + 1;
  } while (value2 < 3);
}

int func_02077a9c(ImageObjNode *node);
/* Returns one if any of the three slots is in node state 9 or 10.
 * Evidence: BLs at 020776e0 and 020776e4, loop bound CMP at 020776f8. */
u32 ImageObj_Unk_0776d4(void)
{
  int value1;
  int value2;
  value2 = 0;
  do {
    value1 = func_02077a9c((ImageObjNode *)ImageObj_Unk_0778e8(value2));
    if (value1 != 0) {
      return 1;
    }
    value2 = value2 + 1;
  } while (value2 < 3);
  return 0;
}



/* Returns zero when a live slot is in state 9 or 10; otherwise tears down each
 * live slot and returns one. Evidence: BLs at 02077234, 02077240 and 02077254;
 * loop bound CMP at 0207725c. Requires the slot table to stay valid; the
 * forwarded work argument is unused (r0 is retained by caller 0207726c). */
u32 ImageObj_Unk_077228(ImageObjWork *unused)
{
  int value1;
  int value2;
  value2 = 0;
  do {
    value1 = ImageObj_Unk_0778e8(value2);
    if (value1 != 0) {
      value1 = func_02077a9c((ImageObjNode *)value1);
      if (value1 != 0) {
        return 0;
      }
      ImageObj_Unk_077554(value2);
    }
    value2 = value2 + 1;
  } while (value2 < 3);
  return 1;
}


typedef struct Unk077Tbl {
    u32 unk_0000;
    u32 e[48];                  /* +0x04 */
    u32 unk_00c4;
} Unk077Tbl;

u32 func_02077900(int slot, int value);
int func_02077a9c(ImageObjNode *node);
void func_02077e74(ImageObjNode *node);
void ImageObj_Unk_079184(int arg0);
/* Returns the handle cached in slot `index`, creating and caching it through
 * func_02077900 when the slot is empty. Evidence: indexed LDR at 02077488,
 * BL at 020774a4 and indexed STR at 020774ac. Requires a live slot table and
 * an index in 0..47 (the table has 48 handle words starting at +4). */
int ImageObj_GetOrCreate(int index, int arg)
{
    Unk077Tbl *t = (Unk077Tbl *)ImageObj_Get_data_0217231c();
    if (t->e[index] != 0) {
        return t->e[index];
    }
    return t->e[index] = func_02077900(index, arg);
}

/* Tears down one slot when both the singleton and the slot handle exist: a
 * handle in state 9 or 10 only marks flag +0xc4, otherwise the node is torn
 * down and the slot is cleared through 079184. Evidence: BLs at 02077574,
 * 02077590 and 02077598; flag store at 02077584. */
void ImageObj_Unk_077554(int slot)
{
    Unk077Tbl *t = (Unk077Tbl *)ImageObj_Get_data_0217231c();
    u32 o;
    if (t == 0 || (o = t->e[slot]) == 0) {
        return;
    }
    if (func_02077a9c((ImageObjNode *)o) != 0) {
        t->unk_00c4 = 1;
        return;
    }
    func_02077e74((ImageObjNode *)o);
    ImageObj_Unk_079184(slot);
}

/* Returns one when the singleton is absent, when every slot handle is zero,
 * and when the work word at +0x10 is zero; any live slot or a nonzero +0x10
 * yields zero. Evidence: loop BL at 020776a4 and LDR/CMP at 020776c0. */
int ImageObj_Unk_077688(void)
{
  int value1;
  int value2;
  int value3;
  value1 = ImageObj_Get_data_0217231c();
  if (value1 == 0) {
    return 1;
  }
  value3 = 0;
  do {
    value2 = ImageObj_Unk_0778e8(value3);
    if (value2 != 0) {
      return 0;
    }
    value3 = value3 + 1;
  } while (value3 < 3);
  return *(int *)(value1 + 0x10) == 0;
}



/* Initializes the observed node defaults, including pair (400,400), mode 2,
 * flag +0x48 = 1 and sentinel +0x54 = -1. Stores at 020779a0..020779f0
 * establish the layout; the caller owns writable storage of at least 0x70 bytes. */
void ImageObj_Unk_0779a0(u32 *arg0,u32 arg1)
{
  arg0[3] = 0;
  *arg0 = arg1;
  arg0[5] = 400;
  arg0[6] = 400;
  arg0[7] = 0;
  arg0[8] = 0;
  arg0[9] = 0;
  arg0[10] = 0;
  arg0[0xb] = 0;
  arg0[0xd] = 2;
  *(u8 *)(arg0 + 0xe) = 0;
  arg0[0x12] = 1;
  arg0[0x13] = 0;
  arg0[0x1b] = 0;
  arg0[0x15] = 0xffffffff;
}

/* Visits slots zero through two in order via 077554.
 * Evidence: loop at 02077628..02077638; no singleton check is made here. */
void ImageObj_Unk_077620(void)
{
  int tmp1;
  tmp1 = 0;
  do {
    ImageObj_Unk_077554(tmp1);
    tmp1 = tmp1 + 1;
  } while (tmp1 < 3);
}

/* When the singleton exists, releases the whole work object unless some slot
 * is in state 9 or 10; in that case only flag +0xc8 is set. Evidence: singleton
 * LDR at 020775a8, BL 0776d4 at 020775b4, flag store at 020775c0 and Release
 * BL at 020775cc. */
void ImageObj_Unk_0775a0(void)
{
  int tmp1;
  int tmp2;
  tmp2 = *data_0217231c;
  if (tmp2 == 0) {
    return;
  }
  tmp1 = ImageObj_Unk_0776d4();
  if (tmp1 == 0) {
    ImageObj_Release((ImageObjWork *)tmp2);
    return;
  }
  *(u32 *)(tmp2 + 200) = 1;
}

int func_0205bb68();
int func_0205ddb4();
/* When the singleton exists and its state word at +0x14 is four, releases the
 * +0x18 handle and clears it, calls the two shared flush helpers, then clears
 * +0x14. Evidence: BL 079028 at 02077650, load at 0207765c, stores at
 * 02077668 and 02077680. */
void ImageObj_Unk_077640(void)
{
  int tmp1;
  int tmp2;
  tmp1 = ImageObj_Get_data_0217231c();
  if (tmp1 == 0) {
    return;
  }
  tmp2 = ImageObj_Unk_079028();
  if (tmp2 == 0) {
    return;
  }
  if (*(int *)(tmp1 + 0x18) != 0) {
    func_0205ddb4();
    *(u32 *)(tmp1 + 0x18) = 0;
  }
  func_0205bb68();
  func_0205bb68();
  *(u32 *)(tmp1 + 0x14) = 0;
}

int ImageObj_GetOrCreate(int index, int arg);
void func_020774b4(ImageObjNode *node, int value);
int func_02079268(ImageObjNode *node, u32 value);
/* Returns one when the singleton is absent, or when every slot handle is zero
 * or has a zero word at +4; the first live handle stops the scan with zero.
 * Evidence: loop BL at 02077724 and conditional LDR at 02077728..02077730. */
int ImageObj_Unk_077708(void)
{
    int i;
    if (ImageObj_Get_data_0217231c() == 0) {
        return 1;
    }
    for (i = 0; i < 3; i++) {
        u32 *p = (u32 *)ImageObj_Unk_0778e8(i);
        if (p != 0 && p[1] != 0) {
            return 0;
        }
    }
    return 1;
}

extern u8 data_02145a54[];
extern u8 data_02145a70[];
extern u8 data_02145a88[];
void func_02013c3c();
int func_02095818();
void Unk065e88_SetPair04();
void ImageObj_ReleaseField68(ImageObjNode *node);
void ImageObj_Unk_077ea4();
void func_020a1a24();
/* Returns one if any of three live slots has a zero word at +0x48.
 * Evidence: indexed load and conditional comparison at 020777fc..02077808. */
int ImageObj_Unk_0777e0(void)
{
    Unk077Tbl *t = (Unk077Tbl *)ImageObj_Get_data_0217231c();
    int i;
    if (t == 0) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        u8 *e = (u8 *)t->e[i];
        if (e != 0 && FIELD(u32, e, 0x48) == 0) {
            return 1;
        }
    }
    return 0;
}

void Unk065e88_SetUnkField28();
int Unk0a163c_Unk_0a1798();
void Unk0a163c_Call_020a1b08();
void func_020a1b68();
void Unk0a163c_Unk_0a21f8();

/* Maps signed byte +0x38 below 31 to three high color bytes (value*255/31),
 * otherwise uses all ones, then updates a live +0x68 handle. Evidence:
 * signed byte load, division and shifts at 02077a0c..02077a3c. Null is allowed. */
void ImageObj_Unk_0779f4(ImageObjNode *n)
{
    s32 v;
    u32 c;
    if (n == 0 || n->unk_68 == 0) {
        return;
    }
    v = n->unk_38;
    c = -1;
    if (v < 31) {
        v = v * 255 / 31;
        c = (v << 24) | (v << 16) | (v << 8);
    }
    Unk065e88_SetUnkField28(n->unk_68, c);
}

/* Copies one of three static descriptors into caller-owned storage for kinds
 * 0..2; other kinds do nothing. Evidence: branches and data relocations at
 * 02077a4c..02077a98. The last two parameters are unused (caller 02077f30). */
void ImageObj_Unk_077a4c(void *o, int kind, const void *arg2, const void *arg3)
{
    switch (kind) {
    case 0:
        func_02013c3c(o, data_02145a54);
        break;
    case 1:
        func_02013c3c(o, data_02145a70);
        break;
    case 2:
        func_02013c3c(o, data_02145a88);
        break;
    }
}

/* Dispatches node +0x50 as a 16-bit ID through the singleton sub-object,
 * selecting the translated-ID path when +0x70 is set; refreshes it and marks
 * +0x6c. Evidence: BLs at 02077c58..02077c8c. Requires a live singleton. */
void ImageObj_Unk_077c30(ImageObjNode *n)
{
    ImageObjWork *w = (ImageObjWork *)ImageObj_Get_data_0217231c();
    if (n == 0) {
        return;
    }
    if (n->unk_70 != 0) {
        Unk0a163c_Call_020a1b08(w->unk_0034, Unk0a163c_Unk_0a1798((u16)n->unk_50), w->unk_0010);
    } else {
        func_020a1b68(w->unk_0034, (u16)n->unk_50, w->unk_0010);
    }
    Unk0a163c_Unk_0a21f8(w->unk_0034);
    n->unk_6c = 1;
}

/* Reports whether a live object is type 2 and its +0x50 word is below 600.
 * Evidence: LDR/CMP at 02077d78 and LDR/CMP at 02077d84..02077d88. */
int ImageObj_Unk_077d68(s32 *o)
{
    if (o == 0) {
        return 0;
    }
    if (o[0] != 2) {
        return 0;
    }
    return FIELD(s32, o, 0x50) < 600;
}

/* Maps the current system state to a display parameter (8 for states 0 and 2,
 * zero otherwise) and forwards it together with the node's +0x68 handle to
 * Unk065e88_SetPair04. Evidence: BL at 02077da0, case MOVs at 02077db8 and
 * 02077dc0, and the final BL at 02077dd4. */
void ImageObj_Unk_077d98(ImageObjNode *node)
{
    int value;
    switch (func_02095818()) {
    case 0:
        value = 8;
        break;
    case 2:
        value = 8;
        break;
    default:
        value = 0;
        break;
    }
    Unk065e88_SetPair04(node->unk_68, 0, value);
}

/* Creates an absent slot or restarts an inactive/different node, then stores
 * the caller's +0x70 flag. Evidence: loads and calls at 020791bc..02079230.
 * Requires a live singleton and a valid slot index. */
void ImageObj_Unk_0791a8(u32 slot, int value, u32 arg, u32 flag)
{
    ImageObjNode *node = (ImageObjNode *)ImageObj_Unk_0778e8(slot);
    if (node == 0) {
        node = (ImageObjNode *)ImageObj_GetOrCreate(slot, value);
        func_02079268(node, arg);
    } else {
        if ((node->unk_48 == 1 || node->unk_50 != value) &&
            func_02077a9c(node) == 0) {
            func_020774b4(node, value);
        }
        if (node->unk_48 != 0) {
            func_02079268(node, arg);
        }
    }
    node->unk_70 = flag;
}

/* Clears the singleton table slot named by *arg0 when the singleton exists.
 * Evidence: LDR of the singleton at 02079004, indexed store at 0207901c. */
void ImageObj_Unk_079000(int *arg0)
{
  if (*data_0217231c == 0) {
    return;
  }
  *(u32 *)(*data_0217231c + *arg0 * 4 + 4) = 0;
}

void Unk0a163c_Unk_0a1ae0(void *p);

/* Releases the object if loaded and clears its state.
 * Evidence: LDR/CMP at 02077de4..02077de8, teardown BL at 02077df0. */
void ImageObj_Release(ImageObjWork *work)
{
    if (work->unk_0010 == 0) {
        return;
    }
    Unk0a163c_Unk_0a1ae0(work->unk_0034);
    func_0205bb68();
    work->unk_0010 = 0;
    work->unk_0000 = 0;
}

void func_0205c368();

/* For a live +0x68 handle, releases and clears handles +0x68, +0x60 and
 * +0x64 in that order, skipping absent handles. Evidence: guarded BL/store
 * pairs at 02077ebc..02077ef4. Requires a valid node. */
void ImageObj_Unk_077ea4(ImageObjNode *n)
{
    if (n->unk_68 == 0) {
        return;
    }
    if (n->unk_68 != 0) {
        func_02061424(n->unk_68);
        n->unk_68 = 0;
    }
    if (n->unk_60 != 0) {
        func_0205ddb4(n->unk_60);
        n->unk_60 = 0;
    }
    if (n->unk_64 != 0) {
        func_0205c368(n->unk_64);
        n->unk_64 = 0;
    }
}

/* Releases the node's field 68 handle and refreshes the singleton sub-object.
 * Evidence: LDR at 02077f0c, BL to 02061424 at 02077f18 and BL at 02077f28. */
void ImageObj_ReleaseField68(ImageObjNode *node)
{
    u8 *t = (u8 *)ImageObj_Get_data_0217231c();
    if (node->unk_68 == 0) {
        return;
    }
    func_02061424(node->unk_68);
    node->unk_68 = 0;
    func_020a1a24(t + 52);
}

/* Reports whether a live node is in state 9 or 10; null is not live.
 * Evidence: null test at 02077a9c, LDR/CMP/CMPNE at 02077aa8..02077ab0. */
int func_02077a9c(ImageObjNode *node)
{
    if (node == 0) {
        return 0;
    }
    switch (FIELD(s32, node, 4)) {
    case 9:
    case 10:
        return 1;
    default:
        return 0;
    }
}

/* Releases the field-68 handle when present, otherwise the node's effect
 * resources; both branches clear the node's released state on the handle path.
 * Evidence: LDR at 02077e80, branch at 02077e88, store at 02077e94. */
void func_02077e74(ImageObjNode *node)
{
    if (node == 0) {
        return;
    }
    if (node->unk_6c != 0) {
        ImageObj_ReleaseField68(node);
        node->unk_6c = 0;
        return;
    }
    ImageObj_Unk_077ea4(node);
}

/* Offsets the handle's pair by (128, 151 - node[0x30]) plus caller offsets.
 * Evidence: predicate BL at 02077e1c and arithmetic at 02077e58..02077e6c.
 * Requires a valid node; only type 2 nodes with +0x50 below 600 are updated. */
void func_02077e0c(ImageObjNode *node, int x, int y)
{
    int baseX;
    int baseY;
    if (ImageObj_Unk_077d68((s32 *)node) == 0) {
        return;
    }
    baseX = 128;
    switch (func_02095818()) {
    case 0:
        baseX = 128;
        baseY = 151;
        break;
    case 2:
        baseX = 128;
        baseY = 151;
        break;
    default:
        baseY = 151;
        break;
    }
    baseY -= node->unk_30;
    baseX += x;
    baseY += y;
    Unk065e88_SetPair04(node->unk_68, baseX, baseY);
}

extern u8 data_02145ab4[];
extern u8 data_02145ab8[];
void func_0205ad2c(void *descriptor);
/* Builds a zeroed 64-byte descriptor, applies the kind-specific data and
 * submits it. Evidence: byte-clear loop at 02077f48..02077f60 and BLs at
 * 02077f70/02077f78. The two data pointers are unused by 077a4c. */
void func_02077f30(int kind)
{
    u8 descriptor[64] = {0};
    ImageObj_Unk_077a4c(descriptor, kind, data_02145ab4, data_02145ab8);
    func_0205ad2c(descriptor);
}

/* Borrowed singleton layout; the three handles and trailing flags are established
 * by indexed loads at 020772a4 and stores at 02077398..020773a8. */
typedef struct ImageObjTable {
    u32 kind;
    u32 slots[3];
    u32 handle;
    u32 state;
    u32 auxiliary;
    struct {
        u32 unk_1c;
        void *name;
        u8 pad_24[12];
        u32 flag;
    } load;
    u8 sub[0x8c];
    u32 flag_c0;
    u32 flag_c4;
    u32 flag_c8;
} ImageObjTable;

/* Services deferred flags, waiting for all three slots before releasing +0xc0.
 * Evidence: flag loads and loop at 02077274..020772c8. Work must remain live. */
void func_0207726c(ImageObjTable *work)
{
    int i;
    if (work->flag_c4 != 0) {
        if (ImageObj_Unk_077228((ImageObjWork *)work) != 0) work->flag_c4 = 0;
    }
    if (work->flag_c0 != 0) {
        for (i = 0; i < 3; i++) {
            if (work->slots[i] != 0) return;
        }
        func_02061424((u32)work);
        work->flag_c0 = 0;
    }
    if (work->flag_c8 != 0) {
        if (ImageObj_Unk_0776d4() != 0) return;
        ImageObj_Release((ImageObjWork *)work);
        work->flag_c8 = 0;
    }
}

void Unk065e88_SetUnkFieldsc_10(u32 handle, int x, int y);
/* Stores the pair in slots zero and two; only live type-two display handles
 * are updated, using the offset path when eligible. Evidence: skips at
 * 02077764/02077794 and BLs through 020777cc. Requires a live slot table. */
void func_02077750(int x, int y)
{
    ImageObjNode *node;
    int i;
    for (i = 0; i < 3; i++) {
        if (i == 1) continue;
        node = (ImageObjNode *)ImageObj_Unk_0778e8(i);
        if (node == 0) continue;
        node->x = x;
        node->y = y;
        if (node->unk_68 == 0) continue;
        if (node->kind != 2) continue;
        if (ImageObj_Unk_077d68((s32 *)node)) {
            func_02077e0c(node, node->x, node->y);
        } else {
            ImageObj_Unk_077d98(node);
            Unk065e88_SetUnkFieldsc_10(node->unk_68, node->x, node->y);
        }
    }
}

extern u8 data_02145a04[];
u32 func_0205ba98(u32 size, u32 align, const void *name, u32 value);
void func_020a19b4(void *sub, int value);
/* Allocates singleton storage for kinds 1..5, then enables its sub-object.
 * Evidence: switch at 020773f8 and allocation arguments at 02077448..02077464. */
void func_020773dc(u32 kind)
{
    ImageObjTable *work = (ImageObjTable *)ImageObj_Get_data_0217231c();
    u32 size;
    if (work->handle != 0) return;
    size = 0;
    switch (kind) {
    case 0: return;
    case 1: size = 256; break;
    case 2: size = 256; break;
    case 3: size = 128; break;
    case 4: size = 256; break;
    case 5: size = 32; break;
    }
    work->handle = func_0205ba98(size << 8, 1024, data_02145a04, 336);
    func_020a19b4(work->sub, 1);
    work->kind = kind;
}

extern u8 data_02145a10[], data_02145a28[], data_02145a3c[];
/* Restarts a nonnull node in state nine, preserving its old state at +8.
 * Evidence: STMIB at 020774cc, descriptor relocations and stores through 77540. */
void func_020774b4(ImageObjNode *node, int value)
{
    if (node == 0) return;
    node->previous = node->state;
    node->state = 9;
    switch (node->kind) {
    case 0: node->unk_3c = 17; func_0205ad2c(data_02145a10); break;
    case 1: node->unk_3c = 15; func_0205ad2c(data_02145a28); break;
    case 2: node->unk_3c = 0; func_0205ad2c(data_02145a3c); break;
    }
    node->unk_40 = 1;
    node->unk_44 = 0;
    node->unk_50 = value;
    node->unk_54 = -1;
}

void func_02078730(ImageObjNode *node);
void func_020780f4(ImageObjNode *node);
u32 func_020611dc(void (*init)(void *), void (*tick)(void *),
                 void (*other)(void *), void (*release)(void *),
                 u32 size, u32 group, u32 zero, u32 one);
/* Allocates a 116-byte slot node, initializes it and starts state nine (ten
 * for slot one). Evidence: allocator stack words and stores at 02077910..7798c. */
u32 func_02077900(int slot, int value)
{
    ImageObjTable *work = (ImageObjTable *)ImageObj_Get_data_0217231c();
    ImageObjNode *node = (ImageObjNode *)func_020611dc(
        (void (*)(void *))func_020780f4, (void (*)(void *))func_02078730,
        (void (*)(void *))func_02078730, (void (*)(void *))ImageObj_Unk_079000,
        116, 3, 0, 1);
    if (node == 0) return 0;
    ImageObj_Unk_0779a0((u32 *)node, slot);
    func_020774b4(node, value);
    if (slot == 1) {
        work->state = 1;
        node->state = 10;
    }
    return (u32)node;
}

/* Creates the singleton only when absent, initializing the three slots and
 * observed control words. Evidence: allocation and stores at 02077330..773a8. */
void func_02077314(void)
{
    ImageObjTable *work;
    int i;
    if (*data_0217231c != 0) return;
    work = (ImageObjTable *)func_020611dc((void (*)(void *))func_0207726c,
        0, 0, (void (*)(void *))ImageObj_Unk_0772f8, 204, 3, 0, 1);
    if (work == 0) return;
    work->kind = 0;
    for (i = 0; i < 3; i++) work->slots[i] = 0;
    work->handle = 0;
    work->state = 0;
    work->auxiliary = 0;
    work->flag_c0 = 0;
    work->flag_c4 = 0;
    *data_0217231c = (u32)work;
}

/* Borrowed handle/resource prefixes; offsets follow 02077d08..02077d4c. */
typedef struct ImageObjDisplay { u32 handle; u8 pad_04[32]; u32 unk_24;
    u8 pad_28[8]; u32 unk_30; } ImageObjDisplay;
typedef struct ImageObjResource { u8 pad_00[396]; s16 *pair; } ImageObjResource;
ImageObjDisplay *func_020a22e0(void *sub, u32 id, int flag);
ImageObjResource *func_020a2250(void *sub, u32 id);
void func_0205c408(u32 handle, int value);
void func_0205c41c(u32 handle, int value);
void func_0205c6e0(u32 handle);
int func_02050074(int low, int high);
/* Creates the display for the node's low-16-bit ID, sets its parameters and
 * derives the vertical offset from resource halfword +10. Evidence: calls and
 * LDRSH at 02077cb8..02077d5c. Null nodes are accepted; singleton must be live. */
void func_02077ca0(ImageObjNode *node)
{
    ImageObjTable *work = (ImageObjTable *)ImageObj_Get_data_0217231c();
    if (node == 0) return;
    node->unk_68 = (u32)func_020a22e0(work->sub, (u16)node->unk_50, 1);
    func_0205c408(((ImageObjDisplay *)node->unk_68)->handle, 0);
    { int value = func_02050074(0, 4);
      func_0205c41c(((ImageObjDisplay *)node->unk_68)->handle, value << 2); }
    func_0205c6e0(((ImageObjDisplay *)node->unk_68)->handle);
    ((ImageObjDisplay *)node->unk_68)->unk_24 = node->unk_3c;
    if (func_02095818() == 0) {
        ((ImageObjDisplay *)node->unk_68)->unk_30 = 2;
    } else {
        ((ImageObjDisplay *)node->unk_68)->unk_30 = 4;
    }
    node->unk_30 = func_020a2250(work->sub, (u16)node->unk_50)->pair[5];
    func_02077e0c(node, 0, 0);
    ImageObj_Unk_0779f4(node);
}

void func_02057fd8(void);
void func_02057e18(int value);
void func_02058bf8(void *descriptor, u32 format, int x, int y,
                   int width, int height, int stride);
void func_020574d4(void);
u32 Unk02e000_GetAddr_data_02140ac8(void);
void func_02058f84(u32 handle, void *descriptor, u32 context);
/* Borrowed draw descriptor: bounds occupy words 9..12 (02078d60..02078d6c).
 * Other words are initialized by the provider before submission. */
typedef struct ImageObjDrawDescriptor {
    u32 prefix[9];
    int top, bottom, left, right;
    u32 tail;
} ImageObjDrawDescriptor;
/* Submits a nonempty rectangle and brackets it with the observed hardware
 * control writes (02078d74..02078d9c). The caller supplies valid dimensions. */
void func_02078ce0(u32 handle, int x, int y, int left, int top,
                   int right, int bottom, int width, int height, int stride)
{
    ImageObjDrawDescriptor descriptor;
    if (right - left <= 0) return;
    if (bottom - top <= 0) return;
    func_02058bf8(&descriptor, 0x20001, x, y, width, height, stride);
    descriptor.top = top;
    descriptor.bottom = bottom;
    descriptor.left = left;
    descriptor.right = right;
    func_020574d4();
    *(volatile u32 *)0x04000440 = 2;
    *(volatile u32 *)0x04000444 = 0;
    func_02058f84(handle, &descriptor, Unk02e000_GetAddr_data_02140ac8());
    *(volatile u32 *)0x04000448 = 1;
}

/* Splits a signed modulo-32 offset into two submitted rectangles. Evidence:
 * remainder and complementary widths at 02078f54..02078f60 and two BLs.
 * Multiplied widths retain the original signed multiply/divide rounding. */
void func_02078f34(int offset, int x, int y)
{
    int part, rest;
    func_02057fd8();
    func_02057e18(6);
    part = offset % 32;
    rest = 32 - part;
    func_02078ce0(1408, x, y, 4, part, 12, 32, 128, rest * 32 / 32, 16);
    func_02078ce0(1408, x, y + rest, 4, 0, 12, part, 128, part * 32 / 32, 16);
}

int func_02079350(void);
int func_02079358(void);
/* Selects node state (or the deferred state while nine/ten) and initializes
 * its observed motion/color words. Evidence: switch and stores 02077f98..780ec.
 * Null is accepted; state meanings are not established. */
void func_02077f8c(ImageObjNode *node, u32 state)
{
    if (node == 0) return;
    switch (node->state) {
    case 9: case 10: node->previous = state; break;
    default: node->state = state; break;
    }
    switch (state) {
    case 0: break;
    case 1:
        node->unk_14 = 256; node->unk_18 = 0; node->unk_1c = 256; node->unk_20 = 0;
        node->unk_34 = 22; node->unk_38 = 31; node->unk_4c = 10; break;
    case 7:
        node->unk_14 = 175; node->unk_18 = node->unk_20; node->unk_38 = 0;
        node->unk_1c = 160; node->unk_20 = 0; node->unk_34 = 2; break;
    case 3:
        node->unk_14 = 64; node->unk_18 = 32; node->unk_38 = 31;
        node->unk_4c = func_02079350(); node->tick = 0; break;
    case 5:
        node->unk_14 = 128; node->unk_18 = 151; node->unk_38 = 0;
        node->unk_34 = 2; node->unk_4c = 0; break;
    case 2:
        node->unk_1c = 256; node->unk_20 = 0; node->unk_34 = 22;
        node->unk_4c = 10; break;
    case 8: node->unk_1c = 175; node->unk_34 = 2; break;
    case 4: node->unk_4c = func_02079350(); break;
    case 6: node->unk_34 = 2; node->unk_4c = func_02079358(); break;
    }
}

/* Clips the moving modulo-96 strip to a 64-unit interval, submitting its
 * visible span. Evidence: signed remainder and three paths at 02078dd4..78f24. */
void func_02078db4(int offset, int x, int y)
{
    int position, region;
    func_02057fd8();
    func_02057e18(15);
    position = 96 - offset % 96;
    position = (u32)position - 16;
    if (position < 0) region = 0;
    else if (position < 48) region = 1;
    else if (position < 64) region = 2;
    else return;
    if (region == 1) {
        func_02078ce0(1536, x, y + position, 0, 0, 8, 16, 128, 16, 17);
        func_02057e18(31);
        return;
    }
    if (region == 0) {
        int clipped = -position;
        func_02078ce0(1536, x, y, 0, clipped, 8, 16, 128,
                       (16 - clipped) * 16 / 16, 17);
        return;
    }
    if (region == 2) {
        int visible = 64 - position;
        func_02078ce0(1536, x, position + y, 0, 0, 8, visible, 128,
                       visible * 16 / 16, 17);
    }
}

void func_02079044(void);

extern u8 data_02145aa4[], data_02145aac[], data_02145abc[];
u32 func_0205dcd4(void *descriptor, int flag);
u32 func_0205c2c4(void *descriptor);
u32 Unk065e88_Call_02065fc0(u32 resource, u32 companion, int a, int b);
void Unk065e88_SetUnkFieldsc_10(u32 handle, int x, int y);
void Unk065e88_SetUnkField24(u32 handle, int value);
void Unk065e88_SetUnkField30(u32 handle, int value);
/* Borrowed resource table: count and child array established by 02077b40..77b70. */
typedef struct ImageObjChildren { u32 unk_00; ImageObjDisplay **entries; u32 count; } ImageObjChildren;
/* Rebuilds a node's resource and companion from two zeroed descriptors, binds
 * each child to the singleton handle, and configures the display. Evidence:
 * zero loops and calls at 02077ac8..02077c24. Requires valid provider results. */
void func_02077ac8(ImageObjNode *node)
{
    ImageObjTable *work = (ImageObjTable *)ImageObj_Get_data_0217231c();
    ImageObjDisplay *display;
    u32 i;
    func_02077e74(node);
    {
        u8 first[64] = {0};
        func_02013c3c(first, data_02145aa4, node->unk_58);
        node->unk_60 = func_0205dcd4(first, 0);
        for (i = 0; i < ((ImageObjChildren *)node->unk_60)->count; i++) {
            ((ImageObjChildren *)node->unk_60)->entries[i]->unk_30 = work->handle;
        }
        u8 second[64] = {0};
        func_02013c3c(second, data_02145aac, node->unk_58);
        node->unk_64 = func_0205c2c4(second);
    }
    display = (ImageObjDisplay *)Unk065e88_Call_02065fc0(node->unk_60, node->unk_64, 1, 3);
    func_0205c408(display->handle, 0);
    func_0205c6e0(display->handle);
    Unk065e88_SetUnkFieldsc_10((u32)display, 0, 8);
    Unk065e88_SetUnkField24((u32)display, node->unk_3c);
    if (func_02095818() == 0) Unk065e88_SetUnkField30((u32)display, 2);
    else Unk065e88_SetUnkField30((u32)display, 4);
    node->unk_68 = (u32)display;
    Unk065e88_SetUnkField28((u32)display, 0);
}

void func_02078364(ImageObjNode *node);
void func_02079044(void);
/* Advances the node's timer, motion/color transition and deferred loading
 * states; completed transitions return to state zero. Evidence: switch table
 * and guarded stores at 02078100..02078354. Requires a live singleton. */
void func_020780f4(ImageObjNode *node)
{
    ImageObjTable *work = (ImageObjTable *)ImageObj_Get_data_0217231c();
    int done = 0;
    node->tick++;
    if (node->tick >= 65535) node->tick = 0;
    switch (node->state) {
    case 0: break;
    case 1:
        node->unk_4c--;
        if (node->unk_4c < 1) { node->unk_14 = node->unk_1c; done = 1; }
        break;
    case 2:
        node->unk_4c--;
        if (node->unk_4c < 1) { node->unk_14 = node->unk_1c; node->unk_40 = 0; done = 1; }
        break;
    case 7:
        node->unk_38 += node->unk_34;
        node->unk_14--;
        if (node->unk_38 >= 31) { node->unk_38 = 31; done = 1; }
        break;
    case 8:
        node->unk_38 -= node->unk_34;
        node->unk_14++;
        if (node->unk_38 <= 0) { node->unk_40 = 0; done = 1; }
        break;
    case 3:
        node->unk_4c--;
        if (node->unk_4c < 1) done = 1;
        break;
    case 4:
        node->unk_4c--;
        if (node->unk_4c < 1) {
            node->unk_14 = 400; node->unk_18 = 400;
            node->unk_40 = 0; done = 1;
        }
        break;
    case 5:
        { int duration = func_02079358();
          node->unk_38 = node->unk_4c * 31 / duration; }
        node->unk_4c++;
        if (node->unk_4c >= func_02079358()) {
            node->unk_4c = 0; node->unk_38 = 31; done = 1;
        }
        ImageObj_Unk_0779f4(node);
        break;
    case 6:
        { int duration = func_02079358();
          node->unk_38 = node->unk_4c * 31 / duration; }
        node->unk_4c--;
        if (node->unk_4c < 1) {
            node->unk_38 = 0; func_02077e74(node);
            node->unk_40 = 0; done = 1;
        }
        ImageObj_Unk_0779f4(node);
        break;
    case 9: func_02078364(node); break;
    case 10:
        func_02079044();
        if (ImageObj_Unk_079028() == 1) {
            if (work->auxiliary == 0) work->auxiliary = func_0205dcd4(data_02145abc, 1);
            node->state = 9;
        }
        break;
    }
    if (done == 1) node->state = 0;
}

int func_020523a8(void);
void func_02057e58(int a, int b, int c);
void func_02057eb8(int value);
void func_020572d8(void);
void func_02057524(u32 value);
void func_02057ddc(u32 color);
void func_02057df8(void);
void func_02058d04(u32 a, u32 b, u32 c, u32 d, float e, u32 f, u32 g, u32 h);
int Unk_InterpolateLinear(int from, int to, int frames, int frame);
void func_02078940(ImageObjNode *node);
/* Borrowed resource prefix used by the kind-two path: halfword +0x28 and +0x2a
 * are the dimensions subtracted from the node's centre coordinates. */
typedef struct ImageObjResourceSize {
    u8 pad_00[0x28];
    u16 width;
    u16 height;
} ImageObjResourceSize;
/* Draws the node according to its kind, using the singleton handle for the
 * resource. Guards at 02078730..020787a0 skip hidden or already-released nodes;
 * kind dispatch, colour scaling and the draw sequence follow 020787a0..0207893c. */
void func_02078730(ImageObjNode *node)
{
    ImageObjTable *work = (ImageObjTable *)ImageObj_Get_data_0217231c();
    if (func_02077a9c(node) == 1) return;
    if (node->unk_68 != 0 && node->kind == 2) return;
    if (func_020523a8() == 0) {
        if ((node->unk_40 & 1) == 0) return;
    } else {
        if ((node->unk_40 & 2) == 0) return;
    }
    if (node->unk_38 <= 0) return;
    func_02057e58(0, 50, 10);
    func_02057eb8(0);
    func_02057e18(31);
    if (node->unk_38 < 31) {
        int alpha = node->unk_38 * 255 / 31;
        func_02057ddc((alpha << 24) | (alpha << 16) | (alpha << 8));
    } else {
        func_02057ddc(0xffffffff);
    }
    func_02057524(4);
    switch (node->kind) {
    case 2:
        {
            u32 handle = work->handle;
            int x = node->unk_14 - ((u32)*(u16 *)(handle + 0x28) >> 1);
            int y = node->unk_18 - (u32)*(u16 *)(handle + 0x2a);
            x = x + node->x;
            y = y + node->y;
            func_02058d04(handle, 2, x, y, 1.0f, 0, node->unk_3c, 0);
        }
        break;
    case 0:
        {
            int y, x;
            x = node->unk_14;
            y = node->unk_18;
            switch (node->state) {
            case 1:
            case 2:
                {
                    int frame = 10 - node->unk_4c;
                    int delta = node->unk_1c - x;
                    if (delta < 0) x -= Unk_InterpolateLinear(0, -delta, 10, frame);
                    else x += Unk_InterpolateLinear(0, delta, 10, frame);
                }
                break;
            }
            func_02058d04(work->handle, 2, x + node->x, y + node->y,
                          1.0f, 0, node->unk_3c, 0);
        }
        break;
    case 1:
        func_02078940(node);
        break;
    }
    func_020572d8();
    if (node->unk_38 < 31) func_02057df8();
    func_02057eb8(0);
}

void Unk02e000_Unk_02e0cc(void);
void *func_0205ad9c(int id);
void func_0205ae60(void *work);
void *Unk05b82c_CreateNamedEntry(void *desc, int unused, const char *name);
void func_0205b9a0(void *object);
int Unk05ae50_Unk_05b388(void);
void Unk05ae50_Unk_05af2c(u32 id);
/* Copies the two ids held as the low/high words of the 64-bit value at
 * 0x0212e3c0 + 8, then advances the singleton state at +0x14 through its three
 * loading phases. Evidence: literals 0212e3c0, state dispatch and BLs at
 * 02079044..02079160. Requires a live singleton. The high word is assigned
 * first so the compiler emits the original pairwise load order; see DEC-023. */
void func_02079044(void)
{
    ImageObjTable *work = (ImageObjTable *)ImageObj_Get_data_0217231c();
    u32 ids[2];
    u32 *idList;
    int i;

    if (work->state == 0) return;
    u64 *idSource = (u64 *)0x0212e3c0;
    ids[1] = (u32)(idSource[1] >> 32);
    ids[0] = (u32)idSource[1];
    idList = ids;
    switch (work->state) {
    case 1:
        Unk02e000_Unk_02e0cc();
        for (i = 0; i < 2; i++) {
            void *object = func_0205ad9c(ids[i]);
            *(u32 *)((u8 *)object + 0x14) = 0;
            func_0205ae60(object);
        }
        work->state++;
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            u8 *desc = (u8 *)func_0205ad9c(idList[i]);
            void *entry = Unk05b82c_CreateNamedEntry(desc, *(int *)(desc + 0x10) + 12, 0);
            *(void **)(desc + 0x14) = entry;
            func_0205b9a0(entry);
        }
        work->state++;
        break;
    case 3:
        if (Unk05ae50_Unk_05b388() == 0) return;
        for (i = 0; i < 2; i++) Unk05ae50_Unk_05af2c(ids[i]);
        work->state++;
        break;
    case 0:
    case 4:
        break;
    }
}

extern u8 data_02145ad0[], data_02145ad8[], data_02145ae0[];
extern u8 data_02145ae8[], data_02145af0[], data_02145af8[];
extern u8 data_02145b00[], data_02145b08[], data_02145b10[];
extern u8 data_02145b18[], data_02145b20[];
void Unk05ae50_Unk_05afd8(u32 value);
int func_020513d4(void *descriptor);
void func_0205b398(u32 handle, void *work);
int func_0205b36c(void *work);
void Unk05ae50_Unk_05af3c(void *work);
int Unk0a163c_Thunk_020a208c(void *work);
/* Advances the resource-loading states recorded in signed halfword +0x44.
 * Evidence: state dispatch at 02078374 and provider calls through 02078700.
 * Requires a live singleton and valid provider-owned resource storage. */
void func_02078364(ImageObjNode *node)
{
    ImageObjTable *work = (ImageObjTable *)ImageObj_Get_data_0217231c();
    switch ((s16)node->unk_44) {
    case 0: {
        Unk05ae50_Unk_05afd8(24576);
        func_020773dc(work->kind);
        func_02077f30(node->kind);
        u8 descriptor[64] = {0};
        int direct = 0;
        func_02008848(node->unk_58, 0, 8);
        switch (node->kind) {
        case 0:
            func_02013c3c(node->unk_58, data_02145ad0, node->unk_50);
            ImageObj_Unk_077a4c(descriptor, node->kind, node->unk_58, data_02145ad8);
            if (!func_020513d4(descriptor)) {
                func_02013c3c(node->unk_58, data_02145ae0, 600);
                node->unk_54 = node->unk_50;
                node->unk_50 = 600;
            }
            break;
        case 1:
            func_02013c3c(node->unk_58, data_02145ae8, node->unk_50);
            ImageObj_Unk_077a4c(descriptor, node->kind, node->unk_58, data_02145af0);
            if (!func_020513d4(descriptor)) {
                func_02013c3c(node->unk_58, data_02145af8, 600);
                node->unk_54 = node->unk_50;
                node->unk_50 = 600;
            }
            break;
        case 2:
            func_02013c3c(node->unk_58, data_02145b00, node->unk_50);
            if (ImageObj_Unk_077d68((s32 *)node)) direct = 1;
            else {
                ImageObj_Unk_077a4c(descriptor, node->kind, node->unk_58, data_02145b08);
                if (!func_020513d4(descriptor)) {
                    func_02013c3c(node->unk_58, data_02145b10, 600);
                    node->unk_54 = node->unk_50;
                    node->unk_50 = 600;
                }
            }
            break;
        }
        if (direct) { node->unk_44 = 1; return; }
        work->load.name = node->unk_58;
        work->load.flag = 0;
        func_0205ae60(&work->load);
        func_0205b398(work->handle, &work->load);
        node->unk_44 = 99;
    }
    case 99: {
        if (!func_0205b36c(&work->load)) return;
        Unk05ae50_Unk_05afd8(98304);
        Unk05ae50_Unk_05af3c(&work->load);
        node->state = node->previous;
        if (work->flag_c4) { ImageObj_Unk_077554(node->kind); return; }
        node->unk_2c = ((ImageObjResourceSize *)work->handle)->width;
        ImageObj_Unk_07916c((ImageObjWork *)node);
        u8 descriptor[64] = {0};
        u8 name[16] = {0};
        func_02013c3c(name, data_02145b18, node->unk_58);
        ImageObj_Unk_077a4c(descriptor, node->kind, name, data_02145b20);
        if (!func_020513d4(descriptor)) return;
        func_02077f30(node->kind);
        func_02077ac8(node);
        break;
    }
    case 1:
        func_02077e74(node);
        node->unk_44 = (s16)node->unk_44 + 1;
        break;
    case 2:
        ImageObj_Unk_077c30(node);
        node->unk_44 = (s16)node->unk_44 + 1;
        break;
    case 3:
        if (!Unk0a163c_Thunk_020a208c(work->sub)) return;
        Unk05ae50_Unk_05afd8(98304);
        node->unk_6c = 1;
        node->state = node->previous;
        func_02077ca0(node);
        if (work->flag_c4) ImageObj_Unk_077554(node->kind);
        break;
    }
}
int func_02079350(void);
int func_02079300(int value);
void func_02058bb8(void *descriptor, u32 format, int x, int y,
                   float horizontal, float vertical, int order);
void func_020598ac(u32 handle, u32 index);
void func_02058fd0(u32 handle, u32 index, void *descriptor);
void func_0205de40(int mode, u32 handle, int index, int x, int y,
                   float scaleX, float scaleY, int angle, float alpha, int order);
extern const s16 data_0212629c[];
/* Draws kind-one nodes and their auxiliary layers, interpolating the reveal
 * width and opacity. Evidence: caller's kind dispatch at 02078914, descriptor
 * submission at 02078a28 and auxiliary draws through 02078cb4. Resources are
 * borrowed from the live singleton; timing comes from the node's tick. */
void func_02078940(ImageObjNode *object)
{
    /* Keep one unsigned working value across reveal, offset and angle phases.
     * Signed consumers convert explicitly; see DEC-539. */
    u32 frame;
    ImageObjNode *node = object;
    ImageObjTable *work = (ImageObjTable *)ImageObj_Get_data_0217231c();
    u32 handle = work->handle;
    frame = node->unk_4c;
    int width, height;

    ImageObjDrawDescriptor descriptor;
    if (node->state == 3) frame = func_02079350() - frame;
    func_02057fd8();
    int value = frame;
    if (node->state == 0) value = func_02079350();
    func_02057e18(func_02079300(value));
    float horizontal = 1.0f;
    float vertical = 1.0f;
    width = ((ImageObjResourceSize *)handle)->width;
    height = ((ImageObjResourceSize *)handle)->height;
    if (node->state != 0)
        horizontal = (float)Unk_InterpolateLinear(0, 100, func_02079350(), frame) / 100.0f;
    func_02058bb8(&descriptor, 0x400a8081, node->unk_14, node->unk_18,
                   horizontal, vertical, node->unk_3c);
    descriptor.prefix[7] = width;
    descriptor.prefix[8] = height;
    descriptor.top = 0;
    descriptor.bottom = height;
    descriptor.left = 0;
    descriptor.right = width;
    func_020598ac(handle, 0);
    func_020574d4();
    *(volatile u32 *)0x04000444 = 0;
    func_02058fd0(handle, 0, &descriptor);
    *(volatile u32 *)0x04000448 = 1;
    func_02057e18(31);
    func_02057fd8();
    if (work->auxiliary == 0) return;
    if (node->state == 0 && node->unk_48 == 1) return;
    {
        float scale = 1.0f;
        float alpha = 1.0f;
        int order = node->unk_3c + 1;
        width = ((ImageObjResourceSize *)handle)->width;
        if (node->state != 0)
            alpha = (float)Unk_InterpolateLinear(0, 100, func_02079350(), frame) / 100.0f;
        if (node->state == 0) {
            func_0205de40(2, work->auxiliary, 0, 0, 0, scale, scale, 0, alpha, order);
        } else {
            frame = (s16)((int)((u32)width >> 1) *
                (100 - Unk_InterpolateLinear(0, 100, func_02079350(), frame)) / 100);
            func_0205de40(2, work->auxiliary, 4, frame, 0, scale, scale, 0, alpha, order);
            func_0205de40(2, work->auxiliary, 5, -frame, 0, scale, scale, 0, alpha, order);
        }
        if (node->state == 0) {
            frame = (node->tick * 180 / 40) % 180;
            u16 angle = (u16)(((s64)((s32)frame << 12) * 0xb60b60b60bLL + 0x80000000000LL) >> 44);
            u32 opacity = ((data_0212629c[(angle >> 4) * 2] * 100) >> 12) & 255;
            func_0205de40(2, work->auxiliary, 1, 0, 0, scale, scale, 0,
                           (float)opacity / 100.0f, order + 1);
            func_02078db4(node->tick * 25 / 32, node->unk_14, node->unk_18);
            func_02078f34((65535 - node->tick) / 2, node->unk_14, node->unk_18);
            func_02078f34((65535 - node->tick) / 2, node->unk_14, node->unk_18 + 32);
        }
    }
}
