/* Partial CRI codec work-area view. The offsets come from the original ARM
 * loads and stores in this translation unit (0x02079ea0..0x0207a8d0); the
 * remaining bytes stay opaque until another function establishes them. */
#include "types.h"

typedef struct Cri02079ea0Work {
    s16 unk_000;    /* halfword cleared by 0207a278 */
    u8 unk_002[6];
    void *unk_008;  /* record owned by this work area, detached by 0207a278 */
    u8 unk_00c;
    s8 unk_00d;     /* signed byte returned by 0207a720 */
    s8 unk_00e;     /* signed byte returned by 0207a6fc */
    u8 unk_00f;
    u32 unk_010;    /* word returned by 0207a730 */
    u32 unk_014;    /* word returned by 0207a6f4 */
    u32 unk_018;    /* word returned by 0207a738 */
    u8 unk_01c[8];
    s16 unk_024;    /* signed halfword returned by 0207a740 */
    u8 unk_026[2];
    s32 unk_028;    /* word returned by 0207a748 */
    s32 unk_02c;    /* word returned by 0207a750, zero for a null work area */
    s32 unk_030;    /* word returned by 0207a760 */
    s32 unk_034;    /* word returned by 0207a768 */
    u8 unk_038[4];
    u32 unk_03c;    /* word returned by 0207a6e4 and 0207a120 */
    s32 unk_040;    /* current position used by 0207a120 */
    u8 unk_044[0x34];
    void (*unk_078)(void *, s32 *, s32 *, s32 *); /* installed by 0207a6d8 */
    void *unk_07c;  /* context stored alongside unk_078 by 0207a6d8 */
    void (*unk_080)(void *, u32, u32); /* installed by 0207a1ac */
    void *unk_084;  /* context for unk_080, also installed by 0207a1ac */
    s32 unk_088;    /* stream offset advanced by 0207a150 */
    s32 unk_08c;    /* stream offset advanced by 0207a150 */
    u8 unk_090[8];
    s16 unk_098;    /* signed halfword returned by 0207a6ec */
    u8 unk_09a[0x0c];
    s16 unk_0a6;    /* first value exchanged with the +8 record by 0207a78c/0207a7bc */
    s16 unk_0a8;    /* second value exchanged by 0207a78c/0207a7bc */
    s16 unk_0aa;    /* third value exchanged by 0207a78c/0207a7bc */
    u8 unk_0ac[4];
    s16 unk_0b0[2]; /* first interleaved pair read/written by 0207a78c/0207a7bc */
    s16 unk_0b4[2]; /* second interleaved pair read/written by 0207a78c/0207a7bc */
    void *unk_0b8;  /* handle forwarded by 02079ea0, 02079f24 and 02079ec4 */
    s32 unk_0bc;    /* value stored by 02079ec4 */
    s32 unk_0c0;    /* value / 96 stored by 02079ec4 */
    s32 unk_0c4;    /* word returned by 0207a770 */
    u8 unk_0c8[0x10]; /* byte block cleared by 0207a16c */
    s16 unk_0d8;    /* signed halfword returned by 0207a778 */
    s16 unk_0da[11]; /* 0207a780 index array; extent from the 0xf0-byte record
                      * stride in 0207a1ac (0xda..0xf0) */
} Cri02079ea0Work;

/* Module-wide registration block at data_02172534. The counter at +0x8 is
 * incremented by 02079f48 and the word at +0x18 is stored by 0207a0bc and
 * read back by 0207a0cc. */
typedef struct Cri02079ea0Global {
    u8 unk_000[8];
    u32 unk_008;
    u8 unk_00c[0xc];
    void *unk_018;
} Cri02079ea0Global;

/* Four callback slots at data_02172524..0x02172534. 02079f24 reads slot +0,
 * 02079ea0 reads slot +8 and 02079f0c reads slot +0xc; the neighbouring unit
 * cri_02087ef8.c assigns those same slots (`data_02172524 = func_020880c8`,
 * etc.), so they are function pointers rather than data words. 02079ec4
 * forwards its second word to slot +4 and 02079ea0 forwards its second word
 * to slot +8, so those two slots take a handle plus a caller value. Slots
 * +0/+4/+8 return s32: the delinked wrappers end in `blx r2`/`blx r1`
 * followed by `pop {r3,pc}`, so the callback's r0 survives as the wrapper's
 * result, and the sibling units declare the same targets as s32
 * (libs/CRI/cri_0207c82c.c, libs/CRI/cri_02087ef8.c). */
