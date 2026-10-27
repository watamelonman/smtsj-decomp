/* NitroSystem sound system/resource-manager/player helpers. Evidence:
 * ctrl-cheeb-del/pokeheartgold lib/NitroSystem/src/{snd_system,snd_resource_mgr,
 * snd_player}.c. The delinked unit spans those source files; every function
 * below keeps its original linker name because config/arm9/symbols.txt is
 * human-owned, and the descriptive names appear in the comments. */
#include "libs/unknown/lib_02029de4.h"

/** SND_RecvCommandReply: receive a reply from the sound driver; nonzero while
 * another reply is waiting. */
extern int func_020096f0(int flags);
/** SND_PrepareSeq: queue the player's sequence data (base + byte offset) and
 * sound bank with the driver. */
extern void func_02009268(u32 playerNo, const void *seqBase, u32 seqOffset, void *bank);
/** SND_SetTrackAllocatableChannel: restrict every track of playerNo to the
 * channel mask. trackBitMask 0xFFFF selects all tracks. */
extern void func_02009300(u32 playerNo, u32 trackBitMask, u32 chBitMask);
/** NNS_FndGetNextListObject: next object after object, or the head for null. */
extern void *func_0201fdd8(NNSFndList *list, void *object);
/** NNS_FndRemoveListObject: unlink object from list. */
extern void func_0201fd78(NNSFndList *list, void *object);
/** NNS_FndInsertListObject: insert object before target, or at the tail when
 * target is null. */
extern void func_0201fd14(NNSFndList *list, void *target, void *object);
/** NNS_SndHeapDestroy: release a sequence heap. */
extern void func_0202b7d8(void *heap);
/** NNS_SndHeapClear: free every allocation in a sequence heap. */
extern int func_0202b7f0(void *heap);
/** NNSi_SndPlayerMain: update every sequence player once per frame. */
extern void func_0202a2b0(void);
/** NNSi_SndCaptureMain: update the capture ring buffers once per frame. */
extern void func_0202aec8(void);
/** NNSi_SndArcStrmMain: update streaming sequence playback once per frame. */
extern void func_0202c6f8(void);
/** SND_FlushCommand: submit the queued driver commands, optionally blocking. */
extern void func_020098c0(int flags);
/** NNSi_SndCaptureBeginSleep: quiesce capture before the console sleeps. */
extern void func_0202b040(void);
/** SND_StopTimer: stop the driver's hardware timer. */
extern void func_02009350(int timer, int a, int b, int c);
/** SND_GetCurrentCommandTag: tag of the last submitted driver command. */
extern u32 func_02009ae8(void);
/** SND_WaitForCommandProc: block until the driver has processed tag. */
extern void func_02009a7c(u32 tag);
/** SND_LockChannel: reserve a channel mask in the driver. */
extern void func_020093f4(u32 chBitFlag, int flags);
/** SND_UnlockChannel: release a channel mask in the driver. */
extern void func_02009414(u32 chBitFlag, int flags);
/** NNSi_SndFaderInit: reset a fader to its idle state. */
extern void func_0202ca30(s32 *fader);
/** SND_StopSeq: stop the sequence bound to the hardware player. */
extern void func_02009248(u32 playerNo);
/** SND_SetPlayerVolume: set the player's volume in driver decibels. */
extern void func_020092d0(u32 playerNo, int volume);
/** SetPlayerPriority: move a player inside the priority/player lists. */
extern void func_0202a830(SndSeqPlayer *player, int prio);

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

/** NNS_SndMain: drain the driver's command replies, then run the player,
 * capture and stream updates and flush the new commands. Called once per
 * frame from the game loop. Evidence: snd_system.c NNS_SndMain; the ROM loops
 * on SND_RecvCommandReply(0) and calls the three module updates in that order. */
void func_02029e6c(void)
{
    while (func_020096f0(0)) {
    }
    func_0202a2b0();
    func_0202aec8();
    func_0202c6f8();
    func_020098c0(0);
}

/** BeginSleep: NNS_SndInit's pre-sleep callback. Puts capture to sleep, stops
 * the driver timer and blocks until the queued commands have been processed.
 * arg is the power manager's opaque argument and is unused. Evidence:
 * snd_system.c BeginSleep; the ROM stores the command tag in r4 across
 * SND_FlushCommand(SND_CMD_FLAG_BLOCK) and waits on it. */
