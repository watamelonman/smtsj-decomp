/* Borrowed work-area accessors; assembly evidence is recorded in
 * docs/functions/game-unit-02118b04.md. Unknown field meanings stay neutral. */
typedef unsigned int u32; typedef signed int s32; typedef unsigned short u16; typedef signed short s16;
typedef unsigned char u8; typedef signed char s8; typedef unsigned long long u64; typedef signed long long s64;
#define FIELD(T, p, off) (*(T *)((u8 *)(p) + (off)))

extern u32 data_02151b28[];
int Unk02e000_Unk_02e228(void);
void func_0206146c(void);
void func_02118974(void);

void Unk118b04_Nop_118b20(void);
void Unk118b04_Thunk_02118974(void);
void Unk118b04_Thunk_0206146c(void);
void Unk118b04_Set_data_02151b28(u32 value);
int Unk118b04_Unk_118b78(u32 index);
int Unk118b04_Unk_118b90(const u8 *work, u32 index);
u32 Unk118b04_Unk_118e74(int index);

/* Original at 0x02118b20 only returns; this callback has no side effects. */
void Unk118b04_Nop_118b20(void) { }

/* Original literal relocation targets func_02118974; forward the callback. */
void Unk118b04_Thunk_02118974(void) { func_02118974(); }

/* Original literal relocation targets func_0206146c; forward the callback. */
void Unk118b04_Thunk_0206146c(void) { func_0206146c(); }

/* Store the caller's word in data_02151b28 (original literal relocation). */
void Unk118b04_Set_data_02151b28(u32 value)
{
    *data_02151b28 = value;
}

u32 func_020445d0(int resource, int index);
int func_0204fde0(u32 handle);
int func_0204fe18(u32 handle);
/* Resource 45 table 0 row (12 bytes). Field meanings are unknown; offsets come
 * from the loads in func_02118fd8, func_02119080 and func_02119178. */
typedef struct Unk118b04Entry {
    u32 unk_0000; /* compared unsigned against counters */
    u16 unk_0004; /* kind selector, 0..6 in func_02119178 */
    u16 unk_0006; /* kind parameter */
    u8 unk_0008;
    u8 unk_0009;
    u16 unk_000a;
} Unk118b04Entry;

/* Resource 45 table 2 row (6 bytes), returned by func_02118f30. */
typedef struct Unk118b04Entry2 {
    u16 unk_0000;
    u16 unk_0002;
    u16 unk_0004;
} Unk118b04Entry2;

Unk118b04Entry *Unk118b04_GetEntry(int i);
/* Update entry i in the +0x94 byte table; a new bit-0 transition sets bit 1.
 * The caller supplies a valid table index; clearing resets the entire byte. */
void Unk118b04_SetFlag(int i, int f)
{
    u8 *q = (u8 *)Unk02e000_Unk_02e228() + 148;
    if (f != 0) {
        if ((q[i] & 1) == 0) {
            q[i] |= 2;
        }
        q[i] |= 1;
    } else {
        q[i] = 0;
    }
}

/* The two call relocations show that this wrapper supplies the current
 * borrowed work area. The caller supplies a valid flag index. */
int Unk118b04_Unk_118b78(u32 index)
{
    const u8 *work = (const u8 *)Unk02e000_Unk_02e228();
    return Unk118b04_Unk_118b90(work, index);
}

/* The byte load at +0x94 and bit test normalize flag 0 to 0 or 1.
 * The index must be in range for the borrowed work area's flag table. */
int Unk118b04_Unk_118b90(const u8 *work, u32 index)
{
    return ((work + index)[0x94] & 1) != 0;
}

/* The scaled load reads a word from the borrowed table at +0x14.
 * The caller supplies a valid word index. */
u32 Unk118b04_Unk_118e74(int index)
{
    const u32 *work = (const u32 *)Unk02e000_Unk_02e228();
    return work[0x14 / sizeof(u32) + index];
}

