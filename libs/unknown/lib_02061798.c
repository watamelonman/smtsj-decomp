#include "libs/unknown/lib_02061798.h"

/* Classifies a code read from the text slot (call site 0x020632d0). */
extern s32 func_0204f9fc(u32 code);
/* Prepares the singleton after its active flag is set (0x02065bf4). */
extern void func_02063a6c(Unk061798ResultB *result);
/* Decodes a terminated byte string into caller-owned font indices. */
extern s32 func_02061c28(u32 id, u16 *out, const s8 *text);

/* Provider contracts follow the argument registers in the calls below. */
extern s32 func_020bab80(void);
extern void func_0205a21c(Unk061798Object *object, u32 value);
extern void func_02059ec8(Unk061798Object *object, u32 value);
extern void func_02007e94(void);
extern u32 Unk0d297c_Unk_0d32ac(void *slot);
extern s32 func_0204f9d8(u32 code);
extern u8 func_0204f8c0(u32 code);

/* Providers used by the text setup, reset, strip and flag helpers below. */
extern void func_02008904(const void *source, void *destination, u32 size);
extern void func_02125f60(void *state, u32 pattern);
extern s32 func_0205fd10(Unk061798Object *object, const u16 *text);
extern s32 func_02062044(Unk061798Object *object);
extern void Unk0d297c_Unk_0d3250(Unk061798Stream *cursor, const u16 *text, s32 index);
extern void Unk0d297c_Unk_0d3290(void *slot, u32 value);
extern void Unk0d297c_PushU16(void *vec, u32 value);
extern s32 func_02062a88(s32 code, void *vec, Unk061798Stream *cursor);
extern void Unk0d297c_Unk_0d3200(void *buffer, u32 capacity);
extern s32 func_02060600(Unk061798Object *object, const u16 *text);
extern void func_02057e18(u32 alpha);
extern void func_02057df8(void);
extern void func_02057ddc(s32 value);
extern void func_02057524(s32 value);
extern void func_020572d8(void);
extern void func_02058f10(u32 format, u32 index, s32 x, s32 y,
                          s32 w, s32 h, s32 stride);
extern void func_020ba918(Unk061798ResultB *result);
extern void func_020bac48(void);
extern void func_020bab90(void);
extern void func_020bac34(s32 mode);

/* Appends a character code; returns the result object that func_02063a44
 * forwards (distinct from func_02063a50's singleton). */
extern Unk061798ResultA *func_02063954(const void *text, u32 code);
/* Large routine behind the func_0206569c wrapper; `mode` is the second
 * argument the wrapper fixes to -1. */
extern s32 func_020656ac(void *object, s32 mode);
/* Allocates a record from the arguments and stores mode at +0x28;
 * func_020629ac forwards its first, second and fourth arguments here. */
extern void *func_02060a48(u32 a, u32 b, u32 mode);
/* Frees the slot referenced by an object's +0x14 word (call site 0x02065b74
 * passes both render objects of the shared singleton). */
extern void func_02062a00(Unk061798Object *object);
/* Applies a mode to an object before func_020658b4 forwards its value. */
extern /* Applies the requested object mode; -1 suppresses the subsequent shared
 * state and provider updates (0x0206587c..0x02065898). */
void func_02065864(void *object, s32 mode);
/* Stores a value in its own module-level state (call site 0x020658b4). */
extern void func_020bac00(u32 value);
/* Looks up the message object for `message` (call sites 0x02065a7c and
 * 0x020a07dc pass small ids); returns null when the lookup fails. */
extern void *Unk095560_Unk_095778(s32 message);
/* Stores a value in its own module-level state (called by func_02065b98). */
extern void func_020babec(u32 value);
/* State helper called by func_0206541c and func_02065438 for their 0/1 and
 * 1/2 state pairs. */
extern void func_02065374(Unk061798ResultB *result);
/* Applies a flag after func_0206567c has cleared the singleton's text state. */
extern void func_0206563c(s32 flag);
/* Resets shared render state before func_02065c10 sets the new mode. */
extern void func_02065bc0(void);
/* Halfword fill used to clear the shared text buffer; r0 is the fill value,
 * r1 the destination and r2 the byte count. */
extern void func_02008644(u32 value, void *dst, u32 size);
/* Tests a per-device capability mask; callers treat non-zero as available. */
extern s32 func_02053800(u32 device, u32 mask);
/* Forwards the id 25 to the sound/command layer. */
extern void Unk0bc1a8_Unk_0bc9b4(u32 id);
/* Releases the pointer stored in the slot and clears it. */
extern void Unk0d297c_FreeSlot(void **slot);

/* The +4 word of this bss object is the shared result singleton. */
typedef struct Unk061798Bss {
    u32 unk_0000;
    Unk061798ResultB *unk_0004;
} Unk061798Bss;
extern Unk061798Bss data_0216b9a8;

/* Clears the four font-registry slot ids to -1 so func_020618cc reports them
 * as unused; the original walks the array with mla and entry size 56. The
 * target keeps that indexed mla loop instead of strength-reducing it to a
 * pointer walk, which is what -O4 does here, so the two loop options that
 * cause the rewrite are scoped off for this function. See DEC-029. */
#pragma push
#pragma opt_strength_reduction off
#pragma opt_rotateloops off
void func_02061798(void)
{
    u32 i;
    for (i = 0; i < 4; i++) {
        data_0216b4c0[i].unk_0020 = -1;
    }
}
#pragma pop

/* Returns the first borrowed record whose +0x20 id matches, or null when
 * none of the four slots match. Byte-stride lookup and array-index return
 * preserve the original indexed loop and pointer allocation. See DEC-031. */
#pragma push
#pragma opt_strength_reduction off
#pragma opt_rotateloops off
Unk061798Font *func_020618cc(u32 id)
{
    u32 i;
    for (i = 0; i < 4; i++) {
        Unk061798Font *entry = (Unk061798Font *)
            ((u8 *)data_0216b4c0 + i * sizeof(Unk061798Font));
        if (id == entry->unk_0020) {
            return &data_0216b4c0[i];
        }
    }
    return 0;
}
#pragma pop

/* Returns the +0x28 pointer of the font record selected by id; callers
 * dereference it (call site 0x020601f4). */
Unk061798FontData *func_0206190c(u32 id)
{
    return func_020618cc(id)->unk_0028;
}

/* Selects a font record by id; callers use the returned record's glyph table
 * directly (ldrh at +0 and at +2*index, call sites 0x02060210/0x020608a0). */
Unk061798Font *func_0206191c(u32 id)
{
    return func_020618cc(id);
}

/* Returns the 4-byte table entry at index-1 of the font record's +0x2c table,
 * or entry 0 when index-1 is at or above the signed count at +0x34. The caller
 * at 0x02061b3c reads bytes +2/+3 of the returned entry. */
u32 *func_02061928(u32 id, s32 index)
{
    s32 i = index;
    Unk061798Font *font = func_020618cc(id);
    i -= 1;
    if (i >= font->unk_0034) i = 0;
    return &font->unk_002c[i];
}

/* Returns a pointer to the first header byte of the font record selected by
 * the id in r0. */
u8 *func_02061950(u32 id)
{
    return &func_020618cc(id)->unk_0024;
}

/* Returns the first header byte of the font record selected by id; callers
 * use it as a glyph offset (call sites 0x02060c54/0x02060e50). */
u8 func_02061960(u32 id)
{
    return *func_02061950(id);
}

/* Returns the second header byte of the font record selected by the id in r0;
 * callers add it to a glyph advance (call site 0x02061b9c). */
u8 func_02061970(u32 id)
{
    return func_02061950(id)[1];
}

/* Returns the second header byte of the font record selected by the id in r0;
 * callers add it to a glyph advance (call site 0x02061b9c). The second
 * argument is unused here but is passed in r1 by func_02061ae4, matching the
 * original call setup. */
u8 func_020619f8(u32 id, s32 index)
{
    (void)index;
    return func_02061970(id);
}

/* Sets or clears bits of `mask` in the object's +0x4 word: the original
 * compares the third argument with 1 and emits OR when equal, otherwise
 * AND with the complement (call sites 0x020605c0/0x020605cc pass 0/1). */
void func_02061e98(Unk061798Object *object, u32 mask, s32 mode)
{
    if (mode == 1) {
        object->unk_0004 |= mask;
    } else {
        object->unk_0004 &= ~mask;
    }
}

/* Tests whether any bit of `mask` is set in the object's +0x4 word; callers
 * branch on the result (call sites 0x020605a8/0x020625a8/0x020632e4). */
s32 func_02061eb4(Unk061798Object *object, u32 mask)
{
    return (object->unk_0004 & mask) != 0;
}

/* Returns count times the object's glyph advance: func_02061960 supplies the
 * first header byte of the font record selected by the object's font id, and
 * the signed byte at +0x35 is added to it before the multiply. */
s32 func_0206232c(Unk061798Object *object, s32 count)
{
    s32 advance = func_02061960(object->unk_0028);
    advance += object->unk_0035;
    return count * advance;
}

/* Forwards the first, second and fourth arguments to func_02060a48 and drops
 * the third: callers set all four registers before calling (call sites
 * 0x02065f54/0x02066940/0x0211d5c0), and the original moves r3 into r2.
 * Returns the allocated record, or null when allocation failed. */
void *func_020629ac(u32 a, u32 b, u32 ignored, u32 c)
{
    void *result = func_02060a48(a, b, c);
    if (result == 0) return 0;
    return result;
}

/* Releases the object's +0x14 slot when the field is non-null and the state
 * word at +0xc is 1 or 3; func_02065b74 calls it on both singleton render
 * objects (call sites 0x02065b88/0x02065b90). */
void func_02062a00(Unk061798Object *object)
{
    if (object->unk_0014 == 0) return;
    if (object->unk_000c != 1 && object->unk_000c != 3) return;
    Unk0d297c_FreeSlot(&object->unk_0014);
}

/* Reads the font id at +0x28 of a render object and returns the +0x28 pointer
 * of the selected font record (call sites 0x02060614/0x02060a38/0x020620a8). */
Unk061798FontData *func_02062a2c(Unk061798Object *object)
{
    return func_0206190c(object->unk_0028);
}

/* True when the object's +0x10 word is neither 0 nor 1; the original tests
 * both values with `cmp #0; cmpne #1` and branches to a +1 return. */
s32 func_02062a3c(Unk061798Object *object)
{
    u32 value = object->unk_0010;
    switch (value) {
    case 0:
    case 1:
        return 0;
    default:
        return 1;
    }
}

/* Returns 1 when the object's +0x10 word is 2 or 3, else 0; the caller at
 * 0x02064224 returns early when the result is zero. The negated conjunction
 * keeps the original `cmp #2; cmpne #3` with predicated 0/1 results. */
s32 func_02062a5c(Unk061798Object *object)
{
    u32 value = object->unk_0010;
    if (value != 2 && value != 3) return 0;
    return 1;
}

/* True when the object's +0x10 word is zero; callers return early when the
 * result is non-zero (call site 0x02060b94). */
s32 func_02062a74(Unk061798Object *object)
{
    return object->unk_0010 == 0;
}

/* Clears the two halfwords at +0x4c and +0x4e of a render object; call site
 * 0x02063418 does this while resetting the object's text state. */
void func_02063490(Unk061798Object *object)
{
    object->unk_004e = 0;
    object->unk_004c = 0;
}

/* Stores the 32-bit value at +0x30 of a render object; callers use it to
 * update the active glyph record (call sites 0x02060318/0x02060550/0x02060654). */
void func_0206357c(Unk061798Object *object, u32 value)
{
    object->unk_0030 = value;
}

/* Stores the byte at +0x34 of a render object; callers store a mode
 * (0/1/2) or a count before advancing (call sites 0x02062634/0x02063640). */
void func_02063584(Unk061798Object *object, s8 value)
{
    object->unk_0034 = value;
}

/* Copies the signed byte at +0x81 of a render object into the byte at +0x34;
 * call sites 0x0206255c/0x0206258c/0x020636b8 use it to apply a stored mode. */
void func_0206358c(Unk061798Object *object)
{
    func_02063584(object, object->unk_0081);
}

/* Stores the 32-bit value at +0x48 of a render object; call site 0x02063e88
 * uses it to clear the field on the object's first pointer. */
void func_0206359c(Unk061798Object *object, u32 value)
{
    object->unk_0048 = value;
}

/* Clears the 1024-byte text buffer and re-points the descriptor at
 * data_0216b5a0 to it with a zero length; many callers reset the buffer
 * before appending (call sites 0x02067310/0x0206a2cc/0x02090d4c). */
void func_02063920(void)
{
    func_02008644(0, data_0216b5a8, sizeof(data_0216b5a8));
    data_0216b5a0.unk_0000 = data_0216b5a8;
    data_0216b5a0.unk_0004 = 0;
}

/* Tail wrapper that appends code 0x8001 to a text object and returns the
 * resulting record; call site 0x0206733c keeps it across a loop. */
Unk061798ResultA *func_02063a30(const void *text)
{
    return func_02063954(text, 0x8001);
}

/* Forwards a character append to func_02063954; callers keep the returned
 * pointer (call sites 0x0211c464/0x0211d8f8/0x0211d93c). */
Unk061798ResultA *func_02063a44(const void *text, u32 code)
{
    return func_02063954(text, code);
}

/* Returns the +4 word of data_0216b9a8, the shared result singleton; callers
 * test it for null before reading fields (call sites 0x020654d0/0x02065530). */
