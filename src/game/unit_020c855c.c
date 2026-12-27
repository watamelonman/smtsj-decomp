/* src/game/unit_020c855c.c: matched functions; decompiler-derived bodies are cleaned Ghidra output. */
#include "types.h"



/* decompiler-derived */

/* Object passed as first arg in this file; layout from observed accesses. */
typedef struct Unk0c855cWork {
    u8 pad_0000[0x1c];
    u32 unk_001c;
    u8 pad_0020[0x10];
    s32 unk_0030;
    u8 pad_0034[0x6];
    u16 unk_003a;
    u8 pad_003c[0x16c];
    u32 unk_01a8;
    u32 unk_01ac;
    u32 unk_01b0;
    u32 unk_01b4;
} Unk0c855cWork;

/* Return the subregion at byte offset 0x6180; original uses two adds. */
u8 *Unk0c855c_Unk_0ca690(u8 *arg0)
{
  return arg0 + 0x6180;
}


/* Clear words 0, 5, 6 and 7; caller must provide at least eight words. */
void Unk0c855c_Unk_0ca58c(u32 *arg0)
{
  *arg0 = 0;
  arg0[5] = 0;
  arg0[6] = 0;
  arg0[7] = 0;
}

int func_020c98ec(int record, u32 value, int mode);
/* Forward value with mode zero for the selected 0x60-byte record. */
int Unk0c855c_Unk_0c9b90(int arg0,int arg1,u32 arg2)
{
  return func_020c98ec(arg1 * 0x60 + arg0,arg2,0);
}


/* Set word 0x1c on each of four records whose word 0x30 is nonzero. */
void Unk0c855c_Unk_0c9d8c(u8 *arg0)
{
  int value;
  value = 0;
  do {
    value = value + 1;
    if (((Unk0c855cWork *)arg0)->unk_0030 != 0) {
      ((Unk0c855cWork *)arg0)->unk_001c = 1;
    }
    arg0 = arg0 + 0x60;
  } while (value < 4);
}


/* Return one only when word 0x30 is nonzero in all four records. */
u32 Unk0c855c_Unk_0c9bac(u8 *arg0)
{
  int value;
  value = 0;
  do {
    if (((Unk0c855cWork *)arg0)->unk_0030 == 0) {
      return 0;
    }
    value = value + 1;
    arg0 = arg0 + 0x60;
  } while (value < 4);
  return 1;
}


int Unk02e000_Unk_02e0cc(void);
u32 func_02057fd8(void);
int func_020c92f0(u32 work, u32 value, int index, u32 a, u32 b, u32 c);
/* Original 020c9890 obtains three provider values, then passes them to each
 * of four indexed records. The caller retains ownership of work at arg0. */
void Unk0c855c_Unk_0c9890(u32 arg0,u32 arg1)
{
  u32 tmp1;
  u32 tmp2;
  u32 tmp3;
  int tmp4;
  Unk02e000_Unk_02e0cc();
  tmp1 = func_02057fd8();
  tmp2 = func_02057fd8();
  tmp3 = func_02057fd8();
  tmp4 = 0;
  do {
    func_020c92f0(arg0,arg1,tmp4,tmp1,tmp2,tmp3);
    tmp4 = tmp4 + 1;
  } while (tmp4 < 4);
  return;
}


/* Original 020c9c5c dispatches value 2 for state-3 records, then value 3
 * for a nonnegative selected index; arg0 covers four 0x60-byte records. */
void Unk0c855c_Unk_0c9c5c(int arg0,int arg1)
{
  int tmp1;
  int tmp2;
  tmp1 = 0;
  tmp2 = arg0;
  do {
    if (*(int *)(tmp2 + 4) == 3) {
      Unk0c855c_Unk_0c9b90(arg0,tmp1,2);
    }
    tmp1 = tmp1 + 1;
    tmp2 = tmp2 + 0x60;
  } while (tmp1 < 4);
  if (arg1 < 0) {
    return;
  }
  Unk0c855c_Unk_0c9b90(arg0,arg1,3);
  return;
}

int func_020537b8(int group, u32 mask);
/* Original 020c855c tests masks 0x40, 0x80, 0x20 and 0x10, latching
 * their nonzero results into work words 0x1a8 through 0x1b4. */
void Unk0c855c_Unk_0c855c(int arg0)
{
  int tmp1;
  tmp1 = func_020537b8(0,0x40);
  if (tmp1 != 0) {
    ((Unk0c855cWork *)arg0)->unk_01a8 = 1;
  }
  tmp1 = func_020537b8(0,0x80);
  if (tmp1 != 0) {
    ((Unk0c855cWork *)arg0)->unk_01ac = 1;
  }
  tmp1 = func_020537b8(0,0x20);
  if (tmp1 != 0) {
    ((Unk0c855cWork *)arg0)->unk_01b0 = 1;
  }
  tmp1 = func_020537b8(0,0x10);
  if (tmp1 != 0) {
    ((Unk0c855cWork *)arg0)->unk_01b4 = 1;
  }
  return;
}

extern u8 data_0213c54c[];
void Unk0ca69c_Unk_0ca6a4(u32 value);
/* Dispatch the byte table entry indexed by the unsigned halfword at 0x3a. */
void Unk0c855c_Unk_0c92c0(Unk0c855cWork *arg0)
{
  Unk0ca69c_Unk_0ca6a4(*(u8 *)(data_0213c54c + (u32)((Unk0c855cWork *)arg0)->unk_003a));
}

extern u8 data_0213c51c[];
/* Return the word table entry; the halfword at 0x3a must be a valid index. */
u32 Unk0c855c_Unk_0c92dc(Unk0c855cWork *arg0)
{
  return *(u32 *)(data_0213c51c + (u32)((Unk0c855cWork *)arg0)->unk_003a * 4);
}

