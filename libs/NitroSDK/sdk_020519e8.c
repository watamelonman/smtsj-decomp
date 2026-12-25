#include "types.h"
#include "libs/NitroSDK/sdk_020519e8.h"

/* Private layout for the opaque context declared in the header. The +0x48
 * member holds the pointer returned by func_020519e8. */
struct Unk0519e8Context {
    u8 pad_00[0x2c];
    u8 file_prefix[0x1c];
    void *unk_48;
    u8 pad_4c[0x28];
    u32 unk_74;
    u32 unk_78;
};

/* Private view of the FS global state block. Only the fields touched by this
 * translation unit are named: other members are covered by padding. The
 * +0x24 member is a 32-bit handle: func_02051ba4's only caller func_02117550,
 * and the same-block readers func_02052198/func_020523b8, compare it with
 * zero and never dereference it. The +0x44 member is a byte flag:
 * func_020524f0 stores it with strb and func_02052500 loads it with ldrb. */
typedef struct Unk0519e8State {
    u32 unk_00;
    u8 pad_04[0x0c];
    u64 unk_10;
    u8 pad_18[8];
    u32 unk_20;
    u32 unk_24;
    u16 unk_28;
    u16 unk_2a;
    u32 unk_2c;
    u8 pad_30[3];
    u8 unk_33;
    u8 unk_34;
    u8 pad_35[3];
    u32 unk_38;
    u32 unk_3c;
    u32 unk_40;
    u8 unk_44;
    u8 pad_45[3];
    u32 unk_48;
    u32 unk_4c;
} Unk0519e8State;

extern Unk0519e8State data_0215f03c;

/* A single word at data_021437dc, read by func_020523a8; callers compare the
 * result with 0 or 1 (func_02053e44 does `cmp r0, #1`). */
extern u32 data_021437dc;

/* Private view of the SDK block whose +0x0c member is read signed by
 * func_02052624; func_02052544 clears +0x0c..+0x11 individually with strb. */
typedef struct Unk0519e8Block {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    s8 unk_0c;
    s8 unk_0d;
    u8 unk_0e;
    u8 unk_0f;
    u8 unk_10;
    u8 unk_11;
} Unk0519e8Block;

extern Unk0519e8Block data_0215f48c;

/* Two-argument SDK path helper. func_0200bc70 reserves the same 0x48-byte
 * stack frame as func_0200ba88 and returns a success flag, matching the
 * prototype used by libs/unknown/lib_0205f1d8.c. */
extern int func_0200bc70(void *context, const char *path);

/* One-pointer SDK release helper: func_0200c754 forwards its argument to
 * func_0200c664, which walks the free list rooted at data_02155d44, and then
 * returns 1. */
extern int func_0200c754(void *block);

/* Reads the pointer-sized member at +0x48 of the supplied SDK context.
 * Evidence: 0x020519e8 is `ldr r0, [r0, #0x48]; bx lr`, and caller
 * func_0209d500 passes the result to func_02053000 (allocation release), so
 * the member is an owned pointer. */
void *func_020519e8(Unk0519e8Context *context)
{
    return context->unk_48;
}

/* Forwards both arguments to the SDK path helper func_0200bc70 and returns
 * its success flag. Evidence: 0x020519f0 is `ldr ip, [pc]; bx ip` with the
 * literal func_0200bc70, and func_0205ae60..func_0205db14 test the result as
 * a success flag. */
int func_020519f0(void *context, const char *path)
{
    return func_0200bc70(context, path);
}

/* Forwards the block pointer to the SDK release helper func_0200c754 and
 * returns 1 on completion. Evidence: 0x02051b0c is a tail call through the
 * literal func_0200c754; callers pass a pointer (func_0203477c passes
 * r5 + 0x3080, func_020e0168 passes r6 + 0x5c). */
int func_02051b0c(void *block)
{
    return func_0200c754(block);
}

/* Returns the 32-bit FS handle kept at +0x24 of the global state block.
 * Evidence: 0x02051ba4 loads data_0215f03c then `ldr r0, [r0, #0x24]`; its
 * only caller func_02117550 compares the result with zero, and it is never
 * dereferenced. */
u32 func_02051ba4(void)
{
    return data_0215f03c.unk_24;
}

/* Returns the status word stored at data_021437dc, which callers compare with
 * 1 (func_02053e44) or test for zero (CampStatus_Unk_0d6120). Evidence:
 * 0x020523a8 is `ldr r0, [pc]; ldr r0, [r0]; bx lr` through the literal
 * data_021437dc. */