/* Query bit 1 of the +0x94 byte table; arg0 must be a valid index. */
int Unk118b04_Unk_118ba8(int i)
{
    const u8 *work = (const u8 *)Unk02e000_Unk_02e228();
    return ((work + i)[0x94] & 2) != 0;
}


/* Clear only bit 1 of a valid entry in the borrowed +0x94 byte table. */
void Unk118b04_ClearFlag2(int i)
{
    u8 *q = (u8 *)Unk02e000_Unk_02e228() + 148;
    q[i] &= ~2;
}

/* Add arg1 to a valid word-table entry at +0x14 in the borrowed work area. */
void Unk118b04_Unk_118e50(int index, int delta)
{
    s32 *table = (s32 *)Unk02e000_Unk_02e228() + 0x14 / sizeof(s32);
    table[index] += delta;
}

int func_02008848(u32 address, int value, u32 size);
int func_02008904(u32 source, u32 destination, u32 size);
/* Resource 45 supplies 12-byte entries; return a borrowed entry or null
 * when i reaches the count. Callers must supply a nonnegative index. */
Unk118b04Entry *Unk118b04_GetEntry(int i)
{
    u32 h = func_020445d0(45, 0);
    u8 *base = (u8 *)func_0204fde0(h);
    if (i >= func_0204fe18(h)) {
        return 0;
    }
    return (Unk118b04Entry *)(base + i * 12);
}

/* Require bit 0 for every non-null entry whose byte +9 equals x. */
int Unk118b04_Unk_118f88(u32 x)
{
    int i;
    Unk118b04Entry *e;
    for (i = 0; i < 106; i++) {
        e = Unk118b04_GetEntry(i);
        if (e != 0 && e->unk_0009 == x) {
            if (Unk118b04_Unk_118b78(i) == 0) {
                return 0;
            }
        }
    }
    return 1;
}

/* Copy 0x170 bytes from arg1 to arg0, then clear the first 15 bytes.
 * Both caller-owned address ranges must be valid. */
void Unk118b04_Unk_119434(u32 arg0,u32 arg1)
{
  func_02008904(arg1,arg0,0x170);
  func_02008848(arg0,0,0xf);
}

u16 *func_02118f30(int id);
int func_02036654(u16 key);

/* A set bit 0 succeeds immediately; otherwise query the entry's first u16.
 * A missing entry fails. The entry pointer remains borrowed. */
int Unk118b04_Unk_119358(u32 id)
{
    u16 *entry;

    if (Unk118b04_Unk_118b78(id) != 0) {
        return 1;
    }
    entry = func_02118f30(id);
    if (entry == 0) {
        return 0;
    }
    return func_02036654(*entry);
}

/* Original calls func_02118f30 and loads its first unsigned halfword.
 * Return the borrowed entry's key, or -1 if the lookup returns null. */
int Unk118b04_GetEntryKey(u32 id)
{
    u16 *e = func_02118f30(id);
    if (e != 0) {
        return *e;
    }
    return -1;
}

/* Borrowed prefix of the Unk02e000_Unk_02e228 work area seen by func_02118da0. */
typedef struct Unk118b04Bits {
    u8 pad_0000[0xf];
    u8 unk_000f[1]; /* bitset; true length unknown, indexed by bit / 8 */
} Unk118b04Bits;

int func_02118cd8(u32 id);
/* Map id to a bit number via func_02118cd8; a negative result fails.
 * Otherwise test that bit in the borrowed work area's bitset at +0x0f. */
int func_02118da0(u32 id)
{
    int bit = func_02118cd8(id);
    Unk118b04Bits *w;

    if (bit < 0) {
        return 0;
    }
    w = (Unk118b04Bits *)Unk02e000_Unk_02e228();
    return (w->unk_000f[bit / 8] & (u8)(1 << (bit % 8))) != 0;
}

