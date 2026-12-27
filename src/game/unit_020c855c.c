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
void func_020c9ee0();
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
    s32 unk_003c;
    u8 pad_0040[8];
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
void func_020c85c8(u8 *work, int index, int mode);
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

/* Selector state consumed by func_020ca2e4: index word, state at +0x14, latch +0x18. */
typedef struct Unk0c855cSelector {
    s32 index;
    u8 pad_0004[0x10];
    s32 state;
    s32 active;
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
            } while (*(s32 *)(arg + 4 + selector->index * 4) == 0);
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

/* Start a transition on one borrowed record and return the extra wait for command 2. */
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
        delta = (0x38000 - r->position); r->velocity = (int)delta / 50;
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
            r->velocity = (0x38000 - r->position) / 25;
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
        delta = (0x38000 - r->position); r->velocity = (int)delta / 50;
        r->duration = 0x4B;
        r->mode = 6;
        break;
    }
    return wait;
}
