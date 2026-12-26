
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef struct Unk02084384Chunk
{
  s16 *data;
  s32 size;
} Unk02084384Chunk;
typedef struct Unk02084384Voice Unk02084384Voice;
typedef struct Unk02084384VoiceVtable
{
  u8 pad_000[0x18];
  void (*unk_018)(Unk02084384Voice *voice, s32 id, s32 bytes, Unk02084384Chunk *chunk);
  void (*unk_01c)(Unk02084384Voice *voice, s32 id, Unk02084384Chunk *chunk);
  void (*unk_020)(Unk02084384Voice *voice, s32 id, Unk02084384Chunk *chunk);
  s32 (*unk_024)(Unk02084384Voice *voice, s32 id);
} Unk02084384VoiceVtable;
struct Unk02084384Voice
{
  const Unk02084384VoiceVtable *vtable;
};
typedef struct Unk02084384Player
{
  s8 unk_000;
  u8 unk_001;
  s8 unk_002;
  s8 unk_003;
  s8 unk_004;
  u8 unk_005;
  u8 unk_006;
  u8 unk_007;
  u8 pad_008[4];
  u16 unk_00c;
  u16 unk_00e;
  Unk02084384Voice *voices[2];
  s16 unk_018;
  s16 pan[2];
  u8 pad_01e[2];
  struct Cri02086b70Object *unk_020[2];
  s16 *stage;
  u16 unk_02c;
  u16 unk_02e;
  u16 unk_030;
  u16 unk_032;
  u16 length;
  u16 pad_036;
  s16 *buffer;
  u8 pad_03c[8];
  u16 unk_044;
  u16 pad_046;
} Unk02084384Player;
typedef struct Unk02084384Table
{
  Unk02084384Player players[4];
  s16 *work;
  u32 unk_124;
  u32 pad_128;
  s32 unk_12c;
  u8 ids[8];
  u8 used[8];
  void (*select)(u8 *id);
} Unk02084384Table;
typedef struct Cri02086b70Object
{
  u16 pad_000;
  s16 id;
  u8 pad_004[16];
  u32 unk_014;
} Cri02086b70Object;
extern Unk02084384Table data_021750f4;
extern void func_020119a0(void *destination, const void *source, u32 bytes);
void func_02084a10(Unk02084384Player *p);
extern u32 func_02086184(struct Cri02086b70Object *child, u32 bytes, u16 *count);
extern u32 func_0208636c(struct Cri02086b70Object *child, const s16 *source, u32 count);
extern void func_020820d8(const Unk02084384Chunk *input, s32 maximum, Unk02084384Chunk *first, Unk02084384Chunk *remaining);
extern void func_0208d710(const s16 *source, s32 sourceLength, s16 *destination, s32 length);
extern void func_0208d95c(Unk02084384Player *player, const s16 *source, s32 count);
extern void func_0208d9bc(Unk02084384Player *player, const s16 *source, s32 count, s16 **output);
inline int inline_fn(u32 arg0)
{
  return arg0 * 2;
}

