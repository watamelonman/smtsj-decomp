#include "libs/CRI/cri_02084384.h"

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

extern Unk02084384Table data_021750f4;
extern s32 data_021750f0;
extern u8 data_02175224[];
extern void func_020119a0(void *destination, const void *source, u32 bytes);
extern void func_020151fc(void *destination, const void *source, u32 bytes);
extern void func_02084720(Unk02084384Player *object);
extern void func_02085bd4(void);
extern void func_02086acc(struct Cri02086b70Object *object);
extern void func_02086b98(struct Cri02086b70Object *object, s32 value);
void func_02084a10(Unk02084384Player *p);
extern void func_020848d8(Unk02084384Player *object, s32 enabled);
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

extern u32 func_02086184(struct Cri02086b70Object *child, u32 bytes, u16 *count);
extern u32 func_0208636c(struct Cri02086b70Object *child, const s16 *source, u32 count);
extern void func_020820d8(const Unk02084384Chunk *input, s32 maximum, Unk02084384Chunk *first,
                          Unk02084384Chunk *remaining);
extern void func_0208d710(const s16 *source, s32 sourceLength, s16 *destination, s32 length);
extern void func_0208d95c(Unk02084384Player *player, const s16 *source, s32 count);
extern void func_0208d9bc(Unk02084384Player *player, const s16 *source, s32 count, s16 **output);

/** Moves decoded samples from the player's voices into its children. */
void func_02084a10(Unk02084384Player *p)
{
    Unk02084384Chunk chunk[2];
    Unk02084384Chunk rest[2];
    s16 *output[2];
    u16 count;
    u16 count0;
    u16 count1;
    s16 *source;
    s32 length;
    u32 used;
    s32 half;
    u32 consumed;

    if (p->unk_003 == 1) {
        if (p->unk_02c >= 6) {
            chunk[0].data = 0;
            source = p->stage + p->unk_02e;
            length = p->unk_02c;
        } else {
            used = p->voices[0]->vtable->unk_024(p->voices[0], 1);
            if ((s32)used > 0) {
                p->voices[0]->vtable->unk_018(p->voices[0], 1, used, &chunk[0]);
                source = chunk[0].data;
                length = chunk[0].size;
                if (p->unk_005) {
                    if ((s32)used >= p->unk_032 * 2) {
                        half = p->unk_032;
                        if (length >= p->unk_032 * 2) {
                            consumed = (u16)(p->unk_032 * 2);
                        } else {
                            func_020119a0(data_021750f4.work, source, length);
                            p->voices[0]->vtable->unk_020(p->voices[0], 0, &chunk[0]);
                            consumed = (u16)(half * 2 - length);
                            p->voices[0]->vtable->unk_018(p->voices[0], 1, consumed, &chunk[0]);
                            func_020119a0(data_021750f4.work + length / 2, chunk[0].data,
                                          chunk[0].size);
                            length = chunk[0].size;
                            source = data_021750f4.work;
                        }
                    } else if (p->unk_001 & 4) {
                        half = length / 2;
                        consumed = (u16)length;
                    } else {
                        source = 0;
                        length = 0;
                        consumed = 0;
                    }
                    if (length != 0) {
                        used = (half * p->unk_005 / 100) & ~3;
                        length = used * 2;
                        func_0208d710(source, half, p->stage + p->unk_030, used);
                        p->unk_030 += used;
                        p->unk_02c += (u16)length;
                        source = p->stage + p->unk_02e;
                    }
                }
            } else {
                length = p->unk_02c;
                if (length == 0)
                    return;
                chunk[0].data = 0;
                source = p->stage + p->unk_02e;
            }
        }
        if (p->unk_002 == 2 && p->unk_004 >= 1) {
            u32 other;
            used = func_02086184(p->unk_020[0], length, &count0);
            other = func_02086184(p->unk_020[1], length, &count1);
            if (used > other) {
                used = other;
                count = count1;
            } else {
                count = count0;
            }
            if (count != 0) {
                if (p->length != 0) {
                    func_0208d95c(p, source, used >> 1);
                    func_0208d9bc(p, source, used >> 1, output);
                    func_0208636c(p->unk_020[0], output[0], count);
                    func_0208636c(p->unk_020[1], output[1], count);
                } else {
                    func_0208636c(p->unk_020[0], source, count);
                    func_0208636c(p->unk_020[1], source, count);
                }
            }
        } else {
            used = func_02086184(p->unk_020[0], length, &count);
            if (count != 0)
                func_0208636c(p->unk_020[0], source, count);
        }
        if (p->unk_005) {
            if (p->unk_02c != 0) {
                p->unk_02e += used >> 1;
                p->unk_02c -= used;
                if (p->unk_02c < 6) {
                    if (p->unk_02c != 0)
                        func_020119a0(p->stage, p->stage + p->unk_02e, p->unk_02c);
                    p->unk_030 = (u32)p->unk_02c >> 1;
                    p->unk_02e = 0;
                }
            }
        } else {
            consumed = used;
        }
    } else {
        s32 size0 = p->voices[0]->vtable->unk_024(p->voices[0], 1);
        s32 size1 = p->voices[1]->vtable->unk_024(p->voices[1], 1);
        u32 first;
        p->voices[0]->vtable->unk_018(p->voices[0], 1, size0, &chunk[0]);
        p->voices[1]->vtable->unk_018(p->voices[1], 1, size1, &chunk[1]);
        first = func_02086184(p->unk_020[0], chunk[0].size, &count0);
        consumed = func_02086184(p->unk_020[1], chunk[1].size, &count1);
        if (first > consumed) {
            count = count1;
        } else {
            consumed = first;
            count = count0;
        }
        if (count != 0) {
            func_0208636c(p->unk_020[0], chunk[0].data, count);
            func_0208636c(p->unk_020[1], chunk[1].data, count);
        }
    }
    if (chunk[0].data != 0) {
        u16 i;
        for (i = 0; i < p->unk_003; i++) {
            if (consumed == chunk[i].size) {
                p->voices[i]->vtable->unk_020(p->voices[i], 0, &chunk[i]);
            } else if (consumed == 0) {
                p->voices[i]->vtable->unk_01c(p->voices[i], 1, &chunk[i]);
            } else {
                func_020820d8(&chunk[i], consumed, &chunk[i], &rest[i]);
                p->voices[i]->vtable->unk_020(p->voices[i], 0, &chunk[i]);
                p->voices[i]->vtable->unk_01c(p->voices[i], 1, &rest[i]);
            }
        }
    }
}