/* Test one of the first 120 work bits. Out-of-range indices return false. */
int func_02118c6c(int bit)
{
    const u8 *work;
    u32 valid = (bit >= 0);
    if (valid <= 0) {
        return 0;
    }
    valid = (bit < 120);
    if (valid <= 0) {
        return 0;
    }
    work = (const u8 *)Unk02e000_Unk_02e228();
    return ((u8)(1 << (bit % 8)) & work[bit / 8]) != 0;
}

/* Return the first index of id in resource 45's halfword list, or -1. */
int func_02118cd8(u32 id)
{
    u32 handle = func_020445d0(45, 1);
    const u16 *ids = (const u16 *)func_0204fde0(handle);
    int count = func_0204fe18(handle);
    int i;

    for (i = 0; i < count; i++) {
        if (id == ids[i]) {
            return i;
        }
    }
    return -1;
}

/* Set or clear the mapped bit at work +0x0f, ignoring unknown ids. */
void func_02118d34(u32 id, int enabled)
{
    int bit = func_02118cd8(id);
    int index;
    u8 mask;
    Unk118b04Bits *work;

    if (bit < 0) {
        return;
    }
    index = bit / 8;
    mask = (u8)(1 << (bit % 8));
    work = (Unk118b04Bits *)Unk02e000_Unk_02e228();
    if (enabled) {
        work->unk_000f[index] |= mask;
    } else {
        work->unk_000f[index] &= ~mask;
    }
}

/* Find the first 12-byte entry with halfwords 5 and id at +4 and +6.
 * Return -1 if resource 45 has no such entry. */
int func_02118dec(u32 id)
{
    u32 handle = func_020445d0(45, 0);
    const u16 *entry = (const u16 *)func_0204fde0(handle);
    int count = func_0204fe18(handle);
    int i;

    for (i = 0; i < count; i++, entry += 6) {
        if (entry[2] == 5 && entry[3] == id) {
            return i;
        }
    }
    return -1;
}

/* Require the mapped bit for every nonzero id in resource 45's list. */
int func_02118e8c(void)
{
    u32 handle = func_020445d0(45, 1);
    const u16 *ids = (const u16 *)func_0204fde0(handle);
    int count = func_0204fe18(handle);
    int i;

    for (i = 0; i < count; i++, ids++) {
        if (*ids != 0 && !func_02118da0(*ids)) {
            return 0;
        }
    }
    return 1;
}

/* Borrow a six-byte entry from resource 45, table 2. Reject ids outside
 * 128..217 and indices past the end of the loaded table. */
u16 *func_02118f30(int id)
{
    u32 handle = func_020445d0(45, 2);
    u8 *entries = (u8 *)func_0204fde0(handle);
    int count = func_0204fe18(handle);
    int index;

    if (id >= 128 && id <= 217) {
        index = id - 128;
    } else {
        return 0;
    }
    if (index >= count) {
        return 0;
    }
    return (u16 *)(entries + index * 6);
}

void Unk0f3db4_Unk_0f3dc8(void);
void Unk0f3db4_Unk_0f3dd8(void);
int Unk044394_HasEntry(int id);
void Unk044394_Unk_044428(u32 id);
void Unk044394_Unk_044534(u32 id);
int Unk0e651c_Unk_0e666c(u32 flag);
u32 func_02106ec0(void);
u32 func_02106e10(void);
u32 func_020d30b0(void);
u32 func_020f45c0(int selector);
int func_020988bc(int field);
void func_02013c68(void *base, u32 count, u32 size, int (*compare)(int *, int *));
int func_02119504(int *a, int *b);

/* Set or clear one of the first 120 work bits; out-of-range bits are ignored.
 * Unsigned boolean temporaries mirror func_02118c6c's two range checks. */
void func_02118bec(int bit, int enabled)
{
    u32 valid;
    u8 mask;
    int index;
    u8 *work;

    valid = (bit >= 0);
    if (valid <= 0) {
        return;
    }
    valid = (bit < 120);
    if (valid <= 0) {
        return;
    }
    index = bit / 8;
    mask = (u8)(1 << (bit % 8));
    work = (u8 *)Unk02e000_Unk_02e228();
    if (enabled) {
        work[index] |= mask;
    } else {
        work[index] &= ~mask;
    }
}