u32 func_020523a8(void)
{
    return data_021437dc;
}

/* Stores one byte to the FS global state flag at +0x44. Evidence: 0x020524f0
 * is `ldr r1, [pc]; strb r0, [r1, #0x44]`, and func_02052198 calls it with 0
 * after func_02052500 reports the flag as 1. */
void func_020524f0(u8 value)
{
    data_0215f03c.unk_44 = value;
}

/* Returns the byte flag at +0x44 of the FS global state block. Evidence:
 * 0x02052500 is `ldr r0, [pc]; ldrb r0, [r0, #0x44]`, and func_02052198
 * compares the result with 1. */
u8 func_02052500(void)
{
    return data_0215f03c.unk_44;
}

/* Returns the signed byte at +0x0c of data_0215f48c. Evidence: 0x02052624 is
 * `ldr r0, [pc]; ldrsb r0, [r0, #0xc]`, and func_0203812c compares the result
 * with 31 using a signed `bge`. */
s8 func_02052624(void)
{
    return data_0215f48c.unk_0c;
}

/* Providers retain all shared state; these wrappers supply only defaults. */
extern void func_02052494(void);
extern void func_02052590(u32 mode, u8 delay, u8 step);
extern void func_020525e0(u32 mode, u8 delay, u8 step);
extern void func_0205264c(u32 operation, u32 mode, u8 value, u8 delay, u8 step);
extern void func_02003e58(volatile u16 *control, u32 planes, s32 brightness);

/* Normalizes the byte at global +0x34 to a boolean; evidence: LDRB/CMP
 * and conditional MOVs at 02051bb4. No state or ownership changes. */
int func_02051bb4(void)
{
    return data_0215f03c.unk_34 != 0;
}

/* Stores the caller's word at +0x40 then invokes the existing converter;
 * evidence: STR followed by tail call to 02052494 at 02052510. */
void func_02052510(u32 value)
{
    data_0215f03c.unk_40 = value;
    func_02052494();
}

/* Stores the word at +0x40 and sets the existing byte latch to one;
 * evidence: STR/MOV and tail call to 020524f0 at 02052528. */
void func_02052528(u32 value)
{
    data_0215f03c.unk_40 = value;
    func_020524f0(1);
}

/* Supplies delay zero and step three to 02052590; the original MOVs at
 * 0205257c establish both defaults, leaving the caller's mode unchanged. */
void func_0205257c(u32 mode)
{
    func_02052590(mode, 0, 3);
}

/* Supplies delay zero and step three to 020525e0; evidence: MOV r1,#0
 * and MOV r2,#3 before the tail call at 020525cc. */
void func_020525cc(u32 mode)
{
    func_020525e0(mode, 0, 3);
}

/* Forwards the three register arguments and supplies zero/three defaults;
 * evidence: r3=0 and stack argument=3 before BL 0205264c at 02052634. */
void func_02052634(u32 operation, u32 mode, u8 value)
{
    func_0205264c(operation, mode, value, 0, 3);
}

/* Returns the provider-owned word at block +4; evidence: LDR at 0205272c.
 * This is a value snapshot and transfers no storage. */
u32 func_02052728(void)
{
    return data_0215f48c.unk_04;
}

/* Applies half the signed byte at +0x0c to the main-engine blend register.
 * Evidence: 02052b2c loads 04000050, planes=1, and divides signed by two
 * before tail-calling the existing brightness provider 02003e58. */
void func_02052b2c(void)
{
    func_02003e58((volatile u16 *)0x04000050, 1, data_0215f48c.unk_0c / 2);
}

/* Existing providers retain their subsystem storage. */
extern void func_02054fb8(void);
extern void func_0205657c(void);
extern void func_02056e44(void);
extern void func_020583ac(void);
extern void func_02051bd0(void);
extern void func_02055058(void);
extern void func_02054c60(void);
extern void func_0205644c(void);
extern void func_02054058(void);
extern void func_020540cc(void);
extern void func_020540a0(void);
extern u64 func_02007550(void);
extern void func_02003ffc(void);
extern void func_02004068(void);
extern void func_02058090(void);
extern void func_02052bac(void);
extern void func_020572d8(void);
extern void func_02056688(void);

/* Runs the ordered teardown providers, clears global +0, and runs the final
 * provider only for zero mode; evidence: calls and CMP at 02051d4c. */
void func_02051d4c(u32 mode)
{
    func_02054fb8();
    func_0205657c();
    func_02056e44();
    func_020583ac();
    data_0215f03c.unk_00 = 0;
    func_02051bd0();
    if (mode == 0) func_02055058();
}

