/* Partial CRI unit; remaining functions continue to link from the delink. */
#include "types.h"

/* Fixed +8 word written into every acquired pool record; provenance is
 * unresolved, so the original data word is preserved opaquely. */
#define CRI020815B0_POOL_MARKER 0x0212ec64

/** Error callback stored in an object's +0x1c slot; invoked with the +0x20
 * context and a signed mode error code. */
typedef void (*Cri020815b0ErrorFn)(void *context, s32 error);

/** Borrowed 36-byte CRI pool/object record shared by the allocator and mode
 * operations; providers own storage. Offsets follow the original accesses:
 * +0 table descriptor, +4 active word, +8 opaque marker, +0x0c remaining size,
 * +0x10 cursor position, +0x14 buffer base, +0x18 initial size, +0x1c callback,
 * +0x20 context. */
typedef struct Cri020815b0Object {
    const void *table;
    u32 active;
    u32 marker;
    s32 remaining;
    u32 position;
    u8 *base;
    s32 size;
    Cri020815b0ErrorFn callback;
    void *context;
} Cri020815b0Object;

/** Extended view for the +0x24 query only. Pool records are allocated with a
 * 36-byte stride by 02081884, so +0x24 lies past the real record; 020816c4
 * reads that word on objects supplied by other providers, which requires this
 * prefix view instead of growing Cri020815b0Object and breaking the stride. */
typedef struct Cri020815b0ObjectExt {
    Cri020815b0Object object;
    u32 word24;
} Cri020815b0ObjectExt;

/** Borrowed two-word buffer descriptor; providers interpret its pointer and size. */
typedef struct Cri020815b0Buffer {
    void *data;
    s32 size;
} Cri020815b0Buffer;

/** Borrowed shared state; volatile count preserves the observed post-store read.
 * See DEC-541 for the access contract. */
typedef struct Cri020815b0Nesting {
    u32 unknown;
    u32 pending;
    volatile u32 count;
} Cri020815b0Nesting;

/** Provider-owned message callback and borrowed context; 0208228c invokes
 * the first word with the second word and a synchronously borrowed message. */
typedef struct Cri020815b0Pair {
    void (*callback)(void *context, const char *message);
    void *context;
} Cri020815b0Pair;

/** Borrowed callback/context pair; provider retains both across registrations. */
typedef struct Cri020815b0Callback {
    void (*callback)(void *context);
    void *context;
} Cri020815b0Callback;

/** Provider-owned nesting state; entry records the first tag before increment.
 * Volatile tag/count preserve the exit path rereads; see DEC-542. */
typedef struct Cri020815b0Entry {
    volatile s32 tag;
    u32 reserved;
    volatile u32 count;
} Cri020815b0Entry;

/** Provider-owned registration rows: eight categories, six borrowed entries each. */
typedef struct Cri020815b0Registration {
    u32 first;
    u32 second;
    const char *label;
} Cri020815b0Registration;

/* Existing providers borrow the message or consume the numeric call tag. */
extern void func_0208228c(const char *message);
extern void func_0208211c(s32 tag);
extern void func_02082168(s32 tag);
extern void func_02080ac0(const char *first, const char *second);
extern void func_020119c0(void *output, s32 value, u32 size);
extern void func_0208d68c(char *output, u32 capacity, const char *text);
extern void func_0208d69c(char *output, u32 capacity, const char *text, u32 limit);
extern void func_0208d6b0(char *output, u32 capacity, const char *text);
extern void func_0208d6fc(char *output, u32 capacity, const char *format, void *arguments);

/* Queries, replacements, lifecycle and pool allocation providers. */
extern u32 func_020815d4(Cri020815b0Object *object);
extern u32 func_0208164c(Cri020815b0Object *object);
extern u32 func_020816c4(Cri020815b0Object *object);
extern u32 func_020819b4(Cri020815b0Object *object);
extern void func_02081930(Cri020815b0Object *object);
extern void func_02081aa0(Cri020815b0Object *object);
extern void func_02081a34(Cri020815b0Object *object, Cri020815b0ErrorFn callback,
                          void *context);
