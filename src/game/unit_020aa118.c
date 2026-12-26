#include "game/unit_020aa118.h"

/*
 * src/game/unit_020aa118.c: matched functions (see docs). Bodies marked 'decompiler-derived' were
 * lifted from Ghidra output and cleaned; field meanings are not known yet.
 */
typedef unsigned int u32; typedef signed int s32; typedef unsigned short u16; typedef signed short s16;
typedef unsigned char u8; typedef signed char s8; typedef unsigned long long u64; typedef signed long long s64;
#define FIELD(T, p, off) (*(T *)((u8 *)(p) + (off)))


/* 0x90-byte list node allocated by Unk0aa118_Unk_0afb90; the first word
 * links to the next node; +4 holds an id and +0x84 holds kind/flags. */
typedef struct Unk0aa118Node {
    struct Unk0aa118Node *next;     /* +0x00 */
    u32 unk_0004;
    s32 unk_0008;
    s32 unk_000c;
    u8 pad_0010[0x54];
    s32 unk_0064;
    u8 pad_0068[8];
    s32 unk_0070;
    u8 pad_0074[4];
    s32 unk_0078;
    u32 unk_007c;
    u32 unk_0080;
    /* The low byte is a kind; upper bits are independent request flags.
     * Observed masks: 256 (bit 8) rejects an inactive request;
     * 1024 (10) marks provider states 1/3/4; 16384 (14) marks the +0x38
     * percentage adjustment; 131072 (17) marks stored slot/id metadata;
     * 524288 (19) marks absent recovery metadata; 2097152 (21) marks
     * recorded recovery metadata; 8388608 (23) marks provider state 2
     * for operations 6/7. These describe branches, not gameplay names. */
    union {
        u32 raw;
        struct { u32 kind : 8; u32 rest : 24; } bits;
    } flags;
    s32 unk_0088;
    u16 unk_008c;
    u16 unk_008e;
} Unk0aa118Node;

/* Object passed as first arg in this file; layout from observed accesses. */
typedef struct Unk0aa118Work {
    u8 pad_0000[0x4];
    s32 unk_0004;                   /* node count */
    u32 unk_0008;
    u16 unk_000c;
    u16 unk_000e;                   /* context halfword copied before processing */
    u8 *unk_0010;
    u8 *unk_0014;                   /* reverse table, borrowed */
    Unk0aa118Node *unk_0018;        /* list head */
    Unk0aa118Node *unk_001c;        /* list tail */
    u8 pad_0020[0x60];
    s32 unk_0080;                   /* provider-adjusted amount */
} Unk0aa118Work;

int Unk044904_Unk_04509c();
u8 *Unk0aa118_Unk_0af8d8(int a, u32 id, int c);

void Unk0aa118_Nop_0ae054(u32 *request);
u8 *Unk0aa118_Thunk_020af8d8(int a, u32 id, int c);
void Unk0aa118_Unk_0ab454(void);
int Unk0aa118_Unk_0ab4b8(void);

typedef struct Unk0aa118List {
    u32 item[0x20];             /* +0x00 */
    u32 pos;                    /* +0x80 */
    u32 count;                  /* +0x84 */
} Unk0aa118List;

/* Group storage that follows the list in the same outer object; the +0x308
 * count and +0x14 entry stride in func_020aa130 support this layout. */
typedef struct Unk0aa118GroupEntry {
    u8 pad_000[8];
    u32 flags;                  /* +0x08; bit 15 cleared by func_020aa130 */
    u8 pad_00c[8];
} Unk0aa118GroupEntry;

typedef struct Unk0aa118Group {
    Unk0aa118GroupEntry entry[32];  /* +0x000 */
    u32 count;                      /* +0x280 */
} Unk0aa118Group;

/* Outer object: Advance receives a pointer to its leading list. */
typedef struct Unk0aa118Groups {
    Unk0aa118List list;         /* +0x000 */
    Unk0aa118Group group[3];    /* +0x088 */
} Unk0aa118Groups;

void func_02013c68();
void func_020aa130(Unk0aa118Groups *p);

/* zero-fills the 0x814-byte structure at p */
void Unk0aa118_Clear814(void *p)
{
    func_02008848(p, 0, 0x814);
}

/* Orders borrowed item pointers by descending word +0x14, then ascending
 * word +0. The sorting callback passed at 0x020aa224 supports CompareItems. */
int Unk0aa118_CompareItems(u32 **a, u32 **b)
{
    if ((*b)[5] == (*a)[5]) {
        if ((*a)[0] == (*b)[0]) {
            return 0;
        }
        return (*a)[0] > (*b)[0] ? 1 : -1;
    }
    return (*b)[5] > (*a)[5] ? 1 : -1;
}

/* Sorts only the unconsumed entries; +0x80/+0x84 cursor/count accesses and
 * the CompareItems callback at 0x020aa224 support the SortRemaining name.
 * The caller must provide pos <= count <= 32. */
void Unk0aa118_SortRemaining(Unk0aa118List *l)
{
    func_02013c68(&l->item[l->pos], l->count - l->pos, 4, Unk0aa118_CompareItems);
}

/* returns the item at the list cursor, or 0 once the cursor is at/past the end */
u32 Unk0aa118_PeekItem(Unk0aa118List *l)
{
    if (l->pos >= l->count) {
        return 0;
    }
    return l->item[l->pos];
}

/* Advances the cursor, refreshes through func_020aa130, and clamps at count.
 * The +0x80 increment at 0x020aa264 supports Advance; returns 0 at the end. */
int Unk0aa118_Advance(Unk0aa118List *l)
{
    l->pos++;
    /* l is the leading member of a Unk0aa118Groups object */
    func_020aa130((Unk0aa118Groups *)l);
    if (l->pos >= l->count) {
        l->pos = l->count;
        return 0;
    }
    return 1;
}

void func_020aa4f4(u32 category, u32 excludedId, u8 *context, u32 filterId);
void func_020ae1e8(u32 *p);
extern u8 data_02176b18[];
u32 Unk044904_Get_data_0215ee98(void);
int func_020b081c();
int func_0204add4();
void func_0204a7b4();
extern u32 data_0214d2f4[];
extern u8 data_0214d398[];
int func_020152cc();
int func_020491b4();
int func_0205f2e4();
int func_0205f41c();
int func_0204fd18();
int func_0204fdac();
int func_0204fe18();
int Unk09974c_Unk_099d14();
extern u8 data_0214fef8[];
extern u32 data_0214d380[];
int func_0204fde0(int t);
u8 *Unk0aa118_FindRecord(u32 id);
int Unk0aa118_Unk_0af7cc(u32 i);
int Unk0aa118_Unk_0af7f8(u32 a, u32 b);
int Unk0aa118_Unk_0af824(u32 id);
u8 *Unk0aa118_Unk_0af8d8(int a, u32 id, int c);
typedef struct Unk0aa118Ptrs {
    u8 pad_00[0x64];
    u32 *e[10];
} Unk0aa118Ptrs;
/* Requests (2, 0, 0, 0), then passes the global work area to func_020ae1e8;
 * the callees' larger purpose is not established. No arguments are retained. */
void Unk0aa118_Unk_0ab34c(void)
{
    func_020aa4f4(2, 0, 0, 0);
    func_020ae1e8((u32 *)data_02176b18);
}

/* Empty callback: the request passed by func_020aa964 is intentionally unused. */
void Unk0aa118_Nop_0ae054(u32 *request) { }

/* forwards to `Unk0aa118_Unk_0af8d8` */
u8 *Unk0aa118_Thunk_020af8d8(int a, u32 id, int c) { return Unk0aa118_Unk_0af8d8(a, id, c); }

/* clears the +0x18 word of the object returned by Unk044904_Unk_04509c */
void Unk0aa118_Unk_0ab454(void)
{
  int value;
  value = Unk044904_Unk_04509c();
  *(u32 *)(value + 0x18) = 0;
}

/* Appends x to the Unk044904_Unk_04509c id array when absent; the array
 * holds at most 6 ids, with the count word at +0x18. */
void Unk0aa118_AddUniqueId(u32 x)
{
    u32 *t = (u32 *)Unk044904_Unk_04509c();
    s32 j;
    s32 n = t[6];
    if (n >= 6) {
        return;
    }
    for (j = 0; j < n; j++) {
        if (x == t[j]) {
            return;
        }
    }
    t[n] = x;
    t[6]++;
}

/* returns non-zero when the +0x18 word of the Unk044904_Unk_04509c object is set */
int Unk0aa118_Unk_0ab4b8(void)
{
  int value;
  value = Unk044904_Unk_04509c();
  return *(int *)(value + 0x18) != 0;
}

int func_02044ec4(int id);
int func_02049aec(int obj, int mask, int set);

/* looks up the record for id a and applies bit b (masked to 8 bits) with set=1 */
int func_020ab4d4(int a, int b)
{
    int v = func_02044ec4(a);
    return func_02049aec(v, (1 << b) & 255, 1);
}


int func_02008848();
int func_02052fe0();
/* Allocates and zeroes 0x94 bytes, then stores arg0 in the first word.
 * Returns the allocated work area; allocation failure is handled by the allocator. */
u32 * Unk0aa118_Unk_0afb64(u32 arg0)
{
  u32 *v1;
  v1 = (u32 *)func_02052fe0(0x94);
  func_02008848(v1,0,0x94);
  *v1 = arg0;
  return v1;
}


/* Returns borrowed table storage selected by the first two bytes of the
 * matching record; a missing id selects table (0, 0). */
int Unk0aa118_Unk_0af824(u32 id)
{
    u8 *v = Unk0aa118_FindRecord(id);
    if (v != 0) {
        return func_0204fde0(Unk0aa118_Unk_0af7f8(v[0], v[1]));
    }
    return func_0204fde0(Unk0aa118_Unk_0af7f8(0, 0));
}



/* Allocates and zeroes a 0x90-byte node, appends it to the +0x18/+0x1c
 * head/tail list, increments the +4 count and returns the node. */
Unk0aa118Node *Unk0aa118_Unk_0afb90(Unk0aa118Work *w)
{
  Unk0aa118Node *node;
  node = (Unk0aa118Node *)func_02052fe0(0x90);
  func_02008848(node,0,0x90);
  if (w->unk_0018 == 0) {
    w->unk_0018 = node;
  }
  else {
    w->unk_001c->next = node;
  }
  w->unk_001c = node;
  w->unk_0004 = w->unk_0004 + 1;
  return node;
}

