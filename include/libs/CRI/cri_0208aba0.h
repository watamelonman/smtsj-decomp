#ifndef LIBS_CRI_CRI_0208ABA0_H
#define LIBS_CRI_CRI_0208ABA0_H

#include "types.h"

/** Borrowed view of the process-wide CRI state at data_02148da8.
 *
 * Only offset 0x10 is observed by this unit: func_0208ae44 loads it and passes
 * the result to func_0208d2fc, and func_0208af40 treats it as the same voice
 * work area through func_0208d2d8/func_0208d244. The remaining bytes stay
 * opaque because another unit owns the complete layout. */
typedef struct Cri0208aba0State {
    u8 pad_000[0x10];
    void *unk_010;  /* voice work area pointer, see cri_0208d1fc.h */
} Cri0208aba0State;

/** Callback/dispatch shape proven by func_0208c7b0: the original loads a
 * function pointer from the context object and calls it with the incoming two
 * registers unchanged (`blx r2`), so the handler keeps the context and the
 * second argument. The second argument is opaque here; the callback triples
 * store a small mode word in it. */
typedef void (*Cri0208aba0Handler)(void *context, s32 argument);

typedef struct Cri0208aba0Object Cri0208aba0Object;
typedef struct Cri0208aba0Record Cri0208aba0Record;

/** Borrowed view of one 12-byte play slot in the two-element array at entry
 * +0x18.
 *
 * Evidence: func_0208be60 clears exactly two 12-byte elements at +0x18, and
 * func_0208b4fc fills an element's +0 word with the play object it also stores
 * in the entry's +0x00 table and its +0x08 word with the ACSFDR record created
 * by func_0208c7cc. func_0208b944 passes the element address to func_0208c260,
 * which reads the record at element +0x08. The byte at +0x04 is the signed
 * slot state: func_0208c39c sets it to 3, func_0208c1b4 sets 2 and
 * func_0208bac8/func_0208c5f8 compare it with 1/0 (`ldrsb`). The byte at
 * +0x05 is the signed command: func_0208c1b4/func_0208c39c copy their fourth
 * argument into it and func_0208c424 switches on it. The two bytes at +0x06
 * are not observed. */
typedef struct Cri0208aba0Slot {
    Cri0208aba0Object *unk_000; /* +0x00: play object, also in the entry slot table */
    s8 unk_004;                 /* +0x04: slot state; 2 after func_0208c1b4, 3 after func_0208c39c */
    s8 unk_005;                 /* +0x05: slot command byte; func_0208c424 switches on it */
    u8 pad_006[2];
    Cri0208aba0Record *unk_008; /* +0x08: ACSFDR record created by func_0208c7cc */
} Cri0208aba0Slot;

/** Borrowed view of the 40-byte start-parameter block at entry +0x30.
 *
 * Evidence: func_0208b8f4 (the "ACSSND_StartFname" path, see its message
 * literal) clears the word at +0x30, copies the caller's file name into the
 * 0x100-byte buffer whose address sits at +0x34, then hands the whole block to
 * func_0208bf54. func_0208c0fc switches on the +0x30 word (0..4) and forwards
 * the remaining words to the current play object's method table, so the block
 * is the command plus its argument pairs. func_0208be60 clears the full 40
 * bytes with one memset. */
typedef struct Cri0208aba0StartArgs {
    s32 unk_000;    /* +0x30: start mode, cleared by func_0208b8f4; selects the
                     * vtable method in func_0208c0fc (0..4) */
    char *unk_004;  /* +0x34: destination of the copied file name; also the
                     * single argument of the method called for mode 0 */
    s32 unk_008;    /* +0x38: first argument for mode 2 */
    s32 unk_00c;    /* +0x3c: second argument for mode 2 */
    s32 unk_010;    /* +0x40: first argument for mode 3 */
    s32 unk_014;    /* +0x44: second argument for mode 3 */
    s32 unk_018;    /* +0x48: first argument for mode 4 */
    s32 unk_01c;    /* +0x4c: second argument for mode 4 */
    s32 unk_020;    /* +0x50: second argument for mode 1 */
    s32 unk_024;    /* +0x54: third argument for mode 1 */
} Cri0208aba0StartArgs;