Unk061798ResultB *func_02063a50(void)
{
    return data_0216b9a8.unk_0004;
}

/* Returns the shared singleton through func_02063a50; callers read its fields
 * and treat null as "not initialised" (call sites 0x020641c8/0x0206545c). */
Unk061798ResultB *func_02063a60(void)
{
    return func_02063a50();
}

/* When device 0 reports mask 1, marks the object's +0x24 word as 1 and clears
 * its +0x2c word, then returns the query result; a zero query leaves the
 * object untouched and returns zero. The original keeps the result in r0
 * across the stores (call sites 0x02064150/0x0206418c/0x02064198). */
s32 func_02063f54(Unk061798Object *object)
{
    s32 result = func_02053800(0, 1);
    if (result == 0) return result;
    object->unk_0024 = 1;
    object->unk_002c = 0;
    return result;
}

/* Increments the shared singleton's +0x28 word and wraps it to zero once it
 * reaches 0xffff; the original keeps 0xffff in r1 across the compare. Call
 * site 0x02063b88 invokes it before func_020641f0. */
void func_020641c4(void)
{
    Unk061798ResultB *result = func_02063a60();
    s32 value = result->unk_0028 + 1;
    result->unk_0028 = value;
    if (value >= 0xffff) result->unk_0028 = 0;
}

/* Decrements the signed byte at +0x68 of the object, but only while the shared
 * singleton's render object makes func_0206557c return non-zero; it returns
 * without touching the object when func_0206557c returns zero. Caller
 * 0x02063b90 invokes it after func_020641c4. */
void func_020641f0(Unk061798Object *object)
{
    if (func_0206557c() == 0) return;
    if (object->unk_0068 > 0) object->unk_0068--;
}

/* True when the object's signed +0x68 byte is positive; call site 0x02064294
 * uses it to pick between two field updates. */
s32 func_020642a8(Unk061798Object *object)
{
    return object->unk_0068 > 0;
}

/* True when the object's +0x38 word is neither 1 nor 3; the original tests
 * both values with `cmp #1; cmpne #3` and branches to a +1 return. */
s32 func_0206431c(Unk061798Object *object)
{
    u32 value = object->unk_0038;
    switch (value) {
    case 1:
    case 3:
        return 0;
    default:
        return 1;
    }
}

/* True when the object's +0x44 word is neither 1 nor 3; same compare shape as
 * func_0206431c but on the +0x44 word. */
s32 func_0206433c(Unk061798Object *object)
{
    u32 value = object->unk_0044;
    switch (value) {
    case 1:
    case 3:
        return 0;
    default:
        return 1;
    }
}

/* Stores 2 at +0x8 and 5 at +0xc of the object; call site 0x02065488 resets
 * these before writing two bytes at +0x54/+0x55. */
void func_0206435c(Unk061798Object *object)
{
    object->unk_0008 = 2;
    object->unk_000c = 5;
}

/* Calls func_02065374 when the result's +0x6c word is 0 or 2 and returns
 * otherwise. The function address is loaded at 0x02065f20 for use as a
 * callback; the original keeps the word in r1 across the two compares. */
void func_0206541c(Unk061798ResultB *result)
{
    s32 state = result->unk_006c;
    if (state == 0 || state == 2) func_02065374(result);
}

/* Calls func_02065374 when the result's +0x6c word is 1 or 2 and returns
 * otherwise; the original keeps the word in r1 across the two compares and a
 * `popne`. */
void func_02065438(Unk061798ResultB *result)
{
    s32 state = result->unk_006c;
    if (state != 1 && state != 2) return;
    func_02065374(result);
}

/* Returns 1 when func_02063a50, the shared result singleton, exists; call
 * sites 0x0203bda4/0x020964b4 test the result. */
s32 func_0206552c(void)
{
    return func_02063a50() != 0;
}

/* Reads the render object at +0 of the shared result singleton and returns
 * func_02062a3c's answer for it; returns 0 when the singleton is absent. */
s32 func_0206557c(void)
{
    Unk061798ResultB *result = func_02063a50();
    if (result == 0) return 0;
    return func_02062a3c(result->unk_0000);
}

/* Returns the signed word at +0x5c of the shared result singleton, or 0 when
 * the singleton is absent (call site 0x0204b1a4 compares it with 1). */
s32 func_0206559c(void)
{
    Unk061798ResultB *result = func_02063a50();
    if (result == 0) return 0;
    return result->unk_005c;
}

/* Stores value at +0 of data_0216b9a8, the bss object behind the shared
 * singleton; call sites 0x020f7b4c/0x020f7b58 store a boolean. */
void func_02065604(u32 value)
{
    data_0216b9a8.unk_0000 = value;
}

/* Stores value at +0x1c of the func_02063a60 singleton; call sites
 * 0x020dfe1c/0x020dfe28 store a boolean. */
void func_02065614(u32 value)
{
    func_02063a60()->unk_001c = value;
}

/* Stores value at +0x20 of the func_02063a60 singleton; callers at
 * 0x020dfdfc/0x0211c4ac keep the argument in r4 across the call. */
void func_02065628(u32 value)
{
    func_02063a60()->unk_0020 = value;
}

/* Clears the +0x60 and +0x64 words of the func_02063a60 singleton, then
 * forwards the same zero to func_0206563c. The reused local keeps the zero in
 * r1, matching the original `mov r0, r1` before the call. */
void func_0206567c(void)
{
    Unk061798ResultB *result = func_02063a60();
    s32 zero = 0;
    result->unk_0060 = zero;
    result->unk_0064 = zero;
    func_0206563c(zero);
}

/* Tail wrapper for func_020656ac that fixes the second argument to -1; call
 * sites 0x0203c690/0x020d20dc/0x020dfe5c ignore the result. */
s32 func_0206569c(void *object)
{
    return func_020656ac(object, -1);
}

/* Tail wrapper for func_020658b4 that fixes both mode arguments to 1; call
 * site 0x021107fc passes the object held in r4. */
void func_020658a0(void *object)
{
    func_020658b4(object, 1, 1);
}

/* Applies `mode` to the object through func_02065864, then stores `value`
 * through func_020bac00 unless mode is -1. Call site 0x020658e4 forwards its
 * own first three arguments unchanged. */
void func_020658b4(void *object, s32 mode, u32 value)
{
    func_02065864(object, mode);
    if (mode == -1) return;
    func_020bac00(value);
}

/* Calls func_02063a60 with its result unused, then looks up the
 * message object for `message`; when the lookup succeeds it hands the object
 * to func_020656ac with mode -1. Call sites 0x020a07dc and 0x02065a7c pass
 * small message ids (4 and 13). */
void func_0206597c(s32 message)
{
    func_02063a60();
    void *object = Unk095560_Unk_095778(message);
    if (object == 0) return;
    func_020656ac(object, -1);
}

/* Releases both render objects of the func_02063a50 singleton through
 * func_02062a00 (the pointers at +0 and +4); does nothing when the singleton
 * is absent. Call sites 0x0204809c/0x0204813c and the two state setters
 * below call it. */
void func_02065b74(void)
{
    Unk061798ResultB *result = func_02063a50();
    if (result == 0) return;
    func_02062a00(result->unk_0000);
    func_02062a00(result->unk_0004);
}

/* Marks the func_02063a60 singleton's +0x50 word as state 2, clears its +0x5c
 * word, and forwards byte +0x90 of its render object to func_020babec. Its
 * only caller 0x02065884 is inside func_02065864. */
void func_02065b98(void)
{
    Unk061798ResultB *result = func_02063a60();
    result->unk_0050 = 2;
    result->unk_005c = 0;
    func_020babec(result->unk_0000->unk_0090);
}

/* Runs func_02065bc0 and then sets the +0x8, +0xc and +0x58 words of the
 * func_02063a50 singleton to 1; the original does not null-check the
 * singleton. */
void func_02065c10(void)
{
    func_02065bc0();
    Unk061798ResultB *result = func_02063a50();
    result->unk_0008 = 1;
    result->unk_000c = 1;
    result->unk_0058 = 1;
}

/* Moves the func_02063a50 singleton to state 3/5 and then releases its render
 * objects through func_02065b74; does nothing when the singleton is absent.
 * Call site 0x020a3ec4 runs it when func_02065cd0 reports state 1. */
void func_02065c30(void)
{
    Unk061798ResultB *result = func_02063a50();
    if (result == 0) return;
    result->unk_0008 = 3;
    result->unk_000c = 5;
    func_02065b74();
}

/* Moves the func_02063a50 singleton to state 4/5 and then releases its render
 * objects through func_02065b74; same null-check and tail as func_02065c30.
 * Call site 0x020a0804 follows a func_0206597c(4) message reset. */
void func_02065c58(void)
{
    Unk061798ResultB *result = func_02063a50();
    if (result == 0) return;
    result->unk_0008 = 4;
    result->unk_000c = 5;
    func_02065b74();
}

/* Moves the func_02063a50 singleton to state 3/0 and then releases its render
 * objects through func_02065b74; same null-check as func_02065c30 but the
 * second state word is cleared instead of set to 5. */
void func_02065c80(void)
{
    Unk061798ResultB *result = func_02063a50();
    if (result == 0) return;
    result->unk_0008 = 3;
    result->unk_000c = 0;
    func_02065b74();
}

/* Moves the func_02063a50 singleton to state 0/0, clears its +0x4c word and
 * reports id 25 through Unk0bc1a8_Unk_0bc9b4. The original keeps 25 in r0
 * after the two stores. */
void func_02065ca8(void)
{
    Unk061798ResultB *result = func_02063a50();
    if (result == 0) return;
    result->unk_0008 = 0;
    result->unk_004c = 0;
    Unk0bc1a8_Unk_0bc9b4(25);
}

/* Reports whether the singleton's render object is in state 1 at +0x3c; a
 * missing singleton counts as state 1. Call site 0x020a3ec4 uses the result
 * to decide whether to run func_02065c30. */
s32 func_02065cd0(void)
{
    Unk061798ResultB *result = func_02063a50();
    if (result == 0) return 1;
    return result->unk_0000->unk_003c == 1;
}

/* Provider contracts follow the register arguments at the calls below. */
extern void Unk0bc1a8_Unk_0bc504(void *object, u32 value);
extern s32 func_02053824(u32 device, u32 mask);
extern void Unk0bc1a8_Unk_0bc928(u32 id, u32 value, u32 mode);
extern void func_02060160(Unk061798Object *object);
extern void func_0205bb68(Unk061798Object *object);
extern void func_02060248(Unk061798Object *object);
extern void func_02061424(Unk061798Object *object);
extern void func_020ba964(s32 mode);

/* Dispatches only state 1 to the provider with value zero; the original
 * five-entry switch at 0x02063b58 establishes the accepted state range. */
void func_02063b4c(void *object, const u32 *state)
{
    switch (*state) {
    case 0: break;
    case 1: Unk0bc1a8_Unk_0bc504(object, 0); break;
    case 2: break;
    case 3: break;
    case 4: break;
    }
}

/* Sets the object's two flags and its child's +0x84 flag only when device
 * zero reports mask 0x400 (loads/stores at 0x02063f90..0x02063fb0). */
void func_02063f84(Unk061798Object *object)
{
    if (func_02053824(0, 0x400) == 0) return;
    object->unk_0024 = 1;
    object->unk_002c = 1;
    object->unk_0000->unk_0084 = 1;
}

extern void func_020ba9a4(void);
extern void func_020ba9e8(void);
extern void func_020baa6c(void);
extern void func_020baab4(void);
extern void func_020bab40(void);
extern void func_020bab64(void);
extern s32 func_020bac60(void);
extern s32 func_02060f40(void *object);
extern void func_02065dd8(void);

/* Polls device 0 for masks 0x20/0x40/0x10/0x80 (menu move) and 1/2 (confirm).
 * Mask 2 with singleton +0x64 state 1/2 raises +0x24 and restores the saved
 * menu value; otherwise +0x60 selects the last-entry jump. */
void func_02063fb8(Unk061798ResultB *result)
{
    s32 handled;

    if (func_02053800(0, 0x20) != 0) {
        func_020ba9a4();
        return;
    }
    if (func_02053800(0, 0x40) != 0) {
        func_020ba9e8();
        return;
    }
    if (func_02053800(0, 0x10) != 0) {
        func_020baa6c();
        return;
    }
    if (func_02053800(0, 0x80) != 0) {
        func_020baab4();
        return;
    }
    if (func_02053800(0, 1) != 0) return;
    if (func_02053800(0, 2) == 0) return;

    handled = 0;
    switch (result->unk_0064) {
    case 1:
        result->unk_0024 = 1;
        func_020bab64();
        handled = 1;
        break;
    case 2:
        if (func_020bac60() != 0) {
            result->unk_0024 = 1;
            func_020bab64();
            handled = 1;
        }
        break;
    }
    if (handled != 0) return;
    if (result->unk_0060 == 0) return;
    func_020bab40();
}

/* Advances the singleton while +8 is 1 and +0x1c is active. A positive +0x30
 * countdown ticks down and sets +0x18 when it expires; mode 1 polls device
 * mask 1, mode 2 runs the status helper and may consume confirm input. */
