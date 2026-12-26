#include "libs/NitroSDK/sdk_0205c3fc.h"
#include "libs/NitroSDK/sdk_0200101c.h"
#include "libs/NitroSDK/sdk_02050160.h"

/** Stores the second argument at +0x30 and the third at +0; work must be writable. */
void func_0205c3fc(Unk05c3fc_Work *work, u32 unk_30, u32 unk_00)
{
    work->unk_30 = unk_30;
    work->unk_00 = unk_00;
}

/** Stores the value at +0x0c and tail-calls func_0205c41c with zero. */
void func_0205c408(Unk05c3fc_Work *work, u32 value)
{
    work->unk_0c = value;
    func_0205c41c(work, 0);
}

/** Stores two into the work word at +0x34. */
void func_0205c6e0(Unk05c3fc_Work *work)
{
    work->unk_34 = 2;
}

/** Stores zero into the work word at +0x34. */
void func_0205c6ec(Unk05c3fc_Work *work)
{
    work->unk_34 = 0;
}

/** Stores one into the work word at +0x34. */
void func_0205c6f8(Unk05c3fc_Work *work)
{
    work->unk_34 = 1;
}

/** Maps the +0x34 state set by the helpers above: 0 gives 1, 1 gives 0, 2 asks func_0205d0fc. */
s32 func_0205c704(Unk05c3fc_Work *work)
{
    switch (work->unk_34) {
    case 0:
        return 1;
    case 1:
        return 0;
    case 2:
        return func_0205d0fc(work);
    }
    return 0;
}

/** Maps the +0x34 state to a boolean: states 0 and 2 give 1, state 1 and others give 0. */
s32 func_0205ca48(Unk05c3fc_Work *work)
{
    switch (work->unk_34) {
    case 0:
        return 1;
    case 1:
        return 0;
    case 2:
        return 1;
    }
    return 0;
}

/** The original computes the previous 40-byte record (index * 40 - 36) and reads its +4 field. */
u32 func_0205ca88(Unk05c3fc_Work *work)
{
    return *(u32 *)((u8 *)work->unk_08 + work->unk_04->unk_08 * sizeof(Unk05c3fc_Entry) - 36);
}

/** Reads the work word stored at +0x3c. */
u32 func_0205caa0(Unk05c3fc_Work *work)
{
    return work->unk_3c;
}

/** Calls func_0205c408 with the value, then func_0205c6e0; preserves work across both calls. */
void func_0205caa8(Unk05c3fc_Work *work, u32 value)
{
    func_0205c408(work, value);
    func_0205c6e0(work);
}

/** Reruns the configuration with zero (like func_0205c408 without storing +0x0c), then sets state 2. */
void func_0205cac0(Unk05c3fc_Work *work)
{
    func_0205c41c(work, 0);
    func_0205c6e0(work);
}

/**
 * Moves the +0x58 record forward (mask 1) until the +0x3c position lies within
 * [previous +4, current +4]; caches both bounds and payloads at +0x40..+0x4c.
 * Status +0x54: 1 if the position precedes the current record, 5 if the table ran out, else 0.
 */
void func_0205ce88(Unk05c3fc_Work *work)
{
    Unk05c3fc_Channel *ch = &work->ch[0];
    Unk05c3fc_Entry *cur = ch->record;
    Unk05c3fc_Entry *prev;

    if (work->unk_3c < cur->unk_04) {
        ch->status = 1;
        return;
    }
    for (;;) {
        prev = cur;
        cur = ch->record = func_0205cb38(work, 1, prev);
        if (cur == 0) {
            break;
        }
        if (prev->unk_04 <= work->unk_3c && work->unk_3c <= cur->unk_04) {
            ch->prevBound = prev->unk_04;
            ch->curBound = ch->record->unk_04;
            ch->prevPayload = prev->unk_00;
            ch->curPayload = ch->record->unk_00;
            ch->status = 0;
            ch->flag = 0;
            if (ch->record->unk_24_flag) {
                ch->flag = 1;
            }
            return;
        }
    }
    ch->status = 5;
}