/** Borrowed view of the 0xe0-byte CRI provider entry allocated by
 * func_0208b4a0.
 *
 * Offsets come from the instructions in this translation unit: +0x00..+0x0f is
 * the four-slot table walked by func_0208b0c4 and cleared by func_0208b420;
 * its elements [2] and [3] (+0x08/+0x0c) double as the current and previous
 * play object, which func_0208c4c4 refreshes from the slot array and
 * func_0208ba58/func_0208b944 dispatch through,
 * +0x10/+0x14 are the current and previous play-slot indices used by
 * func_0208c4c4 and by the two index queries below, +0x18 holds the two 12-byte
 * play slots that func_0208be60 clears, +0x30 is the start-parameter block, +0x58
 * is the state flag tested by func_0208b8ec, +0x9c/+0xa0 are the AHX mode word
 * and the AHX availability word tested by func_0208bc08/func_0208bb60, +0xa8 is
 * the slot count read by func_0208bcfc and the loops, +0x94 is the signed state
 * byte returned by func_0208bac0, +0xac is the byte flag written by
 * func_0208c41c, the words at +0xb0..+0xc0 are the five provider setter fields,
 * +0xc8 is the AHX offset table and +0xcc/+0xd0 the AHX position and its dirty
 * word, and +0xdc is the handler invoked by func_0208c7b0. The entry is
 * caller/provider owned; this unit only reads or writes the listed fields. */
typedef struct Cri0208aba0Entry {
    void *unk_000[4]; /* +0x00 slot table: func_0208b0c4 walks it, func_0208b420 clears it */
    s32 unk_010;      /* +0x10 current play-slot index (func_0208c4c4, func_0208b944);
                       * func_0208ae80 also stores the ACSVHL work pointer here,
                       * see DEC-548 */
    s32 unk_014;      /* +0x14 previous play-slot index (func_0208c4c4, func_0208bf54) */
    Cri0208aba0Slot unk_018[2]; /* +0x18 two play slots, cleared by func_0208be60 */
    Cri0208aba0StartArgs unk_030; /* +0x30 start-parameter block */
    s32 unk_058;    /* state flag: 0 before setup, 1 after func_0208b4fc */
    s32 unk_05c;    /* second state flag, cleared with +0x58 by func_0208b868 */
    s32 unk_060;    /* cleared by func_0208be60 */
    s32 unk_064;    /* cleared by func_0208be60 */
    s32 unk_068;    /* pause flag stored by func_0208b9ac, tested by func_0208c4c4 */
    s32 unk_06c;    /* word compared with 1 by func_0208c4c4 */
    s32 unk_070;    /* cleared by func_0208be60 */
    s32 unk_074;    /* AHX work-buffer base in func_0208bb60 (advanced by 0x1800
                     * per slot); on the process-wide state the same word is the
                     * ACSSVR reference count of func_0208ae80/func_0208af40,
                     * see DEC-549 */
    s32 unk_078;    /* ACSSVR setup flag on the process-wide state (func_0208ae80,
                     * func_0208af40); func_0208b4fc stores a buffer pointer here
                     * in an entry, see DEC-549 */
    s32 unk_07c;    /* cleared by func_0208b420 */
    void (*unk_080)(void *context); /* pre-update hook called by func_0208b31c; cleared by func_0208b420 */
    void *unk_084;                  /* context passed to unk_080 */
    void (*unk_088)(s32 argument); /* post-update hook called by func_0208b31c; cleared by func_0208b420 */
    s32 unk_08c;                    /* argument passed to unk_088; func_0208c6c0
                                     * also reads it as the AHX sub-block count */
    u8 pad_090[4];
    s8 unk_094;     /* signed state byte returned by func_0208bac0 */
    u8 pad_095[7];
    s32 unk_09c;    /* AHX mode word: 1 selects the AHX paths in
                     * func_0208bc98/func_0208bd34/func_0208c6c0 and is compared
                     * with 1 by func_0208bcfc */
    s32 unk_0a0;    /* AHX availability word: zero makes func_0208bb60 and
                     * func_0208bc08 log "Can't use AHX." */
    s32 unk_0a4;
    s32 unk_0a8;    /* value returned by func_0208bcfc when not paused; also the
                     * slot count bounding the loops in func_0208b868/func_0208b9ac,
                     * the wrap point in func_0208c4c4 and the index limit in
                     * func_0208bc98/func_0208bd34 */
    s8 unk_0ac;     /* byte flag written by func_0208c41c (callers pass 0/1) */
    u8 pad_0ad[3];
    s32 unk_0b0;    /* first setter word, written by func_0208bb38 */
    s32 unk_0b4;    /* second setter word, written by func_0208bb40 */
    s32 unk_0b8;    /* third setter word, written by func_0208bb48 */
    s32 unk_0bc;    /* fourth setter word, written by func_0208bb50 */
    s32 unk_0c0;    /* fifth setter word, written by func_0208bb58 */
    s32 unk_0c4;    /* output volume stored by func_0208bac8 (ACSSND_SetOutVol) */
    void *unk_0c8;  /* +0xc8: AHX sub-block offset table filled by func_0208b4fc and
                     * indexed by func_0208c6c0 */
    s32 unk_0cc;    /* AHX playback offset; func_0208c6c0 adds it to every
                     * sub-block position and func_0208bd98 accumulates into it */
    s32 unk_0d0;    /* word set to 1 by func_0208bd98 and cleared by
                     * func_0208bdb0; func_0208bdc0 tests it before updating a slot */
    s32 unk_0d4;    /* cleared by func_0208be60 */
    s32 unk_0d8;    /* cleared by func_0208be60 */
    Cri0208aba0Handler unk_0dc; /* handler invoked by func_0208c7b0 */
} Cri0208aba0Entry;

