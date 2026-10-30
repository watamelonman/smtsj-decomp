#include "types.h"

/* Borrowed prefixes; offsets follow the original loads and stores. */
typedef struct Unk02010680Packet Unk02010680Packet;
typedef struct Unk02010680Request Unk02010680Request;

/* Status block reached through Unk02010680Work::status. The state halfword
 * (0201085c), the ready handle at +0xc (02010bb8) and the command mask at
 * +0x182 (02010b0c) are read; the gaps and the remaining bytes belong to the
 * provider that owns the block. */
typedef struct Unk02010680Status {
    u16 state;
    u8 pad_02[10];
    u32 field12;
    u8 pad_10[0x172];
    u16 mask182;
} Unk02010680Status;

/* The callback table at +0x18 is indexed by command (0201068c); the two
 * 16-entry tables at +0xcc/+0x10c are indexed by the command index (0201099c)
 * and sized by the span to word14c. The 0x70-byte gap keeps both blocks where
 * the original indexes them from the work pointer. */
typedef struct Unk02010680Work {
    u32 word0;
    Unk02010680Status *status;
    u8 prefix[0x10];
    void (*callbacks[17])(void *);
    u8 unk_005c[0x70];
    void (*handlers[16])(Unk02010680Packet *);
    u32 contexts[16];
    u32 word14c;
    u16 half150;
} Unk02010680Work;

typedef struct Unk02010680Global {
    u16 initialized;
    u16 padding;
    Unk02010680Work *work;
} Unk02010680Global;

/* Packet handed to a registered command callback. Constants and offsets come
 * from the stores at 02010940..02010964; the trailing 0x20 bytes are opaque. */
struct Unk02010680Packet {
    u16 type;
    u16 field02;
    u16 field04;
    u16 index;
    u32 field08;
    u32 field0c;
    u16 field10;
    u16 field12;
    u8 data[6];
    u16 field1a;
    u32 field1c;
    u16 field20;
    u16 field22;
    u8 pad_24[0x20];
};

/* Submission record consumed by func_02010bec. Only the halfwords at +0x80e,
 * +0x816 and +0x81c are touched; the rest is owned by the caller. */
typedef struct Unk02010680Request {
    u8 pad_000[0x80e];
    u16 active;
    u8 pad_810[6];
    u16 index;
    u8 pad_818[4];
    u16 done;
} Unk02010680Request;

/* Provider work view: the flag at +0x50d, the callback at +0x51c, the gate at
 * +0x526 and the word at +0x5e4 are the only fields this unit touches
 * (02010c44..02010d1c). The gaps are owned by the surrounding SDK code. */
typedef struct Unk02010680ProviderWork {
    u8 prefix[0x508];
    void (*callback508)(void *);
    u8 byte50c;
    u8 flag50d;
    u8 padding50e[0xe];
    void (*callback51c)(u32 event, void *argument);
    u8 pad_0520[6];
    u16 half526;
    u8 pad_0528[0xbc];
    u32 word5e4;
} Unk02010680ProviderWork;

/* Provider state view: the halfword at +0x1316 and the thread at +0x1320 are
 * the fields this unit reads (02010c50, 02010d68). */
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

/* Node of the priority-ordered list rooted at Unk02010680Queue::head. The
 * word at +4 is a bitfield in the original: bit 0 is forced on when the node
 * is linked (02010e70 stores the old word with bit 0 set) and bits 1..31
 * hold the priority compared against the caller's value (02010ee0/02010f20
 * shift the word right by one for every comparison). */
typedef struct Unk02010680Node Unk02010680Node;

struct Unk02010680Node {
    Unk02010680Node *next;
    u32 linked : 1;
    u32 priority : 31;
    u32 field8;
    u32 field0c;
};

/* Provider-side queue: only the head pointer at +0xc0, the embedded
 * sentinel node at +0xc4 and the priority returned by the +0x70 accessor are
 * observed by func_02010dec (02010e14..02010f40). The head is volatile
 * because the original reloads it after the empty-list test and again after
 * the sentinel test; see DEC-045. */
typedef struct Unk02010680Queue {
    u8 pad_00[0x70];
    u32 field70;
    u8 pad_74[0x4c];
    Unk02010680Node *volatile head;
    Unk02010680Node sentinel;
} Unk02010680Queue;

extern Unk02010680Provider data_021556e0;
extern Unk02010680Global data_02154c40;
extern u8 data_02154c48[];
extern Unk02010680Queue *data_02155720;
extern u32 func_02007a58(void);
extern void func_02007a6c(u32 state);
extern void func_02007e94(void *thread);
extern void func_02006c5c(const void *memory, u32 size);
extern void func_02006c78(void *start, u32 size);
extern void func_020068a0(void *queue, void *message, u32 block);
extern s32 func_02006934(void *queue, u16 **message, u32 block);
extern s32 func_020069d8(void *queue, u16 *message, u32 block);
extern void func_02008848(void *dst, int value, u32 size);
extern void func_02007c60(void *dst);
extern s32 func_0200a4a0(u32 tag, u32 data, u32 error);
extern u32 func_020065f4(void *thread);
extern void func_020064e0(void *thread);
extern void func_02010dec(Unk02010680Node *node, u32 field8, u32 field0c,
                          u32 priority);