typedef struct Cri02079ea0Callbacks {
    s32 (*unk_00)(void *handle);
    s32 (*unk_04)(void *handle, s32 value);
    s32 (*unk_08)(void *handle, s32 value);
    void (*unk_0c)(void *handle);
} Cri02079ea0Callbacks;

extern Cri02079ea0Global data_02172534;
extern Cri02079ea0Callbacks data_02172524;
extern char data_02145d48[];
extern void func_0207c1e0(const char *message);

/* Four 0xf0-byte work slots cleared by 0207a0dc; the record stride is fixed by
 * the setup loop in 0207a1ac. */
extern Cri02079ea0Work data_02172550[4];

/* The audio record API belongs to libs/CRI/cri_0208073c.c. An incomplete type
 * is enough here: this unit only forwards pointers supplied at +0x08. */
struct Unk0208073cRecord;
extern void func_0208073c(void);
extern void func_020808ac(struct Unk0208073cRecord *record);
extern void func_0208085c(struct Unk0208073cRecord *record, s16 *first,
                          s16 *second);
extern void func_02080890(struct Unk0208073cRecord *record, s16 *first,
                          s16 *second, s16 *third);
extern void func_02080838(struct Unk0208073cRecord *record,
                          const s16 *first, const s16 *second);
extern void func_02080880(struct Unk0208073cRecord *record, s16 first,
                          s16 second, s16 third);
extern void *func_020119c0(void *destination, int value, u32 size);
extern s32 func_0207a2b0(Cri02079ea0Work *self, const u8 *data, s32 arg2);

/** Stores value as the registration-block word at offset 0x18 (0207a0bc:
 * `ldr r1,=data_02172534; str r0,[r1,#24]; bx lr`). The cleanup path at
 * 0207a0dc passes zero to clear it; the block stays module-owned and the
 * function does not take ownership of value. */
void func_0207a0bc(void *value)
{
    data_02172534.unk_018 = value;
}

/** Installs the callback/context pair at offsets 0x78 and 0x7c (0207a6d8:
 * `str r1,[r0,#120]; str r2,[r0,#124]; bx lr`). The neighbouring setup
 * routine fills the same pair with its own handlers, and the caller
 * func_0207c868 passes a callback plus a record pointer as the context. The
 * work area is caller-owned; this only borrows it for the stores. */
void func_0207a6d8(Cri02079ea0Work *self,
                   void (*callback)(void *, s32 *, s32 *, s32 *),
                   void *context)
{
    self->unk_078 = callback;
    self->unk_07c = context;
}

/** Returns the word at offset 0x3c (0207a6e4: `ldr r0,[r0,#60]`). The work
 * area is borrowed; ownership stays with the caller. */
u32 func_0207a6e4(Cri02079ea0Work *self)
{
    return self->unk_03c;
}

/** Returns the signed halfword at offset 0x98 (0207a6ec: `ldrsh
 * r0,[r0,#152]`). The work area remains caller-owned. */
s32 func_0207a6ec(Cri02079ea0Work *self)
{
    return self->unk_098;
}

/** Returns the word at offset 0x14 (0207a6f4: `ldr r0,[r0,#20]`). The work
 * area is borrowed and no storage changes hands. */
u32 func_0207a6f4(Cri02079ea0Work *self)
{
    return self->unk_014;
}

/** Returns the signed byte at offset 0x0d (0207a720: `ldrsb r0,[r0,#13]`),
 * which is the first of the three format bytes following the state word. */
s32 func_0207a720(Cri02079ea0Work *self)
{
    return self->unk_00d;
}

/** Returns the constant 16 (0207a728: `mov r0,#16; bx lr`). No work area is
 * read; the original exposes the value as a plain entry point. */
s32 func_0207a728(void)
{
    return 16;
}

/** Returns the word at offset 0x10 (0207a730: `ldr r0,[r0,#16]`). The work
 * area is borrowed and remains caller-owned. */
u32 func_0207a730(Cri02079ea0Work *self)
{
    return self->unk_010;
}

