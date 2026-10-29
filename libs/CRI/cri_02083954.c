#include "types.h"

/* NitroSDK file context. func_02084318 opens one on its stack and reads the
 * two words at +0x24/+0x28 to size the file, and func_02083fc4 compares a
 * record's +0x4c pointer against an embedded context at +4. The layout beyond
 * those words belongs to the file helper and stays opaque here. */
typedef struct Unk02083954File {
    u32 words[18];
} Unk02083954File;

/* NITROCI request record, 132 bytes. func_02083c9c walks ten of them at
 * data_021749b8 and func_02083b70 drives one transfer block through them. The
 * fields below are the offsets observed in this unit; the unlisted bytes stay
 * opaque. */
typedef struct Unk02083954State {
    s8 unk_000;
    s8 unk_001;
    u8 pad_002[2];
    Unk02083954File unk_004;
    Unk02083954File *unk_04c;
    s32 unk_050;
    void *unk_054;
    s32 unk_058;
    s32 unk_05c;
    s32 unk_060;
    s32 unk_064;
    s32 unk_068;
    s32 unk_06c;
    u8 pad_070[4];
    s32 unk_074;
    u8 pad_078[4];
    s32 unk_07c;
    s32 unk_080;
} Unk02083954State;

/* The error callback installed by func_02083cd4 and invoked by func_02083a50.
 * It receives the registered user word, the caller's message and its code. */
typedef void (*Unk02083954ErrorHandler)(u32 context, const char *message, u32 code);

/* NITROCI global block at data_021749b8: ten request records followed by the
 * error callback pair and the two transfer-mode words read by func_02083b70.
 * func_02083a84 clears the whole 0x738-byte block at startup. */
typedef struct Unk02083954Globals {
    Unk02083954State records[10];
    u8 pad_528[0x200];
    Unk02083954ErrorHandler unk_728;
    u32 unk_72c;
    u32 unk_730;
    u32 unk_734;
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
extern s32 func_02083b70(Unk02083954State *state);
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

/* Word at data_02147150 that func_02083a84 sets to the NITROCI build string
 * address. The literal is an absolute address in the original, not an
 * inter-object relocation, so it is spelled as a constant here too. */
extern u32 data_02147150;

extern const char data_02147154[];
extern const char data_02147304[];

/* NitroFS helpers used by the file-size path. func_0200ba88 initializes a
 * file context, func_0200bd68 opens a path, func_0200bdb0 closes it and
 * func_0200beac releases the read stream; func_0200bef4/func_0200bf04 are the
 * raw and buffered block reads used by func_02083b70. */
extern void func_0200ba88(Unk02083954File *file);
extern s32 func_0200bd68(Unk02083954File *file, const char *path);
extern s32 func_0200bdb0(Unk02083954File *file);
extern void func_0200beac(Unk02083954File *file);
extern s32 func_0200bef4(Unk02083954File *file, void *buffer, s32 size);
extern s32 func_0200bf04(Unk02083954File *file, void *buffer, s32 size);

/* Builds a NitroFS path in caller-owned storage; the archive parser below
 * returns one and fills its three output words for an archive member. */
extern void func_02083ad4(char *path, const char *name);
extern s32 func_02083da4(const char *name, s32 *arg1, s32 *arg2, s32 *size);

/* Little-endian block clear helper used by func_02083fc4; the startup clear in
 * func_02083a84 uses the compiler's __builtin__clear intrinsic instead, which
 * the original expanded into the 0x738-byte stmia loop. */
extern void func_020119c0(void *destination, u32 value, u32 size);

/* Critical-section brackets around request state updates. */
extern void func_020821e0(void);
extern void func_020821f0(void);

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
 * the caller's code in r2; a null callback makes the report a no-op. Read
 * validation preserves the handle word as code for its non-null errors. */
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

/** Initializes the NITROCI work area: publishes the build string address in
 * data_02147150 and clears the whole 0x738-byte global block at data_021749b8.
 * Called once from the middleware setup path at 020831f0; no arguments or
 * result. */
void func_02083a84(void)
{
    data_02147150 = 0x0212ec7c;
    __builtin__clear(&data_021749b8, sizeof(data_021749b8));
}

/** Drives the next transfer block of a request record. Reads or writes one
 * +0x58-byte block through func_0200bf04/func_0200bef4 (chosen by the global
 * transfer mode at +0x730 when +0x734 is clear), clamps a successful transfer
 * length into +0x74 and moves the record to state 2. Returns the number of
 * +0x58-byte blocks that fit in the transferred span, rounded up; callers at
 * 02083c6c use the result to advance the request. */
s32 func_02083b70(Unk02083954State *state)
{
    s32 result = 0;

    if (data_021749b8.unk_734 == 0) {
        if (data_021749b8.unk_730 != 0)
            result = func_0200bf04(state->unk_04c, state->unk_054, state->unk_074);
        else
            result = func_0200bef4(state->unk_04c, state->unk_054, state->unk_074);

        if (state->unk_074 < 0 || result < 0) {
            result = 0;
        } else {
            state->unk_074 = result;
            state->unk_050 = 2;
        }
    }
    return (result + state->unk_058 - 1) / state->unk_058;
}

/** Walks the ten request records at data_021749b8 and advances each live one
 * (state byte 0 == 1) through func_02083c6c, which performs the pending read
 * or write step. Called once per frame by the CRI poll loop; no result. */
void func_02083c9c(void)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        Unk02083954State *state = &data_021749b8.records[i];

        if (state->unk_000 == 1)
            func_02083c6c(state);
    }
}