#ifndef FIELD
#define FIELD(T, p, off) (*(T *)((u8 *)(p) + (off)))
#endif
u32 CampStatus_Unk_0d353c();
void func_020616c0();
void func_020ca2e4(u8 *arg);
struct Unk0c855cPacket;
void func_020c9ee0(u8 *arg, struct Unk0c855cPacket *packet);
void func_0205bb68(void);
/* Original 020ca550 initializes a nine-word callback descriptor; word 2
 * is preserved. Callback identities follow its two address relocations. */
void Unk0c855c_InitCallbacks(u32 *p)
{
    p[0] = 32;
    p[1] = 0;
    p[3] = 0;
    p[4] = (u32)func_020ca2e4;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = (u32)func_020c9ee0;
}

/* Original 020ca648 invokes the provider once for selectors 0 and 1,
 * twelve times for 2, and leaves other selectors without side effects. */
void Unk0c855c_Unk_0ca648(int k)
{
    int j;
    switch (k) {
    case 0:
        func_0205bb68();
        break;
    case 1:
        func_0205bb68();
        break;
    case 2:
        for (j = 0; j < 12; j++) {
            func_0205bb68();
        }
        break;
    }
}

void func_020c9030(u8 *work, int index);
void func_020c8a24(u8 *work);
/* Original 020c9234 advances signed word 0x198 toward the supplied bounds,
 * clears velocity 0x19c at a bound, and updates four records. Work must
 * extend through word 0x1a0, whose nonzero value enables the final call. */
void func_020c9234(u8 *work, int lower, int upper)
{
    int i;
    if (FIELD(int, work, 0x19c) < 0) {
        FIELD(int, work, 0x198) += FIELD(int, work, 0x19c);
        if (FIELD(int, work, 0x198) <= lower) {
            FIELD(int, work, 0x198) = lower;
            FIELD(int, work, 0x19c) = 0;
        }
    }
    if (FIELD(int, work, 0x19c) > 0) {
        FIELD(int, work, 0x198) += FIELD(int, work, 0x19c);
        if (FIELD(int, work, 0x198) >= upper) {
            FIELD(int, work, 0x198) = upper;
            FIELD(int, work, 0x19c) = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        func_020c9030(work, i);
    }
    if (FIELD(int, work, 0x1a0) != 0) {
        func_020c8a24(work);
    }
}

/* Original 020c9bd8 dispatches value 2 for state-2 records, retaining the
 * last result as mode for the selected record. A negative index disables
 * that final dispatch; otherwise it must index the borrowed record array. */
void func_020c9bd8(int base, int selected)
{
    int result = 0;
    int i = 0;
    int record = base;
    do {
        if (*(int *)(record + 4) == 2) {
            result = Unk0c855c_Unk_0c9b90(base, i, 2);
        }
        i++;
        record += 0x60;
    } while (i < 4);
    if (selected < 0) {
        return;
    }
    if (result != 0) {
        func_020c98ec(base + selected * 0x60, 1, result);
    } else {
        Unk0c855c_Unk_0c9b90(base, selected, 1);
    }
}

void Unk05b82c_Unk_05b82c(int id);
/* Original 020ca5a4 resets the provider, then dispatches IDs 195 or 196
 * for selectors 0 or 1, or the twelve IDs 197..208 for selector 2. */
void func_020ca5a4(int selector)
{
    Unk02e000_Unk_02e0cc();
    switch (selector) {
    case 0: Unk05b82c_Unk_05b82c(195); break;
    case 1: Unk05b82c_Unk_05b82c(196); break;
    case 2:
        Unk05b82c_Unk_05b82c(197);
        Unk05b82c_Unk_05b82c(198);
        Unk05b82c_Unk_05b82c(199);
        Unk05b82c_Unk_05b82c(200);
        Unk05b82c_Unk_05b82c(201);
        Unk05b82c_Unk_05b82c(202);
        Unk05b82c_Unk_05b82c(203);
        Unk05b82c_Unk_05b82c(204);
        Unk05b82c_Unk_05b82c(205);
        Unk05b82c_Unk_05b82c(206);
        Unk05b82c_Unk_05b82c(207);
        Unk05b82c_Unk_05b82c(208);
        break;
    }
}

void Unk0a0ce4_Unk_0a0da4(int id);
/* Original 020c9cbc resets state-3 records, selects up to three valid slots
 * with mode 8, and emits provider ID 125 if any selection was valid.
 * The borrowed base covers four records; negative/out-of-range slots are ignored. */
void func_020c9cbc(int base, int first, int second, int third)
{
    int i;
    int record = base;
    int selected;
    for (i = 0; i < 4; i++) {
        if (FIELD(int, record, 4) == 3) {
            Unk0c855c_Unk_0c9b90(base, i, 2);
        }
        record += 0x60;
    }
    selected = 0;
    if (first >= 0 && first < 4) {
        selected = 1;
        Unk0c855c_Unk_0c9b90(base, first, 8);
    }
    if (second >= 0 && second < 4) {
        selected = 1;
        Unk0c855c_Unk_0c9b90(base, second, 8);
    }
    if (third >= 0 && third < 4) {
        selected = 1;
        Unk0c855c_Unk_0c9b90(base, third, 8);
    }
    if (selected != 0) {
        Unk0a0ce4_Unk_0a0da4(125);
    }
}

/* Borrowed 0x60-byte record view; providers own the referenced handles. */
typedef struct Unk0c855cRecord {
    s32 unk_0000, state, mode, unk_000c;
    s32 unk_0010, unk_0014;
    s32 unk_0018, unk_001c, position, velocity, tick, duration, done;
    s16 unk_0034, unk_0036, unk_0038;
    u16 unk_003a;
    s32 unk_003c, unk_0040, unk_0044;
    u32 handles[2];
    u32 effects[2];
    u32 unk_0058, unk_005c;
} Unk0c855cRecord;

/* Work owns these handles until teardown; records occupy the first 0x180 bytes. */
typedef struct Unk0c855cResources {
    Unk0c855cRecord records[4];
    u32 unk_0180, unk_0184, unk_0188, unk_018c;
    u32 *display;
    s32 unk_0194, position, velocity, redraw;
    u32 resources[12];
} Unk0c855cResources;
void func_0205ddb4(u32 handle);
void func_0205c368(u32 handle);
void func_0205c3dc(u32 handle);
void func_020629c4(u32 *display);
void func_02053000(u32 handle);
extern Unk0c855cResources *data_02176bbc;
/* Original 020c8f08 releases the two provider pairs, both handle pairs in
 * each record, the display, and twelve resource slots, then clears the global.
 * Input is the owning work area; cleared slots prevent repeated release.
 * The cursor is a u32 address (not a pointer) because that form makes mwcc
 * allocate it to r4 and keep the borrowed base in r5, as the original does.
 * See DEC-539. */
void func_020c8f08(u8 *arg)
{
    u32 record;
    Unk0c855cResources *work = (Unk0c855cResources *)arg;
    int i;
    int j;
    int k;
    int resource;
    if (work->unk_0180 != 0) {
        func_0205ddb4(work->unk_0180);
        work->unk_0180 = 0;
    }
    if (work->unk_0184 != 0) {
        func_0205c368(work->unk_0184);
        work->unk_0184 = 0;
    }
    if (work->unk_0188 != 0) {
        func_0205ddb4(work->unk_0188);
        work->unk_0188 = 0;
    }
    if (work->unk_018c != 0) {
        func_0205c368(work->unk_018c);
        work->unk_018c = 0;
    }
    record = (u32)work;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            if (((Unk0c855cRecord *)(u32)record)->handles[j] != 0) {
                func_0205c3dc(((Unk0c855cRecord *)(u32)record)->handles[j]);
                ((Unk0c855cRecord *)(u32)record)->handles[j] = 0;
            }
        }
        for (k = 0; k < 2; k++) {
            if (((Unk0c855cRecord *)(u32)record)->effects[k] != 0) {
                func_0205c3dc(((Unk0c855cRecord *)(u32)record)->effects[k]);
                ((Unk0c855cRecord *)(u32)record)->effects[k] = 0;
            }
        }
        record += 0x60;
    }
    func_020629c4(work->display);
    for (resource = 0; resource < 12; resource++) {
        func_02053000(work->resources[resource]);
        work->resources[resource] = 0;
    }
    data_02176bbc = 0;
}

