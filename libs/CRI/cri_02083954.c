#include "types.h"

/* Partial NITROCI request layout. The same word seen by the 02083d38
 * dispatcher (02083d74/02083d84) is passed to func_02084098, func_020841e8,
 * func_02084210, func_020842e0 and func_02083c6c, which read +0x64, +1, +0x58,
 * +0x68 and +0x50. Fields between the observed offsets stay opaque. */
typedef struct Unk02083954State {
    u8 pad_000[1];
    s8 unk_001;
    u8 pad_002[0x4e];
    u32 unk_050;
    u8 pad_054[4];
    u32 unk_058;
    u32 unk_05c;
    u8 pad_060[4];
    u32 unk_064;
    u32 unk_068;
} Unk02083954State;

/* The error callback installed by func_02083cd4 and invoked by func_02083a50.
 * It receives the registered user word, the caller's message and its code. */
typedef void (*Unk02083954ErrorHandler)(u32 context, const char *message, u32 code);

/* Partial layout of the bss block at data_021749b8. Its first 0x728 bytes hold
 * the ten 132-byte request records used by the delinked neighbours; only the
 * callback pair at the end is observable here. */
typedef struct Unk02083954Globals {
    u8 pad_000[0x728];
    Unk02083954ErrorHandler unk_728;
    u32 unk_72c;
} Unk02083954Globals;

extern Unk02083954Globals data_021749b8;

extern const char data_02147260[];
extern const char data_0214731c[];
extern const char data_02147334[];
extern const char data_02147380[];

extern void func_020843a8(void);
extern void func_02084444(void);
extern void func_0208439c(u32 object, u32 value);
extern void func_020847cc(void *object);
extern void func_02084720(void *object);
extern void func_02083b70(Unk02083954State *state);
extern void func_02083be8(Unk02083954State *state);

/* The thunks below forward to the CRI ADX player operations that are still
 * linked from the delinked original, so their prototypes restate the registers
 * each target really reads. The player object layout is not yet recovered,
 * hence the opaque `void *object` parameters. */
extern s32 func_020844dc(u32 *entries, s32 count, s32 value);
extern void func_020847d0(void *object, s32 command);
extern void func_020848d8(void *object, s32 command);
extern s32 func_020849c8(void *object);
extern s32 func_020849e4(void *object);
extern s32 func_02084a00(void *object);
extern void func_02085014(void);
extern void func_0208504c(void *object, s32 value);
extern void func_02085058(void *object, s32 value);
extern void func_02085144(void *object, s32 value);
extern void func_020851a8(void *object, s32 index, s32 value);
extern void func_02085238(void *object, s32 value);
extern void func_02085244(void *object);
extern s32 func_02085258(void *object);
extern void func_02085270(void *object, s32 value);

/* First word of this block is the function pointer func_02083c9c (relocation
 * from 0x021470e8 on main); the rest of the block's layout is opaque. */
extern u32 data_021470e8[];

/** Tail-forwards to the CRI setup routine at 020843a8, which initializes the
 * 021750f0-owned state and calls func_02085b80. No arguments or result are
 * observable at the call site (0207c544). */
void func_02083954(void)
{
    func_020843a8();
}

/** Tail-forwards to the teardown routine at 02084444, which decrements the
 * 021750f0 reference count and releases four 72-byte rows when it hits zero.
 * The call site (0207c674) passes no arguments. */
void func_02083960(void)
{
    func_02084444();
}

/** Tail-forwards the two caller words through func_0208439c, itself a thunk to
 * func_02085350, which stores them at 02175238/+4. The call site (0207c558)
 * loads a pointer into r0 and zero into r1, so both words are named by their
 * forwarding role only. */
void func_0208396c(u32 object, u32 value)
{
    func_0208439c(object, value);
}

/** Tail-forwards to func_020844dc, which fills one 72-byte player row from the
 * entry array. Caller 0207ea10 passes the array at record+24 in r0, the entry
 * count in r1 and an mla-computed word in r2, then stores the result
 * (0207ea18), so all three words are forwarded and the result returned. */
s32 func_02083978(u32 *entries, s32 count, s32 value)
{
    return func_020844dc(entries, count, value);
}

/** Releases a player object: func_020847cc is a verified no-op (a lone bx lr),
 * then func_02084720 stops the player and clears its state. Caller 0207ebcc
 * loads the player from +12 of its record, clears that slot and invokes this
 * wrapper, so the object parameter is forwarded to both operations. */