void func_020640c0(Unk061798ResultB *result)
{
    s32 status;

    if (result->unk_0008 != 1) return;
    if (result->unk_001c == 0) return;
    if (func_02060f40(result->unk_0000) == 0) return;
    if (result->unk_0030 > 0) {
        result->unk_0030 = result->unk_0030 - 1;
        if (result->unk_0030 == 0) result->unk_0018 = 1;
        return;
    }
    if (result->unk_0018 == 0) return;
    if (func_02062a74(result->unk_0000) != 0) return;
    switch (result->unk_0050) {
    case 1:
        if (func_02063f54((Unk061798Object *)result) != 0) return;
        func_02063f84((Unk061798Object *)result);
        return;
    case 2:
        status = func_020642bc((Unk061798Object *)result);
        if (status == 1) goto status_one;
        if (status != 3) goto tail;
        func_02063fb8(result);
        func_02063f54((Unk061798Object *)result);
        goto tail;
    status_one:
        func_02063f54((Unk061798Object *)result);
        return;
    tail:
        if (result->unk_0024 == 0) return;
        result->unk_0024 = 0;
        func_02065dd8();
        result->unk_0018 = 0;
        return;
    }
}

/* Sends command 25 with value 0xffff only while the shared singleton is
 * absent; the original always returns one (0x020654a0..0x020654bc). */
s32 func_02065498(void)
{
    if (data_0216b9a8.unk_0004 == 0)
        Unk0bc1a8_Unk_0bc928(25, 0xffff, 0);
    return 1;
}

/* Returns a borrowed halfword entry from the optional +0x30 font table.
 * As in 0x0206199c..0x020619b0, only the upper bound is clamped.
 * Volatile preserves the observed second table-pointer load; see DEC-030. */
u16 *func_02061980(u32 id, s32 index)
{
    volatile Unk061798Font *font = func_020618cc(id);
    if (font->unk_0030 == 0) return 0;
    index--;
    if (index >= font->unk_0034) index = 0;
    return &font->unk_0030[index];
}

/* Returns the font advance minus signed bearings from the optional table (+0x30). */
s32 func_020619b8(u32 id, s32 index)
{
    s32 advance = func_02061960(id);
    s8 *pair = (s8 *)func_02061980(id, index);
    if (pair != 0) advance -= pair[0] + pair[1];
    return advance;
}

/* Computes metric bounds from font header byte two and signed object byte +0x36. */
void func_02061ec8(Unk061798Object *object, Unk061798Metrics *out, s32 count, s32 offset)
{
    s32 advance = func_02061970(object->unk_0028);
    out->unk_0000 = count * (advance + object->unk_0036);
    out->unk_000c = out->unk_0008 + offset;
    out->unk_0004 = out->unk_0000 + advance;
}

/* Initializes a missing +0x14 slot, classifies its code and returns the
 * chosen provider result, tested by func_02063308 at 0x02063324/0x02063344. */
s32 func_020621c0(Unk061798Object *object)
{
    object->unk_0008 = 0;
    if (object->unk_0014 == 0) {
        func_02007e94();
    }
    if (func_0204f9d8(Unk0d297c_Unk_0d32ac(&object->unk_0014)) != 0) {
        return func_02062434(object);
    } else {
        return func_020623b8(object);
    }
}

/* Requires a singleton, its +0x4c flag, and its +8 state to be nonzero;
 * these three guards are explicit at 0x0206554c..0x02065574. */
s32 func_02065544(void)
{
    Unk061798ResultB *result = func_02063a50();
    if (result == 0) return 0;
    if (result->unk_004c == 0) return 0;
    return result->unk_0008 != 0;
}

/* Tears down a nullable object in provider order, including its optional
 * first pointer and +0x14 slot (calls at 0x020629d0..0x020629f8). */
void func_020629c4(Unk061798Object *object)
{
    if (object == 0) return;
    func_02060160(object);
    if (object->unk_0000 != 0) func_0205bb68(object->unk_0000);
    func_02060248(object);
    func_02062a00(object);
    func_02061424(object);
}

/* Releases the two borrowed render objects, then clears both shared references. */
void func_02063b08(Unk061798ResultB *result)
{
    result->unk_004c = 0;
    func_020629c4(result->unk_0000);
    result->unk_0000 = 0;
    func_020629c4(result->unk_0004);
    result->unk_0004 = 0;
    data_0216b9a8.unk_0004 = 0;
    data_0216b9a8.unk_0000 = 0;
}

/* Allows progress only when provider state, +0x5c and the +0x68 countdown permit it. */
s32 func_02064268(Unk061798Object *object)
{
    if (func_020bab80() != 0) return 0;
    if (object->unk_005c == 1) return 0;
    return func_020642a8(object) != 1;
}

/* Clears +0x58 and resets the active child in provider order shown at 0x02064394. */
void func_02064370(Unk061798ResultB *result)
{
    result->unk_0058 = 0;
    if (result->unk_0000->unk_003c == 0) return;
    func_0205a21c(result->unk_0000->unk_0000, 0);
    func_02059ec8(result->unk_0000->unk_0000, 0);
    func_02062140(result->unk_0000);
}

/* Clamps mode to three and updates both mode bytes only outside a transition
 * (+0x58). The (s8) cast keeps the original's untruncated byte stores. */
void func_02065454(u32 mode)
{
    Unk061798ResultB *result = func_02063a60();
    if (mode < 3) mode = 3;
    if (result->unk_0054 == mode) return;
    if (result->unk_0058 != 0) return;
    func_0206435c((Unk061798Object *)result);
    result->unk_0054 = mode;
    result->unk_0055 = (s8)mode;
}

/* Sets +0x70 once and clears +0x74 on first enable; zero disables without resetting the byte. */
void func_0206563c(s32 flag)
{
    Unk061798ResultB *result = func_02063a60();
    if (flag != 0) {
        if (result->unk_0070 != 0) return;
        result->unk_0070 = 1;
        result->unk_0074 = 0;
        return;
    }
    result->unk_0070 = 0;
}

/* Applies the requested object mode; -1 suppresses the subsequent shared
 * state and provider updates (0x0206587c..0x02065898). */
void func_02065864(void *object, s32 mode)
{
    Unk061798ResultB *result;
    func_020656ac(object, mode);
    result = func_02063a60();
    if (mode == -1) return;
    func_02065b98();
    func_020ba964(mode);
    func_020babec(result->unk_0000->unk_0090);
}

/* Copies the source text into the object's +0x14 slot. Commands classified by
 * func_0204f9d8 are expanded or skipped through func_02062a88; a 0xffff run
 * is unpacked as byte pairs until 0xfffe. Evidence: the 0xffff literal at
 * 0x020632bc and the PushU16 calls at 0x0206323c. */
void func_02063100(Unk061798Object *object, const u16 *text)
{
    Unk061798Stream cursor;
    s32 code;
    s32 skip;
    s32 i;
    s32 n;

    Unk0d297c_Unk_0d3250(&cursor, text, 0);
    object->unk_0018 = 0;
    if (func_0204f9fc(Unk0d297c_Unk_0d32ac(&cursor)) == 0) {
        do {
            code = Unk0d297c_Unk_0d32ac(&cursor);
            if (func_0204f9d8(code) == 1) {
                skip = func_02062a88(code, &object->unk_0014, &cursor);
                if (skip != 0) {
                    object->unk_0018 = object->unk_0018 - 1;
                    func_02063364((Unk061798Cursor *)&cursor, skip);
                } else {
                    Unk0d297c_Unk_0d3290(&object->unk_0014, code);
                    n = func_0204f8c0(code);
                    i = 0;
                    if (n > 0) {
                        do {
                            object->unk_0018 = object->unk_0018 + 1;
                            cursor.unk_0004 = cursor.unk_0004 + 1;
                            Unk0d297c_Unk_0d3290(&object->unk_0014, Unk0d297c_Unk_0d32ac(&cursor));
                            i = i + 1;
                        } while (i < n);
                    }
                }
                object->unk_0018 = object->unk_0018 + 1;
                cursor.unk_0004 = cursor.unk_0004 + 1;
            } else if (code == 0xffff) {
                u16 high;
                u16 low;
                cursor.unk_0004 = cursor.unk_0004 + 1;
                for (;;) {
                    code = Unk0d297c_Unk_0d32ac(&cursor);
                    if (code == 0xfffe || code == 0) {
                        break;
                    }
                    high = (code >> 8) & 0xff;
                    low = code & 0xff;
                    Unk0d297c_PushU16(&object->unk_0014, low);
                    if (high != 0) {
                        Unk0d297c_PushU16(&object->unk_0014, high);
                    }
                    cursor.unk_0004 = cursor.unk_0004 + 1;
                }
                cursor.unk_0004 = cursor.unk_0004 + 1;
            } else {
                Unk0d297c_PushU16(&object->unk_0014, code);
                cursor.unk_0004 = cursor.unk_0004 + 1;
            }
        } while (func_0204f9fc(Unk0d297c_Unk_0d32ac(&cursor)) == 0);
    }
    Unk0d297c_Unk_0d3290(&object->unk_0014, Unk0d297c_Unk_0d32ac(&cursor));
}

/* The slot reader supplies the code classified by the provider; a terminal
 * code selects state 2/3 according to object flag 1 (0x020632cc..0x020632f8). */
s32 func_020632c0(Unk061798Object *object)
{
    if (func_0204f9fc(Unk0d297c_Unk_0d32ac(&object->unk_0014)) != 0) {
        object->unk_0010 = func_02061eb4(object, 1) == 1 ? 2 : 3;
        return 1;
    }
    return 0;
}

/* Requires child state 2/3, parent mode other than 2 and both activity
 * words; these guards follow the loads at 0x02064220..0x0206425c. */
s32 func_02064218(Unk061798Object *object)
{
    if (func_02062a5c(object->unk_0000) == 0) return 0;
    if (object->unk_0050 == 2) return 0;
    if (object->unk_001c == 0) return 0;
    return object->unk_0018 != 0;
}

/* Stores singleton mode and resets its halfword pair for modes zero/one;
 * stores at 0x020655e4..0x020655fc establish the signed -65 value. */
void func_020655b4(s32 mode)
{
    Unk061798ResultB *result = func_02063a60();
    if (result == 0) return;
    result->unk_0014 = mode;
    switch (mode) {
    case 0:
        result->unk_0010 = 0;
        result->unk_0012 = 0;
        break;
    case 1:
        result->unk_0010 = 0;
        result->unk_0012 = -65;
        break;
    }
}

/* Ensures a singleton through command 25, marks it active, then prepares
 * its state; the fallback reload is directly from data_0216b9a8 +4. */
void func_02065bc0(void)
{
    Unk061798ResultB *result = func_02063a50();
    if (result == 0) {
        func_02065498();
        result = data_0216b9a8.unk_0004;
    }
    if (result->unk_004c == 0) result->unk_004c = 1;
    func_02063a6c(result);
    if (result->unk_0008 != 0) return;
    func_0206435c((Unk061798Object *)result);
}

/* Searches the font's four-byte records until their zero halfword sentinel;
 * returns a one-based index, or fallback index one (0x02061be0..0x02061c24). See DEC-541. */

#pragma push
#pragma opt_strength_reduction off
#pragma opt_rotateloops off
u16 func_02061bd4(u32 id, u16 code)
{
    u32 *table = func_020618cc(id)->unk_002c;
    s32 i = 0;
    for (; *(u16 *)((u8 *)table + i * 4) != 0; i++) {
        if (code == *(u16 *)&table[i]) return i + 1;
    }
    return 1;
}
#pragma pop

/* Converts a clamped 1..26 letter selector to a terminated byte string and
 * passes it to the font decoder; the original adds ASCII offset 64. */
void func_02061e44(u32 id, u16 *out, s32 letter)
{
    if (letter < 1 || letter > 26) letter = 1;
    char text[4] = {0, 0, 0, 0};
    {
        u16 code = letter + 64;
        text[1] = (code & 0xff00) >> 8;
        text[0] = code;
        func_02061c28(id, out, (const s8 *)text);
    }
}

/* func_02062208 (92 bytes) is intentionally still provided by the delink.
 * Its configured symbol excludes the unreachable four-byte register-pop
 * epilogue at 0x02062264, so the otherwise matching C body compiles to 96
 * bytes and cannot reach 100% in objdiff. mwcc 3.0/131 emits that trailing
 * general epilogue for any function containing a return statement; the
 * conditional return already emits the target's inline popeq, and
 * __declspec(noreturn) only affects callers, so no C spelling produces the
 * 92-byte prefix alone. The verified candidate and the required human
 * symbol-split correction are in docs/functions/libs-unknown-lib-02061798.md
 * (hard list). */

/* Advances once beyond the signed +0x34 threshold, or repeatedly while it
 * is -1; a nonzero setup result stops the loop (0x02063310..0x0206335c). See DEC-541. */

#pragma push
#pragma opt_rotateloops off
void func_02063308(Unk061798Object *object)
{
    if (object->unk_0034 == -1) {
        if (func_020621c0(object) != 0) return;
        for (;;) {
            if (object->unk_0034 != -1) return;
            if (func_020621c0(object) != 0) break;
        }
    } else if ((s32)object->unk_0008 > object->unk_0034) {
        func_020621c0(object);
    }
}

#pragma pop

/* Display-list and polygon-attribute providers used by the fade quad; the six
 * arguments of func_02057d54 are x, y, z, width, height and 17. */