int func_0204a0e8();
int func_0204a244();
int func_020b0310();
/* Returns 1 when mode == 3. Otherwise returns 0 for records whose
 * func_0204a244 kind is 2 and that pass func_0204a0e8(record, 400), and
 * forwards everything else to func_020b0310(a, b, record). */
u32 Unk0aa118_Unk_0ab4f4(u32 a, u32 b, u32 record, int mode)
{
  if (mode == 3) {
    return 1;
  }
  if (func_0204a244(record) == 2 && func_0204a0e8(record, 400) != 0) {
    return 0;
  }
  return func_020b0310(a, b, record);
}

int func_0204abd8();
int func_0204f108();
int func_0209fd64();
int func_020ab62c(Unk0aa118Node *node, u32 id, int index);
void Unk0aa118_Unk_0ab8f8(u32 p);
u8 *func_020af9f4(int category, u32 id, int reverse);
void func_020afbdc(Unk0aa118Work *w);
int Unk0afc28_Unk_0b0930(void *output, u32 id, int value, int kind);
int Unk0caea8_GetInRange();
/* Sets bit 3 at p+8 when global +0x40 bit 11 and query 2 are both set.
 * p must address writable work storage containing that word. */
void Unk0aa118_Unk_0ab8f8(u32 p)
{
    u32 v = FIELD(u32, Unk044904_Get_data_0215ee98(), 64);
    if (((v << 20) >> 31) == 0) {
        return;
    }
    if (func_020b081c(2) != 0) {
        FIELD(u32, p, 8) |= 8;
    }
}

/* Returns byte +58, +59, or +60 for id classifications 4, 1, or 5,
 * respectively; other classifications return zero. p must contain these bytes. */
u8 Unk0aa118_Unk_0ab930(u8 *p, u32 id)
{
    switch (func_0204add4(id)) {
    case 4:
        return p[58];
    case 1:
        return p[59];
    case 5:
        return p[60];
    }
    return 0;
}

/* Visits the ten global pointers at +0x64 and requests operation 2 for
 * non-null entries whose first word has a nonzero byte at bits 16..23. */
void Unk0aa118_Unk_0acb28(void)
{
    Unk0aa118Ptrs *g = (Unk0aa118Ptrs *)Unk044904_Get_data_0215ee98();
    int j;
    for (j = 0; j < 10; j++) {
        u32 *e = g->e[j];
        if (e != 0 && ((e[0] >> 16) & 0xff) != 0) {
            func_0204a7b4(e, 2);
        }
    }
}

/* Resolves the borrowed record, then builds one kind-4 node unless its
 * query-zero flag is set. Category 1/2 selects opposite tables; node and work
 * storage are temporary and released after processing. Evidence: calls and
 * +0x84 flag stores at 0x020acb74; the wider gameplay purpose is unknown. */
void Unk0aa118_Unk_0acb74(u32 id, u32 tableId, u32 recordId)
{
    u32 *record;
    Unk0aa118Work *w;
    u32 table;
    Unk0aa118Node *node;
    u32 category;
    record = (u32 *)func_02044ec4(recordId);
    if (func_0204abd8(record, 0) != 0) return;
    {
        int result = Unk0caea8_GetInRange(tableId);
        if (result != 0) func_0204f108(0, 32, result, 0);
    }
    w = (Unk0aa118Work *)Unk0aa118_Unk_0afb64(id);
    category = (id >> 16) & 255;
    if (category == 1) table = 2;
    else if (category == 2) table = 1;
    else table = 0;
    w->unk_0010 = func_020af9f4(table, tableId, 0);
    if (category == 1) table = 2;
    else if (category == 2) table = 1;
    else table = 0;
    w->unk_0014 = func_020af9f4(table, tableId, 1);
    w->unk_0008 |= 16;
    node = Unk0aa118_Unk_0afb90(w);
    node->flags.raw = (node->flags.raw & ~255) | 4;
    node->unk_0004 = record[0];
    Unk0afc28_Unk_0b0930((u8 *)node + 100, id, 0, 1);
    func_020ab62c(node, id, ~0U);
    node->flags.raw |= 4096;
    Unk0aa118_Unk_0ab8f8((u32)w);
    func_0209fd64(w);
    func_020afbdc(w);
}

/* Reads data_0214d2f4 with one-based i and a three-word group offset
 * for k == 2 or 3. The literal table access supports GetTableD2f4; the
 * caller must supply an index within the table. Other k values use group 0. */
u32 Unk0aa118_GetTableD2f4(int k, int i)
{
    int b = 0;
    switch (k) {
    case 1:
        break;
    case 2:
        b = 3;
        break;
    case 3:
        b = 6;
        break;
    }
    return data_0214d2f4[b + (i - 1)];
}

/* Searches 326 records of 34 bytes by comparing id with each record +2
 * through func_020152cc, supporting FindRecord. Returns borrowed
 * storage for the first match, or null when absent. */
u8 *Unk0aa118_FindRecord(u32 id)
{
    u8 *e = data_0214d398;
    u32 j;
    for (j = 0; j < 0x146; j++, e += 34) {
        if (func_020152cc(id, e + 2) == 0) {
            return e;
        }
    }
    return 0;
}

/* Resolves the table selected by i; an out-of-range unsigned index uses 0.
 * The returned handle is passed unchanged to the next table lookup. */
int Unk0aa118_Unk_0af7cc(u32 i)
{
    int t = func_020491b4(i);
    if (i >= (u32)func_0205f2e4(t)) {
        i = 0;
    }
    return func_0205f41c(t, i);
}

/* Resolves table a, then selects entry b, using entry 0 when b is out of range.
 * Both indices use the unsigned bounds observed in the original. */
int Unk0aa118_Unk_0af7f8(u32 a, u32 b)
{
    int t = Unk0aa118_Unk_0af7cc(a);
    if (b >= (u32)func_0204fd18(t)) {
        b = 0;
    }
    return func_0204fdac(t, b);
}

/* Returns one of two 412-byte regions in the table for id. a == 1 selects
 * the second region; any nonzero c reverses the selection. Storage is borrowed. */
u8 *Unk0aa118_Unk_0af8d8(int a, u32 id, int c)
{
    u8 *base = (u8 *)Unk0aa118_Unk_0af824(id);
    int k = 0;
    if (a == 1) {
        k = 1;
    }
    if (c != 0) {
        k = 1 - k;
    }
    return base + k * 412;
}

/* Looks up id through Unk09974c_Unk_099d14; returns 0 when absent or when
 * func_020152cc(e, data_0214fef8) reports a match failure, otherwise forwards
 * to Unk0aa118_Unk_0af8d8. */
u8 *Unk0aa118_Unk_0afa60(int a, u32 id, int c)
{
    u32 e = Unk09974c_Unk_099d14(id);
    if (e != 0) {
        if (func_020152cc(e, data_0214fef8) == 0) {
            return 0;
        }
        return Unk0aa118_Unk_0af8d8(a, e, c);
    }
    return 0;
}

/* Returns borrowed 22-byte entries from table (39, 0); byte 2 of x equal
 * to 1 selects the second half, using the unsigned entry count divided by 2. */
u8 *Unk0aa118_Unk_0afab0(u32 x)
{
    int t = Unk0aa118_Unk_0af7f8(39, 0);
    int k = 0;
    u8 *base = (u8 *)func_0204fde0(t);
    u32 n = func_0204fe18(t);
    if (((x >> 16) & 0xff) == 1) {
        k += n >> 1;
    }
    return base + k * 22;
}

/* Returns borrowed 22-byte entries from table (0, 0); byte 2 of x equal
 * to 1 selects the second half, using the unsigned entry count divided by 2. */
u8 *Unk0aa118_Unk_0afaf8(u32 x)
{
    int t = Unk0aa118_Unk_0af7f8(0, 0);
    int k = 0;
    u8 *base = (u8 *)func_0204fde0(t);
    u32 n = func_0204fe18(t);
    if (((x >> 16) & 0xff) == 1) {
        k += n >> 1;
    }
    return base + k * 22;
}

/* returns the table base for record id data_0214d380[i], or 0 for i == 0 */
int Unk0aa118_Unk_0afb40(int i)
{
    if (i == 0) {
        return 0;
    }
    return Unk0aa118_Unk_0af824(data_0214d380[i]);
}

/* Clears bit 15 of word +8 on every entry of the three 32-entry groups.
 * Group k starts at +0x88 + k*0x284; its count word follows the entries.
 * The +0x308 count and +0x14 entry stride support this layout. */
void func_020aa130(Unk0aa118Groups *p)
{
    int i;
    for (i = 0; i < 3; i++) {
        u32 count = p->group[i].count;
        Unk0aa118GroupEntry *e = p->group[i].entry;
        u32 j;
        for (j = 0; j < count; j++, e++) {
            e->flags &= ~0x8000;
        }
    }
}

/* Adds the borrowed entry pointer v to the list when absent, unless the
 * 32-entry list is full. The +0x84 count and capacity check at 0x020aa188
 * support this contract; returns 1 when added (or already present) and 0
 * when full. The pointer parameter matches the caller at 0x020efdf4. */
int func_020aa188(Unk0aa118List *l, void *v)
{
    u32 i;
    if (l->count >= 32) {
        return 0;
    }
    for (i = 0; i < l->count; i++) {
        if ((void *)l->item[i] == v) {
            return 1;
        }
    }
    l->item[l->count] = (u32)v;
    l->count++;
    Unk0aa118_SortRemaining(l);
    return 1;
}

void func_02053000(void *p);

/* Frees each node of the +0x18 list up to and including the +0x1c tail (or
 * until a null link), decrementing the +4 count, then frees the owner. */
void func_020afbdc(Unk0aa118Work *w)
{
    Unk0aa118Node *node = w->unk_0018;
    while (node != 0) {
        Unk0aa118Node *current = node;
        node = node->next;
        func_02053000(current);
        w->unk_0004--;
        if (current == w->unk_001c || node == 0) {
            break;
        }
    }
    func_02053000(w);
}

extern u8 data_0214d318[], data_0214fee4[], data_0214fef0[];
void func_0204f158(int a, int b, int c, int d);
void func_0204f0d4(void);
void func_0204f728(int a, u32 b, int c);
void func_0204f758(int a, u32 b);
u32 func_020cb1a0(u32 id);
u32 func_020cb21c(u32 id);
int func_020afe64(u32 count);
int Unk044904_Unk_045460(int mode);
int Unk044904_Unk_045010(void);
int Unk044904_Unk_04599c(int value);
void Unk09ee4c_Unk_09fd14(u32 id, u8 *table);
int Unk09974c_Unk_099bac(u32 id);
int Unk0caea8_Unk_0cb044(u32 id);

