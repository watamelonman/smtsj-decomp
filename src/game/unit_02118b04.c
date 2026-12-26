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
u8 *Unk118b04_GetEntry(int i);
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
u8 *Unk118b04_GetEntry(int i)
{
    u32 h = func_020445d0(45, 0);
    u8 *base = (u8 *)func_0204fde0(h);
    if (i >= func_0204fe18(h)) {
        return 0;
    }
    return base + i * 12;
}

/* Require bit 0 for every non-null entry whose byte +9 equals x. */
int Unk118b04_Unk_118f88(u32 x)
{
    int i;
    u8 *e;
    for (i = 0; i < 106; i++) {
        e = Unk118b04_GetEntry(i);
        if (e != 0 && e[9] == x) {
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

u16 *func_02118f30(u32 id);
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
