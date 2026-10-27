/* NitroSystem sound system/resource-manager/player helpers. Evidence:
 * ctrl-cheeb-del/pokeheartgold lib/NitroSystem/src/{snd_system,snd_resource_mgr,
 * snd_player}.c. The delinked unit spans those source files; every function
 * below keeps its original linker name because config/arm9/symbols.txt is
 * human-owned, and the descriptive names appear in the comments. */
#include "libs/unknown/lib_02029de4.h"

/** NNSi_SndCaptureEndSleep: clears the capture buffers and restarts capture
 * after the console wakes up. */
extern void func_0202b0a0(void);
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

/** NNS_SndPlayerSetInitialVolume: set the initial volume (0..127) of the
 * handle's player. The player may have shut down and cleared the handle, so
 * the handle is re-read through the volatile view. */
void func_0202a170(SndHandle *handle, int volume)
{
    if (SND_HANDLE_PLAYER(handle) != 0) {
        SND_HANDLE_PLAYER(handle)->initVolume = volume;
    }
}

/** NNSi_SndPlayerFreeSeqPlayer: release the sequence player back to the pool.
 * The player storage stays owned by the sound library. */
void func_0202a4ac(SndSeqPlayer *player)
{
    func_0202a75c(player);
}