void func_020ae058(u32 id);

/* Rejects global bit 2 or a failed counter query, otherwise submits id.
 * A zero bypass increments the global 16-bit counter even when rejected. */
int func_020ae0d8(u32 id, int bypass, int unused)
{
    /* The shifts test bit 2 while retaining the original instruction sequence. */
    if ((((Unk0aa118Global *)Unk044904_Get_data_0215ee98())->unk_0040 << 29) >> 31) {
        func_0204f158(0, 32, 6, 0);
        return 0;
    }
    if (bypass == 0) {
        Unk0aa118Global *g = (Unk0aa118Global *)Unk044904_Get_data_0215ee98();
        int result = func_020afe64(g->unk_003a);
        g->unk_003a++;
        if (result == 0) {
            func_0204f158(0, 32, 5, 0);
            return 0;
        }
    }
    func_020ae058(id);
    return 1;
}

/* For category 1, submits the leading id with a global-state bypass;
 * other categories submit request 8 directly. p must contain its id word. */
void func_020ae16c(u32 *p)
{
    if (((p[0] >> 16) & 255) == 1) {
        int bypass;
        if (Unk044904_Unk_045460(1) != 0 &&
            ((Unk0aa118Global *)Unk044904_Get_data_0215ee98())->unk_0038 == 0) {
            bypass = 1;
        } else {
            bypass = 0;
        }
        func_020ae0d8(p[0], bypass, 0);
    } else {
        func_0204f158(0, 32, 8, 0);
        func_0204f728(0, p[0], 8);
    }
}

/* Builds and processes a temporary node list from eight-byte records.
 * The second word equal to UINT_MAX terminates the borrowed input array. */
void func_020ae1e8(u32 *p)
{
    Unk0aa118Work *w = (Unk0aa118Work *)Unk0aa118_Unk_0afb64(p[0]);
    w->unk_0010 = Unk0aa118_Unk_0af8d8(2, (u32)data_0214d318, 0);
    w->unk_0008 &= ~0x10;
    while (p[1] != ~0U) {
        Unk0aa118Node *node = Unk0aa118_Unk_0afb90(w);
        node->unk_0004 = p[0];
        p += 2;
        node->flags.raw = (node->flags.raw & ~0xff) | 2;
    }
    func_0209fd64(w);
    func_020afbdc(w);
}

/* Resolves a table using the category byte of p's id, processes it, then
 * chooses request 16 or fallback request 17 from the global query. */
void func_020ae270(u32 id, u32 *p)
{
    u8 *table = Unk0aa118_Thunk_020af8d8((p[0] >> 16) & 255, id, 0);
    Unk09ee4c_Unk_09fd14(p[0], table);
    func_0204f0d4();
    if (Unk044904_Unk_04599c(Unk044904_Unk_045010()) != 0) {
        func_0204f758(16, p[0]);
    } else {
        func_0204f158(0, 60, 17, 0);
    }
}

/* Returns a borrowed six-byte table entry for group 1..3 and one-based
 * index; other groups return the base, and a missing record returns null. */
u8 *func_020af85c(int group, int index)
{
    u8 *record = Unk0aa118_FindRecord((u32)data_0214fee4);
    if (record != 0) {
        u8 *base = (u8 *)func_0204fde0(Unk0aa118_Unk_0af7f8(record[0], record[1]));
        switch (group) {
        case 1: return base + (index - 1) * 6;
        case 2: return base + (index + 2) * 6;
        case 3: base += (index + 5) * 6; break;
        }
        return base;
    }
    return 0;
}

/* Tries two id resolvers in order, then returns borrowed table storage;
 * data_0214fef0 supplies the fallback id when both resolvers return zero. */
u8 *func_020af9f4(int category, u32 id, int reverse)
{
    u32 resolved = 0;
    u32 found = func_020cb1a0(id);
    if (found != 0) {
        resolved = found;
    } else {
        found = func_020cb21c(id);
        if (found != 0) {
            resolved = found;
        }
    }
    if (resolved != 0) {
        return Unk0aa118_Unk_0af8d8(category, resolved, reverse);
    }
    return Unk0aa118_Unk_0af8d8(category, (u32)data_0214fef0, reverse);
}

/* Dispatches kinds 5 and 6 through separate id resolvers to request 32.
 * The borrowed four-word record holds kind at +8 and id at +12. */
void func_020ab2c8(u32 *p)
{
    /* Empty cases preserve the original jump table's distinct return groups. */
    switch (p[2]) {
    case 0: break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 7:
    case 10: return;
    case 5: func_0204f108(0, 32, Unk09974c_Unk_099bac(p[3]), 0); break;
    case 6: func_0204f108(0, 32, Unk0caea8_Unk_0cb044(p[3]), 0); break;
    case 8: break;
    case 9: break;
    }
}

void func_020ae550(Unk0aa118Node *node, u8 *context, u32 id, u32 *entry);
u32 func_02050074(int low, int high);
int func_0204a7f4(u32 *record, int bit);
void func_020ac97c(u32 *record);
void func_02008904(u32 source, void *destination, u32 size);
extern u8 data_0213c420[];
int func_0204aa18(u32 *record);
void func_0204f188(int a, u32 id, int operation, u8 *table, int enabled);
void func_0204a780(u32 *record, int bit);
extern u8 data_0214d320[], data_0214d330[], data_02176b1c[];
int func_0204a9ec(u32 *record);
int func_0204a67c(u32 *record, int bit);
void func_0204a688(u32 *record, int bit);

/* Builds temporary nodes from borrowed eight-byte entries, terminated by
 * entry[1] == UINT_MAX; context halfword +0x20 selects both tables. */
void func_020ae978(u8 *context, u32 *source, u32 *entry)
{
    Unk0aa118Work *w = (Unk0aa118Work *)Unk0aa118_Unk_0afb64(source[0]);
    w->unk_0010 = Unk0aa118_Unk_0afa60((source[0] >> 16) & 255, FIELD(u16, context, 32), 0);
    w->unk_0014 = Unk0aa118_Unk_0afa60((source[0] >> 16) & 255, FIELD(u16, context, 32), 1);
    while (entry[1] != ~0U) {
        func_020ae550(Unk0aa118_Unk_0afb90(w), context, source[0], entry);
        entry += 2;
    }
    w->unk_000e = FIELD(u16, context, 32);
    func_0209fd64(w);
    func_020afbdc(w);
}

/* As above, with an explicit table id; inputs remain borrowed and the
 * temporary owner and all appended nodes are released after processing. */
void func_020aea20(u8 *context, u32 tableId, u32 *source, u32 *entry)
{
    Unk0aa118Work *w = (Unk0aa118Work *)Unk0aa118_Unk_0afb64(source[0]);
    w->unk_0010 = Unk0aa118_Unk_0af8d8((source[0] >> 16) & 255, tableId, 0);
    w->unk_0014 = Unk0aa118_Unk_0af8d8((source[0] >> 16) & 255, tableId, 1);
    while (entry[1] != ~0U) {
        func_020ae550(Unk0aa118_Unk_0afb90(w), context, source[0], entry);
        entry += 2;
    }
    w->unk_000e = FIELD(u16, context, 32);
    func_0209fd64(w);
    func_020afbdc(w);
}

/* Visits ten borrowed global records, dispatching kind 10 only when its
 * bit queries permit it and the unsigned random draw is at most 50. */
void func_020aca7c(void)
{
    Unk0aa118Ptrs *g = (Unk0aa118Ptrs *)Unk044904_Get_data_0215ee98();
    int i;
    for (i = 0; i < 10; i++) {
        u32 *record = g->e[i];
        if (record != 0 && func_0204a244(record) == 10 &&
            func_0204abd8(record, 0) == 0 && func_0204a7f4(record, 2) != 0 &&
            func_0204a7f4(record, 0) == 0 && func_02050074(0, 99) <= 50) {
            func_020ac97c(record);
        }
    }
}

/* Chooses a weighted bucket from data_0213c420 and copies 64 bytes from
 * resolved id 54 or 59 to caller storage, returning that storage. */
void *func_020aad08(void *destination, u32 unused, u32 *kind)
{
    u32 value = func_02050074(0, 99);
    u32 bucket = 3;
    u32 i;
    u8 *weight = data_0213c420;
    for (i = 0; i < 4; i++, weight++) {
        if (value < *weight) { bucket = i; break; }
        value -= *weight;
    }
    switch (bucket) {
    case 0: case 2:
        func_02008904(func_020cb1a0(54), destination, 64);
        if (bucket == 2) *kind = 3; else *kind = 1;
        break;
    case 1: case 3:
        func_02008904(func_020cb1a0(59), destination, 64);
        if (bucket == 3) *kind = 3; else *kind = 1;
        break;
    }
    return destination;
}

/* Submits request 11 for a replacement id or 13 for the existing id,
 * then marks the borrowed slot record with operation 13 when present. */
void func_020aeacc(u32 slot, u32 id, int alternate)
{
    u32 *record = ((Unk0aa118Ptrs *)Unk044904_Get_data_0215ee98())->e[slot];
    if (record == 0 || record[0] != id) {
        func_0204f158(0, 60, 11, func_0204aa18((u32 *)func_02044ec4(id)));
        func_0204f0d4();
        func_0204f188(0, id, 5, alternate ? data_0214d320 : data_0214d330, 1);
    } else {
        func_0204f158(0, 60, 13, func_0204aa18(record));
    }
    if (record != 0) func_0204a780(record, 13);
}

/* Selects table 12 or 28 from record halfword +0x1d8, then returns one
 * of two borrowed 412-byte regions. The fifth argument reverses selection. */
u8 *func_020af90c(u32 id, int category, int second, u32 operation, int reverse)
{
    u32 table = 12;
    u32 index;
    u8 *base;
    int region;
    if (FIELD(u16, func_02044ec4(id), 0x1d8) == 0) table = 28;
    index = 0;
    if (second == 1) index = 8;
    switch (operation) {
    case 0: case 1: break;
    case 2: index += 1; break;
    case 3: index += 2; break;
    case 4: index += 3; break;
    case 5: index += 4; break;
    case 6: index += 5; break;
    case 7: index += 6; break;
    case 8: index += 7; break;
    case 9: case 10: break;
    case 11: index += 4; break;
    }
    base = (u8 *)func_0204fde0(Unk0aa118_Unk_0af7f8(table, index));
    region = 0;
    if (category == 1) region = 1;
    if (reverse != 0) region = 1 - region;
    return base + region * 412;
}

