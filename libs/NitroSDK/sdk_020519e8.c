#include "types.h"
#include "libs/NitroSDK/sdk_020519e8.h"

/* Private layout for the opaque context declared in the header. The +0x48
 * member holds the pointer returned by func_020519e8. */
struct Unk0519e8Context {
    u8 pad_00[0x48];
    void *unk_48;
};

/* Private view of the FS global state block. Only the fields touched by this
 * translation unit are named: other members are covered by padding. The
 * +0x24 member is a 32-bit handle: func_02051ba4's only caller func_02117550,
 * and the same-block readers func_02052198/func_020523b8, compare it with
 * zero and never dereference it. The +0x44 member is a byte flag:
 * func_020524f0 stores it with strb and func_02052500 loads it with ldrb. */
typedef struct Unk0519e8State {
    u8 pad_00[0x24];
    u32 unk_24;
    u8 pad_28[0x0c];
    u8 unk_34;
    u8 pad_35[0x0b];
    u32 unk_40;
    u8 unk_44;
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
