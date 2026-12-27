#include "libs/NitroSDK/sdk_020090c4.h"

/* PXI FIFO message layout from nitro/PXI_fifo_shared.h: a 5-bit tag, the
 * error flag and 26 bits of data share one FIFO word. The ARM9 FIFO control
 * register is at 0x04000184 and the send register at 0x04000188. */
typedef union {
    struct {
        u32 tag : 5;
        u32 err : 1;
        u32 data : 26;
    } e;
    u32 raw;
} PXIFifoMessage;

#define reg_PXI_SUBP_FIFO_CNT (*(volatile u16 *)0x04000184)
#define reg_PXI_SEND_FIFO (*(volatile u32 *)0x04000188)

/* External SDK entry points retain the delink symbol names because
 * config/arm9/symbols.txt is human-owned. */
extern void func_02006a8c(Unk020090c4_Object *object);
extern void func_02006b10(Unk020090c4_Object *object);
extern void func_02007eb0(u32 value);
extern void func_020081e0(u32 channel);
extern void func_0200a330(void);

extern u32 func_02007a58(void);
extern u32 func_02007a6c(u32 state);
extern void func_02007ac8(u32 ticks);
extern void func_02006c5c(const void *memory, u32 size);
extern void func_02006c94(const void *memory, u32 size);
extern s32 func_0200a4a0(s32 fifotag, u32 data, s32 err);

/* SNDi_SetAlarmHandler at 02009d7c stores the callback and argument before
 * incrementing the byte at +8 in each twelve-byte record. */
typedef struct {
    void (*callback)(void *);
    void *argument;
    u8 id;
} AlarmCallback;

extern AlarmCallback data_02154120[];
extern Unk020090c4_Object data_02152628;

extern void func_02006a74(Unk020090c4_Object *object);
extern void func_0200961c(void);
extern void func_02006c78(void *start, u32 size);

/* SND_command.c links records ahead of the opcode and four payload words. */
struct SndCommand {
    struct SndCommand *next;
    u32 opcode;
    u32 args[4];
};

extern SndCommand *func_02009800(u32 flags);
extern SndCommand *func_020096f0(u32 flags);
extern s32 func_020098c0(u32 flags);
extern s32 func_02006880(void);
extern SdkFifoCallback data_02154188[];

/* Command-state block at data_02152640. The free-list head is at +0 and the
 * reserve-list head at +8 (func_02009b64/func_02009ba0 count them), the
 * reserve-list tail at +0xc (func_02009888 appends there), the finished tag
 * at +4 and the current tag at +0x20; func_02009ca4 links through +0 and
 * clears the free-list end at +0x10. func_020096f0 reads the queue cursor at
 * +0x14 and func_020098c0 reads the write cursor at +0x18 and the outstanding
 * count at +0x1c, matching SND_command.c. */
typedef struct {
    SndCommand *freeList;
    u32 finishedTag;
    SndCommand *reserveList;
    SndCommand *reserveListEnd;
    SndCommand *freeListEnd;
    s32 queueRead;
    s32 queueWrite;
    s32 waitingCount;
    u32 currentTag;
} CommandState;

/* PXI_fifo.c's one-shot initialisation flag, which follows the shared-work
 * pointer at data_02154180 in .bss. */
extern u16 data_02154184;
extern void func_02005a08(u32 mask);
extern void func_020057d8(u32 mask, void (*handler)(void));
extern void func_020059a8(u32 mask);
extern void func_0200a528(void);

/* SND_bank_shared.h drum and key-split layouts; the shared instrument entry
 * types come from the unit header. */
typedef struct {
    u8 key[8];
    SdkInstData instruments[];
} SndKeySplit;

typedef struct {
    u8 minKey;
    u8 maxKey;
    SdkInstData instruments[];
} SndDrumSet;

s32 func_0200a0fc(const SdkSoundBankData *bank, SdkInstData *instData,
                  SdkInstrumentPosition *position);