/* Clears display-enable bits 8..12 on both engines for zero mode before
 * calling the three providers; evidence: volatile register accesses at 02051eb4. */
void func_02051eb4(u32 mode)
{
    if (mode == 0) {
        *(volatile u32 *)0x04000000 &= ~0x1f00;
        *(volatile u32 *)0x04001000 &= ~0x1f00;
    }
    func_02054c60();
    func_0205644c();
    func_02054058();
}

/* Resets the provider-owned block, retaining default step three; evidence:
 * individual word/byte stores at 02052544, including STRB #3 to +15. */
void func_02052544(void)
{
    data_0215f48c.unk_00 = 0;
    data_0215f48c.unk_04 = 0;
    data_0215f48c.unk_08 = 0;
    data_0215f48c.unk_0c = 0;
    data_0215f48c.unk_0d = 0;
    data_0215f48c.unk_0e = 0;
    data_0215f48c.unk_0f = 3;
    data_0215f48c.unk_10 = 0;
    data_0215f48c.unk_11 = 0;
}

/* Starts operation one only while idle; evidence: +4 guard, +8 operation,
 * and byte stores at 02052590. The block remains provider-owned. */
void func_02052590(u32 mode, u8 delay, u8 step)
{
    if (data_0215f48c.unk_04 != 0) return;
    data_0215f48c.unk_08 = 1;
    data_0215f48c.unk_00 = mode;
    data_0215f48c.unk_04 = 1;
    data_0215f48c.unk_0d = 1;
    data_0215f48c.unk_10 = 0;
    data_0215f48c.unk_11 = 0;
    data_0215f48c.unk_0e = delay;
    data_0215f48c.unk_0f = step;
}

/* Starts operation two only while idle and byte +13 equals one; evidence:
 * conditional LDRSB/CMP and stores at 020525e0. No ownership changes. */
void func_020525e0(u32 mode, u8 delay, u8 step)
{
    if (data_0215f48c.unk_04 != 0 || data_0215f48c.unk_0d != 1) return;
    data_0215f48c.unk_08 = 2;
    data_0215f48c.unk_04 = 1;
    data_0215f48c.unk_00 = mode;
    data_0215f48c.unk_10 = 0;
    data_0215f48c.unk_11 = 0;
    data_0215f48c.unk_0e = delay;
    data_0215f48c.unk_0f = step;
}

/* Applies negated signed half-brightness to main-engine plane one; evidence:
 * LDRSB, signed division correction and RSB before 02003e58 at 02052afc. */
void func_02052afc(void)
{
    func_02003e58((volatile u16 *)0x04000050, 1, -(data_0215f48c.unk_0c / 2));
}

/* Dispatches brightness modes three/four while byte +13 is nonzero;
 * evidence: LDRSB and the two guarded calls at 020528a8. */
void func_020528a8(void)
{
    if (data_0215f48c.unk_0d == 0) return;
    if (data_0215f48c.unk_00 == 3) func_02052afc();
    else if (data_0215f48c.unk_00 == 4) func_02052b2c();
}

/* Snapshots the SDK tick pair at global +16 then updates providers in their
 * original order; evidence: r0/r1 stores and BL sequence at 02052158. */
void func_02052158(void)
{
    func_020540cc();
    func_020540a0();
    data_0215f03c.unk_10 = func_02007550();
    func_02003ffc();
    func_02004068();
    func_02058090();
    func_02052bac();
    func_020572d8();
    func_02056688();
    func_020528a8();
}

/* Provider contracts follow the original register arguments; all storage is borrowed. */
typedef struct Unk0519e8Pair { u32 first, second; } Unk0519e8Pair;
extern void func_0200c350(Unk0519e8Context *context);
extern void func_0200ba88(void *file);
extern void func_0200c230(Unk0519e8Pair *pair, Unk0519e8Context *context);
extern void func_0200bcf8(void *file, Unk0519e8Pair pair);
extern void func_020028a8(u32 engine, u32 value, u32 mode);
extern void func_02002910(u32 value);
extern void func_0205bb80(void);
extern void func_02057d94(void);
extern void func_02052bd4(u32 value);
extern void func_02004284(u16 color, u32 enable, u32 depth, u32 mask, u32 mode);
extern void func_02057e18(u8 value);
extern void func_02057fd8(void);
extern void func_02057dcc(s32 a, s32 b, s32 c, s32 d);
extern void func_02057b50(s32 x, s32 y, s32 width, s32 height, u32 mode);
extern void func_02057df8(void);
extern void func_02057e30(u32 value);
extern void func_02057524(u32 mode);
extern void func_02057534(void);
extern void func_020529dc(void *context);