/** Borrowed view of the object reached through the entry's +0x08 word,
 * dispatched by func_0208ba20, func_0208b944 and func_0208ba58.
 *
 * Evidence: the original loads the entry word at +0x08 (or a play slot's +0
 * word, which func_0208b4fc fills with the same pointer), dereferences it to
 * get a vtable pointer at +0 of the object and then calls a vtable entry with
 * the object as the only argument. The rest of the object stays opaque because
 * only those calls are observed here. */
typedef struct Cri0208aba0Object {
    void **vtable; /* +0x00 method table of the slot object */
} Cri0208aba0Object;

/** Borrowed view of the method table used by the object queries. Methods at
 * +0x24, +0x28 and +0x40 are called with the slot object as their only
 * argument: +0x24 by func_0208ba20, +0x28 by func_0208b944/func_0208ba58 (whose
 * results are compared with 0 and 3) and +0x40 by func_0208bc98/func_0208bd34
 * (whose result is forwarded as a provider context). func_0208c0fc adds the
 * command methods +0x08..+0x18, func_0208c424 the +0x1c/+0x20 pause pair and
 * func_0208c6c0 the position methods +0x2c (single) and +0x34 (AHX sub-block).
 */
typedef struct Cri0208aba0ObjectVtable {
    /* setup, func_0208b4fc: (object, three-word argument block at sp+12,
     * work buffer, work size); a zero result is the "Failed" path */
    s32 (*unk_000)(Cri0208aba0Object *object, s32 *args, u8 *work, s32 size);
    void (*unk_004)(Cri0208aba0Object *object); /* stop/teardown, func_0208b868 */
    void (*unk_008)(Cri0208aba0Object *object, void *argument); /* mode 0, func_0208c0fc */
    void (*unk_00c)(Cri0208aba0Object *object, void *first, s32 second,
        s32 third); /* mode 1, func_0208c0fc */
    void (*unk_010)(Cri0208aba0Object *object, s32 first, s32 second); /* mode 2 */
    void (*unk_014)(Cri0208aba0Object *object, s32 first, s32 second); /* mode 3 */
    void (*unk_018)(Cri0208aba0Object *object, s32 first, s32 second); /* mode 4 */
    void (*unk_01c)(Cri0208aba0Object *object); /* func_0208c424 slot state 2 */
    void (*unk_020)(Cri0208aba0Object *object, s32 paused); /* pause, func_0208b9ac/func_0208c4c4 */
    s32 (*unk_024)(Cri0208aba0Object *object);
    s32 (*unk_028)(Cri0208aba0Object *object);
    void (*unk_02c)(Cri0208aba0Object *object, s32 position); /* non-AHX position, func_0208c6c0 */
    u8 pad_030[0x4];
    void (*unk_034)(Cri0208aba0Object *object, s32 index, s32 position); /* AHX sub-block position, func_0208c6c0 */
    u8 pad_038[0x8];
    void *(*unk_040)(Cri0208aba0Object *object);
} Cri0208aba0ObjectVtable;

