
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef void (*Cri0208aba0Handler)(void *context, s32 argument);
typedef struct Cri0208aba0Object Cri0208aba0Object;
typedef struct Cri0208aba0Record Cri0208aba0Record;
typedef struct Cri0208aba0Slot
{
  Cri0208aba0Object *unk_000;
  s8 unk_004;
  s8 unk_005;
  u8 pad_006[2];
  Cri0208aba0Record *unk_008;
} Cri0208aba0Slot;
typedef struct Cri0208aba0StartArgs
{
  s32 unk_000;
  char *unk_004;
  s32 unk_008;
  s32 unk_00c;
  s32 unk_010;
  s32 unk_014;
  s32 unk_018;
  s32 unk_01c;
  s32 unk_020;
  s32 unk_024;
} Cri0208aba0StartArgs;
typedef struct Cri0208aba0Entry
{
  void *unk_000[4];
  s32 unk_010;
  s32 unk_014;
  Cri0208aba0Slot unk_018[2];
  Cri0208aba0StartArgs unk_030;
  s32 unk_058;
  s32 unk_05c;
  s32 unk_060;
  s32 unk_064;
  s32 unk_068;
  s32 unk_06c;
  s32 unk_070;
  s32 unk_074;
  s32 unk_078;
  s32 unk_07c;
  void (*unk_080)(void *context);
  void *unk_084;
  void (*unk_088)(s32 argument);
  s32 unk_08c;
  u8 pad_090[4];
  s8 unk_094;
  u8 pad_095[7];
  s32 unk_09c;
  s32 unk_0a0;
  s32 unk_0a4;
  s32 unk_0a8;
  s8 unk_0ac;
  u8 pad_0ad[3];
  s32 unk_0b0;
  s32 unk_0b4;
  s32 unk_0b8;
  s32 unk_0bc;
  s32 unk_0c0;
  s32 unk_0c4;
  void *unk_0c8;
  s32 unk_0cc;
  s32 unk_0d0;
  s32 unk_0d4;
  s32 unk_0d8;
  Cri0208aba0Handler unk_0dc;
} Cri0208aba0Entry;
typedef struct Cri0208aba0Object
{
  void **vtable;
} Cri0208aba0Object;
typedef struct Cri0208aba0ObjectVtable
{
  s32 (*unk_000)(Cri0208aba0Object *object, s32 *args, u8 *work, s32 size);
  void (*unk_004)(Cri0208aba0Object *object);
  void (*unk_008)(Cri0208aba0Object *object, void *argument);
  void (*unk_00c)(Cri0208aba0Object *object, void *first, s32 second, s32 third);
  void (*unk_010)(Cri0208aba0Object *object, s32 first, s32 second);
  void (*unk_014)(Cri0208aba0Object *object, s32 first, s32 second);
  void (*unk_018)(Cri0208aba0Object *object, s32 first, s32 second);
  void (*unk_01c)(Cri0208aba0Object *object);
  void (*unk_020)(Cri0208aba0Object *object, s32 paused);
  s32 (*unk_024)(Cri0208aba0Object *object);
  s32 (*unk_028)(Cri0208aba0Object *object);
  void (*unk_02c)(Cri0208aba0Object *object, s32 position);
  u8 pad_030[0x4];
  void (*unk_034)(Cri0208aba0Object *object, s32 index, s32 position);
  u8 pad_038[0x8];
  void *(*unk_040)(Cri0208aba0Object *object);
} Cri0208aba0ObjectVtable;
typedef struct Cri0208aba0Record
{
  s8 unk_000;
  u8 pad_001[3];
  s32 unk_004;
  s32 unk_008;
  s32 unk_00c;
  s32 unk_010;
  s32 unk_014;
  s8 unk_018;
  u8 pad_019[3];
  s32 unk_01c;
  s32 unk_020;
  s32 unk_024;
  s32 unk_028;
  Cri0208aba0Handler unk_02c;
  void *unk_030;
  s32 unk_034;
  Cri0208aba0Handler unk_038;
  void *unk_03c;
  s32 unk_040;
} Cri0208aba0Record;
typedef struct Cri0208aba0Config
{
  s32 unk_000;
  s32 unk_004;
  s32 unk_008;
  s32 unk_00c;
  s32 unk_010;
  s32 unk_014;
  s32 unk_018;
  s32 unk_01c;
  s32 unk_020;
  s32 unk_024;
} Cri0208aba0Config;
void func_0208b494(const char *message);
Cri0208aba0Record *func_0208c7cc(Cri0208aba0Record *record, u32 size);
void func_0208b868(Cri0208aba0Entry *entry);
void func_0208be60(Cri0208aba0Entry *entry);
extern void func_0208be60(Cri0208aba0Entry *entry);
extern void func_0208b494(const char *message);
void func_0208b494(const char *message);
extern void *func_020119c0(void *destination, int value, u32 size);
extern s32 func_0208b4fc(Cri0208aba0Entry *entry, Cri0208aba0Config *config, u8 *buffer, s32 size);
Cri0208aba0Record *func_0208c7cc(Cri0208aba0Record *record, u32 size);
void func_0208b868(Cri0208aba0Entry *entry);
void func_0208be60(Cri0208aba0Entry *entry);
extern Cri0208aba0Object *func_0208cf94(void *work, u32 size);
inline static s32 Cri0208aba0_BlockArea(s32 count, s32 perBlock)
{
  return ((((count * (perBlock / 16)) + 0x800) / 0x800) * 0x800) + 36U;
}

