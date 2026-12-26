#include "types.h"
#include "libs/unknown/lib_02049620.h"

/** The indexed loads use a 24-byte stride and read the words at +0/+8/+0x10
 * and the bytes at +6/+7/+0xc. */
typedef struct Unk02049bacRecord {
    s32 value;
    u16 unk_004;
    u8 unk_006;
    u8 unk_007;
    s32 unk_008;
    u8 unk_00c;
    u8 pad_00d;
    u16 unk_00e;
    s32 unk_010;
    u16 unk_014;
    u16 unk_016;
} Unk02049bacRecord;

/** Borrowed work selected through the pointer at +0x14. The +0xe8 word is the
 * manager alias installed by func_0204af70; callers retain both objects. */
typedef struct Unk02049bacInnerWork {
    u8 pad_000[0xe8];
    void *manager;
} Unk02049bacInnerWork;

/** Borrowed resource work used by units 02095560, 02047c8c and 020ba678.
 * The +0x14 word selects the inner work, +0x20 is the active state and the two
 * words at +0x38 are cleared together during initialization. The 64-byte
 * size is the length cleared by func_0204ae84. */
typedef struct Unk02049bacWork {
    u32 unk_000;
    const u8 *file;
    u32 unk_008;
    u16 unk_00c;
    u8 pad_00e[2];
    void *allocation;
    Unk02049bacInnerWork *inner;
    u32 unk_018; /* step of the func_0204b054 state machine */
    s32 timer; /* countdown for steps 21 and 23 */
    s32 state;
    u8 pad_024[4];
    u32 unk_028;
    u32 unk_02c;
    u8 pad_030[8];
    s32 (*unk_038)(struct Unk02049bacWork *work); /* step-7 readiness poll */
    void (*unk_03c)(struct Unk02049bacWork *work); /* step-7 completion hook */
} Unk02049bacWork;

/** One 12-byte count record: the running count at +0, the cap read by
 * func_02049f24 at +4 and a second word read by func_02049f6c at +8. The
 * +0 word is the value func_02049fec accumulates; callers treat the cap as a
 * per-index count. */
typedef struct Unk02049f24Record {
    s32 current;
    s32 value;
    s32 unk_008;
} Unk02049f24Record;

/** Borrowed 0x170-byte prefix of the entry: a leading flag word and the
 * 27-entry record table at +0x2c; units 0204d1bc and 020ab1b8 pass indices
 * 0..26. */
typedef struct Unk02049f24Table {
    u32 kindWord; /* byte 2 holds the entry kind; func_0204a8cc compares it with 2 */
    u8 pad_004[0x28];
    Unk02049f24Record records[27];
} Unk02049f24Table;

/** The 12-byte state block at +0x170 copied wholesale from a caller. */
typedef struct Unk02049bacStateBlock {
    s32 state;
    u8 pad_004[8];
} Unk02049bacStateBlock;

/** One 48-byte block at +0x1e8; the words at +8/+0xc are read by the entry
 * helpers (a mode word and a record key). */
typedef struct Unk02049bacBlock48 {
    u8 pad_000[8];
    s32 unk_008;
    s32 unk_00c;
    u8 pad_010[0x20];
} Unk02049bacBlock48;

/** Borrowed 0x2e0-byte entry (the size func_0204a884 clears) covering the
 * state word, ID list, mode limits and the embedded resource work at +0x294
 * used by units 02047788, 02044904, 020aa118 and 020b0b5c. */
typedef struct Unk02049bacEntry {
    Unk02049f24Table counts;
    Unk02049bacStateBlock block;
    Unk04980cState packed;
    u8 pad_182[2];
    Unk02049bacRecord records[2];
    s16 unk_1b4;
    u16 unk_1b6;
    u16 firstId;
    u8 pad_1ba[0xa];
    u8 unk_1c4[0x14];
    u16 unk_1d8;
    u8 pad_1da[6];
    u16 unk_1e0;
    u8 pad_1e2[6];
    Unk02049bacBlock48 block_1e8;
    Unk02049bacBlock48 block_218;
    u8 pad_248[0x24];
    s32 unk_26c;
    s32 unk_270;
    u8 pad_274[8];
    u32 flag_27c : 1;
    u32 rest_27c : 31;
    u8 unk_280[2];
    u8 flag_282 : 1;
    u8 unk_282_1 : 1;
    u8 flag_282_2 : 1;
    u8 flag_282_3 : 1;
    u8 flag_282_4 : 1;
    u8 rest_282 : 3;
    u8 pad_283;
    s32 modeZeroLimit;
    s32 modeOneLimit;
    s32 modeOneBase;
    u8 pad_290[4];
    Unk02049bacWork work;
    u8 pad_2d4[0xc];
} Unk02049bacEntry;

/** Borrowed pointer pair returned by func_0204a44c and filled by
 * func_02049c28; the callers treat both halfwords as signed coordinates. */
typedef struct Unk02049bacPair {
    u16 x;
    u16 y;
} Unk02049bacPair;

/** Unit 0209d060 consumes each position as three signed words. */
typedef struct Unk02049bacPosition {
    s32 x;
    s32 y;
    s32 z;
} Unk02049bacPosition;

/** Borrowed source for the coordinate pairs and positions copied by this unit. */
typedef struct Unk02049bacPairSource {
    u32 unk_000;
    Unk02049bacPair pair;
    Unk02049bacPair secondPair;
    Unk02049bacPair thirdPair;
    Unk02049bacPosition positions[2];
} Unk02049bacPairSource;

/** Borrowed resource prefix for the word passed to func_0204f158 by unit_0209ee4c. */
typedef struct Unk02049bacResource {
    u8 pad_000[0x28];
    u32 value;
} Unk02049bacResource;

/** Four indexed flag bytes at +0x280; known callers use indices 5 through 13. */
typedef struct Unk02049bacFlagSet {
    u8 pad_000[0x280];
    u8 bits[4];
} Unk02049bacFlagSet;

/** One state word at the start of a 24-byte slot; func_0204ac74 clears two. */
typedef struct Unk02049bacStateSlot {
    s32 state;
    u8 pad_004[20];
} Unk02049bacStateSlot;

/** Borrowed pair of 24-byte state slots beginning at +0x1f0. */
typedef struct Unk02049bacStateSlots {
    u8 pad_000[0x1f0];
    Unk02049bacStateSlot slots[2];
} Unk02049bacStateSlots;

/** Release an allocation through the SDK free routine. */
extern void func_02053000(void *allocation);

/** Query the selected field of the entry's packed data at +0x17c. */
extern s32 func_0204a44c(const Unk02049bacEntry *entry, u32 selector);
/** Set a two-bit field for selectors 15 through 19. */
extern void func_0204a538(Unk02049bacEntry *entry, u32 selector);
/** Clear the selected byte or packed field for selectors 12 through 21. */
extern void func_0204a5c4(Unk02049bacEntry *entry, u32 selector);
/** Process the context ID supplied by unit_0202f2a8. */
extern void func_0204bb9c(int id);
/** Select a record by index from the inner work's file table. */
extern u32 func_02039bb4(Unk02049bacInnerWork *work, s32 index);
/** Advance the inner work's script by one dispatch step. */
extern s32 Unk039bb4_Thunk_0203ab84(Unk02049bacInnerWork *work);
extern int func_0204a2c0(Unk02049bacEntry *entry, const Unk02049bacStateBlock *src);
/* Returns a 12-byte state block through the hidden first argument. */
extern void Unk0afc28_Unk_0b0930(Unk02049bacStateBlock *out, s32 a, s32 b, s32 c);
extern int func_02049998(void *packed);
extern int func_02049a58(void *block);
extern int func_020b0974(Unk02049bacEntry *entry);
typedef struct Unk02049bacKindRecord {
    u8 pad_000[0x24];
    u32 kind : 5;
} Unk02049bacKindRecord;
extern Unk02049bacKindRecord *func_020cb1a0(s32 key);
typedef struct Unk02049bacWorkArea {
    u8 pad_000[0x35c];
    u16 unk_35c;
} Unk02049bacWorkArea;
extern Unk02049bacWorkArea *Unk02e000_GetWorkArea(void);
extern void func_020119c0(void *dst, s32 value, u32 size);
extern void func_02008644(u32 value, void *dst, u32 size);
extern void func_0204cbac(int id);

/** Borrow the ID list at +0x1b8, preserving a missing entry as null. */
u16 *func_0204a0d8(Unk02049bacEntry *entry)
{
    return entry == 0 ? 0 : &entry->firstId;
}