/** Forwards to each selected child through 02086acc. Signed bytes +2/+3/+4
 * establish the two-child special case; the player and children stay borrowed. */
void func_02084f50(Unk02084384Player *object)
{
    s32 i;
    s32 count;
    if (object->unk_004 >= 1 && object->unk_003 == 1 && object->unk_002 == 2)
        count = 2;
    else
        count = object->unk_003;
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
    func_020848d8(object, 0);
}

extern void func_0207ae14(void);
extern void func_0207ae20(void);
extern void func_02086bc8(Cri02086b70Object *child, s32 pan);
extern void func_02086058(Cri02086b70Object *child);
extern void func_02086070(Cri02086b70Object *child);
extern void func_02085d5c(Cri02086b70Object *child);
extern void func_02085d2c(Cri02086b70Object *child);
extern s32 func_02085c40(Cri02086b70Object *child);
extern s32 func_02085f30(Cri02086b70Object *child, s32 rate);
extern const char data_021473bc[];

/** Updates bit three under the CRI lock and reverses bit one in state two. */
void func_02085270(Unk02084384Player *p, s32 enabled)
{
    s32 state;
    if (!p)
        return;
    state = p->unk_006;
    if (enabled == ((p->unk_001 & 8) == 8))
        return;
    func_0207ae14();
    p->unk_001 = (p->unk_001 & ~8) | ((u32)enabled << 3);
    func_0207ae20();
    if (state == 2) {
        if (enabled == 1)
            func_020848d8(p, 0);
        else
            func_020848d8(p, 1);
    }
}

/** Stores pan for a nonnegative child index. Paired channels receive opposite
 * extremes through the pan provider at 02086bc8. */
void func_020851a8(Unk02084384Player *p, s32 index, s32 value)
{
    s16 pan;
    if (!p || index >= p->unk_002)
        return;
    if (value >= 15)
        value = 15;
    pan = value;
    if (pan <= -15)
        pan = -15;
    p->pan[index] = pan;
    if (p->unk_004 >= 1 && p->unk_003 == 1 && p->unk_002 == 2) {
        func_02086bc8(p->unk_020[0], -15);
        func_02086bc8(p->unk_020[1], 15);
    } else {
        func_02086bc8(p->unk_020[index], p->pan[index]);
    }
}

/** Changes bit one across selected children. Bit three blocks enabling. */
void func_020848d8(Unk02084384Player *p, s32 enabled)
{
    s32 i, count;
    if (!p || enabled == func_020849a8(p))
        return;
    if (p->unk_004 >= 1 && p->unk_003 == 1 && p->unk_002 == 2)
        count = 2;
    else
        count = p->unk_003;
    if (enabled == 1) {
        if ((p->unk_001 & 8) == 8)
            return;
        for (i = 0; i < count; i++)
            func_02086058(p->unk_020[i]);
        p->unk_001 = (p->unk_001 | 2) & ~4;
    } else if (enabled == 0) {
        for (i = 0; i < count; i++)
            func_02086070(p->unk_020[i]);
        p->unk_001 ^= 2;
    }
}