/** Borrowed prefix view of the caller-owned CRI record read by the accessors
 * func_0208c828 and func_0208c830 and configured by func_0208c850.
 *
 * Observed fields: the signed byte at +0 is the record state (compared against
 * 0 and 1 by callers of func_0208c828, and set to 1 or 2 by func_0208c850);
 * +0x04 is derived by func_0208cab8 in func_0208c850; +0x08/+0x0c are cleared
 * and +0x10/+0x14 store the two trailing arguments of func_0208c850; +0x18 is
 * the mode byte func_0208cd30 reads; +0x1c is used arithmetically as a
 * length/offset multiplier and is set to the original's -960 by
 * func_0208c1b4/func_0208ca20; func_0208c850 saves the old +0x24 into +0x28
 * before storing the new start; +0x2c..+0x40 hold the two callback triples that
 * func_0208ca20 clears. Whether every caller passes the same record type is not
 * established, so the fields are not given descriptive names. */
typedef struct Cri0208aba0Record {
    s8 unk_000;     /* signed status byte returned by func_0208c828 */
    u8 pad_001[3];
    s32 unk_004;    /* result of func_0208cab8, stored by func_0208c850 */
    s32 unk_008;    /* cleared by func_0208c850 */
    s32 unk_00c;    /* cleared by func_0208c850 */
    s32 unk_010;    /* fourth argument of func_0208c850 */
    s32 unk_014;    /* fifth argument of func_0208c850 */
    s8 unk_018;     /* mode byte read by func_0208cd30; cleared by func_0208ca20 */
    u8 pad_019[3];
    s32 unk_01c;    /* word returned by func_0208c830; length set by func_0208c838 */
    s32 unk_020;    /* word produced by func_0208c838 from func_0208cd30 */
    s32 unk_024;    /* length source func_0208c8c8 feeds back into func_0208c838 */
    s32 unk_028;    /* previous unk_024, saved by func_0208c850 */
    Cri0208aba0Handler unk_02c; /* first callback handler dispatched by func_0208cf3c */
    void *unk_030;              /* context passed to unk_02c */
    s32 unk_034;                /* second argument passed to unk_02c */
    Cri0208aba0Handler unk_038; /* second callback handler dispatched by func_0208cf68 */
    void *unk_03c;              /* context passed to unk_038 */
    s32 unk_040;                /* second argument passed to unk_038 */
} Cri0208aba0Record;

/** Borrowed view of the callback record filled in by func_0208ca00.
 *
 * Evidence: every call site (func_0208c1b4, func_0208c260, func_0208c39c)
 * passes the address of func_0208c7b0 as the second argument, the provider
 * entry as the third and a small mode word as the fourth, and the original
 * stores them at +0x2c/+0x30/+0x34. The record is reached as field +8 of the
 * 0xc-byte entry array record at entry +0x18. Only these three words are
 * observed here, so the prefix stays opaque. */
