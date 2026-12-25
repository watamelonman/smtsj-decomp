#include "types.h"

/** Borrowed entry prefix covering the state word and first ID used by unit_02047788. */
typedef struct Unk02049bacEntry {
    u8 pad_000[0x170];
    s32 state;
    u8 pad_174[0x44];
    u16 firstId;
    u8 pad_1ba[0xda];
    u8 stateStart;
} Unk02049bacEntry;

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
