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

extern u32 func_02007a58(void);
extern u32 func_02007a6c(u32 state);
extern void func_02009dac(s32 message);

/* SNDi_SetAlarmHandler at 02009d7c stores the callback and argument before
 * incrementing the byte at +8 in each twelve-byte record. */
typedef struct {
    void (*callback)(void *);
    void *argument;
    u8 id;
} AlarmCallback;

extern AlarmCallback data_02154120[];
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

/* Queue sequence preparation (command 2) with a byte offset from seqBase. */
void func_02009268(u32 playerNo, const void *seqBase, u32 seqOffset, void *bank)
{
    func_02009578(2, playerNo, (u32)seqBase, seqOffset, (u32)bank);
}

/* Limit the selected player tracks to the given channels (command 9). */
void func_02009300(u32 playerNo, u32 trackMask, u32 channelMask)
{
    func_02009578(9, playerNo, trackMask, channelMask, 0);
}

/* Start timers for the channel, capture and alarm masks (command 12). */
void func_02009328(u32 channels, u32 captures, u32 alarms, u32 flags)
{
    func_02009578(12, channels, captures, alarms, flags);
}

/* Queue wave data invalidation for the supplied address range (command 32). */
void func_02009508(const void *start, const void *end)
{
    func_02009578(32, (u32)start, (u32)end, 0, 0);
}

/* Dispatch the sound FIFO payload with IRQs masked, ignoring tag and error. */
void func_02009bf8(u32 tag, u32 data, s32 error)
{
    u32 state = func_02007a58();

    func_02009dac((s32)data);
    func_02007a6c(state);
}

/* Advance the indexed alarm ID modulo 256 to invalidate stale callbacks. */
void func_02009d5c(u32 alarm)
{
    AlarmCallback *entry = &data_02154120[alarm];

    entry->id++;
}

/* Return the initial program and index without reading the bank. */
SdkInstrumentPosition func_0200a0dc(const Unk020090c4_Counted *bank)
{
    SdkInstrumentPosition position;

    position.program = 0;
    position.index = 0;
    return position;
}

/* Test the shared PXI callback bit for tag 0..31 on processor 0 or 1. */
s32 func_0200a47c(u32 tag, u32 processor)
{
    volatile u32 *systemWork = (volatile u32 *)0x027ffc00;

    return (systemWork[0x388 / sizeof(u32) + processor] & (1u << tag)) ? 1 : 0;
}