/** Read the state compared against 7 in unit_02044904, or zero for null. */
s32 func_0204a244(const Unk02049bacEntry *entry)
{
    return entry == 0 ? 0 : entry->block.state;
}

/** Forward the entry and selector and return the query result to unit_020afc28. */
s32 func_0204a67c(const Unk02049bacEntry *entry, u32 selector)
{
    return func_0204a44c(entry, selector);
}

/** Forward the selector unchanged to the packed-field setter. */
void func_0204a688(Unk02049bacEntry *entry, u32 selector)
{
    func_0204a538(entry, selector);
}

/** Forward the selector unchanged to the field reset routine. */
void func_0204a714(Unk02049bacEntry *entry, u32 selector)
{
    func_0204a5c4(entry, selector);
}

/** Read the resource word at +0x28, using zero for an absent resource. */
u32 func_0204aa18(const Unk02049bacResource *resource)
{
    return resource == 0 ? 0 : resource->value;
}

/** Borrow the embedded state used by lib_020ba678. The entry must be present. */
void *func_0204acdc(Unk02049bacEntry *entry)
{
    return &entry->work;
}

/** Pass the ID from Unk04bb9c_GetCtxUnka20 through to the context handler. */
void func_0204b66c(int id)
{
    func_0204bb9c(id);
}

/** Store the supplied pair at +4; BattleTask passes the object's signed x/y. */
void func_02049c0c(Unk02049bacPairSource *source, Unk02049bacPair pair)
{
    source->pair = pair;
}

/** Store the supplied pair at +8; BattleTask passes the same x with the
 * bounds-adjusted y. */
void func_02049c3c(Unk02049bacPairSource *source, Unk02049bacPair pair)
{
    source->secondPair = pair;
}

/** Store the supplied pair at +0xc, the third slot in the pair block; the
 * matching getters only read the +4 and +8 slots. */
void func_02049c6c(Unk02049bacPairSource *source, Unk02049bacPair pair)
{
    source->thirdPair = pair;
}

/** Store the supplied vector at +0x10; BattleTask passes three fixed-point
 * coordinates. */
void func_02049c88(Unk02049bacPairSource *source, Unk02049bacPosition position)
{
    source->positions[0] = position;
}

/** Copy the coordinate pair at +4 into the caller-owned pair. BattleTask and
 * units 020946e0/020bbd6c read the result as two signed halfwords. */
void func_02049c28(const Unk02049bacPairSource *source, Unk02049bacPair *pair)
{
    *pair = source->pair;
}

/** Return the entry's mode-one base word, or zero for a null entry; units
 * 020b0b5c subtract it from the mode-one query results. */
s32 func_0204ab14(const Unk02049bacEntry *entry)
{
    return entry == 0 ? 0 : entry->modeOneBase;
}

/** Return the entry's mode-zero limit word, or zero for a null entry; units
 * 020aa118 and 020b0b5c subtract it from the mode-zero query results. */
s32 func_0204ab98(const Unk02049bacEntry *entry)
{
    return entry == 0 ? 0 : entry->modeZeroLimit;
}

/** Clear the two words at +0x38 that func_0204ae84 initializes together. */
void func_0204ae74(Unk02049bacWork *work)
{
    work->unk_038 = 0;
    work->unk_03c = 0;
}

/** Install the manager alias in the inner work; a null resource work is ignored. */
void func_0204af70(Unk02049bacWork *work, void *manager)
{
    if (work != 0) {
        work->inner->manager = manager;
    }
}

/** Select a record in the inner work's file table; forwards the index unchanged. */
u32 func_0204afe0(Unk02049bacWork *work, s32 index)
{
    return func_02039bb4(work->inner, index);
}

/** Advance the inner work's script once through the opcode dispatch. */
s32 func_0204b044(Unk02049bacWork *work)
{
    return Unk039bb4_Thunk_0203ab84(work->inner);
}

/** Return the resource work's active state, or zero for a null work; unit
 * 02095560 stops its phase transition when this result is zero. */
s32 func_0204b404(const Unk02049bacWork *work)
{
    return work == 0 ? 0 : work->state;
}

/** Copy the second coordinate pair into the caller's buffer used by unit 020eed24. */
void func_02049c58(const Unk02049bacPairSource *source, Unk02049bacPair *out)
{
    *out = source->secondPair;
}

/** Copy the position at +0x10 into unit 0209d060's caller-owned vector. */
void func_02049ca4(const Unk02049bacPairSource *source, Unk02049bacPosition *out)
{
    *out = source->positions[0];
}

/** Copy the alternate position at +0x1c into unit 0209d060's vector. */
void func_02049cd4(const Unk02049bacPairSource *source, Unk02049bacPosition *out)
{
    *out = source->positions[1];
}

/** Read the record word at +0x10 or zero for null. Units 020aa118 and 020ea208
 * use it as the mode-indexed first operation query. */
s32 func_0204a1d0(const Unk02049bacEntry *entry, s32 index)
{
    return entry == 0 ? 0 : entry->records[index].unk_010;
}

/** Read the record word at +8 or zero for null. Units 020aa118 and 020ea208
 * use it as the mode-indexed second operation query. */
s32 func_0204a1e8(const Unk02049bacEntry *entry, s32 index)
{
    return entry == 0 ? 0 : entry->records[index].unk_008;
}

/** Read the unsigned record byte at +7 or zero for null, with the same
 * mode-indexed stride as the word queries. */
u32 func_0204a200(const Unk02049bacEntry *entry, s32 index)
{
    return entry == 0 ? 0 : entry->records[index].unk_007;
}

/** Read the unsigned record byte at +0xc or zero for null, with the same
 * mode-indexed stride as the word queries. */
u32 func_0204a218(const Unk02049bacEntry *entry, s32 index)
{
    return entry == 0 ? 0 : entry->records[index].unk_00c;
}

/** Read the leading record word or zero for null. Unit 020ea208 supplies index 0 or 1. */
s32 func_0204a160(const Unk02049bacEntry *entry, s32 index)
{
    return entry == 0 ? 0 : entry->records[index].value;
}

/** Read the unsigned byte at record +6 or zero for null. The caller selects record 0 or 1. */
u32 func_0204a178(const Unk02049bacEntry *entry, s32 index)
{
    return entry == 0 ? 0 : entry->records[index].unk_006;
}

/** Sign-extend the halfword at +0x1b4 for unit 020afc28, returning zero for null. */
s32 func_0204a230(const Unk02049bacEntry *entry)
{
    return entry == 0 ? 0 : entry->unk_1b4;
}

/** Test the word at +0x2a8. Unit 02044904 checks the entry before calling. */
int func_0204a870(const Unk02049bacEntry *entry)
{
    return entry->work.inner != 0;
}

/** Borrowed prefix of the 0xa24-byte context allocated by func_0204b4e0. The
 * two 225-byte (45 cells per row over 40 rows = 1800 bits; the 45 stride is
 * used by func_0204b414 and func_0204b7a8, the 40 rows match rows[40]) bitmaps at +0x6f2 and +0x7d3 are the only large members
 * read here; the 64- and 32-byte blocks after them are reset by func_0204b518. */
typedef struct Unk02049bacContext {
    u32 unk_000;
    u32 unk_004;
    s32 unk_008;
    s16 unk_00c;
    s16 unk_00e;
    s16 unk_010;
    u16 rows[40]; /* per-row counts of ungrouped cells; 40 rows from the 0x50 gap */
    u16 groupRows[3][7][40]; /* [sub][group - 1][row]; outer size from the gap to bitmapA */
    u8 bitmapA[225];
    u8 bitmapB[225];
    u8 block_8b4[64];
    u8 block_8f4[64];
    u8 block_934[64];
    u8 block_974[64];
    u8 block_9b4[32];
    u8 block_9d4[32];
    u8 block_9f4[32];
    s32 unk_a14;
    s32 unk_a18;
    s32 unk_a1c;
    u8 pad_a20[4];
} Unk02049bacContext;

/** The global context pointer and its adjacent flag share one BSS symbol. */
typedef struct Unk02049bacGlobals {
    Unk02049bacContext *context;
    u32 flag;
} Unk02049bacGlobals;

extern Unk02049bacGlobals data_0215eea4;

/** Set the global flag beside the context pointer when requested by unit 0202f2a8. */
void func_0204b504(void)
{
    data_0215eea4.flag = 1;
}

/** Store the by-value vector in the alternate slot read by func_02049cd4. */
void func_02049cb8(Unk02049bacPairSource *source, Unk02049bacPosition position)
{
    source->positions[1] = position;
}

