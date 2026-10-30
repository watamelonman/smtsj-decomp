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