void *Unk02e000_GetAddr_data_02140ac8(void);
extern s8 data_0213c514[][2];
extern u8 data_021505a4[], data_021505a8[];
void func_020aa078(u32 display, int layer, int x, int y, int a, int b,
                   int mode, const void *format, int value);
/* Original 020c8a24 draws both signed halfwords of each record at positions
 * from data_0213c514. The 205 comparison selects the first value's mode.
 * Work and its display are borrowed; redraw is cleared after all four rows. */
void func_020c8a24(u8 *arg)
{
    Unk0c855cResources *work = (Unk0c855cResources *)arg;
    s8 (*positions)[2];
    u32 display = *work->display;
    int i;
    Unk0c855cRecord *record;
    int y, x;
    int mode;
    Unk02e000_Unk_02e0cc();
    Unk02e000_GetAddr_data_02140ac8();
    positions = data_0213c514;
    record = work->records;
    for (i = 0; i < 4; i++) {
        mode = record->unk_003c < 205 ? work->unk_0194 : 1;
        x = positions[i][0];
        y = positions[i][1];
        func_020aa078(display, 2, x, y, 0, 12,
                     mode,
                     data_021505a4, record->unk_0036);
        func_020aa078(display, 2, x, y + 7, 0, 12, 1,
                     data_021505a8, record->unk_0038);
        record++;
    }
    ((u8 *)work->display)[0x40] = 2;
    work->redraw = 0;
}

/* Two halfword coordinates are passed by value by the original providers. */
typedef struct Unk0c855cPoint { u16 x, y; } Unk0c855cPoint;
extern u16 data_0213c50c[];
u32 func_020b1ce0(u32 handle, Unk0c855cPoint point, int a, int b);
u32 func_020b1d44(u32 handle, Unk0c855cPoint point, int a, int b);
u32 func_020b1c18(u32 handle, Unk0c855cPoint point, int a, int b);
u32 func_020b1c7c(u32 handle, Unk0c855cPoint point, int a, int b);
/* Original 020c9db4 dispatches four coordinate providers; x is 32+64*index
 * and y comes from data_0213c50c[3]. Other selectors return zero.
 * The first argument is unused; ownership of the handle stays with its provider. */
u32 func_020c9db4(u32 unused, u32 selector, int index, u32 handle)
{
    Unk0c855cPoint point;
    u32 result = 0;
    point.y = data_0213c50c[3];
    point.x = index * 64 + 32;
    switch (selector) {
    case 0: result = func_020b1ce0(handle, point, 0, 1); break;
    case 1: result = func_020b1d44(handle, point, 1, 1); break;
    case 2: result = func_020b1c18(handle, point, 0, 1); break;
    case 3: result = func_020b1c7c(handle, point, 1, 1); break;
    }
    return result;
}