extern s32 func_020106f0(u32 command, u16 count, ...);
extern s32 func_02010810(u32 count, ...);
extern s32 func_02010bec(Unk02010680Request *request);
extern s32 func_02010cc8(void);
extern void func_02010f50(u32 value);
/* Error packet storage is borrowed synchronously by the registered callback. */
void func_02010d98(u32 command, s32 result);

u16 *func_02010698(void);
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
    return data_02154c40.work->status->state <= 1 ? 3 : 0;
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

/* Requires provider state 7/8/9/10/11 and then submits command 13 with the
 * caller's callback and a one-word mask for index. States 7 and 9 accept
 * indices 1..15 and additionally require the cached command mask at
 * status+0x182 to have that index's bit set; any other state accepts only
 * index 0. The state list comes from the literals at 02010aa8..02010ac8,
 * the mask test from 02010b0c..02010b30, and error 6/7 from 02010b00 and
 * 02010b34. */
s32 func_02010a94(void (*callback)(void *), u32 index)
{
    Unk02010680Work *work = func_0201079c();
    s32 result = func_02010810(5, 7, 9, 8, 10, 11);

    if (result != 0)
        return result;
    if (work->status->state == 7 || work->status->state == 9) {
        if (index < 1 || index > 15)
            return 6;
        func_02006c5c(&work->status->mask182, 2);
        if ((work->status->mask182 & (1 << index)) == 0)
            return 7;
    } else if (index != 0) {
        return 6;
    }
    func_02010680(13, callback);
    result = func_020106f0(13, 1, 1 << index);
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

/* Dequeues one message from the queue at data_02154c48 after invalidating its
 * first two bytes (020106b8..020106c0). A message with bit 15 set is handed
 * back to the caller; any other message is re-queued and dropped (020106d8). */
u16 *func_02010698(void)
{
    u16 *message;

    if (func_02006934(data_02154c48, &message, 0) == 0)
        return 0;
    func_02006c5c(message, 2);
    if (*message & 0x8000)
        return message;
    func_020069d8(data_02154c48, message, 1);
    return 0;
}

/* Builds a 0x100-byte message for command, copying count variadic words after
 * the command halfword (02010718..0201074c), then publishes it through the
 * PXI send and queues it for func_02010698 (02010758..0201077c). Returns 8
 * when no message is available or the send failed, 2 on success.
 * The variadic words follow count in the home area; the walk applies the same
 * word alignment the ARM/EABI caller used (0201071c). */
s32 func_020106f0(u32 command, u16 count, ...)
{
    u32 *args;
    s32 sent;
    s32 i;
    u16 *message = func_02010698();

    if (message == 0)
        return 8;
    *message = (u16)command;
    args = (u32 *)((u32)&count & ~3) + 1;
    for (i = 0; i < count; i++) {
        args++;
        ((u32 *)message)[i + 1] = args[-1];
    }
    func_02006c78(message, 0x100);
    sent = func_0200a4a0(10, (u32)message, 0);
    func_020068a0(data_02154c48, message, 1);
    return sent < 0 ? 8 : 2;
}

/* Returns 3 unless the current provider state equals one of the count
 * variadic words. The words start at the aligned home slot after count
 * (0201084c); the state halfword is refreshed through the cache invalidation
 * at 0201082c..0201085c first, and readiness errors from func_020107ac are
 * returned unchanged. */
s32 func_02010810(u32 count, ...)
{
    u32 *args;
    u16 state;
    s32 result;

    result = func_020107ac();
    if (result != 0)
        return result;
    func_02006c5c(data_02154c40.work->status, 2);
    state = data_02154c40.work->status->state;
    args = (u32 *)((u32)&count & ~3) + 1;
    result = 3;
    if (count == 0)
        return result;
    do {
        args++;
        if (args[-1] == state)
            result = 0;
        count--;
    } while (count != 0);
    return result;
}

/* Registers callback and argument in the work tables at +0xcc/+0x10c for
 * index (0201099c). When callback is non-null it also builds the 68-byte
 * packet whose layout is described above and invokes it under interrupt
 * protection (0201091c..020109c0). Returns the readiness status, else 0. */
s32 func_02010904(u32 index, void (*callback)(Unk02010680Packet *), u32 argument)
{
    Unk02010680Packet packet;
    Unk02010680Work *work;
    u32 saved;
    s32 state;

    if (callback != 0) {
        func_02008848(&packet, 0, sizeof(packet));
        packet.type = 0x82;
        packet.field02 = 0;
        packet.field04 = 0x19;
        packet.index = (u16)index;
        packet.field08 = 0;
        packet.field0c = 0;
        packet.field10 = 0;
        packet.field1a = 0xffff;
        packet.field1c = argument;
        packet.field12 = 0;
        func_02007c60(packet.data);
    }
    saved = func_02007a58();
    state = func_020107ac();
    if (state != 0) {
        func_02007a6c(saved);
        return state;
    }
    work = func_0201079c();
    work->handlers[index] = callback;
    work->contexts[index] = argument;
    if (callback != 0) {
        packet.field22 = func_020108d4();
        packet.field20 = func_020108a4();
        callback(&packet);
    }
    func_02007a6c(saved);
    return 0;
}

/* Requires provider state 9 or 10, then registers and submits command 16 with
 * the caller's callback. The ready handle at status+0xc must be nonzero
 * (02010bb4..02010bc4); a successful submit maps to 2. */
s32 func_02010b7c(void (*callback)(void *))
{
    Unk02010680Work *work = func_0201079c();
    s32 result = func_02010810(2, 9, 10);

    if (result != 0)
        return result;
    func_02006c5c(&work->status->field12, 4);
    if (work->status->field12 == 0)
        return 3;
    func_02010680(16, callback);
    result = func_020106f0(16, 0);
    return result == 0 ? 2 : result;
}

/* Cancels the submission recorded in request: returns 6 for a null pointer,
 * 3 when nothing is active, otherwise clears the callback slot for
 * request->index through func_02010904 and erases active/done (02010bfc). */
s32 func_02010bec(Unk02010680Request *request)
{
    if (request == 0)
        return 6;
    if (request->active == 0)
        return 3;
    func_02010904(request->index, 0, 0);
    request->active = 0;
    request->done = 0;
    return 0;
}

/* Inserts node into the priority-ordered list at data_02155720 under
 * interrupt protection. The caller's field8/field0c words are stored in the
 * node, and priorities 32..34 are remapped from the provider's current
 * priority at +0x70 (32 -> one lower, 33 -> one higher, 34 -> unchanged;
 * any other out-of-range value becomes 31). The embedded sentinel node at
 * +0xc4 is appended without a comparison and drops the provider pointer;
 * evidence is the body at 02010dec..02010f48. */
void func_02010dec(Unk02010680Node *node, u32 field8, u32 field0c, u32 priority)
{
    Unk02010680Queue *queue = data_02155720;
    Unk02010680Node *current;
    u32 saved;

    if (!func_02010dd0())
        return;
    if (node->linked)
        return;
    if (priority > 31) {
        u32 base = func_020065f4(queue);

        if (priority == 32)
            priority = base != 0 ? base - 1 : 0;
        else if (priority == 33)
            priority = base < 31 ? base + 1 : 31;
        else if (priority == 34)
            priority = base;
        else
            priority = 31;
    }
    saved = func_02007a58();
    node->linked = 1;
    node->priority = priority;
    node->field8 = field8;
    node->field0c = field0c;
    if (queue->head == 0) {
        if (node == &queue->sentinel)
            data_02155720 = 0;
        queue->head = node;
        func_020064e0(queue);
    } else {
        current = queue->head;
        if (node == &queue->sentinel) {
            while (current->next != 0)
                current = current->next;
            current->next = node;
            data_02155720 = 0;
        } else if (priority < current->priority) {
            queue->head = node;
            node->next = current;
        } else {
            while (current->next != 0 && priority >= current->next->priority)
                current = current->next;
            node->next = current->next;
            current->next = node;
        }
    }
    func_02007a6c(saved);
}

/* Under interrupt protection, forwards value to the node list rooted at
 * data_02155720+0xc4 through func_02010dec when the provider pointer exists
 * (02010f60..02010f84); the saved interrupt state is restored on both paths.
 * Defined before func_02010cc8; see DEC-044. */
void func_02010f50(u32 value)
{
    u32 saved = func_02007a58();

    if (func_02010dd0())
        func_02010dec(&data_02155720->sentinel, 0, value, 0);
    func_02007a6c(saved);
}

/* Advances the provider handshake under interrupt protection. A clear work
 * flag at +0x50d dispatches an idle event; otherwise the +0x526 gate is
 * raised and either func_02010cbc is queued through func_02010f50 (result 0)
 * or the synchronous submit path is run and its status returned
 * (02010ce0..02010d40). */
s32 func_02010cc8(void)
{
    s32 result = 1;
    u32 saved = func_02007a58();

    if (data_021556e0.work->flag50d == 0) {
        func_02010c40(0);
    } else if (data_021556e0.work->half526 == 0) {
        data_021556e0.work->word5e4 = 0;
        data_021556e0.work->half526 = 1;
        if (func_02010dd0()) {
            func_02010f50((u32)func_02010cbc);
            result = 0;
        } else {
            result = func_02010c84();
        }
    }
    func_02007a6c(saved);
    return result;
}

