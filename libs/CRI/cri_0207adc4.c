#include "types.h"

/* Nesting counter at data_02172910 used by 0207adc4/0207adec. The counter is
 * reloaded after each store in the ROM, so it is modeled as volatile. */
typedef struct Unk0207adc4Nest {
    u8 pad_00[4];
    s32 unk_04;
    volatile s32 unk_08;
} Unk0207adc4Nest;

/* Pair of words cleared by 0207c180/0207c1b0 at data_02172920. */
typedef struct Unk0207adc4Pair {
    s32 unk_00;
    s32 unk_04;
} Unk0207adc4Pair;

/* Two callback/argument pairs read by 0207c734 at data_02172d88. The callback
 * at +0x00 takes the argument at +0x0c; the one at +0x08 takes +0x04. */
typedef struct Unk0207adc4Hooks {
    void (*unk_00)(void *arg);
    void *unk_04;
    void (*unk_08)(void *arg);
    void *unk_0c;
} Unk0207adc4Hooks;

extern Unk0207adc4Nest data_02172910;
extern Unk0207adc4Pair data_02172920;
extern u8 data_02172948[0x100]; /* size from the 0x100-byte clear */
extern Unk0207adc4Hooks data_02172d88;

extern void *func_020119c0(void *destination, s32 value, u32 size);
extern void func_020821e0(void);
extern void func_020821f0(void);
extern void func_0207c1e0(const char *message);
extern void func_0207c3e0(void);
extern void func_0207f308(void);
extern void func_0208d670(void);
void func_0207ae2c(void);
void func_0207ae30(void);
void func_0207c3cc(void);
void func_0207c720(void);
void func_0207c734(void);

/** Enter one nesting level; on the first entry the word at +0x04 is cleared. */
void func_0207adc4(void)
{
    data_02172910.unk_08++;
    if (data_02172910.unk_08 == 1) {
        data_02172910.unk_04 = 0;
    }
}

/** Leave one nesting level; when the count returns to zero +0x04 is cleared. */
void func_0207adec(void)
{
    data_02172910.unk_08--;
    if (data_02172910.unk_08 == 0) {
        data_02172910.unk_04 = 0;
    }
}

/** Enter the pair used around the work at 0207c3e4 via the CRI platform hook. */
void func_0207ae14(void)
{
    func_020821e0();
}

/** Leave through the companion platform hook on both paths at 0207c3f8 and 0207c408. */
void func_0207ae20(void)
{
    func_020821f0();
}

/** Opening hook before 0207c734 in 0207c720. The original returns immediately. */
void func_0207ae2c(void)
{
    return;
}

/** Closing hook after 0207c734 in 0207c720. The original returns immediately. */
void func_0207ae30(void)
{
    return;
}

/** Clear the 0x100-byte buffer at data_02172948 and both words at data_02172920. */
void func_0207c180(void)
{
    func_020119c0(data_02172948, 0, 0x100);
    data_02172920.unk_00 = 0;
    data_02172920.unk_04 = 0;
}

/** Second copy of 0207c180 with identical instructions and the same targets. */
void func_0207c1b0(void)
{
    func_020119c0(data_02172948, 0, 0x100);
    data_02172920.unk_00 = 0;
    data_02172920.unk_04 = 0;
}

/** Run 0207c3e0 between the empty hooks 0207ae2c and 0207ae30. */
void func_0207c3cc(void)
{
    func_0207ae2c();
    func_0207c3e0();
    func_0207ae30();
}

/** Callback referenced at 0207c620 forwards only the borrowed message in r1. */
void func_0207c4ac(void *context, const char *message)
{
    func_0207c1e0(message);
}

/** The separate callback at 0207c624 also discards the context and reports the message. */
void func_0207c4bc(void *context, const char *message)
{
    func_0207c1e0(message);
}

/** Adapt 0207c720 to the callback referenced at 0207c63c, always returning zero. */
int func_0207c4cc(void)
{
    func_0207c720();
    return 0;
}

/** Adapt 0207f308 to the callback referenced at 0207c630, always returning zero. */
int func_0207c4dc(void)
{
    func_0207f308();
    return 0;
}

/** Adapt 0207c3cc to a zero-returning callback shape like 0207c4cc. */
int func_0207c4ec(void)
{
    func_0207c3cc();
    return 0;
}

/** Run 0207c734 between the empty hooks 0207ae2c and 0207ae30. */
void func_0207c720(void)
{
    func_0207ae2c();
    func_0207c734();
    func_0207ae30();
}

/** Call the optional hook at +0x08 (with +0x04), then 0208d670, then the
 * optional hook at +0x00 (with +0x0c). Null hooks are skipped. */
void func_0207c734(void)
{
    if (data_02172d88.unk_08 != 0) {
        data_02172d88.unk_08(data_02172d88.unk_04);
    }
    func_0208d670();
    if (data_02172d88.unk_00 != 0) {
        data_02172d88.unk_00(data_02172d88.unk_0c);
    }
}
