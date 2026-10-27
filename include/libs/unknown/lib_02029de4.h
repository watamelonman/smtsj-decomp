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

/** Thirty-two 36-byte player-info records; this is the u32 view of
 * gSndPlayerInfo[].allocChBitFlag (0x0215c540 = 0x0215c524 + 0x1c). */
typedef struct SndPlayerInfoAllocView {
    u32 value;
    u8 rest[32];
} SndPlayerInfoAllocView;

/** Three-word resource-manager mask block: locked capture, alarm and channel
 * masks. The addresses are the gSndResourceMgr members. */
typedef struct SndResourceMgr {
    u32 lockedCaptures;
    u32 allocatedAlarms;
    u32 lockedChannels;
} SndResourceMgr;

/** gSndResourceMgr. */
extern SndResourceMgr data_0215c0c0;
/** gSndPlayerInfo[].allocChBitFlag view (stride 36). */
extern SndPlayerInfoAllocView data_0215c540[];

/** EndSleep: power-manager post-sleep callback; resumes capture. arg is the
 * power manager's opaque argument and is not used. */
void func_02029ed4(void *arg);
/** NNS_SndUnlockCapture: release the capture mask. */
void func_02029f58(u32 capBitFlag);
/** NNS_SndPlayerSetAllocatableChannel: record the channels the player may use. */
void func_0202a018(int playerNo, u32 chBitFlag);
/** NNS_SndPlayerStopSeq: stop the handle's sequence, fading over fadeFrame. */
void func_0202a0c4(SndHandle *handle, int fadeFrame);
/** NNS_SndPlayerPause: pause or resume the handle's sequence. */
void func_0202a0d4(SndHandle *handle, int flag);
/** NNS_SndHandleInit: detach the handle from any player. */
void func_0202a0e4(SndHandle *handle);
/** NNS_SndPlayerSetInitialVolume: set the player's initial volume (0..127). */
void func_0202a170(SndHandle *handle, int volume);
/** NNSi_SndPlayerFreeSeqPlayer: return the borrowed sequence player to
 * the free pool (ShutdownPlayer). */
void func_0202a4ac(SndSeqPlayer *player);

#endif