/* Consumes record flags 16/17 for operations 8..15, returning 3 or 1;
 * operations 14/15 may also consume flag 15 when allow15 is nonzero. */
int func_020ab374(u32 *record, u32 operation, int allow15)
{
    switch (operation) {
    case 8: case 9:
        if (func_0204a67c(record, 16)) {
            func_0204a688(record, 16);
            return 3;
        }
        break;
    case 10: case 11: case 12: case 13:
        if (func_0204a67c(record, 17)) {
            func_0204a688(record, 17);
            return 3;
        }
        break;
    case 14: case 15:
        if (func_0204a67c(record, 17)) {
            func_0204a688(record, 17);
            return 1;
        }
        if (allow15 && func_0204a67c(record, 15)) {
            func_0204a688(record, 15);
            return 1;
        }
        break;
    }
    return 0;
}

/* Layouts inferred from the +0x36c base, 0x2e0 stride and eight-byte
 * output writes in func_020aa42c; all storage is externally owned. */
typedef struct Unk0aa118Slot { u8 bytes[0x2e0]; } Unk0aa118Slot;
typedef struct Unk0aa118Slots {
    u8 prefix[0x36c];
    Unk0aa118Slot slots[12];
} Unk0aa118Slots;
typedef struct Unk0aa118Output { u32 id; u32 value; } Unk0aa118Output;

/* Collects category-1 ids from the global leading record and twelve
 * 0x2e0-byte slots, filtering against borrowed context; writes a sentinel. */
void func_020aa42c(u8 *context, u32 excludedId)
{
    u8 *g;
    Unk0aa118Slot *slot;
    Unk0aa118Output *output;
    int count = 0;
    int i;
    g = (u8 *)Unk044904_Get_data_0215ee98();
    slot = ((Unk0aa118Slots *)g)->slots;
    output = (Unk0aa118Output *)data_02176b18;
    for (i = -1; i < 12; i++) {
        u32 *record = (u32 *)(g + 0x8c);
        if (i >= 0) record = (u32 *)&slot[i];
        if (((record[0] >> 16) & 255) != 1) continue;
        if (context != 0) {
            if ((FIELD(u32, context, 0x34) << 29) >> 31) {
                if (context[0x23] == 3 && record[0] == excludedId) continue;
            }
            if (func_0204a9ec(record) != 0 && context[0x23] != 3) continue;
        }
        output[count].id = record[0];
        output[count].value = 0;
        count++;
    }
    ((Unk0aa118Output *)data_02176b1c)[count].id = ~0U;
}

int Unk0cb0d0_Unk_0cb274(u8 *context);
int Unk09974c_IsKind1or14(u32 id);
void func_020ae2d8(Unk0aa118Node *node, u8 *context, u32 id, u32 *entry);
int func_020aefc4(u32 id, Unk0aa118Node *node, u8 *context);
int func_020cb2a8(u8 *context);
u32 func_020b0d48(u32 category, u32 id);
int func_0204aa98(u32 *record);
void func_0204f804(int a, u32 id, int slot, u32 value);

/* Builds temporary nodes from sentinel-terminated borrowed eight-byte entries,
 * setting node bit 13 and clearing bit 18 on a successful predicate. Context +0x20
 * supplies the work halfword; all temporary storage is freed after processing. */
void func_020ae888(u8 *context, u32 *source, u32 *entry)
{
    Unk0aa118Node *node;
    Unk0aa118Work *w = (Unk0aa118Work *)Unk0aa118_Unk_0afb64(source[0]);
    w->unk_0010 = Unk0aa118_Thunk_020af8d8((source[0] >> 16) & 255, (u32)context, 0);
    w->unk_0014 = Unk0aa118_Thunk_020af8d8((source[0] >> 16) & 255, (u32)context, 1);
    w->unk_0008 = (w->unk_0008 & ~16) | ((func_020cb2a8(context) & 1) << 4);
    while (entry[1] != ~0U) {
        node = Unk0aa118_Unk_0afb90(w);
        func_020ae2d8(node, context, source[0], entry);
        if (func_020aefc4(source[0], node, context)) {
            node->flags.raw = (node->flags.raw | 8192) & ~262144;
        }
        entry += 2;
    }
    w->unk_000c = FIELD(u16, context, 32);
    func_0209fd64(w);
    func_020afbdc(w);
}

/* Collects ids from ten borrowed global slots, optionally restricting category
 * and applying the two context filters. Output is eight-byte (id,0) records
 * in data_02176b18 followed by a UINT_MAX second-word sentinel. */
void func_020aa4f4(u32 category, u32 excludedId, u8 *context, u32 filterId)
{
    int count = 0;
    int i;
    u32 *record;
    Unk0aa118Ptrs *g = (Unk0aa118Ptrs *)Unk044904_Get_data_0215ee98();
    for (i = 0; i < 10; i++) {
        u32 id, kind;
        record = g->e[i];
        if (!record) continue;
        id = record[0];
        kind = (id >> 16) & 255;
        if (!kind) continue;
        if (category != 0 && category != kind) continue;
        if (context != 0) {
            if (((FIELD(u32, context, 52) << 29) >> 31) != 0 && context[35] == 3 && id == excludedId) continue;
            if (func_0204a9ec(record) != 0 && Unk0cb0d0_Unk_0cb274(context) == 0) continue;
        }
        if (filterId != 0) {
            if (func_0204a9ec(record) != 0 && Unk09974c_IsKind1or14(filterId) == 0) continue;
        }
        ((u32 (*)[2])data_02176b18)[count][0] = record[0];
        ((u32 (*)[2])data_02176b18)[count][1] = 0;
        count++;
    }
    ((u32 (*)[2])data_02176b1c)[count][0] = ~0U;
}

/* Chooses one of seven unsigned random outcomes: copies 64 bytes from table
 * 106/124/129 and writes kind 1/3, or builds and processes a filtered list
 * with resolved id 57 and returns null. Destination and kind are caller-owned. */
u8 *func_020aabf4(u8 *destination, u32 *source, u32 *kind)
{
    u32 choice = func_02050074(0, 6);
    switch (choice) {
    case 0: case 2:
        func_02008904(func_020cb1a0(106), destination, 64);
        if (choice == 0) *kind = 3; else *kind = 1;
        break;
    case 1: {
        u32 id = Unk09974c_Unk_099d14(57);
        func_020aa4f4((source[0] >> 16) & 255, source[0], 0, id);
        func_020aea20((u8 *)id, (u32)destination, source, (u32 *)data_02176b18);
        return 0;
    }
    case 3: case 4:
        func_02008904(func_020cb1a0(124), destination, 64);
        if (choice == 3) *kind = 3; else *kind = 1;
        break;
    case 5: case 6:
        func_02008904(func_020cb1a0(129), destination, 64);
        if (choice == 5) *kind = 3; else *kind = 1;
        break;
    }
    return destination;
}

/* Updates the caller's five-word request according to the resolved record kind;
 * missing/rejected records return -1. Kind 8 uses an unsigned draw (0..99),
 * and kinds 5/11 resolve the replacement id through the existing provider. */
int func_020aa2f0(u32 *request)
{
    u32 id = request[0];
    u32 *record = (u32 *)func_02044ec4(id);
    u32 kind;
    if (!record) return -1;
    kind = func_0204a244(record);
    if (kind == 0) return 1;
    switch (kind) {
    case 0: break;
    case 1: return -1;
    case 7: return -1;
    case 2: return -1;
    case 8: {
        u32 random = func_02050074(0, 99);
        if (random < 25) return -1;
        if (random < 50) {
            if (((record[0] >> 16) & 255) == 1 && FIELD(u16, record, 0x1d8) != 0) {
                request[1] = id;
                request[2] = 3;
                request[3] = -1;
                request[4] = -1;
                return 1;
            }
            return -1;
        }
        break;
    }
    case 5:
        request[1] = func_020b0d48((id >> 16) & 255, id);
        request[2] = 10;
        return 1;
    case 11:
        request[1] = func_020b0d48(0, id);
        request[2] = 10;
        return 1;
    }
    return 1;
}

/* Handles category-1 replacement requests using the caller's slot/value words.
 * Existing global slot storage is borrowed; submission and operation-13 marking
 * go through the original providers. Negative slots mean no current record;
 * nonnegative slots must be valid. */
void func_020aeb90(u32 *request)
{
    u32 *record;
    u32 *current;
    u32 id;
    if (((request[0] >> 16) & 255) != 1) return;
    record = (u32 *)func_02044ec4(request[0]);
    if (FIELD(u16, record, 0x1d8) == 0) {
        u16 value = request[4];
        int slot = request[3];
        id = ((u32)value << 16) >> 16 | 0x10000;
        current = 0;
        if (slot >= 0) current = ((Unk0aa118Ptrs *)Unk044904_Get_data_0215ee98())->e[slot];
        if (current && func_0204aa98(current) == 7) {
            func_0204f158(0, 60, 19, func_0204aa18((u32 *)func_02044ec4(id)));
            return;
        }
        if (current == 0 || current[0] != id) {
            if (Unk044904_Unk_044f4c(id) >= 0) {
                func_0204f158(0, 60, 18, func_0204aa18((u32 *)func_02044ec4(id)));
                return;
            }
        }
        func_0204f804(0, request[0], slot, request[4]);
        func_020aeacc(slot, id, 0);
        return;
    }
    func_0204f804(0, request[0], -1, -1);
    func_0204f158(0, 60, 13, func_0204aa18(record));
    func_0204a780(record, 13);
}

int func_020ad30c(Unk0aa118Node *node, u8 *context, u32 id, u32 *entry);

/* Builds opposite-category temporary nodes from borrowed eight-byte entries.
 * The second word UINT_MAX terminates the input; context +0x20 supplies the
 * work halfword. Provider processing finishes before the work is released. */