typedef struct Cri0208aba0Callback {
    u8 pad_000[0x2c];
    void (*handler)(void *context); /* +0x2c: func_0208c7b0 at every call site */
    void *context;                  /* +0x30: provider entry supplied by callers */
    s32 mode;                       /* +0x34: small command/mode word */
    void (*handler2)(void *context); /* +0x38: second triple, func_0208c7b0 too */
    void *context2;                  /* +0x3c: same context as the first triple */
    s32 mode2;                       /* +0x40: small command/mode word */
} Cri0208aba0Callback;

/** Borrowed view of the 40-byte sound-creation parameter block passed to
 * func_0208afe8, func_0208b4fc and the work-size query func_0208b10c.
 *
 * Evidence: func_0208b4fc copies the whole block into entry +0x80 with one
 * struct copy (ldm/stm of ten words) and both functions use the same fields
 * to size the per-slot work area: +0x00 plus one multiplies the rounded block
 * length, +0x08 is divided by 1000, +0x04 scales the non-+0x24 path, and
 * +0x0c (when +0x1c is set) or +0x10 multiplies the per-slot length. +0x18 == 1
 * selects two play slots instead of one, +0x1c == 1 adds the +0xc8 offset
 * table of +0x0c words, +0x20 == 1 reserves 0x1800 bytes per slot at +0x74.
 * +0x14 is copied but never read here. */
typedef struct Cri0208aba0Config {
    s32 unk_000; /* block count minus one */
    s32 unk_004; /* channel-like multiplier for the non-+0x24 path */
    s32 unk_008; /* rate-like value, divided by 1000 */
    s32 unk_00c; /* sub-block count when +0x1c is set */
    s32 unk_010; /* multiplier when +0x1c is clear */
    s32 unk_014;
    s32 unk_018; /* 1: two play slots */
    s32 unk_01c; /* 1: AHX mode (entry +0x9c after the copy) */
    s32 unk_020; /* 1: AHX buffers (entry +0xa0 after the copy) */
    s32 unk_024; /* selects the fixed-size length formula */
} Cri0208aba0Config;

/* Wrapper that brackets the voice work-area release with the lock pair. */
void func_0208ae30(void);

/* Provider wrappers that run a provider entry point between the empty lock
 * pair: func_0208aba0 forwards a file name, func_0208abf8 the pause flag,
 * func_0208ac28 returns the provider result and func_0208ad78/func_0208ada0
 * take the entry alone. */
void func_0208aba0(Cri0208aba0Entry *entry, const char *fileName);
void func_0208abf8(Cri0208aba0Entry *entry, s32 argument);
s32 func_0208ac28(Cri0208aba0Entry *entry);
void func_0208ac58(Cri0208aba0Entry *entry, s32 argument);
void func_0208ad78(Cri0208aba0Entry *entry);
void func_0208ada0(Cri0208aba0Entry *entry);

/* Invokes the handler stored at entry +0xdc when both the entry and the
 * handler are non-null, forwarding the second argument unchanged. */
void func_0208c7b0(Cri0208aba0Entry *entry, s32 argument);

/* Empty lock/unlock brackets: the original instructions are only `bx lr`.
 * Wrappers in this and neighbouring CRI units call them around provider work. */
void func_0208ae78(void);
void func_0208ae7c(void);