/* Percentage (0..100, unsigned division) of countable entries whose flag
 * bit 0 is set: table 0 rows 0..105 with nonzero +8 (not 7) and nonzero +4,
 * plus table 2 ids 128..217 whose +2 halfword is 2. */
u32 func_02118fd8(void)
{
    u32 total = 0;
    u32 done = 0;
    int i;
    Unk118b04Entry *e;
    Unk118b04Entry2 *e2;

    for (i = 0; i < 106; i++) {
        e = Unk118b04_GetEntry(i);
        if (e != 0 && e->unk_0008 != 0 && e->unk_0008 != 7 && e->unk_0004 != 0) {
            total++;
            if (Unk118b04_Unk_118b78(i) != 0) {
                done++;
            }
        }
    }
    for (i = 128; i <= 217; i++) {
        e2 = (Unk118b04Entry2 *)func_02118f30(i);
        if (e2 != 0 && e2->unk_0002 == 2) {
            total++;
            if (Unk118b04_Unk_118b78(i) != 0) {
                done++;
            }
        }
    }
    return done * 100 / total;
}

/* For each unset table 0 row 0..105, set its flag when its kind condition
 * holds: kind 3/param 8 compares the func_02118fd8 percentage with +0,
 * kind 6/param 5 requires every kind-2 table 2 id to be set, other kind 6
 * rows defer to Unk118b04_Unk_118f88(param). */
void func_02119080(void)
{
    u32 percent = func_02118fd8();
    int i;
    int ok;
    int j;
    Unk118b04Entry *e;

    for (i = 0; i < 106; i++) {
        if (Unk118b04_Unk_118b78(i) != 0) {
            continue;
        }
        e = Unk118b04_GetEntry(i);
        if (e == 0) {
            continue;
        }
        switch (e->unk_0004) {
        case 3:
            if (e->unk_0006 == 8 && percent >= e->unk_0000) {
                Unk118b04_SetFlag(i, 1);
            }
            break;
        case 6:
            if (e->unk_0006 == 5) {
                ok = 1;
                for (j = 128; j <= 217; j++) {
                    if (((Unk118b04Entry2 *)func_02118f30(j))->unk_0002 == 2 &&
                        Unk118b04_Unk_118b78(j) == 0) {
                        ok = 0;
                        break;
                    }
                }
                if (ok) {
                    Unk118b04_SetFlag(i, 1);
                }
            } else if (Unk118b04_Unk_118f88(e->unk_0006) != 0) {
                Unk118b04_SetFlag(i, 1);
            }
            break;
        }
    }
}

/* Evaluate whether table 0 row id is satisfied. A set flag succeeds; a
 * missing row fails. Kind 1 (work word) and kind 3 (one of ten external
 * counters) succeed when the counter is >= +0; kind 2 succeeds when the
 * external flag query Unk0e651c_Unk_0e666c(param) is nonzero; kind 4
 * dispatches on the id. */
int func_02119178(int id)
{
    Unk118b04Entry *e;
    u32 value;

    if (Unk118b04_Unk_118b78(id) != 0) {
        return 1;
    }
    e = Unk118b04_GetEntry(id);
    if (e == 0) {
        return 0;
    }
    switch (e->unk_0004) {
    case 1:
        if (Unk118b04_Unk_118e74(e->unk_0006) >= e->unk_0000) {
            return 1;
        }
        break;
    case 2:
        if (Unk0e651c_Unk_0e666c(e->unk_0006) != 0) {
            return 1;
        }
        break;
    case 3:
        value = 0;
        switch (e->unk_0006) {
        case 0:
            value = func_02106ec0();
            break;
        case 1:
            value = func_02106e10();
            break;
        case 2:
            value = func_020d30b0();
            break;
        case 3:
            value = func_020f45c0(5);
            break;
        case 4:
            value = func_020f45c0(0);
            break;
        case 9:
            value = func_020f45c0(1);
            break;
        case 5:
            value = func_020f45c0(2);
            break;
        case 6:
            value = func_020f45c0(3);
            break;
        case 7:
            value = func_020f45c0(4);
            break;
        case 8:
            return 0;
        }
        if (value >= e->unk_0000) {
            return 1;
        }
        break;
    case 4:
        switch (id) {
        case 33:
            return func_020988bc(1);
        case 34:
            return func_020988bc(0);
        case 35:
            return func_020988bc(2);
        case 36:
            return func_020988bc(5);
        case 37:
            return func_020988bc(3);
        case 38:
            return func_020988bc(4);
        case 63:
            if (func_02118e8c() != 0) {
                return 1;
            }
            break;
        }
        break;
    case 6:
        return 0;
    }
    return 0;
}

