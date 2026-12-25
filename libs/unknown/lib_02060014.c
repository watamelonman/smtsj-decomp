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
/* Callees in neighbouring units; only the argument use seen at the call sites
 * here is encoded in these prototypes. */
extern void func_02061144(void *record);
extern void func_020612e8(s32 slot);
extern s32 func_0205b36c(void *handle);
extern s32 func_02061658(u32 lo, u32 hi);
extern void func_02059e7c(void *handle);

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

/* Releases a holder's handle through func_02059e7c and clears it. Returns 0
 * when the handle was already null, 1 when it was released
 * (func_02061798's teardown in lib_02061798.c calls this on its object). */
s32 func_02060248(Unk060014HandleHolder *holder)
{
    if (holder->unk_0000 == 0)
        return 0;
    func_02059e7c(holder->unk_0000);
    holder->unk_0000 = 0;
    return 1;
}

/* Forwards a holder's handle to func_0205b36c; a null holder or a null handle
 * yields 0 instead. */
s32 func_02060f40(Unk060014HandleHolder *holder)
{
    if (holder == 0)
        return 0;
    if (holder->unk_0000 == 0)
        return 0;
    return func_0205b36c(holder->unk_0000);
}

/* Links `record` into a sibling list directly before `next`, patching the
 * neighbours' +0x18/+0x1c links that exist. */
void func_02060fa0(Unk060014Record *record, Unk060014Record *next)
{
    record->unk_0018 = next->unk_0018;
    record->unk_001c = next;
    if (record->unk_0018 != 0)
        record->unk_0018->unk_001c = record;
    if (record->unk_001c != 0)
        record->unk_001c->unk_0018 = record;
}

/* Links `record` into a sibling list directly after `prev`; mirror of
 * func_02060fa0. */
void func_02060fc8(Unk060014Record *record, Unk060014Record *prev)
{
    record->unk_0018 = prev;
    record->unk_001c = prev->unk_001c;
    if (record->unk_0018 != 0)
        record->unk_0018->unk_001c = record;
    if (record->unk_001c != 0)
        record->unk_001c->unk_0018 = record;
}

/* Releases a record after first recursing into its +0x2c chained record, so
 * the chain is released from its tail back to `record`. */
void func_020611a8(Unk060014Record *record)
{
    if (record->unk_002c != 0)
        func_020611a8(record->unk_002c);
    func_020610f0(record);
}

/* Releases every record (func_0206146c), then runs func_020612e8 on each slot
 * of the shared slot table. */
void func_0206148c(void)
{
    s32 slot;

    func_0206146c();
    for (slot = 0; slot < UNK060014_SLOT_COUNT; slot++)
        func_020612e8(slot);
}

/* Splits the packed first word into its low nibble and upper 28 bits and
 * reports whether func_02061658 returns non-zero for them. */
s32 func_02061698(const Unk060014Packed *packed)
{
    return func_02061658(packed->unk_0000_lo, packed->unk_0000_hi) != 0;
}

/* Passes the record behind a public object pointer to func_02061144. Returns
 * 0 for a null pointer, otherwise 1. */
s32 func_02061730(u8 *publicObject)
{
    if (publicObject == 0)
        return 0;
    func_02061144(func_020611cc(publicObject));
    return 1;
}