void func_02029e9c(void *arg)
{
    u32 tag;

    (void)arg;
    func_0202b040();
    func_02009350(0, 0, 0, 0);
    tag = func_02009ae8();
    func_020098c0(1);
    func_02009a7c(tag);
}

/** EndSleep: NNS_SndInit's post-sleep callback. arg is the power manager's
 * opaque argument, unused by the capture path. */
void func_02029ed4(void *arg)
{
    (void)arg;
    func_0202b0a0();
}

/** NNS_SndLockChannel: reserve chBitFlag in the driver and remember it in the
 * resource manager's locked-channel mask. An empty mask is trivially locked;
 * a mask that overlaps an existing lock fails. Returns TRUE on success.
 * Evidence: snd_resource_mgr.c NNS_SndLockChannel; the ROM tests (+0x8) and
 * calls SND_LockChannel(chBitFlag, 0) before OR-ing the bit in. */
int func_02029ee0(u32 chBitFlag)
{
    if (chBitFlag == 0) {
        return 1;
    }
    if (chBitFlag & data_0215c0c0.lockedChannels) {
        return 0;
    }
    func_020093f4(chBitFlag, 0);
    data_0215c0c0.lockedChannels |= chBitFlag;
    return 1;
}

/** NNS_SndUnlockChannel: release chBitFlag in the driver and clear it from
 * the locked-channel mask. An empty mask is a no-op. Evidence:
 * snd_resource_mgr.c NNS_SndUnlockChannel; the ROM returns early on zero and
 * calls SND_UnlockChannel(chBitFlag, 0). */
void func_02029f28(u32 chBitFlag)
{
    if (chBitFlag == 0) {
        return;
    }
    func_02009414(chBitFlag, 0);
    data_0215c0c0.lockedChannels &= ~chBitFlag;
}

/** NNS_SndUnlockCapture: clear capBitFlag in the locked-capture mask. The
 * driver keeps its own capture state; only the mask is released here. */
void func_02029f58(u32 capBitFlag)
{
    data_0215c0c0.lockedCaptures &= ~capBitFlag;
}

/** NNS_SndAllocAlarm: claim the first free alarm (0..7) in the resource
 * manager's alarm mask and return its number, or -1 when all eight are busy.
 * Evidence: snd_resource_mgr.c NNS_SndAllocAlarm; the ROM scans the +0x4 mask
 * with a shifting bit and returns 0..7 or -1. */