extern Cri020815b0Object *func_02081884(u8 *base, s32 size);
extern void func_02081f9c(void);
extern void func_02081fc4(void);
extern void func_0208178c(void);
extern void func_02081804(void);
extern void func_0208201c(void);
extern void func_0208208c(void);
extern void func_020823d8(s32 index, s32 slot);
extern s32 func_02081b28(Cri020815b0Object *object, s32 mode);
extern void func_02081be4(Cri020815b0Object *object, s32 mode, s32 size,
                          Cri020815b0Buffer *output);
extern void func_02081ce4(Cri020815b0Object *object, s32 mode, Cri020815b0Buffer *buffer);
extern void func_02081da4(Cri020815b0Object *object, s32 mode, Cri020815b0Buffer *buffer);
extern s32 func_02081ef0(Cri020815b0Object *object, s32 mode, s32 size, s32 *output);
extern s32 func_02082324(s32 index, u32 first, u32 second, const char *label);
extern void func_020824a0(s32 index, s32 slot, u32 first, u32 second, const char *label);

/* Provider-owned shared state and borrowed message strings. */
extern Cri020815b0Nesting data_02173d84;
extern Cri020815b0Pair data_02173ff4;
extern Cri020815b0Callback data_021742c4;
extern Cri020815b0Callback data_021742bc;
extern Cri020815b0Entry data_02173fd4;
extern Cri020815b0Registration data_0217403c[8][6];
extern char data_021742cc[128];
extern s32 data_02173ca8, data_02173d90;
extern u32 data_02173cac[54], data_02173d94[144];
extern const char data_0214681c[], data_021467ec[];
extern const char data_021466f0[], data_021466fc[], data_02146718[], data_02146724[];
extern const char data_02146744[], data_02146750[], data_0214676c[], data_02146778[];
extern const char data_02146798[], data_021467a4[], data_021467c0[], data_021467cc[];
extern const char data_02146828[], data_02146834[], data_02146850[], data_0214685c[];
extern const char data_0214687c[], data_02146888[], data_021468a4[], data_021468b0[];
extern const char data_021468d0[], data_021468dc[], data_021468f8[], data_02146904[];
extern const char data_02146924[], data_02146930[], data_0214694c[], data_02146958[];
extern const char data_02146978[], data_02146984[], data_021469a0[], data_021469ac[];
extern const char data_021469cc[], data_021469d8[], data_021469f4[], data_02146a00[];
extern const char data_02146a20[], data_02146a2c[], data_02146a48[], data_02146a54[];
extern const char data_02146a74[], data_02146a80[], data_02146a9c[], data_02146aa8[];
extern const char data_02146ac8[], data_02146ad4[], data_02146af0[], data_02146afc[];
extern const char data_02146b1c[];
extern const char data_02146b64[], data_02146b8c[], data_02146b94[];
extern const char data_02146bc4[], data_02146be4[];
extern const char data_02146c0c[], data_02146c30[], data_02146c58[], data_02146c90[];

/** Tag-one provider entry; shared state remains provider-owned. */
void func_020821e0(void);
/** Paired tag-one provider exit; requires the corresponding entry. */
void func_020821f0(void);

/** Forwards a borrowed message unchanged; target 02081718 tail-calls 0208228c.
 * The provider consumes the string synchronously; ownership stays with caller. */
void func_02081718(const char *message)
{
    func_0208228c(message);
}

/** Supplies the provider-owned message at 0214681c to the forwarding entry;
 * the literal load at 02081728 establishes this address, not its meaning.
 * Ignores its ABI arguments when installed as the pool error callback. */
void func_02081724(void *context, s32 error)
{
    (void)context;
    (void)error;
    func_02081718(data_0214681c);
}

/** Forwards to the tag-one entry; target 02081fec loads 020821e0 then jumps. */
void func_02081fec(void)
{
    func_020821e0();
}

/** Forwards to the paired tag-one entry; target 02081ff8 jumps to 020821f0. */
void func_02081ff8(void)
{
    func_020821f0();
}

