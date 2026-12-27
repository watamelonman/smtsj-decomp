# M1-T993 unmatched C attempts

These are complete experimental bodies, excluded from the build because they
do not match. They use the types/providers in `src/ScanVisor.c`; additional
private views and declarations are included below for scratch reconstruction.
The original delinked code remains authoritative. See [scanvisor.md](scanvisor.md)
for measured differences and expressions tried. No match is claimed here.

```c
s32 Unk_InterpolateLinear(s32 start, s32 end, s32 duration, s32 elapsed);
/* SDK sine/cosine table at its original fixed address. */
#define SCAN_TRIG_TABLE ((s16 *)0x0212629c)
typedef struct ScanVisorTrigPair { s16 sine, cosine; } ScanVisorTrigPair;
#define SCAN_TRIG_PAIRS ((ScanVisorTrigPair *)0x0212629c)

/* Sixteen-byte record prefix used by the neighborhood provider. */
typedef struct ScanVisorRecord {
    s32 state;
    s16 textIndex;
    u16 id;
    u8 value, kind, pad[3], available, visible, tail;
} ScanVisorRecord;

/* Three signed 20.12 coordinates; passed by address to the geometry helpers. */
typedef struct ScanVisorVector { s32 x,y,z; } ScanVisorVector;
extern ScanVisorVector data_0213c3c8;
extern u8 data_02156de4[], data_02156d28[];
void func_02058724(ScanVisorVector *position,void *rotation);
void func_020586d0(s32 a,s32 b,s32 c,s32 d,s32 e);
void func_02057494(ScanVisorVector *position,void *rotation);
void func_02022468(ScanVisorVector *position);
void func_02000edc(s32 *matrix,s32 y,s32 z);
void func_020087dc(s32 *matrix,void *destination);
void func_0202242c(void);
void func_02022d40(void *descriptor);
void func_020572d8(void);
void func_020222d8(void);
void func_020251c8(void);
void func_02001784(s32 *matrix);
void func_02004600(s32 *matrix);


void *Unk02f2a8_Unk_034970(void *work, int x, int y);
u8 *Unk038fbc_Unk_039160(void *record, int x, int y);
s32 func_020987ac(s32 kind, u32 id);
void func_0204c698(s32 id, s16 x, s16 y);
void func_0204c4cc(s16 x, s16 y);
```

## func_020a37d0

```c
s32 func_020a37d0(ScanVisorWork *work)
{
    typedef struct { u8 pad[14]; u8 flag; u8 tail; } FlagRecord;
    u8 *table = Unk02e000_Unk_02e8b8();
    s32 old[16] = {0};

    s32 found = 0;
    s32 i, dy, x, y, dx, end;
    for (i=0;i<16;i++) {
        old[i] = ((FlagRecord *)table)[i].flag;
        ((FlagRecord *)table)[i].flag = 0;
    }
    for (dy=-3;dy<=3;dy++) {
        y = dy + FIELD(s8,Unk02e000_GetWorkArea(),0x365);
        if (y < 0) continue;
        if (y >= 40) break;
        dx=(dy>=0?dy:-dy)-3;
        end=3-(dy>=0?dy:-dy);
        for (;dx<=end;dx++) {
            u8 *cell;
            ScanVisorRecord *record;
            s8 *entry;
            s32 context, kind;
            x = dx + FIELD(s8,Unk02e000_GetWorkArea(),0x364);
            if (x < 0) continue;
            if (x >= 45) break;
            cell = Unk038fbc_Unk_039160(Unk02f2a8_Unk_034970(work->map,x,y),x,y);
            if (cell && ((FIELD(u32,cell,4) << 16) >> 28) != 0 && work->show==0) continue;
            entry = Unk0a6174_Unk_0a6a88(work->records,x,y);
            if (entry[0] != 1) continue;
            record = (ScanVisorRecord *)Unk0a6174_Unk_0a6aac(table,(u8)entry[1]);
            if (record->available!=1) continue;
            if (func_020987ac(1,record->kind)!=1) continue;
            record->visible=1;
            found=1;
            if (old[(u8)entry[1]]!=0) continue;
            ScanVisor_Unk_0a2a8c(1);
            if (record->state>=2) continue;
            if (record->textIndex>=0) Unk0e5fb8_Unk_0e631c(record->textIndex,2);
            record->state=2;
            ScanVisor_Unk_0a2ab0();
            context=Unk04bb9c_GetCtxUnka20();
            if (context==FIELD(u16,Unk02e000_GetWorkArea(),0x35c)) {
                kind=2;
                switch (record->kind) {
                case 1: break;
                case 3: kind=21; break;
                case 5: kind=22; break;
                }
                func_0204c698(kind,(s16)x,(s16)y);
                func_0204c4cc((s16)x,(s16)y);
            }
            {
                s32 j;
                s32 ch;
                u8 *text;
                s16 textIndex=record->textIndex;
                if (textIndex>-1) {
                text = (u8 *)work->text + textIndex * 84;
                for (j=0;j<32;j++) {
                    ch=FIELD(s8,text+j,20);
                    if (j==0) {
                        if (ch!=48) { work->message=text+20; break; }
                    } else if (ch!=0) { work->message=text+20; break; }
                }
                }
            }
        }
    }
    return found;
}
```