/** Returns the file size of `name` through the NitroFS path builder, or
 * 0x7ffff800 when the lookup fails. A null name reports the
 * `E0092901:fname is null.(nitroCiGetFileSize)` error and returns 0. */
s32 func_02083ce8(const char *name)
{
    char path[0x200];
    s32 size;

    if (name == 0) {
        func_02083a50(0, data_02147154);
        return 0;
    }
    func_02083ad4(path, name);
    size = func_02084318(path);
    if (size < 0)
        size = 0x7ffff800;
    return size;
}

/** Dispatches a request operation code. 200 returns zero, 201 reads the
 * record's +0x68 block boundary and 300 reads its +0x5c state word, while 400
 * reports success (1) without touching the record. Unknown codes report -1.
 * Evidence: the 0x21470ec..0x2147120 operation table entries point at the
 * three callees. */
s32 func_02083d38(Unk02083954State *state, s32 command)
{
    switch (command) {
    case 300:
        return func_02083d9c(state);
    case 200:
        return func_02084308();
    case 201:
        return func_02084310(state);
    case 400:
        return 1;
    default:
        return -1;
    }
}

/** Closes a request record: releases the file object when it is the record's
 * embedded context at +4, clears the state byte and wipes the whole 132-byte
 * record. A null record is ignored; no result. */
void func_02083fc4(Unk02083954State *state)
{
    if (state == 0)
        return;
    if (state->unk_04c == &state->unk_004)
        func_0200bdb0(state->unk_04c);
    state->unk_000 = 0;
    func_020119c0(state, 0, sizeof(*state));
}

/** Cancels a request: remembers the signed state byte at +1, clears +1 and the
 * request state at +0x50 inside the critical section, then releases the read
 * stream when the saved state says a transfer was active. A null record
 * reports `E0092912:handl is null.` and does nothing else. */
void func_0208419c(Unk02083954State *state)
{
    s32 savedState;

    if (state == 0) {
        func_02083a50(0, data_02147304);
        return;
    }
    savedState = state->unk_001;
    func_020821e0();
    state->unk_001 = 0;
    state->unk_050 = 0;
    func_020821f0();
    if (savedState == 2)
        func_0200beac(state->unk_04c);
}


extern const char data_02147180[], data_02147188[], data_02174ee0[];
extern const char data_021471a0[], data_021471c8[], data_021471f0[], data_02147224[];
extern const char data_02147248[], data_02147278[], data_02147290[], data_021472b4[];
extern const char data_021472d8[], data_0214734c[], data_02147364[];
extern s32 func_02011a00(const void *a, const void *b, u32 length);
extern s32 func_020150f0(const char *text, const char *format, ...);
extern char *func_02015134(char *destination, const char *source);
extern char *func_0201524c(char *destination, const char *source);
extern s32 func_0200bf14(Unk02083954File *file, s32 offset, s32 origin);

/** Parse the seven-byte archive prefix (02147180) using format 02147188.
 * All three outputs are caller-owned; a zero parsed size means INT_MAX. */
s32 func_02083da4(const char *name, s32 *arg1, s32 *arg2, s32 *size)
{
    if (func_02011a00(data_02147180, name, 7) == 0) {
        if (func_020150f0(name, data_02147188, arg1, arg2, size) == 3) {
            if (*size == 0) *size = 0x7fffffff;
            return 1;
        }
    }
    *arg1 = 0;
    *arg2 = 0;
    *size = 0;
    return 0;
}

/** Complete a read once the NitroFS busy bit (+0x0c bit zero) clears.
 * Position and byte count are published under the existing critical section. */
void func_02083be8(Unk02083954State *state)
{
    s32 busy;
    if (data_021749b8.unk_730 == 0)
        busy = (state->unk_04c->words[3] & 1) != 0;
    else
        busy = 0;
    if (busy != 0) return;
    func_020821e0();
    state->unk_050 = 0;
    state->unk_001 = 1;
    state->unk_064 += state->unk_074 / state->unk_058;
    state->unk_068 = state->unk_074;
    state->unk_06c = 0;
    func_020821f0();
}

/** Prefix a borrowed name with the configured path at global +0x528.
 * Rooted names use only its drive prefix; destination must have enough space. */
void func_02083ad4(char *path, const char *name)
{
    if (name == 0) {
        func_02015134(path, data_02174ee0);
    } else if (*(const s8 *)name == 0) {
        func_02015134(path, data_02174ee0);
    } else if (*(const s8 *)name == 92) {
        path[0] = ((s8 *)&data_021749b8)[0x528];
        path[1] = ((s8 *)&data_021749b8)[0x529];
        path[2] = 0;
    } else if (((const s8 *)name)[1] == ':') {
        path[0] = 0;
    } else {
        func_02015134(path, data_02174ee0);
    }
    if (name != 0) func_0201524c(path, name);
}