void func_020c8b18(u8 *work);
void func_020c85c8(u8 *arg, int index, int mode);
int func_0205c704(u32 handle);
int BattleTask_Unk_0481d4(void);
/* Provider prefix with observed flags and four borrowed entity pointers. */
typedef struct Unk0c855cBattle {
    u8 pad_0000[0x40];
    u32 flags;
    u8 pad_0044[0x20];
    u32 *entities[4];
} Unk0c855cBattle;
Unk0c855cBattle *Unk044904_Get_data_0215ee98(void);
u8 *Unk02e000_Thunk_0202e788(void);
/* Provider prefix exposes signed slot mappings; negative bytes mean absent. */
typedef struct Unk0c855cArea {
    u8 pad_0000[0x348];
    s8 resources[12];
    s8 pad_0354[0];
} Unk0c855cArea;
Unk0c855cArea *Unk02e000_GetWorkArea(void);
u16 *Unk02e000_GetAreaRecord(int index);
void *Unk0a163c_Unk_0a1814(int id);
void *func_0204aa18(u32 *entity);
s16 func_0204ace4(u32 *entity);
void func_02063920(u8 *work, int mode);
u32 func_02063a30(const void *value);
void func_02061f10(u32 *display, int a, int b, int c, u32 value);
int func_02059ee8(u32 display, int id);
void func_0205b444(u32 handle, u32 resource);
/* Original 020c8b18 obtains four provider values and halfwords, refreshes
 * the display, then attaches mapped resources to eligible record handles.
 * Battle/provider branches and offsets are instruction evidence only. */
static inline int Unk0c855cSlot(int id)
{
    id = (u16)id;
    return id >= 100 ? id - 100 : id - 1;
}

void func_020c8b18(u8 *arg)
{
    Unk0c855cResources *work = (Unk0c855cResources *)arg;
    void *value;
    int i;
    u32 *entity;
    Unk0c855cRecord *record;
    int j;
    Unk0c855cRecord *attached;
    u32 result;
    Unk0c855cPoint zero = {0, 0};
    func_02063920(arg, 0);
    record = work->records;
    for (i = 0; i < 4; i++) {
        if (BattleTask_Unk_0481d4()) {
            record->unk_0034 = 18;
            entity = Unk044904_Get_data_0215ee98()->entities[i];
            if (entity == 0) value = &zero;
            else {
                value = func_0204aa18(entity);
                record->unk_0034 = func_0204ace4(entity);
            }
        } else {
            record->unk_0034 = -1;
            if (i == 0) value = Unk02e000_Thunk_0202e788() + 0x48;
            else {
                int slot = ((s8 *)Unk02e000_GetWorkArea())[0x353 + i];
                if (slot < 0) value = &zero;
                else value = Unk0a163c_Unk_0a1814(Unk02e000_GetAreaRecord(slot)[0x1b]);
            }
        }
        result = func_02063a30(value);
        record++;
    }
    func_02061f10(work->display, -1, 0, 0, result);
    work->unk_0194 = func_02059ee8(*work->display, 0x107e);
    func_020c8a24(arg);
    j = 1;
    if (BattleTask_Unk_0481d4()) {
        if ((Unk044904_Get_data_0215ee98()->flags << 21) >> 31) j = 0;
    }
    if (j >= 4) return;
    attached = &work->records[j];
    do {
        int slot;
        if (BattleTask_Unk_0481d4()) {
            entity = Unk044904_Get_data_0215ee98()->entities[j];
            if (entity == 0) goto next_attachment;
            slot = Unk0c855cSlot((*entity << 16) >> 16);
        } else {
            slot = ((s8 *)Unk02e000_GetWorkArea())[0x353 + j];
            if (slot < 0) goto next_attachment;
        }
        func_0205b444(attached->unk_0058, work->resources[slot]);
next_attachment:
        j++;
        attached++;
    } while (j < 4);
}

/* Original 020c9030 advances one record's signed position and timed modes,
 * updates its two handles, and completes its effect pair when both finish.
 * Index must select one of the four borrowed 0x60-byte records.
 * func_020c8b18 is defined above so this caller follows its callee in the
 * object; the report resolves the local call direction only in that order
 * (See DEC-005). */
void func_020c9030(u8 *work, int index)
{
    Unk0c855cRecord *record = &((Unk0c855cResources *)work)->records[index];
    int i;
    int complete;
    if (record->done == 0) {
        record->tick++;
        if (record->unk_001c == 0) {
            if (record->tick == 10) record->unk_001c = 1;
        } else {
            record->position += record->velocity;
            if (record->tick == record->duration) {
                switch (record->mode) {
                case 0: break;
                case 1: record->position = -0x5000; break;
                case 3: record->position = 0; break;
                case 5: record->unk_0018 = 0; break;
                case 2:
                case 4:
                case 6: record->position = 0; break;
                }
                record->done = 1;
                record->mode = 0;
            }
        }
        switch (record->mode) {
        case 3:
            if (record->position >= 0x38000) {
                record->unk_000c = 0;
                record->state = 1;
                record->velocity = -record->position;
                record->velocity /= record->duration - record->tick;
            }
            break;
        case 4:
        case 6:
            if (record->position >= 0x38000) {
                func_020c8b18(work);
                record->unk_000c = 0;
                record->state = 0;
                record->velocity = -record->position;
                record->velocity /= record->duration - record->tick;
            }
            break;
        }
    }
    if (record->unk_000c == 0) func_020c85c8(work, index, 0);
    for (i = 0; i < 2; i++) func_0205c704(record->handles[i]);
    if (record->unk_0018 != 0) {
        complete = 1;
        for (i = 0; i < 2; i++) {
            if (func_0205c704(record->effects[i]) != 0) complete = 0;
        }
        if (complete != 0) {
            record->unk_0018 = 0;
            record->done = 1;
            record->state = 0;
        }
    }
}

/* Borrowed request descriptor: two flag bytes, padding, then sixteen words. */
typedef struct Unk0c855cMessage {
    u8 flags[2];
    u32 words[16];
} Unk0c855cMessage;

/* Selector work shared by the two callbacks: chosen index, enabled slots,
 * selection state (0..5), confirm latch and a provider-supplied word. */
typedef struct Unk0c855cSelector {
    s32 index;
    s32 slots[4];
    s32 state;
    s32 active;
    u32 unk_001c;
} Unk0c855cSelector;