extern void func_02057fd8(void);
extern void func_02057d54(s32 x, s32 y, s32 z, s32 width, s32 height, s32 last);
/* Second reader of the same slot that Unk0d297c_Unk_0d32ac reads. */
extern u32 Unk0d297c_Unk_0d32c0(void **slot);
/* Sound-effect request, table lookup and message-argument setter. */
extern void Unk0a0ce4_Unk_0a0da4(s32 se);
extern u8 *func_020a1428(s32 id);
extern void func_0204faf0(s32 group, s32 value);

/* Tests the two consecutive slot codes 0x8001/0x8002 against the threshold
 * byte and reports whether the +0x50 mode is active. */
s32 func_02062350(Unk061798Object *object)
{
    if (Unk0d297c_Unk_0d32ac(&object->unk_0014) != 0x8001) return 0;
    if (object->unk_0034 == -1) return 0;
    if (Unk0d297c_Unk_0d32c0(&object->unk_0014) == 0x8002) return 0;
    return object->unk_0050 != 0;
}

/* Per-step update: clears +0x44, then advances the +0x4c counter toward +0x4e;
 * once it gets there, state 1 runs func_02063308 and +8 is incremented. */
void func_02062948(Unk061798Object *object)
{
    object->unk_0044 = 0;
    if (object->unk_0048 == 1) return;
    if (object->unk_004c < object->unk_004e) {
        object->unk_004c++;
        return;
    }
    switch (object->unk_0010) {
    case 0:
        break;
    case 1:
        func_02063308(object);
        break;
    case 3:
        break;
    }
    object->unk_0008++;
}

/* In +0x50 mode, raises the +0x84 flag and sets the threshold to -1 unless
 * +0x88 is set; otherwise, in state 1, steps the text until setup reports a
 * stop. */
s32 func_02063610(Unk061798Object *object)
{
    if (object->unk_0050 != 0) {
        if (object->unk_0088 != 0) return 0;
        object->unk_0084 = 1;
        func_02063584(object, -1);
        return 1;
    }
    if (object->unk_0010 == 1) {
        while (func_020621c0(object) == 0) {
        }
        return 1;
    }
    return 0;
}

/* Status code for mode 2: 1 when func_0206557c is false, 2 while the countdown
 * runs, 4 for +8 state 5, else 5 or 3 by the +0x5c word. */
s32 func_020642bc(Unk061798Object *object)
{
    if (object->unk_0050 != 2) return 0;
    if (func_0206557c() == 0) return 1;
    if (func_020642a8(object) != 0) return 2;
    if (object->unk_0008 == 5) return 4;
    return object->unk_005c != 0 ? 5 : 3;
}

/* Scales level by 24/16 into the polygon alpha, draws a 256x192 quad and then
 * restores alpha 31. */
void func_020643b4(s32 level)
{
    func_02057e18((u8)(level * 24 / 16));
    func_02057fd8();
    func_02057d54(0, 0, 0, 256, 192, 17);
    func_02057e18(31);
}

/* Reports the singleton as idle: absent is idle, +8 states 3 and 4 are not,
 * and otherwise both func_0206433c and func_0206431c must hold. */
s32 func_020654cc(void)
{
    Unk061798ResultB *result = func_02063a50();
    u32 state;
    if (result == 0) return 1;
    state = result->unk_0008;
    switch (state) {
    case 2:
        break;
    case 3:
    case 4:
        return 0;
    }
    if (func_0206433c((Unk061798Object *)result) == 0) return 0;
    return func_0206431c((Unk061798Object *)result) != 0;
}

/* Sets message arguments 6 (id) and 7 (byte +2 of the record for id), shows
 * message 0x51 for kind 1 or 0x50 otherwise, and sets the singleton's +0x24. */
void func_02065b10(s32 kind, s32 id)
{
    Unk061798ResultB *result = func_02063a60();
    s32 message;
    u8 value;
    Unk0a0ce4_Unk_0a0da4(13);
    value = func_020a1428(id)[2];
    func_0204faf0(6, id);
    func_0204faf0(7, value);
    message = 0x50;
    switch (kind) {
    case 0:
        break;
    case 1:
        message = 0x51;
        break;
    }
    func_0206597c(message);
    result->unk_0024 = 1;
}

/* Byte fill (destination, value, size). */
extern void func_02008848(void *dst, int value, u32 size);

/* Finds the registry entry whose +0x20 id matches, zeroes the whole record and
 * stores -1 in its id so the slot reads as unused; does nothing when no entry
 * matches. The three spellings of the record address keep the original's two
 * separate mla computations, under the loop pragmas of DEC-029. See DEC-553. */
#pragma push
#pragma opt_strength_reduction off
#pragma opt_rotateloops off
void func_020617c8(u32 id)
{
    u32 i;
    for (i = 0; i < 4; i++) {
        if (id == ((Unk061798Font *)((u8 *)data_0216b4c0 +
                                     i * sizeof(Unk061798Font)))->unk_0020) {
            func_02008848(&data_0216b4c0[i], 0, 56);
            ((Unk061798Font *)((u32)data_0216b4c0 + i * 56))->unk_0020 = -1;
            return;
        }
    }
}
#pragma pop

/* Providers for the text setup, transfer and message helpers below. */
extern void func_0205aa78(void *bounds, u32 *first, u32 *second, s16 *a, s16 *b);
extern void Unk05ae50_Unk_05b228(void);
extern void func_0205b234(Unk061798Transfer *transfer, void (*callback)(void),
                          Unk061798Source *source);
extern u16 *Unk0d297c_Unk_0d32f8(void **slot);
extern u8 Unk09974c_GetEntryUnk08(u32 id);

/* Resets mode, counters and per-entry arrays, sets +0xa0 to -1, then hands the
 * first five arguments to func_020633e0. */
void func_02061fac(Unk061798Setup *object, s8 value, u32 a, u32 b, u32 c, u32 flags)
{
    s32 j, i;
    object->unk_0050 = 1;
    object->unk_0081 = value;
    object->unk_008c = flags;
    object->unk_0054 = 0;
    object->unk_0058 = 0;
    object->unk_0059 = 0;
    object->unk_005a = 0;
    object->unk_0080 = 0;
    object->unk_0084 = 0;
    object->unk_0088 = 0;
    for (i = 0; i < 5; i++) {
        object->unk_005c[i] = 0;
        object->unk_0070[i] = 0;
        object->unk_0076[i] = 0;
    }
    object->unk_0092 = 0;
    for (j = 0; j < 10; j++) {
        object->unk_0093[j] = 0;
    }
    object->unk_00a0 = -1;
    object->unk_00a4 = 0;
    func_020633e0((Unk061798Object *)object, value, a, b, (const u16 *)c);
}

/* Reads the child's bounds sizes and queues its source words for transfer. */
void func_02062140(Unk061798Object *object)
{
    Unk061798Canvas *canvas = (Unk061798Canvas *)object->unk_0000;
    Unk061798Transfer transfer;
    u32 first, second;
    func_0205aa78(canvas->unk_0018, &first, &second, 0, 0);
    transfer.unk_0000[0] = canvas->unk_0014->unk_000c;
    transfer.unk_0000[1] = canvas->unk_0014->unk_0000;
    transfer.unk_0000[2] = first;
    transfer.unk_0000[3] = canvas->unk_0014->unk_0010;
    transfer.unk_0000[4] = canvas->unk_0014->unk_0004;
    transfer.unk_0000[5] = second;
    func_0205b234(&transfer, Unk05ae50_Unk_05b228, canvas->unk_0014);
}

/* Steps to the next code unless the current one already stops the run; a code
 * accepted by func_02062350 restarts the +0x4c counter with a limit of 12. */
s32 func_020623b8(Unk061798Object *object)
{
    if (object->unk_0018 >= 0 && func_020632c0(object) == 1) return 1;
    object->unk_0018++;
    object->unk_0037++;
    object->unk_0044 = 1;
    if (func_02062350(object) != 0) {
        object->unk_004e = 12;
        object->unk_004c = 0;
    }
    return func_020632c0(object) == 1;
}

/* Skips count - 1 halfwords; a 0xffff entry moves the index to the following
 * 0xfffe and ends the skip. */
void func_02063364(Unk061798Cursor *cursor, s32 count)
{
    for (count = (u8)(count - 1); count != 0; count = (u8)(count - 1)) {
        if (cursor->unk_0000[cursor->unk_0004] == 0xffff) {
            while (cursor->unk_0000[cursor->unk_0004] != 0xfffe) {
                cursor->unk_0004++;
            }
            return;
        }
        cursor->unk_0004++;
    }
}

/* Counts codes from the slot, including a leading 0x8002, until a later 0x8002
 * or a code accepted by func_0204f9fc. */
s32 func_020635a4(Unk061798Object *object)
{
    u16 *text = Unk0d297c_Unk_0d32f8(&object->unk_0014);
    s32 count = 0;
    if (*text == 0x8002) {
        text++;
        count++;
    }
    if (func_0204f9fc(*text) == 0) {
        do {
            if (*text == 0x8002) {
                count++;
                break;
            }
            count++;
        } while (func_0204f9fc(*++text) == 0);
    }
    return count;
}

/* Counts down +0x40 while +0x38 is 1 or 3; on expiry moves to state 2, or back
 * to 0 after copying +0x34 to +0x32, and clears the child's +0x48. */
void func_02063e3c(Unk061798ResultB *result)
{
    switch (result->unk_0038) {
    case 1:
        result->unk_0040--;
        if (result->unk_0040 < 1) {
            result->unk_0040 = 0;
            result->unk_003c = result->unk_0038 = 2;
            func_0206359c(result->unk_0000, 0);
        }
        break;
    case 3:
        result->unk_0040--;
        if (result->unk_0040 < 1) {
            result->unk_0040 = 0;
            result->unk_0032 = result->unk_0034;
            result->unk_0038 = 0;
            result->unk_003c = 0;
            func_0206359c(result->unk_0000, 0);
        }
        break;
    }
}

/* Counts down +0x48 while +0x44 is 1 or 3; on expiry moves to state 2 after
 * copying +0x55 to +0x54, or back to 0, and clears the child's +0x48. */
void func_02063ecc(Unk061798ResultB *result)
{
    switch (result->unk_0044) {
    case 1:
        result->unk_0048--;
        if (result->unk_0048 < 1) {
            result->unk_0054 = result->unk_0055;
            result->unk_0048 = 0;
            result->unk_0044 = 2;
            func_0206359c(result->unk_0000, 0);
        }
        break;
    case 3:
        result->unk_0048--;
        if (result->unk_0048 < 1) {
            result->unk_0048 = 0;
            result->unk_0044 = 0;
            func_0206359c(result->unk_0000, 0);
        }
        break;
    }
}

/* Sets message arguments 8 (id) and 1 (low half of value), shows message 13
 * when the id's entry type is 0 or 2 and 12 otherwise, and sets +0x24. */
void func_02065aa4(s32 id, s32 value)
{
    Unk061798ResultB *result = func_02063a60();
    u8 type;
    Unk0a0ce4_Unk_0a0da4(19);
    func_0204faf0(8, id);
    func_0204faf0(1, (u16)value);
    type = Unk09974c_GetEntryUnk08(id);
    if (type == 0 || type == 2) {
        func_0206597c(13);
    } else {
        func_0206597c(12);
    }
    result->unk_0024 = 1;
}

/* Inserts a font record for id into the first free registry slot, copies the
 * 32-byte glyph table and stores the data, header and count fields. Returns 1
 * on success, or 0 when the id already exists or no slot has id -1. The
 * original uses indexed mla addressing under the DEC-029 loop options; the
 * local base keeps the registry in lr with the record in ip (See DEC-554). */
#pragma push
#pragma opt_strength_reduction off
#pragma opt_rotateloops off
s32 func_02061828(u32 id, Unk061798FontData *data, u8 header0, u8 header1,
                  const void *glyphs, u32 *table2c, u16 *table30, s32 count)
{
    Unk061798Font *entry;
    Unk061798Font *free_slot = 0;
    Unk061798Font *base = data_0216b4c0;
    u32 i;

    for (i = 0; i < 4; i++) {
        entry = &base[i];
        if (id == entry->unk_0020) return 0;
        if (free_slot == 0 && entry->unk_0020 == (u32)-1) free_slot = entry;
    }
    if (free_slot == 0) return 0;
    free_slot->unk_0020 = id;
    func_02008904(glyphs, free_slot, 32);
    free_slot->unk_0024 = header0;
    free_slot->unk_0025 = header1;
    free_slot->unk_0028 = data;
    free_slot->unk_002c = table2c;
    free_slot->unk_0030 = table30;
    free_slot->unk_0034 = count;
    return 1;
}
#pragma pop

/* Clears +0x50 and, when the signed +0xb0 state word is positive, resets that
 * state, releases the slot, builds the text buffer sized with
 * func_02062268(text) + 1 and sets mode 3 with the two byte flags.
 * Otherwise delegates to func_020633e0. */
s32 func_02061f10(Unk061798Object *object, s8 value, u32 a, u32 b,
                  const u16 *text)
{
    s32 result;

    object->unk_0050 = 0;
    if (object->unk_00b0 > 0) {
        func_02125f60(&object->unk_00b0, 0);
        func_02062a00(object);
        result = func_0205fd10(object, text);
        Unk0d297c_Unk_0d3200(&object->unk_0014, func_02062268(text) + 1);
        func_02063100(object, text);
        object->unk_000c = 3;
        object->unk_0035 = (s8)a;
        object->unk_0036 = (s8)b;
    } else {
        result = func_020633e0(object, value, a, b, text);
    }
    return result;
}