void func_02009f30(SdkSoundBankData *bank, s32 index, SdkSoundWaveArc *waveArc);

/* Set once by func_020095bc so the sound library initialises only once. */
extern u32 data_02152624;

/* Shared sound work at data_02154180 in the public SND_work_shared.h layout:
 * finished tag at +0, player status at +4, channel status at +8 and capture
 * status at +0xa. The pointer itself is the exported symbol. */
extern CommandState data_02152640;
extern SdkSharedWork *data_02154180;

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

/* SND_SetChannelVolume: public SND_interface.c sends command 20 with the
 * channel mask, volume and shift; the original forwards all three words. */
void func_02009434(u32 channels, s32 volume, s32 shift)
{
    func_02009578(20, channels, volume, shift, 0);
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

/* SND_SetOutputSelector: public SND_interface.c sends command 25 with the
 * left, right, channel-1 and channel-3 selectors unchanged. */
void func_02009528(u32 left, u32 right, u32 channel1, u32 channel3)
{
    func_02009578(25, left, right, channel1, channel3);
}

/* SNDi_SetPlayerParam: public SND_interface.c sends command 6 with the player
 * number, parameter offset, value and size; func_020092d0/func_020092e8 use
 * it for volume and channel priority. */
void func_02009550(u32 player, u32 offset, u32 data, s32 size)
{
    func_02009578(6, player, offset, data, size);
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

/* SND_GetCurrentCommandTag: public SND_command.c returns the finished tag when
 * no command is reserved, otherwise the current tag, with IRQs masked. */
u32 func_02009ae8(void)
{
    u32 state = func_02007a58();
    u32 tag;

    if (data_02152640.reserveList == 0)
        tag = data_02152640.finishedTag;
    else
        tag = data_02152640.currentTag;
    func_02007a6c(state);
    return tag;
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

/* RequestCommandProc: public SND_command.c retries the tag-7 FIFO request
 * until func_0200a4a0 reports success (a non-negative result). */
void func_02009c7c(void)
{
    while (func_0200a4a0(7, 0, 0) < 0) {
    }
}

/* SND_AlarmInit: public SND_alarm.c clears the callback, argument and id of
 * each of the eight twelve-byte alarm records at data_02154120. */
void func_02009d2c(void)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        data_02154120[i].callback = 0;
        data_02154120[i].argument = 0;
        data_02154120[i].id = 0;
    }
}

/* Advance the indexed alarm ID modulo 256 to invalidate stale callbacks. */
void func_02009d5c(u32 alarm)
{
    AlarmCallback *entry = &data_02154120[alarm];

    entry->id++;
}

/* SND_GetPlayerStatus: public SND_work.c invalidates the shared player status
 * at +4 before reading it. */
u32 func_02009df0(void)
{
    func_02006c5c(&data_02154180->playerStatus, 4);
    return data_02154180->playerStatus;
}

/* SNDi_GetFinishedCommandTag: public SND_work.c invalidates the finished tag
 * at +0 before reading it. */
u32 func_02009e1c(void)
{
    func_02006c5c(&data_02154180->finishedCommandTag, 4);
    return data_02154180->finishedCommandTag;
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
    u32 *systemWork = (u32 *)0x027ffc00;

    return (systemWork[0x388 / sizeof(u32) + processor] & (1u << tag)) ? 1 : 0;
}

/* SND_Init: public SND_main.c initialises the mutex, command queue and alarm
 * table once, guarded by the flag at data_02152624. lib_02029de4 calls it
 * during sound-system startup. */
void func_020095bc(void)
{
    if (data_02152624 == 0) {
        data_02152624 = 1;
        func_02006a74(&data_02152628);
        func_0200961c();
        func_02009d2c();
    }
}

/* SND_PushCommand step of public SND_command.c: appends command to the
 * reserve list with IRQs masked and terminates the list at it. */
void func_02009888(SndCommand *command)
{
    u32 state = func_02007a58();

    SndCommand *end = data_02152640.reserveListEnd;

    if (end == 0) {
        data_02152640.reserveList = command;
        data_02152640.reserveListEnd = command;
    } else {
        end->next = command;
        data_02152640.reserveListEnd = command;
    }
    command->next = 0;
    func_02007a6c(state);
}

/* SND_CountFreeCommand: counts the free command list with IRQs masked. */
s32 func_02009b64(void)
{
    u32 state = func_02007a58();
    s32 count = 0;
    SndCommand *command;

    for (command = data_02152640.freeList; command != 0; command = command->next)
        count++;
    func_02007a6c(state);
    return count;
}

/* SND_CountReservedCommand: counts the reserved command list with IRQs masked. */
s32 func_02009ba0(void)
{
    u32 state = func_02007a58();
    s32 count = 0;
    SndCommand *command;

    for (command = data_02152640.reserveList; command != 0; command = command->next)
        count++;
    func_02007a6c(state);
    return count;
}

/* SND_SetWaveDataAddress: public SND_bank.c stores the entry under the sound
 * mutex and writes the updated word back from the data cache. */
void func_0200a2b4(Unk020090c4_Counted *table, s32 index, const void *data)
{
    func_020095f4();
    table->offsets[index] = (u32)data;
    func_02006c78(&table->offsets[index], sizeof(u32));
    func_02009608();
}

/* SND_GetWaveDataAddress: public SND_bank.c returns the entry under the sound
 * mutex, resolving values below 0x02000000 as offsets from the table. */
const void *func_0200a2e8(const Unk020090c4_Counted *table, s32 index)
{
    u32 address;

    func_020095f4();
    address = table->offsets[index];
    if (address != 0) {
        if (address < 0x02000000)
            address = (u32)((const u8 *)table + address);
    } else {
        address = 0;
    }
    func_02009608();
    return (const void *)address;
}


/* SNDi_SetAlarmHandler: public SND_alarm.c stores the callback and argument
 * and returns the alarm record's incremented ID byte. */
u32 func_02009d7c(u32 alarm, void (*callback)(void *), void *argument)
{
    AlarmCallback *entry = &data_02154120[alarm];

    entry->callback = callback;
    entry->argument = argument;
    entry->id++;
    return entry->id;
}

/* SND_SetupAlarm: public SND_alarm.c registers the callback, then sends
 * command 18 with the alarm, tick, period and the new alarm ID. The stream
 * code in lib_0202a890 uses it for its periodic callback. */
void func_020093b4(u32 alarm, u32 tick, u32 period, void (*callback)(void *), void *argument)
{
    func_02009578(18, alarm, tick, period, func_02009d7c(alarm, callback, argument));
}

/* SND_SetupChannelPcm in SND_interface.c packs timer, gain and loop fields
 * into the three non-address words of command 14. */
void func_0200947c(u32 channel, u32 format, const void *samples, u32 loopMode,
                   u32 loopStart, u32 length, u32 volume, u32 shift, u32 timer, u32 pan)
{
    func_02009578(14, channel | (timer << 16), (u32)samples,
                  (volume << 24) | (shift << 22) | length,
                  (loopMode << 26) | (format << 24) | (pan << 16) | loopStart);
}

/* PushCmd4 in SND_interface.c fills the record before publishing it. */
void func_02009578(u32 opcode, u32 a, u32 b, u32 c, u32 d)
{
    SndCommand *command = func_02009800(1);
    if (!command)
        return;
    command->opcode = opcode;
    command->args[0] = a;
    command->args[1] = b;
    command->args[2] = c;
    command->args[3] = d;
    func_02009888(command);
}

/* SND_IsFinishedCommandTag in SND_command.c uses half the counter range
 * to distinguish an upcoming tag from one preceding a wrap. */
s32 func_02009b14(u32 tag)
{
    u32 state = func_02007a58();
    u32 finished = data_02152640.finishedTag;
    s32 result;

    if (tag > finished) {
        if (tag - finished < 0x80000000u)
            result = 0;
        else
            result = 1;
    } else {
        result = finished - tag < 0x80000000u;
    }
    func_02007a6c(state);
    return result;
}

/* AllocCommand in SND_command.c removes the head and clears the tail
 * when claiming the last free record. */
SndCommand *func_02009ca4(void)
{
    u32 state = func_02007a58();
    SndCommand *command = data_02152640.freeList;
    if (!command) {
        func_02007a6c(state);
        return 0;
    }
    data_02152640.freeList = command->next;
    if (!data_02152640.freeList)
        data_02152640.freeListEnd = 0;
    func_02007a6c(state);
    return command;
}

/* IsCommandAvailable in SND_command.c probes the emulator register with
 * interrupts masked so the reply belongs to this request. */
s32 func_02009cec(void)
{
    volatile u32 *probe = (volatile u32 *)0x04fff200;
    u32 state, response;
    if (!func_02006880())
        return 1;
    state = func_02007a58();
    *probe = 16;
    response = *probe;
    func_02007a6c(state);
    return response != 0;
}

/* SND_alarm.c uses the second message byte to reject stale alarm events. */
void func_02009dac(s32 message)
{
    AlarmCallback *entry = &data_02154120[message & 0xff];
    if (((message >> 8) & 0xff) != entry->id)
        return;
    if (entry->callback)
        entry->callback(entry->argument);
}

/* Bank-owned links flushed as eight-byte records by SND_DestroyWaveArc. */
struct SdkWaveLink {
    Unk020090c4_Counted *archive;
    struct SdkWaveLink *next;
};

/* SND_DestroyWaveArc in SND_bank.c clears both pointers under the mutex
 * and publishes each disconnected link to shared memory. */
void func_0200a094(Unk020090c4_Counted *archive)
{
    struct SdkWaveLink *link;
    func_020095f4();
    link = archive->head;
    while (link) {
        struct SdkWaveLink *next = link->next;
        link->archive = 0;
        link->next = 0;
        func_02006c78(link, sizeof(*link));
        link = next;
    }
    func_02009608();
}

/* PXI_SetFifoRecvCallback in PXI_fifo.c updates the local receiver and
 * shared readiness bit in the same interrupt-disabled interval. */
void func_0200a430(u32 tag, SdkFifoCallback callback)
{
    u32 *systemWork = (u32 *)0x027ffc00;
    u32 state = func_02007a58();
    data_02154188[tag] = callback;
    if (callback)
        systemWork[0x388 / sizeof(u32)] |= 1u << tag;
    else
        systemWork[0x388 / sizeof(u32)] &= ~(1u << tag);
    func_02007a6c(state);
}

/* SND_StopTimer: public SND_interface.c invalidates the callback id of every
 * selected alarm in the mask, then sends command 13 with all four arguments. */
void func_02009350(u32 chnBitMask, u32 capBitMask, u32 alarmBitMask, u32 flags)
{
    s32 i = 0;
    u32 tmpMask = alarmBitMask;

    while (i < 8 && tmpMask != 0) {
        if (tmpMask & 1)
            func_02009d5c((u32)i);
        i++;
        tmpMask >>= 1;
    }
    func_02009578(13, chnBitMask, capBitMask, alarmBitMask, flags);
}

/* SND_AllocCommand: public SND_command.c probes command support, allocates a
 * free record, and for a blocking request waits for replies or flushes the
 * reserve list before retrying. */
SndCommand *func_02009800(u32 flags)
{
    SndCommand *command;

    if (!func_02009cec())
        return 0;

    command = func_02009ca4();
    if (command != 0)
        return command;

    if ((flags & 1) == 0)
        return 0;

    if (func_02009bdc() > 0) {
        while (func_020096f0(0) != 0) {
        }

        command = func_02009ca4();
        if (command != 0)
            return command;
    } else {
        func_020098c0(1);
    }

    func_02009c7c();

    do {
        func_020096f0(1);
        command = func_02009ca4();
    } while (command == 0);

    return command;
}

/* SND_WaitForCommandProc: public SND_command.c drains already-finished
 * replies, requests a command-processor wakeup, then blocks until the tag
 * reports completion. */
void func_02009a7c(u32 tag)
{
    if (func_02009b14(tag))
        return;

    while (func_020096f0(0) != 0) {
    }

    if (func_02009b14(tag))
        return;

    func_02009c7c();

    if (func_02009b14(tag))
        return;

    do {
        func_020096f0(1);
    } while (!func_02009b14(tag));
}

/* InitPXI: the sound command unit registers the sound FIFO receiver, checks
 * that commands are available, and waits for the ARM7 side to become ready.
 * PXI_FIFO_TAG_SOUND is 7 and PXI_PROC_ARM7 is 1 in PXI_fifo_shared.h. */
void func_02009c1c(void)
{
    func_0200a430(7, func_02009bf8);

    if (!func_02009cec())
        return;

    if (func_0200a47c(7, 1))
        return;

    do {
        func_02007ac8(100);
    } while (!func_0200a47c(7, 1));
}

/* SNDi_InitSharedWork: public SND_work.c zeros the completion tag, status
 * fields and player tick counters. Local and global variables start at -1.
 * Flush the entire 0x280-byte block for ARM7. */
void func_02009e44(SdkSharedWork *sw)
{
    s32 i;
    s32 j;

    sw->playerStatus = 0;
    sw->channelStatus = 0;
    sw->captureStatus = 0;
    sw->finishedCommandTag = 0;

    for (i = 0; i < 16; i++) {
        sw->players[i].tickCounter = 0;
        for (j = 0; j < 16; j++)
            sw->players[i].localVars[j] = -1;
    }

    for (i = 0; i < 16; i++)
        sw->globalVars[i] = -1;

    func_02006c94(sw, sizeof(*sw));
}

/* SND_CalcChannelVolume: public SND_util.c clamps the decibel value to
 * [-723, 0], looks up the low volume byte in the ROM table at 0x0212ac10 and
 * selects a 0..3 high byte from the four decibel ranges. The table address is
 * a fixed ROM literal with no relocation, so propagation is disabled to keep
 * it as a literal load. See DEC-022. */
#pragma push
#pragma opt_propagation off
u16 func_02009ec0(s32 x)
{
    int decibels = (int)x;

    if (decibels < -723)
        decibels = -723;
    else if (decibels > 0)
        decibels = 0;

    const u8 *table = (const u8 *)0x0212ac10;
    u32 resultLo = table[decibels + 723];
    u32 resultHi;

    if (decibels < -240) {
        resultHi = 3;
    } else {
        if (decibels < -120) {
            resultHi = 2;
        } else {
            if (decibels < -60) {
                resultHi = 1;
            } else {
                resultHi = 0;
            }
        }
    }

    return (u16)((resultHi << 8u) | resultLo);
}
#pragma pop

/* SND_DestroyBank: public SND_bank.c detaches each of the bank's four wave
 * archive links under the sound mutex and publishes the changed link or
 * archive prefix to memory. */
void func_02009ffc(void *bank)
{
    SdkSoundBankData *bankData = bank;
    s32 i;

    func_020095f4();

    for (i = 0; i < 4; i++) {
        SdkSoundWaveArcLink *curWaveArcLink = &bankData->waveArcLinks[i];
        SdkSoundWaveArc *curWaveArc = bankData->waveArcLinks[i].waveArc;

        if (curWaveArc == 0)
            continue;

        if (curWaveArcLink == curWaveArc->waveArcLLHead) {
            curWaveArc->waveArcLLHead = bankData->waveArcLinks[i].waveArcLLnext;
            func_02006c78(curWaveArc, sizeof(*curWaveArc));
        } else {
            SdkSoundWaveArcLink *cur;

            for (cur = curWaveArc->waveArcLLHead; cur != 0; cur = cur->waveArcLLnext) {
                if (&bankData->waveArcLinks[i] == cur->waveArcLLnext)
                    break;
            }

            cur->waveArcLLnext = bankData->waveArcLinks[i].waveArcLLnext;
            func_02006c78(cur, sizeof(*cur));
        }
    }

    func_02009608();
}

/* PXI_SendWordByFifo: public PXI_fifo.c packs the 5-bit tag, 1-bit error flag
 * and 26-bit data into the FIFO message, then sends it with the error and
 * full checks in PXIi_SetToFifo. */
s32 func_0200a4a0(s32 fifotag, u32 data, s32 err)
{
    PXIFifoMessage fifomsg;

    fifomsg.e.tag = (u32)fifotag;
    fifomsg.e.err = (u32)err;
    fifomsg.e.data = data;

    if (reg_PXI_SUBP_FIFO_CNT & 0x4000) {
        reg_PXI_SUBP_FIFO_CNT |= 0xc000;
        return -1;
    }

    u32 enabled = func_02007a58();
    if (reg_PXI_SUBP_FIFO_CNT & 2) {
        func_02007a6c(enabled);
        return -2;
    }

    reg_PXI_SEND_FIFO = fifomsg.raw;
    func_02007a6c(enabled);
    return 0;
}

/* SND_AssignWaveArc: under the sound mutex, unlink the bank's previous wave
 * archive at this index, then push the bank's link onto the new archive's
 * chain and publish the bank and archive. Evidence: SND_bank.c and the call
 * pattern in lib_02029de4. */
void func_02009f30(SdkSoundBankData *bank, s32 index, SdkSoundWaveArc *waveArc)
{
    SdkSoundWaveArc *selected;
    SdkSoundWaveArcLink *cur;
    SdkSoundWaveArcLink *oldHead;

    func_020095f4();
    selected = bank->waveArcLinks[index].waveArc;
    if (selected != 0) {
        if (waveArc == selected) {
            func_02009608();
            return;
        }

        if (&bank->waveArcLinks[index] == selected->waveArcLLHead) {
            selected->waveArcLLHead = bank->waveArcLinks[index].waveArcLLnext;
            func_02006c78(bank->waveArcLinks[index].waveArc, sizeof(SdkSoundWaveArc));
        } else {
            for (cur = selected->waveArcLLHead; cur != 0; cur = cur->waveArcLLnext) {
                if (&bank->waveArcLinks[index] == cur->waveArcLLnext)
                    break;
            }
            cur->waveArcLLnext = bank->waveArcLinks[index].waveArcLLnext;
            func_02006c78(cur, sizeof(*cur));
        }
    }

    oldHead = waveArc->waveArcLLHead;
    waveArc->waveArcLLHead = &bank->waveArcLinks[index];
    bank->waveArcLinks[index].waveArcLLnext = oldHead;
    bank->waveArcLinks[index].waveArc = waveArc;
    func_02009608();
    func_02006c78(bank, sizeof(*bank));
    func_02006c78(waveArc, sizeof(*waveArc));
}

/* SND_GetNextInstData: walks a bank's instrument table from the caller-owned
 * cursor, expanding drum tables into their entry range and key splits into
 * their keyed entries. Evidence: SND_bank.c and the instrument data layout
 * in SND_bank_shared.h. */
s32 func_0200a0fc(const SdkSoundBankData *bank, SdkInstData *instData,
                  SdkInstrumentPosition *position)
{
    while (position->program < bank->instCount) {
        u32 instOffset = bank->instOffsets[position->program];
        u32 offset = instOffset >> 8;
        SndDrumSet *drums;
        SndKeySplit *keySplit;

        instData->type = (u8)instOffset;
        switch (instData->type) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            instData->param = *(SdkInstParam *)((const u8 *)bank + offset);
            position->program++;
            return 1;
        case 16:
            drums = (SndDrumSet *)((const u8 *)bank + offset);
            for (; position->index < (u32)(drums->maxKey - drums->minKey + 1);) {
                *instData = drums->instruments[position->index];
                position->index++;
                return 1;
            }
            break;
        case 17:
            keySplit = (SndKeySplit *)((const u8 *)bank + offset);
            for (; position->index < 8;) {
                if (keySplit->key[position->index] == 0)
                    break;
                *instData = keySplit->instruments[position->index];
                position->index++;
                return 1;
            }
            break;
        }

        position->program++;
        position->index = 0;
    }
    return 0;
}