/** Returns the word at offset 0x18 (0207a738: `ldr r0,[r0,#24]`). The work
 * area is borrowed and remains caller-owned. */
u32 func_0207a738(Cri02079ea0Work *self)
{
    return self->unk_018;
}

/** Returns the signed halfword at offset 0x24 (0207a740: `ldrsh
 * r0,[r0,#36]`). The work area remains caller-owned. */
s32 func_0207a740(Cri02079ea0Work *self)
{
    return self->unk_024;
}

/** Returns the word at offset 0x28 (0207a748: `ldr r0,[r0,#40]`). Caller
 * func_0207d7f0 forwards a borrowed provider pointer and treats the result as
 * a signed query value. No storage changes hands. */
s32 func_0207a748(Cri02079ea0Work *self)
{
    return self->unk_028;
}

/** Returns the word at offset 0x30 (0207a760: `ldr r0,[r0,#48]`). Caller
 * func_0207d81c forwards a borrowed provider pointer and treats the result as
 * a signed query value. No storage changes hands. */
s32 func_0207a760(Cri02079ea0Work *self)
{
    return self->unk_030;
}

/** Returns the word at offset 0x34 (0207a768: `ldr r0,[r0,#52]`). Caller
 * func_0207d82c forwards a borrowed provider pointer and treats the result as
 * a signed query value. No storage changes hands. */
s32 func_0207a768(Cri02079ea0Work *self)
{
    return self->unk_034;
}

/** Returns the signed word at offset 0xc4 (0207a770: `ldr r0,[r0,#196]`).
 * Caller func_0207d83c tests the result for a positive value before querying
 * the following accessors. The work area remains caller-owned. */
s32 func_0207a770(Cri02079ea0Work *self)
{
    return self->unk_0c4;
}

/** Returns the signed halfword at offset 0xd8 (0207a778: `ldrsh
 * r0,[r0,#216]`). Caller func_0207d83c uses it only after 0207a770 reports a
 * positive value. The work area remains caller-owned. */
s32 func_0207a778(Cri02079ea0Work *self)
{
    return self->unk_0d8;
}

/** Returns the signed halfword at offset 0xda plus two bytes per index
 * (0207a780: `add r0,r0,r1,lsl #1; ldrsh r0,[r0,#218]`). Caller func_0207d884
 * forwards a caller-supplied index under the same guard as 0207a778. The
 * array extent is given by the 0xf0-byte record stride in 0207a1ac, so valid
 * indices are 0..10; the function performs no bounds check. */
s32 func_0207a780(Cri02079ea0Work *self, s32 index)
{
    return self->unk_0da[index];
}


/** Reads the registration word at +0x18 (0207a0cc: `ldr r0,=data_02172534;
 * ldr r0,[r0,#24]`). It is the getter twin of 0207a0bc; the word stays
 * module-owned and is cleared by 0207a0dc. */
void *func_0207a0cc(void)
{
    return data_02172534.unk_018;
}

/** Increments the registration counter at +0x8 and reports success
 * (02079f48: `ldr r2,[r1,#8]; add r2,r2,#1; str r2,[r1,#8]` followed by a
 * zero return). Caller 02079f64 uses it to lazily initialise the subsystem,
 * so the zero means "initialised"; nothing reads the incremented value here. */
s32 func_02079f48(void)
{
    data_02172534.unk_008 = data_02172534.unk_008 + 1;
    return 0;
}

/** Returns the byte at +0xe, or reports an error and returns -1 for a null
 * pointer (0207a6fc: `cmp r0,#0; ldrsbne r0,[r0,#14]; popne`, else
 * `bl func_0207c1e0(data_02145d48); mvn r0,#0`). Callers such as 0207ccb0
 * compare the result against zero, so it is a signed channel/format value. */
s32 func_0207a6fc(Cri02079ea0Work *self)
{
    if (self != 0)
        return self->unk_00e;

    func_0207c1e0(data_02145d48);
    return -1;
}

/** Returns the signed word at +0x2c, or zero when the work pointer is null
 * (0207a750: `cmp r0,#0; moveq r0,#0; ldrne r0,[r0,#44]`). Caller
 * func_0207d800 declares `extern s32 func_0207a750(void *)` and propagates
 * the result, so the query word is signed; no storage changes hands. */