void func_02083984(void *object)
{
    func_020847cc(object);
    func_02084720(object);
}

/** Tail-forwards to func_020847d0, the player start/state switch. Callers
 * load the player object from +12 of their record into r0 and pass a small
 * command (0 or 1) in r1 (0207ef34, 02080318, 02080588); the target returns
 * void, so nothing comes back. */
void func_0208399c(void *object, s32 command)
{
    func_020847d0(object, command);
}

/** Tail-forwards to func_020848d8, the player stop/pause switch. Same call
 * contract as func_0208399c: the player object in r0 and a small command in
 * r1 (0207ef40, 020803f8), and the target returns void. */
void func_020839a8(void *object, s32 command)
{
    func_020848d8(object, command);
}

/** Tail-forwards to func_020849c8, which queries the player's stream object at
 * +32. Callers pass only the player object in r0 (02080390, 020805ac) and keep
 * the result in r0, so the target's s32 result is returned unchanged. */
s32 func_020839b4(void *object)
{
    return func_020849c8(object);
}

/** Tail-forwards to func_020849e4, which queries the player's stream object at
 * +32. Caller 0208039c passes the player object in r0 and compares the result
 * at 020803a8, so the target's s32 result is returned unchanged. */
s32 func_020839c0(void *object)
{
    return func_020849e4(object);
}

/** Tail-forwards to func_02084a00, which reads the player state byte at +6
 * (returning -1 for a null object). Caller 020805bc compares the result with 2,
 * so the target's s32 result is returned unchanged. */
s32 func_020839cc(void *object)
{
    return func_02084a00(object);
}

/** Tail-forwards to func_02085014, which walks the four 72-byte rows at
 * 021750f4 and releases those in state 1. Caller 0207f3bc passes no arguments
 * and the target returns void. */
void func_020839d8(void)
{
    func_02085014();
}

/** Tail-forwards to func_0208504c, which stores the low byte of r1 at +3 of the
 * player object when the object is non-null. Caller 02080284 passes the player
 * object loaded at 02080270 in r0 and the value into r1; the target returns void. */
void func_020839e4(void *object, s32 value)
{
    func_0208504c(object, value);
}

/** Tail-forwards to func_02085058, which derives a status byte from the second
 * word (comparing it with 0x7fd8, 0x2ff1, 0x4fe7 and neighbours), stores it at
 * object+7 and passes the word to each child at object+0x20. Caller 02080278
 * loads the player object from record+12 into r0 and a value into r1. */
void func_020839f0(void *object, s32 value)
{
    func_02085058(object, value);
}

/** Tail-forwards to func_02085144, which clamps the second word's low halfword
 * to [-999, 0], stores it at object+0x18 and forwards the clamped value to
 * each child at object+0x20. Caller 0207f27c passes the player object from
 * record+12 in r0 and a signed halfword sum in r1. */
void func_020839fc(void *object, s32 value)
{
    func_02085144(object, value);
}

/** Tail-forwards to func_020851a8, which bounds-checks the index against the
 * signed byte at object+2 and, for a valid index, clamps the value to
 * [-15, 15] and stores it at object+0x1a+index*2. Caller 0207f1f0 passes the
 * player object from record+12, a channel index in r1 and a value in r2. */
void func_02083a08(void *object, s32 index, s32 value)
{
    func_020851a8(object, index, value);
}

/** Tail-forwards to func_02085238, which stores the second word as a halfword
 * at object+0xe when the object is non-null. Caller 0208026c passes the player
 * object from record+12 in r0 and the value returned by func_0207d7b0 in r1. */
void func_02083a14(void *object, s32 value)
{
    func_02085238(object, value);
}

/** Tail-forwards to func_02085244, which sets bit 2 of the byte at object+1
 * when the object is non-null. Caller 02080534 passes only the player object
 * from record+12, so the flag update is the whole contract. */
void func_02083a20(void *object)
{
    func_02085244(object);
}

/** Tail-forwards to func_02085258, which reports whether bit 3 of the byte at
 * object+1 is set. Caller 0207f57c passes only the player object from
 * record+12 and discards the result, using the call for its query contract. */
s32 func_02083a2c(void *object)
{
    return func_02085258(object);
}

/** Tail-forwards to func_02085270, which rewrites bit 3 of the byte at
 * object+1 to the requested state inside the func_0207ae14/0207ae20 critical
 * section, and switches the player start/state via func_020848d8 when the
 * state byte at object+6 is 2. Caller 0207f528 loads the player object from
 * record+12 and forwards its own second word. */