/** Passes tag 1 to the existing nesting-entry provider, as established by
 * the immediate at 020821e4; the provider owns shared callback state. */
void func_020821e0(void)
{
    func_0208211c(1);
}

/** Passes tag 1 to the paired nesting-exit provider (020821f4 immediate).
 * Pairing and callback state remain the caller/provider's responsibility. */
void func_020821f0(void)
{
    func_02082168(1);
}

/** Passes tag 3 to the nesting-entry provider (02082204 immediate), borrowing
 * the same provider-owned callback state as the tag-one entry. */
void func_02082200(void)
{
    func_0208211c(3);
}

/** Passes tag 3 to the nesting-exit provider (02082214 immediate); callers
 * must pair this with the corresponding entry operation. */
void func_02082210(void)
{
    func_02082168(3);
}

/** Return the provider's +0x1c word query inside paired entry/exit calls.
 * Evidence: 020815b0..020815d0 preserves the borrowed object and result. */
u32 func_020815b0(Cri020815b0Object *object)
{
    u32 result;
    func_02081fec();
    result = func_020815d4(object);
    func_02081ff8();
    return result;
}

/** Return the provider's +0x20 word query inside paired entry/exit calls.
 * Evidence: 02081628..02081648 preserves the borrowed object and result. */
u32 func_02081628(Cri020815b0Object *object)
{
    u32 result;
    func_02081fec();
    result = func_0208164c(object);
    func_02081ff8();
    return result;
}

/** Increment outer nesting, then call 0208178c inside paired entry/exit.
 * Evidence: four ordered calls at 02081778..02081784; providers own state. */
void func_02081774(void)
{
    func_02081f9c();
    func_02081fec();
    func_0208178c();
    func_02081ff8();
}

/** Call 02081804 inside paired entry/exit, then decrement outer nesting.
 * Evidence: ordered calls at 020817f0..020817fc; providers own state. */
void func_020817ec(void)
{
    func_02081fec();
    func_02081804();
    func_02081ff8();
    func_02081fc4();
}

/** Pass a borrowed object to 02081930 inside paired entry/exit calls.
 * Evidence: 02081918..02081928 saves and restores the incoming pointer. */
void func_02081914(Cri020815b0Object *object)
{
    func_02081fec();
    func_02081930(object);
    func_02081ff8();
}

/** Pass a borrowed object to 02081aa0 inside paired entry/exit calls.
 * Evidence: 02081a88..02081a98 saves and restores the incoming pointer. */
void func_02081a84(Cri020815b0Object *object)
{
    func_02081fec();
    func_02081aa0(object);
    func_02081ff8();
}

/** Increment outer nesting, then call 0208201c inside paired entry/exit.
 * Evidence: ordered calls at 02082008..02082014; providers own state. */
void func_02082004(void)
{
    func_02081f9c();
    func_02081fec();
    func_0208201c();
    func_02081ff8();
}

/** Call 0208208c inside paired entry/exit, then decrement outer nesting.
 * Evidence: ordered calls at 02082078..02082084; providers own state. */
void func_02082074(void)
{
    func_02081fec();
    func_0208208c();
    func_02081ff8();
    func_02081fc4();
}

/** Return the validated +0x24 query within paired entry/exit calls.
 * Evidence: 020816a0 preserves the object and provider result across calls. */
u32 func_020816a0(Cri020815b0Object *object)
{
    u32 result;
    func_02081fec();
    result = func_020816c4(object);
    func_02081ff8();
    return result;
}

/** Return the validated +8 query within paired entry/exit calls.
 * Evidence: 02081990 forwards the borrowed object to 020819b4. */
u32 func_02081990(Cri020815b0Object *object)
{
    u32 result;
    func_02081fec();
    result = func_020819b4(object);
    func_02081ff8();
    return result;
}

/** Forward two signed indices under tag-one protection; 020823d8 checks
 * first in [0,8) and second in [0,6). No storage is transferred. */