int func_02029f74(void)
{
    u32 mask = 1;
    int alarmNo;
    u32 allocated = data_0215c0c0.allocatedAlarms;

    for (alarmNo = 0; alarmNo < 8; alarmNo++, mask <<= 1) {
        if (!(allocated & mask)) {
            data_0215c0c0.allocatedAlarms |= mask;
            return alarmNo;
        }
    }
    return -1;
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

/** Count the allocated players whose sequence is seqArcNo[index]: the player
 * list is walked through gSndSeqPlayerPrioList and every player with
 * seqType == SEQARC, seqNo == seqArcNo and seqArcIdx == index is counted.
 * Evidence: the caller func_0205e740 turns the result into a boolean, so this
 * is the "is that sequence-archive entry playing?" query. The matching public
 * NitroSystem helper is not in the pokeheartgold reconstruction, but the
 * layout and list walk are the same as NNS_SndPlayerCountPlayingSeqByPlayerNo. */
int func_0202a110(int seqArcNo, int index)
{
    int count = 0;
    SndSeqPlayer *player = func_0201fdd8(&data_0215c0d8, 0);

    while (player != 0) {
        if (player->seqType == SND_SEQ_TYPE_SEQARC &&
            player->seqNo == seqArcNo &&
            player->seqArcIdx == index) {
            count++;
        }
        player = func_0201fdd8(&data_0215c0d8, player);
    }
    return count;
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

/** NNSi_SndPlayerStartSeq: queue the sequence data and bank with the driver,
 * apply the owning player's allocatable-channel mask when it has one, reset
 * the player with InitPlayer, then remember the prepare command tag and mark
 * the player prepared and playing. Evidence: snd_player.c
 * NNSi_SndPlayerStartSeq; the ROM passes the four arguments straight through
 * to SND_PrepareSeq and uses trackBitMask 0xffff for the channel mask. */
void func_0202a4b8(SndSeqPlayer *player, const void *seqBase, u32 seqOffset, void *bank)
{
    SndPlayerInfo *info = player->playerInfo;

    func_02009268(player->playerNo, seqBase, seqOffset, bank);
    if (info->allocChBitFlag) {
        func_02009300(player->playerNo, 0xFFFF, info->allocChBitFlag);
    }
    func_0202a5d0(player);
    player->prepareTag = func_02009ae8();
    player->isPrepared = 1;
    player->status = SND_SEQ_PLAYER_STATUS_PLAY;
}

/** NNSi_SndPlayerStopSeq: stop the player. A free player is ignored, a zero
 * fade stops it at once, otherwise the volume fades to zero over fadeFrame
 * frames, the priority drops to the lowest value and the player enters the
 * FADEOUT state. Evidence: snd_player.c NNSi_SndPlayerStopSeq; the ROM checks
 * status (+0x2c) against FREE, calls ForceStopSeq directly when fadeFrame is
 * zero and otherwise sets the fader (+0x1c) then +0x2c to FADEOUT. */
void func_0202a508(SndSeqPlayer *player, int fadeFrame)
{
    if (player == 0 || player->status == SND_SEQ_PLAYER_STATUS_FREE) {
        return;
    }
    if (fadeFrame == 0) {
        func_0202a6bc(player);
        return;
    }
    func_0202ca48(player->fader, 0, fadeFrame);
    func_0202a830(player, 0);
    player->status = SND_SEQ_PLAYER_STATUS_FADEOUT;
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

/** NNSi_SndPlayerAllocHeap: take the first free sequence heap of playerNo off
 * its heapList, attach it to the player, clear the heap's allocations and
 * return the NNS_SndHeap handle. Returns null when the owner has no free heap.
 * Evidence: snd_player.c NNSi_SndPlayerAllocHeap; the ROM removes the record
 * from the list at gSndPlayerInfo[playerNo]+0x0c, stores player at +0x0c and
 * the record at player+0x08, clears +0x08 and returns the reloaded handle. */
void *func_0202a57c(int playerNo, SndSeqPlayer *player)
{
    SndPlayerInfo *info = &data_0215c524[playerNo];
    SndPlayerHeap *playerHeap = func_0201fdd8(&info->heapList, 0);

    if (playerHeap == 0) {
        return 0;
    }
    func_0201fd78(&info->heapList, playerHeap);
    playerHeap->player = player;
    player->heap = playerHeap;
    func_0202b7f0(playerHeap->heap);
    return playerHeap->heap;
}

/** InitPlayer: reset the per-sequence state of a player: pause/start/prepare
 * flags, sequence type and current volume, with both initial and external
 * volume at 127 (full scale). The fader is reinitialised and then set to
 * 127 << 8 over one frame. Evidence: snd_player.c InitPlayer; the ROM stores
 * the same bytes and passes 0x7f00, 1 to the fader. */
void func_0202a5d0(SndSeqPlayer *player)
{
    player->isPaused = 0;
    player->isStarted = 0;
    player->isPrepared = 0;
    player->seqType = 0;
    player->volume = 0;
    player->initVolume = 127;
    player->extVolume = 127;
    func_0202ca30(player->fader);
    func_0202ca48(player->fader, 127 << 8, 1);
}

/** InsertPlayerList: insert the player into info->playerList in priority order
 * (lowest first) and record info as its owner. A sequence player only keeps one
 * set of links, so this list and the global priority list cannot both contain
 * it at once. Evidence: snd_player.c InsertPlayerList; the ROM walks the list
 * at info+0 until it finds a higher priority, inserts before it and stores info
 * to player+0x04. */
void func_0202a618(SndPlayerInfo *info, SndSeqPlayer *player)
{
    SndSeqPlayer *next = func_0201fdd8(&info->playerList, 0);

    while (next != 0) {
        if (player->priority < next->priority) {
            break;
        }
        next = func_0201fdd8(&info->playerList, next);
    }
    func_0201fd14(&info->playerList, next, player);
    player->playerInfo = info;
}

/** InsertPrioList: insert the player into gSndSeqPlayerPrioList in priority
 * order (lowest first). Evidence: snd_player.c InsertPrioList; the ROM walks
 * data_0215c0d8 and inserts before the first higher-priority player. */
void func_0202a668(SndSeqPlayer *player)
{
    SndSeqPlayer *next = func_0201fdd8(&data_0215c0d8, 0);

    while (next != 0) {
        if (player->priority < next->priority) {
            break;
        }
        next = func_0201fdd8(&data_0215c0d8, next);
    }
    func_0201fd14(&data_0215c0d8, next, player);
}

/** ForceStopSeq: silence a fading-out player before stopping it in the driver,
 * then return it to the free pool. Evidence: snd_player.c ForceStopSeq; the
 * ROM passes SND_DECIBEL_SILENT (-723 = 0xfffffd2d) when status (+0x2c) is
 * FADEOUT, then calls SND_StopSeq(playerNo) and ShutdownPlayer. */
void func_0202a6bc(SndSeqPlayer *player)
{
    if (player->status == SND_SEQ_PLAYER_STATUS_FADEOUT) {
        func_020092d0(player->playerNo, -723);
    }
    func_02009248(player->playerNo);
    func_0202a75c(player);
}

/** AllocSeqPlayer: take the first free sequence player for priority prio. When
 * no player is free, steal the lowest-priority playing player, but only if prio
 * is not lower than that player's priority; otherwise return null. The stolen
 * player is force-stopped and returned to the free list first. Evidence:
 * snd_player.c AllocSeqPlayer; the ROM reads gSndFreeSeqPlayerList
 * (data_0215c0cc), falls back to gSndSeqPlayerPrioList (data_0215c0d8), and
 * compares prio with the victim's priority using a signed less-than. */
SndSeqPlayer *func_0202a6f4(int prio)
{
    SndSeqPlayer *player = func_0201fdd8(&data_0215c0cc, 0);

    if (player == 0) {
        player = func_0201fdd8(&data_0215c0d8, 0);
        if (prio < player->priority) {
            return 0;
        }
        func_0202a6bc(player);
    }
    func_0201fd78(&data_0215c0cc, player);
    player->priority = prio;
    func_0202a668(player);
    return player;
}

/** PlayerHeapDisposeCallback: NNS_SndHeapAlloc's dispose callback for a player
 * heap. Destroy the heap, then either clear the borrowing player's heap pointer
 * or, when the heap was free, unlink it from its owner's heapList. The size and
 * user-data arguments are unused. Evidence: snd_player.c
 * PlayerHeapDisposeCallback; the ROM calls NNS_SndHeapDestroy on +0x08 and
 * walks gSndPlayerInfo[playerNo].heapList at +0x0c when +0x0c(player) is null. */
void func_0202a7e0(void *mem, u32 size, u32 data1, u32 data2)
{
    SndPlayerHeap *playerHeap = mem;

    (void)size;
    (void)data1;
    (void)data2;
    if (playerHeap->heap == 0) {
        return;
    }
    func_0202b7d8(playerHeap->heap);
    if (playerHeap->player != 0) {
        playerHeap->player->heap = 0;
    } else {
        func_0201fd78(&data_0215c524[playerHeap->playerNo].heapList, playerHeap);
    }
}

/** SetPlayerPriority: move the player to priority prio. Unlink it from its
 * owner's player list and the global priority list, store the new priority, then
 * reinsert it in both (the owner list first) so both stay sorted. Evidence:
 * snd_player.c SetPlayerPriority; the ROM saves playerInfo, removes from both
 * lists, stores the byte at +0x3d and reinserts through InsertPlayerList and
 * InsertPrioList. */
void func_0202a830(SndSeqPlayer *player, int prio)
{
    SndPlayerInfo *info = player->playerInfo;

    if (info != 0) {
        func_0201fd78(&info->playerList, player);
        player->playerInfo = 0;
    }
    func_0201fd78(&data_0215c0d8, player);
    player->priority = prio;
    if (info != 0) {
        func_0202a618(info, player);
    }
    func_0202a668(player);
}

/** SDK list initialization; offset identifies the embedded caller-owned link. */
extern void func_0201fc2c(NNSFndList *list, u16 offset);
/** SDK list append; borrows object storage. */
extern void func_0201fc70(NNSFndList *list, void *object);
/** Allocate sound heap storage with a disposal callback and two user words. */
extern void *func_0202b8ac(void *heap, u32 size,
    void (*dispose)(void *, u32, u32, u32), u32 data1, u32 data2);
/** Create a sound heap in caller-supplied storage of size bytes. */
extern void *func_0202b768(void *buffer, u32 size);
/** Return the hardware player's active-bit mask. */
extern u32 func_02009df0(void);
/** Test whether the driver has processed the supplied command tag. */
extern int func_02009b14(u32 tag);
/** Advance the caller-owned fixed-point fader by one frame. */
extern void func_0202caa4(s32 *fader);
/** Read the caller-owned fader's current fixed-point value. */
extern s32 func_0202ca70(s32 *fader);
/** Test whether the caller-owned fader has reached its target. */
extern int func_0202cabc(s32 *fader);
/** Start a sequence previously prepared for this hardware player. */
extern void func_02009290(u32 playerNo);
/** Initialize the SDK sound driver and capture subsystem, respectively. */
extern void func_020095bc(void);
extern void func_0202aeb0(void);
/** Register borrowed power-manager callback records. */
extern void func_0200e774(void *callback);
extern void func_0200e78c(void *callback);
/** Provider-owned sequence-player pool and amplitude-to-decibel table. */
extern SndSeqPlayer data_0215c0e4[16];
extern const s16 data_0212a510[];

/** Power-manager callback record; the SDK owns the linked-list linkage. */
typedef struct SndSleepCallback {
    void (*func)(void *);
    void *arg;
    void *next;
} SndSleepCallback;
/** Borrowed sound-main state; field offsets follow snd_system.c and ROM loads. */
typedef struct SndMainState {
    s8 driverInfoIdx;
    u8 padding[3];
    int isFirstUpdate;
    u32 driverInfoTag;
    int initialized;
    SndSleepCallback preSleep;
    SndSleepCallback postSleep;
} SndMainState;
extern SndMainState data_02159cc0;
extern SndSleepCallback data_02159cd0, data_02159cdc;

/** NNS_SndInit: initialize sound once and register sleep callbacks. Evidence:
 * pokeheartgold snd_system.c; callback records remain SDK-owned. */
void func_02029de4(void)
{
    if (data_02159cc0.initialized) {
        return;
    }
    data_02159cc0.initialized = 1;
    func_020095bc();
    data_02159cc0.preSleep.func = func_02029e9c;
    data_02159cc0.preSleep.arg = 0;
    data_02159cc0.postSleep.func = func_02029ed4;
    data_02159cc0.postSleep.arg = 0;
    func_0200e774(&data_02159cd0);
    func_0200e78c(&data_02159cdc);
    func_02029fdc();
    func_0202aeb0();
    func_0202a1fc();
    data_02159cc0.driverInfoIdx = -1;
    data_02159cc0.isFirstUpdate = 1;
}

/** Carve a sequence heap from the supplied parent heap; returns success.
 * Evidence: pokeheartgold snd_player.c NNS_SndPlayerCreateHeap. */
int func_0202a030(int playerNo, void *heap, u32 size)
{
    SndPlayerHeap *playerHeap = func_0202b8ac(heap, size + sizeof(SndPlayerHeap), func_0202a7e0, 0, 0);
    void *subHeap;
    if (playerHeap == 0) {
        return 0;
    }
    playerHeap->player = 0;
    playerHeap->playerNo = playerNo;
    playerHeap->heap = 0;
    subHeap = func_0202b768(playerHeap->buffer, size);
    if (subHeap == 0) {
        return 0;
    }
    playerHeap->heap = subHeap;
    func_0201fc70(&data_0215c524[playerNo].heapList, playerHeap);
    return 1;
}

/** Initialize the sixteen sequence players and thirty-two owner records.
 * Evidence: pokeheartgold snd_player.c NNSi_SndPlayerInit. */
void func_0202a1fc(void)
{
    int i;
    SndSeqPlayer *player;
    SndPlayerInfo *info;

    func_0201fc2c(&data_0215c0d8, 20);
    func_0201fc2c(&data_0215c0cc, 20);
    for (i = 0, player = data_0215c0e4; i < 16; i++, player++) {
        player->status = SND_SEQ_PLAYER_STATUS_FREE;
        player->playerNo = i;
        func_0201fc70(&data_0215c0cc, player);
    }
    for (i = 0, info = data_0215c524; i < 32; i++, info++) {
        func_0201fc2c(&info->playerList, 12);
        func_0201fc2c(&info->heapList, 0);
        info->volume = 127;
        info->playableSeqCount = 1;
        info->allocChBitFlag = 0;
    }
}

/* Keep the SDK's decibel combination order across the fader read. See DEC-534. */
static inline int CombineDecibels(int player, int init, int ext, int fade)
{
    return fade + (player + (init + ext));
}

/** Advance fades, start prepared sequences and release finished players.
 * Evidence: pokeheartgold snd_player.c NNSi_SndPlayerMain. */
void func_0202a2b0(void)
{
    u32 playerStatus = func_02009df0();
    SndSeqPlayer *player = func_0201fdd8(&data_0215c0d8, 0);
    while (player != 0) {
        SndSeqPlayer *next = func_0201fdd8(&data_0215c0d8, player);
        int volume;
        if (!player->isStarted) {
            if (func_02009b14(player->prepareTag)) {
                player->isStarted = 1;
            }
        }
        if (player->isStarted && !(playerStatus & (1U << player->playerNo))) {
            func_0202a75c(player);
        } else {
            s32 extDecibel, initDecibel, playerDecibel;
            func_0202caa4(player->fader);
            extDecibel = data_0212a510[player->extVolume];
            initDecibel = data_0212a510[player->initVolume];
            playerDecibel = data_0212a510[player->playerInfo->volume];
            volume = CombineDecibels(playerDecibel, initDecibel, extDecibel, data_0212a510[func_0202ca70(player->fader) >> 8]);
            if (volume < -32768) {
                volume = -32768;
            } else if (volume > 32767) {
                volume = 32767;
            }
            if (volume != player->volume) {
                func_020092d0(player->playerNo, volume);
                player->volume = volume;
            }
            if (player->status == SND_SEQ_PLAYER_STATUS_FADEOUT && func_0202cabc(player->fader)) {
                func_0202a6bc(player);
            }
            if (player->isPrepared) {
                func_02009290(player->playerNo);
                player->isPrepared = 0;
            }
        }
        player = next;
    }
}

/** Borrow a sequence player for a handle, stealing only at sufficient priority.
 * Evidence: pokeheartgold snd_player.c NNSi_SndPlayerAllocSeqPlayer. */
SndSeqPlayer *func_0202a414(SndHandle *handle, int playerNo, int prio)
{
    SndPlayerInfo *info = &data_0215c524[playerNo];
    SndSeqPlayer *player = handle->player;
    if (player != 0) {
        func_0202a0f0(handle);
    }
    if (info->playerList.numObjects >= info->playableSeqCount) {
        player = func_0201fdd8(&info->playerList, 0);
        if (player == 0) {
            return 0;
        }
        if (prio < player->priority) {
            return 0;
        }
        func_0202a6bc(player);
    }
    player = func_0202a6f4(prio);
    if (player == 0) {
        return 0;
    }
    func_0202a618(info, player);
    player->handle = handle;
    handle->player = player;
    return player;
}

/** Detach the handle and heap and return the player to the free list.
 * Evidence: pokeheartgold snd_player.c ShutdownPlayer. */
void func_0202a75c(SndSeqPlayer *player)
{
    SndPlayerInfo *info;
    if (player->handle != 0) {
        player->handle->player = 0;
        player->handle = 0;
    }
    info = player->playerInfo;
    func_0201fd78(&info->playerList, player);
    player->playerInfo = 0;
    if (player->heap != 0) {
        func_0201fc70(&info->heapList, player->heap);
        player->heap->player = 0;
        player->heap = 0;
    }
    func_0201fd78(&data_0215c0d8, player);
    func_0201fc70(&data_0215c0cc, player);
    player->status = SND_SEQ_PLAYER_STATUS_FREE;
}