/**
 * Once the +0x3c position reaches the +0x44 bound, shifts the cached bounds and
 * steps +0x58 to the next mask-1 record (status 4 if none, which becomes 5 next call).
 * Unless finished (status 5), publishes the +0x48 payload at +0x10.
 */
void func_0205d218(Unk05c3fc_Work *work)
{
    Unk05c3fc_Channel *ch = &work->ch[0];
    Unk05c3fc_Entry *next;

    if (ch->status == 4) {
        ch->status = 5;
    }
    if (ch->status == 5) {
        return;
    }
    if (ch->curBound <= work->unk_3c) {
        ch->prevPayload = ch->curPayload;
        ch->prevBound = ch->curBound;
        next = func_0205cb38(work, 1, ch->record);
        ch->record = next;
        if (next == 0) {
            ch->status = 4;
        } else {
            ch->curPayload = next->unk_00;
            ch->curBound = ch->record->unk_04;
            ch->status = 0;
        }
    }
    if (ch->status != 5) {
        work->unk_10 = ch->prevPayload;
    }
}

/** For +0x90 records of kind 0 or 3, steps to the next mask-4 record and caches it; status 5 at +0x8c if none. */
s32 func_0205d5c0(Unk05c3fc_Work *work)
{
    Unk05c3fc_Channel *ch = &work->ch[2];
    Unk05c3fc_Entry *next;

    switch (ch->record->unk_24_kind) {
    case 0:
    case 3:
        next = func_0205cb38(work, 4, ch->record);
        ch->record = next;
        if (next != 0) {
            ch->curPayload = next->unk_0c;
            ch->curBound = ch->record->unk_04;
            ch->status = 0;
            ch->flag = 0;
            if (ch->record->unk_24_flag) {
                ch->flag = 1;
            }
        } else {
            ch->status = 5;
        }
        break;
    case 1:
        break;
    case 2:
        break;
    }
    return 1;
}

/**
 * Converts the Q12 degree angle to the provider's 16-bit turn unless the
 * caller already supplied a converted angle (bit 23 of `flags`). The raw
 * scale/alpha words are fixed-point and divided by 4096.0f before the caller's
 * multipliers are applied. Evidence: the 0xb60b60b60b multiply and the three
 * 4096.0f divisions at 0205c76c..0205c7e8.
 */
void func_0205c748(u32 flags, Unk05c3fc_Sprite *sprite, s32 x, s32 y, float sx, float sy, s32 angle, float alpha, u32 depth)
{
    if (!(flags & 0x800000)) {
        angle = (u16)(((s64)(angle << 12) * 0xb60b60b60bLL + 0x80000000000LL) >> 44);
    }
    func_0205de40(flags | 0x800000, sprite->table, sprite->index,
                  sprite->x + x, sprite->y + y,
                  (float)sprite->scaleX / 4096.0f * sx,
                  (float)sprite->scaleY / 4096.0f * sy,
                  sprite->angle + angle,
                  (float)sprite->alpha / 4096.0f * alpha,
                  sprite->depth + depth);
}

/** Same submission as func_0205c748, but the range is drawn without a state reset. */
void func_0205c848(u32 flags, Unk05c3fc_Sprite *sprite, s32 x, s32 y, float sx, float sy, s32 angle, float alpha, u32 depth)
{
    if (!(flags & 0x800000)) {
        angle = (u16)(((s64)(angle << 12) * 0xb60b60b60bLL + 0x80000000000LL) >> 44);
    }
    func_0205dee8(flags | 0x800000, sprite->table, sprite->index,
                  sprite->x + x, sprite->y + y,
                  (float)sprite->scaleX / 4096.0f * sx,
                  (float)sprite->scaleY / 4096.0f * sy,
                  sprite->angle + angle,
                  (float)sprite->alpha / 4096.0f * alpha,
                  sprite->depth + depth);
}