/** Borrow the context unless the adjacent flag is exactly one. */
Unk02049bacContext *func_0204b4c4(void)
{
    return data_0215eea4.flag == 1 ? 0 : data_0215eea4.context;
}

/** Set the context's leading word to one when a context is installed. */
void func_0204b6f4(void)
{
    Unk02049bacContext *context = data_0215eea4.context;
    if (context != 0) {
        context->unk_000 = 1;
    }
}

/** Read the unsigned halfword at +0x4 in record 0 or 1, returning zero for null. */
u32 func_0204a120(const Unk02049bacEntry *entry, s32 index)
{
    return entry == 0 ? 0 : entry->records[index].unk_004;
}

/** Read the unsigned halfword at +0xe in record 0 or 1, returning zero for null. */
u32 func_0204a140(const Unk02049bacEntry *entry, s32 index)
{
    return entry == 0 ? 0 : entry->records[index].unk_00e;
}

/** Read the unsigned halfword at +0x14 in record 0 or 1, returning zero for null. */
u32 func_0204a190(const Unk02049bacEntry *entry, s32 index)
{
    return entry == 0 ? 0 : entry->records[index].unk_014;
}

/** Read the unsigned halfword at +0x16 in record 0 or 1, returning zero for null. */
u32 func_0204a1b0(const Unk02049bacEntry *entry, s32 index)
{
    return entry == 0 ? 0 : entry->records[index].unk_016;
}

/** Clear only bit zero at +0x282 and report whether an entry was supplied. */
int func_0204a850(Unk02049bacEntry *entry)
{
    if (entry == 0) {
        return 0;
    }
    entry->flag_282 = 0;
    return 1;
}

/** Copy a byte range into caller-provided storage. */
extern void func_02008904(const void *source, void *destination, u32 size);
/** Look up a NUL-terminated name in the borrowed file directory. */
extern int func_02039c60(const u8 *file, const char *name);
/** Allocate the requested number of bytes for the global context. */
extern void *func_02052fe0(u32 size);
/** Release storage obtained from the context allocator. */
extern void func_020516d0(void *resource);

/** Test the entry value only when bit zero of the +0x27c word is set. */
int func_02049bac(const Unk02049bacEntry *entry, s32 value)
{
    return entry->flag_27c && entry->unk_26c == value;
}

/** Return a signed ratio in units of 1/1024. Zero takes precedence over equality. */
s32 func_02049d58(s32 numerator, s32 denominator)
{
    if (numerator == 0) {
        return 0;
    }
    if (numerator == denominator) {
        return 1024;
    }
    return (s32)((u32)numerator << 10) / denominator;
}

/** Merge the packed update at +0x17c only when both arguments exist. */
int func_0204a720(Unk02049bacEntry *entry, Unk04980cState *update)
{
    if (entry == 0) {
        return 0;
    }
    if (update == 0) {
        return 0;
    }
    func_0204980c(&entry->packed, update);
    return 1;
}

/** Negate the three packed axis bytes at +0x17c; a null entry returns zero.
 * The packed state declared in lib_02049620.h uses the same three axes. */
int func_0204a74c(Unk02049bacEntry *entry)
{
    s8 *axis;
    s32 i;
    if (entry == 0) {
        return 0;
    }
    axis = entry->packed.axis;
    for (i = 0; i < 3; i++) {
        axis[i] = -axis[i];
    }
    return 1;
}

/** Set the indexed bit in the flag bytes at +0x280; a null work is ignored.
 * Callers mark flags with indices 5 through 13 (units 020466a4, 02047338,
 * 02044904). */
void func_0204a780(Unk02049bacFlagSet *work, s32 bit)
{
    if (work == 0) {
        return;
    }
    work->bits[bit / 8] |= 1 << (bit % 8);
}

/** Test the bit cleared by func_0204a850, treating a missing entry as clear. */
int func_0204a82c(const Unk02049bacEntry *entry)
{
    if (entry == 0) {
        return 0;
    }
    return entry->flag_282 ? 1 : 0;
}

/** Report whether the entry is absent or currently in state one.
 * Evidence: func_0204a244 supplies the state and units 0204d1bc/020bbd6c
 * exclude entries whose result is nonzero. */
int func_0204a9ec(const Unk02049bacEntry *entry)
{
    if (entry == 0) {
        return 1;
    }
    switch (func_0204a244(entry)) {
    case 1:
        return 1;
    default:
        return 0;
    }
}

/** Clear the mode-one limit and set flag 4 / clear flag 3 for a non-null entry.
 * Unit 020aa118 calls this with 1 after recording the node state. */
int func_0204aa64(Unk02049bacEntry *entry, s32 value)
{
    if (entry == 0) {
        return 0;
    }
    if (value != 0) {
        entry->modeOneLimit = 0;
        entry->flag_282_4 = 1;
        entry->flag_282_3 = 0;
    }
    return 0;
}

/** Reset both mode limits and the mode-one base for a non-null entry, and clear
 * flags 3 and 4. Unit 02044904 resets manager slots through this. */
void func_0204aba8(Unk02049bacEntry *entry)
{
    if (entry == 0) {
        return;
    }
    entry->modeZeroLimit = 0;
    entry->modeOneBase = 0;
    entry->flag_282_3 = 0;
    entry->flag_282_4 = 0;
    entry->modeOneLimit = 0;
}

/** Snapshot the 48 bytes at +0x1e8 into the following block if present. */
int func_0204ac4c(Unk02049bacEntry *entry)
{
    if (entry == 0) {
        return 0;
    }
    func_02008904(&entry->block_1e8, &entry->block_218, sizeof(entry->block_218));
    return 1;
}

/** Clear the two 24-byte state slots at +0x1f0; a null work returns zero. */
int func_0204ac74(Unk02049bacStateSlots *work)
{
    s32 i;
    if (work == 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        work->slots[i].state = 0;
    }
    return 1;
}

/** Look up a script name and select the matching record. A missing name or a
 * failed lookup returns zero; otherwise the selection result is forwarded.
 * Evidence: func_0204b01c maps a name to an index and func_0204afe0 selects it. */
u32 func_0204aff0(Unk02049bacWork *work, const char *name)
{
    s32 index = func_0204b01c(work, name);
    if (index == -1) {
        return 0;
    }
    return func_0204afe0(work, index);
}

/** Look up a directory name, returning -1 when the work or file is absent. */
int func_0204b01c(const Unk02049bacWork *work, const char *name)
{
    if (work == 0) {
        return -1;
    }
    if (work->file == 0) {
        return -1;
    }
    return func_02039c60(work->file, name);
}

/** Release the work's allocation and clear its +0x28 word; null returns zero. */
int func_0204b3a0(Unk02049bacWork *work)
{
    if (work == 0) {
        return 0;
    }
    func_02053000(work->allocation);
    work->allocation = 0;
    work->unk_028 = 0;
    return 1;
}

/** Install a new context with access through func_0204b4c4 initially blocked. */
void func_0204b4e0(void)
{
    data_0215eea4.context = func_02052fe0(0xa24);
    data_0215eea4.flag = 1;
}

/** Release the global context and clear its pointer while preserving the flag. */
void func_0204b6d0(void)
{
    func_020516d0(data_0215eea4.context);
    data_0215eea4.context = 0;
}

/** Selector query used by func_0204ab24; returns the scaled value for the
 * requested selector, or zero for a null entry. */
extern s32 func_02049d80(const Unk02049bacEntry *entry, s32 selector);
/** Fill a byte range with a value (memset-like provider). */
extern void func_02008848(void *destination, s32 value, u32 size);
/** Resolve a borrowed header to its first work record. */
extern void *Unk039774_Unk_039b00(void *header);
/** Borrowed CampStatus record prefix; only the +5 kind byte is read. */
typedef struct Unk02049bacCampKind {
    u8 pad_000[5];
    u8 kind;
} Unk02049bacCampKind;
/** Resolve a CampStatus record by id. */
extern Unk02049bacCampKind *func_020a1428(u32 id);
/** Current CampStatus tier derived from the record field at +0x70. */
extern s32 Unk02ee5c_GetTierFromField70(void);

/** Report whether the entry is enabled, in state 6, and its +0x270 word equals
 * the supplied value. Evidence: `ldr [r0,#0x27c]` bit test, `cmp r2,#6`, then
 * `ldr [r0,#0x270]; cmp r0,r1`. */
int func_02049bd4(const Unk02049bacEntry *entry, s32 value)
{
    if (entry->flag_27c) {
        if (entry->unk_26c == 6) {
            return entry->unk_270 == value;
        }
    }
    return 0;
}

