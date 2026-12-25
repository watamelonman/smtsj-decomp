/* CRI player-record helpers for the 0x0207f504 unit. The record is a
 * caller-owned work area; this file shows only the bytes these functions
 * touch. Everything is forwarded to existing CRI/SDK providers, so the
 * module boundary is unchanged. See docs/functions/libs-cri-cri-0207f504.md. */
#include "types.h"

/* Partial CRI player-record view. Offsets come from the loads/stores in this
 * translation unit; the remaining bytes stay opaque. */
typedef struct Unk0207f504 {
    u8 unk_00[4];
    void *provider;  /* +0x04: provider forwarded by 0207f60c when non-null */
    u8 unk_08[4];
    void *player;    /* +0x0c: player object forwarded by 0207f528 */
    u8 unk_10[0x88];
    u8 unk_98;       /* +0x98: state byte stored by 0207f60c */
} Unk0207f504;

extern void func_0207ae2c(void);
extern void func_0207ae30(void);
extern void func_0207d748(void *provider, s32 value);
extern void func_0207f528(Unk0207f504 *self, s32 value);
/* 0207f774 copies source into the 256-byte buffer pointed to by the word at
 * +0xac and stores its last two arguments at +0xb8/+0xbc (outside this view). */
extern void func_0207f774(void *self, const char *source, u32 start, u32 end);
extern void func_020806bc(void *self);
extern void func_02083a38(void *object, s32 value);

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
extern void func_0207c1e0(const char *message);
extern s32 func_02083a2c(void *object);
extern void func_0207f654(Unk0207f504 *self, const void *source, u32 arg);
extern void func_0207f850(Unk0207f504 *self, void *buffer, s32 size);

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