/* Counts halfwords through zero outside command payloads, including packed
 * 0xffff..0xfffe byte runs: each packed halfword counts two, with a final
 * zero high byte counting one. Returns the count for the caller's buffer
 * sizing at 0x02061f70 and 0x02063430. */
u32 func_02062268(const u16 *text)
{
    u32 index = 0;
    u32 count = 0;
    u8 remaining;

    if (text[0] == 0) return 0;
    remaining = 0;
    for (;;) {
        u16 code = text[index];
        if (remaining != 0) {
            remaining--;
        } else if (func_0204f9d8(code)) {
            remaining = func_0204f8c0(code);
        } else if (code == 0) {
            return count;
        } else if (code == 0xffff) {
            index++;
            for (;;) {
                u16 packed = text[index];
                if (packed == 0xfffe || packed == 0) break;
                count += 2;
                index++;
            }
            /* Same byte-base halfword address as the original
             * ldrh [text + index*2 - 2]; plain text[index - 1] swaps the
             * callee-saved register assignment (See DEC-555). */
            if ((((const u16 *)((const u8 *)text + index * 2))[-1] >> 8) == 0) {
                count--;
            }
            index++;
            continue;
        }
        index++;
        count++;
    }
}

/* Resets the object's text and buffer state, allocates a buffer for the text
 * count plus terminator, initializes the slot from the child or directly, and
 * adds the resulting count to +0x24. Sets mode 3 and state 1, stores value at
 * +0x34 and returns 1. */
s32 func_020633e0(Unk061798Object *object, s8 value, u32 a, u32 b,
                  const u16 *text)
{
    func_02062044(object);
    func_02062a00(object);
    object->unk_003c = 0;
    object->unk_0044 = 0;
    object->unk_0035 = (s8)a;
    object->unk_0036 = (s8)b;
    func_02063490(object);
    Unk0d297c_Unk_0d3200(&object->unk_0014, func_02062268(text) + 1);
    func_02063100(object, text);
    object->unk_0018 = 0;
    if (object->unk_0000 != 0) {
        object->unk_0024 += func_02060600(object,
                                         (const u16 *)object->unk_0014);
    } else {
        object->unk_0024 += func_020635a4(object);
    }
    object->unk_000c = 3;
    object->unk_0010 = 1;
    object->unk_0034 = value;
    return 1;
}

/* Clears the result singleton's text, mode and state fields, resets the
 * render child's +0x8c word to -1 and +0x59 byte to zero, copies the shared
 * data_0216b9a8 word into +0x6c and tail-calls func_020ba918(result). */
void func_02063a6c(Unk061798ResultB *result)
{
    result->unk_0010 = 0;
    result->unk_0012 = 0;
    result->unk_0050 = 0;
    result->unk_0032 = 0;
    result->unk_0034 = 0;
    result->unk_0054 = 3;
    result->unk_0055 = 3;
    result->unk_0000->unk_008c = -1;
    result->unk_0000->unk_0059 = 0;
    result->unk_002c = 0;
    result->unk_005c = 0;
    result->unk_0068 = 0;
    result->unk_006c = data_0216b9a8.unk_0000;
    result->unk_0018 = 0;
    result->unk_001c = 1;
    result->unk_0020 = 0;
    result->unk_0060 = 0;
    result->unk_0064 = 0;
    result->unk_0070 = 0;
    result->unk_0074 = 0;
    result->unk_0030 = 0;
    result->unk_0040 = 0;
    result->unk_0038 = 0;
    result->unk_003c = 0;
    result->unk_0048 = 0;
    result->unk_0044 = 0;
    result->unk_0058 = 0;
    func_020ba918(result);
}

/* Submits one 8x4 strip with texture index 0x5e92 at the x/y pair of the
 * shared result singleton; y is offset by a value 0..4 chosen from
 * index % 24 (0,1,2,3,4,3 for bands below 4,8,12,16,20,24). */
void func_02064410(s32 index)
{
    Unk061798ResultB *result = func_02063a60();
    s32 band = index % 24;
    s32 offset = 0;

    if (band >= 4) {
        if (band < 8) offset = 1;
        else if (band < 12) offset = 2;
        else if (band < 16) offset = 3;
        else if (band < 20) offset = 4;
        else if (band < 24) offset = 3;
    }
    func_02058f10(2, 0x5e92, result->unk_0010,
                  result->unk_0012 + offset, 8, 4, 19);
}

extern s32 func_02011804(s32 value);

/* Draws a three-strip frame at (x, y). The middle width is (arg3-7)*11
 * clamped to [0, 130]; alpha follows abs(45 - angle%90)*12/45 + 19 unless
 * force_alpha is set. Textures 0x5F00/0x5F01/0x5F02 are the left, right and
 * middle strips. */
void func_020644c0(s32 x, s32 y, s32 angle, s32 arg3, s32 force_alpha)
{
    s32 width;
    u8 alpha;

    alpha = (u8)(func_02011804(45 - (angle % 90)) * 12 / 45 + 19);
    width = (arg3 - 7) * 11;
    if (width < 0) width = 0;
    if (width > 130) width = 130;
    if (force_alpha != 0) alpha = 1;
    func_02057fd8();
    func_02057e18(alpha);
    func_02058f10(2, 0x5F00, x, y, 8, 12, 19);
    func_02058f10(2, 0x5F01, x + width, y, 24, 12, 19);
    func_02058f10(2, 0x5F00 + 2, x, y, width + 58, 12, 19);
    func_02057e18(31);
}

/* Draws a group's idle sprites (d == 0), or the active pair through
 * func_02064978/func_02064830 when d is nonzero. Idle walks five records
 * from data_02143e60 and ten from data_021443dc. */
void func_02064714(s32 index, s32 b, s32 c, s32 d, u8 e, u8 f, s32 g, s32 h)
{
    s32 i;
    Unk061798Sprite *p;
    Unk061798Sprite *q;
    s32 t;
    s32 flag;

    (void)c;
    if (d == 0) {
        p = &data_02143e60[index * 5];
        i = 0;
        q = p;
        t = i;
        for (; i < 5; i++) {
            func_020645ec(q, p, t, t);
            p++;
            q++;
        }
        {
            s32 i2;
            Unk061798Sprite *p2;
            Unk061798Sprite *q2;
            s32 t2;
            p2 = &data_021443dc[index * 10];
            i2 = 0;
            q2 = p2;
            t2 = i2;
            for (; i2 < 10; i2++) {
                func_020645ec(q2, p2, t2, t2);
                p2++;
                q2++;
            }
        }
        return;
    }
    flag = (u32)f > (u32)e;
    func_02064978(flag, g, h, d);
    if (e == 3) d = 5 - d;
    if (f == 3) index = (u8)(e - 3);
    func_02064830(flag, g, h, d, b, index);
}

/* Returns when the object state at +8 or its +0x4c flag is zero. Otherwise
 * resets the display registers, applies the +0x74 fade level when +0x70 is
 * set, updates the object, and on active states 1 (with +0xc <= 0) or 5
 * advances the sequence and draws the strip indexed by +0x28. The casts to
 * Unk061798Object* pass the shared record to providers that read fields at
 * identical offsets (+0x0, +0x18, +0x1c, +0x38, +0x44, +0x50). */
void func_02065374(Unk061798ResultB *result)
{
    if (result->unk_0008 == 0 || result->unk_004c == 0) return;
    func_02057e18(31);
    func_02057ddc(-1);
    func_02057524(7);
    if (result->unk_0070 != 0) func_020643b4(result->unk_0074);
    func_02064e14(result);
    if (func_0206433c((Unk061798Object *)result) != 0) {
        switch (result->unk_0008) {
        case 1:
            if ((s32)result->unk_000c > 0) break;
            /* fall through */
        case 5:
            func_02065078();
            if (func_02064218((Unk061798Object *)result) != 0) {
                func_02064410(result->unk_0028);
            }
            break;
        }
    }
    func_020572d8();
}

/* Applies object, mode and value through func_020658b4, then applies the flag
 * bits to the shared result singleton: mask 1 sets +0x60=1; mask 2 sets
 * +0x64=1, otherwise mask 0x100 sets +0x64=2 and calls func_020bac48(); mask 4
 * calls func_0206563c(1); mask 8 calls func_020bab90(); masks 0x10/0x20/0x40
 * call func_020bac34(0/1/2); mask 0x200 sets the +0x68 byte to 10. */
void func_020658dc(void *object, s32 mode, u32 value, u32 flags)
{
    Unk061798ResultB *result;

    func_020658b4(object, mode, value);
    result = func_02063a60();
    if (flags & 1) result->unk_0060 = 1;
    if (flags & 2) {
        result->unk_0064 = 1;
    } else if (flags & 0x100) {
        result->unk_0064 = 2;
        func_020bac48();
    }
    if (flags & 4) func_0206563c(1);
    if (flags & 8) func_020bab90();
    if (flags & 0x10) func_020bac34(0);
    if (flags & 0x20) func_020bac34(1);
    if (flags & 0x40) func_020bac34(2);
    if (flags & 0x200) result->unk_0068 = 10;
}

/* Providers used by the text-buffer, metric, cleanup and message helpers. */
extern u32 func_0201703c(const u16 *text);
extern void func_02059ea8(Unk061798Object *object, const void *source);
extern void func_02055cb0(u32 index);
extern void func_02055b40(u32 index, u32 value);
extern void func_02055990(u32 engine, u32 slot, const void *source);
extern void func_02126178(void *state);
extern s32 func_02013c3c(char *buffer, const char *format, ...);
extern s32 func_02015118(const char *string);
extern const u16 *Unk095560_Unk_09579c(s32 id);
extern const u16 *Unk095560_Call_0a1814(s32 id);
extern int Unk09974c_Unk_09a1e4(int id);
extern u32 Unk0a0ce4_Get_data_02176afc(void);
extern void Unk0caea8_Unk_0caf98(int value);

/* Appends a plain string (bounded by limit) or a packed 0xffff..0xfffe byte
 * stream to the caller's halfword vector; returns the number appended. */
u32 func_020634a0(Unk061798U16Vec *vec, const u16 *text, u32 limit)
{
    u32 count;
    u16 first;

    if (text == 0) return 0;
    first = *text;
    count = 0;
    if (first == 0xffff) {
        u16 code;
        code = *++text;
        if (code == 0xfffe) goto done;
        for (;;) {
            u16 high;
            u16 low;
            if (code == 0) break;
            high = (code >> 8) & 0xff;
            low = code & 0xff;
            Unk0d297c_PushU16(vec, low);
            count++;
            if (count > limit) break;
            if (high != 0) {
                Unk0d297c_PushU16(vec, high);
                count++;
                if (count > limit) break;
            }
            code = *++text;
            if (code == 0xfffe) break;
        }
    } else {
        count = func_0201703c(text);
        if (count > limit) count = limit;
        func_02008904(text, (u8 *)vec->unk_0000 + vec->unk_0004 * 2, count * 2);
        vec->unk_0004 += count;
    }
done:
    return count;
}

/* Appends text plus code to the global buffer descriptor, always terminating
 * the current write position and returning the buffer base on non-null text. */
Unk061798ResultA *func_02063954(const void *text, u32 code)
{
    u32 len;
    u32 copy;

    if (text == 0) {
        *((u16 *)data_0216b5a0.unk_0000) = 0x8001;
        data_0216b5a0.unk_0000 = (u8 *)((u16 *)data_0216b5a0.unk_0000 + 1);
        return (Unk061798ResultA *)data_0216b5a0.unk_0000;
    }
    len = func_0201703c((const u16 *)text);
    if (data_0216b5a0.unk_0004 + len >= 512) {
        copy = 511 - data_0216b5a0.unk_0004;
    } else {
        copy = len;
    }
    data_0216b5a0.unk_0004 += copy;
    func_02008904(text, data_0216b5a0.unk_0000, copy * 2);
    data_0216b5a0.unk_0000 += copy * 2;
    if (code != 0) {
        *(u16 *)data_0216b5a0.unk_0000 = (u16)code;
        if (data_0216b5a0.unk_0004 + 1 < 512) {
            data_0216b5a0.unk_0000 += 2;
        }
        data_0216b5a0.unk_0004++;
    }
    *(u16 *)data_0216b5a0.unk_0000 = 0;
    return (Unk061798ResultA *)data_0216b5a8;
}

/* Switches the singleton text state according to the old +0x32 halfword and
 * the incoming value; positive values install the value text into +4. */
void func_02065cfc(s32 kind, s16 value)
{
    Unk061798ResultB *result = func_02063a50();
    s32 old;
    s32 state;

    if (result == 0) return;
    old = result->unk_0032;
    state = 0;
    if (old == 0) {
        if (value > 0) state = 1;
    }
    if (old > 0) {
        if (value == 0) state = 2;
    }
    if (value > 0) {
        const u16 *text = 0;
        switch (kind) {
        case 0:
            text = Unk095560_Unk_09579c(value);
            break;
        case 1:
            text = Unk095560_Call_0a1814(value);
            break;
        }
        func_02061f10(result->unk_0004, -1, 0, 0, text);
        if (state == 1) {
            if (result->unk_0058 != 0) {
                result->unk_0038 = 2;
                result->unk_003c = 2;
            } else {
                func_0206435c((Unk061798Object *)result);
            }
        }
        result->unk_0032 = value;
        return;
    }
    if (state == 2) {
        func_0206435c((Unk061798Object *)result);
        result->unk_0032 = value;
        result->unk_0034 = value;
    }
}

