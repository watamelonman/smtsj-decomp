#ifndef LIB_02029DE4_H
#define LIB_02029DE4_H
#include "types.h"

/* NitroSystem sound system, resource manager and player helpers. Evidence:
 * ctrl-cheeb-del/pokeheartgold lib/NitroSystem/src/{snd_system,snd_resource_mgr,
 * snd_player}.c and lib/include/nnsys/snd_internal.h. The delinked unit mixes
 * those files, so the layouts below follow snd_internal.h and every offset is
 * confirmed by the original ARM loads/stores. Linker names stay neutral
 * because config/arm9/symbols.txt is human-owned. */

/** Sequence player prefix. Only the fields touched by the player helpers are
 * named; the two eight-byte list links and the fader keep their exact strides
 * (the arrays are indexed with a 68-byte record). */
typedef struct SndSeqPlayer {
    struct SndHandle *handle; /* +0x00: handle currently borrowing this player */
    void *playerInfo;         /* +0x04: owning SndPlayerInfo */
    void *heap;               /* +0x08: player heap currently assigned */
    u8 playerLink[8];         /* +0x0c: NNSFndLink inside playerInfo->playerList */
    u8 prioLink[8];           /* +0x14: NNSFndLink inside gSndSeqPlayerPrioList */
    s32 fader[4];             /* +0x1c: NNSi fader (origin, target, counter, frames) */
    u8 status;                /* +0x2c: SND_SEQ_PLAYER_STATUS_* */
    u8 isStarted;             /* +0x2d */
    u8 isPaused;              /* +0x2e */
    u8 isPrepared;            /* +0x2f */
    u32 prepareTag;           /* +0x30 */
    u16 seqType;              /* +0x34: SND_SEQ_TYPE_* */
    u16 unk_36;               /* +0x36 */
    u16 seqNo;                /* +0x38 */
    u16 seqArcIdx;            /* +0x3a */
    u8 playerNo;              /* +0x3c: hardware player number */
    u8 priority;              /* +0x3d */
    s16 volume;               /* +0x3e: decibel volume last sent to the driver */
    u8 initVolume;            /* +0x40: 0..127 */
    u8 extVolume;             /* +0x41: 0..127 */
} SndSeqPlayer;

/** Public sequence handle; the caller owns it and it points at or away from a
 * borrowed player. */
typedef struct SndHandle {
    SndSeqPlayer *player;
} SndHandle;

/** The sequence player is cleared by the player when it shuts down, so every
 * read has to go through a volatile view (same contract as snd_internal.h). */
#define SND_HANDLE_PLAYER(handle) (*(SndSeqPlayer *volatile *)&(handle)->player)

/** Sequence player lifecycle state (snd_internal.h SND_SEQ_PLAYER_STATUS_*):
 * the fader only applies while the player is playing or being prepared. */
enum {
    SND_SEQ_PLAYER_STATUS_FREE,
    SND_SEQ_PLAYER_STATUS_PLAY,
    SND_SEQ_PLAYER_STATUS_FADEOUT,
};

/** Sequence kind stored in SndSeqPlayer.seqType (snd_internal.h
 * SND_SEQ_TYPE_*); SEQUENCE and SEQARC select the lookup table. */
enum {
    SND_SEQ_TYPE_NONE,
    SND_SEQ_TYPE_SEQ,
    SND_SEQ_TYPE_SEQARC,
};

/** Thirty-two 36-byte player-info records; these are the u32 views of
 * gSndPlayerInfo[].playableSeqCount (0x0215c53c) and .allocChBitFlag
 * (0x0215c540), i.e. 0x0215c524 + 0x18 and + 0x1c. The fields are u32 in
 * SndPlayerInfo even though playableSeqCount is written from an int. */
typedef struct SndPlayerInfoValueView {
    u32 value;
    u8 rest[32];
} SndPlayerInfoValueView;

/** Three-word resource-manager mask block: locked capture, alarm and channel
 * masks. The addresses are the gSndResourceMgr members. */