## func_020a4a70

```c
void func_020a4a70(ScanVisorList *list)
{
    s32 elapsed, offset, angle;
    u16 phase;
    float scale, alpha;
    s32 index;
    switch (list->unk_0190) {
    case 1: func_02057ddc(0xfa8d1e00); break;
    case 2: func_02057ddc(0xff000000); break;
    case 3: func_02057ddc(0x2ae6b200); break;
    }
    if (list->unk_0198 == 2) {
        func_0205de40(2, list->image,14,0,0,1.0f,1.0f,0,1.0f,13);
    } else {
        elapsed = list->unk_0194;
        if (list->unk_0198 == 1) elapsed = ScanVisor_GetConst6() - elapsed;
        scale = (float)Unk_InterpolateLinear(0,100,ScanVisor_GetConst6(),elapsed) / 100.0f;
        alpha = (float)func_020a4df0(elapsed) / 31.0f;
        func_0205de40(2,list->image,20,0,0,scale,1.0f,0,alpha,13);
        offset = ((100 - Unk_InterpolateLinear(0,100,ScanVisor_GetConst6(),elapsed)) * 40) / 100;
        func_0205de40(2,list->image,18,offset,0,1.0f,1.0f,0,alpha,12);
        elapsed=-offset;
        func_0205de40(2,list->image,21,elapsed,0,1.0f,1.0f,0,alpha,12);
        if (offset < 32) {
            func_0205de40(2,list->image,19,offset,0,1.0f,1.0f,0,alpha,12);
            func_0205de40(2,list->image,22,elapsed,0,1.0f,1.0f,0,alpha,12);
        }
    }
    if (list->unk_0198 != 2) return;
    angle = ((list->unk_0194 * 9) / 4) % 180;
    phase = (u16)(((s64)(angle << 12) * 0xb60b60b60bLL + 0x80000000000LL) >> 44);
    alpha = (float)(u32)(((*(s16 *)(((phase >> 4) << 2) + 0x0212629c) * 60) >> 12) + 40) / 100.0f;
    index = 15;
    switch (list->unk_0190) {
    case 1: func_02057ddc(0xffce4c00); index=15; break;
    case 2: func_02057ddc(0xfa8d1e00); index=16; break;
    case 3: func_02057ddc(0x2ae6b200); index=17; break;
    }
    func_0205de40(2,list->image,index,0,0,1.0f,1.0f,0,alpha,14);
    func_02057df8();
}
```

## func_020a3ff0

```c
void func_020a3ff0(ScanVisorWork *work)
{
    ScanVisorVector position, translation;
    s32 matrix[9];
    s32 saved[16];
    u8 *camera, *record;
    s8 *entry;
    u8 id;
    if (work->state==0) return;
    entry=Unk0a6174_Unk_0a6a88(work->records,work->x,work->y);
    record=Unk0a6174_Unk_0a6aac(Unk02e000_Unk_02e8b8(),(u8)entry[1]);
    camera=work->camera;
    id=(u8)(FIELD(u8,work->resource,7)+(record[9]-1));
    position.x=FIELD(s32,camera,0x7c)+(s32)(((s64)FIELD(s32,camera,0x98)*SCAN_TRIG_TABLE[((u16)(FIELD(u16,camera,0x94)%65536)>>4)*2+1]+0x800)>>12);
    position.y=FIELD(s32,camera,0x80);
    position.z=FIELD(s32,camera,0x84)+(s32)(((s64)FIELD(s32,camera,0x98)*SCAN_TRIG_TABLE[((u16)(FIELD(u16,camera,0x94)%65536)>>4)*2]+0x800)>>12);
    func_02058724(&position,camera+0x88);
    func_020586d0(0x579,0xf09,0x1555,0x1000,0x190000);
    func_02057494(&position,camera+0x88);
    translation=data_0213c3c8;
    translation.x=FIELD(s32,work->camera,0x70);
    translation.z=FIELD(s32,work->camera,0x78);
    switch (FIELD(u32,Unk02e000_GetWorkArea(),0x358)) {
    case 1: translation.x+=0x1000; break;
    case 2: translation.z+=0x1000; break;
    case 3: translation.x-=0x1000; break;
    case 0: translation.z-=0x1000; break;
    }
    func_02022468(&translation);
    { s32 zero[9]={0};
    *(volatile u32 *)0x04000444=0;
    func_02000edc(zero,0,0x1000);
    func_020087dc(zero,data_02156de4);
    }
    FIELD(u32,data_02156d28,0xfc)&=~0xa4;
    func_0202242c();
    func_02022d40(((u8 *)work+0x41c)+id*92);
    *(volatile u32 *)0x04000448=1;
    func_020572d8();
    func_02057df8();
    func_020222d8();
    func_020251c8();
    func_02001784(saved);
    func_02004600(saved);
}
```