/* Measures a text run in the selected font: plain codes add func_020619b8
 * plus mode per glyph, packed 0xffff..0xfffe pairs add one or two glyphs, and
 * an unpaired code >= 0x8000 terminates the measurement. Each advance is
 * accumulated before adding mode (See DEC-556). */
#pragma push
#pragma opt_lifetimes off
s32 func_02061a04(u32 font, const u16 *text, s32 mode)
{
    u16 code = *text;
    s32 total = 0;

    if (code == 0) goto done;
    for (;;) {
        if (code == 0xffff) {
            code = *++text;
            if (code == 0) goto next;
            for (;;) {
                if (code == 0xfffe) {
                    text++;
                    goto next;
                }
                {
                    u16 high = (code >> 8) & 0xff;
                    u16 low = code & 0xff;
                    s32 lowAdvance = func_020619b8(font, low);
                    total = total + lowAdvance;
                    total = total + mode;
                    if (high != 0) {
                        s32 highAdvance = func_020619b8(font, high);
                        total = total + highAdvance;
                        total = total + mode;
                    }
                }
                code = *++text;
                if (code == 0) goto next;
            }
        } else {
            if (code == 0) goto next;
            for (;;) {
                if (code == 0xffff) goto next;
                if (code >= 0x8000) return total;
                {
                    s32 advance = func_020619b8(font, code);
                    total = total + advance;
                    total = total + mode;
                }
                code = *++text;
                if (code == 0) goto next;
            }
        }
    next:
        code = *text;
        if (code == 0) break;
    }
done:
    return total;
}
#pragma pop

/* Writes the four width/height metrics for font id and index; beyond index
 * 2550 the fallback row uses 50 * header1, and optional bearings replace the
 * baseline bounds with advance-adjusted values. */
s32 func_02061ae4(Unk061798Metrics *out, u32 id, s32 index, s32 flag)
{
    s32 header0 = func_02061960(id);
    s32 header1 = func_02061970(id);
    s32 width;
    s32 height;

    if (index >= 2550) {
        width = (index - 2550) * header0;
        height = header1 * 50;
    } else {
        u8 *entry = (u8 *)func_02061928(id, index);
        width = entry[2] * header0;
        height = entry[3] * header1;
    }
    if (flag != 0) {
        u16 *pair = func_02061980(id, index);
        if (pair != 0) width += *(s8 *)pair;
    }
    out->unk_0008 = width;
    out->unk_0000 = height;
    if (flag != 0) {
        out->unk_000c = width + func_020619b8(id, index);
        out->unk_0004 = height + func_020619f8(id, index);
        return func_020619b8(id, index);
    }
    out->unk_000c = width + header0;
    out->unk_0004 = height + header1;
    return header0;
}

/* Clears the object's +0x37/+0x38 flags from the shared text reveal +0x47
 * text state; the +0x47 state is treated here as the +0x38 byte. */
s32 func_02062044(Unk061798Object *object)
{
    u8 *bytes = (u8 *)object;
    Unk061798Object *child;
    s32 flag = 0;

    bytes[0x37] = 0;
    bytes[0x38] = 0;
    child = object->unk_0000;
    if (child != 0) {
        if (object->unk_0050 != 0) {
            flag = object->unk_0054 != 0;
        } else {
            flag = 0;
        }
        if (flag != 0) {
            bytes[0x37] = 0;
            bytes[0x38] = 2;
        } else {
            func_0205a21c(child, 0);
        }
        {
            Unk061798FontData *data = func_02062a2c(object);
            u32 kind = data->unk_0010->unk_000c;
            if (kind == 1 || kind == 6) {
                func_02059ea8(child, (const void *)data->unk_000c);
            } else {
                func_02059ec8(child, 0);
            }
        }
    } else if (object->unk_00b0 > 0) {
        func_02125f60(&object->unk_00b0, 0);
        func_02126178(&object->unk_00b0);
    } else {
        func_02055cb0(object->unk_00a8);
        func_02055b40(object->unk_00a8, object->unk_00ac);
        func_02055990(object->unk_00a8 / 4, object->unk_00ac,
                      func_0206191c(object->unk_0028));
    }
    return 1;
}

/* Formats value into a 16-byte string, maps each character to a halfword
 * (digit or space) in a zero-terminated 32-byte byte string, and decodes that
 * string into out for the selected font id. */
s32 func_02061d44(u32 id, u16 *out, const char *format, u32 value)
{
    char text[16] = {0};
    char converted[32] = {0};
    u32 len;
    u32 i;
    s8 ch;
    u16 code;

    func_02013c3c(text, format, value);
    len = func_02015118(text);
    if (len >= 16) return len;
    for (i = 0; i < len; i++) {
        ch = text[i];
        if (ch >= '0' && ch <= '9') {
            code = (u16)ch;
        } else {
            code = ' ';
        }
        converted[i * 2 + 1] = (u8)((code & 0xff00) >> 8);
        converted[i * 2] = (u8)code;
    }
    return func_02061c28(id, out, (const s8 *)converted);
}

/* Registers message arguments 8/1 for id/value, plays the state-dependent
 * sound, shows message 12/13/90 according to the entry kinds and marks +0x24. */
void func_020659a4(s32 id, s32 value)
{
    Unk061798ResultB *result = func_02063a60();
    s32 state;
    u8 kind = Unk09974c_GetEntryUnk08(id);

    switch (kind) {
    case 7:
        state = 2;
        Unk0a0ce4_Unk_0a0da4(83);
        break;
    case 0:
        state = 0;
        Unk0a0ce4_Unk_0a0da4(19);
        break;
    default:
        if (Unk09974c_Unk_09a1e4(id) != 0) {
            state = 1;
            if (Unk0a0ce4_Get_data_02176afc() == 5) {
                Unk0a0ce4_Unk_0a0da4(198);
            } else {
                Unk0caea8_Unk_0caf98(state);
                Unk0a0ce4_Unk_0a0da4(83);
            }
        } else {
            state = 0;
            Unk0a0ce4_Unk_0a0da4(19);
        }
        break;
    }
    func_0204faf0(8, id);
    func_0204faf0(1, (u16)value);
    if (state == 0 || state == 2) {
        u8 kind2 = Unk09974c_GetEntryUnk08(id);
        if (kind2 == 0 || kind2 == 2) {
            func_0206597c(13);
        } else {
            func_0206597c(12);
        }
    } else {
        func_0206597c(90);
    }
    result->unk_0024 = 1;
}

/* Picks which sprite-strip pass func_02064978 runs (0..2). Kept as a helper
 * with separate returns to preserve the original branch layout; both `from`
 * == 2 arms return 1 although `to` is still tested (0x02064994..0x020649a4). */
static inline s32 Unk061798_GetStripMode(s32 flag, s32 from, s32 to)
{
    if (flag != 0) {
        switch (from) {
        case 2:
            switch (to) {
            case 1:
            case 2:
                return 1;
            default:
                return 1;
            }
        default:
            return 0;
        }
    }
    switch (to) {
    case 1:
    case 2:
        return 2;
    default:
        return 0;
    }
}

/* Sets the draw alpha, raising a computed 0 to the minimum of 1. */
static inline void Unk061798_SetStripAlpha(u8 alpha)
{
    if (alpha == 0) {
        alpha = 1;
    }
    func_02057e18(alpha);
}

/* Draws the sprite strips selected by the transition kind: with `flag` set, a
 * `from` of 2 picks data_02143e60/data_021443dc without fading (otherwise the
 * data_02143c44/data_0214407c pair); with `flag` clear, a `to` of 1 or 2 fades
 * the former pair by 29 * (5 - frame) / 5 (never 0) on records whose +0x18 is
 * set, restoring alpha 31 after each draw. Evidence: the pool words and
 * func_020645ec calls at 0x02064978..0x02064bd4. */
void func_02064978(s32 flag, s32 from, s32 to, s32 frame)
{
    s32 mode;

    mode = Unk061798_GetStripMode(flag, from, to);
    switch (mode) {
    case 1: {
        s32 i;
        Unk061798Sprite *p;
        s32 t;
        for (i = 0, p = data_02143e60, t = i; i < 5; i++, p++) {
            func_020645ec(p, p, t, t);
        }
        {
            s32 i2;
            Unk061798Sprite *p2;
            s32 t2;
            for (i2 = 0, p2 = data_021443dc, t2 = i2; i2 < 10; i2++, p2++) {
                if (p2->unk_001c != 0) {
                    func_020645ec(p2, p2, t2, t2);
                }
            }
        }
        break;
    }
    case 2: {
        s32 i;
        Unk061798Sprite *p;
        s32 t;
        for (i = 0, p = data_02143e60, t = i; i < 5; i++, p++) {
            if (p->unk_0018 != 0 && frame < 5) {
                Unk061798_SetStripAlpha(29 * (5 - frame) / 5);
            }
            func_020645ec(p, p, t, t);
            func_02057e18(31);
        }
        {
            s32 i2;
            Unk061798Sprite *p2;
            s32 t2;
            for (i2 = 0, p2 = data_021443dc, t2 = i2; i2 < 10; i2++, p2++) {
                if (p2->unk_001c != 0) {
                    if (p2->unk_0018 != 0 && frame < 5) {
                        Unk061798_SetStripAlpha(29 * (5 - frame) / 5);
                    }
                    func_020645ec(p2, p2, t2, t2);
                    func_02057e18(31);
                }
            }
        }
        break;
    }
    case 0: {
        s32 i;
        Unk061798Sprite *p;
        s32 t;
        for (i = 0, p = data_02143c44, t = i; i < 5; i++, p++) {
            func_020645ec(p, p, t, t);
        }
        {
            s32 i2;
            Unk061798Sprite *p2;
            s32 t2;
            for (i2 = 0, p2 = data_0214407c, t2 = i2; i2 < 8; i2++, p2++) {
                if (p2->unk_001c != 0) {
                    func_020645ec(p2, p2, t2, t2);
                }
            }
        }
        break;
    }
    }
    func_02057fd8();
}

/* Animates the sprite strips of slot `index`. When `frame` is zero all five
 * records of data_02143c44 and eight of data_0214407c are passed to
 * func_020645ec (0x02064c00..0x02064c78). Otherwise records whose +0x1c is not
 * 1 are redrawn, the alpha ramps as scale * frame / 5 (never 0) while
 * frame < 5, and records with a nonzero +0x1c are drawn with extra flag 1.
 * A `dir` of 3 reverses the ramp; a `group` of 3 selects table group
 * `dir - 3`. */
void func_02064bd8(s32 index, s32 scale, s32 frame, s32 dir, u8 group)
{
    s32 i;
    Unk061798Sprite *p;
    Unk061798Sprite *q;
    s32 t;

    if (frame == 0) {
        p = &data_02143c44[index * 5];
        i = 0;
        q = p;
        t = i;
        for (; i < 5; i++) {
            func_020645ec(q, p, t, t);
            p++;
            q++;
        }
        {
            s32 i2;
            Unk061798Sprite *p2;
            Unk061798Sprite *q2;
            s32 t2;
            p2 = &data_0214407c[index * 8];
            i2 = 0;
            q2 = p2;
            t2 = i2;
            for (; i2 < 8; i2++) {
                func_020645ec(q2, p2, t2, t2);
                p2++;
                q2++;
            }
        }
        return;
    }
    {
        s32 i3;
        Unk061798Sprite *p3;
        Unk061798Sprite *q3;
        s32 t3;
        p3 = &data_02143c44[index * 5];
        i3 = 0;
        q3 = p3;
        t3 = i3;
        for (; i3 < 5; i3++) {
            if (p3->unk_001c != 1) {
                func_020645ec(p3, q3, t3, t3);
            }
            p3++;
            q3++;
        }
    }
    {
        s32 i4;
        Unk061798Sprite *p4;
        Unk061798Sprite *q4;
        s32 t4;
        p4 = &data_0214407c[index * 8];
        i4 = 0;
        q4 = p4;
        t4 = i4;
        for (; i4 < 8; i4++) {
            if (p4->unk_001c != 1) {
                func_020645ec(p4, q4, t4, t4);
            }
            p4++;
            q4++;
        }
    }
    if (dir == 3) frame = 5 - frame;
    if (group == 3) index = (u8)(dir - 3);
    if (frame < 5) {
        u8 alpha;
        func_02057fd8();
        alpha = scale * frame / 5;
        if (alpha == 0) alpha = 1;
        func_02057e18(alpha);
    }
    {
        s32 i5;
        Unk061798Sprite *p5;
        Unk061798Sprite *q5;
        s32 t5;
        p5 = &data_02143c44[index * 5];
        i5 = 0;
        q5 = p5;
        t5 = i5;
        for (; i5 < 5; i5++) {
            if (p5->unk_001c != 0) {
                func_020645ec(p5, q5, t5, 1);
            }
            p5++;
            q5++;
        }
    }
    {
        s32 i6;
        Unk061798Sprite *p6;
        Unk061798Sprite *q6;
        s32 t6;
        p6 = &data_0214407c[index * 8];
        i6 = 0;
        q6 = p6;
        t6 = i6;
        for (; i6 < 8; i6++) {
            if (p6->unk_001c != 0) {
                func_020645ec(p6, q6, t6, 1);
            }
            p6++;
            q6++;
        }
    }
}