void func_02083a38(void *object, s32 value)
{
    func_02085270(object, value);
}

/** Verified no-op: the target is a lone bx lr. The caller at 02080290 leaves
 * r0/r1 populated but the original body reads neither, so the parameters are
 * kept only to describe that call contract. */
void func_02083a44(u32 object, u32 value)
{
    (void)object;
    (void)value;
    return;
}

/** Always reports zero. The caller at 0208030c passes the same two words as
 * func_02083a44 and stores the result; the constant is the whole contract. */
u32 func_02083a48(u32 object, u32 value)
{
    (void)object;
    (void)value;
    return 0;
}

/** Reports a NITROCI error through the callback registered by func_02083cd4.
 * The callback receives the registered user word in r0, the message in r1 and
 * the caller's code in r2; a null callback makes the report a no-op. All
 * twenty error sites in this unit pass code 0 and a literal message. */
void func_02083a50(u32 code, const char *message)
{
    Unk02083954ErrorHandler handler = data_021749b8.unk_728;

    if (handler != 0)
        handler(data_021749b8.unk_72c, message, code);
}

/** Returns the address of the block at data_021470e8, whose first word is the
 * function pointer func_02083c9c (relocation from 0x021470e8). Function
 * 020831c8 registers this provider with func_02082818, which calls it through
 * a function pointer with the descriptor at data_02147058 in r0; the body
 * reads no argument, so the parameterless prototype is accurate. */
u32 *func_02083a78(void)
{
    return data_021470e8;
}

/** Advances a NITROCI request record: state 1 is completed by func_02083b70,
 * and state 2 by func_02083be8. The two states are tested separately because
 * the first step can change the state before the second test. Caller 02083cb8
 * walks the ten entries at data_021749b8 and invokes this for live records. */
void func_02083c6c(Unk02083954State *state)
{
    if (state->unk_050 == 1)
        func_02083b70(state);
    if (state->unk_050 == 2)
        func_02083be8(state);
}

/** Installs the NITROCI error callback and its user word in the final two words
 * of data_021749b8, where func_02083a50 reads them. The 0x21470ec entry of the
 * request operation table at data_021470e8 points here. */
void func_02083cd4(Unk02083954ErrorHandler handler, u32 context)
{
    data_021749b8.unk_728 = handler;
    data_021749b8.unk_72c = context;
}

/** Read the state word at +0x5c. Called by the 02083d38 dispatcher for command
 * 300; the value is returned to the caller unchanged. */
u32 func_02083d9c(Unk02083954State *state)
{
    return state->unk_05c;
}

/** Reads the current transfer position at +0x64. A null record reports the
 * shared "handle is null" error (data_02147260) and returns zero; the
 * 0x2147104 table entry publishes this request query. */
u32 func_02084098(Unk02083954State *state)
{
    if (state != 0)
        return state->unk_064;
    func_02083a50(0, data_02147260);
    return 0;
}

/** Reads the handle's signed state byte at +1. A null record reports the shared
 * "handle is null" error (data_0214731c) and returns zero; the 0x2147114 table
 * entry publishes this query. */
s32 func_020841e8(Unk02083954State *state)
{
    if (state != 0)
        return state->unk_001;
    func_02083a50(0, data_0214731c);
    return 0;
}

/** Reads the transfer block size at +0x58. A null record reports the distinct
 * "E0040301:handl is null." error (data_02147334) and returns zero; the
 * 0x2147118 table entry publishes this query. */
u32 func_02084210(Unk02083954State *state)
{
    if (state != 0)
        return state->unk_058;
    func_02083a50(0, data_02147334);
    return 0;
}

/** Reads the current block boundary at +0x68. A null record reports the shared
 * "handle is null" error (data_02147380) and returns zero; the 0x2147120 table
 * entry publishes this query. */
u32 func_020842e0(Unk02083954State *state)
{
    if (state != 0)
        return state->unk_068;
    func_02083a50(0, data_02147380);
    return 0;
}

/** Always reports zero for dispatcher command 200 (02083d7c). No state is
 * read, so the zero is returned without touching the caller's word. */
u32 func_02084308(void)
{
    return 0;
}

/** Read the state word at +0x68. Called by the 02083d38 dispatcher for command
 * 201; the value is returned to the caller unchanged. */
u32 func_02084310(Unk02083954State *state)
{
    return state->unk_068;
}
