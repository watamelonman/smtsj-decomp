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
