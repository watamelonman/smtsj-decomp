#ifndef SDK_0208E1F0_H
#define SDK_0208E1F0_H

#include "types.h"

/** Borrowed view of the module work area at data_02175ce8.
 *  Only the members read by this unit are represented; the +0x1e member is a
 *  halfword count, +0x18 and +0x20 are words. The provider owns the storage;
 *  these helpers add no lifetime guarantee. The +0x32/+0x33 bytes are mode
 *  flags, the word at +0x34 blocks func_0208e8f0 when equal to one, and
 *  +0x58..+0x78 are the sequencer words
 *  read by the playback helpers. */
typedef struct Sdk0208e1f0Work {
    u8 pad_00[0x18];
    u32 unk_18;
    u16 pad_1c;
    u16 unk_1e;
    u32 unk_20;
    u32 pad_24;
    u32 unk_28;
    u8 pad_2c[6];
    u8 unk_32;
    u8 unk_33;
    u32 unk_34;
    u64 startTick;
    s16 *samples[2];
    u32 offset;
    u32 blocks;
    u32 muted;
    u32 unk_54;
    volatile u32 unk_58;
    volatile u32 unk_5c;
    volatile s32 unk_60; /* re-read by the alarm handler before each increment */
    u32 unk_64;
    u32 unk_68;
    u32 unk_6c;
    u32 unk_70;
    u64 baseTick;
    float volume;
} Sdk0208e1f0Work;

extern Sdk0208e1f0Work data_02175ce8;

/** Returns the address of the singleton work area. */
Sdk0208e1f0Work *func_0208e1f0(void);
/** Allocates size bytes through the NitroSDK heap provider func_02052fe0. */
void *func_0208f008(u32 size);
/** Releases an allocation through the NitroSDK heap provider func_02053000. */
void func_0208f014(void *allocation);
/** Forwards to the CRI sound subsystem teardown func_0208dcb0. */
void func_0208f038(void);
/** Empty function; the original contains only a return. */
void func_0208f2b4(void);
/** Returns the word at +0x20 of the work area. */
u32 func_0208fa3c(Sdk0208e1f0Work *work);
/** Returns the halfword count at +0x1e of the work area. */
u16 func_0208fa44(Sdk0208e1f0Work *work);
/** Returns the word at +0x18 of the work area. */
u32 func_0208fa4c(Sdk0208e1f0Work *work);

/** Borrowed two-slot record. The provider cycles the signed index modulo two
 *  at 0208fa9c..0208fab0 and retains ownership of the record. */
typedef struct Sdk0208e1f0Slots {
    u8 pad_00[0x88];
    u32 slots[2];
    s32 index;
} Sdk0208e1f0Slots;

/** Forward the three words supplied at 0211151c..02111528 to func_0208e9cc. */
void func_0208f044(const char *path, u32 keyMask, u32 flags);
/** Release through func_02090024 and return the saved address in r4, no longer valid for access. */
void *func_0208f154(void *block);
/** Release through func_0201fb2c and return the saved address in r4, no longer valid for access. */
void *func_0208f2b8(void *block);
/** Request size bytes through the func_0208f008 tail target. */
void *func_0208f2cc(u32 size);
/** Return the allocation to the func_0208f014 tail target. */
void func_0208f2d8(void *block);
/** Request size bytes through the func_0208f008 tail target. */
void *func_02090018(u32 size);
/** Return the allocation to the func_0208f014 tail target. */
void func_02090024(void *block);
/** Read the word at +0x88 selected by the provider index at +0x90 (0 or 1). */
u32 func_0208fe58(const Sdk0208e1f0Slots *record);

/** Select VRAM bank B only when the singleton word at +0x54 equals one, otherwise bank A. */
void *func_0208e554(void);
/** Stop timers for channels 0 and 1 plus alarm 0 when work +0x32 is
 *  nonzero, or for channel 0 alone when zero. Send sound command 27 with
 *  the same channel mask, then flush. */
void func_0208e3a8(void);
/** Start the deferred playback hand-off once VCOUNT reaches the blank window. */
void func_0208e500(void);
/** Return zero if work +0x34 is one, func_02053800(0, mask) finds no newly pressed bits, or
 *  work +0x33 is set; otherwise one. The scaled tick quotient it computes
 *  cannot change the result. */
u32 func_0208e8f0(u32 mask);
/** Report whether L, R, SELECT and START are all held on input device 0.
 *  Always return zero while work +0x33 is set. See sdk_020535cc.h. */
u32 func_0208e964(Sdk0208e1f0Work *work);
/** Set mode zero before CRI teardown and the final call to func_0208ef28. */
void func_0208f020(void);
/** Return zero for null, otherwise read the +0x20 word through func_0208fa3c. */
u32 func_0208f188(Sdk0208e1f0Work *work);
/** Return zero for null, otherwise read the +0x1e count through func_0208fa44. */
u16 func_0208f1a0(Sdk0208e1f0Work *work);
/** Return zero for null, otherwise read the +0x18 word through func_0208fa4c. */
u32 func_0208f1b8(Sdk0208e1f0Work *work);
/** Return zero for null, otherwise read the value selected from +0x20 and +0x28 through func_0208fa54. */
u32 func_0208f1d0(Sdk0208e1f0Work *work);
/** Return zero for null, otherwise read the indexed slot through func_0208fe58. */
u32 func_0208f278(const Sdk0208e1f0Slots *record);
/** Return the original work address saved in r4 across cleanup by func_0208f8d4. */
Sdk0208e1f0Work *func_0208f314(Sdk0208e1f0Work *work);

/** Release a non-null work area after cleanup; null is ignored. */
void func_0208f168(Sdk0208e1f0Work *work);
/** Return 1 only when func_0208fa78 reports exactly one, otherwise 0. */
u32 func_0208f1e8(Sdk0208e1f0Work *work);
/** Return 1 only when func_0208fbb0 reports exactly one, otherwise 0. */
u32 func_0208f20c(Sdk0208e1f0Work *work);
/** Forward the destination, halfword pitch and filter mode. Return 1 on conversion success. */
u32 func_0208f230(Sdk0208e1f0Work *work, void *dst, u32 pitch, u32 mode);
/** Return 1 only when func_0208fe18 reports exactly one, otherwise 0. */
u32 func_0208f254(Sdk0208e1f0Work *work);
/** Decode into the caller's PCM buffer and report whether func_0208fe68 returned one. */
u32 func_0208f290(Sdk0208e1f0Work *work, s16 *dst);
/** Select a 0/0x80/0x100 value from the +0x20 and +0x28 work words. */
u32 func_0208fa54(Sdk0208e1f0Work *work);
/** Log the module version string, then build one object from source and context. */
u32 func_0208f050(void *object, void *source, u32 context);

#endif