/** Same submission as func_0205c748, but the range is drawn in descending order. */
void func_0205c948(u32 flags, Unk05c3fc_Sprite *sprite, s32 x, s32 y, float sx, float sy, s32 angle, float alpha, u32 depth)
{
    if (!(flags & 0x800000)) {
        angle = (u16)(((s64)(angle << 12) * 0xb60b60b60bLL + 0x80000000000LL) >> 44);
    }
    func_0205df90(flags | 0x800000, sprite->table, sprite->index,
                  sprite->x + x, sprite->y + y,
                  (float)sprite->scaleX / 4096.0f * sx,
                  (float)sprite->scaleY / 4096.0f * sy,
                  sprite->angle + angle,
                  (float)sprite->alpha / 4096.0f * alpha,
                  sprite->depth + depth);
}

/**
 * Publishes the interpolated value for the two primary tracks. Each track
 * first advances when its current bound has been reached, then either copies
 * the cached payload (flag set) or interpolates/rotates according to its
 * status. The +0x120 point array feeds the rotation helper. Evidence: the
 * paired status/flag blocks and the 02050190/0200219c/02050224 calls.
 */
s32 func_0205d2b0(Unk05c3fc_Work *work)
{
    Unk05c3fc_Channel *primary = &work->ch[1];
    Unk05c3fc_Channel *secondary = &work->ch[2];
    s32 out[2];
    s32 angle;

    if (primary->status == 4) {
        primary->status = 5;
    }
    if (primary->status != 5) {
        if (primary->curBound <= work->unk_3c) {
            primary->prevPayload = primary->curPayload;
            primary->prevBound = primary->curBound;
            if (func_0205d46c(work) == 0) {
                return 0;
            }
        }
        if (primary->status != 5) {
            if (primary->flag == 0) {
                switch (primary->status) {
                case 0:
                    work->unk_14 = func_02050190(primary->prevPayload, primary->curPayload,
                                                 primary->curBound - primary->prevBound,
                                                 work->unk_3c - primary->prevBound);
                    break;
                case 2:
                    break;
                case 3:
                    angle = func_0200219c(work->unk_3c - primary->prevBound,
                                          primary->curBound - primary->prevBound);
                    func_02050224(out, (const s32 *)work->unk_120, angle);
                    work->unk_14 = out[0];
                    work->unk_18 = out[1];
                    break;
                }
            } else {
                work->unk_14 = primary->prevPayload;
            }
        }
    }
    if (secondary->status == 4) {
        secondary->status = 5;
    }
    if (secondary->status != 5) {
        if (secondary->curBound <= work->unk_3c) {
            secondary->prevPayload = secondary->curPayload;
            secondary->prevBound = secondary->curBound;
            if (func_0205d5c0(work) == 0) {
                return 0;
            }
        }
        if (secondary->status != 5) {
            if (secondary->flag == 0) {
                switch (secondary->status) {
                case 0:
                    work->unk_18 = func_02050190(secondary->prevPayload, secondary->curPayload,
                                                 secondary->curBound - secondary->prevBound,
                                                 work->unk_3c - secondary->prevBound);
                    break;
                case 2:
                case 3:
                    break;
                }
            } else {
                work->unk_18 = secondary->prevPayload;
            }
        }
    }
    return 1;
}

/**
 * Applies the kind-specific transition for the current primary record.
 * Kind 0/3 advances the primary track with mask 2; kind 2 seeds the three
 * cached points, advances both primary and secondary tracks, and copies the
 * new record's payloads. Kind 1 is a no-op. Evidence: the four-entry jump
 * table at 0205d484 and the 0205cadc/0205cb38 calls.
 */