/** Seek in request blocks; origins 0, 2 and 1 mean start, end and current.
 * Clamp to the request span before translating to the underlying byte offset. */
s32 func_02083ffc(Unk02083954State *state, s32 offset, s32 origin)
{
    s32 position = 0;
    if (state == 0) {
        func_02083a50(0, data_02147248);
        return 0;
    }
    func_020821e0();
    if (origin == 0) position = offset;
    else if (origin == 2) position = state->unk_060 + offset;
    else if (origin == 1) position = state->unk_064 + offset;
    if (position >= state->unk_060) position = state->unk_060;
    if (position <= 0) position = 0;
    state->unk_064 = position;
    func_020821f0();
    func_0200bf14(state->unk_04c, state->unk_080 + state->unk_064 * state->unk_058, 0);
    return state->unk_064;
}

/** Queue fewer than 0x100000 blocks into caller-owned storage. Diagnostic
 * literals 02147278..021472d8 identify invalid handle, count and buffer cases. */
s32 func_020840c0(Unk02083954State *state, s32 count, void *buffer)
{
    if (state == 0) { func_02083a50(0, data_02147278); return 0; }
    if (count < 0) { func_02083a50((u32)state, data_02147290); return 0; }
    if (buffer == 0) { func_02083a50((u32)state, data_021472b4); return 0; }
    if (count >= 0x100000) { func_02083a50((u32)state, data_021472d8); return 0; }
    if (state->unk_050 == 2) return 0;
    if (count == 0) { state->unk_001 = 1; return 0; }
    func_020821e0();
    state->unk_06c = count;
    state->unk_074 = state->unk_06c * state->unk_058;
    state->unk_050 = 1;
    state->unk_054 = buffer;
    state->unk_001 = 2;
    func_020821f0();
    return state->unk_06c;
}

/** Change block units, preserving the byte position. The original accepts
 * signed multiples of 32 and leaves zero-divisor handling to the provider. */
void func_02084238(Unk02083954State *state, s32 size)
{
    s32 position;
    if (state == 0) { func_02083a50(0, data_0214734c); return; }
    if (size % 32 != 0) { func_02083a50(0, data_02147364); return; }
    position = state->unk_064 * state->unk_058;
    state->unk_058 = size;
    state->unk_060 = state->unk_05c / state->unk_058 + (state->unk_05c % state->unk_058 > 0);
    state->unk_064 = position / state->unk_058;
    state->unk_068 = state->unk_06c * state->unk_058;
}

/** Reserve the first free NITROCI record and open a file or borrow a parsed
 * archive file handle. Strings 021471a0..02147224 identify failure cases. */
Unk02083954State *func_02083e24(const char *name, s32 unused, s32 mode)
{
    char path[512];
    s32 file, offset, size, length;
    s32 i;
    Unk02083954State *state, *cursor;
    if (name == 0) { func_02083a50(0, data_021471a0); return 0; }
    if (mode != 0) { func_02083a50(0, data_021471c8); return 0; }
    cursor = data_021749b8.records;
    for (i = 0; i < 10; i++, cursor++) {
        state = cursor;
        if (cursor->unk_000 == 0) break;
    }
    if (i == 10) { func_02083a50(0, data_021471f0); return 0; }
    state->unk_07c = i;
    func_02083ad4(path, name);
    if (func_02083da4(name, &file, &offset, &size) == 1) {
        state->unk_04c = (Unk02083954File *)file;
        state->unk_080 = offset;
        length = size;
    } else {
        func_0200ba88(&state->unk_004);
        state->unk_04c = &state->unk_004;
        if (func_0200bd68(&state->unk_004, path) == 0) {
            func_02083a50(0, data_02147224);
            return 0;
        }
        state->unk_080 = 0;
        length = state->unk_04c->words[10] - state->unk_04c->words[9];
    }
    state->unk_05c = length;
    state->unk_058 = 2048;
    state->unk_060 = state->unk_05c / state->unk_058 + (state->unk_05c % state->unk_058 > 0);
    state->unk_064 = 0;
    state->unk_054 = 0;
    state->unk_06c = 0;
    state->unk_068 = 0;
    state->unk_001 = 0;
    state->unk_000 = 1;
    state->unk_050 = 0;
    return state;
}

/** Returns the size of the file named by the already-built NitroFS path. An
 * archive member reports its size directly from the parser at sp+0; otherwise
 * the path is opened and the span between the context's +0x24/+0x28 words is
 * returned, or 0 when the open fails. */
s32 func_02084318(const char *path)
{
    Unk02083954File file;
    s32 arg1;
    s32 arg2;
    s32 parsedSize;
    s32 size;

    if (func_02083da4(path, &arg1, &arg2, &parsedSize) == 1) {
        size = parsedSize;
    } else {
        func_0200ba88(&file);
        if (func_0200bd68(&file, path) == 0)
            return 0;
        size = file.words[10] - file.words[9];
        func_0200bdb0(&file);
    }
    return size;
}