extern const char data_02148f68[];
extern const char data_02148f98[];
extern const char data_02148fd0[];
extern const char data_02149008[];
extern const char data_02149044[];
inline s32 inline_fn(Cri0208aba0Entry *arg0)
{
  return arg0->unk_0a8;
}

s32 func_0208b4fc(Cri0208aba0Entry *entry, Cri0208aba0Config *config, u8 *buffer, s32 size)
{
  s32 i;
  s32 used = 0;
  s32 bytes;
  Cri0208aba0Object *object;
  if ((entry->unk_058 == 1) || (entry->unk_05c == 1))
  {
    func_0208b494(data_02148f68);
    return 0;
  }
  func_0208be60(entry);
  entry->unk_05c = 1;
  *((Cri0208aba0Config *) (&entry->unk_080)) = *config;
  s32 args[3] = {0};
  args[0] = config->unk_004;
  if (config->unk_01c == 1)
  {
    args[1] = config->unk_00c;
  }
  else
  {
    args[1] = 1;
  }
  args[2] = config->unk_024;
  if (config->unk_018 == 1)
  {
    entry->unk_064 = 1;
    entry->unk_0a8 = 2;
  }
  else
  {
    entry->unk_064 = 0;
    entry->unk_0a8 = 1;
  }
  for (i = 0; i < inline_fn(entry); i++)
  {
    if (config->unk_01c == 0)
    {
      object = func_0208cf94(buffer + used, 12);
      entry->unk_000[i] = object;
      if (!object)
      {
        func_0208b494(data_02148f98);
        func_0208b868(entry);
        return 0;
      }
      used += 12;
      if (config->unk_024 != 0)
      {
        bytes = (config->unk_010 * Cri0208aba0_BlockArea(config->unk_000 + 1, (config->unk_008 / 1000) * 2500)) + (5216 * (sizeof((s16) (+64))));
      }
      else
      {
        bytes = (config->unk_010 * Cri0208aba0_BlockArea(config->unk_000 + 1, (config->unk_008 / 1000) * (config->unk_004 * 2500))) + ((config->unk_004 * 5216) * (sizeof((s16) (+64))));
      }
      if (!((Cri0208aba0ObjectVtable *) object->vtable)->unk_000(object, args, buffer + used, bytes))
      {
        func_0208b494(data_02148fd0);
        func_0208b868(entry);
        return 0;
      }
      used += bytes;
      entry->unk_018[i].unk_000 = entry->unk_000[i];
    }
    entry->unk_018[i].unk_008 = func_0208c7cc((Cri0208aba0Record *) (buffer + used), 68);
    used = i;
    if (!entry->unk_018[used].unk_008)
    {
      func_0208b494(data_02149008);
      func_0208b868(entry);
      return 0;
    }
    used += 68;
  }

  entry->unk_010 = 0;
  entry->unk_000[2] = entry->unk_018[entry->unk_010].unk_000;
  if (config->unk_020 == 1)
  {
    entry->unk_074 = (s32) (buffer + used);
    used += inline_fn(entry) * 0x1800;
  }
  entry->unk_078 = (s32) (buffer + used);
  entry->unk_030.unk_004 = (char *) entry->unk_078;
  used += 0x100;
  if (config->unk_01c == 1)
  {
    entry->unk_0c8 = buffer + used;
    used += config->unk_00c * (sizeof(s32));
    func_020119c0(entry->unk_0c8, 0, config->unk_00c * (sizeof(s32)));
  }
  if (used > size)
  {
    func_0208b494(data_02149044);
    func_0208b868(entry);
    return 0;
  }
  entry->unk_058 = 1;
  entry->unk_05c = 0;
  return 1;
}