void func_020ad5f8(u8 *context, u32 *source, u32 *entry)
{
    Unk0aa118Work *w = (Unk0aa118Work *)Unk0aa118_Unk_0afb64(source[0]);
    u32 category = (source[0] >> 16) & 255;
    int count;
    u32 *cursor;
    if (category == 1) category = 2;
    else if (category == 2) category = 1;
    else category = 0;
    w->unk_0010 = Unk0aa118_Thunk_020af8d8(category, (u32)context, 0);
    category = (source[0] >> 16) & 255;
    if (category == 1) category = 2;
    else if (category == 2) category = 1;
    else category = 0;
    w->unk_0014 = Unk0aa118_Thunk_020af8d8(category, (u32)context, 1);
    w->unk_0008 = (w->unk_0008 & ~16) | ((func_020cb2a8(context) & 1) << 4);
    count = 0;
    for (cursor = entry; cursor[1] != ~0U; cursor += 2) count++;
    if (count >= 2) w->unk_0008 = (w->unk_0008 & ~1) | 1;
    while (entry[1] != ~0U) {
        Unk0aa118Node *node = Unk0aa118_Unk_0afb90(w);
        if (func_020ad30c(node, context, source[0], entry)) node->flags.raw |= 4096;
        entry += 2;
    }
    w->unk_000c = FIELD(u16, context, 32);
    Unk0aa118_Unk_0ab8f8((u32)w);
    func_0209fd64(w);
    func_020afbdc(w);
}

/* Builds kind-4 nodes for distinct records and marks identical ids with the
 * original kind-1 flags. Entries are borrowed and terminated by word 1 == -1;
 * all allocated work and nodes are released after provider processing. */
int func_020ad750(u8 *context, u32 *source, u32 *entry)
{
    Unk0aa118Work *w = (Unk0aa118Work *)Unk0aa118_Unk_0afb64(source[0]);
    u32 category = (source[0] >> 16) & 255;
    if (category == 1) category = 2;
    else if (category == 2) category = 1;
    else category = 0;
    w->unk_0010 = Unk0aa118_Thunk_020af8d8(category, (u32)context, 0);
    category = (source[0] >> 16) & 255;
    if (category == 1) category = 2;
    else if (category == 2) category = 1;
    else category = 0;
    w->unk_0014 = Unk0aa118_Thunk_020af8d8(category, (u32)context, 1);
    w->unk_0008 = (w->unk_0008 & ~16) | ((func_020cb2a8(context) & 1) << 4);
    while (entry[1] != ~0U) {
        Unk0aa118Node *node = Unk0aa118_Unk_0afb90(w);
        u32 *record = (u32 *)func_02044ec4(source[0]);
        u32 *target = (u32 *)func_02044ec4(entry[0]);
        if (func_0204abd8(target, 0)) node->flags.raw &= ~255;
        else if (record[0] == target[0]) {
            node->flags.raw = (node->flags.raw & ~255) | 1;
            node->flags.raw |= 256;
            node->flags.raw |= 0x1000000;
        } else {
            node->flags.raw = (node->flags.raw & ~255) | 4;
            FIELD(u32, node, 128) = 18;
            node->unk_0004 = target[0];
            node->flags.raw |= 4096;
            Unk0afc28_Unk_0b0930((u8 *)node + 100, source[0], context[45], context[43]);
            func_020ab62c(node, source[0], -1);
        }
        entry += 2;
    }
    w->unk_000c = FIELD(u16, context, 32);
    Unk0aa118_Unk_0ab8f8((u32)w);
    func_0209fd64(w);
    func_020afbdc(w);
    return 1;
}

/* Original delinked collector; see the M1-T1083 hard list. */
void func_020aa5f4(u8 *context, u32 category, u32 draws, int repeats);

u32 func_020aa298(u32 id, int flag);
/* Dispatches borrowed requests to single-id, category or random-id collectors.
 * Mode 6 chooses an inclusive count range, using context +0x24 nibbles when
 * present. The original switch and collector calls establish this contract. */
void func_020aa76c(u32 *request, u8 *context, u32 mode, int low, int high)
{
    u32 category;
    switch (mode) {
    case 0: case 2: case 7: {
        int flag = 0;
        int adjust = 0;
        if (context) {
            switch (context[35]) {
            case 0: case 1: case 2: case 3: case 4:
                adjust = 1;
                if (Unk0cb0d0_Unk_0cb274(context)) flag = 1;
                break;
            }
        } else if (request[2] == 1 || request[2] == 7 || request[2] == 10) adjust = 1;
        if (adjust) {
            u32 id = func_020aa298(request[1], flag);
            if (id != request[1]) request[1] = id;
        }
        ((u32 *)data_02176b18)[0] = request[1];
        ((u32 *)data_02176b18)[1] = 0;
        ((u32 *)data_02176b18)[3] = ~0U;
        break;
    }
    case 4:
        ((u32 *)data_02176b18)[0] = request[0];
        ((u32 *)data_02176b18)[1] = 0;
        ((u32 *)data_02176b18)[3] = ~0U;
        break;
    case 1: case 3: case 5: case 6: case 8:
        category = 0;
        if (request[2] == 10) category = (request[1] >> 16) & 255;
        else if (mode == 1 || mode == 6) {
            category = (request[0] >> 16) & 255;
            if (category == 1) category = 2;
            else if (category == 2) category = 1;
            else category = 0;
        } else if (mode == 3) category = (request[0] >> 16) & 255;
        if (mode == 6) {
            if (context) {
                low = (FIELD(u32, context, 36) << 11) >> 28;
                high = (FIELD(u32, context, 36) << 7) >> 28;
            }
            if (high != low) {
                if (high < low) {
                    int tmp = low;
                    low = high;
                    high = tmp;
                }
                low += func_02050074(0, high - low);
            }
            func_020aa5f4(context, category, low, 1);
        } else if (mode == 8) func_020aa42c(context, request[0]);
        else func_020aa4f4(category, request[0], context, 0);
        break;
    }
}

u32 func_020b1144(u32 category);
void func_020ab97c(Unk0aa118Work *w, Unk0aa118Node *node, u8 *context, u32 id, u32 *entry, int mode);
int Unk0b0b5c_Unk_0b0c30(u32 *record, int value);
int func_0204ab58(u32 *record, int value);
void func_020acc9c(u32 *source, u32 *entry);

void func_0204f0d4(void);
void func_020aceac(u32 *request, u32 *entries);
/* Dispatches pending +0x292 record counts after clearing global collection
 * state. Mode-nine records consume one count; mode-eight records build a
 * temporary count-sized entry list, submit it, and clear the count. */
void func_020acc9c(u32 *source, u32 *entry)
{
    u32 request[6];
    u32 *record;
    func_020aca7c();
    Unk0aa118_Unk_0acb28();
    record = (u32 *)func_02044ec4(source[0]);
    if (func_0204a7f4(record, 8)) return;
    while (entry[1] != ~0U) {
        u32 *target = (u32 *)func_02044ec4(entry[0]);
        if (!func_0204abd8(target, 0)) {
            if (func_0204abd8(record, 0)) return;
            switch (func_0204aa98(target)) {
            case 1: case 2: case 5: case 7: goto next_acc9c;
            }
            if (FIELD(u16, target, 0x292)) {
                if (func_0204a7f4(target, 9)) {
                    FIELD(u16, target, 0x292)--;
                    func_0204f0d4();
                    Unk0aa118_Unk_0acb74(target[0], FIELD(u16, target, 0x290), source[0]);
                } else if (func_0204a7f4(target, 8)) {
                    int i;
                    func_0204f0d4();
                    {
                        int result = Unk0caea8_GetInRange(FIELD(u16, target, 0x290));
                        if (result) func_0204f108(0, 32, result, 0);
                    }
                    {
                        u32 entries[FIELD(u16, target, 0x292) + 1][2];
                        request[0] = target[0];
                        request[1] = source[0];
                        request[2] = 1;
                        for (i = 0; i < FIELD(u16, target, 0x292); i++) {
                            entries[i][0] = source[0];
                            if (FIELD(u16, target, 0x290) == 392) entries[i][1] = 2;
                            else entries[i][1] = 0;
                        }
                        entries[FIELD(u16, target, 0x292)][1] = ~0U;
                        func_020aceac(request, &entries[0][0]);
                        FIELD(u16, target, 0x292) = 0;
                    }
                }
            }
        }
next_acc9c:
        entry += 2;
    }
}

/* Borrowed entry copies keep the original eight-byte load/store contract. */
typedef struct Unk0aa118Pair {
    u32 id;
    u32 kind;
} Unk0aa118Pair;

/* Builds mode-six nodes, replacing queried ids through the category provider
 * only for entry kind 1. Context and entries are borrowed; temporary work is
 * processed and released before the follow-up source/entry dispatch. */
void func_020ad108(u8 *context, u32 *source, u32 *entry)
{
    Unk0aa118Work *w = (Unk0aa118Work *)Unk0aa118_Unk_0afb64(source[0]);
    u32 category = (source[0] >> 16) & 255;
    int count;
    u32 *cursor;
    if (category == 1) category = 2;
    else if (category == 2) category = 1;
    else category = 0;
    w->unk_0010 = Unk0aa118_Thunk_020af8d8(category, (u32)context, 0);
    category = (source[0] >> 16) & 255;
    if (category == 1) category = 2;
    else if (category == 2) category = 1;
    else category = 0;
    w->unk_0014 = Unk0aa118_Thunk_020af8d8(category, (u32)context, 1);
    w->unk_0008 = (w->unk_0008 & ~16) | ((func_020cb2a8(context) & 1) << 4);
    count = 0;
    for (cursor = entry; cursor[1] != ~0U; cursor += 2) count++;
    if (count >= 2) w->unk_0008 = (w->unk_0008 & ~1) | 1;
    cursor = entry;
    while (cursor[1] != ~0U) {
        Unk0aa118Pair pair;
        u32 *record;
        pair = *(Unk0aa118Pair *)cursor;
        record = (u32 *)func_02044ec4(pair.id);
        if (func_0204abd8(record, 0)) {
            u32 id = 0;
            if (pair.kind == 1) id = func_020b1144((record[0] >> 16) & 255);
            if (!((id >> 16) & 255)) { cursor += 2; continue; }
            pair.id = id;
        }
        {
            Unk0aa118Node *node = Unk0aa118_Unk_0afb90(w);
            func_020ab97c(w, node, context, source[0], (u32 *)&pair, 6);
        }
        cursor += 2;
    }
    w->unk_000c = FIELD(u16, context, 32);
    if ((w->unk_0008 << 30) >> 31) {
        u32 *record = (u32 *)func_02044ec4(source[0]);
        FIELD(s32, w, 128) = Unk0b0b5c_Unk_0b0c30(record, FIELD(s32, w, 128));
        func_0204ab58(record, -FIELD(s32, w, 128));
    }
    Unk0aa118_Unk_0ab8f8((u32)w);
    func_0209fd64(w);
    func_020afbdc(w);
    func_020acc9c(source, entry);
}

