#ifndef LIB_0204F064_H
#define LIB_0204F064_H
#include "types.h"

/* Borrowed entry and caller arguments copied into a type-four queue payload. */
typedef struct {
    const void *entry;
    u32 argument;
    u32 extra;
} Unk04f064Entry;

/* Two instruction-observed halfwords; callers retain the source storage. */
typedef struct { u16 first; u16 second; } Unk04f064Pair;

/* Caller-owned 56-byte queue record; only instruction-observed fields are named.
 * The queue copies the record, so stack storage is valid during submission. */
typedef struct {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
    u8 unk_10;
    u8 unk_11;
    u8 pad_12[2];
    union {
        u32 words[9];
        struct {
            u32 selector : 4;
            u32 flags : 4;
            u32 enabled : 1;
            u32 reserved : 23;
            u32 argument;
        } request;
        u16 halves[18];
        Unk04f064Pair pairs[9];
        u8 bytes[36];
        char text[36];
        Unk04f064Entry entry;
    } payload;
} Unk04f064Record;

/* Applies the record's +8 identifier to the borrowed provider; returns one. */
s32 func_0204f064(const Unk04f064Record *record);
/* Copies a record into the provider queue; returns zero when full. */
s32 func_0204f080(const Unk04f064Record *record);
/* Forwards a borrowed record to the queue submission helper. */
s32 func_0204f098(const Unk04f064Record *record);
/* Clears caller storage and sets +4/+8/+c and the enabled byte at +0x10. */
void func_0204f0a4(Unk04f064Record *record, u32 value0c, u32 value08, u32 value04);
/* Submits a type-one record with all three argument words zero. */
void func_0204f0d4(void);
/* Resolves a borrowed table entry before forwarding the four arguments. */
void func_0204f158(u32 value, u32 argument, s32 index, u32 extra);
/* Submits type seven with the supplied value in both +8 and +c. */
void func_0204f46c(u32 value04, u32 value);
/* Submits type fourteen with 65536 in both +8 and +c. */
void func_0204f49c(u32 value04);
/* Submits type four; the entry is borrowed until synchronous queue copying. */
void func_0204f108(u32 value, u32 argument, const void *entry, u32 extra);
/* Formats at most 32 bytes and stores a halfword and normalized enabled flag. */
void func_0204f188(u32 value, u32 id, u16 code, const char *text, s32 enabled);
/* Copies four caller-owned halfwords into a type-thirteen payload. */
void func_0204f1f8(u32 value, u32 value0c, u32 value08, const u16 *values);
/* Submits type three after provider checks; selector/flags narrow to four bits,
 * enabled to one bit, matching the original payload stores. */
void func_0204f24c(u32 value, u32 id, u32 argument, u32 selector, u32 flags, u32 enabled);
/* Submits type three with payload selector eight and three argument words. */
void func_0204f304(u32 value, u32 a, u32 b, u32 c);
/* Submits type five, duplicating the identifier and retaining one payload word. */
void func_0204f364(u32 value, u32 id, u32 argument);
/* Submits type six then applies its identifier to the provider state. */
void func_0204f3a4(u32 value, u32 id, s32 enabled, s32 flag);
/* Submits type ten and conditionally follows it with a type-three request. */
void func_0204f400(u32 value, u32 id, u32 argument);
/* Submits type fifteen with a payload word and two low-byte arguments. */
void func_0204f4d0(u32 value, u32 argument, u32 byte0, u32 byte1);
#endif