/** Enabling bit zero resets child words, counters and the optional sample buffer. */
void func_020847d0(Unk02084384Player *p, s32 enabled)
{
    s32 i, count;
    if (!p || enabled == func_020848b8(p))
        return;
    if (enabled == 1) {
        func_02084384();
        if (p->unk_004 >= 1 && p->unk_003 == 1 && p->unk_002 == 2)
            count = 2;
        else
            count = p->unk_003;
        for (i = 0; i < count; i++) {
            func_02086070(p->unk_020[i]);
            p->unk_020[i]->unk_014 = 0;
            func_02085d5c(p->unk_020[i]);
        }
        p->unk_006 = 2;
        p->unk_001 |= 1;
        func_02084390();
        p->unk_02e = 0;
        p->unk_030 = 0;
        p->unk_02c = 0;
        p->unk_044 = 0;
        if (p->buffer)
            func_020119c0(p->buffer, 0, p->length * 2);
    } else if (enabled == 0) {
        p->unk_001 ^= 1;
    }
}

/** Returns each child's ID to the shared pool before releasing the slot. */
void func_02084720(Unk02084384Player *p)
{
    s32 i, j;
    if (!p)
        return;
    func_020848d8(p, 0);
    func_020847d0(p, 0);
    for (i = 0; i < p->unk_002; i++) {
        for (j = 0; j < data_021750f4.unk_12c; j++) {
            if (data_021750f4.ids[j] == p->unk_020[i]->id) {
                data_021750f4.used[j] = 0;
                break;
            }
        }
        func_02085d2c(p->unk_020[i]);
    }
    p->unk_000 = 0;
}

/** Maps supported rates to byte +7 and stores the last child result at +12. */
void func_02085058(Unk02084384Player *p, s32 rate)
{
    s32 i;
    if (!p)
        return;
    if (!func_02085c40(p->unk_020[0]))
        p->unk_007 = 0;
    else if (rate == 32728)
        p->unk_007 = 0;
    else if (rate == 4091 || rate == 8182 || rate == 16364 ||
             rate == 12273 || rate == 24546 || rate == 20455)
        p->unk_007 = rate / 4091;
    else if (rate == 21818)
        p->unk_007 = 9;
    else {
        p->unk_007 = 0;
        func_02085360(data_021473bc);
    }
    for (i = 0; i < p->unk_002; i++)
        p->unk_00c = func_02085f30(p->unk_020[i], rate);
}

extern void func_02085b80(void);
extern u32 data_021473e0;
extern const char data_02147398[];
extern Cri02086b70Object *func_02085c48(s32 index, s32 value, u32 id);

/** Registers the original address on every call. First use initializes the
 * shared player table with channel IDs 4 and 5 before taking a reference. */
void func_020843a8(void)
{
    data_021473e0 = 0x0212ecc0;
    if (data_021750f0 == 0) {
        func_020852f0();
        __builtin__clear(&data_021750f4, sizeof(data_021750f4));
        func_02085b80();
        data_021750f4.unk_12c = 2;
        data_021750f4.ids[0] = 4;
        data_021750f4.ids[1] = 5;
        data_021750f4.unk_124 = 0;
    }
    data_021750f0++;
}

/** Acquires a shared slot for one or two nonzero entries. ID or child
 * allocation failure follows the original release path and returns null. */
Unk02084384Player *func_020844dc(const u32 *entries, s32 count, s32 value)
{
    Unk02084384Player *p;
    Cri02086b70Object *child;
    s32 i, j;
    u8 id;

    if (count <= 0)
        return 0;
    if (!entries)
        return 0;
    for (i = 0; i < count; i++) {
        if (!entries[i])
            return 0;
    }
    for (i = 0; i < 4; i++) {
        if (!data_021750f4.players[i].unk_000)
            break;
    }
    if (i == 4) {
        func_02085360(data_02147398);
        return 0;
    }
    p = &data_021750f4.players[i];
    p->unk_003 = count;
    p->unk_002 = p->unk_003;
    for (j = 0; j < p->unk_002; j++)
        p->voices[j] = (Unk02084384Voice *)entries[j];
    p->unk_018 = 0;
    for (i = 0; i < count; i++) {
        id = 255;
        if (data_021750f4.select) {
            data_021750f4.select(&id);
        } else {
            for (j = 0; j < data_021750f4.unk_12c; j++) {
                if (!data_021750f4.used[j]) {
                    data_021750f4.used[j] = 1;
                    id = data_021750f4.ids[j];
                    break;
                }
            }
        }
        if (id == 255) {
            func_02084720(p);
            return 0;
        }
        child = func_02085c48(i, value, id);
        if (!child) {
            func_02084720(p);
            return 0;
        }
        p->unk_020[i] = child;
    }
    func_0208504c(p, p->unk_003);
    func_02085058(p, 32728);
    func_02085238(p, 16);
    func_02085144(p, 0);
    if (p->unk_002 == 2) {
        func_020851a8(p, 0, -15);
        func_020851a8(p, 1, 15);
    } else {
        func_020851a8(p, 0, 0);
    }
    p->unk_001 = 0;
    p->unk_000 = 1;
    p->unk_004 = 0;
    p->unk_005 = 0;
    p->unk_006 = 0;
    p->unk_007 = 0;
    p->buffer = 0;
    p->length = 0;
    return p;
}
