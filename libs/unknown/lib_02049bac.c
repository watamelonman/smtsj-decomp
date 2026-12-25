#include "types.h"

/** Borrowed entry prefix covering the state word, ID list and mode limits used
 * by units 02047788, 02044904, 020aa118 and 020b0b5c. */
typedef struct Unk02049bacEntry {
    u8 pad_000[0x170];
    s32 state;
    u8 pad_174[0x44];
    u16 firstId;
    u8 pad_1ba[0xca];
    s32 modeZeroLimit;
    s32 modeOneLimit;
    s32 modeOneBase;
    u8 pad_290[4];
    u8 stateStart;
} Unk02049bacEntry;

/** Borrowed pointer pair returned by func_0204a44c and filled by
 * func_02049c28; the callers treat both halfwords as signed coordinates. */
typedef struct Unk02049bacPair {
    u16 x;
    u16 y;
} Unk02049bacPair;

/** Entry prefix whose +4 pair is copied into a caller-owned pair. */
typedef struct Unk02049bacPairSource {
    u32 unk_000;
    Unk02049bacPair pair;
} Unk02049bacPairSource;

/** Borrowed work selected through the pointer at +0x14. The +0xe8 word is the
 * manager alias installed by func_0204af70; callers retain both objects. */
typedef struct Unk02049bacInnerWork {
    u8 pad_000[0xe8];
    void *manager;
} Unk02049bacInnerWork;

/** Borrowed resource work used by units 02095560, 02047c8c and 020ba678.
 * The +0x14 word selects the inner work, +0x20 is the active state and the two
 * words at +0x38 are cleared together during initialization. */
typedef struct Unk02049bacWork {
    u8 pad_000[0x14];
    Unk02049bacInnerWork *inner;
    u8 pad_018[0x08];
    s32 state;
    u8 pad_024[0x14];
    u32 unk_038;
    u32 unk_03c;
} Unk02049bacWork;

/** Borrowed resource prefix for the word passed to func_0204f158 by unit_0209ee4c. */
typedef struct Unk02049bacResource {
    u8 pad_000[0x28];
    u32 value;
} Unk02049bacResource;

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

/** Borrow the ID list at +0x1b8, preserving a missing entry as null. */
u16 *func_0204a0d8(Unk02049bacEntry *entry)
{
    return entry == 0 ? 0 : &entry->firstId;
}

/** Read the state compared against 7 in unit_02044904, or zero for null. */
s32 func_0204a244(const Unk02049bacEntry *entry)
{
    return entry == 0 ? 0 : entry->state;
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
    return &entry->stateStart;
}

/** Pass the ID from Unk04bb9c_GetCtxUnka20 through to the context handler. */
void func_0204b66c(int id)
{
    func_0204bb9c(id);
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
void func_0204afe0(Unk02049bacWork *work, s32 index)
{
    func_02039bb4(work->inner, index);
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
