#ifndef LIBS_UNKNOWN_LIB_02061798_H
#define LIBS_UNKNOWN_LIB_02061798_H

#include "types.h"

/* Object returned through func_02063a44; it is a different global
 * from the one behind Unk061798ResultB. */
typedef struct Unk061798ResultA Unk061798ResultA;

/* Render object whose fields these functions update; defined below. */
typedef struct Unk061798Object Unk061798Object;

/* Object returned through func_02063a60; it is distinct from
 * Unk061798ResultA and is backed by data_0216b9a8 + 4. Only the words touched
 * by this unit are named; the rest is padding. The +0 word is the render
 * object tested by func_0206557c, and +0x8/+0xc/+0x58 are the state words set
 * by func_02065c10. */
typedef struct Unk061798ResultB {
    Unk061798Object *unk_0000;
    Unk061798Object *unk_0004;
    u32 unk_0008;
    u32 unk_000c;
    s16 unk_0010;
    s16 unk_0012;
    s32 unk_0014;
    u32 unk_0018;
    u32 unk_001c;
    u32 unk_0020;
    u32 unk_0024;
    u32 unk_0028;
    u32 unk_002c;
    s8 unk_0030;
    u8 pad_0031;
    s16 unk_0032;
    s16 unk_0034;
    u8 pad_0036[2];
    u32 unk_0038;
    u32 unk_003c;
    s8 unk_0040;
    u8 pad_0041[3];
    u32 unk_0044;
    s8 unk_0048;
    u8 pad_0049[3];
    u32 unk_004c;
    u32 unk_0050;
    u8 unk_0054;
    u8 unk_0055;
    u8 pad_0056[2];
    u32 unk_0058;
    s32 unk_005c;
    u32 unk_0060;
    u32 unk_0064;
    u8 unk_0068;
    u8 pad_0069[3];
    u32 unk_006c;
    u32 unk_0070;
    u8 unk_0074;
} Unk061798ResultB;

/* Borrowed info block behind the +0x10 pointer of a font data record; the
 * +0xc word is compared with 1 and 6 by func_02062044. */
typedef struct Unk061798FontInfo {
    u8 pad_0000[0xc];
    u32 unk_000c;
} Unk061798FontInfo;

/* Borrowed font data behind the pointer at +0x28 of a font record; callers
 * read fields +0x0c and +0x10->+0x0c through it (call site 0x020601f4). */
typedef struct Unk061798FontData {
    u8 pad_0000[0xc];
    u32 unk_000c;
    Unk061798FontInfo *unk_0010;
} Unk061798FontData;

/* Partial view of the 56-byte record selected by func_020618cc: sixteen u16
 * entries at +0 used as a glyph table, an id at +0x20, two header bytes and a
 * pointer at +0x28 that callers dereference. */
typedef struct Unk061798Font {
    u16 unk_0000[16];
    u32 unk_0020;
    u8 unk_0024;
    u8 unk_0025;
    u8 pad_0026[2];
    Unk061798FontData *unk_0028;
    u32 *unk_002c;
    u16 *unk_0030;
    s32 unk_0034;
} Unk061798Font;

/* Borrowed 8-byte entry read by func_02062a88: two halfwords forwarded to
 * Unk0d297c_Unk_0d3034 and a word printed through a format string. */
typedef struct Unk061798IdEntry {
    u16 unk_0000;
    u16 unk_0002;
    u32 unk_0004;
} Unk061798IdEntry;

/* Borrowed prefix of the func_020cb1a0 record; only the byte at +0x22 is
 * read by func_02062a88. */
typedef struct Unk061798NameRecord {
    u8 pad_0000[0x22];
    u8 unk_0022;
} Unk061798NameRecord;

/* Descriptor at data_0216b5a0: data_0216b5a8 follows it immediately in bss,
 * matching the +0 pointer and the 1024-byte extent cleared by func_02063920. */
typedef struct Unk061798Buffer {
    u8 *unk_0000;
    s32 unk_0004;
} Unk061798Buffer;