void func_02084a10(Unk02084384Player *p)
{
  Unk02084384Chunk chunk[2];
  Unk02084384Chunk rest[2];
  s16 *output[2];
  u16 count;
  u16 count0;
  u16 count1;
  s16 *source;
  s32 length;
  u32 used;
  s32 half;
  u32 consumed;
  if (p->unk_003 == 1)
  {
    if (p->unk_02c >= 6)
    {
      chunk[0].data = 0;
      source = p->stage + p->unk_02e;
      length = p->unk_02c;
    }
    else
    {
      used = p->voices[0]->vtable->unk_024(p->voices[0], 1);
      if (((s32) used) > 0)
      {
        p->voices[0]->vtable->unk_018(p->voices[0], 1, used, &chunk[0]);
        source = chunk[0].data;
        length = chunk[0].size;
        if (p->unk_005)
        {
          if (((s32) used) >= inline_fn(p->unk_032))
          {
            half = p->unk_032;
            if (length >= inline_fn(p->unk_032))
            {
              consumed = (u16) inline_fn(p->unk_032);
            }
            else
            {
              func_020119a0(data_021750f4.work, source, length);
              p->voices[0]->vtable->unk_020(p->voices[0], 0, &chunk[0]);
              consumed = (u16) (inline_fn(half) - length);
              p->voices[0]->vtable->unk_018(p->voices[0], 1, consumed, &chunk[0]);
              func_020119a0(data_021750f4.work + (length / 2), chunk[0].data, chunk[0].size);
              length = chunk[0].size;
              source = data_021750f4.work;
            }
          }
          else
            if (p->unk_001 & 4)
          {
            half = length / 2;
            consumed = (u16) length;
          }
          else
          {
            source = 0;
            length = 0;
            consumed = 0;
          }
          if (length != 0)
          {
            used = ((half * p->unk_005) / 100) & (~3);
            length = inline_fn(used);
            func_0208d710(source, half, p->stage + p->unk_030, used);
            p->unk_030 += used;
            source = p->stage + p->unk_02e;
            p->unk_02c += (u16) length;
          }
        }
      }
      else
      {
        length = p->unk_02c;
        if (length == 0)
        {
          return;
        }
        source = p->stage + p->unk_02e;
        chunk[0].data = 0;
      }
    }
    if ((p->unk_002 == 2) && (p->unk_004 >= 1))
    {
      u32 other;
      used = func_02086184(p->unk_020[0], length, &count0);
      other = func_02086184(p->unk_020[1], length, &count1);
      if (used > other)
      {
        used = other;
        count = count1;
      }
      else
      {
        count = count0;
      }
      if (count != 0)
      {
        if (p->length != 0)
        {
          func_0208d95c(p, source, used >> 1);
          func_0208d9bc(p, source, used >> 1, output);
          func_0208636c(p->unk_020[0], output[0], count);
          func_0208636c(p->unk_020[1], output[1], count);
        }
        else
        {
          func_0208636c(p->unk_020[0], source, count);
          func_0208636c(p->unk_020[1], source, count);
        }
      }
    }
    else
    {
      used = func_02086184(p->unk_020[0], length, &count);
      if (count != 0)
      {
        func_0208636c(p->unk_020[0], source, count);
      }
    }
    if (p->unk_005)
    {
      if (p->unk_02c != 0)
      {
        p->unk_02e += used >> 1;
        p->unk_02c -= used;
        if (p->unk_02c < 6)
        {
          if (p->unk_02c != 0)
          {
            func_020119a0(p->stage, p->stage + p->unk_02e, p->unk_02c);
          }
          p->unk_030 = ((u32) p->unk_02c) >> 1;
          p->unk_02e = 0;
        }
      }
    }
    else
    {
      consumed = used;
    }
  }
  else
  {
    s32 size0 = p->voices[0]->vtable->unk_024(p->voices[0], 1);
    s32 size1 = p->voices[1]->vtable->unk_024(p->voices[1], 1);
    u32 first;
    p->voices[0]->vtable->unk_018(p->voices[0], 1, size0, &chunk[0]);
    p->voices[1]->vtable->unk_018(p->voices[1], 1, size1, &chunk[1]);
    first = func_02086184(p->unk_020[0], chunk[0].size, &count0);
    consumed = func_02086184(p->unk_020[1], chunk[1].size, &count1);
    if (first > consumed)
    {
      count = count1;
    }
    else
    {
      consumed = first;
      count = count0;
    }
    if (count != 0)
    {
      func_0208636c(p->unk_020[0], chunk[0].data, count);
      func_0208636c(p->unk_020[1], chunk[1].data, count);
    }
  }
  if (chunk[0].data != 0)
  {
    u16 i;
    for (i = 0; i < p->unk_003; i++)
    {
      if (consumed == chunk[i].size)
      {
        p->voices[i]->vtable->unk_020(p->voices[i], 0, &chunk[i]);
      }
      else
        if (consumed == 0)
      {
        p->voices[i]->vtable->unk_01c(p->voices[i], 1, &chunk[i]);
      }
      else
      {
        func_020820d8(&chunk[i], consumed, &chunk[i], &rest[i]);
        p->voices[i]->vtable->unk_020(p->voices[i], 0, &chunk[i]);
        p->voices[i]->vtable->unk_01c(p->voices[i], 1, &rest[i]);
      }
    }

  }
}
