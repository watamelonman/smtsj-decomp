/* Partial CRI player/frame helpers from the translation unit beginning at
 * 0x02087268. Only the fields read by these eight functions are named; the
 * remaining functions of the unit still link from the delinked original. */
#include "types.h"

/** Borrowed header view at player +0x1e8. 0208740c only needs the signed word
 * at +0xc; the rest is filled by the neighbouring parser unit. */
typedef struct Cri02087268Header {
    u8 pad_000[0xc];
    s32 unk_00c;  /* player +0x1f4, returned by 0208740c */
    u8 pad_010[0x3c - 0x10];
} Cri02087268Header;

/** Borrowed player record. The 0xa2c-byte extent and the areas at +0x1e8,
 * +0x224 and +0x424 were established by the CRI unit 02086b70; this card adds
 * the byte flags, the 0xc state word and the eight-byte blob at +0xa24. */
typedef struct Cri02087268Player {
    u8 *unk_000;  /* table base combined with a 0x40-byte frame offset by 02087350 */
    u8 pad_004[0x1a0];
    s32 unk_1a4;   /* value forwarded to 020879a0 by 02087350 */
    u8 pad_1a8;
    s8 unk_1a9;    /* nonzero selects the header word in 0208740c */
    u8 pad_1aa;
    s8 unk_1ab;    /* signed byte returned by 020873f4 */
    s32 unk_1ac;   /* 0xc marks the finished state */
    void *unk_1b0; /* bit-reader handle forwarded to 020879a0 */
    void *unk_1b4; /* context forwarded to 020898d4 */
    u8 pad_1b8[0x1e8 - 0x1b8];
    Cri02087268Header unk_1e8;
    u8 unk_224[0x100];
    u8 pad_324[0x100];
    u8 unk_424[0x300];
    u8 pad_724[0x300];
    u8 unk_a24[8];
} Cri02087268Player;

extern s32 func_02086c38(s32 unused, u32 *value);
extern s32 func_02087424(void);
/** Frame builder in the follow-up card; 02087350 supplies the reader handle,
 * the parsed header, the channel/device areas and the frame index. */
extern void func_020879a0(void *stream, Cri02087268Header *header, u8 *channels,
                          u8 *dest, s32 frame, u8 *table, s32 offset);
/** Decodes one 0x40-byte frame. The delinked callee's field reads at r0+4,
 * r0+0xc and r0+0x10 show that its first argument is the context held in the
 * player's +0x1b4 slot; the source buffer at +0 is the second argument.
 * See DEC-043. */
extern void func_020898d4(void *context, void *source, s32 index, void *dest);

/** Copies one eight-byte blob as four two-byte moves. The loop shape keeps the
 * destination in the same register as the original 0208742c. */
static inline void Cri02087268CopyBlob8(u8 *dst, const u8 *src)
{
    u8 *d = dst;
    const u8 *s = src;
    u32 n = 4;
    do {
        u8 lo = s[0];
        u8 hi = s[1];
        s += 2;
        d[0] = lo;
        d[1] = hi;
        d += 2;
    } while (--n != 0);
}

/** Reports whether the player has reached the finished state 0xc. The caller
 * at 02089e04 uses it to decide whether a new frame must be built. */
s32 func_0208733c(Cri02087268Player *player)
{
    return player->unk_1ac == 0xc;
}

/** Builds one 0x60-byte frame for the three sub-frames at player +0 and copies
 * the decoded frames to the caller's destination. Returns 0 without touching
 * the destination when the player already reached state 0xc, otherwise 0x60
 * after advancing the state. Caller 02089ed4 passes the destination frame. */
s32 func_02087350(Cri02087268Player *player, u8 *dest)
{
    s32 state;
    s32 i;
    u32 offset;

    state = player->unk_1ac;
    if (state == 0xc) return 0;
    func_020879a0(player->unk_1b0, &player->unk_1e8, player->unk_224,
                   player->unk_424, state >> 2, player->unk_000, player->unk_1a4);
    i = 0;
    offset = 0;
    for (; i < 3; i++) {
        func_020898d4(player->unk_1b4, player->unk_000 + offset, 0, dest);
        dest += 0x40;
        offset += 0x40;
    }
    player->unk_1ac++;
    return 0x60;
}

/** Returns the signed byte flag at +0x1ab. Wrapper 0208a0a8 forwards it for
 * the surrounding state machine. */
s32 func_020873f4(Cri02087268Player *player)
{
    return player->unk_1ab;
}

/** Tail-forwards the constant frame-size query 02087424; wrapper 0208a0b8
 * adds the player indirection. */
s32 func_02087400(void)
{
    return func_02087424();
}

/** Returns the signed +0x1f4 header word when the +0x1a9 flag is set, or zero
 * otherwise. Caller 02089ed4 clamps its output count with the result. */
s32 func_0208740c(Cri02087268Player *player)
{
    return player->unk_1a9 == 0 ? 0 : player->unk_1e8.unk_00c;
}

/** Reports the fixed 0x60-byte frame size used by 02087350. */
s32 func_02087424(void)
{
    return 0x60;
}

/** Copies the caller's eight-byte blob into the player's +0xa24 area; wrapper
 * 0208a0c8 passes the player and the source pointer through. */
void func_0208742c(Cri02087268Player *player, const u8 *src)
{
    Cri02087268CopyBlob8(player->unk_a24, src);
}

/** Forwards the caller's third argument to the shared word setter 02086c38
 * with a zero first argument. The original leaves the first two parameters
 * unused; the setter stores through the pointer and returns 30. */
s32 func_02087550(u32 unused, u32 unused2, u32 *value)
{
    return func_02086c38(0, value);
}
