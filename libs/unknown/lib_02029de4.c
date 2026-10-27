/* NitroSystem sound system/resource-manager/player helpers. Evidence:
 * ctrl-cheeb-del/pokeheartgold lib/NitroSystem/src/{snd_system,snd_resource_mgr,
 * snd_player}.c. The delinked unit spans those source files; every function
 * below keeps its original linker name because config/arm9/symbols.txt is
 * human-owned, and the descriptive names appear in the comments. */
#include "libs/unknown/lib_02029de4.h"

/** NNSi_SndCaptureEndSleep: clears the capture buffers and restarts capture
 * after the console wakes up. */
extern void func_0202b0a0(void);
/** SND_SetPlayerChannelPriority: forward a channel priority to the driver for
 * the given hardware player (snd_player.c). */
extern void func_020092e8(u32 playerNo, int prio);
/** SND_PauseSeq: pause or resume a hardware player in the driver. */
extern void func_020092b0(u32 playerNo, int flag);
/** NNSi_SndFaderSet: start a fader at target after frames steps (snd_fader.c). */
extern void func_0202ca48(s32 *fader, int target, int frames);
/** NNSi_SndPlayerStopSeq: stop the player, fading over fadeFrame frames. */
extern void func_0202a508(SndSeqPlayer *player, int fadeFrame);
/** NNSi_SndPlayerPause: pause the player when flag is nonzero, resume otherwise. */
extern void func_0202a554(SndSeqPlayer *player, int flag);
/** ShutdownPlayer: detach the handle and heap, unlink the player from both
 * lists and mark it free. */
extern void func_0202a75c(SndSeqPlayer *player);

/** EndSleep: NNS_SndInit's post-sleep callback. arg is the power manager's
 * opaque argument, unused by the capture path. */
void func_02029ed4(void *arg)
{
    (void)arg;
    func_0202b0a0();
}

/** NNS_SndUnlockCapture: clear capBitFlag in the locked-capture mask. The
 * driver keeps its own capture state; only the mask is released here. */
void func_02029f58(u32 capBitFlag)
{
    data_0215c0c0.lockedCaptures &= ~capBitFlag;
}

/** NNS_SndFreeAlarm: release alarm alarmNo in the resource manager's alarm
 * mask. Evidence: snd_resource_mgr.c NNS_SndFreeAlarm; the ROM clears bit
 * alarmNo of data_0215c0c0+4. */
void func_02029fbc(int alarmNo)
{
    data_0215c0c0.allocatedAlarms &= ~(1 << alarmNo);
}

/** NNSi_SndInitResourceMgr: clear the channel, capture and alarm masks at
 * init. Evidence: snd_resource_mgr.c NNSi_SndInitResourceMgr; the ROM stores
 * zero to data_0215c0c0+8, +0 and +4 in that order. */
void func_02029fdc(void)
{
    data_0215c0c0.lockedChannels = 0;
    data_0215c0c0.lockedCaptures = 0;
    data_0215c0c0.allocatedAlarms = 0;
}

/** NNS_SndPlayerSetPlayableSeqCount: record how many sequences playerNo may
 * play at once. Evidence: snd_player.c NNS_SndPlayerSetPlayableSeqCount;
 * data_0215c53c is gSndPlayerInfo[playerNo].playableSeqCount (stride 36). */
void func_02029ff8(int playerNo, int seqCount)
{
    data_0215c53c[playerNo].value = (u16)seqCount;
}

/** NNS_SndPlayerSetAllocatableChannel: record, for player playerNo, the
 * channel mask its tracks may allocate. playerNo is the SndPlayerInfo index
 * (0..31); the record stride is 36 bytes. */
void func_0202a018(int playerNo, u32 chBitFlag)
{
    data_0215c540[playerNo].value = chBitFlag;
}

/** NNS_SndPlayerStopSeq: forward the handle's borrowed player to the internal
 * fade-out path. A detached handle forwards a null player, which the
 * callee ignores. */
void func_0202a0c4(SndHandle *handle, int fadeFrame)
{
    func_0202a508(handle->player, fadeFrame);
}

/** NNS_SndPlayerPause: forward the handle's borrowed player to the internal
 * pause path. A detached handle forwards a null player, which the
 * callee ignores. */
