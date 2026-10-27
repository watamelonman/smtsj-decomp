#include "types.h"

/* Partial CRI state layout. func_02083d9c and func_02084310 are both called
 * with the same caller word in r0 (02083d74 and 02083d84), and load +0x5c and
 * +0x68 respectively. The gap between the observed words is opaque. */
typedef struct Unk02083954State {
    u8 pad_000[0x5c];
    u32 unk_05c;
    u8 pad_060[8];
    u32 unk_068;
} Unk02083954State;

extern void func_020843a8(void);
extern void func_02084444(void);
extern void func_0208439c(u32 object, u32 value);

/** Tail-forwards to the CRI setup routine at 020843a8, which initializes the
 * 021750f0-owned state and calls func_02085b80. No arguments or result are
 * observable at the call site (0207c544). */
void func_02083954(void)
{
    func_020843a8();
}

/** Tail-forwards to the teardown routine at 02084444, which decrements the
 * 021750f0 reference count and releases four 72-byte rows when it hits zero.
 * The call site (0207c674) passes no arguments. */
void func_02083960(void)
{
    func_02084444();
}

/** Tail-forwards the two caller words through func_0208439c, itself a thunk to
 * func_02085350, which stores them at 02175238/+4. The call site (0207c558)
 * loads a pointer into r0 and zero into r1, so both words are named by their
 * forwarding role only. */
void func_0208396c(u32 object, u32 value)
{
    func_0208439c(object, value);
}

/** Verified no-op: the target is a lone bx lr. The caller at 02080290 leaves
 * r0/r1 populated but the original body reads neither, so the parameters are
 * kept only to describe that call contract. */
void func_02083a44(u32 object, u32 value)
{
    (void)object;
    (void)value;
    return;
}

/** Always reports zero. The caller at 0208030c passes the same two words as
 * func_02083a44 and stores the result; the constant is the whole contract. */
u32 func_02083a48(u32 object, u32 value)
{
    (void)object;
    (void)value;
    return 0;
}

/** Read the state word at +0x5c. Called by the 02083d38 dispatcher for command
 * 300; the value is returned to the caller unchanged. */
u32 func_02083d9c(Unk02083954State *state)
{
    return state->unk_05c;
}

/** Always reports zero for dispatcher command 200 (02083d7c). No state is
 * read, so the zero is returned without touching the caller's word. */
u32 func_02084308(void)
{
    return 0;
}

/** Read the state word at +0x68. Called by the 02083d38 dispatcher for command
 * 201; the value is returned to the caller unchanged. */
u32 func_02084310(Unk02083954State *state)
{
    return state->unk_068;
}