/* Provider accessors and setters; see libs/CRI/cri_0208aba0.c. */
void *func_0208b418(Cri0208aba0State *state);
Cri0208aba0Entry *func_0208b4a0(Cri0208aba0Entry *entry, u32 size);
void func_0208b420(Cri0208aba0Entry *entry);
s32 func_0208b458(Cri0208aba0Entry *entry);
s32 func_0208ba20(Cri0208aba0Entry *entry);
s32 func_0208bcfc(Cri0208aba0Entry *entry);
void func_0208b0c4(Cri0208aba0Entry *owner, Cri0208aba0Entry *entry);
void *func_0208adc8(Cri0208aba0Entry *entry, s32 index);
void func_0208b4e8(Cri0208aba0Entry *entry);
s32 func_0208b8ec(Cri0208aba0Entry *entry);
s8 func_0208bac0(Cri0208aba0Entry *entry);
void func_0208bb38(Cri0208aba0Entry *entry, s32 value);
void func_0208bb40(Cri0208aba0Entry *entry, s32 value);
void func_0208bb48(Cri0208aba0Entry *entry, s32 value);
void func_0208bb50(Cri0208aba0Entry *entry, s32 value);
void func_0208bb58(Cri0208aba0Entry *entry, s32 value);
void func_0208bd98(Cri0208aba0Entry *entry, s32 delta);
void func_0208c41c(Cri0208aba0Entry *entry, s32 flag);
void func_0208c814(Cri0208aba0Record *record);
s8 func_0208c828(Cri0208aba0Record *record);
s32 func_0208c830(Cri0208aba0Record *record);
void func_0208c838(Cri0208aba0Record *record, s32 value);

/* Interworking tail-call thunks onto the provider entry points; the argument
 * block is forwarded untouched. See libs/CRI/cri_0208aba0.c. */
void func_0208abd0(Cri0208aba0Entry *entry);
void func_0208abc4(Cri0208aba0Entry *entry, const char *fileName);
void func_0208abec(Cri0208aba0Entry *entry);
void func_0208ac1c(Cri0208aba0Entry *entry, s32 argument);
s32 func_0208ac4c(Cri0208aba0Entry *entry);
void func_0208ac7c(Cri0208aba0Entry *entry, s32 argument);
void func_0208ac88(Cri0208aba0Entry *entry, s32 value);
void func_0208acac(Cri0208aba0Entry *entry, s32 value);
void func_0208acb8(Cri0208aba0Entry *entry, s32 value);
void func_0208acdc(Cri0208aba0Entry *entry, s32 value);
void func_0208ace8(Cri0208aba0Entry *entry, s32 value);
void func_0208ad0c(Cri0208aba0Entry *entry, s32 value);
void func_0208ad18(Cri0208aba0Entry *entry, s32 value);
void func_0208ad3c(Cri0208aba0Entry *entry, s32 value);
void func_0208ad48(Cri0208aba0Entry *entry, s32 value);
void func_0208ad6c(Cri0208aba0Entry *entry, s32 value);
void func_0208ad94(Cri0208aba0Entry *entry);

/* Provider-forwarding thunks and record setters; see
 * libs/CRI/cri_0208aba0.c. */
void func_0208adbc(Cri0208aba0Entry *entry);
void *func_0208adf4(Cri0208aba0Entry *entry, s32 index);
s32 func_0208ae00(Cri0208aba0Entry *entry);
s32 func_0208ae24(Cri0208aba0Entry *entry);
void func_0208ae60(void);
void func_0208ae6c(void);
void func_0208b31c(Cri0208aba0Entry *entry);
s32 func_0208b46c(Cri0208aba0Entry *entry);
void func_0208b494(const char *message);
void func_0208bdb0(Cri0208aba0Entry *entry);
void func_0208c8c8(Cri0208aba0Record *record);
s32 func_0208cf3c(Cri0208aba0Record *record);
s32 func_0208cf68(Cri0208aba0Record *record);
void func_0208ca00(Cri0208aba0Callback *callback, void (*handler)(void *context),
    void *context, s32 mode);
void func_0208ca10(Cri0208aba0Callback *callback, void (*handler)(void *context),
    void *context, s32 mode);

/* M2-T952 provider queries. Their purposes follow the ROM's own error strings:
 * func_0208b8f4, func_0208b944, func_0208ba58, func_0208bc98 and func_0208bd34
 * are the bodies of ACSSND_StartFname, ACSSND_Stop, ACSSND_GetStat,
 * ACSSND_GetAdxt and ACSSND_GetAixp; func_0208c7cc is ACSFDR_Create. The
 * neutral linker names stay the func_ symbols. See
 * libs/CRI/cri_0208aba0.c. */
