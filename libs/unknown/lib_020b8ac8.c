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

/* ARM 020b8c94 registers both unsigned halfword arguments in order. */
s32 func_020b8c94(void)
{
    func_020b8bc0((u16)func_0203ac00(0));
    func_020b8bc0((u16)func_0203ac00(1));
    return 1;
}

/* ARM 020b8d10 registers argument zero with flag 0, then argument one with 1. */
s32 func_020b8d10(void)
{
    func_020b8bd8((u16)func_0203ac00(0), 0);
    func_020b8bd8((u16)func_0203ac00(1), 1);
    return 1;
}

/* ARM 020b8b38 stores request +0..+12 and passes provider +0 as the ID. */
s32 func_020b8b38(s32 selector, s32 argument, s32 value, s32 flag)
{
    Unk020b8ac8State *state = Unk044904_Unk_045064();
    state->request.words[0] = selector;
    state->request.words[1] = argument;
    state->request.mode = value;
    state->request.argument = flag;
    return func_0204e9d8(&state->request, (u32)state->unk_00) != 0;
}

/* Returns the borrowed six-slot table; ARM 020b8b78 advances by 12 bytes. */
extern Unk020b8ac8Slot *Unk044904_Unk_045010(void);

/* ARM 020b8b78 writes only the first free triple; a full table is untouched. */
void func_020b8b78(u32 id, u32 auxiliary, u32 flag)
{
    Unk020b8ac8Slot *slot = Unk044904_Unk_045010();
    s32 i;
    for (i = 0; i < 6; i++, slot++) {
        if (slot->id == 0) {
            slot->id = id;
            slot->auxiliary = auxiliary;
            slot->flag = flag;
            return;
        }
    }
}

/* Borrowed destination prefix: expansion starts at +0x8c (ARM 020b8d6c). */
typedef struct Unk020b8ac8Expanded {
    u8 pad_00[0x2c];
    struct {
        u32 low;
        u32 value;
        u32 high;
    } entries[27];
} Unk020b8ac8Expanded;

/* One packed halfword of the source record: ten low bits, six high bits. */
typedef struct Unk020b8ac8Packed {
    u16 low : 10;
    u16 high : 6;
} Unk020b8ac8Packed;

/* Returns a borrowed 38-byte record; the caller requests its 19 packed halfwords. */
extern void *func_02049484(u32 index);

/* ARM 020b8d6c splits bits 0..9/10..15 into rows 8..26, setting value 300. */
s32 func_020b8d6c(void)
{
    Unk020b8ac8Packed *packed = func_02049484(func_0203ac00(0));
    Unk020b8ac8Expanded *output = (Unk020b8ac8Expanded *)func_020b8ad8();
    s32 i;
    for (i = 8; i <= 26; i++) {
        output->entries[i].low = packed[i - 8].low;
        output->entries[i].value = 300;
        output->entries[i].high = packed[i - 8].high;
    }
    return 1;
}