/* Borrowed halfword vector (buffer, signed count, signed capacity) walked by
 * func_020634a0 and its push provider Unk0d297c_PushU16 at 0x020d3264. */
typedef struct Unk061798U16Vec {
    u16 *unk_0000;
    s32 unk_0004;
    s32 unk_0008;
} Unk061798U16Vec;

/* Five-word stream cursor used by Unk0d297c_Unk_0d3250: +0 is the halfword
 * source, +4 the index, and +0xc/+0x10 are cleared by the setup helper. */
typedef struct Unk061798Stream {
    const u16 *data;
    s32 unk_0004;
    s32 unk_0008;
    s32 unk_000c;
    s32 unk_0010;
} Unk061798Stream;

/* The four-entry font registry walked by func_02061798 and func_020618cc. */
extern Unk061798Font data_0216b4c0[4];
/* Text buffer descriptor initialised by func_02063920. */
extern Unk061798Buffer data_0216b5a0;
/* The 1024-byte buffer at data_0216b5a0 + 8 cleared by func_02063920. */
extern u8 data_0216b5a8[0x400];

/* Partial view of the larger render object whose fields these functions
 * update. Only bytes touched by this unit are named; the rest is padding. */
struct Unk061798Object {
    Unk061798Object *unk_0000;
    u32 unk_0004;
    u32 unk_0008;
    u32 unk_000c;
    u32 unk_0010;
    void *unk_0014;
    s32 unk_0018;
    u32 unk_001c;
    u32 unk_0020;
    u32 unk_0024;
    u32 unk_0028;
    u32 unk_002c;
    u32 unk_0030;
    s8 unk_0034;
    s8 unk_0035;
    s8 unk_0036;
    s8 unk_0037;
    u32 unk_0038;
    u32 unk_003c;
    u8 pad_0040[4];
    u32 unk_0044;
    u32 unk_0048;
    s16 unk_004c;
    u16 unk_004e;
    u32 unk_0050;
    u32 unk_0054;
    u8 pad_0058;
    u8 unk_0059;
    u8 pad_005a[2];
    u32 unk_005c;
    u8 pad_0060[8];
    s8 unk_0068;
    u8 pad_0069[3];
    s32 unk_006c;
    u8 pad_0070[0x11];
    s8 unk_0081;
    u8 pad_0082[2];
    u32 unk_0084;
    u32 unk_0088;
    s32 unk_008c;
    u8 unk_0090;
    s8 unk_0091;
    u8 pad_0092[0xe];
    s32 unk_00a0;
    u32 unk_00a4;
    s32 unk_00a8;
    u32 unk_00ac;
    s32 unk_00b0;
};

/* Returns the first borrowed font record with this id, or null if absent. */
Unk061798Font *func_020618cc(u32 id);
/* Clears the id word of every entry in the four-entry font registry. */
void func_02061798(void);
/* Returns the +0x28 pointer of the font record selected by id. */
Unk061798FontData *func_0206190c(u32 id);
/* Returns a pointer to the first header byte (+0x24) of the font record. */
u8 *func_02061950(u32 id);
/* Returns the first header byte (+0x24) of the font record selected by id. */
u8 func_02061960(u32 id);
/* Returns the second header byte (+0x25) of the font record selected by id. */
u8 func_02061970(u32 id);
/* Tail wrapper: selects a font record by id; its glyph table starts at +0. */
Unk061798Font *func_0206191c(u32 id);
/* Returns entry index-1 of the font record's +0x2c table, or entry 0 when the
 * index is at or above the signed +0x34 count. */
u32 *func_02061928(u32 id, s32 index);
/* Tail wrapper: returns the second header byte of the font record for id,
 * which callers pass in r0; the unused second argument follows the original
 * call setup (r1). */
u8 func_020619f8(u32 id, s32 index);
/* Releases the object's +0x14 slot when its state word is 1 or 3. */
void func_02062a00(Unk061798Object *object);
/* Returns the +0x28 font pointer selected by the object's font id. */
Unk061798FontData *func_02062a2c(Unk061798Object *object);
/* Clears the two halfwords at +0x4c and +0x4e. */
void func_02063490(Unk061798Object *object);
/* Stores a 32-bit value at +0x30. */
void func_0206357c(Unk061798Object *object, u32 value);
/* Stores the signed byte at +0x34; func_0206358c passes the signed byte at
 * +0x81 through it, so the parameter stays signed. */