void func_020823b4(s32 first, s32 second)
{
    func_020821e0();
    func_020823d8(first, second);
    func_020821f0();
}

/** Enter outer nesting, clearing +4 on the first entry.
 * Evidence: 02081f9c increments and rereads the shared +8 word. */
void func_02081f9c(void)
{
    data_02173d84.count++;
    if (data_02173d84.count == 1)
        data_02173d84.pending = 0;
}

/** Leave outer nesting, clearing +4 on the final exit; requires a paired entry.
 * Evidence: 02081fc4 decrements and rereads the shared +8 word. */
void func_02081fc4(void)
{
    data_02173d84.count--;
    if (data_02173d84.count == 0)
        data_02173d84.pending = 0;
}

/** Store the provider-owned pair under tag-one protection.
 * Evidence: 02082544 stores arguments at 02173ff4/+4 without retaining storage. */
void func_02082544(void (*callback)(void *context, const char *message), void *context)
{
    func_020821e0();
    data_02173ff4.callback = callback;
    data_02173ff4.context = context;
    func_020821f0();
}

/** Forward two setup words and return the borrowed slot from 02081884.
 * Evidence: 02081858 preserves both arguments and result across entry/exit. */
Cri020815b0Object *func_02081858(u8 *base, s32 size)
{
    Cri020815b0Object *result;
    func_02081fec();
    result = func_02081884(base, size);
    func_02081ff8();
    return result;
}

/** Forward the borrowed object and its +0x1c/+0x20 callback/context pair.
 * Evidence: 02081a34 validates the object before storing both words. */
void func_02081a08(Cri020815b0Object *object, Cri020815b0ErrorFn callback, void *context)
{
    func_02081fec();
    func_02081a34(object, callback, context);
    func_02081ff8();
}

/** Forward a mode query under paired protection, preserving the result.
 * Evidence: 02081afc saves the object, mode and 02081b28 result across calls. */
s32 func_02081afc(Cri020815b0Object *object, s32 mode)
{
    s32 result;
    func_02081fec();
    result = func_02081b28(object, mode);
    func_02081ff8();
    return result;
}

/** Forward a borrowed output descriptor under paired protection.
 * Evidence: 02081bb0 passes all four arguments unchanged to 02081be4. */
void func_02081bb0(Cri020815b0Object *object, s32 mode, s32 size, Cri020815b0Buffer *output)
{
    func_02081fec();
    func_02081be4(object, mode, size, output);
    func_02081ff8();
}

/** Forward a borrowed buffer under paired protection; no storage is retained.
 * Evidence: 02081cb8 preserves three arguments for 02081ce4. */
void func_02081cb8(Cri020815b0Object *object, s32 mode, Cri020815b0Buffer *buffer)
{
    func_02081fec();
    func_02081ce4(object, mode, buffer);
    func_02081ff8();
}

/** Forward a borrowed buffer to the paired provider under protection.
 * Evidence: 02081d78 preserves three arguments for 02081da4. */
void func_02081d78(Cri020815b0Object *object, s32 mode, Cri020815b0Buffer *buffer)
{
    func_02081fec();
    func_02081da4(object, mode, buffer);
    func_02081ff8();
}

/** Join two borrowed strings in a temporary 64-byte message and forward it.
 * Evidence: 02081738 calls copy/append wrappers 0208d68c/0208d6b0 in order.
 * Callers must keep the combined NUL-terminated message within 64 bytes. */
void func_02081738(const char *first, const char *second)
{
    char message[64];
    func_0208d68c(message, sizeof(message), first);
    func_0208d6b0(message, sizeof(message), second);
    func_02081718(message);
}

/** Query a size through 02081ef0 under protection, preserving its status.
 * Evidence: provider writes the signed size to caller-owned output at +0. */
s32 func_02081eb4(Cri020815b0Object *object, s32 mode, s32 size, s32 *output)
{
    s32 result;
    func_02081fec();
    result = func_02081ef0(object, mode, size, output);
    func_02081ff8();
    return result;
}

