#ifndef SDK_020090C4_H
#define SDK_020090C4_H

#include "types.h"

/** Opaque borrowed object at data_02152628; the lock/unlock helpers only pass
 *  its address, so its layout is owned by the provider. */
typedef struct Unk020090c4_Object Unk020090c4_Object;

/** Borrowed entry table prefix; the word at +0x38 is the entry count that
 *  func_0200a2ac returns and the caller at 0202c364 uses as a bound. The
 *  per-entry words follow at +0x3c (SNDWaveArc.waveOffsets in the public
 *  SND_bank.c); a value below 0x02000000 is an offset from the table. */
typedef struct {
    u8 pad_0000[0x18];
    struct SdkWaveLink *head;
    u8 pad_001c[0x1c];
    u32 count;
    u32 offsets[1]; /* really `count` entries */
} Unk020090c4_Counted;

/** Caller-owned cursor for enumerating instruments in a borrowed sound bank. */
typedef struct {
    u32 program;
    u32 index;
} SdkInstrumentPosition;

/** Public SND_bank_shared.h instrument parameter block (10 bytes). */
typedef struct {
    u16 wave[2];
    u8 rootKey;
    u8 envAttack;
    u8 envDecay;
    u8 envSustain;
    u8 envRelease;
    u8 pan;
} SdkInstParam;

/** One instrument entry produced by func_0200a0fc. */
typedef struct {
    u8 type;
    u8 unk_01;
    SdkInstParam param;
} SdkInstData;

/** Link in a wave archive's bank list. The bank owns the link; the archive
 *  head at +0x18 and the per-bank records point at it. */
typedef struct SdkSoundWaveArcLink {
    struct SdkSoundWaveArc *waveArc;
    struct SdkSoundWaveArcLink *waveArcLLnext;
} SdkSoundWaveArcLink;

/** Borrowed wave archive prefix from the public SND_bank.h. The head of the
 *  bank link list is at +0x18, the wave count at +0x38 and the offset table
 *  starts at +0x3c; sizeof is 0x3c because the table is flexible. */
typedef struct SdkSoundWaveArc {
    u8 pad_0000[0x18];
    SdkSoundWaveArcLink *waveArcLLHead;
    u8 pad_001c[0x1c];
    u32 waveCount;
    u32 waveOffsets[];
} SdkSoundWaveArc;

/** Borrowed sound bank prefix from the public SND_bank.h. Four wave-archive
 *  links begin at +0x18, the instrument count at +0x38 and the instrument
 *  offset table at +0x3c. The bank retains ownership of both tables. */
typedef struct SdkSoundBankData {
    u8 pad_0000[0x18];
    SdkSoundWaveArcLink waveArcLinks[4];
    u32 instCount;
    u32 instOffsets[];
} SdkSoundBankData;

/** Public SND_work_shared.h layout of the shared sound work block. The sound
 *  driver invalidates individual words before reading them; callers borrow
 *  the whole block and do not own it. */
typedef struct SdkSharedWork {
    u32 finishedCommandTag;
    u32 playerStatus;
    u16 channelStatus;
    u16 captureStatus;
    u8 pad_000c[0x14];
    struct {
        s16 localVars[16];
        u32 tickCounter;
    } players[16];
    s16 globalVars[16];
} SdkSharedWork;

/** Sends the two fixed setup commands through the SDK hardware helpers. */
void func_02009230(void);
/** Pushes command 1 for playerNo through func_02009578. */
void func_02009248(u32 playerNo);
/** Pushes command 3 for playerNo through func_02009578. */
void func_02009290(u32 playerNo);
/** Pushes command 4 with two argument words through func_02009578. */
void func_020092b0(u32 arg0, u32 arg1);
/** Forwards playerNo and volume to func_02009550 with type 6 and mode 2. */
void func_020092d0(u32 playerNo, s32 volume);
/** Forwards playerNo and priority to func_02009550 with type 4 and mode 1. */
void func_020092e8(u32 playerNo, s32 priority);
/** Pushes command 26 with two argument words through func_02009578. */
void func_020093f4(u32 arg0, u32 arg1);
/** Pushes command 27 with two argument words through func_02009578. */
void func_02009414(u32 arg0, u32 arg1);
/** Sends channel volume (command 20) for the channel mask. */
void func_02009434(u32 channels, s32 volume, s32 shift);
/** Pushes command 21 with two argument words through func_02009578. */
void func_0200945c(u32 arg0, u32 arg1);
/** Pushes command 30 with two argument words through func_02009578. */
void func_020094c8(u32 arg0, u32 arg1);
/** Pushes command 31 with two argument words through func_02009578. */
void func_020094e8(u32 arg0, u32 arg1);
/** Sends output selector (command 25) for the left/right and channel 1/3. */
void func_02009528(u32 left, u32 right, u32 channel1, u32 channel3);
/** Sends player parameter (command 6) with the given offset, value and size. */
void func_02009550(u32 player, u32 offset, u32 data, s32 size);
/** Returns the current command tag with interrupts masked. */
u32 func_02009ae8(void);
/** Retries the tag-7 sound FIFO request until the FIFO accepts it. */
void func_02009c7c(void);
/** Clears the eight alarm callback records at data_02154120. */
void func_02009d2c(void);
/** Invalidates and returns the shared player status word. */
u32 func_02009df0(void);
/** Invalidates and returns the shared finished command tag. */
u32 func_02009e1c(void);
/** Locks the shared object at data_02152628. */
void func_020095f4(void);
/** Unlocks the shared object at data_02152628. */
void func_02009608(void);
/** Returns 0x100 minus the two list counts reported by func_02009b64 and func_02009ba0. */
s32 func_02009bdc(void);
/** Returns the entry count stored at object +0x38. */
u32 func_0200a2ac(Unk020090c4_Counted *object);
/** Tail-calls the PXI setup helper func_0200a330. */
void func_0200a324(void);

