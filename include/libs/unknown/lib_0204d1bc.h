#ifndef LIB_0204D1BC_H
#define LIB_0204D1BC_H
#include "types.h"
#include "libs/unknown/lib_02049998.h"

/** Borrowed selector object; only the identifier word is read by this unit.
 *  Bits 16..23 of it are the group compared by func_0204d24c, while the 12-byte
 *  entry table at +0x34 belongs to the 02049bac provider. */
typedef struct Unk04d1bcObject {
    u32 id;
} Unk04d1bcObject;

/** Borrowed singleton prefix: the selection word written by func_0204d200 sits
 *  at +0xa1c. The storage belongs to the 0204bb9c context provider. */
typedef struct Unk04d1bcCtx {
    u8 pad_0000[0xa1c];
    u32 unk_0a1c;
} Unk04d1bcCtx;

/** Provider-owned selection context; func_0204d1bc also stores into it. */
extern Unk04d1bcCtx *data_0215eea4;

/** Stores the caller's word in the selection context; no storage is retained. */
void func_0204d200(u32 value);

/** Returns the word last stored at context +0xa1c. */
u32 func_0204d214(void);

/** Reports whether the object's mapped entry equals type selector 1. */
s32 func_0204d350(Unk04d1bcObject *object, s32 argument);

/** Reports whether the object's mapped entry equals type selector 2. */
s32 func_0204d360(Unk04d1bcObject *object, s32 argument);

/** Reports whether the object's mapped entry equals type selector 3. */
s32 func_0204d370(Unk04d1bcObject *object, s32 argument);

/** Reports whether the object's mapped entry equals type selector 4. */
s32 func_0204d380(Unk04d1bcObject *object, s32 argument);

/** Forwards the borrowed work to the 02049998 tagged-record test. */
s32 func_0204d414(const Unk049998Work *work);

/** Forwards the borrowed work and bit index to the 02049998 packed-bit test. */
s32 func_0204d420(const Unk049998Work *work, s32 bit);

#endif