int func_02053824(u32 player, u32 mask);
int func_02053800(u32 player, u32 mask);
void Unk0a0ce4_Unk_0a0da4(int id);
u32 Unk0bc1a8_GetHeaderWord(u8 *p);
void func_020bc9f4(u32 slot, u32 value);
void Unk0bc1a8_Unk_0bc9b4(u32 slot, u32 value);
void func_020bcacc(u32 slot, Unk0c855cMessage *message);
/* Original 020ca2e4 moves the selected index by the 0x20/0x10 input direction
 * until it lands on an occupied slot, then either swaps the old and new
 * selection or posts the directional change. At rest it submits request 13
 * for states 1..3 with flags and the optional entity word. Evidence: index wrap
 * bounds 3/4, slot words at +4, request flag stores and state threshold 2.
 * The borrowed selector must have an occupied slot when movement is enabled. */
void func_020ca2e4(u8 *arg)
{
    Unk0c855cSelector *selector = (Unk0c855cSelector *)arg;
    Unk0c855cMessage message;
    int moved;
    int previous = selector->index;
    int i;
    int delta;
    moved = 0;
    if (selector->state != 4) {
        delta = 0;
        if (func_02053824(0, 0x20) != 0) {
            delta--;
        } else if (func_02053824(0, 0x10) != 0) {
            delta++;
        }
        if (delta != 0) {
            moved = 1;
            do {
                selector->index += delta;
                if (selector->index < 0) {
                    selector->index = 3;
                }
                if (selector->index >= 4) {
                    selector->index = 0;
                }
            } while (selector->slots[selector->index] == 0);
        }
    }
    if (moved == 1) {
        if (previous != selector->index) {
            Unk0a0ce4_Unk_0a0da4(0);
            Unk0c855c_Unk_0c9b90((int)data_02176bbc, previous, 5);
            Unk0c855c_Unk_0c9b90((int)data_02176bbc, selector->index, 4);
        } else {
            Unk0a0ce4_Unk_0a0da4(4);
        }
        return;
    }
    if (moved != 0) {
        return;
    }
    if (func_02053800(0, 1) != 0) {
        Unk0a0ce4_Unk_0a0da4(1);
        selector->active = 1;
        if ((u32)(selector->state - 1) <= 2) {
            Unk0c855c_Unk_0c9b90((int)data_02176bbc, selector->index, 6);
            for (i = 0; i < 2; i++) {
                message.flags[i] = 0;
            }
            for (i = 0; i < 16; i++) {
                message.words[i] = 0;
            }
            message.words[0] = Unk0bc1a8_GetHeaderWord(arg);
            message.flags[0] |= 1;
            message.words[1] = (selector->state == 2);
            message.flags[0] |= 2;
            if (selector->state == 1) {
                u32 *entity = ((u32 **)((u8 *)Unk044904_Get_data_0215ee98() + 0x64))[selector->index];
                if (entity != 0) {
                    message.words[3] = *entity;
                    message.flags[0] |= 8;
                }
            }
            func_020bcacc(13, &message);
            func_020bc9f4(Unk0bc1a8_GetHeaderWord(arg), 0);
            return;
        }
        Unk0bc1a8_Unk_0bc9b4(Unk0bc1a8_GetHeaderWord(arg), 0);
        return;
    }
    if (func_02053800(0, 2) != 0) {
        Unk0a0ce4_Unk_0a0da4(2);
        selector->active = 0;
        Unk0bc1a8_Unk_0bc9b4(Unk0bc1a8_GetHeaderWord(arg), 0);
        return;
    }
}

/* Entity keys combine the low half of the slot word with the battle tag. */
static inline u32 battleKey(u16 slot)
{
    return (slot & 0xffff) | 0x10000;
}

u32 *func_02044ec4(u32 id);
int func_0205c390(u32 handle, int index);
void func_0205c41c(u32 handle, int index);
void func_0205c6e0(u32 handle);

/* Start a transition on one borrowed 0x60-byte record (address in record).
 * Returns 10 when command 2 has to delay for a changed battle value, else 0.
 * The two-step delta assignment is what makes mwcc pick the original registers. */
int func_020c98ec(int record, u32 command, int delayed)
{
    Unk0c855cRecord *r = (Unk0c855cRecord *)record;
    int delta; int wait, i, current;
    wait = 0;
    r->tick = 0;
    r->duration = 0;
    r->done = 0;
    r->unk_001c = 1;
    r->velocity = 0;
    switch (command) {
    default:
        break;
    case 8:
        r->duration = func_0205c390(data_02176bbc->unk_018c, 0);
        r->unk_0018 = 1;
        r->mode = 5;
        r->state = 3;
        i = 0;
        do {
            func_0205c41c(r->effects[i], 0);
            func_0205c6e0(r->effects[i]);
            i += 1;
        } while (i < 2);
        break;
    case 1:
        r->velocity = (-0x5000 - r->position) / 4;
        r->duration = 4;
        r->state = 2;
        r->mode = 1;
        if (delayed != 0) {
            r->unk_001c = 0;
            r->duration += 10;
        }
        break;
    case 0:
        r->unk_000c = 1;
        delta = r->position;
        delta = 0x38000 - delta;
        r->velocity = delta / 50;
        r->duration = 0x4B;
        r->mode = 3;
        break;
    case 2:
        switch (r->state) {
        case 3:
            r->state = 0;
            r->done = 1;
            break;
        case 1:
            r->unk_000c = 1;
            delta = r->position;
            delta = 0x38000 - delta;
            r->velocity = delta / 25;
            r->duration = 0x4B;
            r->mode = 4;
            break;
        case 2:
            r->state = 0;
            r->velocity = (0 - r->position) / 4;
            r->duration = 4;
            r->mode = 2;
            if (BattleTask_Unk_0481d4() != 0) {
                current = func_0204ace4(func_02044ec4(battleKey(r->unk_0000)));
                if ((r->unk_0034 != current) && (current != 0x12)) {
                    r->unk_001c = 0;
                    wait = 0xA;
                    r->duration += 10;
                }
            }
            break;
        }
        break;
    case 3:
        r->state = 3;
        r->unk_0010 = 0;
        r->done = 1;
        break;
    case 4:
        r->unk_0010 = 1;
        r->done = 1;
        break;
    case 5:
        r->unk_0010 = 0;
        r->done = 1;
        break;
    case 6:
        r->unk_0014 = 1;
        r->unk_0010 = 0;
        r->done = 1;
        break;
    case 7:
        r->unk_0014 = 0;
        r->unk_0010 = 0;
        r->done = 1;
        break;
    case 9:
        r->unk_000c = 1;
        delta = r->position;
        delta = 0x38000 - delta;
        r->velocity = delta / 50;
        r->duration = 0x4B;
        r->mode = 6;
        break;
    }
    return wait;
}

