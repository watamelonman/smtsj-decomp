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
    void (*unk_00)(void *context, const char *message);
    void *unk_04;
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
extern char data_02172948[0x100]; /* size from the 0x100-byte clear */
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

/** Search aligned halfwords for the byte-swapped 0x8000 marker.
 * Return its byte offset through offset, or clear it and return -1 on failure. */
s32 func_0207af80(const u8 *data, s32 size, s16 *offset)
{
    s32 found = 0x7fffffff;
    for (s32 i = 0; i < size - 1; i += 2) {
        if (*(const u16 *)(data + i) == 0x80) {
            found = i < found ? i : found;
            break;
        }
    }
    if (found != 0x7fffffff) {
        *offset = found;
        return 0;
    }
    *offset = 0;
    return -1;
}

/* Both header readers interpret the swapped length as signed. */
static inline s16 swapHeaderWord(s32 word)
{
    return ((word >> 8) & 0xff) | (((u32)word << 8) & 0xff00);
}

/** Read bytes 18 and 19 from an aligned 0x8000 header.
 * Return -1 for short data and -2 for a different marker. */
s32 func_0207b160(const u8 *data, s32 size, u8 *first, u8 *second)
{
    if (size < 20)
        return -1;
    if ((u16)swapHeaderWord(*(const u16 *)data) != 0x8000)
        return -2;
    if (swapHeaderWord(*(const s16 *)(data + 2)) < 16)
        return -1;
    *first = data[18];
    *second = data[19];
    return 0;
}

/** Include the four-byte prefix in the length of an aligned 0x8001 header.
 * Return -1 for short data and -2 for a different marker. */
s32 func_0207b70c(const u8 *data, s32 size, s16 *length)
{
    if (size < 16)
        return -1;
    if ((u16)swapHeaderWord(*(const u16 *)data) != 0x8001)
        return -2;
    *length = swapHeaderWord(*(const s16 *)(data + 2));
    *length += 4;
    return 0;
}

extern const char data_02145d78[], data_02145d80[], data_02145d88[];
extern void func_02082220(const char *format, ...);
extern char *func_0208d69c(char *destination, u32 size, const char *source, u32 count);
extern char *func_0208d6c0(char *destination, u32 size, const char *source, u32 count);
extern u32 func_02015118(const char *text);
extern void func_0207c2b4(s32 value, char *buffer, s32 size);

/** Deliver the shared copy to the registered callback before reporting it.
 * A null input reports a fixed diagnostic directly. */
void func_0207c1e0(const char *message)
{
    if (!message) {
        func_02082220(data_02145d78);
        return;
    }
    func_0208d69c(data_02172948, 256, message, 255);
    if (data_02172920.unk_00)
        data_02172920.unk_00(data_02172920.unk_04, data_02172948);
    func_02082220(data_02172948);
}

/** Join two borrowed message parts for the callback and reporter.
 * Either null input bypasses the callback. */
void func_0207c23c(const char *first, const char *second)
{
    if (!first || !second) {
        func_02082220(data_02145d80);
        return;
    }
    func_0208d69c(data_02172948, 256, first, 255);
    func_0208d6c0(data_02172948, 256, second, 255);
    if (data_02172920.unk_00)
        data_02172920.unk_00(data_02172920.unk_04, data_02172948);
    func_02082220(data_02172948);
}

/** Format two decimal values with a separator in the caller's buffer.
 * The original uses a fixed four-byte budget for the final conversion. */
void func_0207c360(s32 first, s32 second, char *buffer, s32 size)
{
    func_0207c2b4(first, buffer, size);
    func_0208d6c0(buffer, size, data_02145d88, size - func_02015118(buffer) - 1);
    func_0207c2b4(second, buffer + func_02015118(buffer), 4 - func_02015118(buffer));
}

/* The release path reloads the count after decrementing it. */
typedef struct Unk0207adc4State {
    u8 pad_00[12];
    volatile s32 count;
} Unk0207adc4State;

extern Unk0207adc4State data_02172d98;
extern u32 data_02172dac[180];
extern void func_0207a0dc(void);

/** Initialize and clear the shared 720-byte area on the first acquisition. */
void func_0207c774(void)
{
    if (!data_02172d98.count) {
        func_0207a0dc();
        __builtin__clear(data_02172dac, sizeof(data_02172dac));
    }
    data_02172d98.count++;
}

/** Clear the shared area when the last reference is released. */
void func_0207c7d4(void)
{
    data_02172d98.count--;
    if (!data_02172d98.count)
        __builtin__clear(data_02172dac, sizeof(data_02172dac));
}