/* Re-evaluate every table 0 row and every table 2 id 128..217, setting the
 * flags that now hold, between the Unk0f3db4 bracket calls. Entry 36 is
 * added around the table 2 pass when absent and removed again afterwards. */
void func_02119390(void)
{
    int i;
    int added;

    Unk0f3db4_Unk_0f3dc8();
    for (i = 0; i < 106; i++) {
        if (func_02119178(i) != 0) {
            Unk118b04_SetFlag(i, 1);
        }
    }
    Unk0f3db4_Unk_0f3dd8();
    added = 0;
    if (Unk044394_HasEntry(36) == 0) {
        Unk044394_Unk_044428(36);
        added = 1;
    }
    for (i = 128; i <= 217; i++) {
        if (Unk118b04_Unk_119358(i) != 0) {
            Unk118b04_SetFlag(i, 1);
        }
    }
    if (added) {
        Unk044394_Unk_044534(36);
    }
    func_02119080();
}

/* Count table 0 rows whose byte +8 equals group plus table 2 rows whose
 * halfword +2 equals group. */
int func_02119460(u32 group)
{
    int count = 0;
    u32 handle;
    Unk118b04Entry *e;
    Unk118b04Entry2 *e2;
    int n;
    int i;

    handle = func_020445d0(45, count);
    e = (Unk118b04Entry *)func_0204fde0(handle);
    n = func_0204fe18(handle);
    for (i = 0; i < n; i++, e++) {
        if (e->unk_0008 == group) {
            count++;
        }
    }
    handle = func_020445d0(45, 2);
    e2 = (Unk118b04Entry2 *)func_0204fde0(handle);
    n = func_0204fe18(handle);
    for (i = 0; i < n; i++, e2++) {
        if (e2->unk_0002 == group) {
            count++;
        }
    }
    return count;
}

/* Collect ids in group (table 0 indices, then table 2 indices + 128) into
 * out and sort them with func_02119504. Each pass checks n >= max only after
 * a write, and the table 2 pass always starts, so a full table 0 pass is
 * followed by one extra write at out[max]. Callers must pass max > 0 and
 * storage for at least max + 1 ids (max <= 0 still writes up to 2 ids). */
void func_0211955c(int *out, int max, u32 group)
{
    int n = 0;
    u32 handle;
    Unk118b04Entry *e;
    Unk118b04Entry2 *e2;
    int count;
    int i;

    handle = func_020445d0(45, n);
    e = (Unk118b04Entry *)func_0204fde0(handle);
    count = func_0204fe18(handle);
    for (i = 0; i < count; i++, e++) {
        if (e->unk_0008 == group) {
            out[n] = i;
            n++;
            if (n >= max) {
                break;
            }
        }
    }
    handle = func_020445d0(45, 2);
    e2 = (Unk118b04Entry2 *)func_0204fde0(handle);
    count = func_0204fe18(handle);
    for (i = 0; i < count; i++, e2++) {
        if (e2->unk_0002 == group) {
            out[n] = i + 128;
            n++;
            if (n >= max) {
                break;
            }
        }
    }
    func_02013c68(out, n, 4, func_02119504);
}
