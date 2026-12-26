#include "types.h"
#include "libs/NitroSDK/sdk_020519e8.h"

/* Private layout for the opaque context declared in the header. The +0x48
 * member holds the pointer returned by func_020519e8. */
struct Unk0519e8Context {
    u32 unk_00;
    u8 *unk_04;          /* destination buffer, read through by func_02051a44 */
    u8 pad_08[0x24];
    u8 file_prefix[0x0c];
    u32 unk_38;          /* file status word; bit 0 tested by func_02051a44 */
    u8 pad_3c[0x0c];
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
    s32 unk_04;
    u64 unk_08;
    u64 unk_10;
    u64 unk_18;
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
    s32 unk_3c;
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

/* Steps the signed intensity at +0x0c by the step byte at +0x0f. Operation
 * one rises and saturates at 32, operation two falls and saturates at zero
 * (also setting the +0x0d latch to -1); returns one once saturated. Evidence:
 * LDRSB/LDRB/ADD and SUB sequences and both clamps at 020528e4. */
int func_020528e4(u32 operation)
{
    if (operation == 1) {
        data_0215f48c.unk_0c += data_0215f48c.unk_0f;
        if (data_0215f48c.unk_0c <= 32) return 0;
        data_0215f48c.unk_0c = 32;
        return 1;
    } else if (operation == 2) {
        data_0215f48c.unk_0c -= data_0215f48c.unk_0f;
        if (data_0215f48c.unk_0c > 0) return 0;
        data_0215f48c.unk_0c = 0;
        data_0215f48c.unk_0d = -1;
        return 1;
    }
    return 0;
}

/* Draws a 256-wide rectangle whose height is seven times the signed
 * intensity, growing down from the top (zero context) or up from y=192
 * (nonzero context). Evidence: the RSB-by-seven and the two func_02057b50
 * argument sets at 020529dc. */
void func_020529dc(void *context)
{
    if (data_0215f48c.unk_0c == 0) return;
    func_02057e18((u8)data_0215f48c.unk_0c);
    func_02057fd8();
    func_02057dcc(255, 255, 255, 255);
    if (context == 0)
        func_02057b50(0, 0, 256, data_0215f48c.unk_0c * 7, 22);
    else
        func_02057b50(0, 192, 256, -data_0215f48c.unk_0c * 7, 22);
    func_02057df8();
    func_02057e30(0);
    func_02057e18(31);
}

extern void func_020035d8(void);
extern void func_020032fc(s32 lcdc);
extern void func_020033c4(s32 subobj);

/* Clears POWCNT bit 15, remaps VRAM banks, optionally starts display capture
 * (DISPCAPCNT 0x80320010) when global +0x2c is set, then configures the BG
 * modes and BG0/BG1 priorities. Evidence: the register literals 04000304,
 * 04000064, 04000000/08/0a and 04001000 at 020520a0. */
void func_020520a0(void)
{
    *(volatile u16 *)0x04000304 &= ~0x8000;
    func_020035d8();
    func_020033c4(8);
    func_020032fc(4);
    if (data_0215f03c.unk_2c != 0) {
        *(volatile u32 *)0x04000064 = 0x80320010;
        func_020028a8(10, 0, 1);
        *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | 0x300;
        *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 1;
        *(volatile u16 *)0x0400000a &= ~3;
    }
    func_02002910(5);
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | 0x1000;
}

extern void func_0200c1f4(Unk0519e8Context *context);
extern s32 func_0200bef4(void *file, void *buffer, s32 size);
extern s32 func_0200bdb0(void *file);
extern void func_0200c570(Unk0519e8Context *context);

/* Advances the context's load state machine at +0x74 by one step: start (0),
 * read `size` bytes at buffer+offset (1), wait while the file is busy (2),
 * finish (3); returns zero only in the done state (4). Evidence: the five-way
 * jump table and the func_0200bef4/func_0200bdb0 calls on +0x2c at 02051a44. */
int func_02051a44(Unk0519e8Context *context, s32 size)
{
    s32 read;
    switch (context->unk_74) {
    case 0:
        func_0200c1f4(context);
        context->unk_74 = 1;
        break;
    case 1:
        read = func_0200bef4(context->file_prefix, context->unk_04 + context->unk_78, size);
        if (read > 0) {
            context->unk_74 = 2;
        } else {
            context->unk_74 = 3;
            func_0200bdb0(context->file_prefix);
        }
        context->unk_78 += read;
        break;
    case 2:
        if (((context->unk_38 & 1) ? 1 : 0) == 0) context->unk_74 = 1;
        break;
    case 3:
        func_0200c570(context);
        context->unk_74 = 4;
        break;
    case 4:
        return 0;
    }
    return 1;
}

/* One 8-byte OAM shadow entry; the second word is also written as halfwords. */
typedef struct Unk0519e8Oam {
    u32 unk_00;
    union {
        u32 word;
        u16 half[2];
    } unk_04;
} Unk0519e8Oam;

/* 128 entries: the clear loop bound and the 1024-byte flush/load size. */
extern Unk0519e8Oam data_0215f08c[128];

extern void func_02006c94(const void *source, u32 size);
extern void func_02004864(const void *source, u32 offset, u32 size);

/* Enables sub-engine 2D bitmap OBJ mapping, clears the 128-entry OAM shadow
 * and tiles it with a 4x3 grid of 64x64 bitmap OBJs covering 256x192, then
 * flushes and loads it. Evidence: DISPCNT 04001000 bits 5/6, the 0xc0000c00
 * attribute literal, and the 1024-byte func_02006c94/func_02004864 calls. */
/* Borrowed view of the SDK block at data_0215f05c; only the +0x04 word,
 * tested against zero by func_02052738, is established here. */
typedef struct Unk0519e8Ticker {
    u32 unk_00;
    u32 unk_04;
} Unk0519e8Ticker;

extern Unk0519e8Ticker data_0215f05c;

extern u32 func_020035ec(void);
extern void func_0200331c(u32 flags);
extern void func_020032fc(s32 lcdc);
extern void func_020028a8(u32 engine, u32 value, u32 mode);
extern void func_02002910(u32 value);
extern void func_02003e58(volatile u16 *control, u32 planes, s32 brightness);
extern int func_020528e4(u32 operation);
extern void func_02051d4c(u32 mode);
extern void func_02051d88(u32 engine, u32 value);
extern void func_02003ef0(void);
extern void func_02052510(u32 value);
extern void func_020572c0(void);
extern void func_02057408(void);
extern void Unk05b540_Clear(void);
extern void Unk05ae50_Reset(void);
extern void func_02059804(void);
extern void func_02057d94(void);
extern void func_02003ffc(void);
extern void func_02004068(void);
extern void func_02052544(void);
extern void func_020a4e48(s32 defer_write);
extern void func_02059cd8(u32 first, u32 second, u32 third);
extern void func_02059ce8(u32 value_08, u32 value_04);
extern void func_02052b7c(u32 first, u32 second);
extern void func_02059d04(void);
extern void func_020580ec(int enable);
extern u8 func_02052500(void);
extern void func_02052494(void);
extern void func_020524f0(u8 value);
extern void func_02052828(void *context);
extern void func_02052738(void);
extern void func_020566d4(void);
extern u64 func_02007550(void);

/* Resets the display/3D state: ordered teardown, zero-mode display
 * provider resets, clears 04000540 and the 04000580 viewport, adjusts
 * DISP3DCNT bits 3..5, clears global +0x00/+0x04/+0x20/+0x3c and reinitialises
 * the dependent providers. Evidence: call order and literals at 02051c2c. */
void func_02051c2c(u32 mode)
{
    func_02051d4c(mode);
    if (mode == 0) {
        func_02051d88(0, 0);
        func_02051d88(1, 0);
    }
    if (mode == 0) func_02003ef0();
    *(volatile u32 *)0x04000540 = 0;
    func_02052510(0);
    *(volatile u32 *)0x04000580 = 0xbfff0000;
    func_020572c0();
    func_02057408();
    *(volatile u16 *)0x04000060 = (u16)((*(volatile u16 *)0x04000060 & ~0x3000) | 8);
    *(volatile u16 *)0x04000060 = (u16)(*(volatile u16 *)0x04000060 & (u16)~(0x3000 | 0x10));
    *(volatile u16 *)0x04000060 = (u16)(*(volatile u16 *)0x04000060 & (u16)~(0x3000 | 0x20));
    Unk05b540_Clear();
    Unk05ae50_Reset();
    func_02059804();
    func_02057d94();
    data_0215f03c.unk_3c = 0;
    data_0215f03c.unk_00 = 0;
    data_0215f03c.unk_04 = 0;
    data_0215f03c.unk_20 = 0;
    func_02003ffc();
    func_02004068();
    func_02052544();
    func_020a4e48(mode);
    func_02059cd8(9, 16, 14);
    func_02059ce8(16, 16);
    func_02052b7c(-500, 10);
    func_02059d04();
    func_020580ec(1);
}

void func_02051ef0(void)
{
    s32 x;
    s32 y;
    s32 i = 0;
    s32 j;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x60) | 0x20;
    for (j = 0; j < 128; j++) {
        data_0215f08c[j].unk_00 = 0;
        data_0215f08c[j].unk_04.word = 0;
    }
    for (y = 0; y < 192; y += 64) {
        for (x = 0; x < 256; x += 64, i++) {
            data_0215f08c[i].unk_00 = ((y & 0xff) | 0xc0000c00) | ((x & 0x1ff) << 16);
            data_0215f08c[i].unk_04.half[0] = ((x >> 3) + ((y >> 3) << 5)) | 0xf000;
        }
    }
    func_02006c94(data_0215f08c, 1024);
    func_02004864(data_0215f08c, 0, 1024);
}