/* Received request: a kind word followed by the same 68-byte descriptor that
 * func_020ca2e4 sends; bit n of flags[0] marks words[n] as present. */
typedef struct Unk0c855cPacket {
    s32 kind;
    Unk0c855cMessage message;
} Unk0c855cPacket;

/* Generic presence-checked word accessor; out is untyped so one helper serves
 * every message word. The word is loaded before the flag test, as in the ROM. */
static inline int Unk0c855cGet(Unk0c855cMessage *m, int n, void *out)
{
    u32 word;
    if (m == 0) return 0;
    word = m->words[n];
    if (m->flags[n / 8] & (1 << (n % 8))) { *(u32 *)out = word; return 1; }
    return 0;
}

static inline int Unk0c855cReadExtra(Unk0c855cMessage *m, u32 *out)
{
    if (out == 0) return 0;
    return Unk0c855cGet(m, 4, out);
}

static inline void Unk0c855cClear(Unk0c855cMessage *m)
{
    int i;
    for (i = 0; i < 2; i++) m->flags[i] = 0;
    for (i = 0; i < 16; i++) m->words[i] = 0;
}

static inline int Unk0c855cReadState(Unk0c855cMessage *m, s32 *out)
{
    s32 value;
    if (out == 0) return 0;
    if (m == 0) return 0;
    if (Unk0c855cGet(m, 3, &value)) { *out = value; return 1; }
    return 0;
}

static inline int Unk0c855cReadIndex(Unk0c855cMessage *m, s32 *out)
{
    s32 value;
    if (m == 0) return 0;
    if (Unk0c855cGet(m, 4, &value)) { *out = value; return 1; }
    return 0;
}

static inline void Unk0c855cPut(Unk0c855cMessage *m, int n, const void *value)
{
    m->words[n] = *(const u32 *)value;
    m->flags[n / 8] |= 1 << (n % 8);
}

static inline void Unk0c855cPutIndex(Unk0c855cMessage *m, s32 value)
{
    Unk0c855cPut(m, 4, &value);
}

void Unk0bc1a8_Unk_0bc514(u8 *p, int kind, Unk0c855cMessage *message);

/* Callback installed by Unk0c855c_InitCallbacks: reacts to a received request.
 * Kinds 0/3 either apply a command-13 reply or rebuild the selectable slots;
 * kind 1 sends the current selection back. */
void func_020c9ee0(u8 *arg, Unk0c855cPacket *packet)
{
    Unk0c855cSelector *selector = (Unk0c855cSelector *)arg;
    Unk0c855cMessage *received = &packet->message;
    Unk0c855cMessage reply;
    u32 command;
    s32 selected;
    int i;

    if (received != 0) {
        u32 word = received->words[0];
        if (received->flags[0] & 1) command = word;
    }
    switch (packet->kind) {
    case 0:
    case 3:
        if (command == 13) {
            if (Unk0c855cReadExtra(received, &selector->unk_001c)) {
                selector->active = 1;
                Unk0bc1a8_Unk_0bc9b4(Unk0bc1a8_GetHeaderWord(arg), 0);
                return;
            }
            selector->active = 0;
            for (i = 0; i < 4; i++) {
                Unk0c855c_Unk_0c9b90((int)data_02176bbc, i, 5);
                Unk0c855c_Unk_0c9b90((int)data_02176bbc, i, 7);
            }
            Unk0c855c_Unk_0c9b90((int)data_02176bbc, selector->index, 4);
            return;
        }
        if (!Unk0c855cReadState(received, &selector->state)) {
            selector->state = 0;
        }
        selected = -1;
        if (!Unk0c855cReadIndex(received, &selected)) {
            selected = -1;
        }
        for (i = 0; i < 4; i++) {
            selector->slots[i] = 1;
            switch (selector->state) {
            case 1:
            case 2:
            case 3:
                if (i == 0) {
                    selector->slots[i] = 0;
                } else if (data_02176bbc->records[i].unk_003a == 7) {
                    selector->slots[i] = 0;
                }
                break;
            case 5:
                if (selected != i) selector->slots[i] = 0;
                break;
            default:
                if (data_02176bbc->records[i].unk_0000 < 0) selector->slots[i] = 0;
                break;
            }
        }
        if (selector->state == 4) {
            for (i = 0; i < 4; i++) {
                if (selector->slots[i] != 0) {
                    Unk0c855c_Unk_0c9b90((int)data_02176bbc, i, 4);
                }
            }
            return;
        }
        if (selected >= 0) {
            selector->index = selected;
        } else {
            selector->index = 0;
        }
        if (selector->slots[selector->index] == 0) {
            for (i = 0; i < 4; i++) {
                if (selector->slots[i] != 0) {
                    selector->index = i;
                    break;
                }
            }
        }
        Unk0c855c_Unk_0c9b90((int)data_02176bbc, selector->index, 4);
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            Unk0c855c_Unk_0c9b90((int)data_02176bbc, i, 5);
            Unk0c855c_Unk_0c9b90((int)data_02176bbc, i, 7);
        }
        Unk0c855cClear(&reply);
        reply.words[0] = Unk0bc1a8_GetHeaderWord(arg);
        reply.flags[0] |= 1;
        if (selector->active != 0) {
            if (selector->state == 4) {
                Unk0c855cPutIndex(&reply, 0);
            } else {
                Unk0c855cPutIndex(&reply, selector->index);
                Unk0c855cPut(&reply, 3, &selector->unk_001c);
            }
        }
        Unk0bc1a8_Unk_0bc514(arg, 1, &reply);
        break;
    case 2:
    case 4:
        break;
    }
}