s32 func_0207a750(Cri02079ea0Work *self)
{
    if (self == 0)
        return 0;

    return self->unk_02c;
}

/** Advances the two stream offsets at +0x8c and +0x88 by the third argument
 * (0207a150: `ldr/add/str` for +0x8c then the same for +0x88). The function
 * is installed as the context callback at +0x80 by 0207a1ac, whose slot is
 * typed `void (*)(void *, u32, u32)` in libs/CRI/cri_0207a8d0.c, and invoked
 * from 0207ac9c as `(context, r1, r2)`; only the context and r2 are used, so
 * the middle argument is kept for the callback prototype. The offsets are
 * signed fields, hence the conversion of the unsigned callback delta. */
void func_0207a150(Cri02079ea0Work *self, u32 unused, u32 delta)
{
    self->unk_08c += (s32)delta;
    self->unk_088 += (s32)delta;
}

/** Forwards the work handle at +0xb8 and the caller's value to callback slot
 * +8 when the handle is present (02079ea0: `ldr r0,[r0,#184]; cmp r0,#0;
 * popeq`, then `ldr r2,[data_02172524,#8]; blx r2`; r1 is left untouched as
 * the callback's second argument). The slot returns s32, so the callback's r0
 * is propagated as this function's result; the zero handle path returns the
 * already-zero r0. Caller 0207c9c0 stores the value at +0x8 and tail-calls
 * this function, and libs/CRI/cri_0207c82c.c declares and returns the s32
 * result. The handle is borrowed, not owned. */
s32 func_02079ea0(Cri02079ea0Work *self, s32 value)
{
    void *handle = self->unk_0b8;

    if (handle != 0)
        return data_02172524.unk_08(handle, value);

    /* The compare left the null handle (zero) in r0, so the delinked
     * `popeq` returns it directly without a fresh move. */
    return (s32)handle;
}

/** Forwards the work handle at +0xb8 to callback slot +0 when it is present
 * (02079f24: `ldr r0,[r0,#184]; cmp r0,#0; popeq`, then
 * `ldr r1,[data_02172524]; blx r1`). The slot returns s32, so the callback's
 * r0 is propagated as this function's result; the zero handle path returns
 * the already-zero r0. 0207c9e8 tail-calls this function and
 * libs/CRI/cri_0207c82c.c declares and returns the s32 result. The handle
 * stays caller-owned. */
s32 func_02079f24(Cri02079ea0Work *self)
{
    void *handle = self->unk_0b8;

    if (handle != 0)
        return data_02172524.unk_00(handle);

    /* The compare left the null handle (zero) in r0, so the delinked
     * `popeq` returns it directly without a fresh move. */
    return (s32)handle;
}

/** Forwards its argument to callback slot +0xc (02079f0c: `ldr
 * r1,=data_02172524; ldr r1,[r1,#12]; blx r1`). Caller 0207ad3c passes the
 * work pointer, so the slot receives that same borrowed pointer unchanged. */
void func_02079f0c(Cri02079ea0Work *self)
{
    data_02172524.unk_0c(self);
}

/** Reports the current stream position triple and returns the word at +0x3c
 * (0207a120: reads +0x8c, then +0x40/+0x8c, then +0x18/+0x88, and finally
 * +0x3c). It is installed as the +0x78 provider callback by 0207a1ac, whose
 * invoke site passes the three output pointers (`r1..r3`). The callback's
 * first argument is the borrowed work area; the outputs are caller-owned. */
s32 func_0207a120(Cri02079ea0Work *self, s32 *first, s32 *second, s32 *third)
{
    *first = self->unk_08c;
    *second = self->unk_040 - self->unk_08c;
    *third = self->unk_018 - self->unk_088;
    return self->unk_03c;
}

/** Releases the record at +0x08 and clears the work area (0207a278: detaches
 * the pointer, calls 020808ac on it, fills 0xf0 bytes with zero through
 * 020119c0, then clears the halfword at +0). 0xf0 is the work-record stride
 * established by the 0207a1ac slot walk. The trailing halfword store only
 * repeats the clear because the original does `strh r0,[r4]` with r0 = 0;
 * See DEC-047. A null work pointer returns immediately; the work area and its
 * record are caller-owned. */