/* Starts a fade-style operation: stores operation, mode, value, delay and
 * step, derives the running flag (+4) and latch (+0x0d) from whether value is
 * already at its target, then applies the brightness mode immediately.
 * Evidence: stores and the 31/zero comparisons at 0205264c. */
void func_0205264c(u32 operation, u32 mode, u8 value, u8 delay, u8 step)
{
    data_0215f48c.unk_08 = operation;
    data_0215f48c.unk_00 = mode;
    data_0215f48c.unk_0c = value;
    data_0215f48c.unk_0f = step;
    data_0215f48c.unk_0e = delay;
    if (operation == 1) {
        if (value >= 31) {
            data_0215f48c.unk_04 = 0;
            data_0215f48c.unk_0d = 1;
        } else {
            data_0215f48c.unk_04 = 1;
            data_0215f48c.unk_0d = 1;
        }
    } else if (operation == 2) {
        if (value == 0) {
            data_0215f48c.unk_04 = 0;
            data_0215f48c.unk_0d = -1;
        } else {
            data_0215f48c.unk_04 = 1;
            data_0215f48c.unk_0d = 1;
        }
    } else if (operation == 0) {
        data_0215f48c.unk_04 = 0;
        data_0215f48c.unk_0d = -1;
        data_0215f48c.unk_0c = 0;
    }
    data_0215f48c.unk_10 = 0;
    data_0215f48c.unk_11 = 0;
    if (data_0215f48c.unk_00 == 3) func_02052afc();
    else if (data_0215f48c.unk_00 == 4) func_02052b2c();
}

