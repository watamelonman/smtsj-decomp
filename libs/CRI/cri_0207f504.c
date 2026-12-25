/* CRI player-record helpers for the 0x0207f504 unit. The record is a
 * caller-owned work area; this file shows only the bytes these functions
 * touch. Everything is forwarded to existing CRI/SDK providers, so the
 * module boundary is unchanged. See docs/functions/libs-cri-cri-0207f504.md. */
#include "types.h"

/* Partial CRI player-record view. Offsets come from the loads/stores in this
 * translation unit; the remaining bytes stay opaque. */
typedef struct Unk0207f504 {
    u8 unk_00;
    s8 unk_01;       /* +0x01: dispatch state, rewritten by 020805a0/020805d8 */
    s8 unk_02;       /* +0x02: stage byte tested by 02080634 */
    u8 unk_03;
    void *provider;  /* +0x04: provider forwarded by 0207f60c when non-null */
    void *unk_08;    /* +0x08: object polled by 020805d8/02080634 */
    void *player;    /* +0x0c: player object forwarded by 0207f528 */
    u8 unk_10[0x32];
    s16 unk_42;      /* +0x42: first halfword passed to 0207f0c8 */
    s16 unk_44;      /* +0x44: second halfword passed to 0207f0c8 */
    u8 unk_46[0x1a];
    s16 unk_60;      /* +0x60: halfword reset to -1 by 020805d8 */
    u8 unk_62[0x32];
    void *unk_94;    /* +0x94: object polled by 020805d8 */
    u8 unk_98;       /* +0x98: state byte stored by 0207f60c */
    u8 unk_99[0x0f];
    u8 unk_a8;       /* +0xa8: flag set by 0207f774 */
    u8 unk_a9[3];
    void *unk_ac;    /* +0xac: 256-byte path buffer filled by 0207f774 */
    void *unk_b0;    /* +0xb0: current read pointer */
    u32 unk_b4;
    u32 unk_b8;      /* +0xb8: 0207f774 start argument */
    u32 unk_bc;      /* +0xbc: 0207f774 end argument */
} Unk0207f504;

extern void func_0207ae2c(void);
extern void func_0207ae30(void);
extern void func_0207d748(void *provider, s32 value);
extern void func_0207f528(Unk0207f504 *self, s32 value);
extern void func_02083a38(void *object, s32 value);

/* Defined later in address order; forward-declared for the wrappers above. */
void func_0207f774(Unk0207f504 *self, const char *source, u32 start, u32 end);
void func_020806bc(Unk0207f504 *self);

/** Apply a player state under the 0207ae2c/0207ae30 enter/leave pair, which
 * brackets the update so it is not observed half-done. */
void func_0207f504(Unk0207f504 *self, s32 value)
{
    func_0207ae2c();
    func_0207f528(self, value);
    func_0207ae30();
}

/** Forward the player object at +0x0c and the requested state to 02083a38,
 * which rewrites bit 3 of that object's +1 byte (see cri_02083954.c). */
void func_0207f528(Unk0207f504 *self, s32 value)
{
    func_02083a38(self->player, value);
}

/** Verified no-op: the target is a lone bx lr. The only call site (0207f5a8)
 * passes self and two output pointers, but the body reads no register. */
void func_0207f5e0(void *self, s32 *first, s32 *second)
{
    (void)self;
    (void)first;
    (void)second;
}

/** Verified no-op: the target is a lone bx lr, the twin of 0207f5e0 at the
 * matching call site (0207f5d4); no register is read. */
void func_0207f5e4(void *self, s32 *first, s32 *second)
{
    (void)self;
    (void)first;
    (void)second;
}

/** Store the state byte at +0x98 and, when a provider is attached, hand that
 * provider and the same state to 0207d748, which forwards to 0207a8d0. */
void func_0207f60c(Unk0207f504 *self, s32 value)
{
    self->unk_98 = value;
    if (self->provider != 0) func_0207d748(self->provider, value);
}

/** Configure the player through 0207f774 with the default range 0..0xfffff;
 * 0207f774 copies the source string into the record's 256-byte path buffer. */