/* Work-area prefix: signed slot bytes of the party members, negative if empty. */
typedef struct Unk0c855cParty {
    u8 pad_0000[0x353];
    s8 slots[4];
} Unk0c855cParty;

/* By-value vector taken by the entity setters below. */
typedef struct Unk0c855cVec { s32 x, y, z; } Unk0c855cVec;
/* Prefix of the hero/ally status blocks; only observed halfwords are named. */
typedef struct Unk0c855cHero {
    u8 pad_0000[0x12];
    s16 unk_0012, unk_0014;
    u8 pad_0016[6];
    s16 unk_001c, unk_001e;
    u8 pad_0020[0x4c];
    u16 unk_006c;
} Unk0c855cHero;
typedef struct Unk0c855cAlly {
    u8 pad_0000[0xa];
    s16 unk_000a, unk_000c;
    u8 pad_000e[0x10];
    s16 unk_001e, unk_0020;
    u8 pad_0022[0x12];
    u16 unk_0034, unk_0036;
} Unk0c855cAlly;

int func_02049d80(u32 *entity, int which);
int func_02049ce8(u32 *entity, int which);
int func_0204a244(u32 *entity);
void func_02049c0c(u32 *entity, Unk0c855cPoint point);
void func_02049c88(u32 *entity, Unk0c855cVec vec);
void func_02049cb8(u32 *entity, Unk0c855cVec vec);
void func_02049c3c(u32 *entity, Unk0c855cPoint point);
void func_02049c6c(u32 *entity, Unk0c855cPoint point);
void CampStatus_Unk_0d35c0(u32 *handle, s32 *x, s32 *y);
int func_02049d58(int value, int max);
int Unk02ee5c_GetTierFromField70(u16 value);
u8 *func_020a1428(int id);

/* Refresh record index of work from the battle entity or party data. With
 * mode 0 it first detects an occupant change and starts the matching
 * transition (command 2, 0 or 9), returning early for the latter two. */
void func_020c85c8(u8 *arg, int index, int mode)
{
    Unk0c855cResources *work = (Unk0c855cResources *)arg;
    Unk0c855cRecord *record = &work->records[index];

    if (mode != 0) {
        record->state = 0;
        record->done = 1;
    } else {
        int unchanged = 1;
        int key = -1;
        if (BattleTask_Unk_0481d4()) {
            u32 *entity = Unk044904_Get_data_0215ee98()->entities[index];
            if (entity != 0) key = (u16)*entity;
        } else {
            if (index == 0) {
                key = 0;
            } else {
                int slot = ((Unk0c855cParty *)Unk02e000_GetWorkArea())->slots[index];
                if (slot >= 0) key = slot + 1;
            }
        }
        if (record->unk_0000 != key) {
            if (record->unk_0000 < 0) {
                Unk0c855c_Unk_0c9b90((int)arg, index, 2);
            } else {
                if (key < 0) {
                    Unk0c855c_Unk_0c9b90((int)arg, index, 0);
                    record->unk_0034 = 18;
                    unchanged = 0;
                } else {
                    Unk0c855c_Unk_0c9b90((int)arg, index, 9);
                    record->unk_0034 = 18;
                    unchanged = 0;
                }
            }
        }
        record->unk_0000 = key;
        if (!unchanged) return;
    }
    if (BattleTask_Unk_0481d4()) {
        u32 *entity;
        record->unk_0034 = 18;
        entity = Unk044904_Get_data_0215ee98()->entities[index];
        if (entity != 0) {
            Unk0c855cPoint point;
            Unk0c855cVec vec;
            s32 x, y;
            if (record->unk_0036 != func_02049d80(entity, 0)) {
                record->unk_0036 = func_02049d80(entity, 0);
                work->redraw = 1;
            }
            if (record->unk_0038 != (s16)func_02049d80(entity, 1)) {
                record->unk_0038 = func_02049d80(entity, 1);
                work->redraw = 1;
            }
            record->unk_003c = func_02049ce8(entity, 0);
            record->unk_0040 = func_02049ce8(entity, 1);
            record->unk_003a = func_0204a244(entity);
            record->unk_0034 = func_0204ace4(entity);
            point.x = index * 64 + 32;
            record->unk_0044 = ((u8 *)entity)[0x1dd];
            point.y = data_0213c50c[1];
            func_02049c0c(entity, point);
            vec.x = (((s16)point.x - 128) << 12) / 32;
            vec.y = (-((s16)point.y - 96) << 12) / 32;
            vec.z = 0;
            func_02049c88(entity, vec);
            func_02049cb8(entity, vec);
            point.y = 148;
            func_02049c3c(entity, point);
            x = 0;
            y = 0;
            CampStatus_Unk_0d35c0(&record->unk_005c, &x, &y);
            point.x = x;
            point.y = y;
            func_02049c6c(entity, point);
            record->unk_0000 = (u16)*entity;
        } else {
            record->unk_0000 = -1;
            if (record->state != 1 && mode != 0) record->state = 1;
        }
    } else {
        record->unk_0034 = -1;
        if (index == 0) {
            Unk0c855cHero *hero = (Unk0c855cHero *)Unk02e000_Thunk_0202e788();
            if (record->unk_0036 != hero->unk_001c) {
                record->unk_0036 = hero->unk_001c;
                work->redraw = 1;
            }
            if (record->unk_0038 != hero->unk_001e) {
                record->unk_0038 = hero->unk_001e;
                work->redraw = 1;
            }
            record->unk_003c = func_02049d58(hero->unk_001c, hero->unk_0012);
            record->unk_0040 = func_02049d58(hero->unk_001e, hero->unk_0014);
            record->unk_003a = hero->unk_006c;
            record->unk_0044 = Unk02ee5c_GetTierFromField70(record->unk_003a);
            record->unk_0000 = 0;
        } else {
            int slot = ((Unk0c855cParty *)Unk02e000_GetWorkArea())->slots[index];
            if (slot >= 0) {
                Unk0c855cAlly *ally = (Unk0c855cAlly *)Unk02e000_GetAreaRecord(slot);
                if (record->unk_0036 != ally->unk_001e) {
                    record->unk_0036 = ally->unk_001e;
                    work->redraw = 1;
                }
                if (record->unk_0038 != ally->unk_0020) {
                    record->unk_0038 = ally->unk_0020;
                    work->redraw = 1;
                }
                record->unk_003c = func_02049d58(ally->unk_001e, ally->unk_000a);
                record->unk_0040 = func_02049d58(ally->unk_0020, ally->unk_000c);
                record->unk_003a = ally->unk_0034;
                record->unk_0044 = func_020a1428(ally->unk_0036)[5];
                record->unk_0000 = slot + 1;
            } else {
                record->unk_0000 = -1;
                if (record->state != 1 && mode != 0) record->state = 1;
            }
        }
    }
}