extern void func_02058258(const char *name);
extern void func_02054a80(void);

/* Selects display mode 0..3: applies the named VRAM resource (modes 0-2),
 * sets the data_021437dc selector and POWCNT bit 15 per mode, records the
 * mode at global +0x24 and refreshes both engines via func_02051d88.
 * Evidence: branches, POWCNT 04000304 accesses and the str to +0x24 at 02051dd0. */
void func_02051dd0(u32 mode, const char *name)
{
    if (mode == 0) {
        func_02058258(name);
        func_02051ef0();
        data_021437dc = 1;
    } else if (mode == 1) {
        func_02058258(name);
        data_021437dc = 0;
        *(volatile u16 *)0x04000304 |= 0x8000;
        func_02054a80();
    } else if (mode == 2) {
        func_02058258(name);
        data_021437dc = 0;
        *(volatile u16 *)0x04000304 &= ~0x8000;
        func_02054a80();
    } else if (mode == 3) {
        data_021437dc = 0;
        *(volatile u16 *)0x04000304 &= ~0x8000;
    }
    data_0215f03c.unk_24 = mode;
    func_02051d88(0, 0);
    func_02051d88(1, 0);
}

extern void func_02007ac8(u32 cycles);
extern void func_02051fb8(void);
extern void func_02055d2c(void);
extern void func_020565c4(void);
extern void func_0205b154(void);
extern void func_02056e10(void);

/* Consume a pending display switch while GX is idle and advance the frame
 * counters. GXSTAT bit 27 and the two VCOUNT reads at 020523b8 establish
 * the busy guard and the scanline window for the optional update. */
/* Sets POWCNT bit 15, remaps VRAM banks, optionally starts display capture
 * (DISPCAPCNT 0x80330010) when global +0x2c is set, then configures the BG
 * modes and the sub-engine BG2 control. Mirror of func_020520a0; evidence:
 * register literals 04000304, 04000064, 04000000/08/0a and 04001000/0c. */
void func_02051fb8(void)
{
    *(volatile u16 *)0x04000304 |= 0x8000;
    func_020035ec();
    func_0200331c(4);
    func_020032fc(8);
    if (data_0215f03c.unk_2c != 0) {
        *(volatile u32 *)0x04000064 = 0x80330010;
        func_020028a8(14, 0, 1);
        *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | 0x300;
        *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 1;
        *(volatile u16 *)0x0400000a &= ~3;
    }
    func_02002910(5);
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | 0x400;
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & 0x43) | 0x84 | 0x4000;
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & ~3) | 1;
    *(volatile u16 *)0x0400100c &= ~0x40;
}

