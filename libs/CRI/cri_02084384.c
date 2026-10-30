#include "types.h"

/** Borrowed player prefix; only instruction-established byte and halfword
 * offsets are exposed. All storage remains owned by the caller/provider. */
typedef struct Unk02084384Player {
    u8 pad_000[3];
    u8 unk_003;
    u8 pad_004[2];
    u8 unk_006;
    u8 pad_007[7];
    u16 unk_00e;
} Unk02084384Player;

/** Borrowed child prefix; the flag at +4 is written through the channel. */
typedef struct Unk02084384Child {
    u8 pad_000[4];
    u8 unk_004;
} Unk02084384Child;

/** Borrowed channel prefix; +0x0c references provider-owned child storage. */
typedef struct Unk02084384Channel {
    u8 pad_000[0x0c];
    Unk02084384Child *unk_00c;
} Unk02084384Channel;

/* Existing CRI providers; the two argument-free targets supply constant 1
 * to their own providers. 02085350 stores the two supplied global words. */
extern void func_020821e0(void);
extern void func_020821f0(void);
extern void func_02085350(u32 word0, u32 word1);

/** Tail-forwards to 020821e0 without arguments, as established by its target's
 * constant-r0 setup; the original wrapper retains no state. */
void func_02084384(void)
{
    func_020821e0();
}

/** Tail-forwards to 020821f0 without arguments; that target supplies constant
 * r0 itself and this wrapper retains no state. */
void func_02084390(void)
{
    func_020821f0();
}

/** Forwards two words to 02085350, whose stm stores them at 02175238/+4.
 * Caller 0208396c forwards the same pair; their API meaning is unestablished. */
void func_0208439c(u32 word0, u32 word1)
{
    func_02085350(word0, word1);
}

/** Verified no-op (020847cc is only bx lr). Caller 02083984 passes its borrowed
 * player before teardown; this entry neither reads it nor changes ownership. */
void func_020847cc(void *object)
{
    (void)object;
}

/** Returns the unsigned state byte at +6 or -1 for a null player (02084a00).
 * Caller 020805bc compares the forwarded result with state 2. */
s32 func_02084a00(const Unk02084384Player *object)
{
    return object == 0 ? -1 : object->unk_006;
}

/** Stores the low byte at player+3 when non-null (0208504c strbne).
 * Caller 02080284 supplies the player through 020839e4; it stays borrowed. */
void func_0208504c(Unk02084384Player *object, s32 value)
{
    if (object != 0)
        object->unk_003 = value;
}

/** Stores the low halfword at player+0xe when non-null (02085238 strhne).
 * Caller 0208026c forwards the 0207d7b0 result through 02083a14. */
void func_02085238(Unk02084384Player *object, s32 value)
{
    if (object != 0)
        object->unk_00e = value;
}

/** Writes the low byte to the borrowed child at channel+0xc, child+4
 * (020852e4 ldr/strb). The channel setup in cri_02079238.c passes value 1;
 * both channel and child must be valid and remain provider-owned. */
void func_020852e4(Unk02084384Channel *channel, s32 value)
{
    channel->unk_00c->unk_004 = value;
}
