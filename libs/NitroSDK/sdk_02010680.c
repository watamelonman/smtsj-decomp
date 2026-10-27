#include "types.h"

/* Borrowed prefixes; offsets follow the original loads and stores. */
typedef struct Unk02010680Work {
    u32 word0;
    u16 *status;
    u8 prefix[0x10];
    void (*callbacks[17])(void *);
    u8 middle[0xf0];
    u32 word14c;
    u16 half150;
} Unk02010680Work;

typedef struct Unk02010680Global {
    u16 initialized;
    u16 padding;
    Unk02010680Work *work;
} Unk02010680Global;

extern Unk02010680Global data_02154c40;
extern void *data_02155720;
extern u32 func_02007a58(void);
extern void func_02007a6c(u32 state);
extern s32 func_02010bec(void *work);
extern s32 func_02010c84(void);

/* Private borrowed views: only fields established by the original accesses. */
typedef struct Unk02010680ProviderWork {
    u8 prefix[0x508];
    void (*callback508)(void *);
    u8 byte50c;
    u8 flag50d;
    u8 padding50e[0xe];
    void (*callback51c)(u32 event, void *argument);
} Unk02010680ProviderWork;

typedef struct Unk02010680ProviderState {
    u8 prefix[0x1316];
    u16 half1316;
    u8 padding1318[8];
    void *thread1320;
} Unk02010680ProviderState;

typedef struct Unk02010680Provider {
    u32 prefix[2];
    Unk02010680ProviderWork *work;
    Unk02010680ProviderState *state;
} Unk02010680Provider;

extern Unk02010680Provider data_021556e0;
extern void func_02006c5c(const void *memory, u32 size);
extern s32 func_020106f0(u32 command, u32 count, ...);
extern s32 func_02010810(u32 count, ...);
extern void func_02007e94(void *thread);
extern void func_02010cc8(void);
/* Error packet storage is borrowed synchronously by the registered callback. */
void func_02010d98(u32 command, s32 result);

/* Stores a borrowed callback at work +0x18 + index*4 (0201068c).
 * The caller supplies a valid table index and keeps the callback alive. */
void func_02010680(u32 index, void (*callback)(void *))
{
    data_02154c40.work->callbacks[index] = callback;
}

/* Returns the provider-owned work pointer loaded from global +4 (020107a0). */
Unk02010680Work *func_0201079c(void)
{
    return data_02154c40.work;
}

/* Maps the global halfword to status zero when set, three when clear;
 * evidence is the LDRH and conditional MOV pair at 020107b0..020107bc. */
s32 func_020107ac(void)
{
    return data_02154c40.initialized ? 0 : 3;
}

/* Reads work +0x150 while interrupts are disabled; absent work returns zero.
 * The saved interrupt state is restored before returning (020108a8..020108c4). */
u32 func_020108a4(void)
{
    u32 state = func_02007a58();
    u32 result = data_02154c40.work ? data_02154c40.work->half150 : 0;
    func_02007a6c(state);
    return result;
}

/* Reads the word at work +0x14c under interrupt protection, then truncates
 * to 16 bits; evidence is LDR at 020108ec and shifts at 020108f4..020108f8. */
u16 func_020108d4(void)
{
    u32 state = func_02007a58();
    u32 result = data_02154c40.work ? data_02154c40.work->word14c : 0;
    func_02007a6c(state);
    return (u16)result;
}

/* Forwards caller-owned work to 02010bec; the original literal tail call
 * preserves that provider's result and ownership contract. */
s32 func_02010c34(void *work)
{
    return func_02010bec(work);
}

/* Returns the result of provider 02010c84 through the original tail call. */
s32 func_02010cbc(void)
{
    return func_02010c84();
}

/* Tests whether the provider pointer at 02155720 is present, matching the
 * LDR/CMP/conditional MOV sequence at 02010dd0..02010de0. */
s32 func_02010dd0(void)
{
    return data_02155720 != 0;
}

/* Validates initialization and refreshes the borrowed status halfword;
 * 020107dc..02010804 rejects status values zero and one with status 3. */
s32 func_020107c8(void)
{
    s32 result = func_020107ac();
    if (result != 0)
        return result;
    func_02006c5c(data_02154c40.work->status, 2);
    return *data_02154c40.work->status <= 1 ? 3 : 0;
}

/* Registers a borrowed callback for command 1 after readiness validation;
 * 020109f4..02010a0c forwards submission errors, mapping success to 2. */
s32 func_020109dc(void (*callback)(void *))
{
    s32 result = func_020107c8();
    if (result != 0)
        return result;
    func_02010680(1, callback);
    result = func_020106f0(1, 0);
    return result == 0 ? 2 : result;
}

/* Requires state 2 and submits command 2 with a borrowed callback;
 * the command/state constants come from 02010a1c..02010a4c. */
s32 func_02010a14(void (*callback)(void *))
{
    s32 result = func_02010810(1, 2);
    if (result != 0)
        return result;
    func_02010680(2, callback);
    result = func_020106f0(2, 0);
    return result == 0 ? 2 : result;
}

/* Requires state 7 and submits command 9 with a borrowed callback;
 * the command/state constants come from 02010a5c..02010a8c. */
s32 func_02010a54(void (*callback)(void *))
{
    s32 result = func_02010810(1, 7);
    if (result != 0)
        return result;
    func_02010680(9, callback);
    result = func_020106f0(9, 0);
    return result == 0 ? 2 : result;
}

/* Clears the provider's flag and halfword, then optionally dispatches event 17.
 * Offsets and callback argument order follow 02010c44..02010c78. */
void func_02010c40(void *argument)
{
    data_021556e0.work->flag50d = 0;
    data_021556e0.state->half1316 = 0;
    if (data_021556e0.work->callback51c != 0)
        data_021556e0.work->callback51c(17, argument);
}

/* Submits command 1 using the stored callback, reports its immediate error,
 * and maps asynchronous status 2 to zero (02010c8c..02010cb0). */
s32 func_02010c84(void)
{
    s32 result = func_020109dc(data_021556e0.work->callback508);
    func_02010d98(1, result);
    return result == 2 ? 0 : result;
}

/* Under interrupt protection, wakes the optional thread at state +0x1320
 * and invokes cleanup; evidence is 02010d60..02010d8c. */
void func_02010d5c(void)
{
    u32 saved = func_02007a58();
    if (data_021556e0.state->thread1320 != 0)
        func_02007e94(data_021556e0.state->thread1320);
    func_02010cc8();
    func_02007a6c(saved);
}

/* Reports errors other than 0/2 as event 255 with a four-byte packet.
 * The packet is the two halfwords at sp+0/sp+2 (02010db8..02010dc0); both are
 * volatile because the callback consumes the borrowed stack view directly.
 * The callback reads it only during the call (02010dc4..02010dd0). */
void func_02010d98(u32 command, s32 result)
{
    volatile u16 packet_result;
    volatile u16 packet_command;
    Unk02010680ProviderWork *work;
    if (result == 2 || result == 0)
        return;
    packet_command = command;
    work = data_021556e0.work;
    packet_result = result;
    work->callback51c(255, (void *)&packet_command);
}