/* Borrowed context prefix: packed requests at +0x32 and percentage at +0x3d
 * are established by the loads in func_020ae2d8. */
typedef struct Unk0aa118Context {
    u8 pad_0000[0x20];
    u16 unk_0020;
    u8 unk_0022;
    u8 unk_0023;
    union {
        u32 raw;
        struct { u16 low; u16 high; } half;
    } unk_0024;
    u8 unk_0028;
    u8 unk_0029;
    struct { u8 request : 7; u8 rest : 1; } unk_002a;
    u8 unk_002b;
    u8 unk_002c;
    u8 unk_002d;
    u8 pad_002e[4];
    union {
        u16 raw;
        struct { u16 amount : 12; u16 request : 4; } bits;
    } unk_0032;
    /* See DEC-552: the 1-bit f2/f3 fields are required for the original
     * lsl/lsr extraction and register pairing. */
    union {
        u32 raw;
        struct { u32 reserved : 2; u32 f2 : 1; u32 f3 : 1; u32 rest : 28; } bits;
    } unk_0034;
    u8 unk_0038;
    u8 pad_0039[4];
    u8 unk_003d;
} Unk0aa118Context;

/* Borrowed record providers: index zero supplies the amount base; the
 * arithmetic helpers return signed amounts without transferring storage. */
int func_02049f24(u32 *record, int index);
int func_02049d80(u32 *record, int index);
int func_02049fb4(u32 *record, int index);
int func_020b0b5c(u32 request, int value, int first, int second, int third);
int func_020b0bd4(u32 percent, int value, int modifier);
void func_0204aa64(u32 *record, int value);

/* Configures a kind-six node using borrowed source/target records. Evidence:
 * 0x020ae2d8 clears queried sources, tests the context's packed request,
 * consumes matching target state and records the provider-adjusted amount. */
void func_020ae2d8(Unk0aa118Node *node, u8 *context, u32 id, u32 *entry)
{
    u32 *source = (u32 *)func_02044ec4(id);
    u32 *target = (u32 *)func_02044ec4(entry[0]);
    Unk0aa118Context *ctx = (Unk0aa118Context *)context;
    if (func_0204abd8(source, 0)) {
        node->flags.raw &= ~255;
        return;
    }
    node->flags.raw = (node->flags.raw & ~255) | 6;
    node->unk_0004 = target[0];
    if (func_0204abd8(target, 0)) {
        if (!Unk0cb0d0_Unk_0cb274(context)) {
            node->flags.raw |= 256;
            return;
        }
    } else if (((u32)ctx->unk_0032.raw << 16) >> 28 == 1) {
        node->flags.raw |= 256;
        return;
    }
    if (((u32)ctx->unk_0032.raw << 16) >> 28) {
        int state = func_0204aa98(target);
        if (state) {
            u32 request = ((u32)ctx->unk_0032.raw << 16) >> 28;
            int apply = 0;
            switch (request) {
            case 12: if (state != 1) apply = 1; break;
            case 13: if (state == 2 || state == 8) apply = 1; break;
            case 14: apply = 1; break;
            default: if (request == state) apply = 1; break;
            }
            if (apply) {
                node->unk_0064 = state;
                func_0204aa64(target, 1);
            }
        }
    }
    if ((ctx->unk_0032.bits.amount || ctx->unk_003d) && func_0204aa98(target) != 7) {
        int amount = 0;
        if (ctx->unk_0032.bits.amount) {
            int value = func_02049f24(target, 0);
            int first = func_02049d80(source, 2);
            int second = func_02049d80(source, 4);
            int third = func_02049fb4(source, 19);
            amount = func_020b0b5c(ctx->unk_0032.bits.amount, value, first, second, third);
        } else if (ctx->unk_003d) {
            int value = func_02049f24(target, 0);
            int modifier = func_02049fb4(source, 19);
            amount = func_020b0bd4(ctx->unk_003d, value, modifier);
        }
        amount = Unk0b0b5c_Unk_0b0c30(target, amount);
        node->unk_0008 = 1;
        node->unk_000c = amount;
        func_0204ab58(target, -amount);
    }
    if (!node->unk_0008 && !node->unk_0064) node->flags.raw |= 256;
}

int func_0204a160(u32 *record, int mode);
u32 func_0204a1e8(u32 *record, int mode);

/* Builds opposite-category request nodes from borrowed sentinel-terminated
 * entries. Evidence: 0x020aceac selects tables with the record's two mode
 * queries, replaces queried targets, then processes and releases the work. */
void func_020aceac(u32 *request, u32 *entries)
{
    Unk0aa118Work *w = (Unk0aa118Work *)Unk0aa118_Unk_0afb64(request[0]);
    u32 *record = (u32 *)func_02044ec4(request[0]);
    int mode = request[2] == 7;
    u32 category = (request[0] >> 16) & 255;
    int second;
    u32 operation;
    u32 *cursor;
    int count;
    if (category == 1) category = 2;
    else if (category == 2) category = 1;
    else category = 0;
    second = func_0204a160(record, mode);
    operation = func_0204a1e8(record, mode);
    w->unk_0010 = func_020af90c(request[0], category, second, operation, 0);
    category = (request[0] >> 16) & 255;
    if (category == 1) category = 2;
    else if (category == 2) category = 1;
    else category = 0;
    second = func_0204a160(record, mode);
    operation = func_0204a1e8(record, mode);
    w->unk_0014 = func_020af90c(request[0], category, second, operation, 1);
    w->unk_0008 |= 16;
    count = 0;
    for (cursor = entries; cursor[1] != ~0U; cursor += 2) count++;
    if (count >= 2) w->unk_0008 = (w->unk_0008 & ~1) | 1;
    cursor = entries;
    while (cursor[1] != ~0U) {
        Unk0aa118Pair pair;
        u32 *target;
        pair = *(Unk0aa118Pair *)cursor;
        target = (u32 *)func_02044ec4(pair.id);
        if (func_0204abd8(target, 0)) {
            u32 id = 0;
            if (pair.kind == 1) id = func_020b1144((target[0] >> 16) & 255);
            if (!((id >> 16) & 255)) { cursor += 2; continue; }
            pair.id = id;
        }
        {
            Unk0aa118Node *node = Unk0aa118_Unk_0afb90(w);
            func_020ab97c(w, node, 0, request[0], (u32 *)&pair, request[2]);
        }
        cursor += 2;
    }
    if ((w->unk_0008 << 30) >> 31) {
        w->unk_0080 = Unk0b0b5c_Unk_0b0c30(record, w->unk_0080);
        func_0204ab58(record, -w->unk_0080);
    }
    Unk0aa118_Unk_0ab8f8((u32)w);
    func_0209fd64(w);
    func_020afbdc(w);
    func_020acc9c(request, entries);
}

int Unk044904_Unk_044f4c(u32 id);

/* Creates kind-six slot requests, then reports rejected or accepted entries.
 * Evidence: 0x020aece4 reads source word 4 as a slot and sets node bit 17
 * only for absent, eligible records. Entries end at second word UINT_MAX. */
void func_020aece4(u8 *context, u32 *source, u32 *entries)
{
    Unk0aa118Work *w = (Unk0aa118Work *)Unk0aa118_Unk_0afb64(source[0]);
    Unk0aa118Context *ctx = (Unk0aa118Context *)context;
    int active;
    u32 *cursor;
    w->unk_0010 = Unk0aa118_Thunk_020af8d8((source[0] >> 16) & 255, (u32)context, 0);
    w->unk_0008 = (w->unk_0008 & ~16) | ((func_020cb2a8(context) & 1) << 4);
    active = 0;
    if (ctx->unk_0032.bits.amount || ((u32)ctx->unk_0032.raw << 16) >> 28 || ctx->unk_003d) active = 1;
    cursor = entries;
    while (cursor[1] != ~0U) {
        Unk0aa118Node *node = Unk0aa118_Unk_0afb90(w);
        int slot = source[4];
        u32 *record;
        u32 *current;
        if (active) func_020ae2d8(node, context, source[0], cursor);
        node->flags.raw = (node->flags.raw & ~255) | 6;
        node->unk_0004 = cursor[0];
        record = (u32 *)func_02044ec4(cursor[0]);
        current = 0;
        if (slot >= 0) current = ((Unk0aa118Ptrs *)Unk044904_Get_data_0215ee98())->e[slot];
        if (Unk044904_Unk_044f4c(cursor[0]) >= 0) {
            node->flags.raw &= ~131072;
            node->flags.raw &= ~256;
        } else if (func_0204aa98(record) == 1 || func_0204aa98(record) == 7) {
            node->flags.raw &= ~131072;
            node->flags.raw &= ~256;
        } else if (current && func_0204aa98(current) == 7) {
            node->flags.raw &= ~131072;
            node->flags.raw &= ~256;
        } else {
            node->unk_0078 = slot;
            /* 0x020aee80..8c: word load, low-halfword zero-extension,
             * then word store; +0x7c is deliberately still a u32. */
            node->unk_007c = (u16)cursor[0];
            node->flags.raw |= 131072;
            node->flags.raw &= ~256;
        }
        cursor += 2;
    }
    w->unk_000c = ctx->unk_0020;
    func_0209fd64(w);
    func_020afbdc(w);
    while (entries[1] != ~0U) {
        u32 *record = (u32 *)func_02044ec4(entries[0]);
        u32 *current = 0;
        if ((s32)source[4] >= 0) current = ((Unk0aa118Ptrs *)Unk044904_Get_data_0215ee98())->e[source[4]];
        if (Unk044904_Unk_044f4c(entries[0]) >= 0) {
            func_0204f0d4();
            func_0204f158(0, 60, 18, func_0204aa18(record));
        } else if (func_0204aa98(record) == 1 || (current && func_0204aa98(current) == 7)) {
            func_0204f0d4();
            func_0204f158(0, 60, 19, func_0204aa18(record));
        } else func_020aeacc(source[4], entries[0], active);
        entries += 2;
    }
}

/* Borrowed record prefix: category and +0x1d8 halfword govern the fallback. */
typedef struct Unk0aa118Record {
    u32 id;
    u8 pad_0004[0x1d4];
    u16 unk_01d8;
} Unk0aa118Record;

/* Caller-owned eight-byte amount/flag entries overlap the node at +0x0c. */
typedef struct Unk0aa118Amount { s32 value; union { u32 raw; struct { u32 pad : 2; u32 blocked : 1; u32 mode : 2; u32 rest : 27; } bits; } flags; } Unk0aa118Amount;

