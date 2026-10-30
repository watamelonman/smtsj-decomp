#include "libs/unknown/lib_0204f064.h"
#include "libs/unknown/lib_02049398.h"
#include "libs/unknown/lib_0204915c.h"

/* Existing providers retain ownership of the state and table entries. */
extern void *Unk044904_Unk_04502c(void);
extern Unk049398List *Unk044904_Unk_044ff4(void);
extern void func_020449c4(void *work, u32 id);
extern void *func_02008848(void *destination, int value, u32 size);
extern int func_02013c14(char *destination, u32 size, const char *format, ...);
extern const char data_02143474[];
extern void *func_02044ec4(u32 id);
extern s32 func_0204a9ec(const void *entry);

/* The type-one command has no argument payload in the original instructions. */
void func_0204f0d4(void)
{
    Unk04f064Record record;
    func_0204f0a4(&record, 0, 0, 0);
    record.unk_00 = 1;
    func_0204f098(&record);
}

/* The original wrapper resolves argument three via the table at 02049350. */
void func_0204f158(u32 value, u32 argument, s32 index, u32 extra)
{
    func_0204f108(value, argument, func_02049350(index), extra);
}

/* The original type-seven record duplicates its second argument at +8/+c. */
void func_0204f46c(u32 value04, u32 value)
{
    Unk04f064Record record;
    func_0204f0a4(&record, value, value, value04);
    record.unk_00 = 7;
    func_0204f098(&record);
}

/* Type fourteen uses the original fixed 65536 argument pair. */
void func_0204f49c(u32 value04)
{
    Unk04f064Record record;
    func_0204f0a4(&record, 65536, 65536, value04);
    record.unk_00 = 14;
    func_0204f098(&record);
}

/* Original stores establish a type-four entry/argument/extra payload. */
void func_0204f108(u32 value, u32 argument, const void *entry, u32 extra)
{
    Unk04f064Record record;
    func_0204f0a4(&record, 0, 0, value);
    record.unk_00 = 4;
    {
        Unk04f064Entry *payload = &record.payload.entry;
        payload->entry = entry;
        payload->argument = argument;
        payload->extra = extra;
    }
    func_0204f098(&record);
}

/* The original bounded formatter uses the provider-owned format at 02143474. */
void func_0204f188(u32 value, u32 id, u16 code, const char *text, s32 enabled)
{
    Unk04f064Record record;
    func_0204f0a4(&record, id, id, value);
    record.unk_00 = 2;
    func_02013c14(record.payload.text, 32, data_02143474, text);
    record.payload.halves[16] = code;
    if (enabled) record.unk_10 = 1;
    else record.unk_10 = 0;
    func_0204f098(&record);
}

/* Type thirteen copies the four halfwords observed at source offsets 0..6. */
void func_0204f1f8(u32 value, u32 value0c, u32 value08, const u16 *values)
{
    Unk04f064Record record;
    func_0204f0a4(&record, value0c, value08, value);
    record.unk_00 = 13;
    record.payload.pairs[0] = ((const Unk04f064Pair *)values)[0];
    record.payload.pairs[1] = ((const Unk04f064Pair *)values)[1];
    func_0204f098(&record);
}

/* Original provider calls reject missing IDs and category-two IDs when the
 * second provider test succeeds. Type three packs two nibbles and one bit. */
void func_0204f24c(u32 value, u32 id, u32 argument, u32 selector, u32 flags, u32 enabled)
{
    Unk04f064Record record;
    if (!func_02044ec4(id)) return;
    if (func_0204a9ec(func_02044ec4(id)) && ((id >> 16) & 255) == 2) return;
    func_0204f0a4(&record, id, id, value);
    record.unk_00 = 3;
    record.payload.request.argument = argument;
    record.payload.request.selector = selector;
    record.payload.request.flags = flags;
    record.payload.request.enabled = enabled;
    func_0204f098(&record);
}

/* Type three changes only the low selector nibble before storing arguments. */
void func_0204f304(u32 value, u32 a, u32 b, u32 c)
{
    Unk04f064Record record;
    func_0204f0a4(&record, 65536, 65536, value);
    record.unk_00 = 3;
    record.payload.words[0] = (record.payload.words[0] & ~15u) | 8;
    record.payload.words[1] = a;
    record.payload.words[2] = b;
    record.payload.words[3] = c;
    func_0204f098(&record);
}

/* Type five explicitly repeats the identifier store after initialization. */
void func_0204f364(u32 value, u32 id, u32 argument)
{
    Unk04f064Record record;
    func_0204f0a4(&record, id, id, value);
    record.unk_00 = 5;
    record.unk_08 = id;
    record.payload.words[0] = argument;
    func_0204f098(&record);
}

/* Type six conditionally clears +10/sets +11, then applies the record ID. */
void func_0204f3a4(u32 value, u32 id, s32 enabled, s32 flag)
{
    Unk04f064Record record;
    func_0204f0a4(&record, id, id, value);
    record.unk_00 = 6;
    if (!enabled) record.unk_10 = 0;
    if (flag) record.unk_11 = 1;
    func_0204f098(&record);
    func_0204f064(&record);
}

/* Type ten forwards a nonzero copied payload into the existing request helper. */
void func_0204f400(u32 value, u32 id, u32 argument)
{
    Unk04f064Record record;
    func_0204f0a4(&record, id, id, value);
    record.unk_00 = 10;
    record.payload.words[0] = argument;
    func_0204f098(&record);
    if (record.payload.words[0])
        func_0204f24c(value, id, record.payload.words[0], 1, 0, 1);
}

/* Type fifteen narrows the last two arguments to the observed byte stores. */
void func_0204f4d0(u32 value, u32 argument, u32 byte0, u32 byte1)
{
    Unk04f064Record record;
    func_0204f0a4(&record, 65536, 65536, value);
    record.unk_00 = 15;
    record.payload.words[0] = argument;
    record.payload.bytes[4] = byte0;
    record.payload.bytes[5] = byte1;
    func_0204f098(&record);
}

/* Original calls establish that +8 is passed as the provider's identifier. */
s32 func_0204f064(const Unk04f064Record *record)
{
    func_020449c4(Unk044904_Unk_04502c(), record->unk_08);
    return 1;
}

/* Preserve the original forwarding entry point and its queue result. */
s32 func_0204f098(const Unk04f064Record *record)
{
    return func_0204f080(record);
}

/* 0204951c copies 56 bytes into the provider's bounded record queue. */
s32 func_0204f080(const Unk04f064Record *record)
{
    return func_0204951c(Unk044904_Unk_044ff4(), (const Unk049398Record *)record);
}

/* Clear all 56 bytes before publishing the three words and enabled byte. */
void func_0204f0a4(Unk04f064Record *record, u32 value0c, u32 value08, u32 value04)
{
    func_02008848(record, 0, sizeof(*record));
    record->unk_08 = value08;
    record->unk_04 = value04;
    record->unk_0c = value0c;
    record->unk_10 = 1;
}