s32 func_0205d46c(Unk05c3fc_Work *work)
{
    Unk05c3fc_Channel *primary = &work->ch[1];
    Unk05c3fc_Channel *secondary = &work->ch[2];
    Unk05c3fc_Entry *record;
    s32 i;

    switch (primary->record->unk_24_kind) {
    case 0:
    case 3:
        record = func_0205cb38(work, 2, primary->record);
        primary->record = record;
        if (record != 0) {
            primary->curPayload = record->unk_08;
            primary->curBound = primary->record->unk_04;
            primary->status = 0;
            primary->flag = 0;
            if (primary->record->unk_24_flag) {
                primary->flag = 1;
            }
        } else {
            primary->status = 5;
        }
        break;
    case 1:
        break;
    case 2:
        primary->status = 3;
        secondary->status = 3;
        record = primary->record;
        for (i = 0; i < 3; i++) {
            work->unk_120[i].x = record->unk_08;
            work->unk_120[i].y = record->unk_0c;
            if (i < 2) {
                record = func_0205cadc(work, record);
            }
        }
        record = func_0205cb38(work, 2, record);
        primary->record = record;
        secondary->record = record;
        secondary->prevBound = secondary->curBound;
        secondary->prevPayload = secondary->curPayload;
        primary->curPayload = primary->record->unk_08;
        secondary->curPayload = secondary->record->unk_0c;
        primary->curBound = primary->record->unk_04;
        secondary->curBound = secondary->record->unk_04;
        primary->flag = 0;
        secondary->flag = 0;
        work->unk_120[3].x = record->unk_08;
        work->unk_120[3].y = record->unk_0c;
        break;
    }
    return 1;
}

/**
 * Runs the two primary tracks, then the five secondary tracks, and publishes
 * the interpolated position at +0x14/+0x18. When every track has finished
 * (status 5), the work either reconfigures itself or enters the done state.
 * Evidence: the six status tests, the +0x04 bit-0 check, and the +0x3c
 * increment at 0205d1cc..0205d214. Kept at the end of the file because objdiff
 * mis-scores the same-unit calls when this definition precedes its callees.
 */
s32 func_0205d0fc(Unk05c3fc_Work *work)
{
    func_0205d218(work);
    func_0205d2b0(work);
    func_0205d880(work, 8, &work->ch[3]);
    func_0205d880(work, 16, &work->ch[4]);
    func_0205d880(work, 32, &work->ch[6]);
    func_0205d880(work, 64, &work->ch[5]);
    func_0205d654(work, 128, &work->ch[7]);
    work->unk_2c = work->ch[7].curPayload;
    {
        u32 ok = 1;
        if (work->ch[1].status != 5) ok = 0;
        if (ok && work->ch[2].status != 5) ok = 0;
        if (ok && work->ch[3].status != 5) ok = 0;
        if (ok && work->ch[4].status != 5) ok = 0;
        if (ok && work->ch[6].status != 5) ok = 0;
        if (ok && work->ch[5].status != 5) ok = 0;
        if (ok) {
            if (work->unk_04->unk_00_flag) {
                func_0205c41c(work, 0);
            } else {
                work->unk_34 = 1;
                return 0;
            }
        }
    }
    work->unk_3c++;
    return 1;
}

/**
 * Advances the primary track (mask 2) until the +0x3c position is bracketed,
 * then, for a kind-0 or kind-3 record, advances the secondary track (mask 4).
 * The kind is captured before the primary advance so the secondary step can be
 * skipped for kinds 1 and 2. Evidence: the mask-2/mask-4 calls and the kind
 * test at 0205cc7c. See DEC-549 for the direct `work->ch[]` form.
 */
void func_0205cbc0(Unk05c3fc_Work *work)
{
    Unk05c3fc_Entry *cur = work->ch[1].record;
    s32 kind = 0;
    Unk05c3fc_Entry *prev;

    if (work->unk_3c < cur->unk_04) {
        work->ch[1].status = 1;
    } else {
        for (;;) {
            prev = cur;
            cur = work->ch[1].record = func_0205cb38(work, 2, prev);
            if (cur != 0) {
                if (prev->unk_04 <= work->unk_3c && work->unk_3c <= cur->unk_04) {
                    work->ch[1].prevBound = prev->unk_04;
                    work->ch[1].prevPayload = prev->unk_08;
                    work->ch[2].prevBound = prev->unk_04;
                    work->ch[2].prevPayload = prev->unk_08;
                    work->ch[1].record = prev;
                    kind = work->ch[1].record->unk_24_kind;
                    func_0205d46c(work);
                    break;
                }
            } else {
                work->ch[1].status = 5;
                break;
            }
        }
    }
    cur = work->ch[2].record;
    if (work->unk_3c < cur->unk_04) {
        work->ch[2].status = 1;
        return;
    }
    if (kind == 2) {
        return;
    }
    if (kind == 1) {
        return;
    }
    for (;;) {
        prev = cur;
        cur = work->ch[2].record = func_0205cb38(work, 4, prev);
        if (cur != 0) {
            if (prev->unk_04 <= work->unk_3c && work->unk_3c <= cur->unk_04) {
                work->ch[2].prevBound = prev->unk_04;
                work->ch[2].prevPayload = prev->unk_0c;
                work->ch[2].record = prev;
                func_0205d5c0(work);
                return;
            }
        } else {
            work->ch[2].status = 5;
            return;
        }
    }
}

