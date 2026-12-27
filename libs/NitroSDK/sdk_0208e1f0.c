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
extern u32 func_0208fa78(Sdk0208e1f0Work *work);
extern u32 func_0208fbb0(Sdk0208e1f0Work *work);
extern u32 func_0208fc94(Sdk0208e1f0Work *work);
extern u32 func_0208fe18(Sdk0208e1f0Work *work);
extern u32 func_0208fe68(Sdk0208e1f0Work *work);
extern u32 func_0208f328(void *object, void *source, u32 context);
/* Local declaration: the provider header declares func_02000b9c with no
 * parameters, but the call at 0208f050 passes the build identifier pointer in
 * r0, so this unit declares the callee with the observed argument (See
 * DEC-545). The provider's own header and empty body are unchanged. */
extern void func_02000b9c(const char *version);

extern u64 func_02007550(void);
extern u32 func_020537b8(u32 index, u32 mask);
extern u32 func_02053800(u32 index, u32 mask);
extern void func_02009350(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void func_02009414(u32 arg0, u32 arg1);
extern void func_020098c0(u32 arg0);
extern void func_0208e408(void);
/* DTCM linker base; the SDK IRQ-check word is fixed at base +0x3ff8. */
extern u8 data_027e0000[];

/** Borrowed prefix view of the source record passed to func_02090030. Only the
 *  three size words at +0x24..+0x2c are read; the provider owns the record. */
typedef struct Sdk0208e1f0Source {
    u8 pad_00[0x24];
    u32 unk_24;
    u32 unk_28;
    u32 unk_2c;
} Sdk0208e1f0Source;

/** Borrowed view of the 0xd8-byte player allocation created by func_0208f080.
 *  The provider owns the storage; these helpers only touch the fields observed
 *  in the original instructions. The +0x88/+0x90 slot record is the same
 *  layout exposed by Sdk0208e1f0Slots in the header. */
typedef struct Sdk0208e1f0Player {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    Sdk0208e1f0Source *unk_0c;
    u8 unk_10;
    u8 pad_11[7];
    u32 unk_18;
    u8 pad_1c[4];
    u32 unk_20;
    u8 pad_24[0x34];
    u32 unk_58;
    u32 unk_5c;
    u32 unk_60;
    u32 unk_64;
    u32 unk_68;
    u32 unk_6c;
    u32 unk_70;
    u32 unk_74;
    u32 unk_78;
    u8 pad_7c[0x0c];
    u32 slots[2];
    s32 index;
    u32 unk_94;
    u8 pad_98[4];
    u32 unk_9c;
    u32 unk_a0;
    u8 pad_a4[4];
    u32 unk_a8;
    u8 pad_ac[0x18];
    u32 unk_c4;
} Sdk0208e1f0Player;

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

/** Configure the sound engine for the current mode. Evidence: 0208e3a8 reads
 *  the +0x32 flag from the work singleton and then programs channel 3 (true)
 *  or channel 1 (false) through func_02009350/func_02009414 before flushing
 *  with func_020098c0(1). */
void func_0208e3a8(void)
{
    Sdk0208e1f0Work *work = func_0208e1f0();
    if (work->unk_32 != 0) {
        func_02009350(3, 0, 1, 0);
        func_02009414(3, 0);
    } else {
        func_02009350(1, 0, 0, 0);
        func_02009414(1, 0);
    }
    func_020098c0(1);
}

/** Start the deferred playback hand-off once VCOUNT reaches the vertical
 *  blank window. Evidence: 0208e500 reads VCOUNT (0x04000006), waits for
 *  work->unk_58 to be one and VCOUNT >= 192, calls func_0208e408 and clears
 *  the flag, then raises bit zero of the IRQ-check word at DTCM +0x3ff8.
 *  The work pointer is volatile so the original VCOUNT-before-flag order is
 *  preserved (the flag itself is an ordinary word in the provider). */
void func_0208e500(void)
{
    volatile Sdk0208e1f0Work *work = func_0208e1f0();
    u16 vcount = *(volatile u16 *)0x04000006;
    if (work->unk_58 == 1 && vcount >= 192) {
        func_0208e408();
        work->unk_58 = 0;
    }
    ((volatile u32 *)&data_027e0000)[0x3ff8 / 4] |= 1;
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

/** Bind a source record to the player and compute its two size deltas.
 *  Evidence: 02090030 stores the source at +0x0c, writes the source's
 *  +0x28..+0x24 span to +0x04 and the +0x2c..+0x24 span to +0x08, clears the
 *  byte at +0x10 and returns one; the second span is read back through the
 *  stored +0x0c pointer, so the reload is kept. */
u32 func_02090030(Sdk0208e1f0Player *player, Sdk0208e1f0Source *source)
{
    player->unk_0c = source;
    player->unk_04 = source->unk_28 - source->unk_24;
    player->unk_08 = player->unk_0c->unk_2c - player->unk_0c->unk_24;
    player->unk_10 = 0;
    return 1;
}

/** Advance the player's two counters. Evidence: 0208fe18 returns zero when the
 *  cursor at +0x9c has reached the limit at +0xa0; otherwise it increments the
 *  cursor and the wrapping counter at +0xc4, resetting that counter to zero
 *  when it reaches the period at +0xa8, and returns one. The caller passes the
 *  player allocation through the shared work prefix, so the body casts to the
 *  full player view for the fields above +0x7c. */
u32 func_0208fe18(Sdk0208e1f0Work *work)
{
    Sdk0208e1f0Player *player = (Sdk0208e1f0Player *)work;
    u32 current = player->unk_9c;
    u32 next;
    if (current >= player->unk_a0) {
        return 0;
    }
    player->unk_9c = current + 1;
    next = player->unk_c4 + 1;
    player->unk_c4 = next;
    if (next == player->unk_a8) {
        player->unk_c4 = 0;
    }
    return 1;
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

/** Return one when the three guards pass, otherwise zero. Evidence:
 *  0208e8f0 returns zero while work->unk_34 is one or work->unk_33 is set, and
 *  while func_02053800(0, mask) returns zero. It then takes the low 32 bits of
 *  the tick delta from work->unk_74, scales it by 64 and divides by 33514
 *  (literal-pool magic 0x7d269b01, shift 14). The final `lsrs`/`movpl`/`movmi`
 *  tests the sign of value >> 4. A logical shift right by four always clears
 *  the sign bit, so this path always returns one. The source form
 *  `(s32)(value >> 4) >= 0` keeps the original instructions; it does not test
 *  any elapsed-time threshold. */
u32 func_0208e8f0(u32 mask)
{
    Sdk0208e1f0Work *work = func_0208e1f0();
    u32 elapsed;
    u32 value;
    if (work->unk_34 == 1) {
        return 0;
    }
    if (func_02053800(0, mask) == 0) {
        return 0;
    }
    if (work->unk_33 != 0) {
        return 0;
    }
    elapsed = (u32)(func_02007550() - work->unk_74);
    value = (elapsed << 6) / 33514;
    return (s32)(value >> 4) >= 0;
}

/** Report whether channel 0 is fully started. Evidence: 0208e964 returns zero
 *  when work->unk_33 is set and otherwise requires the four func_020537b8(0,
 *  mask) status bits 0x200, 0x100, 4 and 8; func_020537b8 reads the halfword
 *  status word for channel index zero from data_021605e4. */
u32 func_0208e964(Sdk0208e1f0Work *work)
{
    if (work->unk_33 != 0) {
        return 0;
    }
    if (func_020537b8(0, 0x200) == 0) {
        return 0;
    }
    if (func_020537b8(0, 0x100) == 0) {
        return 0;
    }
    if (func_020537b8(0, 4) == 0) {
        return 0;
    }
    return func_020537b8(0, 8) != 0;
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

/** Initialize the 0xd8-byte player allocation. Evidence: 0208f2e4 clears the
 *  words at +0x00, +0x58..+0x74 and +0x94 (in the order +0x5c, +0x60, +0x68,
 *  +0x6c, +0x70, +0x74, +0x64, +0x58, +0x94) and leaves r0 untouched, so the
 *  caller at 0208f104 keeps using the allocation address as the return. */
Sdk0208e1f0Player *func_0208f2e4(Sdk0208e1f0Player *player)
{
    player->unk_00 = 0;
    player->unk_5c = 0;
    player->unk_60 = 0;
    player->unk_68 = 0;
    player->unk_6c = 0;
    player->unk_70 = 0;
    player->unk_74 = 0;
    player->unk_64 = 0;
    player->unk_58 = 0;
    player->unk_94 = 0;
    return player;
}

/** Return the original work address saved in r4 across cleanup by func_0208f8d4. */
Sdk0208e1f0Work *func_0208f314(Sdk0208e1f0Work *work)
{
    func_0208f8d4(work);
    return work;
}

/** Release a work area after its cleanup. Evidence: the original tests the
 *  pointer twice, `movs r4, r0` then conditional `cmpne r4, #0` at
 *  0208f17c..0208f184, and only then calls the cleanup wrapper func_0208f314
 *  and the release wrapper func_0208f2d8. The second test is kept to preserve
 *  that control flow (See DEC-545). */
void func_0208f168(Sdk0208e1f0Work *work)
{
    if (work == 0) {
        return;
    }
    if (work != 0) {
        func_0208f314(work);
        func_0208f2d8(work);
    }
}

/** Report whether func_0208fa78 returns exactly one. Evidence: the null test
 *  at 0208f1e8..0208f1ec and the `cmp r0, #1` select at 0208f1fc..0208f204. */
u32 func_0208f1e8(Sdk0208e1f0Work *work)
{
    if (work == 0) {
        return 0;
    }
    return func_0208fa78(work) == 1;
}

/** Report whether func_0208fbb0 returns exactly one. Evidence: the same
 *  null test and `cmp r0, #1` select as func_0208f1e8 at 0208f20c..0208f228. */
u32 func_0208f20c(Sdk0208e1f0Work *work)
{
    if (work == 0) {
        return 0;
    }
    return func_0208fbb0(work) == 1;
}

/** Report whether func_0208fc94 returns exactly one. Evidence: the same
 *  null test and `cmp r0, #1` select as func_0208f1e8 at 0208f230..0208f24c. */
u32 func_0208f230(Sdk0208e1f0Work *work)
{
    if (work == 0) {
        return 0;
    }
    return func_0208fc94(work) == 1;
}

/** Report whether func_0208fe18 returns exactly one. Evidence: the same
 *  null test and `cmp r0, #1` select as func_0208f1e8 at 0208f254..0208f270. */
u32 func_0208f254(Sdk0208e1f0Work *work)
{
    if (work == 0) {
        return 0;
    }
    return func_0208fe18(work) == 1;
}

/** Report whether func_0208fe68 returns exactly one. Evidence: the same
 *  null test and `cmp r0, #1` select as func_0208f1e8 at 0208f290..0208f2ac. */
u32 func_0208f290(Sdk0208e1f0Work *work)
{
    if (work == 0) {
        return 0;
    }
    return func_0208fe68(work) == 1;
}

/** Select a 0/0x80/0x100 value from the work words at +0x20 and +0x28.
 *  Evidence: 0208fa54 loads +0x20 and returns zero when it is zero; otherwise
 *  it loads +0x28 and returns 0x80 when non-zero and 0x100 when zero. */
u32 func_0208fa54(Sdk0208e1f0Work *work)
{
    if (work->unk_20 == 0) {
        return 0;
    }
    if (work->unk_28 != 0) {
        return 0x80;
    }
    return 0x100;
}

/** Log the module version string, then build one object from source and
 *  context. Evidence: 0208f050..0208f078 loads the literal 0x02000bdc (the
 *  Mobiclip identifier at BuildInfo + 0x3c) into r0 before calling the empty
 *  provider func_02000b9c, then forwards its three arguments to func_0208f328
 *  and returns that call's result. The literal has no relocation in the
 *  original object, so it stays a plain address (See DEC-028, DEC-545). */
u32 func_0208f050(void *object, void *source, u32 context)
{
    func_02000b9c((const char *)0x02000bdc);
    return func_0208f328(object, source, context);
}

extern u64 func_0201f194(u64 numerator, u64 denominator);

s64 func_0208e574(Sdk0208e1f0Work *arg)
{
    Sdk0208e1f0Work *work = func_0208e1f0();
    u32 rate = func_0208f188(arg);
    u64 total;
    s64 now;
    if (rate != 0) {
        u32 count = func_0208f1b8(arg);
        total = func_0201f194((u64)count * 0x00ffb0ff, func_0201f194(0x00ffb0ff, rate) * rate);
    } else {
        total = func_0208f1b8(arg);
    }
    now = func_02007550();
    return func_0201f194((s64)(work->unk_60 + 1) * 0x7fd88400000LL, total)
         - (now - ((s64)work->unk_78 << 32 | work->unk_74));
}