/** Forward registration words and a borrowed label under tag-one protection.
 * Evidence: 02082324 checks index [0,8), stores three words and returns a slot. */
s32 func_020822e8(s32 index, u32 first, u32 second, const char *label)
{
    s32 result;
    func_020821e0();
    result = func_02082324(index, first, second, label);
    func_020821f0();
    return result;
}

/** Forward slot replacement under tag-one protection; label stays caller-owned.
 * Evidence: 02082464 forwards five arguments; 020824a0 stores the last three. */
void func_02082464(s32 index, s32 slot, u32 first, u32 second, const char *label)
{
    func_020821e0();
    func_020824a0(index, slot, first, second, label);
    func_020821f0();
}

/** Read borrowed object +0x1c after null/active checks.
 * Evidence: 020815d4 loads +4 and reports invalid objects through 02080ac0. */
u32 func_020815d4(Cri020815b0Object *object)
{
    if (object == 0) {
        func_02080ac0(data_021466f0, data_021466fc);
        return 0;
    }
    if (object->active != 0)
        return (u32)object->callback;
    func_02080ac0(data_02146718, data_02146724);
    return 0;
}

/** Read borrowed object +0x20 after null/active checks.
 * Evidence: 0208164c loads +4 and reports invalid objects through 02080ac0. */
u32 func_0208164c(Cri020815b0Object *object)
{
    if (object == 0) {
        func_02080ac0(data_02146744, data_02146750);
        return 0;
    }
    if (object->active != 0)
        return (u32)object->context;
    func_02080ac0(data_0214676c, data_02146778);
    return 0;
}

/** Read borrowed object +0x24 after null/active checks.
 * Evidence: 020816c4 loads +4 and reports invalid objects through 02080ac0. */
u32 func_020816c4(Cri020815b0Object *object)
{
    if (object == 0) {
        func_02080ac0(data_02146798, data_021467a4);
        return 0;
    }
    if (object->active != 0)
        return ((Cri020815b0ObjectExt *)object)->word24;
    func_02080ac0(data_021467c0, data_021467cc);
    return 0;
}

/** Replace borrowed +0x1c/+0x20 callback and context only for an active object.
 * Evidence: 02081a34 reports null/inactive inputs through 02081738. */
void func_02081a34(Cri020815b0Object *object, Cri020815b0ErrorFn callback, void *context)
{
    if (object == 0) {
        func_02081738(data_021468d0, data_021468dc);
        return;
    }
    if (object->active != 0) {
        object->callback = callback;
        object->context = context;
        return;
    }
    func_02081738(data_021468f8, data_02146904);
}

/** Release one reference and clear the borrowed 216-byte table on final exit.
 * Evidence: 02081804 decrements 02173ca8 and zeroes 02173cac only at zero. */
void func_02081804(void)
{
    if (--data_02173ca8 != 0)
        return;
    __builtin__clear(data_02173cac, sizeof(data_02173cac));
}

/** Release one reference and clear the borrowed 576-byte table on final exit.
 * Evidence: 0208208c decrements 02173d90 then zeroes 02173d94 at zero. */
void func_0208208c(void)
{
    if (--data_02173d90 != 0)
        return;
    __builtin__clear(data_02173d94, sizeof(data_02173d94));
}

/** Split a borrowed descriptor at a signed maximum; outputs must be writable.
 * Evidence: 020820d8 copies both words, clamps the first size, and advances
 * the remaining pointer only when its size is nonzero. No storage is retained. */
void func_020820d8(const Cri020815b0Buffer *input, s32 maximum,
                   Cri020815b0Buffer *first, Cri020815b0Buffer *remaining)
{
    *first = *input;
    remaining->size = input->size;
    if (first->size > maximum)
        first->size = maximum;
    remaining->size -= first->size;
    remaining->data = remaining->size == 0 ? 0 : (u8 *)first->data + first->size;
}

/** Invoke the registered entry callback and track the outermost tag.
 * Evidence: 0208211c does nothing without 021742c4's callback; otherwise it
 * calls with +4 context and updates 02173fd4/+8 after the callback returns. */