void func_0207f80c(Unk0207f504 *self, const char *source)
{
    func_0207f774(self, source, 0, 0xfffff);
}

/** Verified no-op: the target is a lone bx lr. The dispatcher at 02080720
 * leaves self and the state byte in r0/r1, but the body reads neither, so no
 * parameter contract is established. */
void func_020805d4(void)
{
}

/** Run the 020806bc state dispatcher under the same enter/leave pair used by
 * 0207f504, so the dispatched state change is applied atomically. */
void func_020806a0(Unk0207f504 *self)
{
    func_0207ae2c();
    func_020806bc(self);
    func_0207ae30();
}

extern const char data_0214617c[];
extern const char data_021461fc[];
extern const char data_0214634c[];
extern s32 data_021734e4;
extern void func_0207c1e0(const char *message);
extern s32 func_02083a2c(void *object);
extern void func_0207f654(Unk0207f504 *self, const void *source, u32 arg);
extern void func_0207f850(Unk0207f504 *self, void *buffer, s32 size);
extern void func_0207ae14(void);
extern void func_0207ae20(void);
extern void func_0207efa0(void *self);
extern void func_0207f5e8(Unk0207f504 *self, s32 value);
extern char *func_0208d68c(char *destination, u32 size, const char *source);
extern void func_0207f900(Unk0207f504 *self, void *table, s32 index);
extern s32 func_0207d7a0(void *provider);
extern void func_0207f0c8(Unk0207f504 *self, s32 index, s16 value);
extern s32 func_020839b4(void *object);
extern s32 func_020839cc(void *object);
extern s32 func_0207dddc(void *object);
extern s32 func_0208d664(void *object);
extern s32 func_0207f020(Unk0207f504 *self);
extern void func_0207c9e8(void *provider);
extern void func_020804cc(Unk0207f504 *self);
extern void func_0207ffb4(Unk0207f504 *self);
extern void func_02080378(Unk0207f504 *self);

/** Report a missing record and return zero, otherwise query its player at +0x0c. */
s32 func_0207f55c(Unk0207f504 *self)
{
    if (self == 0) {
        func_0207c1e0(data_0214617c);
        return 0;
    }
    return func_02083a2c(self->player);
}

/** Preserve the player query result across the CRI leave call. */
s32 func_0207f538(Unk0207f504 *self)
{
    s32 result;
    func_0207ae2c();
    result = func_0207f55c(self);
    func_0207ae30();
    return result;
}

/** Invoke the first query hook inside the CRI pair. Retail leaves both outputs unchanged. */
void func_0207f588(Unk0207f504 *self, s32 *first, s32 *second)
{
    func_0207ae2c();
    func_0207f5e0(self, first, second);
    func_0207ae30();
}

/** Invoke the second query hook inside the CRI pair. Retail leaves both outputs unchanged. */
void func_0207f5b4(Unk0207f504 *self, s32 *first, s32 *second)
{
    func_0207ae2c();
    func_0207f5e4(self, first, second);
    func_0207ae30();
}

/** Bracket the state-byte update and optional provider notification together. */
void func_0207f5e8(Unk0207f504 *self, s32 value)
{
    func_0207ae2c();
    func_0207f60c(self, value);
    func_0207ae30();
}

/** Pass the source and its opaque argument through to 0207f654 inside the CRI pair. */
void func_0207f628(Unk0207f504 *self, const void *source, u32 arg)
{
    func_0207ae2c();
    func_0207f654(self, source, arg);
    func_0207ae30();
}

/** Bracket setup of the borrowed source path with the default range. */
void func_0207f7e8(Unk0207f504 *self, const char *source)
{
    func_0207ae2c();
    func_0207f80c(self, source);
    func_0207ae30();
}

/** Leave buffer and signed size validation to 0207f850 inside the CRI pair. */
void func_0207f824(Unk0207f504 *self, void *buffer, s32 size)
{
    func_0207ae2c();
    func_0207f850(self, buffer, size);
    func_0207ae30();
}