/* PXI_InitFifo: on first use, clears the ARM9 PXI callback bits and table,
 * programs the FIFO control register, installs the receive interrupt, then
 * drains the interrupt flags with the 1000-iteration timeout loop. Evidence:
 * PXI_fifo.c and the register values in func_0200a430/func_0200a47c. */
void func_0200a330(void)
{
    volatile u16 *fifoCtrl = (volatile u16 *)0x04000184;
    volatile u16 *fifoInt = (volatile u16 *)0x04000180;
    u32 *systemWork = (u32 *)0x027ffc00;
    u32 state = func_02007a58();
    s32 i;

    if (data_02154184 == 0) {
        data_02154184 = 1;
        systemWork[0x388 / sizeof(u32)] = 0;

        for (i = 0; i < 32; i++)
            data_02154188[i] = 0;

        *fifoCtrl = 0xc408;
        func_02005a08(0x40000);
        func_020057d8(0x40000, func_0200a528);
        func_020059a8(0x40000);

        {
            s32 timeout;
            s32 c;

            for (i = 0; ; i++) {
                c = *fifoInt & 15;
                *fifoInt = (u16)(c << 8);

                if (c == 0 && i > 4)
                    break;

                for (timeout = 1000; (*fifoInt & 15) == c; timeout--) {
                    if (timeout == 0) {
                        i = 0;
                        break;
                    }
                }
            }
        }
    }

    func_02007a6c(state);
}