/* The original keeps two literal-pool words for data_0214343c even though both
 * branches read the same table. The C frontend merges identical relocations;
 * two extern "C" declarations in distinct C++ namespaces keep them separate
 * while still emitting the same unmangled symbol. See DEC-545. */
u16 func_02049fb4(const Unk02049bacEntry *entry, s32 index);
#pragma cplusplus on
namespace Unk02049bacTableA {
extern "C" {
extern u16 data_0214343c[];
}
}
namespace Unk02049bacTableB {
extern "C" {
extern u16 data_0214343c[];
}
}

/** Return the halfword table entry selected by the byte at entry + index +
 * 0x1c4, clamping values 4 and above to index 3; a null entry selects index 0.
 * Evidence: `ldrb r1,[r0,#0x1c4]; cmp r1,#4; movhs r1,#3; ldrh r0,[r0,r1,lsl#1]`
 * against data_0214343c. */
u16 func_02049fb4(const Unk02049bacEntry *entry, s32 index)
{
    u32 value;
    if (entry == 0) {
        return Unk02049bacTableA::data_0214343c[0];
    }
    value = entry->unk_1c4[index];
    if (value >= 4) {
        value = 3;
    }
    return Unk02049bacTableB::data_0214343c[value];
}
#pragma cplusplus off

/** Report whether the six-halfword ID list at +0x1b8 contains the supplied
 * value. The list is borrowed from the entry; the original does not guard a
 * null entry before dereferencing the list. */
int func_0204a0e8(Unk02049bacEntry *entry, s32 value)
{
    u16 *ids = func_0204a0d8(entry);
    s32 i;
    for (i = 0; i < 6; i++) {
        if (ids[i] == value) {
            return 1;
        }
    }
    return 0;
}

/** Test the indexed bit in the four flag bytes at +0x280; a null entry reads as
 * clear. Evidence: the signed /8 and %8 sequence followed by `tst`. */
int func_0204a7f4(const Unk02049bacFlagSet *work, s32 bit)
{
    if (work == 0) {
        return 0;
    }
    return (work->bits[bit / 8] & (1 << (bit % 8))) != 0;
}

/** Zero the two 48-byte blocks at +0x1e8 and +0x218 and return one; a null
 * entry returns zero. Evidence: two `func_02008848` calls with size 0x30. */
int func_0204aca4(Unk02049bacEntry *entry)
{
    if (entry == 0) {
        return 0;
    }
    func_02008848(&entry->block_1e8, 0, sizeof(entry->block_1e8));
    func_02008848(&entry->block_218, 0, sizeof(entry->block_218));
    return 1;
}

/** Report whether the selector-1 value is at most the mode-one base at +0x28c
 * plus the supplied value. Evidence: `bl func_02049d80` with selector 1, then
 * `ldr r1,[r5,#0x28c]; add r1,r1,r4; cmp r0,r1`. */
int func_0204ab24(const Unk02049bacEntry *entry, s32 value)
{
    if (entry == 0) {
        return 0;
    }
    return func_02049d80(entry, 1) <= entry->modeOneBase + value;
}

/** Return the CampStatus kind for the entry's +0x1d8 id, or the current tier
 * when the id is zero; a null entry returns zero. Evidence: `ldrh r0,
 * [r0,#0x1d8]; bl func_020a1428; ldrb r0,[r0,#5]` and the zero-id branch into
 * Unk02ee5c_GetTierFromField70. */
s32 func_0204add4(const Unk02049bacEntry *entry)
{
    if (entry == 0) {
        return 0;
    }
    if (entry->unk_1d8 != 0) {
        return func_020a1428(entry->unk_1d8)->kind;
    }
    return Unk02ee5c_GetTierFromField70();
}

/** Install the borrowed header at +4 and the mode word at +8, then resolve the
 * header's first record into +0x14; returns one when resolution succeeds.
 * Evidence: `stmib r4,{r1,r2}` followed by `bl Unk039774_Unk_039b00` and
 * `str r0,[r4,#0x14]`. */
int func_0204af3c(Unk02049bacWork *work, void *header, s32 mode)
{
    if (work != 0 && header != 0) {
        work->file = (const u8 *)header;
        work->unk_008 = mode;
        work->inner = Unk039774_Unk_039b00((void *)work->file);
        if (work->inner != 0) {
            return 1;
        }
    }
    return 0;
}

/** Read the leading word of the 12-byte record selected by an index in 0..26.
 * An out-of-range index or null table returns zero. Unit 0204d1bc divides by
 * the result and unit 020ab1b8 multiplies by it. The boolean local preserves
 * the original conditional-move schedule (as in Unk0b28e4_GetEntry34). */
s32 func_02049f24(const Unk02049f24Table *table, s32 index)
{
    u32 ok = index >= 0;
    if (ok == 0) {
        return 0;
    }
    ok = index < 27;
    if (ok == 0) {
        return 0;
    }
    if (table == 0) {
        return 0;
    }
    return table->records[index].value;
}

/** Clear the indexed bit in the four flag bytes at +0x280; a null work is
 * ignored. The u8 mask keeps the original byte-width complement sequence. */
void func_0204a7b4(Unk02049bacFlagSet *work, s32 bit)
{
    u8 mask;
    if (work == 0) {
        return;
    }
    mask = 1 << (bit % 8);
    work->bits[bit / 8] &= ~mask;
}

/** Store the mode-one limit and set flag 3 / clear flag 4 for a non-null entry
 * and nonzero value; returns one when the stored value is exactly one. */
int func_0204aa28(Unk02049bacEntry *entry, s32 value)
{
    if (entry == 0) {
        return 0;
    }
    if (value == 0) {
        return 0;
    }
    entry->modeOneLimit = value;
    entry->flag_282_3 = 1;
    entry->flag_282_4 = 0;
    return value == 1;
}

/** Resolve the mode-one limit: flag 3 returns the stored +0x288 limit, flag 4
 * returns zero, and otherwise the entry's +0x170 state is returned. A null
 * entry returns zero. */
s32 func_0204aa98(const Unk02049bacEntry *entry)
{
    if (entry == 0) {
        return 0;
    }
    if (entry->flag_282_3) {
        return entry->modeOneLimit;
    }
    if (entry->flag_282_4) {
        return 0;
    }
    return func_0204a244(entry);
}

/** Mark flag 3 when value is nonzero, validate the mode-one increment through
 * func_0204ab24, then add value to the mode-one base; returns the validation
 * result. A null entry returns zero. */
int func_0204aad4(Unk02049bacEntry *entry, s32 value)
{
    int ok;
    if (entry == 0) {
        return 0;
    }
    if (value != 0) {
        func_0204a780((Unk02049bacFlagSet *)entry, 3);
    }
    ok = func_0204ab24(entry, value);
    entry->modeOneBase += value;
    return ok;
}

/** Validate a mode-zero increment; defined later in the same delinked unit. */
extern int func_0204abd8(Unk02049bacEntry *entry, s32 value);

/** Mark flag 2 when value is nonzero, validate the mode-zero increment through
 * func_0204abd8, then add value to the mode-zero limit; returns the validation
 * result. A null entry returns zero. */
int func_0204ab58(Unk02049bacEntry *entry, s32 value)
{
    int ok;
    if (entry == 0) {
        return 0;
    }
    if (value != 0) {
        func_0204a780((Unk02049bacFlagSet *)entry, 2);
    }
    ok = func_0204abd8(entry, value);
    entry->modeZeroLimit += value;
    return ok;
}

/** Select the first MTBL child of the resource at work +0x10. */
extern void *func_0204fe68(const void *resource, u32 index);
/** Resolve the selected MTBL child's id to a borrowed entry. */
extern void *func_0204fed8(const void *resource, u32 id);

/** Resolve the first MTBL child of the resource at work +0x10 and look up the
 * supplied key; a null work or resource returns zero. Unit 0203aae8 passes a
 * kind-0 object and a key. */
void *func_0204b3cc(Unk02049bacWork *work, s32 key)
{
    if (work == 0) {
        return 0;
    }
    if (work->allocation == 0) {
        return 0;
    }
    return func_0204fed8(func_0204fe68(work->allocation, 0), key);
}

/** Report the global context state: one when no context is installed, zero
 * when its first word is nonzero, otherwise whether its second word is
 * nonzero. Units 02030240 and 0202f2a8 gate transitions on this result. */
int func_0204b710(void)
{
    Unk02049bacContext *context = data_0215eea4.context;
    if (context == 0) {
        return 1;
    }
    if (context->unk_000 != 0) {
        return 0;
    }
    return context->unk_004 != 0;
}

/** Read the +4 word of a 27-entry table record; an out-of-range index or null
 * table returns zero. Companion of func_02049f24 with the same guards. */