void func_02063584(Unk061798Object *object, s8 value);
/* Copies the signed byte at +0x81 into the byte at +0x34. */
void func_0206358c(Unk061798Object *object);
/* Stores a 32-bit value at +0x48. */
void func_0206359c(Unk061798Object *object, u32 value);
/* Tail wrapper: appends a character code and returns Unk061798ResultA. */
Unk061798ResultA *func_02063a44(const void *text, u32 code);
/* Returns the singleton object stored at data_0216b9a8 + 4, or null. */
Unk061798ResultB *func_02063a50(void);
/* Tail wrapper: returns the shared Unk061798ResultB singleton, or null. */
Unk061798ResultB *func_02063a60(void);
/* Sets the object's +0x24 word and clears +0x2c when device 0 has mask 1;
 * returns the device query result. */
s32 func_02063f54(Unk061798Object *object);
/* Increments the singleton's +0x28 word, wrapping it at 0xffff to zero. */
void func_020641c4(void);
/* Decrements the signed +0x68 byte when func_0206557c returns non-zero. */
void func_020641f0(Unk061798Object *object);
/* True when any bit of mask is set in the word at +0x4 of the object. */
s32 func_02061eb4(Unk061798Object *object, u32 mask);
/* True when the word at +0x10 of the object is zero. */
s32 func_02062a74(Unk061798Object *object);
/* True when the signed byte at +0x68 of the object is positive. */
s32 func_020642a8(Unk061798Object *object);
/* True when the object's +0x38 word is neither 1 nor 3. */
s32 func_0206431c(Unk061798Object *object);
/* True when the object's +0x44 word is neither 1 nor 3. */
s32 func_0206433c(Unk061798Object *object);
/* Stores 2 at +0x8 and 5 at +0xc of the object. */
void func_0206435c(Unk061798Object *object);
/* Stores value at +0 of the shared bss object data_0216b9a8. */
void func_02065604(u32 value);
/* Stores value at +0x1c of the func_02063a60 singleton. */
void func_02065614(u32 value);
/* Tail wrapper: calls func_020656ac with the object and -1. */
s32 func_0206569c(void *object);
/* Clears the shared text buffer and points its descriptor at data_0216b5a8. */
void func_02063920(void);
/* Tail wrapper: appends 0x8001 through func_02063954. */
Unk061798ResultA *func_02063a30(const void *text);
/* Sets or clears bits of mask in the object's +0x4 word: mode 1 sets, any
 * other mode clears. */
void func_02061e98(Unk061798Object *object, u32 mask, s32 mode);
/* Forwards a, b and the fourth argument to func_02060a48 (the third argument
 * is dropped) and returns the new record, or null. */
void *func_020629ac(u32 a, u32 b, u32 ignored, u32 c);
/* Returns count times the signed glyph advance of the object's font record. */
s32 func_0206232c(Unk061798Object *object, s32 count);
/* True when the object's +0x10 word is neither 0 nor 1. */
s32 func_02062a3c(Unk061798Object *object);
/* True when the object's +0x10 word is 2 or 3. */
s32 func_02062a5c(Unk061798Object *object);
/* Calls func_02065374 when the result's +0x6c word is 0 or 2. */
void func_0206541c(Unk061798ResultB *result);
/* Calls func_02065374 when the result's +0x6c word is 1 or 2. */
void func_02065438(Unk061798ResultB *result);
/* True when the shared result singleton exists. */
s32 func_0206552c(void);
/* True when the render object behind the shared singleton has a +0x10 word
 * other than 0 or 1; returns 0 when the singleton is absent. */