void func_0207a278(Cri02079ea0Work *self)
{
    struct Unk0208073cRecord *record;

    if (self == 0)
        return;

    record = self->unk_008;
    self->unk_008 = 0;
    func_020808ac(record);
    func_020119c0(self, 0, 0xf0);
    self->unk_000 = 0;
}

/** Resets the status and position fields used by the provider (0207a16c:
 * clears the word at +0xc4, the halfword at +0xd8, and the first two entries
 * of the +0xda array to -128, then clears the 16-byte block at +0xc8). -128
 * is the only value the original writes to those entries, so its meaning is
 * not otherwise established. The setup routine 0207a1ac calls it before
 * returning the work area, and 0207a690 calls it before parsing a stream
 * header. All storage is caller-owned. */
void func_0207a16c(Cri02079ea0Work *self)
{
    self->unk_0c4 = 0;
    self->unk_0d8 = 0;
    self->unk_0da[0] = -128;
    self->unk_0da[1] = -128;
    __builtin__clear(self->unk_0c8, sizeof(self->unk_0c8));
}

/** Validates a stream header and starts decoding (0207a690: after 0207a16c
 * resets the work area, the first two header bytes are combined big-endian
 * and must equal 0x8000; otherwise -1 is returned. On success it forwards the
 * work area, header and third argument to 0207a2b0 and returns its result).
 * `data` must hold at least two readable bytes; the work area stays
 * caller-owned. */
s32 func_0207a690(Cri02079ea0Work *self, const u8 *data, s32 arg2)
{
    u16 header;

    func_0207a16c(self);
    header = (u16)((data[0] << 8) | data[1]);
    if (header != 0x8000)
        return -1;

    return func_0207a2b0(self, data, arg2);
}

/** Copies two interleaved pairs and three values out of the record at +0x08
 * (0207a78c: calls 0208085c with the pairs at +0xb0/+0xb4, then 02080890 with
 * the values at +0xa6/+0xa8/+0xaa). Caller 0207d8dc forwards the borrowed
 * provider, so this only updates caller-owned provider fields. */
void func_0207a78c(Cri02079ea0Work *self)
{
    func_0208085c(self->unk_008, self->unk_0b0, self->unk_0b4);
    func_02080890(self->unk_008, &self->unk_0a6, &self->unk_0a8,
                  &self->unk_0aa);
}

/** Submits two interleaved pairs and three values to the record at +0x08
 * (0207a7bc: calls 02080838 with the pairs at +0xb0/+0xb4, then 02080880
 * with the values at +0xa6/+0xa8/+0xaa). Caller 0207d8ec forwards the
 * borrowed provider; no storage changes hands. */
void func_0207a7bc(Cri02079ea0Work *self)
{
    func_02080838(self->unk_008, self->unk_0b0, self->unk_0b4);
    func_02080880(self->unk_008, self->unk_0a6, self->unk_0a8,
                  self->unk_0aa);
}

/** Resets the module state and every work slot (0207a0dc: calls 0208073c to
 * clear the four audio records, increments the registration counter through
 * 02079f48, clears the 0x3c0 bytes at data_02172550, then clears the module
 * registration word by calling 0207a0bc with zero). All cleared storage is
 * module-owned. */
void func_0207a0dc(void)
{
    func_0208073c();
    func_02079f48();
    __builtin__clear(data_02172550, sizeof(data_02172550));
    func_0207a0bc(0);
}

/** Stores a value and its /96 quotient in the work area (02079ec4: when the
 * handle at +0xb8 is non-null, forwards it and the value to callback slot +4;
 * then stores the value at +0xbc and `value / 96` at +0xc0). The division is
 * the signed `smull` by 0x2aaaaaab with a four-bit shift. Caller 0207c9d4
 * declares the entry as s32, but the original leaves only the division's
 * sign scratch in r0, so the function has no defined result. See DEC-047.
 * The handle is borrowed, not owned. */
void func_02079ec4(Cri02079ea0Work *self, s32 value)
{
    if (self->unk_0b8 != 0)
        data_02172524.unk_04(self->unk_0b8, value);

    self->unk_0bc = value;
    self->unk_0c0 = value / 96;
}