extern void func_02060b60(u32 mode, void *text, s32 x, s32 y, u32 zero,
                          u32 value);

/* Current portrait slot of the render object: +0x59 when +0x8c is -1, else
 * +0x91 plus +0x90, the latter halved (rounding up) when +0x8c is 2. */
static inline u8 Unk061798_GetSlot(const Unk061798Object *object)
{
    if (object->unk_008c == -1) {
        return object->unk_0059;
    }
    if (object->unk_008c == 2) {
        u32 half = (u32)object->unk_0090 >> 1;
        if (object->unk_0090 & 1) {
            half = (u8)(half + 1);
        }
        return object->unk_0091 + half;
    }
    return object->unk_0091 + object->unk_0090;
}

/* Forwards the dialog's portrait state to func_02064714 at step `frame`. The
 * mode is read through an s32 view so it is reloaded for the call, as the
 * original does (0x02064f50), not reused from the caller's compare. */
static inline void Unk061798_DrawPortraits(Unk061798ResultB *result, s32 group,
                                           s32 alpha, s32 frame)
{
    func_02064714(group, alpha, frame, result->unk_0048, result->unk_0054,
                  result->unk_0055, result->unk_003c, *(const s32 *)&result->unk_0038);
}

/* Draws the sprite strips and cursor of the dialog held by `result`. Alpha
 * ramps with the +0xc counter in states 2 (out) and 3/4 (in), else is 29.
 * Modes 1/3 animate through func_02064714; otherwise a positive +0x32 draws
 * the full strips plus two text passes (0x02064fbc..0x0206503c), and the rest
 * fall back to func_02064bd8. */
void func_02064e14(Unk061798ResultB *result)
{
    u8 alpha = 29;
    u8 slot;
    u8 group;

    switch (result->unk_0008) {
    case 2:
        alpha = (5 - (s32)result->unk_000c) * 29 / 5;
        break;
    case 3:
    case 4:
        alpha = (s32)result->unk_000c * 29 / 5;
        break;
    }
    func_02057fd8();
    func_02057e18(alpha);
    if (alpha == 0) return;
    slot = Unk061798_GetSlot(result->unk_0000);
    if (slot < 3 || slot > 5) {
        group = 0;
    } else {
        group = slot - 3;
    }
    if (result->unk_0038 == 1 || result->unk_0038 == 3) {
        s32 frame = result->unk_0040;
        if (result->unk_0038 == 1) frame = 5 - frame;
        Unk061798_DrawPortraits(result, group, alpha, frame);
    } else if (result->unk_0032 > 0) {
        s32 y;
        Unk061798_DrawPortraits(result, group, alpha, 5);
        func_02057e18(31);
        switch (result->unk_0008) {
        case 2:
        case 3:
        case 4:
            return;
        }
        y = group * -13 + 134;
        func_02057df8();
        func_02060b60(1, result->unk_0004, result->unk_0010 + 12,
                      result->unk_0012 + y, 0, 21);
        func_02057ddc(0x4a8400);
        func_02060b60(1, result->unk_0004, result->unk_0010 + 12,
                      result->unk_0012 + y + 1, 0, 20);
        func_02057df8();
    } else {
        func_02064bd8(group, 29, result->unk_0048, result->unk_0054,
                      result->unk_0055);
        func_02057e18(31);
    }
}

/* True while the ring is enabled and has pages pending. */
static inline s32 Unk061798_RingPending(const Unk061798Layout *ring)
{
    if (ring->unk_0000 == 0) {
        return 0;
    }
    return ring->unk_0030 != 0;
}

/* True while both of the ring's first two words are set. */
static inline s32 Unk061798_RingPaged(const Unk061798Layout *ring)
{
    if (ring->unk_0000 == 0) {
        return 0;
    }
    if (ring->unk_0004 == 0) {
        return 0;
    }
    return 1;
}

/* Per-frame update of the dialog `result`: ticks its input, fade level and
 * helpers, then runs the +0x8 state: 1 pages the text (consuming a pending
 * ring page or calling func_02063678 once +0x24 is set), 2..5 count down +0xc
 * and move to the next state. */
void func_02063b80(Unk061798ResultB *result)
{
    Unk061798Object *text;

    func_020641c4();
    func_020641f0((Unk061798Object *)result);
    text = result->unk_0000;
    if (result->unk_0070 != 0) {
        if (result->unk_0074 < 16) {
            result->unk_0074++;
        }
    }
    func_02063e3c(result);
    func_02063ecc(result);
    switch (result->unk_0008) {
    case 0:
        break;
    case 1:
        if ((s32)result->unk_000c > 0) {
            result->unk_000c--;
            return;
        }
        if (result->unk_0050 == 0) return;
        if (func_02062a74(result->unk_0000) != 0) return;
        if (Unk061798_RingPending((Unk061798Layout *)&text->unk_0050)
            && func_02062a3c(result->unk_0000) != 0) {
            if (Unk061798_RingPaged((Unk061798Layout *)&text->unk_0050)) {
                result->unk_0024 = 1;
            } else {
                /* Direct casts avoid allocating a separate ring register (required to match MWCC). */
                text->unk_0020 = ((Unk061798Layout *)&text->unk_0050)->unk_000c[(((Unk061798Layout *)&text->unk_0050)->unk_0008 + 1) % 5];
                ((Unk061798Setup *)text)->unk_0038--;
                ((Unk061798Layout *)&text->unk_0050)->unk_0008 = (((Unk061798Layout *)&text->unk_0050)->unk_0008 + 1) % 5;
                ((Unk061798Layout *)&text->unk_0050)->unk_0030--;
                text->unk_0010 = 1;
                text->unk_0018--;
            }
        }
        if (result->unk_0024 == 0) return;
        if (func_02062a3c(result->unk_0000) != 0) {
            if (!Unk061798_RingPending((Unk061798Layout *)&text->unk_0050)) {
                Unk0a0ce4_Unk_0a0da4(7);
            }
            if (func_02063678(result->unk_0000, 0, result->unk_002c) != 0) {
                result->unk_002c = 0;
            }
            func_02064370(result);
        } else {
            func_02063610(result->unk_0000);
            result->unk_002c = 0;
        }
        result->unk_0024 = 0;
        break;
    case 2:
        result->unk_000c--;
        if ((s32)result->unk_000c < 1) {
            result->unk_0008 = 1;
        }
        break;
    case 3:
        result->unk_000c--;
        if ((s32)result->unk_000c < 1) {
            result->unk_0008 = 0;
            result->unk_004c = 0;
        }
        break;
    case 4:
        result->unk_000c--;
        if ((s32)result->unk_000c < 1) {
            func_02065ca8();
        }
        break;
    case 5:
        result->unk_000c--;
        if ((s32)result->unk_000c < 1) {
            func_0205a21c(result->unk_0000->unk_0000, 0);
            func_02059ec8(result->unk_0000->unk_0000, 0);
            func_02062140(result->unk_0000);
            result->unk_0008 = 1;
            result->unk_005c = 1;
        }
        break;
    }
}

extern s32 func_0204f8f0(u32 code, u32 active);
extern s32 func_0204fb38(u32 code, u32 value);
extern void func_0205e6a8(u32 value);
extern void func_0205e484(u32 value, s32 mode);
extern void func_0205e590(u32 value);
extern void ImageObj_Unk_07782c(u32 value, s32 slot);
extern void ImageObj_Unk_07784c(s32 slot);
extern void ImageObj_Unk_077860(u32 value, s32 slot);
extern void ImageObj_Unk_077880(s32 slot);
extern void ImageObj_Unk_077894(u32 value, s32 slot);
extern void ImageObj_Unk_0778d4(s32 slot);

/* Process consecutive control codes in the text slot. The 0x8001 line
 * marker can end a page, while 0x8004 starts a timed wait immediately.
 * Return the stop flag to the caller that advances visible text. */
s32 func_02062434(Unk061798Object *o)
{
    Unk061798Setup *view = (Unk061798Setup *)o;
    s32 stop = 0;
    u32 code = Unk0d297c_Unk_0d32ac(&o->unk_0014);
    while (func_0204f9d8(code) == 1) {
        u32 active = o->unk_0084;
        s32 blocked;
        switch (code) {
        case 0x8001:
            view->unk_0038++;
            if ((o->unk_0050 != 0) && view->unk_0038 >= 3) {
                view->unk_0038--;
                o->unk_0010 = 2;
                /* The lookahead at 02062514 reads +0x24 independently
                 * of the increment after the marker check. */
                if (((const u16 *)o->unk_0014)[((volatile Unk061798Object *)o)->unk_0024] == 0x8002) {
                    o->unk_0024++;
                    func_0206358c(o);
                }
                if (!Unk061798_RingPending((Unk061798Layout *)&o->unk_0050)) {
                    func_0206358c(o);
                }
                stop = 1;
            } else {
                o->unk_0037 = 0;
            }
            break;
        case 0x8002:
        case 0x8005:
            if (func_02061eb4(o, 2) != 0) {
                o->unk_0010 = 3;
            } else {
                o->unk_0010 = 2;
            }
            o->unk_0084 = 0;
            stop = 1;
            break;
        case 0x8003:
            o->unk_0018++;
            break;
        case 0x8006:
            o->unk_0018++;
            if (func_0204f8f0(code, active) != 0) {
                switch (Unk0d297c_Unk_0d32ac(&o->unk_0014)) {
                default:
                    break;
                case 0:
                    func_0206358c(o);
                    break;
                case 1:
                    func_02063584(o, -1);
                    break;
                case 2:
                    func_02063584(o, 0);
                    break;
                case 3:
                    func_02063584(o, 2);
                    break;
                case 4:
                    func_02063584(o, 4);
                    break;
                }
            }
            o->unk_0018++;
            break;
        case 0x8007:
            o->unk_0018++;
            if (Unk0d297c_Unk_0d32ac(&o->unk_0014) == 0) {
                blocked = 1;
            } else {
                blocked = 0;
            }
            o->unk_0088 = blocked;
            if (blocked != 0) {
                o->unk_0084 = 0;
            }
            break;
        case 0x8004:
            o->unk_0018++;
            o->unk_004e = (s16) Unk0d297c_Unk_0d32ac(&o->unk_0014);
            o->unk_004c = 0;
            o->unk_0018++;
            return 1;
        case 0x800a:
            o->unk_0018++;
            if (func_0204f8f0(code, active) != 0) {
                func_0205e6a8(Unk0d297c_Unk_0d32ac(&o->unk_0014));
            }
            o->unk_0018++;
            return 0;
        case 0x800b:
            o->unk_0018++;
            func_0205e484(Unk0d297c_Unk_0d32ac(&o->unk_0014), 0);
            o->unk_0018++;
            return 0;
        case 0x800c:
            o->unk_0018++;
            func_0205e590(Unk0d297c_Unk_0d32ac(&o->unk_0014));
            o->unk_0018++;
            return 0;
        case 0x8014:
            o->unk_0018++;
            ImageObj_Unk_07782c(Unk0d297c_Unk_0d32ac(&o->unk_0014), 2);
            o->unk_0018++;
            return 0;
        case 0x8015:
            o->unk_0018++;
            Unk0d297c_Unk_0d32ac(&o->unk_0014);
            ImageObj_Unk_07784c(2);
            o->unk_0018++;
            return 0;
        case 0x8016:
            o->unk_0018++;
            ImageObj_Unk_077860(Unk0d297c_Unk_0d32ac(&o->unk_0014), 1);
            o->unk_0018++;
            return 0;
        case 0x8017:
            o->unk_0018++;
            Unk0d297c_Unk_0d32ac(&o->unk_0014);
            ImageObj_Unk_077880(1);
            o->unk_0018++;
            return 0;
        case 0x8018:
            o->unk_0018++;
            ImageObj_Unk_077894(Unk0d297c_Unk_0d32ac(&o->unk_0014), 0);
            return 0;
        case 0x8019:
            o->unk_0018++;
            Unk0d297c_Unk_0d32ac(&o->unk_0014);
            ImageObj_Unk_0778d4(0);
            return 0;
        case 0x801e:
            o->unk_0018++;
            func_02065cfc(0, func_0204fb38(code, Unk0d297c_Unk_0d32ac(&o->unk_0014)));
            o->unk_0018++;
            return 0;
        case 0x801f:
            o->unk_0018++;
            func_02065cfc(1, func_0204fb38(code, Unk0d297c_Unk_0d32ac(&o->unk_0014)));
            o->unk_0018++;
            return 0;
        }
        o->unk_0018++;
        if (o->unk_0018 >= (s32)o->unk_0024) {
            o->unk_0018 = o->unk_0024;
            break;
        }
        code = Unk0d297c_Unk_0d32ac(&o->unk_0014);
    }
    return stop;
}

extern u16 Unk0d297c_Unk_0d32e8(const void *slot, s32 index);