s32 func_0206557c(void);
/* Returns the +0x5c word of the shared singleton, or 0 when it is absent. */
s32 func_0206559c(void);
/* Stores value at +0x20 of the shared result singleton. */
void func_02065628(u32 value);
/* Clears the singleton's +0x60/+0x64 words and calls func_0206563c(0). */
void func_0206567c(void);
/* Tail wrapper: calls func_020658b4 with the object and two 1 arguments. */
void func_020658a0(void *object);
/* Applies mode through func_02065864, then value through func_020bac00 unless
 * mode is -1. */
void func_020658b4(void *object, s32 mode, u32 value);
/* Sends the message object for `message` to func_020656ac with mode -1. */
void func_0206597c(s32 message);
/* Releases both render objects of the shared singleton through
 * func_02062a00. */
void func_02065b74(void);
/* Marks the shared singleton as state 2/0 and forwards its object's +0x90
 * byte to func_020babec. */
void func_02065b98(void);
/* Runs func_02065bc0, then sets +0x8, +0xc and +0x58 of the shared singleton
 * to 1. */
void func_02065c10(void);
/* Moves the shared singleton to state 3/5 and releases its render objects. */
void func_02065c30(void);
/* Moves the shared singleton to state 4/5 and releases its render objects. */
void func_02065c58(void);
/* Moves the shared singleton to state 3/0 and releases its render objects. */
void func_02065c80(void);
/* Moves the shared singleton to state 0/0 and clears its +0x4c word. */
void func_02065ca8(void);
/* True when the singleton is absent or its render object's +0x3c word is 1. */
s32 func_02065cd0(void);

/* Dispatches state 1 to the command provider; other states do nothing. */
void func_02063b4c(void *object, const u32 *state);
/* Sets parent and child flags when device zero reports mask 0x400. */
void func_02063f84(Unk061798Object *object);
/* Sends command 25 when no singleton exists, and returns one. */
s32 func_02065498(void);
/* Returns a borrowed optional font-table entry, with an upper-bound clamp. */
u16 *func_02061980(u32 id, s32 index);
/* True when the singleton and its +0x4c flag and +8 state are nonzero. */
s32 func_02065544(void);
/* Releases a nullable object through its providers in original order. */
void func_020629c4(Unk061798Object *object);
/* Applies mode; -1 suppresses shared state/provider updates afterward. */
void func_02065864(void *object, s32 mode);

/* Borrowed four-word metric output; the existing +8 origin is preserved. */
typedef struct Unk061798Metrics {
    s32 unk_0000, unk_0004, unk_0008, unk_000c;
} Unk061798Metrics;
/* Returns glyph advance adjusted by the optional signed bearing pair. */
s32 func_020619b8(u32 id, s32 index);
/* Tests the provider, object state and countdown before allowing progress. */
s32 func_02064268(Unk061798Object *object);
/* Enables the singleton flag once, or clears it when flag is zero. */
void func_0206563c(s32 flag);
/* Releases both render objects and clears the shared singleton references. */
void func_02063b08(Unk061798ResultB *result);
/* Clears the shared state and resets an active child through its providers. */
void func_02064370(Unk061798ResultB *result);
/* Applies an unsigned mode of at least three when no transition is active. */
void func_02065454(u32 mode);
/* Writes vertical metric bounds; count and offset use font metric units. */
void func_02061ec8(Unk061798Object *object, Unk061798Metrics *out, s32 count, s32 offset);
/* Prepares the object's slot and returns the selected setup provider result. */
s32 func_020621c0(Unk061798Object *object);
/* Selects terminal state 2/3 from slot classification and object flag 1. */
s32 func_020632c0(Unk061798Object *object);
/* Requires an active child, eligible mode and both activity words. */
s32 func_02064218(Unk061798Object *object);
/* Sets singleton mode, resetting its signed halfword pair for modes 0/1. */
void func_020655b4(s32 mode);
/* Ensures and prepares the singleton, activating its state when idle. */
void func_02065bc0(void);
/* Returns a one-based sentinel-table index, or fallback index one. */
u16 func_02061bd4(u32 id, u16 code);
/* Writes decoded font indices for the clamped letter selector (1..26). */
void func_02061e44(u32 id, u16 *out, s32 letter);
/* Advances past the signed threshold, repeatedly while it equals -1. */
void func_02063308(Unk061798Object *object);
/* Counts text halfwords through the zero terminator outside command
 * payloads; the typed candidate remains on the hard list until the
 * func_02062208/func_02062264 symbol split is corrected. */