void func_0208211c(s32 tag)
{
    if (data_021742c4.callback == 0)
        return;
    data_021742c4.callback(data_021742c4.context);
    if (data_02173fd4.count == 0)
        data_02173fd4.tag = tag;
    data_02173fd4.count++;
}

/** Read borrowed object +8 after validation; 020819b4 reports invalid handles
 * through the two-string message composer and returns zero. */
u32 func_020819b4(Cri020815b0Object *object)
{
    if (object == 0) {
        func_02081738(data_0214687c, data_02146888);
        return 0;
    }
    if (object->active != 0)
        return object->marker;
    func_02081738(data_021468a4, data_021468b0);
    return 0;
}

/** Acquire a table reference, clearing provider storage only on first entry.
 * Evidence: 0208201c checks 02173d90 before clearing 576 bytes at 02173d94. */
void func_0208201c(void)
{
    if (data_02173d90 == 0)
        __builtin__clear(data_02173d94, sizeof(data_02173d94));
    data_02173d90++;
}

/** Reset an active object's remaining size from +0x18 and clear position +0x10.
 * Evidence: 02081aa0 validates +4 and then performs these ordered stores. */
void func_02081aa0(Cri020815b0Object *object)
{
    if (object == 0) {
        func_02081738(data_02146924, data_02146930);
        return;
    }
    if (object->active == 0) {
        func_02081738(data_0214694c, data_02146958);
        return;
    }
    object->remaining = object->size;
    object->position = 0;
}

/** Copy at most 127 message bytes into the provider's 128-byte buffer and
 * notify its callback. Evidence: 0208228c calls 0208d69c then 02173ff4;
 * null input is forwarded directly and requires a registered callback. */
void func_0208228c(const char *message)
{
    if (message == 0) {
        data_02173ff4.callback(data_02173ff4.context, 0);
        return;
    }
    func_0208d69c(data_021742cc, 128, message, 127);
    if (data_02173ff4.callback != 0)
        data_02173ff4.callback(data_02173ff4.context, data_021742cc);
}

/** Acquire a reference to the provider's 216-byte table, clearing on first use.
 * Evidence: 0208178c tests 02173ca8 before clearing 02173cac and incrementing. */
void func_0208178c(void)
{
    if (data_02173ca8 == 0)
        __builtin__clear(data_02173cac, sizeof(data_02173cac));
    data_02173ca8++;
}

/** Clear 36 bytes of an active borrowed object, then explicitly clear +4.
 * Evidence: 02081930 validates the handle before 020119c0 and its final store. */
void func_02081930(Cri020815b0Object *object)
{
    if (object == 0) {
        func_02081738(data_02146828, data_02146834);
        return;
    }
    if (object->active == 0) {
        func_02081738(data_02146850, data_0214685c);
        return;
    }
    func_020119c0(object, 0, 36);
    object->active = 0;
}

/** Format into the provider's shared 128-byte buffer, then notify its callback.
 * Evidence: 02082220 clears 021742cc and passes the variadic list to 0208d6fc.
 * The callback borrows the resulting message only during this call. */
void func_02082220(const char *format, ...)
{
    void *arguments;
    func_020119c0(data_021742cc, 0, 128);
    /* ARM variadic words follow the aligned final fixed argument. See DEC-542. */
    arguments = (void *)(((u32)&format & ~3U) + sizeof(format));
    func_0208d6fc(data_021742cc, 128, format, arguments);
    if (data_02173ff4.callback != 0)
        data_02173ff4.callback(data_02173ff4.context, data_021742cc);
}

/** Leave callback-protected nesting and report an outermost tag mismatch.
 * Evidence: 02082168 decrements 02173fd4 +8, compares its saved tag and invokes
 * 021742bc with its context. Requires a paired entry and a live callback context. */