u32 func_0205dcd4(const void *path, int mode);
u32 func_0205c2c4(const void *path);
void func_020614b0(void *p);
u32 func_0205c3c0(void);
void func_0205c3fc(u32 handle, u32 a, u32 b);
void func_0205c408(u32 handle, int index);
void func_02013c3c(char *dst, const void *fmt, int value);
u32 func_02051610(const char *path);
u32 *func_020629ac(int a, int b, int c, int d);
void func_02061e98(u32 *display, int a, int b);
extern u8 data_021505ac[], data_021505c0[], data_021505d4[], data_021505e8[];
extern u8 data_021505fc[];

/* Slot mapping as an out-parameter helper: writing through out keeps the
 * signed comparison while separating the two 16-bit extractions, which makes
 * mwcc allocate the slot to r7 and the resource loop state to r8/r9 as in the
 * original. See DEC-561. */
static inline void Unk0c855cSetSlot(s32 *out, int id)
{
    id = (u16)id;
    if (id >= 100) *out = id - 100;
    else *out = id - 1;
}

/* Original 020c8ce0 allocates two provider handle pairs per record, refreshes
 * each record with transition mode 1, then allocates two effect pairs per
 * record and attaches the twelve formatted battle/area resources. work owns
 * every created handle; mode is forwarded to both provider pair loads. */
static inline void Unk0c855cInitRecordHandles(Unk0c855cResources *work,
                                               Unk0c855cRecord *record)
{
    int j;
    func_020614b0(&record->unk_005c);
    for (j = 0; j < 2; j++) {
        record->handles[j] = func_0205c3c0();
        func_0205c3fc(record->handles[j], work->unk_0180, work->unk_0184);
        func_0205c408(record->handles[j], j);
        func_0205c6e0(record->handles[j]);
    }
}

/* Same allocation sequence for the effect handles of all four records. The
 * unused parameters are retained so the inlined shape keeps the original
 * register assignments. */
static inline void Unk0c855cInitEffectHandles(Unk0c855cResources *work, u8 *arg,
                                               int mode)
{
    int j = 0, i = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            work->records[i].effects[j] = func_0205c3c0();
            func_0205c3fc(work->records[i].effects[j], work->unk_0188,
                          work->unk_018c);
            func_0205c408(work->records[i].effects[j], j + 2);
        }
    }
}

/* Attach twelve resources: battle entries use stride 0x2e0 with type byte 1
 * and the halfword at +0x1d8 as resource ID; area entries use signed slot
 * bytes at work-area offset 0x348. Skips absent entries; slot mapping comes
 * from Unk0c855cSetSlot. */
static inline void Unk0c855cAttachResources(Unk0c855cResources *work)
{
    s32 i;
    char path[0x40];
    s32 j;
    u8 *entry;
    for (i = 0; i < 12; i++) {
        if (BattleTask_Unk_0481d4()) {
            u32 word;
            entry = (u8 *)Unk044904_Get_data_0215ee98() + 0x36c + i * 0x2e0;
            word = *(u32 *)entry;
            if (((word >> 16) & 0xff) != 1) continue;
            Unk0c855cSetSlot(&j, (u16)((word << 16) >> 16));
            entry = func_020a1428(*(u16 *)(entry + 0x1d8));
        } else {
            j = ((Unk0c855cArea *)Unk02e000_GetWorkArea())->resources[i];
            if ((int)j < 0) continue;
            entry = func_020a1428(Unk02e000_GetAreaRecord(j)[0x1b]);
        }
        func_02013c3c(path, data_021505fc, *(u16 *)(entry + 0x60));
        *(work->resources + j) = func_02051610(path);
    }
}

/* Original 020c8ce0 initializes record/effect providers, formatted resources,
 * display and initial record view. Work must provide room for four records,
 * twelve resources and the display pointer; data_02176bbc borrows work. */
void func_020c8ce0(Unk0c855cResources *work, int mode)
{
    int i;
    data_02176bbc = work;
    work->unk_0180 = func_0205dcd4(data_021505ac, mode);
    work->unk_0184 = func_0205c2c4(data_021505c0);
    for (i = 0; i < 4; i++) {
        Unk0c855cInitRecordHandles(work, &work->records[i]);
        func_020c85c8((u8 *)work, i, 1);
    }
    work->unk_0188 = func_0205dcd4(data_021505d4, mode);
    work->unk_018c = func_0205c2c4(data_021505e8);
    Unk0c855cInitEffectHandles(work, (u8 *)work, mode);
    Unk0c855cAttachResources(work);
    work->display = func_020629ac(3, 3, 0, 0);
    func_02061e98(work->display, 0x10, 1);
    func_020c8b18((u8 *)work);
}
