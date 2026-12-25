#ifndef LIB_0204D1BC_H
#define LIB_0204D1BC_H
#include "types.h"
#include "libs/unknown/lib_02049998.h"

/** Borrowed selector object.  The identifier word is read here, the halfword at
 *  +0x1d8 is read by func_0204d3fc, and the 12-byte entry table at +0x34 belongs
 *  to the 02049bac provider.  Bits 16..23 of the identifier are the group compared
 *  by func_0204d24c.  Storage stays with the game-side selection provider. */
typedef struct Unk04d1bcObject {
    u32 id;
    u8 pad_0004[0x1d8 - 4];
    u16 field_1d8;
} Unk04d1bcObject;

/** Borrowed singleton prefix: the selection word written by func_0204d200 sits
 *  at +0xa1c; func_0204d1bc writes the state word at +0x08 and the two
 *  halfwords at +0x0c/+0x0e. The storage belongs to the 0204bb9c context provider. */
typedef struct Unk04d1bcCtx {
    u8 pad_0000[0x8];
    u32 unk_0008;
    u16 unk_000c;
    u16 unk_000e;
    u8 pad_0010[0xa1c - 0x10];
    u32 unk_0a1c;
} Unk04d1bcCtx;

/** Provider-owned selection context; func_0204d1bc also stores into it. */
extern Unk04d1bcCtx *data_0215eea4;

/** Forwards the value to the 0209e72c provider, then records state 2 and the
 *  two halfword arguments in the selection context. */
void func_0204d1bc(u32 value, u32 halfword_a, u32 halfword_b);

/** Maps an argument index 0..19 through a byte table; out-of-range gives 8. */
s32 func_0204d228(s32 index);

/** Reports whether the object's mapped entry type equals the supplied type. */
s32 func_0204d2f0(Unk04d1bcObject *object, s32 argument, s32 type);

/** Reports whether the object's mapped entry type is 0 or 2. */
s32 func_0204d320(Unk04d1bcObject *object, s32 argument);

/** Reports whether the object's mapped entry type is none of 1, 3 or 4. */
s32 func_0204d390(Unk04d1bcObject *object, s32 argument);

/** Reports whether the object's scaled value for selector 1 is at most the bound. */
s32 func_0204d46c(const Unk04d1bcObject *object, s32 bound);

/** Reports whether the object's 02049d80 value for selector 2 is at least the bound. */
s32 func_0204d48c(const Unk04d1bcObject *object, s32 bound);

/** Reports whether the +0x05 kind of the entry for the object's +0x1d8 id equals the value. */
s32 func_0204d4f0(const Unk04d1bcObject *object, s32 value);

/** Stores the caller's word in the selection context; no storage is retained. */
void func_0204d200(u32 value);

/** Returns the word last stored at context +0xa1c. */
u32 func_0204d214(void);

/** Maps a selection index through the data_0214346c table and evaluates the
 *  resulting entry selector on the borrowed object. */
s32 func_0204d2d8(const Unk04d1bcObject *object, s32 index);

/** Reports whether the object's mapped entry equals type selector 1. */
s32 func_0204d350(Unk04d1bcObject *object, s32 argument);

/** Reports whether the object's mapped entry equals type selector 2. */
s32 func_0204d360(Unk04d1bcObject *object, s32 argument);

/** Reports whether the object's mapped entry equals type selector 3. */
s32 func_0204d370(Unk04d1bcObject *object, s32 argument);

/** Reports whether the object's mapped entry equals type selector 4. */
s32 func_0204d380(Unk04d1bcObject *object, s32 argument);

/** Reports whether the mapped entry selector of the index evaluates positive. */
s32 func_0204d3cc(Unk04d1bcObject *object, s32 index);

/** Reports whether the mapped entry selector of the index evaluates negative. */
s32 func_0204d3e4(Unk04d1bcObject *object, s32 index);

/** Compares the borrowed object's +0x1d8 halfword with the supplied value. */
s32 func_0204d3fc(const Unk04d1bcObject *object, s32 value);

/** Forwards the borrowed work to the 02049998 tagged-record test. */
s32 func_0204d414(const Unk049998Work *work);

/** Forwards the borrowed work and bit index to the 02049998 packed-bit test. */
s32 func_0204d420(const Unk049998Work *work, s32 bit);

/** Reports whether the object's scaled value is at most the supplied bound. */
s32 func_0204d42c(const Unk04d1bcObject *object, s32 bound);

/** Reports whether the object's scaled value is at least the supplied bound. */
s32 func_0204d44c(const Unk04d1bcObject *object, s32 bound);

/** Reports whether the borrowed object has the supplied entry selector set. */
s32 func_0204d5e0(const Unk04d1bcObject *object, s32 selector);

/** Compares the mapped entry selector of the index with the supplied value. */
s32 func_0204d5f8(Unk04d1bcObject *object, s32 index, s32 value);

#endif
