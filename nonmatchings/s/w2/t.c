typedef unsigned int u32; typedef signed int s32; typedef unsigned short u16; typedef signed short s16;
typedef unsigned char u8; typedef signed char s8; typedef unsigned long long u64; typedef signed long long s64;
typedef struct Rec {
    s32 unk_0000[18];
    u32 handles[2];
    u32 effects[2];
    u32 unk_0058, unk_005c;
} Rec;
typedef struct Res {
    Rec records[4];
    u32 unk_0180, unk_0184, unk_0188, unk_018c;
    u32 *display;
    s32 unk_0194, position, velocity, redraw;
    u32 resources[12];
} Res;
typedef struct Area { u8 pad_0000[0x348]; s8 resources[12]; } Area;
extern Res *data_02176bbc;
extern u8 data_021505ac[], data_021505c0[], data_021505d4[], data_021505e8[], data_021505fc[];
u32 func_0205dcd4(const void *path, int mode);
u32 func_0205c2c4(const void *path);
void func_020614b0(void *p);
u32 func_0205c3c0(void);
void func_0205c3fc(u32 h, u32 a, u32 b);
void func_0205c408(u32 h, int i);
void func_0205c6e0(u32 h);
void func_020c85c8(u8 *arg, u32 index, int mode);
void func_020c8b18(u8 *arg);
int BattleTask_Unk_0481d4(void);
u8 *Unk044904_Get_data_0215ee98(void);
u8 *Unk02e000_GetWorkArea(void);
u16 *Unk02e000_GetAreaRecord(int index);
u8 *func_020a1428(u32 id);
void func_02013c3c(char *dst, const void *fmt, int value);
u32 func_02051610(const char *path);
u32 *func_020629ac(int a, int b, int c, int d);
void func_02061e98(u32 *display, int a, int b);
static inline int Unk0c855cSlot(int id)
{
    id = (u16)id;
    return id >= 100 ? id - 100 : id - 1;
}
typedef struct Ent { u32 word; u8 p0[0x1d4]; u16 res; u8 p1[0x106]; } Ent;
typedef struct EntB { u32 id:16, type:8, hi:8; } EntB;
typedef struct Bat { u8 pad[0x36c]; Ent entries[12]; } Bat;
static inline u8 *getBat(void) { return Unk044904_Get_data_0215ee98(); }
static inline void g1(Res *work, u8 *arg, int mode)
{
    int j;
    int i;
    Rec *record;
    work->unk_0180 = func_0205dcd4(data_021505ac, mode);
    work->unk_0184 = func_0205c2c4(data_021505c0);
for (i = 0; i < 4; i++) {
record = &work->records[i];
func_020614b0(&record->unk_005c);
for (j = 0; j < 2; j++) {
record->handles[j] = func_0205c3c0();
func_0205c3fc(record->handles[j], work->unk_0180, work->unk_0184);
func_0205c408(record->handles[j], j);
func_0205c6e0(record->handles[j]);
}
func_020c85c8(arg, i, 1);
}
}
static inline void one3(Res *work, int n, int off)
{
    char path[0x40];
    u8 *entry;
    int value;
if (!BattleTask_Unk_0481d4()) goto area;
{
entry = (u8 *)(getBat() + 0x36c + off);
if (((EntB *)entry)->type != 1) return;
i = (u16)((EntB *)entry)->id >= 100 ? (u16)((EntB *)entry)->id - 100 : (u16)((EntB *)entry)->id - 1;
value = *(u16 *)(func_020a1428(*(u16 *)(entry + 0x1d8)) + 0x60);
}
goto done;
area:
i = ((Area *)Unk02e000_GetWorkArea())->resources[n];
if ((int)i < 0) return;
value = *(u16 *)(func_020a1428(Unk02e000_GetAreaRecord(i)[0x1b]) + 0x60);
done:
func_02013c3c(path, data_021505fc, value);
*(work->resources + i) = func_02051610(path);
}
void func_020c8ce0(u8 *arg, int mode)
{
    Res *work = (Res *)arg;
    int n;
    int j;
    int i;
    int off;
data_02176bbc = work;
g1(work, arg, mode);
    work->unk_0188 = func_0205dcd4(data_021505d4, mode);
    work->unk_018c = func_0205c2c4(data_021505e8);
for (i = 0; i < 4; i++) {
for (j = 0; j < 2; j++) {
work->records[i].effects[j] = func_0205c3c0();
func_0205c3fc(work->records[i].effects[j], work->unk_0188, work->unk_018c);
func_0205c408(work->records[i].effects[j], j + 2);
}
}
n = 0;
off = 0;
do {
one3(work, n, off);
n++;
off += 0x2e0;
} while (n < 12);
work->display = func_020629ac(3, 3, 0, 0);
func_02061e98(work->display, 0x10, 1);
func_020c8b18((u8 *)work);
}