void func_0208b8f4(Cri0208aba0Entry *entry, const char *fileName);
void func_0208b944(Cri0208aba0Entry *entry);
s32 func_0208ba58(Cri0208aba0Entry *entry);
void *func_0208bc98(Cri0208aba0Entry *entry, s32 index);
void *func_0208bd34(Cri0208aba0Entry *entry, s32 index);
s32 func_0208c758(Cri0208aba0Entry *entry);
Cri0208aba0Record *func_0208c7cc(Cri0208aba0Record *record, u32 size);
s32 func_0208cab8(Cri0208aba0Record *record, s32 from, s32 to, s32 divisor);

/* M2-T953 provider update, teardown and voice-control bodies. func_0208b9ac
 * and func_0208bac8 are ACSSND_Pause and ACSSND_SetOutVol (their ROM error
 * strings); see libs/CRI/cri_0208aba0.c. */
void func_0208b398(Cri0208aba0Entry *owner, Cri0208aba0Entry *entry);
void func_0208b868(Cri0208aba0Entry *entry);
void func_0208b9ac(Cri0208aba0Entry *entry, s32 paused);
void func_0208bac8(Cri0208aba0Entry *entry, s32 volume);
void func_0208c39c(Cri0208aba0Entry *entry, Cri0208aba0Slot *slot, s32 length,
    s32 slotByte, s32 start);
void func_0208c4c4(Cri0208aba0Entry *entry);
void func_0208c850(Cri0208aba0Record *record, s32 start, s32 divisor,
    s32 value10, s32 value14);

/* M2-T954 owner finish, AHX attach/detach, record reset and slot dispatch.
 * func_0208af40, func_0208bb60, func_0208bc08 and func_0208bdc0 are the
 * ACSSVR_Finish, ACSSND_AttachAhx, ACSSND_DetachAhx and ACSSND_ApplyAllVol
 * bodies (their ROM error strings); the remaining entries are the internal
 * record and slot helpers they and func_0208b398 use. The neutral linker names
 * stay the func_ symbols. See libs/CRI/cri_0208aba0.c. */
void func_0208af40(Cri0208aba0Entry *entry);
void func_0208bb60(Cri0208aba0Entry *entry);
void func_0208bc08(Cri0208aba0Entry *entry);
void func_0208bdc0(Cri0208aba0Entry *entry);
void func_0208c0fc(Cri0208aba0Entry *entry, Cri0208aba0StartArgs *args);
void func_0208c1b4(Cri0208aba0Entry *entry, Cri0208aba0Slot *slot, s32 value,
    s32 mode);
void func_0208c424(Cri0208aba0Entry *entry, Cri0208aba0Slot *slot);
void func_0208c548(Cri0208aba0Entry *entry);
void func_0208c5f8(Cri0208aba0Entry *entry);
void func_0208c6c0(Cri0208aba0Entry *entry, Cri0208aba0Slot *slot);
void func_0208ca20(Cri0208aba0Record *record);

/* M2-T955 server setup, sound creation, entry reset, slot start and record
 * step. func_0208ae80 and func_0208afe8 are the ACSSVR_Init and
 * ACSSVR_CreatSnd bodies (their ROM error strings); func_0208be60 resets an
 * entry, func_0208c260 starts one play slot and func_0208c8ec advances an
 * ACSFDR record by one frame. The neutral linker names stay the func_
 * symbols. See libs/CRI/cri_0208aba0.c. */
s32 func_0208ae80(Cri0208aba0Entry *entry);
Cri0208aba0Entry *func_0208afe8(Cri0208aba0Entry *owner,
    Cri0208aba0Config *config,
    u8 *buffer, u32 size);
void func_0208be60(Cri0208aba0Entry *entry);
void func_0208c260(Cri0208aba0Entry *entry, Cri0208aba0Slot *slot, s32 value,
    s32 mode);
void func_0208c8ec(Cri0208aba0Record *record);

#endif
