#include "libs/unknown/lib_02060014.h"

/* Releases a record: skips it when its +2 byte marks it destroyed, otherwise
 * walks its +0x24 child, unlinks it from the +0x20/+0x24/+0x2c lists and sets
 * the destroyed byte. Defined in this unit; func_02061424 forwards to it. */
extern void func_020610f0(Unk060014Record *record);
/* Walks the slot's +0x1c record chain and invokes each live record's callback
 * with `record + 0x30` (see func_02061398 in this unit). */
extern void func_02061398(u32 slot);
/* Walks the slot's +0x1c record chain and releases every record through
 * func_020610f0 (see func_0206143c in this unit). */
extern void func_0206143c(s32 slot);
/* Frees the Unit125d84 resource owner's records and buffers; the owner is
 * embedded at +0xb0 of func_02060160's argument (src/game/unit_02125d84.c). */
extern void Unk125d84_Unk_125f0c(void *owner);
/* Unlinks a record from its parent (defined in this unit). */
extern void func_02061144(Unk060014Record *record);
/* Cell-to-rect conversion and record unlink, defined later in this unit. */
extern void func_02060e40(Unk060014Rect *out, const Unk060014Cell *cell);
extern Unk060014Record *func_02061280(u32 slot, Unk060014Record *record);
/* Callees in neighbouring units; only the argument use seen at the call sites
 * here is encoded in these prototypes. */
extern void func_020612e8(u32 slot);
extern s32 func_0205b36c(void *handle);
extern Unk060014Record *func_02061658(u32 slot, u32 key);
extern void func_02059e7c(void *handle);
extern void func_02062948(void *object);
extern void *func_02062a2c(void *object);
extern void func_02062140(void *object);
extern Unk060014KeyedRecord *func_0204f88c(u32 key);

/* Constant template copied by func_02060014. */
extern const Unk060014Template data_0212e3a4;
/* Creates an Unk060014Versioned object from a template (callee outside the
 * matched set; argument use as seen at func_02060014's call). */
extern Unk060014Versioned *func_02060070(u32 a, u32 b, Unk060014Template *tmpl, u32 c, u32 d);
/* Font metric getters in lib_02061798.c, called with a cell's handle. */
extern s32 func_02061960(u32 handle);
extern s32 func_02061970(u32 handle);
extern void func_02059f70(u32 text, u32 arg1, s32 x, s32 y, void *options, u32 arg5, u32 arg6);
extern void func_020611a8(Unk060014Record *record);
extern void func_020610b8(Unk060014Record *record, Unk060014Record *child);

/* Creates an object through func_02060070 from a stack copy of the constant
 * template data_0212e3a4, then stamps its (major, minor) pair as (1, 20). */
Unk060014Versioned *func_02060014(u32 arg)
{
    Unk060014Template tmp = data_0212e3a4;
    Unk060014Versioned *object = func_02060070(1, arg, &tmp, 3, 1);

    object->unk_0038 = 1;
    object->unk_0037 = 20;
    return object;
}

/* Recovers the record behind a public object pointer. Callbacks are invoked
 * with `record + 0x30` (func_02061398), so subtracting the header yields the
 * record that func_020610f0 releases. */