/* The ninth ring slot distinguishes wraparound with eight lists in flight. */
extern SndCommand data_02152920[256];
extern SndCommand *data_02152664[9];

/** SND_FlushCommand in snd_command.c sends the reserved chain to ARM7. Bit 0
 * permits waiting for FIFO space and bit 1 requests immediate processing. */
s32 func_020098c0(u32 flags)
{
    u32 interruptState = func_02007a58();

    if (data_02152640.reserveList == 0) {
        (void)func_02007a6c(interruptState);
        return 1;
    }

    if (data_02152640.waitingCount >= 8) {
        if ((flags & 1) == 0) {
            (void)func_02007a6c(interruptState);
            return 0;
        }

        do {
            (void)func_020096f0(1);
        } while (data_02152640.waitingCount >= 8);

        if (data_02152640.reserveList == 0) {
            (void)func_02007a6c(interruptState);
            return 1;
        }
    }

    func_02006c94(data_02152920, sizeof(data_02152920));
    if (func_0200a4a0(7, (u32)data_02152640.reserveList, 0) < 0) {
        if ((flags & 1) == 0) {
            (void)func_02007a6c(interruptState);
            return 0;
        }

        while (data_02152640.waitingCount >= 8 ||
               func_0200a4a0(7, (u32)data_02152640.reserveList, 0) < 0) {

            (void)func_02007a6c(interruptState);
            (void)func_020096f0(0);
            interruptState = func_02007a58();

            func_02006c94(data_02152920, sizeof(data_02152920));

            if (data_02152640.reserveList == 0) {

                (void)func_02007a6c(interruptState);
                return 1;
            }
        }
    }

    data_02152664[data_02152640.queueWrite] = data_02152640.reserveList;
    data_02152640.queueWrite++;
    if (data_02152640.queueWrite > 8)
        data_02152640.queueWrite = 0;

    data_02152640.reserveList = 0;
    data_02152640.reserveListEnd = 0;

    data_02152640.waitingCount++;
    data_02152640.currentTag++;

    (void)func_02007a6c(interruptState);

    if (flags & 2) {
        func_02009c7c();
    }

    return 1;
}
