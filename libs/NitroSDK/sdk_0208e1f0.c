#include "libs/NitroSDK/sdk_0208e1f0.h"

extern void *func_02052fe0(u32 size);
extern void func_02053000(void *allocation);
extern void func_0208dcb0(void);
extern void func_0208e9cc(u32 arg0, u32 arg1, u32 arg2);
extern void func_02051d4c(u32 mode);
extern void func_0208ef28(void);
extern u32 func_0208fa54(Sdk0208e1f0Work *work);
extern void func_0208f8d4(Sdk0208e1f0Work *work);
extern void func_0201fb2c(void *block);

/** Returns the address of the module work area. Evidence: the literal pool
 *  word data_02175ce8 loaded into r0 at 0208e1f0..0208e1f8; every function in
 *  the unit obtains the shared state through this accessor. The BSS singleton
 *  itself is owned by the original image's gap filler (`_dsd_gap@main_3.o`),
 *  so this unit references it through the extern declaration in the header
 *  instead of allocating storage here (See DEC-544). */
Sdk0208e1f0Work *func_0208e1f0(void)
{
    return &data_02175ce8;
}

/** Forwarding thunk to the NitroSDK heap allocator. Evidence: the tail branch
 *  through the literal func_02052fe0 at 0208f008..0208f010, whose callers pass
 *  a byte count in r0 (`lsl r0, r0, #2` before the call at 0208f580). */
void *func_0208f008(u32 size)
{
    return func_02052fe0(size);
}

/** Forwarding thunk to the NitroSDK heap release. Evidence: the tail branch
 *  through the literal func_02053000 at 0208f014..0208f01c, called with a
 *  pointer in r0 (the work's +0x34 allocation at 0208f910). */
void func_0208f014(void *allocation)
{
    func_02053000(allocation);
}

/** Forwarding thunk to the CRI sound subsystem teardown. Evidence: the tail
 *  branch through the literal func_0208dcb0 at 0208f038..0208f040; its caller
 *  passes no arguments (0208f038 follows a plain `bl` in unit_02111400). */
void func_0208f038(void)
{
    func_0208dcb0();
}

/** Empty function. Evidence: the original body is a single `bx lr` at
 *  0208f2b4..0208f2b8, so the callers rely only on its side-effect-free
 *  presence in an operation table. */
void func_0208f2b4(void)
{
}

/** Returns the word at +0x20 of the work area. Evidence: `ldr r0, [r0, #0x20]`
 *  at 0208fa3c; the value is compared with zero and used as the divisor of
 *  0x00ffb0ff by func_0208e1fc, so it is an unsigned word. */
u32 func_0208fa3c(Sdk0208e1f0Work *work)
{
    return work->unk_20;
}

/** Returns the halfword count at +0x1e of the work area. Evidence: the
 *  `ldrh r0, [r0, #0x1e]` at 0208fa44; func_0208f328 uses the same halfword as
 *  the loop bound and entry-count multiplier. */
u16 func_0208fa44(Sdk0208e1f0Work *work)
{
    return work->unk_1e;
}

/** Returns the word at +0x18 of the work area. Evidence: the
 *  `ldr r0, [r0, #0x18]` at 0208fa4c; func_0208f1b8 forwards it unchanged to
 *  callers that treat the result as a state word. */
u32 func_0208fa4c(Sdk0208e1f0Work *work)
{
    return work->unk_18;
}

/** Forward the three words supplied at 0211151c..02111528 to func_0208e9cc. */
void func_0208f044(u32 arg0, u32 arg1, u32 arg2)
{
    func_0208e9cc(arg0, arg1, arg2);
}

/** Release through func_02090024 and return the saved address in r4, no longer valid for access. */
void *func_0208f154(void *block)
{
    func_02090024(block);
    return block;
}

/** Release through func_0201fb2c and return the saved address in r4, no longer valid for access. */
void *func_0208f2b8(void *block)
{
    func_0201fb2c(block);
    return block;
}

/** Request size bytes through the func_0208f008 tail target. */
void *func_0208f2cc(u32 size)
{
    return func_0208f008(size);
}

/** Return the allocation to the func_0208f014 tail target. */
void func_0208f2d8(void *block)
{
    func_0208f014(block);
}

/** Request size bytes through the func_0208f008 tail target. */
void *func_02090018(u32 size)
{
    return func_0208f008(size);
}

/** Return the allocation to the func_0208f014 tail target. */
void func_02090024(void *block)
{
    func_0208f014(block);
}

/** Read the word at +0x88 selected by the provider index at +0x90 (0 or 1). */
u32 func_0208fe58(const Sdk0208e1f0Slots *record)
{
    return record->slots[record->index];
}

/** Select VRAM bank B only when the singleton word at +0x54 equals one, otherwise bank A. */
void *func_0208e554(void)
{
    return func_0208e1f0()->unk_54 == 1 ? (void *)0x06820000 : (void *)0x06800000;
}

/** Set mode zero before CRI teardown and the final call to func_0208ef28. */
void func_0208f020(void)
{
    func_02051d4c(0);
    func_0208dcb0();
    func_0208ef28();
}

/** Return zero for null, otherwise read the +0x20 word through func_0208fa3c. */
u32 func_0208f188(Sdk0208e1f0Work *work)
{
    if (!work) {
        return 0;
    }
    return func_0208fa3c(work);
}

/** Return zero for null, otherwise read the +0x1e count through func_0208fa44. */
u16 func_0208f1a0(Sdk0208e1f0Work *work)
{
    if (!work) {
        return 0;
    }
    return func_0208fa44(work);
}

/** Return zero for null, otherwise read the +0x18 word through func_0208fa4c. */
u32 func_0208f1b8(Sdk0208e1f0Work *work)
{
    if (!work) {
        return 0;
    }
    return func_0208fa4c(work);
}

/** Return zero for null, otherwise read the value selected from +0x20 and +0x28 through func_0208fa54. */
u32 func_0208f1d0(Sdk0208e1f0Work *work)
{
    if (!work) {
        return 0;
    }
    return func_0208fa54(work);
}

/** Return zero for null, otherwise read the indexed slot through func_0208fe58. */
u32 func_0208f278(const Sdk0208e1f0Slots *record)
{
    if (!record) {
        return 0;
    }
    return func_0208fe58(record);
}

/** Return the original work address saved in r4 across cleanup by func_0208f8d4. */
Sdk0208e1f0Work *func_0208f314(Sdk0208e1f0Work *work)
{
    func_0208f8d4(work);
    return work;
}