/* Advances the half-rate counter at global +0x3c (wrapping at 512) when
 * the +0x04 frame count reaches two. */
static inline void func_02052198_Step(void)
{
    if (data_0215f03c.unk_04 >= 2) {
        data_0215f03c.unk_3c++;
        data_0215f03c.unk_04 = 0;
    }
    if (data_0215f03c.unk_3c >= 512) data_0215f03c.unk_3c = 0;
}

/* Per-frame update: applies a pending colour conversion, steps the counter
 * for display mode +0x24 (0..3), runs the brightness stepper, swaps the 3D
 * buffers with IME masked, then advances the frame counters and stores the
 * tick snapshot and the delta since +0x10. Evidence: IME 04000208,
 * 04000540/04000060 stores and the u64 subtract at 02052198. */
void func_02052198(void)
{
    u16 ime;

    if (func_02052500() == 1) {
        func_02052494();
        func_020524f0(0);
    }
    if (data_0215f03c.unk_24 == 0) {
        if (data_0215f03c.unk_2c != 0) func_02052198_Step();
        if (data_021437dc != 0) {
            func_02052828((void *)1);
        } else {
            func_02052828((void *)0);
        }
        func_02052738();
    } else if (data_0215f03c.unk_24 == 1) {
        func_02052198_Step();
        func_02052828((void *)0);
        func_02052738();
    } else if (data_0215f03c.unk_24 == 2) {
        func_02052198_Step();
        func_02052828((void *)1);
        func_02052738();
    } else if (data_0215f03c.unk_24 == 3) {
        func_02052198_Step();
        func_02052738();
    }
    ime = *(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = 0;
    *(volatile u32 *)0x04000540 = 1;
    if (*(volatile u16 *)0x04000060 & 0x1000) *(volatile u16 *)0x04000060 |= 0x1000;
    data_0215f03c.unk_33 = 1;
    func_020566d4();
    *(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = ime;
    data_0215f03c.unk_04++;
    data_0215f03c.unk_38++;
    data_0215f03c.unk_08 = func_02007550();
    data_0215f03c.unk_18 = data_0215f03c.unk_08 - data_0215f03c.unk_10;
}

void func_020523b8(void)
{
    func_02007ac8(800);
    if (!data_0215f03c.unk_24 && !(*(volatile u32 *)0x04000600 & 0x08000000) &&
        data_0215f03c.unk_33) {
        if (data_021437dc) {
            func_020520a0();
        } else {
            func_02051fb8();
        }
        /* The request byte and selector are separate globals. Compare against
         * the zero written to the request to toggle the selector. */
        Unk0519e8State *restrict state = &data_0215f03c;
        data_021437dc = (data_021437dc == (state->unk_33 = 0));
    }
    func_02055d2c();
    func_020565c4();
    data_0215f03c.unk_48++;
    data_0215f03c.unk_4c = 0;
    if (!data_0215f03c.unk_20) {
        if ((s32)*(volatile u16 *)0x04000006 >= 191 && (s32)*(volatile u16 *)0x04000006 <= 213) {
            func_0205b154();
        }
        func_02056e10();
    }
}

/* Brightness stepper: while operation +4 is active, waits +0x0e frames,
 * then for modes 0..2 clears main brightness when +0x0c reaches the step or
 * 32 - step, polls func_020528e4 with the operation, and on completion
 * either toggles the +0x11 latch or stops (stopping at once when display
 * mode data_0215f05c+4 is set). Evidence: jump table and stores at 02052738. */
void func_02052738(void)
{
    if (data_0215f48c.unk_04 != 1) return;
    if (data_0215f48c.unk_10 >= data_0215f48c.unk_0e) {
    switch (data_0215f48c.unk_00) {
    case 0:
    case 1:
    case 2:
        if (data_0215f48c.unk_0c == data_0215f48c.unk_0f ||
            data_0215f48c.unk_0c == 32 - data_0215f48c.unk_0f) {
            func_02003e58((volatile u16 *)0x04000050, 1, 0);
        }
    case 3:
    case 4:
        if (func_020528e4(data_0215f48c.unk_08) == 1) {
            if (data_0215f05c.unk_04 == 0) {
                if (data_0215f48c.unk_11 == 0) {
                    data_0215f48c.unk_11 = 1;
                } else {
                    data_0215f48c.unk_11 = 0;
                    data_0215f48c.unk_04 = 0;
                }
            } else {
                data_0215f48c.unk_04 = 0;
            }
        }
        break;
    }
    data_0215f48c.unk_10 = 0;
    } else {
        data_0215f48c.unk_10++;
    }
}