/**
 * Advances one track by `mask` until the +0x3c position is bracketed, caches
 * the previous/current bounds and the payload selected by the mask (2 -> +8,
 * 4 -> +0xc, 128 -> +0x20), clears status and copies the record's bit-11 flag.
 * Evidence: the two mask dispatches at 0205cd50/0205cdd4. See DEC-549 for the
 * no-op mask fallthrough cases that reproduce the jump table.
 */
void func_0205cce8(Unk05c3fc_Work *work, u32 mask, Unk05c3fc_Channel *channel)
{
    Unk05c3fc_Entry *cur = channel->record;
    Unk05c3fc_Entry *prev;
    Unk05c3fc_Entry *record;
    u32 payload;

    if (work->unk_3c < cur->unk_04) {
        channel->status = 1;
        return;
    }
    for (;;) {
        prev = cur;
        cur = channel->record = func_0205cb38(work, mask, prev);
        if (cur != 0) {
            if (prev->unk_04 <= work->unk_3c && work->unk_3c <= cur->unk_04) {
                channel->prevBound = prev->unk_04;
                channel->curBound = channel->record->unk_04;
                switch (mask) {
                case 2:
                    payload = prev->unk_08;
                    break;
                case 4:
                    payload = prev->unk_0c;
                    break;
                case 128:
                    payload = prev->unk_20;
                    break;
                case 1:
                case 8:
                case 16:
                case 32:
                case 64:
                default:
                    payload = 0;
                    break;
                }
                channel->prevPayload = payload;
                record = channel->record;
                switch (mask) {
                case 2:
                    payload = record->unk_08;
                    break;
                case 4:
                    payload = record->unk_0c;
                    break;
                case 128:
                    payload = record->unk_20;
                    break;
                case 1:
                case 8:
                case 16:
                case 32:
                case 64:
                default:
                    payload = 0;
                    break;
                }
                channel->curPayload = payload;
                channel->status = 0;
                channel->flag = 0;
                if (channel->record->unk_24_flag) {
                    channel->flag = 1;
                }
                return;
            }
        } else {
            channel->status = 5;
            return;
        }
    }
}

/** Select a scalar word, retaining the full mask dispatch. See DEC-549. */
static inline u32 readScalar(u32 mask, const Unk05c3fc_Entry *record)
{
    switch (mask) {
    case 2:
        return record->unk_08;
    case 4:
        return record->unk_0c;
    case 128:
        return record->unk_20;
    case 1:
    case 8:
    case 16:
    case 32:
    case 64:
    default:
        return 0;
    }
}

/** Publish only masks belonging to this group. See DEC-549. */
static inline void publishScalar(Unk05c3fc_Work *work, u32 mask, u32 value)
{
    switch (mask) {
    case 2:
        work->unk_14 = value;
        break;
    case 4:
        work->unk_18 = value;
        break;
    case 128:
        work->unk_2c = value;
        break;
    case 1:
    case 8:
    case 16:
    case 32:
    case 64:
    default:
        break;
    }
}

