#include "types.h"

/* CRI/ADX unit 02079238. No matching public source was found in the pret or
 * zeldaret trees; the bodies below come from the delinked ARM instructions and
 * relocations. The neighbouring CRI units identify the provider: this unit
 * configures the ADX work area consumed by func_0208dad8 in
 * libs/CRI/cri_0208d8e8.c and updates the CRI mixer state read by
 * libs/NitroSDK/sdk_0208dc78.c. */

/* State byte at data_02172320. func_02079388 sets it to 1 after registering
 * the work area, func_02079530 decrements it and func_020795b8 only performs
 * its update while it is nonzero (020795b8: `ldrb`/`cmp #0`/`popeq`). */
extern u8 data_02172320;

/* CRI context block at data_02172324. func_02079388 writes the work-area
 * words at +424/+428/+436/+440 and installs a callback at +508; func_02079530
 * invokes the callbacks at +428/+432/+436 with the words at +440/+436/+432 as
 * their argument. The prefix exposes only the signed guard byte, work slot
 * and callbacks used here; the remaining context storage stays opaque. */
typedef struct Cri02079238Context {
    s8 unk_000;
    u8 pad_001[0x1a3];
    void *unk_1a4;
    u32 unk_1a8;
    void (*unk_1ac)(void *argument);
    u8 pad_1b0[0x4c];
    void (*unk_1fc)(void *argument);
} Cri02079238Context;

extern Cri02079238Context data_02172324;

/* Resource embedded at offset 0x1c of the object passed to func_02079d90.
 * func_0200bdb0 stores at +8/+0xc/+0x10 of the pointer it receives, which is
 * exactly object + 0x1c, and func_02079d90 tests the word at object +0x28
 * (this record's +0xc) for bit 4. */
typedef struct Cri02079238Resource {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c; /* flags; bit 4 asks func_02079d90 to release the resource */
    u32 unk_10;
} Cri02079238Resource;

/* Host object of the resource above. The original only observes the embedded
 * record; the leading 0x1c bytes belong to the surrounding CRI channel. */
typedef struct Cri02079238Object {
    u8 pad_000[0x1c];
    Cri02079238Resource unk_01c;
} Cri02079238Object;

extern void func_02079388(void *work, u32 length, u8 *buffer, s32 callback, s32 flag);
extern void func_0200bdb0(Cri02079238Resource *resource);
extern s32 func_020832ac(void);

/** Default callback installed by func_02079388 when the caller supplies no
 * callback: it does nothing (`bx lr`, 02079dd4). */
void func_02079dd4(void)
{
}

/** Returns 6 (`mov r0,#6; bx lr`, 02079350). func_02079300 compares its
 * argument against this value before its size arithmetic, so 6 is a codec
 * size class; no further meaning is established, hence the neutral name. */
s32 func_02079350(void)
{
    return 6;
}

/** Returns 16 (`mov r0,#16; bx lr`, 02079358). This is the other fixed size
 * class of the same codec; no caller establishes a more specific meaning, so
 * the symbol name stays neutral. */
s32 func_02079358(void)
{
    return 16;
}

/** Registers a work area in the non-interleaved (flag 0) mode: forwards the
 * work pointer, byte length, buffer and callback unchanged as the first four
 * arguments of func_02079388 and passes zero as its mode word (02079360:
 * `mov ip,#0; str ip,[sp]; bl func_02079388`). See DEC-037 for the fourth
 * argument word. */
void func_02079360(void *work, u32 length, u8 *buffer, s32 callback)
{
    func_02079388(work, length, buffer, callback, 0);
}

/** Interleaved-mode twin of func_02079360: same forwarding, but the mode word
 * handed to func_02079388 is one (`mov ip,#1; str ip,[sp]`, 02079374). */
void func_02079374(void *work, u32 length, u8 *buffer, s32 callback)
{
    func_02079388(work, length, buffer, callback, 1);
}

/** Runs the sound-system register update only after the CRI work area has
 * been registered. data_02172320 is the registration flag written by
 * func_02079388; when it is zero the function returns immediately
 * (020795b8: `ldrb`/`cmp #0`/`popeq`), otherwise it calls func_020832ac. */
void func_020795b8(void)
{
    if (data_02172320 != 0)
        func_020832ac();
}

/** Forwards the second incoming word to the callback installed at
 * data_02172324 + 0x1fc. The original moves r1 to r0 before the indirect call
 * (`mov r0,r1; ldr r1,[r2,#508]; blx r1`), so the first incoming word is
 * ignored; func_02079388 installs the callback slot. */
void func_02079db8(void *unused, void *value)
{
    data_02172324.unk_1fc(value);
}