u32 func_02062208(const u16 *text);
/* True when the slot holds code 0x8001, the threshold is not -1, the second
 * slot read is not 0x8002 and the +0x50 mode is nonzero. */
s32 func_02062350(Unk061798Object *object);
/* Advances the object's cursor, or its text processing once the cursor is full. */
void func_02062948(Unk061798Object *object);
/* Starts a forced advance or drains the text; returns 1 when it did either. */
s32 func_02063610(Unk061798Object *object);
/* Returns a status code 0..5 for an object in mode 2 (0 for other modes). */
s32 func_020642bc(Unk061798Object *object);
/* Sets the alpha from a 0..16 fade level and draws a full-screen 256x192 quad. */
void func_020643b4(s32 level);
/* Returns 1 when no singleton exists. Returns 0 when its +0x8 state is 3 or 4;
 * otherwise 1 only if both its +0x38 and +0x44 words are idle. */
s32 func_020654cc(void);
/* Registers two message arguments for `id` and shows message 0x50 or 0x51. */
void func_02065b10(s32 kind, s32 id);
/* Zeroes the first registry record with this id and sets its id to -1. */
void func_020617c8(u32 id);
/* Five-slot layout at +0x50. The page step wraps the byte indices before
 * clearing the next halfword in the caller-owned ring. */
typedef struct Unk061798Layout {
    u32 unk_0000;
    u32 unk_0004;
    u8 unk_0008;
    u8 unk_0009;
    u8 unk_000a;
    u8 pad_000b;
    u32 unk_000c[5];
    u8 unk_0020[5];
    u8 pad_0025;
    u16 unk_0026[5];
    u8 unk_0030;
    u8 pad_0031[0xb];
    /* Caption mode (object +0x8c): -1, 2 or another value. */
    s32 unk_003c;
    /* Number of choice rows (object +0x90). */
    u8 unk_0040;
    /* Caption line count, also the first choice line (object +0x91). */
    s8 unk_0041;
    u8 pad_0042;
    /* Per-row value used to size the cursor; size 10 from the index bound. */
    u8 unk_0043[10];
} Unk061798Layout;

/* The setup and line handlers access the signed byte at +0x38 and the
 * five saved offsets at +0x5c within the caller's render object. */
typedef struct Unk061798Setup {
    Unk061798Object *unk_0000;
    u8 pad_0004[0xc];
    u32 unk_0010;
    void *unk_0014;
    s32 unk_0018;
    u8 pad_001c[4];
    u32 unk_0020;
    u32 unk_0024;
    u8 pad_0028[0xf];
    s8 unk_0037;
    s8 unk_0038;
    u8 pad_0039[3];
    u32 unk_003c;
    u8 pad_0040[0xc];
    s16 unk_004c;
    u16 unk_004e;
    u32 unk_0050;
    u32 unk_0054;
    u8 unk_0058;
    u8 unk_0059;
    u8 unk_005a;
    u8 pad_005b;
    u32 unk_005c[5];
    u8 unk_0070[5];
    u8 pad_0075;
    u16 unk_0076[5];
    u8 unk_0080;
    s8 unk_0081;
    u8 pad_0082[2];
    u32 unk_0084;
    u32 unk_0088;
    u32 unk_008c;
    u8 pad_0090[2];
    u8 unk_0092;
    u8 unk_0093[10];
    u8 pad_009d[3];
    s32 unk_00a0;
    u32 unk_00a4;
} Unk061798Setup;

/* Borrowed source description of a queued graphics transfer; the word roles
 * follow the descriptor filled by func_02062140. */
typedef struct Unk061798Source {
    u32 unk_0000;
    u32 unk_0004;
    u32 unk_0008;
    u32 unk_000c;
    u32 unk_0010;
} Unk061798Source;

/* Borrowed view of the child object: its transfer source and the bounds record
 * handed to func_0205aa78. */