/** Select a transform word, retaining the full mask dispatch. See DEC-549. */
static inline u32 readTransform(u32 mask, const Unk05c3fc_Entry *record)
{
    switch (mask) {
    case 8:
        return record->unk_10;
    case 16:
        return record->unk_14;
    case 32:
        return record->unk_1c;
    case 64:
        return record->unk_18;
    case 1:
    case 2:
    case 4:
    case 128:
    default:
        return 0;
    }
}

/** Publish only masks belonging to this group. See DEC-549. */
static inline void publishTransform(Unk05c3fc_Work *work, u32 mask, u32 value)
{
    switch (mask) {
    case 8:
        work->unk_1c = value;
        break;
    case 16:
        work->unk_20 = value;
        break;
    case 32:
        work->unk_28 = value;
        break;
    case 64:
        work->unk_24 = value;
        break;
    case 1:
    case 2:
    case 4:
    case 128:
    default:
        break;
    }
}

/** Seek a transform track, caching the enclosing bounds and the end record hold bit. */
void func_0205cf3c(Unk05c3fc_Work *work, u32 mask, Unk05c3fc_Channel *channel)
{
    Unk05c3fc_Entry *cur = channel->record;
    Unk05c3fc_Entry *prev;
    Unk05c3fc_Entry *record;
    u32 payload;

    if (work->unk_3c < cur->unk_04) {
        channel->status = 1;
        return;
    }
    for (;;) {
        prev = cur;
        cur = channel->record = func_0205cb38(work, mask, prev);
        if (cur != 0) {
            if (prev->unk_04 <= work->unk_3c && work->unk_3c <= cur->unk_04) {
                channel->prevBound = prev->unk_04;
                channel->curBound = channel->record->unk_04;
                payload = readTransform(mask, prev);
                channel->prevPayload = payload;
                record = channel->record;
                payload = readTransform(mask, record);
                channel->curPayload = payload;
                channel->status = 0;
                channel->flag = 0;
                if (channel->record->unk_24_flag) {
                    channel->flag = 1;
                }
                return;
            }
        } else {
            channel->status = 5;
            return;
        }
    }
}

/** Advance the borrowed scalar track. Status 4 allows one last publication before retirement. */
void func_0205d654(Unk05c3fc_Work *work, u32 mask, Unk05c3fc_Channel *channel)
{
    u32 value;

    if (channel->status == 4) {
        channel->status = 5;
    }
    if (channel->status == 5) {
        return;
    }
    if (channel->curBound <= work->unk_3c) {
        channel->prevPayload = channel->curPayload;
        channel->prevBound = channel->curBound;
        channel->record = func_0205cb38(work, mask, channel->record);
        if (channel->record != 0) {
            channel->curPayload = readScalar(mask, channel->record);
            channel->curBound = channel->record->unk_04;
            channel->status = 0;
            channel->flag = 0;
            if (channel->record->unk_24_flag) {
                channel->flag = 1;
            }
        } else {
            channel->status = 4;
        }
    }
    if (channel->status != 5) {
        if (channel->flag == 0) {
            value = func_02050190(channel->prevPayload, channel->curPayload,
                                  channel->curBound - channel->prevBound,
                                  work->unk_3c - channel->prevBound);
            publishScalar(work, mask, value);
        } else {
            publishScalar(work, mask, channel->prevPayload);
        }
    }
}

/** Advance the borrowed transform track. Status 4 allows one last publication before retirement. */
void func_0205d880(Unk05c3fc_Work *work, u32 mask, Unk05c3fc_Channel *channel)
{
    u32 value;

    if (channel->status == 4) {
        channel->status = 5;
    }
    if (channel->status == 5) {
        return;
    }
    if (channel->curBound <= work->unk_3c) {
        channel->prevPayload = channel->curPayload;
        channel->prevBound = channel->curBound;
        channel->record = func_0205cb38(work, mask, channel->record);
        if (channel->record != 0) {
            channel->curPayload = readTransform(mask, channel->record);
            channel->curBound = channel->record->unk_04;
            channel->status = 0;
            channel->flag = 0;
            if (channel->record->unk_24_flag) {
                channel->flag = 1;
            }
        } else {
            channel->status = 4;
        }
    }
    if (channel->status != 5) {
        if (channel->flag == 0) {
            value = func_020501d0(channel->prevPayload, channel->curPayload,
                                  channel->curBound - channel->prevBound,
                                  work->unk_3c - channel->prevBound);
            publishTransform(work, mask, value);
        } else {
            publishTransform(work, mask, channel->prevPayload);
        }
    }
}