/** Queue sequence preparation (command 2) with a byte offset from seqBase. */
void func_02009268(u32 playerNo, const void *seqBase, u32 seqOffset, void *bank);

/** Limit the selected player tracks to the given channels (command 9). */
void func_02009300(u32 playerNo, u32 trackMask, u32 channelMask);

/** Start timers for the channel, capture and alarm masks (command 12). */
void func_02009328(u32 channels, u32 captures, u32 alarms, u32 flags);

/** Stop timers (command 13) after invalidating the selected alarm IDs. */
void func_02009350(u32 chnBitMask, u32 capBitMask, u32 alarmBitMask, u32 flags);

/** Queue wave data invalidation for the supplied address range (command 32). */
void func_02009508(const void *start, const void *end);

/** Dispatch the sound FIFO payload with IRQs masked, ignoring tag and error. */
void func_02009bf8(u32 tag, u32 data, s32 error);

/** Advance the indexed alarm ID modulo 256 to invalidate stale callbacks. */
void func_02009d5c(u32 alarm);

/** Return the initial program and index without reading the bank. */
SdkInstrumentPosition func_0200a0dc(const Unk020090c4_Counted *bank);

/** Test the shared PXI callback bit for tag 0..31 on processor 0 or 1. */
s32 func_0200a47c(u32 tag, u32 processor);

/** Initialises the sound library once (SND_Init). */
void func_020095bc(void);
/** Returns the number of commands on the free list. */
s32 func_02009b64(void);
/** Returns the number of commands on the reserve list. */
s32 func_02009ba0(void);
/** Stores a wave-data address in the table entry and flushes it from cache. */
void func_0200a2b4(Unk020090c4_Counted *table, s32 index, const void *data);
/** Returns the table entry's absolute address, or 0 when unset. */
const void *func_0200a2e8(const Unk020090c4_Counted *table, s32 index);
/** Sets up an alarm callback and sends the alarm setup command. */
void func_020093b4(u32 alarm, u32 tick, u32 period, void (*callback)(void *), void *argument);
/** Installs an alarm callback; returns the new 8-bit alarm ID. */
u32 func_02009d7c(u32 alarm, void (*callback)(void *), void *argument);

/** SDK pool record transferred from the free list to the command producer. */
typedef struct SndCommand SndCommand;
/** PXI dispatch passes the FIFO tag, payload and error bit to the receiver. */
typedef void (*SdkFifoCallback)(u32 tag, u32 data, s32 error);

/** Allocates a command record, waiting or flushing when a blocking request
 *  has no free record available. */
SndCommand *func_02009800(u32 flags);
/** Waits until the command processor reports the tag as finished. */
void func_02009a7c(u32 tag);
/** Registers the sound FIFO receiver and waits for the ARM7 side. */
void func_02009c1c(void);
/** Initialize caller-owned shared work and flush it for ARM7. */
void func_02009e44(SdkSharedWork *sw);
/** Clamps a decibel value and returns the packed channel volume. */
u16 func_02009ec0(s32 x);
/** Detach all four links. The resource loader passes a borrowed SdkSoundBankData as an opaque pointer. */
void func_02009ffc(void *bank);
/** Sends a tag/data/error word through the PXI FIFO. */
s32 func_0200a4a0(s32 fifotag, u32 data, s32 err);

/** Queue PCM playback with hardware field widths and a borrowed sample address. */
void func_0200947c(u32 channel, u32 format, const void *samples, u32 loopMode,
                   u32 loopStart, u32 length, u32 volume, u32 shift, u32 timer, u32 pan);
/** Reserve a command with four payload words if allocation succeeds. */
void func_02009578(u32 opcode, u32 a, u32 b, u32 c, u32 d);
/** Compare a tag to the finished counter across unsigned wraparound. */
s32 func_02009b14(u32 tag);
/** Claim one SDK command record or return null if the pool is empty. */
SndCommand *func_02009ca4(void);
/** Probe command support on emulators, assuming support on hardware. */
s32 func_02009cec(void);
/** Dispatch an alarm message only if its ID still matches the slot. */
void func_02009dac(s32 message);
/** Disconnect all bank links before releasing a borrowed wave archive. */
void func_0200a094(Unk020090c4_Counted *archive);
/** Install or clear the receiver for a PXI tag in the range 0..31. */
void func_0200a430(u32 tag, SdkFifoCallback callback);
/** Assign or replace the bank's wave archive at the given index. */
void func_02009f30(SdkSoundBankData *bank, s32 index, SdkSoundWaveArc *waveArc);
/** Produce the next instrument entry from a caller-owned bank cursor. */
s32 func_0200a0fc(const SdkSoundBankData *bank, SdkInstData *instData,
                  SdkInstrumentPosition *position);
/** One-shot initialisation of the ARM9 PXI FIFO and receive interrupt. */
void func_0200a330(void);

#endif