void func_02082168(s32 tag)
{
    if (data_021742bc.callback == 0)
        return;
    data_02173fd4.count--;
    if (data_02173fd4.count == 0) {
        if (data_02173fd4.tag != tag)
            func_02082220(data_02146b1c, data_02173fd4.tag, tag);
        data_02173fd4.tag = 0;
    }
    data_021742bc.callback(data_021742bc.context);
}

/** Validate a borrowed object; mode 1 returns the remaining byte count, mode 0
 * returns zero, and other modes report error -3 through the +0x1c callback.
 * Evidence: ARM 02081b28 reads active +4, remaining +0x0c and callback +0x1c. */
s32 func_02081b28(Cri020815b0Object *object, s32 mode)
{
    if (object == 0) { func_02081738(data_02146978, data_02146984); return 0; }
    if (object->active == 0) { func_02081738(data_021469a0, data_021469ac); return 0; }
    if (mode == 1) return object->remaining;
    if (mode == 0) return 0;
    if (object->callback != 0) object->callback(object->context, -3);
    return 0;
}

/** Validate a borrowed object; mode 1 extracts up to `size` bytes from the
 * buffer at base + position, advances position and reduces remaining; mode 0
 * clears the caller-owned output; other modes clear it and report error -3.
 * Evidence: ARM 02081be4 also reads +0x14 base and writes +0x10 position. */
void func_02081be4(Cri020815b0Object *object, s32 mode, s32 size, Cri020815b0Buffer *output)
{
    if (object == 0) { func_02081738(data_021469cc, data_021469d8); return; }
    if (object->active == 0) { func_02081738(data_021469f4, data_02146a00); return; }
    if (mode == 0) { output->size = 0; output->data = 0; return; }
    if (mode == 1) {
        output->size = object->remaining < size ? object->remaining : size;
        output->data = object->base + object->position;
        object->position += output->size;
        object->remaining -= output->size;
        return;
    }
    output->size = 0;
    output->data = 0;
    if (object->callback != 0) object->callback(object->context, -3);
}

/** Validate a borrowed object and a caller-owned descriptor; ignore empty or
 * null buffers and modes 0/1, otherwise clear the descriptor and report
 * error -3 through the +0x1c callback.
 * Evidence: ARM 02081ce4 reads active +4, descriptor size/data and callback. */
void func_02081ce4(Cri020815b0Object *object, s32 mode, Cri020815b0Buffer *buffer)
{
    if (object == 0) { func_02081738(data_02146a20, data_02146a2c); return; }
    if (object->active == 0) { func_02081738(data_02146a48, data_02146a54); return; }
    if (buffer->size <= 0) return;
    if (buffer->data == 0) return;
    if (mode == 0 || (u32)mode == 1U) return;
    buffer->size = 0;
    buffer->data = 0;
    if (object->callback != 0) object->callback(object->context, -3);
}

/** Validate a borrowed object and descriptor, then return the descriptor's
 * bytes in mode 1: move position back by its size (clamped at zero), grow
 * remaining up to the initial size, and report error -3 if the descriptor did
 * not start at the new position. Mode 0 reports -3; other modes clear the
 * descriptor and report -3. Empty or null descriptors are ignored.
 * Evidence: ARM 02081da4 reads +0x10 position, +0x0c remaining, +0x14 base,
 * +0x18 initial size and the +0x1c callback; 02081be4 is the matching split. */
void func_02081da4(Cri020815b0Object *object, s32 mode, Cri020815b0Buffer *buffer)
{
    s32 size;
    s32 position;
    s32 remaining;
    if (object == 0) { func_02081738(data_02146a74, data_02146a80); return; }
    if (object->active == 0) { func_02081738(data_02146a9c, data_02146aa8); return; }
    size = buffer->size;
    if (size <= 0) return;
    if (buffer->data == 0) return;
    if (mode == 0) {
        if (object->callback != 0) object->callback(object->context, -3);
    } else if (mode == 1) {
        position = object->position - size;
        if (position <= 0) position = 0;
        object->position = position;
        remaining = object->remaining + buffer->size;
        object->remaining = object->size < remaining ? object->size : remaining;
        if (position != (u8 *)buffer->data - object->base && object->callback != 0)
            object->callback(object->context, -3);
    } else {
        buffer->size = 0;
        buffer->data = 0;
        if (object->callback != 0) object->callback(object->context, -3);
    }
}