/* Consume a line from the slot or drain the saved offsets at end of text. */
s32 func_02063678(Unk061798Object *o, s32 reset, s32 force)
{
    Unk061798Layout *layout = (Unk061798Layout *)&o->unk_0050;
    Unk061798Setup *view = (Unk061798Setup *)o;
    s32 count;
    if (!Unk061798_RingPending(layout)) {
        func_0206358c(o);
        o->unk_0084 = 0;
        o->unk_0088 = 0;
    }
    if (force && !o->unk_0088) {
        func_02063584(o, -1);
        o->unk_0084 = 1;
    }
    o->unk_0010 = 0;
    if (!Unk0d297c_Unk_0d32e8(&o->unk_0014, o->unk_0024)) {
        if (Unk061798_RingPending(layout)) {
            /* Flat Unk061798Setup offsets alias layout->unk_000c/0008/0030; kept flat for MWCC register match. */
            view->unk_0020 = view->unk_005c[(view->unk_0058 + 1) % 5];
            view->unk_0038--;
            view->unk_0058 = (view->unk_0058 + 1) % 5;
            view->unk_0080--;
            o->unk_0010 = 1;
            return 1;
        }
        o->unk_003c = 1;
        return 0;
    }
    o->unk_0020 = o->unk_0024;
    if ((o->unk_003c && reset) || !o->unk_003c) {
        func_02062044(o);
    }
    if (o->unk_0050) {
        if (Unk061798_RingPaged(layout)) {
            layout->unk_0030 = layout->unk_0030 == 0 ? 2 : layout->unk_0030 - 1;
            layout->unk_000a = layout->unk_0008 + layout->unk_0009;
            layout->unk_000a %= 5;
            layout->unk_0008 = layout->unk_0008 + 1;
            layout->unk_0008 %= 5;
            layout->unk_0009--;
        } else {
            o->unk_0059 = 0;
        }
        layout->unk_0026[(layout->unk_0008 + layout->unk_0009) % 5] = 0;
    }
    if (o->unk_0000) {
        count = func_02060600(o, Unk0d297c_Unk_0d32f8(&o->unk_0014));
    } else {
        count = func_020635a4(o);
    }
    o->unk_0024 += count;
    if (!o->unk_0050) {
        o->unk_0018 = o->unk_0020;
    }
    o->unk_0010 = 1;
    return 1;
}

extern u32 func_0204f8d8(u32 code);
extern u32 func_0204fa0c(u32 selector);
extern s32 func_0204fb14(u32 index);
extern void *func_0204fce8(u32 id);
extern const u16 *Unk095560_Unk_0957c0(u32 value);
extern const u16 *Unk09974c_Unk_099bac(u32 value);
extern const u16 *Unk095560_Call_0a1814(s32 id);
extern const u16 *Unk095560_Call_0a1834(s32 id);
extern const u16 *Unk095560_Thunk_020cb044(u32 index);
extern s32 Unk044394_HasEntry(s32 id);
extern s32 func_0209993c(u32 value);
extern u32 Unk10a034_Get_data_02176e3c(void);
extern const u16 *Unk0d297c_Unk_0d2f18(u32 value);
extern const u16 *Unk0d297c_Unk_0d2f3c(u32 value);
extern const u16 *func_020d2f60(u32 index);
extern const u16 *Unk0d297c_Unk_0d3034(u32 first, u32 second);
extern Unk061798IdEntry *Unk10a034_GetEntry8(s32 index);
extern Unk061798IdEntry *Unk10a034_Unk_10afc0(void);
extern void Unk10a034_Unk_10af40(s32 value);
extern s32 Unk0cb0d0_IsAbove15e(s32 id);
extern void func_020cb21c(s32 id);
extern Unk061798NameRecord *func_020cb1a0(s32 id);
extern const u16 *func_020cb0d0(s32 id);
extern const u16 *func_020cb12c(s32 id);
extern s32 Unk02f2a8_Unk_03550c(u16 *out, u32 capacity, s32 value);
extern const char data_02143c28[];
extern const char data_02143c2c[];
extern const char data_02143c30[];
extern const char data_02143c34[];
extern const u16 data_02143c38[];
extern const char data_02143c3c[];
extern const char data_02143c40[];

/* Expands the text command codes 0x8065..0x8098: appends the substituted text
 * for code to vec, taking the command's operand from the halfword after the
 * cursor when the code has one. Returns func_0204f8d8(code), which the caller
 * func_02063100 passes to func_02063364 as the skip count; codes outside the
 * command range return 0 and append nothing. */
s32 func_02062a88(s32 code, void *vec, Unk061798Stream *cursor)
{
    u32 operand;
    s32 skip;
    s32 operands;

    if ((u32)code <= 0x8064 || (u32)code >= 0x83e8) {
        return 0;
    }
    operands = func_0204f8c0(code);
    skip = func_0204f8d8(code);
    operand = 0;
    if (operands) {
        operand = (cursor->data + cursor->unk_0004)[1];
    }
    u16 text[32] = {0};

    switch (code) {
    case 0x8065:
        func_020634a0(vec, (const u16 *)func_0204fa0c(operand & 0xff), skip);
        break;
    case 0x8066:
        func_020634a0(vec, Unk095560_Unk_0957c0(operand), skip);
        break;
    case 0x8067:
        func_020634a0(vec, Unk09974c_Unk_099bac(func_0204fb38(code, operand)), skip);
        break;
    case 0x8068:
        func_020634a0(vec, Unk095560_Call_0a1814(func_0204fb38(code, operand)), skip);
        break;
    case 0x8069:
        func_020634a0(vec, Unk095560_Call_0a1834(func_0204fb38(code, operand)), skip);
        break;
    case 0x806a:
        if (Unk044394_HasEntry(0xa)) {
            func_020634a0(vec, Unk095560_Thunk_020cb044(func_0204fb38(code, operand)), skip);
        }
        break;
    case 0x806b:
        func_02061d44(1, text, data_02143c28,
                      (u16)func_0209993c(func_0204fb38(code, operand)));
        func_020634a0(vec, text, skip);
        break;
    case 0x806c:
        func_02061d44(1, text, data_02143c2c, func_0204fb38(code, operand));
        func_020634a0(vec, text, skip);
        break;
    case 0x806d:
        func_020634a0(vec, func_0204fce8(operand), skip);
        break;
    case 0x806e: {
        u16 glyph[2] = {0};

        glyph[0] = operand + 0x9f5;
        func_020634a0(vec, glyph, skip);
        break;
    }
    case 0x806f:
        func_020634a0(vec, Unk0d297c_Unk_0d2f18(Unk10a034_Get_data_02176e3c()), skip);
        break;
    case 0x8070:
        func_020634a0(vec, func_020d2f60(Unk10a034_Get_data_02176e3c()), skip);
        break;
    case 0x8071: {
        Unk061798IdEntry *entry =
            Unk10a034_GetEntry8((u16)func_0204fb38(code, operand) - 1);

        func_020634a0(vec, Unk0d297c_Unk_0d3034(entry->unk_0000, entry->unk_0002), skip);
        break;
    }
    case 0x8072:
        func_02061d44(1, text, data_02143c30,
                      (u16)Unk10a034_GetEntry8(
                          (u16)func_0204fb38(code, operand) - 1)->unk_0004);
        func_020634a0(vec, text, skip);
        break;
    case 0x8073: {
        Unk061798IdEntry *entry = Unk10a034_Unk_10afc0();

        func_020634a0(vec, Unk0d297c_Unk_0d3034(entry->unk_0000, entry->unk_0002), skip);
        break;
    }
    case 0x8074:
        func_02061d44(1, text, data_02143c34, (u16)Unk10a034_Unk_10afc0()->unk_0004);
        func_020634a0(vec, text, skip);
        break;
    case 0x8075:
        func_020634a0(vec, data_02143c38, skip);
        break;
    case 0x8076:
        func_020634a0(vec, Unk0d297c_Unk_0d2f3c(Unk10a034_Get_data_02176e3c()), skip);
        break;
    case 0x8077:
        Unk10a034_Unk_10af40(operand);
        break;
    case 0x807d:
        func_020634a0(vec, Unk095560_Thunk_020cb044(func_0204fb14(0xa)), skip);
        break;
    case 0x807e: {
        s32 id = func_0204fb14(0xa);

        if (id == 0) {
            id = 1;
        }
        if (Unk0cb0d0_IsAbove15e(id)) {
            func_020cb21c(id);
            func_02061d44(1, text, data_02143c3c, 0);
        } else {
            func_02061d44(1, text, data_02143c40, func_020cb1a0(id)->unk_0022);
        }
        func_020634a0(vec, text, skip);
        break;
    }
    case 0x807f: {
        s32 id = func_0204fb14(0xa);

        if (id == 0) {
            id = 1;
        }
        func_020634a0(vec, func_020cb0d0(id), skip);
        break;
    }
    case 0x8080: {
        s32 id = func_0204fb14(0xa);

        if (id == 0) {
            id = 1;
        }
        func_020634a0(vec, func_020cb12c(id), skip);
        break;
    }
    case 0x808c:
        if (Unk02f2a8_Unk_03550c(text, 6, func_0204fb38(0x808c, operand))) {
            func_020634a0(vec, text, skip);
        }
        break;
    case 0x8096:
        func_02061e44(1, text, func_0204fb38(0x808c, operand));
        func_020634a0(vec, text, skip);
        break;
    case 0x8097: {
        u32 value = func_0204fb38(0x806c, operand);
        char format[4] = {0};
        s32 width;

        format[0] = '%';
        width = func_0204fb14(5);
        if (width < 1) {
            width = 1;
        }
        if (width > 8) {
            width = 8;
        }
        format[1] = width + '0';
        format[2] = 'd';
        func_02061d44(1, text, format, value);
        func_020634a0(vec, text, skip);
        break;
    }
    case 0x8098:
        text[0] = 0x1f;
        text[1] = 0;
        func_020634a0(vec, text, skip);
        break;
    }
    return skip;
}

/* Borrowed 16-byte record filled by func_02060dd4 and drawn by func_02059f70. */
typedef struct Unk061798TextRect {
    u32 unk_0000[4];
} Unk061798TextRect;

extern s32 func_020babdc(void);
extern void func_02060dd4(Unk061798TextRect *out, Unk061798Object *object,
                          s32 a, s32 line, s32 depth);
extern void func_02059f70(Unk061798Object *text, u32 flags, s32 x, s32 y,
                          Unk061798TextRect *rect, s32 a, s32 depth);

/* Draws the shared singleton's caption when its object's +0x50 mode is 1.
 * In mode 2 it draws the caption lines, the cursor frame at the selected row
 * (from func_020babdc) and then the choice rows. The frame is skipped until
 * func_02064268 accepts; the caption block runs only when the object's +0x10
 * state is neither 0 nor 1. The separate lineX origin keeps the loop's two
 * coordinates in the original r5/r10 callee-saved pair (see the doc entry). */
void func_02065078(void)
{
    s32 lineX;
    Unk061798ResultB *result;
    s32 hidden;
    Unk061798Object *object;
    Unk061798Layout *layout;
    s32 selected;
    s32 x;
    s32 blink;
    s32 angle;
    u32 count;
    s32 y;
    s32 i;
    s32 cursorY;

    result = func_02063a60();
    object = result->unk_0000;
    layout = (Unk061798Layout *)&object->unk_0050;
    if (result->unk_0050 == 0) return;
    switch (result->unk_0050) {
    case 1:
        func_02060b60(1, object, result->unk_0010 + 22,
                      result->unk_0012 + 147, 0, 20);
        break;
    case 2:
        selected = func_020babdc();
        func_02057ddc(-1);
        x = result->unk_0010;
        y = result->unk_0012 + 147;
        if (layout->unk_003c == -1) {
            count = layout->unk_0009;
        } else if (layout->unk_003c == 2) {
            u32 half = (u32)layout->unk_0040 >> 1;
            if (layout->unk_0040 & 1) half = (u8)(half + 1);
            count = (u8)(layout->unk_0041 + half);
        } else {
            count = (u8)(layout->unk_0041 + layout->unk_0040);
        }
        if (count < 3 || count > 5) {
            hidden = 0;
        } else {
            hidden = (u8)(count - 3);
        }
        if (hidden != 0) y -= hidden * 13;
        if (layout->unk_0041 > 0) {
            func_02060b60(1, object, x + 22, y, 0, 20);
        }
        if (func_02062a3c(object) == 0) {
            func_02057df8();
            return;
        }
        y += layout->unk_0041 * 13;
        if (func_02064268((Unk061798Object *)result) != 0) {
            blink = 0;
            angle = result->unk_0028;
            if (result->unk_0008 == 5) {
                angle = 0;
                if ((s32)result->unk_000c > 5 &&
                    (s32)result->unk_000c % 4 < 2) {
                    blink = 1;
                }
            }
            cursorY = y + 1;
            if (layout->unk_003c == 2) {
                s32 width;
                s32 dy;
                s32 dx;
                u32 index;
                u32 size;
                width = func_0206232c(result->unk_0000, 10);
                dx = width * (selected & 1);
                dy = (selected / 2) * 13;
                index = (u8)(layout->unk_0041 + (u8)selected);
                size = index >= 10 ? 0 : layout->unk_0043[index];
                if (size >= 8) size = 8;
                func_020644c0(29 + dx, cursorY + dy, angle, size, blink);
            } else {
                func_020644c0(29, selected * 13 + cursorY, angle,
                              layout->unk_0020[(u8)((layout->unk_0041 + selected) % 5)],
                              blink);
            }
        }
        lineX = result->unk_0010;
        func_02057ddc(-0x9500);
        for (i = 0; i < layout->unk_0040; i++) {
            Unk061798TextRect rect;
            func_02060dd4(&rect, result->unk_0000, 0,
                          i + layout->unk_0041, 20);
            func_02059f70(object->unk_0000, 0, lineX + 33, y, &rect, 0, 20);
            y += 13;
        }
        func_02057df8();
        break;
    }
}