void func_0202a0d4(SndHandle *handle, int flag)
{
    func_0202a554(handle->player, flag);
}

/** NNS_SndHandleInit: a fresh handle borrows no player. */
void func_0202a0e4(SndHandle *handle)
{
    handle->player = 0;
}

/** NNS_SndHandleReleaseSeq: detach the borrow in both directions: the player
 * stops pointing at the handle and the handle stops pointing at the player.
 * Evidence: snd_player.c NNS_SndHandleReleaseSeq; the volatile reads match
 * the ROM's repeated [handle] loads. */
void func_0202a0f0(SndHandle *handle)
{
    if (SND_HANDLE_PLAYER(handle) != 0) {
        SND_HANDLE_PLAYER(handle)->handle = 0;
        SND_HANDLE_PLAYER(handle) = 0;
    }
}

/** NNS_SndPlayerSetInitialVolume: set the initial volume (0..127) of the
 * handle's player. The player may have shut down and cleared the handle, so
 * the handle is re-read through the volatile view. */
void func_0202a170(SndHandle *handle, int volume)
{
    if (SND_HANDLE_PLAYER(handle) != 0) {
        SND_HANDLE_PLAYER(handle)->initVolume = volume;
    }
}

/** NNS_SndPlayerMoveVolume: fade the handle's player toward targetVolume over
 * frames steps, unless it is already fading out. targetVolume is a 0..127
 * channel value and is shifted into the fader's fixed-point range. Evidence:
 * snd_player.c NNS_SndPlayerMoveVolume; the ROM tests status (+0x2c) against
 * FADEOUT and calls the fader with &player->fader (+0x1c). */
void func_0202a184(SndHandle *handle, int targetVolume, int frames)
{
    SndSeqPlayer *player;

    if (SND_HANDLE_PLAYER(handle) != 0 &&
        (player = SND_HANDLE_PLAYER(handle))->status != SND_SEQ_PLAYER_STATUS_FADEOUT) {
        func_0202ca48(player->fader, targetVolume << 8, frames);
    }
}

/** NNS_SndPlayerSetChannelPriority: set the driver channel priority of the
 * handle's player. Evidence: snd_player.c NNS_SndPlayerSetChannelPriority;
 * the ROM reads playerNo (+0x3c) and forwards prio unchanged. */
void func_0202a1b0(SndHandle *handle, int prio)
{
    if (SND_HANDLE_PLAYER(handle) != 0) {
        func_020092e8(SND_HANDLE_PLAYER(handle)->playerNo, prio);
    }
}

/** NNS_SndPlayerSetSeqArcNo: select sequence index of archive seqArcNo. The
 * player is re-read between stores because the handle keeps it borrowed.
 * Evidence: snd_player.c NNS_SndPlayerSetSeqArcNo; the ROM stores SEQARC to
 * seqType (+0x34), seqArcNo to seqNo (+0x38) and index to seqArcIdx (+0x3a). */
void func_0202a1d0(SndHandle *handle, int seqArcNo, int index)
{
    if (SND_HANDLE_PLAYER(handle) == 0) {
        return;
    }
    SND_HANDLE_PLAYER(handle)->seqType = SND_SEQ_TYPE_SEQARC;
    SND_HANDLE_PLAYER(handle)->seqNo = seqArcNo;
    SND_HANDLE_PLAYER(handle)->seqArcIdx = index;
}

/** NNSi_SndPlayerFreeSeqPlayer: release the sequence player back to the pool.
 * The player storage stays owned by the sound library. */
void func_0202a4ac(SndSeqPlayer *player)
{
    func_0202a75c(player);
}

/** NNSi_SndPlayerPause: pause the player when flag is nonzero, resume it
 * otherwise. Pausing an already-paused (or resuming an already-running)
 * player is a no-op, and a null player is ignored. Evidence: snd_player.c
 * NNSi_SndPlayerPause; the ROM compares flag with isPaused (+0x2e), calls
 * the driver for playerNo (+0x3c) and only then updates isPaused. */
void func_0202a554(SndSeqPlayer *player, int flag)
{
    if (player == 0 || flag == player->isPaused) {
        return;
    }
    func_020092b0(player->playerNo, flag);
    player->isPaused = flag;
}
