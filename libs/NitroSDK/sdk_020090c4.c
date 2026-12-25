#include "libs/NitroSDK/sdk_020090c4.h"

/* External SDK entry points retain the delink symbol names because
 * config/arm9/symbols.txt is human-owned. */
extern void func_02006a8c(Unk020090c4_Object *object);
extern void func_02006b10(Unk020090c4_Object *object);
extern void func_02007eb0(u32 value);
extern void func_020081e0(u32 channel);
extern void func_02009578(u32 command, u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void func_02009550(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern s32 func_02009b64(void);
extern s32 func_02009ba0(void);
extern void func_0200a330(void);

extern Unk020090c4_Object data_02152628;

/* Writes 3 to the byte register at 0x04000247 through func_02007eb0, then
 * releases channel 0 through func_020081e0. The original calls these in this
 * order with no other state access. */
void func_02009230(void)
{
    func_02007eb0(3);
    func_020081e0(0);
}

/* Pushes command 1 for playerNo through func_02009578 with zero extra words.
 * The caller in lib_02029de4 passes a player's playerNo field. */
void func_02009248(u32 playerNo)
{
    func_02009578(1, playerNo, 0, 0, 0);
}

/* Pushes command 3 for playerNo through func_02009578 with zero extra words.
 * The caller in lib_02029de4 passes a player's playerNo field. */
void func_02009290(u32 playerNo)
{
    func_02009578(3, playerNo, 0, 0, 0);
}

/* Forwards both arguments to func_02009578 under the fixed command id 4;
 * the remaining two command words are zero. */
void func_020092b0(u32 arg0, u32 arg1)
{
    func_02009578(4, arg0, arg1, 0, 0);
}

/* Tail-calls func_02009550 with the fixed request type 6 and mode 2. The
 * caller at 02029de4 passes a player number and a volume value. */
void func_020092d0(u32 playerNo, s32 volume)
{
    func_02009550(playerNo, 6, volume, 2);
}

/* Tail-calls func_02009550 with the fixed request type 4 and mode 1. The
 * caller at 02029de4 passes a player number and a priority value. */
void func_020092e8(u32 playerNo, s32 priority)
{
    func_02009550(playerNo, 4, priority, 1);
}

/* Forwards both arguments to func_02009578 under the fixed command id 26;
 * the remaining two command words are zero. */
void func_020093f4(u32 arg0, u32 arg1)
{
    func_02009578(26, arg0, arg1, 0, 0);
}

/* Forwards both arguments to func_02009578 under the fixed command id 27;
 * the remaining two command words are zero. */
void func_02009414(u32 arg0, u32 arg1)
{
    func_02009578(27, arg0, arg1, 0, 0);
}

/* Forwards both arguments to func_02009578 under the fixed command id 21;
 * the remaining two command words are zero. */
void func_0200945c(u32 arg0, u32 arg1)
{
    func_02009578(21, arg0, arg1, 0, 0);
}

/* Forwards both arguments to func_02009578 under the fixed command id 30;
 * the remaining two command words are zero. */
void func_020094c8(u32 arg0, u32 arg1)
{
    func_02009578(30, arg0, arg1, 0, 0);
}

/* Forwards both arguments to func_02009578 under the fixed command id 31;
 * the remaining two command words are zero. */
void func_020094e8(u32 arg0, u32 arg1)
{
    func_02009578(31, arg0, arg1, 0, 0);
}

/* Acquires the shared object at data_02152628 through the SDK lock helper. */
void func_020095f4(void)
{
    func_02006a8c(&data_02152628);
}

/* Releases the shared object at data_02152628 through the SDK unlock helper. */
void func_02009608(void)
{
    func_02006b10(&data_02152628);
}

/* Returns the number of unused entries in a 256-entry table: func_02009b64
 * counts the list at data_02152640 +0, func_02009ba0 counts the list at +8,
 * and the original subtracts both counts from 0x100. */
s32 func_02009bdc(void)
{
    s32 first = func_02009b64();

    return (0x100 - first) - func_02009ba0();
}

/* Returns the entry count at object +0x38. The caller at 0202c364 compares an
 * index against this count before indexing the entry array. */
u32 func_0200a2ac(Unk020090c4_Counted *object)
{
    return object->count;
}

/* Forwards to the PXI setup helper func_0200a330; the original is a bare
 * interworking tail call. */
void func_0200a324(void)
{
    func_0200a330();
}