s32 func_02049f6c(const Unk02049f24Table *table, s32 index)
{
    u32 ok = index >= 0;
    if (ok == 0) {
        return 0;
    }
    ok = index < 27;
    if (ok == 0) {
        return 0;
    }
    if (table == 0) {
        return 0;
    }
    return table->records[index].unk_008;
}

/** Report whether the entry's state (func_0204a244) is 1, 2, 5, 7 or 11 while
 * flag 5 (func_0204a7f4) is clear. */
int func_0204a254(Unk02049bacEntry *entry)
{
    if (func_0204a7f4((const Unk02049bacFlagSet *)entry, 5) == 0) {
        switch (func_0204a244(entry)) {
        case 1:
        case 2:
        case 5:
        case 7:
        case 11:
            return 1;
        }
    }
    return 0;
}

/** Clear the 64-byte resource work and set its defaults (+8 = -1, +0x18 = 1). */
void func_0204ae84(Unk02049bacWork *work)
{
    if (work == 0) {
        return;
    }
    func_02008848(work, 0, sizeof(*work));
    work->unk_000 = 0;
    work->unk_008 = -1;
    work->unk_018 = 1;
    work->state = 0;
    work->unk_028 = 0;
    work->unk_02c = 0;
    func_0204ae74(work);
}

/** Release the inner work installed by func_0204af3c. */
extern void Unk039774_Unk_039b10(Unk02049bacInnerWork *work);

/** Release the resource work at +0x294.
 * Clears an installed inner work, the allocation (func_0204b3a0) and, when the
 * +0 word marks the file as owned, the file. A null work returns zero. */
int func_0204af80(Unk02049bacWork *work)
{
    if (work == 0) {
        return 0;
    }
    if (work->inner != 0) {
        Unk039774_Unk_039b10(work->inner);
        work->inner = 0;
    }
    work->unk_00c = 0;
    func_0204b3a0(work);
    if (work->unk_000 != 0 && work->file != 0) {
        func_02053000((void *)work->file);
        work->file = 0;
    }
    return 1;
}

/** Reset an entry: release its resource work when an inner work is installed,
 * clear all 0x2e0 bytes, then clear the 12-byte slot at +0x170 and the 6-byte
 * slot at +0x17c through the lib_02049620 helpers. */
void func_0204a884(Unk02049bacEntry *entry)
{
    if (func_0204a870(entry) != 0) {
        func_0204af80(&entry->work);
        func_0204ae84(&entry->work);
    }
    func_02008848(entry, 0, sizeof(*entry));
    func_020497ac((Unk049620Slot12 *)&entry->block);
    func_020497fc((Unk049620Slot6 *)&entry->packed);
}

/** Called with 0 before the allocation is replaced; paired with func_02052f68. */
extern void func_02052f58(s32 value);
/** Called on both exits of func_0204b344 after func_02052f58. */
extern void func_02052f68(void);
/** Produce the new allocation from the caller's source and the +0xc size. */
extern void *func_02095a60(void *source, u32 size);

/** Replace the work's allocation with one built from source; returns one on
 * success and zero for a null work or a failed build. */
int func_0204b344(Unk02049bacWork *work, void *source)
{
    void *allocation;
    func_02052f58(0);
    if (work != 0) {
        func_02053000(work->allocation);
        work->allocation = 0;
        allocation = func_02095a60(source, work->unk_00c);
        work->allocation = allocation;
        if (allocation != 0) {
            func_02052f68();
            return 1;
        }
    }
    func_02052f68();
    return 0;
}

/** Returns -1 when no request is pending (only that case proceeds). */
extern s32 func_0204ca1c(void);
extern void Unk04bb9c_Unk_04c404(int x, int y);

/** In context mode 2 with nothing pending, pass the signed halfwords at
 * +0xc/+0xe to Unk04bb9c_Unk_04c404 when both are non-negative; otherwise
 * drop the mode to 0. */
void func_0204b678(void)
{
    Unk02049bacContext *context;
    s32 x;
    s32 y;
    if (data_0215eea4.context->unk_008 != 2) {
        return;
    }
    if (func_0204ca1c() != -1) {
        return;
    }
    context = data_0215eea4.context;
    x = context->unk_00c;
    if (x < 0 || (y = context->unk_00e) < 0) {
        context->unk_008 = 0;
        return;
    }
    Unk04bb9c_Unk_04c404(x, y);
}

/** Borrowed origin record: the bytes at +8/+9 are subtracted from x/y. */
typedef struct Unk02049bacOrigin {
    u8 pad_000[8];
    u8 x;
    u8 y;
} Unk02049bacOrigin;

/** Borrowed GameState body prefix; only the origin pointer at +0x23c is read. */
typedef struct Unk02049bacBody {
    u8 pad_000[0x23c];
    Unk02049bacOrigin *origin;
} Unk02049bacBody;

extern Unk02049bacBody *GameState_GetBody(void);
extern void func_0204b7a8(s16 x, s16 y, s32 value);

/** Convert x/y to coordinates relative to the body's origin and forward them
 * with value to func_0204b7a8 when both are non-negative. */
void func_0204b74c(s32 x, s32 y, s32 value)
{
    s16 dx = x - GameState_GetBody()->origin->x;
    s16 dy = y - GameState_GetBody()->origin->y;
    if (dx < 0 || dy < 0) {
        return;
    }
    func_0204b7a8(dx, dy, value);
}

/** Return the running count of record `selector` (0..26) adjusted for the entry's
 * state: selectors 8..25 are doubled in state 2, scaled by 3/2 in state 4 and
 * divided by 3 in state 7, and (again only selectors 8..25) halved while flag
 * bit 0 of +0x280 is set.
 * Selectors 0 and 1 are further limited by func_02049f24. Evidence: the
 * `cmp #27` index guard, the 12-byte stride from +0x2c, the func_0204a244
 * state compares and the 0x55555556/0x51eb851f division constants. */
s32 func_02049d80(const Unk02049bacEntry *entry, s32 selector)
{
    s32 value;
    s32 cap;
    u32 ok = selector >= 0;
    if (ok == 0) {
        return 0;
    }
    ok = selector < 27;
    if (ok == 0) {
        return 0;
    }
    if (entry == 0) {
        return 0;
    }
    value = entry->counts.records[selector].current;
    switch (selector) {
    case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
    case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
        switch (func_0204a244(entry)) {
        case 2:
            value *= 2;
            break;
        case 7:
            value /= 3;
            break;
        case 4:
            value = value * 3 / 2;
            break;
        }
        break;
    }
    if (func_0204a7f4((const Unk02049bacFlagSet *)entry, 0)) {
        switch (selector) {
        case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
            value = value * 50 / 100;
            break;
        }
    }
    if ((u32)selector <= 1) {
        cap = func_02049f24(&entry->counts, selector);
        if (cap < value) {
            value = cap;
        }
    }
    return value;
}

/** Resolve a selector against the packed state at +0x17c. Returns the scaled
 * ratio of the selector value to the per-index count; out-of-range selectors
 * or a missing entry return zero. Evidence: the `movs`/`movpl` index guard,
 * the `cmp #27` bound, then `func_02049d80` and `func_02049f24` feeding
 * `func_02049d58`. */

s32 func_02049ce8(const Unk02049bacEntry *entry, s32 index)
{
    u32 ok = index >= 0;
    s32 value;
    if (ok == 0) {
        return 0;
    }
    ok = index < 27;
    if (ok == 0) {
        return 0;
    }
    if (entry == 0) {
        return 0;
    }
    value = func_02049d80(entry, index);
    return func_02049d58(value, func_02049f24((const Unk02049f24Table *)entry, index));
}

extern int func_020654cc(void);
extern int func_02065cd0(void);
extern void func_02065c80(void);
extern void func_020655b4(int flag);
extern int func_0206557c(void);
extern int func_0206559c(void);
extern int Unk0a23f4_IsField210Zero(void);
extern int Unk09d42c_Unk_09e274(void);
extern int Unk04bb9c_IsCtxUnk8Clear(void);
extern int Unk0de678_Thunk_02124e04(void);
extern int Unk116598_Unk_116804(void);
extern int Unk116598_Thunk_021172fc(void);
extern int ImageObj_Unk_077708(void);
extern int Unk0fc584_Unk_0fc7f4(void);
extern void Unk0fc584_Unk_0fc84c(int value);
extern int Unk0fc584_IsFieldCZero(void);
extern int Unk11fc20_IsState4(void);