/* Borrowed provider result, observed halfwords +0x20 and +0x26. */
typedef struct Unk0aa118Result {
    u8 pad_0000[0x20];
    u16 unk_0020;
    u8 pad_0022[4];
    struct { u16 mode : 2; u16 rest : 14; } unk_0026;
} Unk0aa118Result;

void func_0204aad4(u32 *record, int value);
int func_0204a82c(u32 *record);
Unk0aa118Result *func_0204ae08(u32 *record);
void func_0204a850(u32 *record);
void func_0204aa28(u32 *record, int value);
int func_0204ab98(u32 *record);
int Unk09974c_Unk_0998d8(u32 id);
void func_02099b10(u32 id, int value);

/* Applies a node's indexed amount or kind-three/four state to its record.
 * Evidence: 0x020ab62c calls the amount/state providers, records recovery
 * metadata at +0x88..+0x8e and uses provider id 106 for the category fallback.
 * A nonnegative index must address a valid caller-populated amount entry. */
int func_020ab62c(Unk0aa118Node *node, u32 id, int index)
{
    /* Keep both recovery-metadata sequences at their original call sites
     * to preserve the matched instruction layout and register allocation. */
    u32 *record;
    if ((node->flags.raw << 23) >> 31 || (node->flags.raw << 21) >> 31 || (node->flags.raw << 20) >> 31) return 0;
    if ((node->flags.raw << 22) >> 31) record = (u32 *)func_02044ec4(id);
    else record = (u32 *)func_02044ec4(node->unk_0004);
    if (node->flags.bits.kind == 3 && index >= 0) {
        Unk0aa118Amount *amount = &((Unk0aa118Amount *)&node->unk_000c)[index];
        if (amount->flags.bits.blocked) return 0;
        if (amount->flags.bits.mode) {
            func_0204aad4(record, amount->value);
            if (amount->flags.bits.mode == 1) return 0;
            if (index > 0) amount = &((Unk0aa118Amount *)&node->unk_000c)[index - 1];
        }
        if (func_0204ab58(record, amount->value)) {
            if (func_0204a82c(record)) {
                Unk0aa118Result *result = func_0204ae08(record);
                if (!result) node->flags.raw |= 524288;
                else {
                    node->unk_008c = result->unk_0020;
                    node->flags.raw |= 2097152;
                    if (result->unk_0026.mode == 1) node->unk_0088 = 1;
                    else node->unk_0088 = func_02049f24(record, 0);
                }
                func_0204a850(record);
            } else node->flags.raw |= 524288;
            return 1;
        }
    }
    if (node->flags.bits.kind == 3 || node->flags.bits.kind == 4) {
        func_0204aa28(record, node->unk_0064);
        if (node->unk_0064 == 1) {
            int difference = func_02049d80(record, 0);
            difference -= func_0204ab98(record);
            if (func_0204a82c(record)) {
                Unk0aa118Result *result = func_0204ae08(record);
                if (!result) node->flags.raw |= 524288;
                else {
                    node->unk_008c = result->unk_0020;
                    node->flags.raw |= 2097152;
                    if (result->unk_0026.mode == 1) node->unk_0088 = 1;
                    else node->unk_0088 = func_02049f24(record, 0);
                }
                func_0204a850(record);
                return 1;
            }
            if (((record[0] >> 16) & 255) == 1 && ((Unk0aa118Record *)record)->unk_01d8 == 0) {
                if (node->unk_0080 - 6 <= 1 && Unk09974c_Unk_0998d8(106)) {
                    node->unk_008e = 106;
                    node->flags.raw |= 2097152;
                    node->unk_0088 = difference;
                    func_02099b10(106, 1);
                    return 1;
                }
            }
            node->flags.raw |= 524288;
            return 1;
        }
    }
    return 0;
}

int func_0204a244(u32 *record);
int func_0204a0e8(u32 *record, int id);

u32 Unk0afc28_Unk_0afcd4(u32 operation);
int func_02049f6c(u32 *record, u32 operation);
int func_020ab54c(int kind, int value, u32 operation, u32 *source, u32 *target);

/* Configures a kind-four node with provider state and optional percentage.
 * Evidence: 0x020ad30c uses context +0x2b..+0x2d, operation bits 12..16,
 * and request flags 22/23. Storage is borrowed; providers own record state. */
int func_020ad30c(Unk0aa118Node *node, u8 *context, u32 id, u32 *entry)
{
    u32 *source = (u32 *)func_02044ec4(id);
    u32 *target = (u32 *)func_02044ec4(entry[0]);
    Unk0aa118Context *ctx = (Unk0aa118Context *)context;
    int kind;
    int value;
    u32 operation;
    int modifier;
    int handled;
    node->flags.raw = (node->flags.raw & ~255) | 4;
    node->unk_0004 = target[0];
    if (func_0204abd8(target, 0)) {
        node->flags.raw &= ~255;
        return 0;
    }
    value = ctx->unk_002c;
    kind = ctx->unk_002b;
    operation = (ctx->unk_0024.raw << 15) >> 27;
    modifier = ctx->unk_002d;
    if (value == 254) value = Unk0aa118_Unk_0ab930(context, (u32)target);
    if ((ctx->unk_0034.raw << 8) >> 31) {
        if (((target[0] >> 16) & 255) == 1 && ((Unk0aa118Record *)target)->unk_01d8 == 0) value = 0;
    }
    node->unk_0080 = operation;
    handled = 0;
    if ((ctx->unk_0034.raw << 9) >> 31) {
        if (func_0204a244(target) == 2) {
            if (func_0204a0e8(target, 400)) {
                node->flags.raw |= 256;
                kind = 0;
            } else {
                kind = 1;
                Unk0afc28_Unk_0b0930(&node->unk_0064, id, modifier, kind);
                func_020ab62c(node, id, -1);
            }
        } else {
            node->flags.raw |= 256;
            kind = 0;
        }
        handled = 1;
    }
    if (!handled) {
        if (kind == 1) {
            int state = func_020ab374(target, Unk0afc28_Unk_0afcd4(operation), 1);
            switch (state) {
            case 1: case 3: case 4:
                node->flags.raw |= 1024;
                return 0;
            }
        }
        kind = func_020ab54c(kind, value, operation, source, target);
        if (kind) {
            Unk0afc28_Unk_0b0930(&node->unk_0064, id, modifier, kind);
            if (ctx->unk_0038) {
                int base = func_02049d80(target, 0);
                base -= func_0204ab98(target);
                node->unk_0070 += (base * ctx->unk_0038) / 100;
                node->flags.raw |= 16384;
            }
            func_020ab62c(node, id, -1);
            if (!func_0204a7f4(target, 0) && operation - 6 <= 1) {
                if (func_02049f6c(target, Unk0afc28_Unk_0afcd4(operation)) == 2) node->flags.raw |= 8388608;
            }
        } else {
            int state = func_02049f6c(target, Unk0afc28_Unk_0afcd4(operation));
            switch (state) {
            case 1: case 3: case 4: node->flags.raw |= 1024; break;
            default: node->flags.raw |= 256; break;
            }
        }
    }
    return kind != 0;
}

void func_020ba73c(u32 *request);
void func_02049ac0(u32 *record, u32 *request);
void func_020adb30(u32 *request);
int func_0204a1d0(u32 *record, int mode);
int func_0204a190(u32 *record, int mode);
int func_0204a1b0(u32 *record, int mode);
int func_020aadcc(u32 *request);
void func_0204f848(int channel, u32 id, u32 argument, int enabled);

/* Borrowed context returned by the id provider; +0x22 gates its dispatch. */
typedef struct Unk0aa118DispatchContext {
    u8 pad_0000[0x22];
    u16 unk_0022;
    u8 pad_0024[6];
    u8 unk_002a;
} Unk0aa118DispatchContext;

/* Borrowed record suffix cleared after dispatch, as observed at 0x020aabd4. */
typedef struct Unk0aa118PendingRecord {
    u8 pad_0000[0x292];
    u16 unk_0292;
} Unk0aa118PendingRecord;

/* Dispatches a borrowed request by operation and clears pending slot state.
 * Evidence: the 0x020aa964 jump table selects collection, node processing
 * and request providers; all ten global slots then clear queries 8 and 9. */
int func_020aa964(u32 *request)
{
    int result;
    Unk0aa118Ptrs *global;
    int i;
    int accepted;
    if (!request) return -1;
    Unk0aa118_Unk_0ab454();
    if (!request[2]) return -1;
    result = func_020aa2f0(request);
    if (result <= 0) return result;
    if (request[2] == 8) {
        func_020ba73c(request);
        if (!request[2]) return -1;
    }
    func_02049ac0((u32 *)func_02044ec4(request[0]), request);
    func_020ab2c8(request);
    accepted = 1;
    switch (request[2]) {
    case 1: case 7: case 10: {
        u32 *record = (u32 *)func_02044ec4(request[0]);
        int mode;
        /* Default first preserves the original conditional-move order. See DEC-537. */
        switch (request[2]) {
        default: mode = 0; break;
        case 7: mode = 1; break;
        }
        int first = func_0204a1d0(record, mode);
        int second = func_0204a190(record, mode);
        int third = func_0204a1b0(record, mode);
        func_020aa76c(request, 0, first, second, third);
        func_020aceac(request, (u32 *)data_02176b18);
        if (Unk0aa118_Unk_0ab4b8()) func_020adb30(request);
        break;
    }
    case 3: func_020aeb90(request); break;
    case 2: Unk0aa118_Nop_0ae054(request); break;
    case 4: func_020ae16c(request); break;
    case 5: {
        u8 *context = (u8 *)Unk09974c_Unk_099d14(request[3]);
        Unk0aa118DispatchContext *ctx = (Unk0aa118DispatchContext *)context;
        if (ctx->unk_0022) func_020aadcc(request);
        else {
            if (((u32)ctx->unk_002a << 24) >> 31) func_020aa4f4(1, request[0], 0, (u32)context);
            else {
                u32 id = func_020aa298(request[1], Unk09974c_IsKind1or14((u32)context));
                if (id != request[1]) request[1] = id;
                ((u32 *)data_02176b18)[0] = request[1];
                ((u32 *)data_02176b18)[1] = 0;
                ((u32 *)data_02176b18)[3] = ~0U;
            }
            func_020ae978(context, request, (u32 *)data_02176b18);
        }
        break;
    }
    case 9: func_0204f848(0, request[0], request[3], 1); break;
    case 6: if (!func_020aadcc(request)) accepted = 2; break;
    }
    global = (Unk0aa118Ptrs *)Unk044904_Get_data_0215ee98();
    for (i = 0; i < 10; i++) {
        u32 *record = global->e[i];
        if (record) {
            func_0204a7b4(record, 8);
            func_0204a7b4(record, 9);
            ((Unk0aa118PendingRecord *)record)->unk_0292 = 0;
        }
    }
    return accepted;
}