typedef struct Unk061798Canvas {
    u8 pad_0000[0x14];
    Unk061798Source *unk_0014;
    u8 unk_0018[1]; /* size not established */
} Unk061798Canvas;

/* Borrowed 36-byte sprite record interpolated and drawn by func_020645ec.
 * x0/y0 are signed origins, x1/y1 unsigned extents, +0x10 the texture index,
 * +0x14 format bits, +0x1c the draw-enable word and +0x20 the extra-color
 * flag. The four tables at data_02143c44 / data_02143e60 / data_0214407c /
 * data_021443dc are arrays of these records. */
typedef struct Unk061798Sprite {
    s32 unk_0000;
    s32 unk_0004;
    u32 unk_0008;
    u32 unk_000c;
    u32 unk_0010;
    u32 unk_0014;
    u32 unk_0018;
    u32 unk_001c;
    u32 unk_0020;
} Unk061798Sprite;

extern Unk061798Sprite data_02143c44[];
extern Unk061798Sprite data_02143e60[];
extern Unk061798Sprite data_0214407c[];
extern Unk061798Sprite data_021443dc[];

/* Caller-owned 36-byte record queued through func_0205b234; this unit writes
 * only the first six words. */
typedef struct Unk061798Transfer {
    u32 unk_0000[6];
    u32 unk_0018[3];
} Unk061798Transfer;

/* Halfword text and the current index into it. */
typedef struct Unk061798Cursor {
    const u16 *unk_0000;
    u32 unk_0004;
} Unk061798Cursor;

/* Resets the object's text state, then forwards the first five arguments to
 * func_020633e0; flags is stored at +0x8c. */
void func_02061fac(Unk061798Setup *object, s8 value, u32 a, u32 b, u32 c, u32 flags);
/* Queues a transfer of the child object's source into its bounds. */
void func_02062140(Unk061798Object *object);
/* Consumes the next text code and returns one when func_020632c0 stops. */
s32 func_020623b8(Unk061798Object *object);
/* Skips count - 1 text entries; on reaching 0xffff, stops at the next 0xfffe. */
void func_02063364(Unk061798Cursor *cursor, s32 count);
/* Counts slot codes up to the first one that stops the run. */
s32 func_020635a4(Unk061798Object *object);
/* Advances the +0x38 transition countdown and finishes it when it expires. */
void func_02063e3c(Unk061798ResultB *result);
/* Advances the +0x44 transition countdown and finishes it when it expires. */
void func_02063ecc(Unk061798ResultB *result);
/* Shows message 13 or 12 about id, according to the id's entry type. */
void func_02065aa4(s32 id, s32 value);
/* Registers a font record by id in a free registry slot, copies the 32-byte
 * glyph table and stores the data, header and count fields; returns 1 on
 * success or 0 when the id exists or no slot is free. */
s32 func_02061828(u32 id, Unk061798FontData *data, u8 header0, u8 header1,
                  const void *glyphs, u32 *table2c, u16 *table30, s32 count);
/* Starts text processing: clears +0x50 and either resets the +0xb0 text state
 * or falls back to func_020633e0; returns the selected provider result. */
s32 func_02061f10(Unk061798Object *object, s8 value, u32 a, u32 b,
                  const u16 *text);
/* Copies classified text into the object's +0x14 slot, expanding 0xffff
 * packed runs and skipping command payloads. */
void func_02063100(Unk061798Object *object, const u16 *text);
/* Steps the object's text stream; returns 1 when a command stops the run. */
s32 func_02062434(Unk061798Object *object);
/* Advances a page of layout-managed text; returns 1 when a line was consumed. */
s32 func_02063678(Unk061798Object *object, s32 reset, s32 force);
/* Per-frame update of the shared result singleton and its render object. */
void func_02063b80(Unk061798ResultB *result);
/* Draws the active sprite pair for a group's interpolation. */
void func_02064978(s32 flag, s32 from, s32 to, s32 frame);
/* Draws a group's idle or interpolating sprites. */
void func_02064bd8(s32 index, s32 scale, s32 frame, s32 dir, u8 group);
/* Draws the shared singleton's frame, sprites and text for the current state. */
void func_02064e14(Unk061798ResultB *result);
/* Counts the text halfwords through zero, command payloads and packed
 * 0xffff..0xfffe byte runs; returns the character count. */
