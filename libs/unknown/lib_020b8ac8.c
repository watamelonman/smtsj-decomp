#include "libs/unknown/lib_020b8ac8.h"

/* Provider-owned state; the original 020b8ac8/020b8ad8 load this prefix. */
extern Unk020b8ac8State *Unk044904_Unk_045064(void);
/* Queries the borrowed pointer loaded by 020b8ad8; result domain unresolved. */
extern u32 func_02044ec4(void *input);
/* Writes the three command words, as established by stores in 020b8aec. */
extern void func_020b8aec(u32 command, u32 argument1, u32 argument2);
/* Registers three words in the provider's six-entry table (020b8b78 stores). */
extern void func_020b8b78(u32 id, u32 auxiliary, u32 flag);
/* Reads a signed script argument at the zero-based index. */
extern s32 func_0203ac00(s32 index);

/* ARM 020b8ad8 loads provider +0 and delegates; no ownership is transferred. */
u32 func_020b8ad8(void)
{
    return func_02044ec4(Unk044904_Unk_045064()->unk_00);
}

/* ARM 020b8b18 stores +0x0c/+0x10, querying the provider for each store. */
void func_020b8b18(u32 selector, u32 value)
{
    func_020b8ac8()->selector = selector;
    func_020b8ac8()->value = value;
}

/* ARM 020b8bfc supplies command 1 and two zero words, then completion 1. */
s32 func_020b8bfc(void)
{
    func_020b8aec(1, 0, 0);
    return 1;
}

/* ARM 020b8c3c supplies command 3 and two zero words, then completion 1. */
s32 func_020b8c3c(void)
{
    func_020b8aec(3, 0, 0);
    return 1;
}

/* ARM 020b8c58 supplies command 4 and two zero words, then completion 1. */
s32 func_020b8c58(void)
{
    func_020b8aec(4, 0, 0);
    return 1;
}

/* ARM 020b8bc0 tail-calls registration with literal 0xffff and flag 1. */
void func_020b8bc0(u32 id)
{
    func_020b8b78(id, 0xffff, 1);
}

/* ARM 020b8c74 truncates argument zero to 16 bits before submission. */
s32 func_020b8c74(void)
{
    func_020b8bc0((u16)func_0203ac00(0));
    return 1;
}

/* ARM 020b8ac8 adds four to the provider pointer; storage stays borrowed. */
Unk020b8ac8Command *func_020b8ac8(void)
{
    return &Unk044904_Unk_045064()->command;
}