/* Provider calls used by the kind-six node and request dispatchers below. */
int func_020e6de4(u8 *context, int value);
int func_020e6e20(u8 *context, int value);
int Unk0b0b5c_Unk_0b0cac(u32 *record, int value);
int func_020b04b4(int a, int b, int c, u32 *record, u32 *record2);
int func_020ad8f8(u8 *context, u32 *source, u32 *entry);
int func_020af2f8(u8 *context, u32 *source, u32 *entry);
int func_020af59c(u8 *context, u32 *source, u32 *entry);
u32 func_020b12c8(int a, int b, int c, int d, u32 id);
void func_0204f59c(int a, u32 id, int value);
void func_0204f24c(int a, u32 id, int value, int b, int c, int d);
void func_020a02c0(u32 id, int a, int b, int flag);

/* Eight-byte amount entries store their flag word at +0x10. */
typedef struct Unk0aa118FlagWord { u32 flags; u32 pad; } Unk0aa118FlagWord;

/* Configures the target node for a kind-six request. The source/target
 * records are borrowed; the context +0x20..+0x2a fields select state
 * consumption, provider-adjusted amounts and the two random outcomes.
 * Evidence: the branch table and provider calls at 0x020ae550. */
void func_020ae550(Unk0aa118Node *node, u8 *context, u32 id, u32 *entry)
{
    u32 *source = (u32 *)func_02044ec4(id);
    u32 *target = (u32 *)func_02044ec4(entry[0]);
    Unk0aa118Context *ctx = (Unk0aa118Context *)context;
    int state;
    int value;

    if (func_0204abd8(source, 0)) {
        node->flags.raw &= ~255;
        return;
    }
    node->flags.raw = (node->flags.raw & ~255) | 6;
    node->unk_0004 = target[0];
    if (func_0204abd8(target, 0)) {
        if (!Unk09974c_IsKind1or14((u32)context)) {
            node->flags.raw |= 256;
            return;
        }
    }
    if (ctx->unk_002a.request != 0 && (state = func_0204a244(target)) != 0) {
        u32 request = ctx->unk_002a.request;
        int apply = 0;
        switch (request) {
        case 12: if (state != 1) apply = 1; break;
        case 13: if (state == 2 || state == 8) apply = 1; break;
        case 14: apply = 1; break;
        default: if (request == state) apply = 1; break;
        }
        if (apply) {
            node->unk_0064 = state;
            func_0204aa64(target, 1);
        }
    }
    if ((ctx->unk_0024.half.low || ctx->unk_0028) && func_0204aa98(target) != 7) {
        int amount = Unk0b0b5c_Unk_0b0c30(target,
            func_020e6de4(context, (s16)func_02049f24(target, 0)));
        ((Unk0aa118Amount *)((u8 *)node + 0x0c))[node->unk_0008].value = amount;
        node->unk_0008++;
        func_0204ab58(target, -amount);
    }
    value = 0;
    if ((ctx->unk_0024.half.high || ctx->unk_0029) && func_0204aa98(target) != 7) {
        value = Unk0b0b5c_Unk_0b0cac(target,
            func_020e6e20(context, (s16)func_02049f24(target, 1)));
        ((Unk0aa118Amount *)((u8 *)node + 0x0c))[node->unk_0008].value = value;
        ((Unk0aa118FlagWord *)((u8 *)node + 0x10))[node->unk_0008].flags |= 32;
        node->unk_0008++;
        func_0204aad4(target, -value);
    }
    switch (ctx->unk_0020) {
    case 61:
        if (func_02050074(0, 99) < 25 &&
            func_020b04b4(3, 255, 18, target, target) != 0) {
            node->flags.raw |= 4096;
            Unk0afc28_Unk_0b0930(&node->unk_0064, target[0], 50, 3);
        }
        break;
    case 62:
        if (func_02050074(0, 99) < 25) {
            Unk0aa118FlagWord *fw;
            value += func_02049d80(target, 1);
            if (value > func_02049f24(target, 1)) value = func_02049f24(target, 1);
            ((Unk0aa118Amount *)((u8 *)node + 0x0c))[node->unk_0008].value = value / 2;
            fw = (Unk0aa118FlagWord *)((u8 *)node + 0x10);
            fw[node->unk_0008].flags = (fw[node->unk_0008].flags & ~24) | 8;
            node->unk_0008++;
        }
        break;
    }
    if (node->unk_0008 == 0 && node->unk_0064 == 0) node->flags.raw |= 256;
}

/* Resolves a request context, then dispatches the category-8 node builders.
 * Request operation 5 copies the provider table through its +0x22 count;
 * operation 6 validates the record against that count before applying it.
 * The +0x23 byte selects the builder and +0x34 bits select the final
 * record adjustment. Evidence: jump tables and provider calls at 0x020aadcc. */
int func_020aadcc(u32 *request)
{
    u8 buffer[64];
    u32 id;
    s32 value;
    u8 *context;
    int accepted;

    value = 0;
    id = request[0];
    /* -1 is the "no pending request" sentinel tested below at word 1. */
    ((Unk0aa118Output *)data_02176b18)[0].value = value - 1;
    context = 0;
    if (request[2] == 5) {
        u8 *p = (u8 *)Unk09974c_Unk_099d14(request[3]);
        value = ((Unk0aa118DispatchContext *)p)->unk_0022;
        func_02008904(func_020cb1a0(value), buffer, 64);
        buffer[0x2a] = 0xff;
        context = buffer;
    } else if (request[2] == 6) {
        u32 *record;
        value = request[3];
        context = (u8 *)func_020cb1a0(value);
        record = (u32 *)func_02044ec4(id);
        if (func_0204a244(record) == 6) {
            func_0204f0d4();
            /* Rejects kind-6 records with provider code 9. */
            func_0204f158(0, 32, 9, 0);
            return 0;
        }
        {
            int limit = func_02049d80(record, 1);
            if (((Unk0aa118Context *)context)->unk_0022 > limit) {
                func_0204f0d4();
                /* Rejects counts above the record limit with provider code 10. */
                func_0204f158(0, 32, 10, 0);
                return 0;
            }
        }
        {
            u32 *record2 = (u32 *)func_02044ec4(id);
            func_0204aad4(record2, ((Unk0aa118Context *)context)->unk_0022);
        }
    }
    if (((Unk0aa118Context *)context)->unk_0023 == 8) {
        u32 kind;
        accepted = 0;
        func_02008904((u32)context, buffer, 64);
        switch (value) {
        case 145:
            context = func_020aabf4(buffer, request, &kind);
            if (context == 0) return 1;
            func_020aa76c(request, context, kind, 0, 0);
            accepted = 1;
            break;
        case 51:
            context = (u8 *)func_020aad08(buffer, (u32)request, &kind);
            func_020aa76c(request, context, kind, 0, 0);
            accepted = 1;
            break;
        case 254: {
            u32 resolved = func_020b12c8(0, 4, 0, 0, id);
            ((Unk0aa118Output *)data_02176b18)[0].id = resolved;
            if (((resolved >> 16) & 0xff) == 0) ((Unk0aa118Output *)data_02176b18)[0].id = id;
            ((Unk0aa118Output *)data_02176b18)[0].value = 0;
            ((Unk0aa118Output *)data_02176b18)[1].value = ~0U;
            break;
        }
        }
        if (accepted) {
            if (context == 0) return 1;
            ((Unk0aa118Context *)buffer)->unk_0020 = (u16)value;
        }
    }
    if (((Unk0aa118Output *)data_02176b18)[0].value == ~0U) {
        func_020aa76c(request, context,
            (((Unk0aa118Context *)context)->unk_0024.raw << 23) >> 28, 0, 0);
    }
    switch (((Unk0aa118Context *)context)->unk_0023) {
    case 8:
        switch (value) {
        case 247: break;
        case 254: func_020ad750(context, request, (u32 *)data_02176b18); break;
        case 255: func_020ad8f8(context, request, (u32 *)data_02176b18); break;
        case 305: case 306: case 307:
            func_020af59c(context, request, (u32 *)data_02176b18); break;
        }
        break;
    case 0: func_020ad108(context, request, (u32 *)data_02176b18); break;
    case 1: func_020ad108(context, request, (u32 *)data_02176b18); break;
    case 2: func_020ad5f8(context, request, (u32 *)data_02176b18); break;
    case 7: func_020aece4(context, request, (u32 *)data_02176b18); break;
    case 9: func_020ae270((u32)context, request); break;
    case 3: func_020ae888(context, request, (u32 *)data_02176b18); break;
    case 4: func_020af2f8(context, request, (u32 *)data_02176b18); break;
    }
    if (Unk0aa118_Unk_0ab4b8()) func_020adb30(request);
    /* Inverted guard preserves the original shared return-1 epilogue. */
    if (!func_0204abd8((u32 *)func_02044ec4(request[0]), 0)) {
        /* See DEC-552: f2/f3 are 1-bit context fields. */
        if (((Unk0aa118Context *)context)->unk_0034.bits.f2) {
            u32 *record;
            int amount;
            func_0204f0d4();
            record = (u32 *)func_02044ec4(request[0]);
            amount = func_02049f24(record, 0);
            func_0204f59c(0, request[0], amount);
            func_0204f24c(0, request[0], amount, 0, 0, 1);
            if (func_0204ab58(record, amount)) {
                int flag;
                if ((((Unk0aa118Global *)Unk044904_Get_data_0215ee98())->unk_0040 << 20) >> 31 &&
                    func_020b081c(2)) flag = 1;
                else flag = 0;
                /* Submit request id 25 with the adjustment's success flag. */
                func_020a02c0(request[0], 25, 0, flag);
            }
        } else if (((Unk0aa118Context *)context)->unk_0034.bits.f3) {
            u32 *record;
            int amount;
            func_0204f0d4();
            record = (u32 *)func_02044ec4(request[0]);
            amount = func_02049d80(record, 0) - func_0204ab98(record);
            func_0204ab58(record, amount - 1);
            func_0204f59c(0, request[0], amount - 1);
            func_0204f24c(0, request[0], amount - 1, 0, 0, 1);
        }
    }
    return 1;
}