u32 func_02062268(const u16 *text);
/* Resets object text/buffer state and returns 1; forwards the text to
 * func_02062268 and func_02063100 and accumulates the initial count at +0x24. */
s32 func_020633e0(Unk061798Object *object, s8 value, u32 a, u32 b,
                  const u16 *text);
/* Resets the shared result singleton's text/render fields and prepares its
 * child object; tail-calls func_020ba918. */
void func_02063a6c(Unk061798ResultB *result);
/* Draws one 8x4 strip at a y offset of 0..4 chosen by index % 24 for the
 * shared result singleton. */
void func_02064410(s32 index);
/* Runs the active object state: prepares display, calls func_02065078 and
 * draws the strip selected by +0x28 when func_02064218 accepts. */
void func_02065374(Unk061798ResultB *result);
/* Applies mode/value through func_020658b4, then applies flag bits to the
 * shared result singleton and its providers. */
void func_020658dc(void *object, s32 mode, u32 value, u32 flags);

/* Appends text to the vector: a plain string via func_0201703c/copy or a
 * packed 0xffff..0xfffe stream via Unk0d297c_PushU16, bounded by limit. */
u32 func_020634a0(Unk061798U16Vec *vec, const u16 *text, u32 limit);
/* Appends text plus code to the global text buffer at data_0216b5a8. */
Unk061798ResultA *func_02063954(const void *text, u32 code);
/* Switches the singleton's +0x32/+0x34 state and applies its value text. */
void func_02065cfc(s32 mode, s16 value);
/* Measures a text run in font id: plain codes, packed 0xffff.. pairs and
 * early termination at codes >= 0x8000; mode is added per glyph. */
s32 func_02061a04(u32 font, const u16 *text, s32 mode);
/* Writes the four glyph metrics for id/index; optional bearings adjust the
 * values and the return is the final advance query. */
s32 func_02061ae4(Unk061798Metrics *out, u32 id, s32 index, s32 flag);
/* Clears the object's child/slot state and resizes or paints its text. */
s32 func_02062044(Unk061798Object *object);
/* Formats a number through func_02013c3c, maps digits to halfword text and
 * decodes the resulting byte string into out for font id. */
s32 func_02061d44(u32 id, u16 *out, const char *format, u32 value);
/* Applies the entry's sound/message state and registers message arguments. */
void func_020659a4(s32 id, s32 value);
/* Decodes a terminated byte string into caller-owned font indices using the
 * font's +0x2c table and command prefixes from func_0204f914. */
s32 func_02061c28(u32 id, u16 *out, const s8 *text);
/* Polls device 0 for several input masks and updates menu/shared state. */
void func_02063fb8(Unk061798ResultB *result);
/* Advances the singleton while +8 is 1 and +0x1c is active. */
void func_020640c0(Unk061798ResultB *result);
/* Draws a three-strip frame at (x, y) whose middle width follows arg3. */
void func_020644c0(s32 x, s32 y, s32 angle, s32 arg3, s32 force_alpha);
/* Interpolates two 36-byte sprite records by t/5 and submits one quad. */
void func_020645ec(Unk061798Sprite *a, Unk061798Sprite *b, s32 t, s32 extra);
/* Draws a group's idle sprites, or the active pair when d is nonzero. */
void func_02064714(s32 index, s32 b, s32 c, s32 d, u8 e, u8 f, s32 g, s32 h);
/* Draws enabled sprites of group f, choosing the flag-selected tables. */
void func_02064830(s32 flag, s32 b, s32 c, s32 d, s32 e, s32 f);
/* Draws the shared singleton's caption (object mode 1), or its cursor and
 * choice rows (mode 2). Other modes draw nothing. */
void func_02065078(void);
/* Prepares the shared singleton for text `object` under `mode`. */
s32 func_020656ac(void *object, s32 mode);

#endif
