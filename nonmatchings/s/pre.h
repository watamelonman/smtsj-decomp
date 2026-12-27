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
void func_020c85c8(u8 *arg, int index, int mode);
void func_020c8b18(u8 *arg);
int BattleTask_Unk_0481d4(void);
u8 *Unk044904_Get_data_0215ee98(void);
u8 *Unk02e000_GetWorkArea(void);
u16 *Unk02e000_GetAreaRecord(int index);
u8 *func_020a1428(int id);
void func_02013c3c(char *dst, const void *fmt, int value);
u32 func_02051610(const char *path);
u32 *func_020629ac(int a, int b, int c, int d);
void func_02061e98(u32 *display, int a, int b);
static inline int Unk0c855cSlot(int id)
{
    id = (u16)id;
    return id >= 100 ? id - 100 : id - 1;
}
