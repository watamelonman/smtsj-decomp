#include "libs/unknown/lib_020b8ac8.h"

/* Provider-owned state; the original 020b8ac8/020b8ad8 load this prefix. */
extern Unk020b8ac8State *Unk044904_Unk_045064(void);
/* Queries the borrowed pointer loaded by 020b8ad8; result domain unresolved. */
extern u32 func_02044ec4(void *input);
/* Registers three words in the provider's six-entry table (020b8b78 stores). */
extern void func_020b8b78(u32 id, u32 auxiliary, u32 flag);
/* Reads a signed script argument at the zero-based index. */
extern s32 func_0203ac00(s32 index);

/* Forwards four command words; stores in ARM 020b8b38 establish the contract. */
extern s32 func_020b8b38(s32 selector, s32 argument, s32 value, s32 flag);
/* Accepts the halfword ID forwarded by ARM 020b8d4c; provider retains storage. */
extern void func_020ba78c(s32 id);
/* Stores the script result; ARM 020b8dd4 passes the command Boolean here. */
extern void Unk03aae8_Unk_03acf4(u32 value);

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

/* ARM 020b8d4c submits the low halfword of script argument zero. */
s32 func_020b8d4c(void)
{
    func_020ba78c((u16)func_0203ac00(0));
    return 1;
}

/* ARM 020b8c18 publishes command 2 with script argument zero. */
s32 func_020b8c18(void)
{
    func_020b8aec(2, func_0203ac00(0), 0);
    return 1;
}

/* ARM 020b8cc8 submits a halfword ID with registration flag zero. */
s32 func_020b8cc8(void)
{
    func_020b8bd8((u16)func_0203ac00(0), 0);
    return 1;
}

/* ARM 020b8cec submits a halfword ID with registration flag one. */
s32 func_020b8cec(void)
{
    func_020b8bd8((u16)func_0203ac00(0), 1);
    return 1;
}

/* ARM 020b8dd4 submits argument zero and publishes the command Boolean. */
s32 func_020b8dd4(void)
{
    Unk03aae8_Unk_03acf4(func_020b8b38(1, func_0203ac00(0), 0, 0));
    return 1;
}

/* ARM 020b8e00 uses selector 2 and publishes the command Boolean. */
s32 func_020b8e00(void)
{
    Unk03aae8_Unk_03acf4(func_020b8b38(2, func_0203ac00(0), 0, 0));
    return 1;
}

/* ARM 020b8bd8 supplies the borrowed provider word as registration auxiliary. */
void func_020b8bd8(u32 id, u32 flag)
{
    func_020b8b78(id, (u32)Unk044904_Unk_045064()->unk_00, flag);
}

/* ARM 020b8aec reacquires caller-borrowed command storage before each store. */
void func_020b8aec(u32 command, u32 argument1, u32 argument2)
{
    func_020b8ac8()->unk_00 = command;
    func_020b8ac8()->unk_04 = argument1;
    func_020b8ac8()->unk_08 = argument2;
}

/* ARM 20b8e2c submits selector 3 and argument zero, publishing the result. */
s32 func_020b8e2c(void)
{
    Unk03aae8_Unk_03acf4(func_020b8b38(3, func_0203ac00(0), 0, 0));
    return 1;
}

/* ARM 20b8e58 submits selector 5 and argument zero, publishing the result. */
s32 func_020b8e58(void)
{
    Unk03aae8_Unk_03acf4(func_020b8b38(5, func_0203ac00(0), 0, 0));
    return 1;
}

/* ARM 20b8e84 submits selector 6 and argument zero, publishing the result. */
s32 func_020b8e84(void)
{
    Unk03aae8_Unk_03acf4(func_020b8b38(6, func_0203ac00(0), 0, 0));
    return 1;
}

/* ARM 20b8eb0 submits selector 7 and argument zero, publishing the result. */
s32 func_020b8eb0(void)
{
    Unk03aae8_Unk_03acf4(func_020b8b38(7, func_0203ac00(0), 0, 0));
    return 1;
}

/* ARM 20b8edc submits selector 8 and argument zero, publishing the result. */
s32 func_020b8edc(void)
{
    Unk03aae8_Unk_03acf4(func_020b8b38(8, func_0203ac00(0), 0, 0));
    return 1;
}

/* ARM 20b8f08 submits selector 9 and argument zero, publishing the result. */
s32 func_020b8f08(void)
{
    Unk03aae8_Unk_03acf4(func_020b8b38(9, func_0203ac00(0), 0, 0));
    return 1;
}

/* ARM 20b8f34 submits selector 10 and argument zero, publishing the result. */
s32 func_020b8f34(void)
{
    Unk03aae8_Unk_03acf4(func_020b8b38(10, func_0203ac00(0), 0, 0));
    return 1;
}

/* ARM 20b8f60 submits selector 11 and argument zero, publishing the result. */
s32 func_020b8f60(void)
{
    Unk03aae8_Unk_03acf4(func_020b8b38(11, func_0203ac00(0), 0, 0));
    return 1;
}