/** Bind the selected resource table and sample all eight tracks at the requested position. */
void func_0205c41c(Unk05c3fc_Work *work, u32 value)
{
    u8 *base = *(u8 **)work->unk_00;

    work->unk_04 = &((Unk05c3fc_Prefix *)(base + 20))[work->unk_0c];
    work->unk_08 = (Unk05c3fc_Entry *)(base + work->unk_04->recordOffset);
    work->unk_3c = 0;

    work->ch[0].record = work->unk_08;
    work->ch[0].prevPayload = work->unk_08->unk_00;
    work->ch[0].curPayload = work->unk_08->unk_00;
    work->ch[0].curBound = work->unk_08->unk_04;
    work->ch[0].status = 1;
    work->ch[0].flag = 1;

    work->ch[1].record = work->unk_08;
    work->ch[1].prevPayload = work->unk_08->unk_08;
    work->ch[1].curPayload = work->unk_08->unk_08;
    work->ch[1].curBound = work->unk_08->unk_04;
    work->ch[1].status = work->unk_08->unk_24_kind;
    work->ch[1].flag = 1;

    work->ch[2].record = work->unk_08;
    work->ch[2].prevPayload = work->unk_08->unk_0c;
    work->ch[2].curPayload = work->unk_08->unk_0c;
    work->ch[2].curBound = work->unk_08->unk_04;
    work->ch[2].status = work->unk_08->unk_24_kind;
    work->ch[2].flag = 1;

    work->ch[3].record = work->unk_08;
    work->ch[3].prevPayload = work->unk_08->unk_10;
    work->ch[3].curPayload = work->unk_08->unk_10;
    work->ch[3].curBound = work->unk_08->unk_04;
    work->ch[3].status = work->unk_08->unk_24_kind;
    work->ch[3].flag = 1;

    work->ch[4].record = work->unk_08;
    work->ch[4].prevPayload = work->unk_08->unk_14;
    work->ch[4].curPayload = work->unk_08->unk_14;
    work->ch[4].curBound = work->unk_08->unk_04;
    work->ch[4].status = work->unk_08->unk_24_kind;
    work->ch[4].flag = 1;

    work->ch[5].record = work->unk_08;
    work->ch[5].prevPayload = work->unk_08->unk_18;
    work->ch[5].curPayload = work->unk_08->unk_18;
    work->ch[5].curBound = work->unk_08->unk_04;
    work->ch[5].status = work->unk_08->unk_24_kind;
    work->ch[5].flag = 1;

    work->ch[6].record = work->unk_08;
    work->ch[6].prevPayload = work->unk_08->unk_1c;
    work->ch[6].curPayload = work->unk_08->unk_1c;
    work->ch[6].curBound = work->unk_08->unk_04;
    work->ch[6].status = work->unk_08->unk_24_kind;
    work->ch[6].flag = 1;

    work->ch[7].record = work->unk_08;
    work->ch[7].prevPayload = work->unk_08->unk_20;
    work->ch[7].curPayload = work->unk_08->unk_20;
    work->ch[7].curBound = work->unk_08->unk_04;
    work->ch[7].status = work->unk_08->unk_24_kind;
    work->ch[7].flag = 1;

    work->ch[6].prevPayload = 0;
    work->unk_3c = value;
    func_0205cbc0(work);
    func_0205ce88(work);
    func_0205cf3c(work, 8, &work->ch[3]);
    func_0205cf3c(work, 16, &work->ch[4]);
    func_0205cf3c(work, 32, &work->ch[6]);
    func_0205cf3c(work, 64, &work->ch[5]);
    func_0205cce8(work, 128, &work->ch[7]);
    func_0205d0fc(work);
    work->unk_3c = value;
}