/** Bracket the table lookup at 0207f900 with the CRI enter/leave pair, keeping
 * the table pointer and index unchanged. */
void func_0207f8d4(Unk0207f504 *self, void *table, s32 index)
{
    func_0207ae2c();
    func_0207f900(self, table, index);
    func_0207ae30();
}

/** Bracket the source-path setup at 0207f774 with the CRI enter/leave pair. */
void func_0207f740(Unk0207f504 *self, const char *source, u32 start, u32 end)
{
    func_0207ae2c();
    func_0207f774(self, source, start, end);
    func_0207ae30();
}

/** Copy a path/source string into the record's 256-byte buffer at +0xac and
 * arm the record: store the read pointer at +0xb0, reset +0xb4, keep the two
 * caller range words at +0xb8/+0xbc, set the +0x01/+0xa8 flags and clear the
 * +0x02 stage. A null record or source reports data_021461fc instead. */
void func_0207f774(Unk0207f504 *self, const char *source, u32 start, u32 end)
{
    if (self == 0 || source == 0) {
        func_0207c1e0(data_021461fc);
        return;
    }
    func_0207efa0(self);
    func_0208d68c(self->unk_ac, 0x100, source);
    self->unk_b0 = self->unk_ac;
    self->unk_b4 = 0;
    self->unk_b8 = start;
    self->unk_bc = end;
    self->unk_01 = 1;
    self->unk_a8 = 1;
    self->unk_02 = 0;
    func_0207f5e8(self, 0);
}

/** Query the provider's channel format through 0207d7a0 and forward the two
 * record halfwords at +0x42/+0x44 to 0207f0c8; format 1 uses only the first. */
void func_0207fc5c(Unk0207f504 *self)
{
    if (func_0207d7a0(self->provider) == 1) {
        func_0207f0c8(self, 0, self->unk_42);
        return;
    }
    func_0207f0c8(self, 0, self->unk_42);
    func_0207f0c8(self, 1, self->unk_44);
}

/** Publish the player's stream query result in data_021734e4 and, unless the
 * player state is 2, move the dispatch state at +0x01 to 5. */
void func_020805a0(Unk0207f504 *self)
{
    data_021734e4 = func_020839b4(self->player);
    if (func_020839cc(self->player) != 2)
        self->unk_01 = 5;
}

/** Move the record to dispatch state 6 and mark +0x60 unavailable when the
 * +0x08 object is in state 4 or the +0x94 object is in state 3. */
void func_020805d8(Unk0207f504 *self)
{
    if (self->unk_08 != 0 && func_0207dddc(self->unk_08) == 4) {
        self->unk_60 = -1;
        self->unk_01 = 6;
    }
    if (self->unk_94 != 0 && func_0208d664(self->unk_94) == 3) {
        self->unk_60 = -1;
        self->unk_01 = 6;
    }
}

/** Advance the +0x02 stage: stages 0/1 release the +0x04 provider when the
 * +0x08 object reaches state 3, and stage 2 always releases it. */
void func_02080634(Unk0207f504 *self)
{
    if (self->unk_08 == 0) return;
    if (func_0207f020(self) == 0) return;
    switch (self->unk_02) {
    case 0:
    case 1:
        if (func_0207dddc(self->unk_08) == 3)
            func_0207c9e8(self->provider);
        break;
    case 2:
        func_0207c9e8(self->provider);
        break;
    case 3:
    case 4:
        break;
    }
}

/** Dispatch the record's +0x01 state to its handler, then run the stage and
 * completion checks. A null record reports data_0214634c. */
void func_020806bc(Unk0207f504 *self)
{
    if (self == 0) {
        func_0207c1e0(data_0214634c);
        return;
    }
    if (self->unk_01 == 3)
        func_020804cc(self);
    else if (self->unk_01 == 1)
        func_0207ffb4(self);
    else if (self->unk_01 == 2)
        func_02080378(self);
    else if (self->unk_01 == 4)
        func_020805a0(self);
    else if (self->unk_01 == 5)
        func_020805d4();
    func_02080634(self);
    func_020805d8(self);
}
