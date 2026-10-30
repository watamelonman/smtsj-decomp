/* Partial CRI unit; remaining functions continue to link from the delink. */
#include "types.h"

/* Existing providers borrow the message or consume the numeric call tag. */
extern void func_0208228c(const char *message);
extern void func_0208211c(s32 tag);
extern void func_02082168(s32 tag);
extern const char data_0214681c[];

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
 * the literal load at 02081728 establishes this address, not its meaning. */
void func_02081724(void)
{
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

/** Opaque borrowed CRI object; providers validate and interpret its fields. */
typedef struct Cri020815b0Object Cri020815b0Object;

extern u32 func_020815d4(Cri020815b0Object *object);
extern u32 func_0208164c(Cri020815b0Object *object);
extern void func_02081930(Cri020815b0Object *object);
extern void func_02081aa0(Cri020815b0Object *object);
extern void func_02081f9c(void);
extern void func_02081fc4(void);
extern void func_0208178c(void);
extern void func_02081804(void);
extern void func_0208201c(void);
extern void func_0208208c(void);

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

extern u32 func_020816c4(Cri020815b0Object *object);
extern u32 func_020819b4(Cri020815b0Object *object);
extern Cri020815b0Object *func_02081884(u32 first, u32 second);
extern void func_02081a34(Cri020815b0Object *object, u32 first, u32 second);
extern void func_020823d8(s32 first, s32 second);

/** Borrowed shared state; volatile count preserves the observed post-store read.
 * See DEC-541 for the access contract. */
typedef struct Cri020815b0Nesting {
    u32 unknown;
    u32 pending;
    volatile u32 count;
} Cri020815b0Nesting;
extern Cri020815b0Nesting data_02173d84;

/** Provider-owned word pair; interpretation stays with the existing consumer. */
typedef struct Cri020815b0Pair {
    u32 first;
    u32 second;
} Cri020815b0Pair;
extern Cri020815b0Pair data_02173ff4;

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
void func_02082544(u32 first, u32 second)
{
    func_020821e0();
    data_02173ff4.first = first;
    data_02173ff4.second = second;
    func_020821f0();
}

/** Forward two setup words and return the borrowed slot from 02081884.
 * Evidence: 02081858 preserves both arguments and result across entry/exit. */
Cri020815b0Object *func_02081858(u32 first, u32 second)
{
    Cri020815b0Object *result;
    func_02081fec();
    result = func_02081884(first, second);
    func_02081ff8();
    return result;
}

/** Forward the borrowed object and its +0x1c/+0x20 replacement words.
 * Evidence: 02081a34 validates the object before storing both words. */
void func_02081a08(Cri020815b0Object *object, u32 first, u32 second)
{
    func_02081fec();
    func_02081a34(object, first, second);
    func_02081ff8();
}

/** Borrowed two-word buffer descriptor; providers interpret its pointer and size. */
typedef struct Cri020815b0Buffer {
    void *data;
    s32 size;
} Cri020815b0Buffer;

extern s32 func_02081b28(Cri020815b0Object *object, s32 mode);
extern void func_02081be4(Cri020815b0Object *object, s32 mode, s32 size,
                         Cri020815b0Buffer *output);
extern void func_02081ce4(Cri020815b0Object *object, s32 mode, Cri020815b0Buffer *buffer);
extern void func_02081da4(Cri020815b0Object *object, s32 mode, Cri020815b0Buffer *buffer);
extern s32 func_02081ef0(Cri020815b0Object *object, s32 mode, s32 size, s32 *output);
extern s32 func_02082324(s32 index, u32 first, u32 second, const char *label);
extern void func_020824a0(s32 index, s32 slot, u32 first, u32 second, const char *label);
extern void func_0208d68c(char *output, u32 capacity, const char *text);
extern void func_0208d6b0(char *output, u32 capacity, const char *text);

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