/** Add a signed delta to the running count of record `index` (0..26), clamping
 * to [0, cap] where the cap is func_02049f24. A null entry or bad index returns
 * zero. When record 0 drops to zero or below, a fresh state block built by
 * Unk0afc28_Unk_0b0930(0, 0, 1) is applied through func_0204a2c0. Evidence: the
 * 12-byte stride from +0x2c, the clamp against func_02049f24 and the call. */
int func_02049fec(Unk02049bacEntry *entry, s32 index, s32 delta)
{
    Unk02049f24Record *record;
    s32 total;
    u32 ok = index >= 0;
    if (ok == 0) {
        return 0;
    }
    ok = index < 27;
    if (ok == 0) {
        return 0;
    }
    if (entry == 0) {
        return 0;
    }
    record = &entry->counts.records[index];
    total = record->current + delta;
    if (total >= func_02049f24(&entry->counts, index)) {
        record->current = func_02049f24(&entry->counts, index);
    } else if (total <= 0) {
        record->current = 0;
    } else {
        /* same value as `total`; the += form is what the original's load/add/store sequence needs */
        record->current += delta;
    }
    if (index == 0 && record->current <= 0) {
        Unk02049bacStateBlock block;
        Unk0afc28_Unk_0b0930(&block, 0, 0, 1);
        func_0204a2c0(entry, &block);
    }
    return 1;
}

/** Clear the state slot at +0x170 when the supplied mode is in 1..11 and
 * matches the entry state while func_0204a254 accepts it. Always clears the
 * 12-byte slot afterwards and clears selector 20 when the packed b6 field is
 * set; a mode outside the range returns zero without touching the entry.
 * Evidence: `cmp r5,#1` / `cmp r5,#11` range guard, `bl func_0204a244`,
 * `bl func_0204a254`, then `add r4,r6,#0x170` and `bl func_020497ac`. */
int func_0204a3c4(Unk02049bacEntry *entry, s32 mode)
{
    Unk049620Slot12 *slot = 0;
    if (mode >= 1 && mode <= 11) {
        slot = (Unk049620Slot12 *)&entry->block.state;
        if (func_0204a244(entry) == mode) {
            if (func_0204a254(entry) != 0) {
                func_0204ac74((Unk02049bacStateSlots *)entry);
            }
        }
    }
    if (slot != 0) {
        func_020497ac(slot);
        if (entry->packed.b5 != 0) {
            func_0204a714(entry, 20);
        }
        return 1;
    }
    return 0;
}

/** Query one field of the packed block at +0x17c: selectors 12..14 return the
 * signed axis byte, 15..21 return whether the corresponding two/three-bit field
 * is set (selectors 18/19 count only the values 1 and 3, selector 20 only
 * 1..3). Evidence: `sub r1,#12; cmp #9` jump table and the lsl/lsr field masks. */
s32 func_0204a44c(const Unk02049bacEntry *entry, u32 selector)
{
    const Unk04980cState *packed = &entry->packed;
    s32 result = 0;
    switch (selector) {
    case 12:
    case 13:
    case 14:
        result = packed->axis[selector - 12];
        break;
    case 15:
        if (packed->b0 != 0) {
            result = 1;
        }
        break;
    case 16:
        if (packed->b1 != 0) {
            result = 1;
        }
        break;
    case 17:
        if (packed->b2 != 0) {
            result = 1;
        }
        break;
    case 18:
        switch (packed->b3) {
        case 1:
        case 3:
            result = 1;
        }
        break;
    case 19:
        switch (packed->b4) {
        case 1:
        case 3:
            result = 1;
        }
        break;
    case 20:
        if (packed->b5 != 0) {
            if (packed->b5 < 4) {
                result = 1;
            }
        }
        break;
    case 21:
        if (packed->b6 != 0) {
            result = 1;
        }
        break;
    }
    return result;
}

/** Set the two-bit packed field selected by 15..19 to its "active" value:
 * selectors 15..17 store 2 in b0..b2, selectors 18 and 19 store 3 in b3/b4.
 * Other selectors are ignored. Evidence: `sub r1,r1,#15; cmp r1,#4` followed
 * by a five-entry jump table and the `bic`/`orr` halfword updates at +0x180. */
void func_0204a538(Unk02049bacEntry *entry, u32 selector)
{
    Unk04980cState *packed = &entry->packed;
    switch (selector) {
    case 15:
        packed->b0 = 2;
        break;
    case 16:
        packed->b1 = 2;
        break;
    case 17:
        packed->b2 = 2;
        break;
    case 18:
        packed->b3 = 3;
        break;
    case 19:
        packed->b4 = 3;
        break;
    }
}

/** Clear the field selected by 12..21 in the packed block at +0x17c: the axis
 * bytes for 12..14 and the seven bit fields at +0x180 for 15..21 (bic masks
 * 3, 0xc, 0x30, 0xc0, 0x300, 0x1c00, 0xe000). */
void func_0204a5c4(Unk02049bacEntry *entry, u32 selector)
{
    Unk04980cState *packed = &entry->packed;
    switch (selector) {
    case 12:
    case 13:
    case 14:
        packed->axis[selector - 12] = 0;
        break;
    case 15:
        packed->b0 = 0;
        break;
    case 16:
        packed->b1 = 0;
        break;
    case 17:
        packed->b2 = 0;
        break;
    case 18:
        packed->b3 = 0;
        break;
    case 19:
        packed->b4 = 0;
        break;
    case 20:
        packed->b5 = 0;
        break;
    case 21:
        packed->b6 = 0;
        break;
    }
}

/** Clear any packed field still holding its "completed" value: b0..b2 clear
 * when they equal 2, b3/b4 when they equal 3. Evidence: five independent
 * halfword read/modify/write blocks at +0x180 comparing 2,2,2,3,3. */
void func_0204a694(Unk02049bacEntry *entry)
{
    Unk04980cState *packed = &entry->packed;
    if (packed->b0 == 2) {
        packed->b0 = 0;
    }
    if (packed->b1 == 2) {
        packed->b1 = 0;
    }
    if (packed->b2 == 2) {
        packed->b2 = 0;
    }
    if (packed->b3 == 3) {
        packed->b3 = 0;
    }
    if (packed->b4 == 3) {
        packed->b4 = 0;
    }
}

/** Reset an entry's transient state. When it is enabled and its leading
 * byte-2 value is 2 the entry is cleared with func_0204a884 and zero is
 * returned. Otherwise the two bytes at +0x280 are zeroed and, if `reset` is
 * set, the +0x1e0 counter is bumped and the packed and state blocks are
 * reinitialised through func_02049998/func_02049a58 (and func_020497ac when
 * func_020b0974 reports success). Always returns one on that path. */
int func_0204a8cc(Unk02049bacEntry *entry, int reset)
{
    if (func_0204a9ec(entry) != 0 && ((entry->counts.kindWord >> 16) & 0xff) == 2) {
        func_0204a884(entry);
        return 0;
    }
    if (reset != 0) {
        entry->unk_1e0++;
    }
    func_02008848(entry->unk_280, 0, 2);
    if (reset != 0) {
        func_02049998(&entry->packed);
        func_02049a58(&entry->block);
        if (func_020b0974(entry) != 0) {
            func_020497ac((Unk049620Slot12 *)&entry->block);
        }
    }
    return 1;
}

/** Decide whether the entry accepts the supplied mode value. A null entry
 * returns one. States 1 and 7 accept unconditionally, states 2, 5 and 11
 * accept only a zero value, and every other state accepts when the selector-0
 * value is nonpositive. Evidence: `cmp r0,#11` with a twelve-entry jump table
 * into three exits and the trailing `bl func_02049d80` compare. */
int func_0204a968(Unk02049bacEntry *entry, s32 value)
{
    if (entry == 0) {
        return 1;
    }
    switch (func_0204a244(entry)) {
    case 1:
    case 7:
        return 1;
    case 2:
    case 5:
    case 11:
        if (value == 0) {
            return 1;
        }
        break;
    }
    return func_02049d80(entry, 0) <= 0;
}

/** Validate the mode-zero increment against the entry's resolved mode-one
 * limit. A null entry returns zero; when func_0204a9ec or func_0204aa98
 * reports a completed state the value must be zero, otherwise the selector-0
 * value must not exceed the +0x284 limit plus the increment. Evidence:
 * `bl func_0204a9ec`, `bl func_0204aa98` compare with 1, then
 * `bl func_02049d80` against `ldr [r5,#0x284]; add; cmp`. */
int func_0204abd8(Unk02049bacEntry *entry, s32 value)
{
    if (entry == 0) {
        return 0;
    }
    if (func_0204a9ec(entry) != 0) {
        return value == 0;
    }
    if (func_0204aa98(entry) == 1) {
        return value == 0;
    }
    return func_02049d80(entry, 0) <= entry->modeZeroLimit + value;
}

