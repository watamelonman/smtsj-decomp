#include "types.h"

/** Borrowed player prefix; only instruction-established byte and halfword
 * offsets are exposed. All storage remains owned by the caller/provider. */
typedef struct Unk02084384Player {
    s8 unk_000;
    u8 unk_001;
    s8 unk_002;
    u8 unk_003;
    s8 unk_004;
    u8 pad_005;
    u8 unk_006;
    u8 pad_007[7];
    u16 unk_00e;
    u8 pad_010[8];
    s16 unk_018;
    u8 pad_01a[6];
    struct Cri02086b70Object *unk_020[2];
    u8 pad_028[4];
    u16 unk_02c;
    u8 pad_02e[0x1a];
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

/** Provider-owned callback registration; dispatch at 02085360 establishes
 * the argument order. The context remains borrowed until registration changes. */
typedef struct Unk02084384Callback {
    void (*callback)(void *context, const char *message);
    void *context;
} Unk02084384Callback;

/* Existing CRI providers; the two argument-free targets supply constant 1
 * to their own providers. 02085350 stores the two supplied global words. */
extern void func_020821e0(void);
extern void func_020821f0(void);
extern void func_02085350(void (*callback)(void *, const char *), void *context);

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
 * Caller 0208396c forwards the same pair; 02085360 establishes their types. */
void func_0208439c(void (*callback)(void *, const char *), void *context)
{
    func_02085350(callback, context);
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

/* Existing provider-owned state; neither the player nor these helpers own it. */
extern u32 func_02086b70(const struct Cri02086b70Object *object);
extern u32 func_02086b84(const struct Cri02086b70Object *object);
extern void *func_020119c0(void *destination, s32 value, u32 bytes);
extern Unk02084384Callback data_02175238;
extern u8 data_02175240[256];

/** Returns bit zero of player+1 as a boolean, or -1 for null.
 * The 020848c4 byte load and tst #1 establish the borrowed flag contract. */
s32 func_020848b8(const Unk02084384Player *object)
{
    if (object == 0)
        return -1;
    return (object->unk_001 & 1) != 0;
}

/** Returns bit one of player+1 as a boolean, or -1 for null;
 * 020849b4/020849b8 establish the byte offset and mask. */
s32 func_020849a8(const Unk02084384Player *object)
{
    if (object == 0)
        return -1;
    return (object->unk_001 & 2) != 0;
}

/** Queries the borrowed provider at player+0x20 through 02086b70,
 * as shown by 020849d8; null players return the all-ones sentinel. */
u32 func_020849c8(const Unk02084384Player *object)
{
    if (object == 0)
        return -1;
    return func_02086b70(object->unk_020[0]);
}

/** Queries the borrowed provider at player+0x20 through 02086b84,
 * as shown by 020849f4; null players return the all-ones sentinel. */
u32 func_020849e4(const Unk02084384Player *object)
{
    if (object == 0)
        return -1;
    return func_02086b84(object->unk_020[0]);
}

/** Sets bit two of player+1 when non-null, preserving other bits;
 * the ldrb/orr/strb sequence at 02085248 establishes this update. */
void func_02085244(Unk02084384Player *object)
{
    if (object != 0)
        object->unk_001 |= 4;
}

/** Tests bit three of player+1 (02085258 and/cmp #8).
 * The borrowed player must be valid; the original has no null guard. */
s32 func_02085258(const Unk02084384Player *object)
{
    return (object->unk_001 & 8) == 8;
}

/** Clears the provider-owned 256-byte table and adjacent two-word state.
 * The 02085300 fill call and 0208530c/10 stores establish sizes and order. */
void func_020852f0(void)
{
    func_020119c0(data_02175240, 0, 256);
    data_02175238.callback = 0;
    data_02175238.context = 0;
}

/** Stores the supplied pair in provider-owned global state at 02175238/+4.
 * The original stm at 02085354 establishes word order; 02085360 establishes callback and borrowed context types. */
void func_02085350(void (*callback)(void *, const char *), void *context)
{
    data_02175238.callback = callback;
    data_02175238.context = context;
}

/** Provider-owned four-slot table; the trailing count is observed at +300. */
typedef struct Unk02084384Table {
    Unk02084384Player players[4];
    u8 pad_120[12];
    s32 unk_12c;
} Unk02084384Table;

extern Unk02084384Table data_021750f4;
extern s32 data_021750f0;
extern u8 data_02175224[];
extern void func_020119a0(void *destination, const void *source, u32 bytes);
extern void func_020151fc(void *destination, const void *source, u32 bytes);
extern void func_02084720(Unk02084384Player *object);
extern void func_02085bd4(void);
extern void func_02086acc(struct Cri02086b70Object *object);
extern void func_02086b98(struct Cri02086b70Object *object, s32 value);
extern void func_02084a10(Unk02084384Player *object);
extern void func_020848d8(Unk02084384Player *object);
void func_02084fa8(Unk02084384Player *object);
void func_02085320(void);

/** Clears the 256-byte message buffer and callback words, as at 02085320.
 * Shared storage remains provider-owned. */
void func_02085320(void)
{
    func_020119c0(data_02175240, 0, 256);
    data_02175238.callback = 0;
    data_02175238.context = 0;
}

/** Polls each active 72-byte slot through 02084fa8; ldrsb at 02085020
 * establishes that the first byte is a signed active-state discriminator. */
void func_02085014(void)
{
    s32 i;
    Unk02084384Player *object = data_021750f4.players;
    for (i = 0; i < 4; i++, object++) {
        if (object->unk_000 == 1)
            func_02084fa8(object);
    }
}

/** Copies at most 255 bytes through 020151fc and synchronously invokes the
 * registered callback with its context and shared buffer (02085360). */
void func_02085360(const char *message)
{
    func_020151fc(data_02175240, message, 255);
    if (data_02175238.callback != 0)
        data_02175238.callback(data_02175238.context, (const char *)data_02175240);
}

/** Stores counts up to eight at table+300 and copies positive byte counts
 * from non-null caller storage into 02175224, per 0208449c. */
void func_0208449c(const void *source, s32 bytes)
{
    if (bytes > 8)
        return;
    data_021750f4.unk_12c = bytes;
    if (bytes <= 0)
        return;
    if (source == 0)
        return;
    func_020119a0(data_02175224, source, bytes);
}

/** Releases active slots only when the shared reference count reaches zero,
 * then calls 02085bd4 and clears callback state, in original order. */
void func_02084444(void)
{
    s32 i;
    Unk02084384Player *object;
    if (--data_021750f0 != 0)
        return;
    object = data_021750f4.players;
    for (i = 0; i < 4; i++, object++) {
        if (object->unk_000 == 1)
            func_02084720(object);
    }
    func_02085bd4();
    func_02085320();
}

/** Forwards to each selected child through 02086acc. Signed bytes +2/+3/+4
 * establish the two-child special case; the player and children stay borrowed. */
void func_02084f50(Unk02084384Player *object)
{
    s32 i;
    s32 count;
    if (object->unk_004 >= 1 && (s8)object->unk_003 == 1 && object->unk_002 == 2)
        count = 2;
    else
        count = (s8)object->unk_003;
    for (i = 0; i < count; i++)
        func_02086acc(object->unk_020[i]);
}

/** Caps the input at zero, truncates to signed halfword, then clamps at -999,
 * stores it at +24, and forwards it to the signed +2 child count. */
void func_02085144(Unk02084384Player *player, s32 value)
{
    s32 i;
    Unk02084384Player *object = player;
    s16 clamped;
    if (object == 0)
        return;
    if (value >= 0)
        value = 0;
    clamped = value;
    if (clamped <= -999)
        clamped = -999;
    object->unk_018 = clamped;
    for (i = 0; i < object->unk_002; i++)
        func_02086b98(object->unk_020[i], object->unk_018);
}

/** Dispatches flag bits through the existing state providers. Halfword +44
 * selects 02084a10 versus child updates; a zero child result clears byte +6. */
void func_02084fa8(Unk02084384Player *object)
{
    if (func_020848b8(object) == 1) {
        func_02084a10(object);
        return;
    }
    if (func_020849a8(object) != 1)
        return;
    if (object->unk_02c != 0)
        func_02084a10(object);
    else
        func_02084f50(object);
    if (func_02086b70(object->unk_020[0]) != 0)
        return;
    object->unk_006 = 0;
    func_020848d8(object);
}