typedef struct SndResourceMgr {
    u32 lockedCaptures;
    u32 allocatedAlarms;
    u32 lockedChannels;
} SndResourceMgr;

/** gSndResourceMgr. */
extern SndResourceMgr data_0215c0c0;
/** gSndPlayerInfo[].playableSeqCount view (stride 36). */
extern SndPlayerInfoValueView data_0215c53c[];
/** gSndPlayerInfo[].allocChBitFlag view (stride 36). */
extern SndPlayerInfoValueView data_0215c540[];

/** NNS_SndMain: drain driver replies and run one frame of player, capture and
 * stream updates. */
void func_02029e6c(void);
/** BeginSleep: pre-sleep callback; quiesces capture and flushes the driver. */
void func_02029e9c(void *arg);
/** EndSleep: power-manager post-sleep callback; resumes capture. arg is the
 * power manager's opaque argument and is not used. */
void func_02029ed4(void *arg);
/** NNS_SndLockChannel: reserve a channel mask; FALSE if part is already
 * locked. */
int func_02029ee0(u32 chBitFlag);
/** NNS_SndUnlockChannel: release a channel mask. */
void func_02029f28(u32 chBitFlag);
/** NNS_SndUnlockCapture: release the capture mask. */
void func_02029f58(u32 capBitFlag);
/** NNS_SndAllocAlarm: claim the first free alarm (0..7), or -1 if all busy. */
int func_02029f74(void);
/** NNS_SndFreeAlarm: release one alarm in the resource manager's alarm mask. */
void func_02029fbc(int alarmNo);
/** NNSi_SndInitResourceMgr: clear all three resource-manager masks. */
void func_02029fdc(void);
/** NNS_SndPlayerSetPlayableSeqCount: limit how many sequences playerNo plays. */
void func_02029ff8(int playerNo, int seqCount);
/** NNS_SndPlayerSetAllocatableChannel: record the channels the player may use. */
void func_0202a018(int playerNo, u32 chBitFlag);
/** NNS_SndPlayerStopSeq: stop the handle's sequence, fading over fadeFrame. */
void func_0202a0c4(SndHandle *handle, int fadeFrame);
/** NNS_SndPlayerPause: pause or resume the handle's sequence. */
void func_0202a0d4(SndHandle *handle, int flag);
/** NNS_SndHandleInit: detach the handle from any player. */
void func_0202a0e4(SndHandle *handle);
/** NNS_SndHandleReleaseSeq: detach the player from the handle, both ways. */
void func_0202a0f0(SndHandle *handle);
/** NNS_SndPlayerSetInitialVolume: set the player's initial volume (0..127). */
void func_0202a170(SndHandle *handle, int volume);
/** NNS_SndPlayerMoveVolume: fade the player volume to targetVolume. */
void func_0202a184(SndHandle *handle, int targetVolume, int frames);
/** NNS_SndPlayerSetChannelPriority: set the driver channel priority. */
void func_0202a1b0(SndHandle *handle, int prio);
/** NNS_SndPlayerSetSeqArcNo: select a sequence inside a sequence archive. */
void func_0202a1d0(SndHandle *handle, int seqArcNo, int index);
/** NNSi_SndPlayerFreeSeqPlayer: return the borrowed sequence player to
 * the free pool (ShutdownPlayer). */
void func_0202a4ac(SndSeqPlayer *player);
/** NNSi_SndPlayerStopSeq: stop a player, either at once or with a fade. */
void func_0202a508(SndSeqPlayer *player, int fadeFrame);
/** NNSi_SndPlayerPause: pause the player when flag is nonzero, resume
 * otherwise. */
void func_0202a554(SndSeqPlayer *player, int flag);
/** InitPlayer: reset a sequence player's per-sequence state and fader. */
void func_0202a5d0(SndSeqPlayer *player);
/** ForceStopSeq: stop a player in the driver and return it to the free pool. */
void func_0202a6bc(SndSeqPlayer *player);

#endif
