#include "libs/unknown/lib_02060014.h"

/* Releases a record: skips it when its +2 byte marks it destroyed, otherwise
 * walks its +0x24 child, unlinks it from the +0x20/+0x24/+0x2c lists and sets
 * the destroyed byte. Defined in this unit; func_02061424 forwards to it. */
extern void func_020610f0(void *record);
/* Walks the slot's +0x1c record chain and invokes each live record's callback
 * with `record + 0x30` (see func_02061398 in this unit). */
extern void func_02061398(u32 slot);
/* Walks the slot's +0x1c record chain and releases every record through
 * func_020610f0 (see func_0206143c in this unit). */
extern void func_0206143c(u32 slot);
/* Frees the Unit125d84 resource owner's records and buffers; the owner is
 * embedded at +0xb0 of func_02060160's argument (src/game/unit_02125d84.c). */
extern void Unk125d84_Unk_125f0c(void *owner);

/* Recovers the record behind a public object pointer. Callbacks are invoked
 * with `record + 0x30` (func_02061398), so subtracting the header yields the
 * record that func_020610f0 releases. */
u8 *func_020611cc(u8 *publicObject)
{
    return publicObject - UNK060014_PUBLIC_OFFSET;
}

/* Returns the public object pointer of a record; inverse of func_020611cc and
 * used where an inner helper needs the handle passed to the callbacks. */
u8 *func_020611d4(u8 *record)
{
    return record + UNK060014_PUBLIC_OFFSET;
}

/* Releases the Unit125d84 resource owner embedded at +0xb0 of `owner`; the
 * tail call keeps func_02060160 at the original 16 bytes. */
void func_02060160(Unk060014Owner *owner)
{
    Unk125d84_Unk_125f0c((u8 *)owner + 0xb0);
}

/* Difference of the first word of two records. The subtraction is signed so
 * callers can use the result as an ordering key. */
s32 func_020614c4(const Unk060014Word *lhs, const Unk060014Word *rhs)
{
    return lhs->unk_0000 - rhs->unk_0000;
}

/* Clears the low nibble of the record's first word. The original keeps the
 * two masks as separate compound assignments (bic then and) instead of folding
 * them into one constant store, so the source keeps the same split. */
void func_020614b0(Unk060014Word *word)
{
    word->unk_0000 &= ~0x0f;
    word->unk_0000 &= 0x0f;
}

/* Releases the record behind a public object pointer; a null pointer is
 * ignored (many units call this while tearing down optional objects). */
void func_02061424(u8 *publicObject)
{
    if (publicObject == 0)
        return;
    func_020610f0(func_020611cc(publicObject));
}

/* Runs the per-slot callback walker over all slots of the shared slot table. */
void func_02061404(void)
{
    s32 slot;

    for (slot = 0; slot < UNK060014_SLOT_COUNT; slot++)
        func_02061398(slot);
}

/* Releases every record in every slot of the shared slot table. */
void func_0206146c(void)
{
    s32 slot;

    for (slot = 0; slot < UNK060014_SLOT_COUNT; slot++)
        func_0206143c(slot);
}