Unk060014Record *func_020611cc(u8 *publicObject)
{
    return (Unk060014Record *)(publicObject - UNK060014_PUBLIC_OFFSET);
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

/* Callees outside this unit; argument use as seen at the call sites below.
 * func_02061a04/func_0206190c/func_0206191c are lib_02061798.c font
 * helpers, func_021261d8 draws into the embedded Unit125d84 owner, and
 * func_02052fe0/func_02053000 allocate and free the record storage. */
extern s32 func_02061a04(u32 font, const u16 *text, s32 mode);
extern void func_021261d8(void *work, s32 x, s32 y, u32 a, u32 b);
extern Unk060014FontData *func_0206190c(u32 id);
extern u16 *func_0206191c(u32 id);
extern Unk060014Handle *func_02059d5c(u32 a, u32 b, u32 c);
extern void func_02059ec8(Unk060014Handle *handle, u16 value);
extern void func_02007e94(void);
extern void func_0205b9a0(void *object);
extern void *func_02052fe0(u32 size);
extern void func_02053000(void *allocation);
extern void func_02060ff0(Unk060014Slot *slot, Unk060014Record *record);
extern int func_020523a8(void);
extern u32 func_020614d4(u32 slot);
extern void func_02008848(void *dst, int value, u32 size);

/* Measures the owner's +0x14 text in its font (func_02061a04) and draws it
 * through the embedded +0xb0 owner at an x aligned by `align`: 0 = left edge
 * at x, 1 = right edge at x, 2 = centred on x; other values draw at 0. */
void func_02060170(Unk060014Owner *owner, s32 x, s32 y, s32 align)
{
    s32 width = func_02061a04(owner->unk_0028, owner->unk_0014, owner->unk_0035);
    s32 left = 0;

    switch (align) {
    case 0:
        left = x;
        break;
    case 1:
        left = x - width;
        break;
    case 2:
        left = x - width / 2;
        break;
    }
    func_021261d8(owner->unk_00b0, left, y, 0, 0);
}

/* Creates the owner's +0 handle from (a, b) and the font's +0x10->+0xc word,
 * passes it the font's first halfword, and returns 0 after calling
 * func_02007e94 when creation failed, otherwise forwards the handle's +0x14
 * pointer to func_0205b9a0 and returns 1. */
s32 func_020601dc(Unk060014Owner *owner, u32 a, u32 b)
{
    owner->unk_0000 = func_02059d5c(a, b, func_0206190c(owner->unk_0028)->unk_0010->unk_000c);
    func_02059ec8(owner->unk_0000, *func_0206191c(owner->unk_0028));
    if (owner->unk_0000 == 0) {
        func_02007e94();
        return 0;
    }
    func_0205b9a0(owner->unk_0000->unk_0014);
    return 1;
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

/* Ticks a render object: runs the frame update, then drops the signed +0x40
 * reference count. When the count reaches zero the object's font data and
 * shared render state are released. Evidence: the ldrsb/strb pair at +0x40 and
 * the func_02062a2c/func_02062140 teardown calls. */
void func_02060a08(Unk060014TimerObject *object)
{
    func_02062948(object);
    if (object->unk_0040 <= 0)
        return;
    object->unk_0040--;
    if (object->unk_0040 != 0)
        return;
    func_02062a2c(object);
    func_02062140(object);
}

/* Returns 1 when `pair` is ordered before the object's (major, minor) pair,
 * else 0; an object whose pair is (0, 0) never compares greater. */
s32 func_02060b18(const Unk060014Versioned *object, const Unk060014Pair *pair)
{
    if (object->unk_0038 == 0 && object->unk_0037 == 0)
        return 0;
    if (pair->unk_0000 < object->unk_0038)
        return 1;
    if (pair->unk_0000 > object->unk_0038)
        return 0;
    return pair->unk_0004 < object->unk_0037;
}

/* Builds a one-row Unk060014Cell spanning [x, x + width - 1] at row y from
 * the owner's font id and spacing bytes and converts it into `out` through
 * func_02060e40. */
void func_02060dd4(Unk060014Rect *out, const Unk060014Owner *owner, s32 x, s32 y, s32 width)
{
    Unk060014Cell cell = {0};

    cell.unk_0000 = owner->unk_0028;
    cell.unk_0004 = owner->unk_0035;
    cell.unk_0005 = owner->unk_0036;
    cell.unk_0008 = x;
    cell.unk_000c = y;
    cell.unk_0010 = x + width - 1;
    cell.unk_0014 = y;
    func_02060e40(out, &cell);
}

/* Fills `out` from a cell description: the two func_02061960/func_02061970
 * results plus the cell's signed byte offsets are scaled by its words. */
void func_02060e40(Unk060014Rect *out, const Unk060014Cell *cell)
{
    s32 w = cell->unk_0004 + func_02061960(cell->unk_0000);
    s32 h = cell->unk_0005 + func_02061970(cell->unk_0000);

    out->unk_0000 = cell->unk_000c * h;
    out->unk_0008 = cell->unk_0008 * w;
    out->unk_0004 = (cell->unk_0014 + 1) * h;
    out->unk_000c = (cell->unk_0010 + 1) * w;
}

/* Adds the selected keyed record's +2 byte to the caller's +4 accumulator and
 * returns the record's +4 word. A missing key contributes nothing and returns
 * zero. Evidence: func_0204f88c returns 16-byte records with that layout
 * (libs/NitroSDK/sdk_0204f7d4.c), and the original loads the byte before the
 * accumulator word. */
u32 func_02060ea8(u32 key, Unk060014Accumulator *accumulator)
{
    Unk060014KeyedRecord *record = func_0204f88c(key);
    u32 value;

    if (record == 0)
        return 0;
    value = record->unk_0002;
    accumulator->unk_0004 += value;
    return record->unk_0004;
}

/* Draws text through func_02059f70 clipped to `rect`; nothing is drawn when
 * either of the rect's ranges is empty. The y offset comes from `yOffset`, the
 * x offset from the rect's third word. */
void func_02060ed8(u32 text, u32 arg1, s32 x, s32 y, s32 yOffset, u32 arg6, u32 arg7, Unk060014Rect *rect)
{
    if (rect->unk_0004 - rect->unk_0000 <= 0)
        return;
    if (rect->unk_000c - rect->unk_0008 <= 0)
        return;
    func_02059f70(text, arg1, x + rect->unk_0008, y + yOffset, rect, arg6, arg7 + 1);
}

/* Initialises the seven shared slots: the record head and the two status words
 * are cleared and +0xc is set to 1. Evidence: the original loop stops at 7 and
 * stores 0,0,0,1 to each 0x10-byte entry. */
void func_02060f68(void)
{
    s32 slot;

    for (slot = 0; slot < UNK060014_SLOT_COUNT; slot++) {
        data_0216b440[slot].unk_0000 = 0;
        data_0216b440[slot].unk_0004 = 0;
        data_0216b440[slot].unk_0008 = 0;
        data_0216b440[slot].unk_000c = 1;
    }
}

/* Prepends `child` to the child list headed by `record`. The insert is skipped
 * when either record is already released (+2 non-zero) or when `child` still
 * has a parent. Evidence: the three early tests and the +0x20/+0x24/+0x28/
 * +0x2c updates in the original. */
void func_020610b8(Unk060014Record *record, Unk060014Record *child)
{
    Unk060014Record *old;

    if (child->unk_0020 != 0)
        return;
    if (record->unk_0002 != 0)
        return;
    if (child->unk_0002 != 0)
        return;
    child->unk_0020 = record;
    old = record->unk_0024;
    record->unk_0024 = child;
    if (old != 0) {
        child->unk_002c = old;
        old->unk_0028 = child;
    }
}

/* Releases a record once: its child chain is released first (tail to head
 * through func_020611a8), then it is unlinked from its parent and marked
 * released in +2. A record already marked is left alone. */
void func_020610f0(Unk060014Record *record)
{
    if (record->unk_0002 != 0)
        return;
    if (record->unk_0024 != 0) {
        if (record->unk_0024->unk_002c != 0)
            func_020611a8(record->unk_0024->unk_002c);
        func_020610f0(record->unk_0024);
        record->unk_0024 = 0;
    }
    func_02061144(record);
    record->unk_0002 = 1;
}

/* Unlinks a record from its parent's child list (+0x20 parent, +0x24 first
 * child, +0x28/+0x2c siblings) and clears its links. */
void func_02061144(Unk060014Record *record)
{
    Unk060014Record *parent = record->unk_0020;

    if (parent == 0)
        return;
    if (parent->unk_0024 == record) {
        parent->unk_0024 = record->unk_002c;
        if (record->unk_002c != 0)
            record->unk_002c->unk_0028 = 0;
    } else {
        if (record->unk_0028 != 0)
            record->unk_0028->unk_002c = record->unk_002c;
        if (record->unk_002c != 0)
            record->unk_002c->unk_0028 = record->unk_0028;
    }
    record->unk_0028 = 0;
    record->unk_002c = 0;
    record->unk_0020 = 0;
}

/* Allocates a record with `size` bytes of public object behind its 0x30-byte
 * header, fills key/slot/callbacks, links it into slot `slot` through
 * func_02060ff0 and returns the public object (zero-filled when `clear`),
 * or 0 when the allocation fails. */
u8 *func_020611dc(Unk060014Callback tick, Unk060014Callback onIdle, Unk060014Callback onBusy,
                  Unk060014Callback onRelease, u32 size, u32 slot, u16 key, s32 clear)
{
    Unk060014Slot *entry = &data_0216b440[slot];
    Unk060014Record *record = func_02052fe0(size + UNK060014_PUBLIC_OFFSET);
    u8 *publicObject;

    if (record != 0) {
        record->unk_0003 = slot;
        record->unk_0000 = key;
        record->unk_0004 = 0;
        record->unk_0002 = 0;
        record->unk_0008 = tick;
        record->unk_000c = onIdle;
        record->unk_0010 = onBusy;
        record->unk_0014 = onRelease;
        func_02060ff0(entry, record);
        publicObject = func_020611d4((u8 *)record);
        if (clear) {
            func_02008848(publicObject, 0, size);
        }
        return publicObject;
    }
    return 0;
}

/* Runs the record's +0x14 release callback, unlinks it from the slot's
 * head/tail list, decrements the slot count, frees it and returns the next
 * record. */
Unk060014Record *func_02061280(u32 slot, Unk060014Record *record)
{
    Unk060014Slot *entry;
    Unk060014Record *prev;
    Unk060014Record *next;

    if (record->unk_0014 != 0) {
        record->unk_0014((u8 *)record + UNK060014_PUBLIC_OFFSET);
    }
    entry = &data_0216b440[slot];
    prev = record->unk_0018;
    next = record->unk_001c;
    if (prev != 0) {
        prev->unk_001c = next;
    } else {
        entry->unk_0000 = next;
    }
    if (next != 0) {
        next->unk_0018 = prev;
    } else {
        entry->unk_0004 = prev;
    }
    entry->unk_0008--;
    func_02053000(record);
    return next;
}

/* Ticks slot `slot`: live records get their +8 callback; records with a
 * pending release count are counted down and freed through func_02061280
 * when it reaches zero. */
void func_020612e8(u32 slot)
{
    Unk060014Record *record = data_0216b440[slot].unk_0000;

    while (record != 0) {
        if (record->unk_0002 != 0) {
            if (--record->unk_0002 != 0) {
                record = record->unk_001c;
            } else {
                record = func_02061280(slot, record);
            }
        } else {
            if (record->unk_0008 != 0) {
                record->unk_0008((u8 *)record + UNK060014_PUBLIC_OFFSET);
            }
            record = record->unk_001c;
        }
    }
}

/* Ticks the shared slots: a zero selector covers slots 0..5, otherwise only
 * the two extra slots 5 and 6 are ticked. Evidence: the loop bound 5 and the
 * two tail calls to func_020612e8. */
void func_0206135c(u32 selector)
{
    s32 slot;

    if (selector == 0) {
        for (slot = 0; slot <= 5; slot++)
            func_020612e8(slot);
        return;
    }
    func_020612e8(5);
    func_020612e8(6);
}

/* For each live record of slot `slot`, calls the +0xc callback when
 * func_020523a8 returns 0, otherwise the +0x10 callback. */
void func_02061398(u32 slot)
{
    Unk060014Record *record = data_0216b440[slot].unk_0000;

    while (record != 0) {
        if (record->unk_0002 == 0) {
            if (func_020523a8() == 0) {
                if (record->unk_000c != 0) {
                    record->unk_000c((u8 *)record + UNK060014_PUBLIC_OFFSET);
                }
            } else {
                if (record->unk_0010 != 0) {
                    record->unk_0010((u8 *)record + UNK060014_PUBLIC_OFFSET);
                }
            }
        }
        record = record->unk_001c;
    }
}

/* Releases every record in one shared slot, following the +0x1c next links
 * until the chain ends. A null head is ignored. */
void func_0206143c(s32 slot)
{
    Unk060014Record *record = data_0216b440[slot].unk_0000;

    if (record == 0)
        return;
    do {
        func_020610f0(record);
        record = record->unk_001c;
    } while (record != 0);
}

/* Ensures the record behind `publicObject` has a lookup key (allocating one
 * with func_020614d4 for its slot), then packs slot and key into `out` and
 * returns 1; returns 0 when no key could be obtained. */
s32 func_020615ec(Unk060014Packed *out, u8 *publicObject)
{
    Unk060014Record *record = func_020611cc(publicObject);

    if (record->unk_0004 == 0) {
        record->unk_0004 = func_020614d4(record->unk_0003);
    }
    if (record->unk_0004 == 0) {
        return 0;
    }
    out->unk_0000_lo = record->unk_0003;
    out->unk_0000_hi = record->unk_0004;
    return 1;
}

/* Finds the first record in `slot` whose +4 key equals `key` and returns it;
 * a zero key never matches and a null chain returns zero. Evidence: the table
 * stride and the +4 compare in the original loop. */
Unk060014Record *func_02061658(u32 slot, u32 key)
{
    Unk060014Record *record;

    if (key == 0)
        return 0;
    record = data_0216b440[slot].unk_0000;
    if (record != 0) {
        do {
            if (record->unk_0004 == key)
                return record;
            record = record->unk_001c;
        } while (record != 0);
    }
    return 0;
}

/* Resolves the public object pointer for the handle packed in `packed`: the
 * low nibble selects a slot, the upper 28 bits are the key, and the result is
 * the record's +0x30 public pointer or null when no record matches. */
u8 *func_020616c0(const Unk060014Packed *packed)
{
    Unk060014Record *record = func_02061658(packed->unk_0000_lo, packed->unk_0000_hi);

    if (record == 0)
        return 0;
    return func_020611d4((u8 *)record);
}

/* Public-pointer wrapper of func_020610b8: attaches `child` under `parent`.
 * Returns 0 when either pointer is null, otherwise 1. */
s32 func_020616ec(u8 *parent, u8 *child)
{
    if (parent == 0)
        return 0;
    if (child == 0)
        return 0;
    func_020610b8(func_020611cc(parent), func_020611cc(child));
    return 1;
}

/* Counts the children of the record behind a public pointer by walking the
 * +0x24 first child and its +0x2c siblings; null yields 0. */
s32 func_02061750(u8 *publicObject)
{
    Unk060014Record *child;
    s32 count;

    if (publicObject == 0)
        return 0;
    child = func_020611cc(publicObject)->unk_0024;
    if (child == 0)
        return 0;
    count = 1;
    for (child = child->unk_002c; child != 0; child = child->unk_002c)
        count++;
    return count;
}