/** Reinitialises the embedded resource when its flag word has bit 4 set. The
 * original materialises the bit test as a 0/1 word (`tst r1,#16; movne;
 * moveq; cmp`), so the test is kept in a separate variable; a clear bit
 * returns without touching the resource. The pointer passed on is object +
 * 0x1c (`add r0,r0,#28`), the record func_0200bdb0 reinitialises
 * (02079d90..02079db8). */
void func_02079d90(Cri02079238Object *self)
{
    u32 release = (self->unk_01c.unk_0c & 0x10) != 0;

    if (release == 0)
        return;
    func_0200bdb0(&self->unk_01c);
}

/** Borrowed channel prefix; only the two setup words are observed here. */
typedef struct Cri02079238Channel {
    u8 pad_000[0x48];
    s32 unk_048;
    u8 pad_04c[8];
    s32 unk_054;
} Cri02079238Channel;

/** Caller-owned five-word request consumed synchronously by the provider. */
typedef struct Cri02079238Request {
    s32 unk_000;
    s32 unk_004;
    s32 unk_008;
    s32 unk_00c;
    s32 unk_010;
} Cri02079238Request;

/** Borrowed release dispatch table; the second slot releases a work pointer. */
typedef struct Cri02079238Dispatch {
    void (*unk_000)(void);
    void (*unk_004)(void *work);
} Cri02079238Dispatch;

extern Cri02079238Channel *ImageObj_Unk_0778e8(s32 index);
extern void func_02077f8c(Cri02079238Channel *channel, u32 value);
extern void func_02079670(Cri02079238Request *request);
extern void func_0208325c(void);
extern void func_02083898(s32 value);
extern void *func_0208d94c(void);
extern void func_0208d938(void);
extern s32 func_02013c3c(char *buffer, const char *format, ...);
extern char data_021724e0[];
extern const char data_02145cbc[];
extern Cri02079238Dispatch data_021724cc;

/** Maps mode indices 0..3 to provider values 2,4,8,6; other values pass
 * through unchanged, as established by the original jump table. */
void func_020792bc(Cri02079238Channel *channel, u32 mode)
{
    switch (mode) {
    case 0: mode = 2; break;
    case 1: mode = 4; break;
    case 2: mode = 8; break;
    case 3: mode = 6; break;
    }
    func_02077f8c(channel, mode);
}

/** Looks up a borrowed channel, sets +0x48/+0x54 to 1/-1 and applies
 * the mode mapping; a failed lookup leaves all channel storage untouched. */
void func_02079238(s32 index, u32 mode)
{
    Cri02079238Channel *channel = ImageObj_Unk_0778e8(index);
    if (channel == 0)
        return;
    channel->unk_048 = 1;
    channel->unk_054 = -1;
    func_020792bc(channel, mode);
}

/** Passes zero to the CRI provider only while registration and the signed
 * context byte are nonzero (ldrb/ldrsb at 020795d8). */
void func_020795d8(void)
{
    if (data_02172320 != 0 && data_02172324.unk_000 != 0)
        func_02083898(0);
}

/** Runs the CRI dispatch provider under the same two-byte guard as 020795d8. */
void func_0207960c(void)
{
    if (data_02172320 != 0 && data_02172324.unk_000 != 0)
        func_0208325c();
}

/** Submits a stack-owned request with fixed second/fifth words 0/1;
 * the remaining three words are caller supplied and no pointer is retained. */
void func_0207963c(s32 first, s32 third, s32 fourth)
{
    Cri02079238Request request;
    request.unk_000 = first;
    request.unk_004 = 0;
    request.unk_008 = third;
    request.unk_00c = fourth;
    request.unk_010 = 1;
    func_02079670(&request);
}

/** Formats two borrowed strings into the provider-owned message buffer;
 * data_02145cbc contains "%s:%s". The callback borrows the resulting buffer. */
void func_02079dd8(const char *first, const char *second)
{
    func_02013c3c(data_021724e0, data_02145cbc, first, second);
    data_02172324.unk_1fc(data_021724e0);
}

/** Takes and clears the provider's current buffer before delivering a
 * nonnull buffer to the context callback at +0x1ac, only while registered. */
void func_02079e10(void)
{
    void *buffer;
    if (data_02172320 == 0)
        return;
    buffer = func_0208d94c();
    func_0208d938();
    if (buffer == 0)
        return;
    data_02172324.unk_1ac(buffer);
}

/** Releases the registered context work pointer through dispatch slot +4
 * and clears it after the callback; an absent pointer is left alone. */
void func_02079e54(void)
{
    void *work;
    Cri02079238Dispatch *dispatch;
    if (data_02172320 == 0)
        return;
    work = data_02172324.unk_1a4;
    dispatch = &data_021724cc;
    if (work == 0)
        return;
    dispatch->unk_004(work);
    data_02172324.unk_1a4 = 0;
}