/** Validate a borrowed object, compute zero (mode 0) or the signed clamped
 * remaining size (mode 1) or report error -3 for other modes, write the result
 * to caller-owned output, and return whether it equals the requested size.
 * Evidence: ARM 02081ef0 reads active +4, remaining +0x0c and callback +0x1c. */
s32 func_02081ef0(Cri020815b0Object *object, s32 mode, s32 size, s32 *output)
{
    s32 result;
    if (object == 0) { func_02081738(data_02146ac8, data_02146ad4); return 0; }
    if (object->active == 0) { func_02081738(data_02146af0, data_02146afc); return 0; }
    if (mode == 0) result = 0;
    else if (mode == 1) result = object->remaining < size ? object->remaining : size;
    else { result = 0; if (object->callback != 0) object->callback(object->context, -3); }
    *output = result;
    return result == size;
}

/** Fill the first free registration; ARM 02082324 establishes bounds and 12-byte stride.
 * Referenced words/labels must remain valid until registration is cleared. */
s32 func_02082324(s32 index, u32 first, u32 second, const char *label)
{
    Cri020815b0Registration *entry;
    s32 slot;
    if (index < 0 || index >= 8) { func_0208228c(data_02146b64); return -1; }
    entry = data_0217403c[index];
    for (slot = 0; slot < 6; slot++, entry++) {
        if (entry->first == 0) {
            entry->first = first;
            entry->second = second;
            if (label != 0) entry->label = label;
            else entry->label = data_02146b8c;
            break;
        }
    }
    if (slot == 6) { func_0208228c(data_02146b94); return -1; }
    return slot;
}

/** Clear the registration at category `index` [0,8) and slot [0,6); out-of-range
 * arguments report through 0208228c instead. Evidence: 020823d8 bounds-checks
 * both indices and zeroes the three 12-byte row words. */
void func_020823d8(s32 index, s32 slot)
{
    if (slot < 0 || slot >= 6) { func_0208228c(data_02146bc4); return; }
    if (index < 0 || index >= 8) { func_0208228c(data_02146be4); return; }
    data_0217403c[index][slot].first = 0;
    data_0217403c[index][slot].second = 0;
    data_0217403c[index][slot].label = 0;
}

/** Set a specified registration, reporting occupied slots before overwriting.
 * Evidence: 020824a0 bounds and stores; label storage remains caller-owned. */
void func_020824a0(s32 index, s32 slot, u32 first, u32 second, const char *label)
{
    Cri020815b0Registration *entry;
    if (slot < 0 || slot >= 6) { func_0208228c(data_02146c0c); return; }
    if (index < 0 || index >= 8) { func_0208228c(data_02146c30); return; }
    entry = &data_0217403c[index][slot];
    if (entry->first != 0) func_0208228c(data_02146c58);
    entry->first = first;
    entry->second = second;
    if (label != 0) entry->label = label;
    else entry->label = data_02146c90;
}

/** Acquire one of six provider-owned pool records and reset its cursor.
 * Evidence: 02081884 scans +4 with stride 36, sets callback and self-context.
 * The fixed +8 word is the original opaque marker; no ownership transfers. */
Cri020815b0Object *func_02081884(u8 *base, s32 size)
{
    Cri020815b0Object *result;
    s32 slot;
    Cri020815b0Object *entry = (Cri020815b0Object *)data_02173cac;
    for (slot = 0; slot < 6; slot++, entry++) {
        if (entry->active == 0) break;
    }
    if (slot == 6) return 0;
    result = &((Cri020815b0Object *)data_02173cac)[slot];
    result->active = 1;
    result->table = data_021467ec;
    result->base = base;
    result->size = size;
    result->marker = CRI020815B0_POOL_MARKER;
    result->callback = func_02081724;
    result->context = result;
    func_02081aa0(result);
    return result;
}