/** Borrowed provider record; only the two-bit rank at +0x26 is observed. */
typedef struct Unk02049bacRanked {
    u8 pad_000[0x26];
    u16 rank : 2;
    u16 rest : 14;
} Unk02049bacRanked;

/** Resolve a resource id to its provider record. */
extern Unk02049bacRanked *func_020cb21c(u32 id);

/** Scan the six ids at +0x1b8 and return the resolved record with the highest
 * nonzero two-bit rank at +0x26, keeping the first on ties; ids that are zero,
 * fail to resolve, or rank zero are skipped. A null result means none ranked.
 * Evidence: the six-iteration `ldrh` loop over +0x1b8, `bl func_020cb21c`, the
 * `ldrh [r0,#0x26]` masked by `lsl#30`/`lsr#30`, and the `bls` tie break. */
Unk02049bacRanked *func_0204ae08(Unk02049bacEntry *entry)
{
    u16 *ids = &entry->firstId;
    Unk02049bacRanked *best = 0;
    s32 i;
    for (i = 0; i < 6; i++) {
        Unk02049bacRanked *record;
        u32 rank;
        if (ids[i] == 0) {
            continue;
        }
        record = func_020cb21c(ids[i]);
        if (record == 0) {
            continue;
        }
        rank = record->rank;
        if (rank == 0) {
            continue;
        }
        if (best != 0) {
            if (rank <= (u32)best->rank) {
                continue;
            }
        }
        best = record;
    }
    return best;
}

/** Resolve the supplied source to a borrowed header. */
extern void *func_02051610(const void *source);

/** Rebuild the resource work from the supplied source. A zero mode enters the
 * critical section before teardown; the old work is released, the source is
 * resolved, and func_0204af3c installs the header and mode. Every path leaves
 * the critical section. A null work/source or an unresolved header returns
 * zero. Evidence: `movs r4,r2` gating `func_02052f58`, `bl func_0204af80`,
 * `bl func_02051610`, `str #1,[r6]`, then `func_0204af3c` and the paired
 * `func_02052f68` on both exits. */
int func_0204aecc(Unk02049bacWork *work, const void *source, s32 mode)
{
    void *header;
    int result;
    if (mode == 0) {
        func_02052f58(0);
    }
    if (work != 0 && source != 0) {
        func_0204af80(work);
        header = func_02051610(source);
        if (header != 0) {
            work->unk_000 = 1;
            result = func_0204af3c(work, header, mode);
            func_02052f68();
            return result;
        }
    }
    func_02052f68();
    return 0;
}

/** Mark the cell (x, y) of a 45-column grid as seen. The cell number selects a
 * byte and bit; the bit goes into the first bitmap when `id` equals the work
 * area's halfword at +0x35c and into the second bitmap otherwise. Does nothing
 * without a context. Evidence: the `x + y * 45` smlabb and the two bitmaps. */
void func_0204b414(u32 id, s16 x, s16 y)
{
    u16 n;
    u32 byte;
    u32 bit;
    u8 *p;
    if (data_0215eea4.context == 0) {
        return;
    }
    /* byte/bit are the /8 and %8 halves of the cell index, written as shifts to match the
     * original's shift sequence; the two bitmap arms differ because the ROM branch layout does. */
    n = x + y * 45;
    byte = ((u32)n << 13) >> 16;
    bit = (u16)(n - (byte << 3));
    if (id == Unk02e000_GetWorkArea()->unk_35c) {
        p = &data_0215eea4.context->bitmapA[byte];
        if (((*p >> bit) & 1) != 0) {
            return;
        }
        *p += 1 << bit;
    } else {
        p = &data_0215eea4.context->bitmapB[byte];
        if (((*p >> bit) & 1) == 0) {
            *p += 1 << bit;
        }
    }
}

/** Reinitialise the global context for stage `id`: when the pending flag is
 * set it is cleared and func_0204cbac runs, then the counters, the two
 * -1-filled and two zero-filled 64-byte blocks and the three 32-byte blocks are
 * reset and func_0204b66c is called. Finally marks +0xa14 as -1 and +0xa18 as 1
 * and returns the context. */
Unk02049bacContext *func_0204b518(int id)
{
    if (data_0215eea4.flag != 0) {
        data_0215eea4.flag = 0;
        func_0204cbac(id);
        data_0215eea4.context->unk_000 = 0;
        data_0215eea4.context->unk_004 = 0;
        data_0215eea4.context->unk_a1c = 0;
        data_0215eea4.context->unk_008 = 0;
        data_0215eea4.context->unk_00c = 0;
        data_0215eea4.context->unk_00e = 0;
        data_0215eea4.context->unk_010 = 0;
        func_020119c0(data_0215eea4.context->block_8b4, -1, 64);
        func_02008644(0, data_0215eea4.context->block_8f4, 64);
        func_02008644(0, data_0215eea4.context->block_934, 64);
        func_020119c0(data_0215eea4.context->block_974, -1, 64);
        func_02008848(data_0215eea4.context->block_9b4, 0, 32);
        func_02008848(data_0215eea4.context->block_9d4, 0, 32);
        func_02008848(data_0215eea4.context->block_9f4, 0, 32);
        func_0204b66c(id);
    }
    data_0215eea4.context->unk_a14 = -1;
    data_0215eea4.context->unk_a18 = 1;
    return data_0215eea4.context;
}

/* Defined last on purpose: placing it above func_02049fec drops that caller below 100%. */
/** Install a new state block (state 1..11) into the entry when the entry
 * accepts it: copies the 12-byte block to +0x170, updates the flag bits and,
 * for states 5 and 11, switches the +0x1f0 mode word to 10; state 1 also
 * zeroes the first record count and clears the packed block. Returns one on
 * success and zero for a null argument or an out-of-range state. */
int func_0204a2c0(Unk02049bacEntry *entry, const Unk02049bacStateBlock *src)
{
    Unk02049bacStateBlock *block;
    if (entry == 0) {
        return 0;
    }
    if (src == 0) {
        return 0;
    }
    if (src->state >= 1 && src->state <= 11) {
        if (func_0204a254(entry) != 0) {
            func_0204ac74((Unk02049bacStateSlots *)entry);
        }
        block = &entry->block;
        *block = *src;
        func_0204a780((Unk02049bacFlagSet *)entry, 1);
        if (entry->packed.b5 != 0 && block->state != 9) {
            func_0204a714(entry, 20);
        }
        if (func_0204a968(entry, 0) != 0) {
            func_0204a7b4((Unk02049bacFlagSet *)entry, 0);
            func_0204ac74((Unk02049bacStateSlots *)entry);
            if (func_0204a7f4((Unk02049bacFlagSet *)entry, 5) == 0) {
                switch (block->state) {
                case 5:
                case 11:
                    entry->block_1e8.unk_008 = 10;
                    break;
                }
            }
        }
        if (block->state == 1) {
            entry->counts.records[0].current = 0;
            func_020497fc((Unk049620Slot6 *)&entry->packed);
        }
        return 1;
    }
    return 0;
}

/** Map the +0x1f0 mode word to a result code. Flag 0 set in mode 2 gives 13;
 * flag 6 set or flag 4 clear gives 18; otherwise modes 1/7/2/3/5/6 give 7 or 9
 * (from func_0204a160), 8, 13, 11 or 12 (from the +0x1d8 halfword), 10 and the
 * five-bit kind of the record keyed by +0x1f4, and everything else gives 18.
 * Evidence: the eight-entry jump table after `cmp r4,#7`. */
int func_0204ace4(Unk02049bacEntry *entry)
{
    s32 mode = entry->block_1e8.unk_008;
    if (mode == 2 && func_0204a7f4((Unk02049bacFlagSet *)entry, 0) != 0) {
        return 13;
    }
    if (func_0204a7f4((Unk02049bacFlagSet *)entry, 6) != 0 || func_0204a7f4((Unk02049bacFlagSet *)entry, 4) == 0) {
        return 18;
    }
    switch (mode) {
    case 1:
        return func_0204a160(entry, 0) == 0 ? 7 : 9;
    case 7:
        return 8;
    case 2:
        return 13;
    case 3:
        return entry->unk_1d8 != 0 ? 12 : 11;
    case 5:
        return 10;
    case 6:
        return func_020cb1a0(entry->block_1e8.unk_00c)->kind;
    }
    return 18;
}

