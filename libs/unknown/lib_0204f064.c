#include "libs/unknown/lib_0204f064.h"
#include "libs/unknown/lib_02049398.h"
#include "libs/unknown/lib_0204915c.h"

/* Existing providers retain ownership of the state and table entries. */
extern void *Unk044904_Unk_04502c(void);
extern Unk049398List *Unk044904_Unk_044ff4(void);
extern void func_020449c4(void *work, u32 id);
extern void *func_02008848(void *destination, int value, u32 size);
extern void func_0204f108(u32 value, u32 argument, const void *entry, u32 extra);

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