/* Initializes the embedded file at +44 from the context's two-word locator;
 * evidence: provider calls and clears of +116/+120 at 020519fc. */
void func_020519fc(Unk0519e8Context *context)
{
    Unk0519e8Pair pair;
    func_0200c350(context);
    func_0200ba88(context->file_prefix);
    func_0200c230(&pair, context);
    func_0200bcf8(context->file_prefix, pair);
    context->unk_74 = 0;
    context->unk_78 = 0;
}

/* Chooses the display provider using engine and global +36; evidence:
 * conditional calls at 02051d88. Providers retain display state. */
void func_02051d88(u32 engine, u32 value)
{
    if (engine == 0) {
        if (data_0215f03c.unk_24 == 3) func_020028a8(1, value, 0);
        else func_020028a8(1, value, 1);
    } else func_02002910(value);
}

/* Resets shared words, halfwords and byte latches around ordered provider
 * calls; evidence: stores at 02051bd0. No storage is transferred. */
void func_02051bd0(void)
{
    data_0215f03c.unk_20 = 1;
    func_020572d8();
    data_0215f03c.unk_28 = 0;
    data_0215f03c.unk_2a = 0;
    data_0215f03c.unk_2c = 1;
    data_0215f03c.unk_33 = 0;
    data_0215f03c.unk_34 = 0;
    data_0215f03c.unk_38 = 0;
    data_0215f03c.unk_4c = 0;
    data_0215f03c.unk_48 = 0;
    func_0205bb80();
    func_02057d94();
    func_02052bac();
    func_02052bd4(0);
}

/* Packs the upper three color bytes into RGB555 for the existing provider;
 * evidence: shifts/masks and five call arguments at 02052494. */
void func_02052494(void)
{
    u32 color = data_0215f03c.unk_40;
    u8 green = color >> 16;
    u8 blue = color >> 8;
    u8 red = color >> 24;
    func_02004284((u16)(((u32)red >> 3) | (((u32)green >> 3) << 5) | (((u32)blue >> 3) << 10)), 1, 32767, 63, 1);
}

/* Draws the full 256x192 rectangle while signed intensity is nonzero;
 * evidence: dimensions and provider order at 02052970. */
void func_02052970(void *context)
{
    if (data_0215f48c.unk_0c == 0) return;
    func_02057e18((u8)data_0215f48c.unk_0c);
    func_02057fd8();
    func_02057dcc(255, 255, 255, 255);
    func_02057b50(0, 0, 256, 192, 22);
    func_02057df8();
    func_02057e30(0);
    func_02057e18(31);
}

/* Uses the alternate all-minus-one rectangle color; evidence: MVN and
 * otherwise identical provider sequence at 02052a90. Context is unused. */
void func_02052a90(void *context)
{
    if (data_0215f48c.unk_0c == 0) return;
    func_02057e18((u8)data_0215f48c.unk_0c);
    func_02057fd8();
    func_02057dcc(-1, -1, -1, -1);
    func_02057b50(0, 0, 256, 192, 22);
    func_02057df8();
    func_02057e30(0);
    func_02057e18(31);
}

/* Dispatches modes zero through two while the signed latch is nonzero,
 * then clears a negative latch; evidence: branches at 02052828. */
void func_02052828(void *context)
{
    if (data_0215f48c.unk_0d == 0) return;
    func_02057524(7);
    if (data_0215f48c.unk_00 == 0) func_02052970(context);
    else if (data_0215f48c.unk_00 == 1) func_020529dc(context);
    else if (data_0215f48c.unk_00 == 2) func_02052a90(context);
    func_02057534();
    if (data_0215f48c.unk_0d < 0) data_0215f48c.unk_0d = 0;
}

/* Advances a caller-owned signed value in [lower, upper), handling a crossed
 * bound by clamp (default), wrap-to-edge (1), or carry (2). Evidence: signed
 * comparisons and mode branches at 02051b18; returns one on crossing. */
int func_02051b18(s32 *value, s32 step, s32 lower, s32 upper, u32 mode)
{
    *value += step;
    if (*value < lower) {
        if (mode == 1) *value = upper - 1;
        else if (mode == 2) *value = upper - (lower - *value);
        else *value = lower;
        return 1;
    }
    if (*value >= upper) {
        if (mode == 1) *value = lower;
        else if (mode == 2) *value = lower + (*value - upper);
        else *value = upper - 1;
        return 1;
    }
    return 0;
}