/** Run one step of the work's wait state machine (step word at +0x18).
 * Each step polls one external provider and returns to step 1 (or a follow-up
 * step) once it reports completion; steps 21 and 23 count down the +0x1c timer.
 * Step 1 polls the inner script; when it finishes, the allocation is released,
 * +0x20 is set and 0 is returned. Step 2 also returns 0; all other steps
 * return 1. Evidence: the 31-entry jump table on +0x18, the +0x38/+0x3c
 * callbacks and the func_0204b044/func_0204b3a0 calls. */
s32 func_0204b054(Unk02049bacWork *work)
{
    switch (work->unk_018) {
    case 1:
        switch (func_0204b044(work)) {
        case 1:
            break;
        case 2:
            func_0204b3a0(work);
            work->state = 1;
            return 0;
        }
        break;
    case 3:
    case 4:
        if (func_020654cc()) {
            work->unk_018 = 1;
        }
        break;
    case 28:
        if (func_02065cd0()) {
            work->unk_018 = 1;
        }
        break;
    case 30:
        if (func_02065cd0()) {
            func_02065c80();
            work->unk_018 = 1;
        }
        break;
    case 5:
    case 6:
        if (func_020654cc()) {
            work->unk_018 = 29;
        }
        break;
    case 29:
        if (func_02065cd0()) {
            func_020655b4(0);
            func_02065c80();
            work->unk_018 = 1;
        }
        break;
    case 9:
        if (func_0206557c()) {
            work->unk_018 = 10;
        }
        break;
    case 10:
        if (func_0206559c() == 1) {
            work->unk_018 = 1;
        }
        break;
    case 14:
        if (Unk0a23f4_IsField210Zero()) {
            work->unk_018 = 1;
        }
        break;
    case 15:
        if (Unk09d42c_Unk_09e274()) {
            work->unk_018 = 1;
        }
        break;
    case 16:
        if (Unk09d42c_Unk_09e274()) {
            work->unk_018 = 21;
        }
        break;
    case 17:
        if (Unk04bb9c_IsCtxUnk8Clear()) {
            work->unk_018 = 1;
        }
        break;
    case 18:
        if (Unk0de678_Thunk_02124e04()) {
            work->unk_018 = 21;
        }
        break;
    case 19:
        if (Unk116598_Unk_116804()) {
            work->unk_018 = 21;
        }
        break;
    case 20:
        if (Unk116598_Thunk_021172fc()) {
            work->unk_018 = 21;
        }
        break;
    case 7:
        if (work->unk_038 != 0 && work->unk_038(work) == 0) {
            break;
        }
        if (work->unk_03c != 0) {
            work->unk_03c(work);
        }
        func_0204ae74(work);
        work->unk_018 = 1;
        break;
    case 8:
        if (ImageObj_Unk_077708()) {
            work->unk_018 = 1;
        }
        break;
    case 21:
        if (work->timer < 1) {
            work->unk_018 = 1;
        }
        work->timer--;
        break;
    case 22:
        if (Unk0fc584_Unk_0fc7f4() == 0) {
            work->unk_018 = 23;
        }
        break;
    case 23:
        if (work->timer < 1) {
            Unk0fc584_Unk_0fc84c(0);
            work->unk_018 = 1;
        }
        work->timer--;
        break;
    case 24:
        if (func_0204b710()) {
            work->unk_018 = 1;
        }
        break;
    case 26:
        if (Unk0fc584_IsFieldCZero()) {
            work->unk_018 = 1;
        }
        break;
    case 27:
        if (Unk11fc20_IsState4()) {
            work->unk_018 = 1;
        }
        break;
    case 2:
        return 0;
    }
    return 1;
}

/** Borrowed game-state prefix: the map owner passed to Unk02f2a8_Unk_034970
 * begins at +4 (its size is not established here). */
typedef struct Unk02049bacGameState {
    u32 unk_000;
    u8 map[4];
} Unk02049bacGameState;

extern Unk02049bacGameState *GetGameState(void);
extern void *Unk02f2a8_Unk_034970(void *map, int x, int y);
extern u8 *Unk038fbc_Unk_039160(void *block, int x, int y);
extern int Unk04bb9c_IsKind02Or32to34(int kind);
extern int func_0204ca38(int kind);
extern int Unk02f078_TestFlag380(int flag);
extern void Unk02f078_SetFlag380(int flag);
extern u8 Unk04bb9c_Unk_04cbe8(int x, int y);
extern int Unk02f2a8_Unk_035c14(int value, int group);
extern int Unk02f2a8_GetRes36Unk1b(int value, int group);
extern u8 *Unk02e000_Call_02e4dc(int resource, int sub);
extern u8 *func_0202e4dc(int value);
extern void func_020352f4(int group, int sub);

/** Kind byte of the map cell at body-relative (x, y), or 0 when absent. */
static inline int Unk02049bac_CellKind(s16 x, s16 y)
{
    void *block = Unk02f2a8_Unk_034970(GetGameState()->map,
        x + GameState_GetBody()->origin->x, y + GameState_GetBody()->origin->y);
    u8 *cell = Unk038fbc_Unk_039160(block,
        x + GameState_GetBody()->origin->x, y + GameState_GetBody()->origin->y);
    return cell != 0 ? *cell : 0;
}

/** Record a visit to the body-relative cell (x, y). If Unk04bb9c_IsKind02Or32to34
 * excludes the cell's kind, return at once without touching bitmapA. Otherwise
 * mark the cell in the context's bitmapA (45 cells per row), raise the kind's
 * flag (func_0204ca38) through Unk02f078_SetFlag380, then record the cell: the
 * per-row ordinal of the cell among cells of the same group (or of ungrouped
 * cells) selects a bit in the bitmap returned by Unk02e000_Call_02e4dc /
 * func_0202e4dc, and a newly set bit is reported through func_020352f4.
 * Evidence: the 45-wide index into context +0x6f2, the row counts at
 * +0x12/+0x62 and the call sequence. */
void func_0204b7a8(s16 x, s16 y, s32 value)
{
    int kind = Unk02049bac_CellKind(x, y);
    s32 flag;
    s32 sub;
    s32 group;
    u16 count;
    s16 i;
    u16 index;
    u16 byte;
    u16 bit;
    u8 *p;

    if (Unk04bb9c_IsKind02Or32to34(kind)) {
        return;
    }
    /* byte/bit are the /8 and %8 halves of the index, written as shifts to
     * match the original's shift sequence. */
    index = y * 45 + x;
    byte = index >> 3;
    bit = index - (byte << 3);
    p = data_0215eea4.context->bitmapA;
    if (((p[byte] >> bit) & 1) == 0) {
        p[byte] += 1 << bit;
    }
    flag = func_0204ca38(kind);
    if (flag > 0 && !Unk02f078_TestFlag380(flag)) {
        Unk02f078_SetFlag380(flag);
    }
    count = 0;
    group = Unk04bb9c_Unk_04cbe8(x, y);
    if (group != 0) {
        sub = Unk02f2a8_Unk_035c14(value, group);
        if (y > 0) {
            count = data_0215eea4.context->groupRows[sub][group - 1][y - 1];
        }
        for (i = 0; i < x; i++) {
            int cellKind = Unk02049bac_CellKind(i, y);
            s32 cellGroup = Unk04bb9c_Unk_04cbe8(i, y);
            s32 cellSub = Unk02f2a8_Unk_035c14(value, cellGroup);
            if (!Unk04bb9c_IsKind02Or32to34(cellKind) && cellGroup != 0 && sub == cellSub) {
                count++;
            }
        }
        p = Unk02e000_Call_02e4dc(Unk02f2a8_GetRes36Unk1b(value, group), sub);
        byte = count >> 3;
        bit = count - (byte << 3);
        if ((p[byte] >> bit) & 1) {
            return;
        }
        p[byte] += 1 << bit;
        func_020352f4(group, sub);
    } else {
        if (y > 0) {
            count = data_0215eea4.context->rows[y - 1];
        }
        for (i = 0; i < x; i++) {
            if (!Unk04bb9c_IsKind02Or32to34(Unk02049bac_CellKind(i, y)) && Unk04bb9c_Unk_04cbe8(i, y) == 0) {
                count++;
            }
        }
        /* The original's `cmp #980; moveq #0` maps value 980 to 0 before the
         * func_0202e4dc lookup; why 980 is special is not established here. */
        if (value == 980) {
            value = 0;
        }
        p = func_0202e4dc(value);
        byte = count >> 3;
        bit = count - (byte << 3);
        if ((p[byte] >> bit) & 1) {
            return;
        }
        p[byte] += 1 << bit;
        func_020352f4(0, 0);
    }
}
