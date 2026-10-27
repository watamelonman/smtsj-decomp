#include "libs/NitroSDK/sdk_020029f8.h"

/* Borrowed SDK GX state: offsets verified against the original halfword accesses. */
typedef struct GXBankState {
    u16 lcdc, bg, obj, arm7, tex, texPltt, clrImg;
    u16 bgExtPltt, objExtPltt, sub_bg, sub_obj;
    u16 sub_bgExtPltt, sub_objExtPltt;
} GXBankState;

extern GXBankState data_021521a4;

#define reg_GX_VRAMCNT_A (*(volatile u8 *)0x04000240)
#define reg_GX_VRAMCNT_B (*(volatile u8 *)0x04000241)
#define reg_GX_VRAMCNT_C (*(volatile u8 *)0x04000242)
#define reg_GX_VRAMCNT_D (*(volatile u8 *)0x04000243)
#define reg_GX_VRAMCNT_E (*(volatile u8 *)0x04000244)
#define reg_GX_VRAMCNT_F (*(volatile u8 *)0x04000245)
#define reg_GX_VRAMCNT_G (*(volatile u8 *)0x04000246)
#define reg_GX_VRAMCNT_H (*(volatile u8 *)0x04000248)
#define reg_GX_VRAMCNT_I (*(volatile u8 *)0x04000249)
#define reg_G3X_DISP3DCNT (*(volatile u16 *)0x04000060)
#define reg_GX_DISPCNT (*(volatile u32 *)0x04000000)
#define reg_GXS_DB_DISPCNT (*(volatile u32 *)0x04001000)

/* Map selected VRAM banks A-I to LCDC; mask uses bits 0-8.
 * Evidence: pret/pokediamond arm9/lib/NitroSDK/src/GX_vramcnt.c, GX_VRAMCNT_SetLCDC_. */
void func_020029f8(u32 mask) {
    if (mask & (0x1 << 0))
        reg_GX_VRAMCNT_A = 0x80;
    if (mask & (0x1 << 1))
        reg_GX_VRAMCNT_B = 0x80;
    if (mask & (0x1 << 2))
        reg_GX_VRAMCNT_C = 0x80;
    if (mask & (0x1 << 3))
        reg_GX_VRAMCNT_D = 0x80;
    if (mask & (0x1 << 4))
        reg_GX_VRAMCNT_E = 0x80;
    if (mask & (0x1 << 5))
        reg_GX_VRAMCNT_F = 0x80;
    if (mask & (0x1 << 6))
        reg_GX_VRAMCNT_G = 0x80;
    if (mask & (0x1 << 7))
        reg_GX_VRAMCNT_H = 0x80;
    if (mask & (0x1 << 8))
        reg_GX_VRAMCNT_I = 0x80;
}

/* Assign main OBJ extended palette banks; zero disables the palette.
 * Evidence: pret/pokediamond arm9/lib/NitroSDK/src/GX_vramcnt.c, GX_SetBankForOBJExtPltt. */
void func_02002f90(s32 objextpltt){
    data_021521a4.lcdc = (u16)(~objextpltt & (data_021521a4.lcdc | data_021521a4.objExtPltt));
    data_021521a4.objExtPltt = (u16)objextpltt;
    switch (objextpltt)
    {
    case 32:
        reg_GX_DISPCNT |= 0x80000000;
        reg_GX_VRAMCNT_F = 0x85;
        break;
    case 64:
        reg_GX_DISPCNT |= 0x80000000;
        reg_GX_VRAMCNT_G = 0x85;
        break;
    case 0:
        reg_GX_DISPCNT &= ~0x80000000;
        break;
    }
    func_020029f8(data_021521a4.lcdc);
}

/* Add the selected banks to the LCDC mask without replacing other banks.
 * Evidence: pret/pokediamond arm9/lib/NitroSDK/src/GX_vramcnt.c, GX_SetBankForLCDC. */
void func_020032fc(s32 lcdc){
    data_021521a4.lcdc |= lcdc;
    func_020029f8((u32)lcdc);
}

/* Assign sub OBJ banks, returning the previous selection to LCDC.
 * Evidence: pret/pokediamond arm9/lib/NitroSDK/src/GX_vramcnt.c, GX_SetBankForSubOBJ. */
void func_020033c4(s32 subobj){
    data_021521a4.lcdc = (u16)(~subobj & (data_021521a4.lcdc | data_021521a4.sub_obj));
    data_021521a4.sub_obj = (u16)subobj;
    switch (subobj)
    {
    case 8:
        reg_GX_VRAMCNT_D = 0x84;
        break;
    case 256:
        reg_GX_VRAMCNT_I = 0x82;
        break;
    case 0:
        break;
    }
    func_020029f8(data_021521a4.lcdc);
}

/* Assign sub BG extended palette bank H; zero disables the palette.
 * Evidence: pret/pokediamond arm9/lib/NitroSDK/src/GX_vramcnt.c, GX_SetBankForSubBGExtPltt. */
void func_02003434(s32 subbgextpltt){
    data_021521a4.lcdc = (u16)(~subbgextpltt & (data_021521a4.lcdc | data_021521a4.sub_bgExtPltt));
    data_021521a4.sub_bgExtPltt = (u16)subbgextpltt;
    switch (subbgextpltt)
    {
        case 128:
            reg_GXS_DB_DISPCNT |= 0x40000000;
            reg_GX_VRAMCNT_H = 0x82;
            break;
        case 0:
            reg_GXS_DB_DISPCNT &= ~0x40000000;
            break;
    }
    func_020029f8(data_021521a4.lcdc);
}

/* Assign sub OBJ extended palette bank I; zero disables the palette.
 * Evidence: pret/pokediamond arm9/lib/NitroSDK/src/GX_vramcnt.c, GX_SetBankForSubOBJExtPltt. */
void func_020034b4(s32 subobjextpltt){
    data_021521a4.lcdc = (u16)(~subobjextpltt & (data_021521a4.lcdc | data_021521a4.sub_objExtPltt));
    data_021521a4.sub_objExtPltt = (u16)subobjextpltt;
    switch (subobjextpltt)
    {
        case 256:
            reg_GXS_DB_DISPCNT |= 0x80000000;
            reg_GX_VRAMCNT_I = 0x83;
            break;
        case 0:
            reg_GXS_DB_DISPCNT &= ~0x80000000;
            break;
    }
    func_020029f8(data_021521a4.lcdc);
}

/* Reset a caller-selected bank-state slot, map its banks to LCDC and return its old mask.
 * Evidence: pret/pokediamond arm9/lib/NitroSDK/src/GX_vramcnt.c, resetBankForX_. */
u32 func_02003534(u16 *ptr){
    u16 temp = *ptr;
    *ptr = 0;
    data_021521a4.lcdc |= temp;
    func_020029f8(temp);
    return temp;
}


/* Assign main BG banks, returning the old selection to LCDC.
 * Evidence: pret/pokediamond arm9/lib/NitroSDK/src/GX_vramcnt.c, GX_SetBankForBG. */
void func_02002ab0(s32 bg){
    data_021521a4.lcdc = (u16)(~bg & (data_021521a4.lcdc | data_021521a4.bg));
    data_021521a4.bg = (u16)bg;
    switch (bg)
    {
    case 8:
        reg_GX_VRAMCNT_D = 0x81;
        break;
    case 12:
        reg_GX_VRAMCNT_D = 0x89;
    case 4:
        reg_GX_VRAMCNT_C = 0x81;
        break;
    case 14:
        reg_GX_VRAMCNT_D = 0x91;
    case 6:
        reg_GX_VRAMCNT_C = 0x89;
    case 2:
        reg_GX_VRAMCNT_B = 0x81;
        break;
    case 15:
        reg_GX_VRAMCNT_D = 0x99;
    case 7:
        reg_GX_VRAMCNT_C = 0x91;
    case 3:
        reg_GX_VRAMCNT_B = 0x89;
    case 1:
        reg_GX_VRAMCNT_A = 0x81;
        break;
    case 11:
        reg_GX_VRAMCNT_A = 0x81;
        reg_GX_VRAMCNT_B = 0x89;
        reg_GX_VRAMCNT_D = 0x91;
        break;
    case 13:
        reg_GX_VRAMCNT_D = 0x91;
    case 5:
        reg_GX_VRAMCNT_A = 0x81;
        reg_GX_VRAMCNT_C = 0x89;
        break;
    case 9:
        reg_GX_VRAMCNT_A = 0x81;
        reg_GX_VRAMCNT_D = 0x89;
        break;
    case 10:
        reg_GX_VRAMCNT_B = 0x81;
        reg_GX_VRAMCNT_D = 0x89;
        break;
    case 112:
        reg_GX_VRAMCNT_G = 0x99;
    case 48:
        reg_GX_VRAMCNT_F = 0x91;
    case 16:
        reg_GX_VRAMCNT_E = 0x81;
        break;
    case 80:
        reg_GX_VRAMCNT_G = 0x91;
        reg_GX_VRAMCNT_E = 0x81;
        break;
    case 96:
        reg_GX_VRAMCNT_G = 0x89;
    case 32:
        reg_GX_VRAMCNT_F = 0x81;
        break;
    case 64:
        reg_GX_VRAMCNT_G = 0x81;
        break;
    default:
        break;
    }
    func_020029f8(data_021521a4.lcdc);
}

/* Assign main OBJ banks, returning the old selection to LCDC.
 * Evidence: pret/pokediamond arm9/lib/NitroSDK/src/GX_vramcnt.c, GX_SetBankForOBJ. */
void func_02002d40(s32 obj){
    data_021521a4.lcdc = (u16)(~obj & (data_021521a4.lcdc | data_021521a4.obj));
    data_021521a4.obj = (u16)obj;
    switch (obj)
    {
    case 3:
        reg_GX_VRAMCNT_B = 0x8A;
    case 1:
        reg_GX_VRAMCNT_A = 0x82;
    case 0:
        break;
    case 2:
        reg_GX_VRAMCNT_B = 0x82;
        break;
    case 112:
        reg_GX_VRAMCNT_G = 0x9A;
    case 48:
        reg_GX_VRAMCNT_F = 0x92;
    case 16:
        reg_GX_VRAMCNT_E = 0x82;
        break;
    case 80:
        reg_GX_VRAMCNT_G = 0x92;
        reg_GX_VRAMCNT_E = 0x82;
        break;
    case 96:
        reg_GX_VRAMCNT_G = 0x8A;
    case 32:
        reg_GX_VRAMCNT_F = 0x82;
        break;
    case 64:
        reg_GX_VRAMCNT_G = 0x82;
        break;
    default:
        break;
    }
    func_020029f8(data_021521a4.lcdc);
}

/* Assign main BG extended palette banks; zero disables the palette.
 * Evidence: pret/pokediamond arm9/lib/NitroSDK/src/GX_vramcnt.c, GX_SetBankForBGExtPltt. */
void func_02002e90(s32 bgextpltt){
    data_021521a4.lcdc = (u16)(~bgextpltt & (data_021521a4.lcdc | data_021521a4.bgExtPltt));
    data_021521a4.bgExtPltt = (u16)bgextpltt;
    switch (bgextpltt)
    {
    case 0x10:
        reg_GX_DISPCNT |= 0x40000000;
        reg_GX_VRAMCNT_E = 0x84;
        break;
    case 0x40:
        reg_GX_DISPCNT |= 0x40000000;
        reg_GX_VRAMCNT_G = 0x8C;
        break;
    case 0x60:
        reg_GX_VRAMCNT_G = 0x8C;
    case 0x20:
        reg_GX_VRAMCNT_F = 0x84;
        reg_GX_DISPCNT |= 0x40000000;
        break;
    case 0:
        reg_GX_DISPCNT &= ~0x40000000;
        break;
    }
    func_020029f8(data_021521a4.lcdc);
}

/* Assign texture banks and enable texturing exactly when the mask is nonzero.
 * Evidence: pret/pokediamond arm9/lib/NitroSDK/src/GX_vramcnt.c, GX_SetBankForTex. */
void func_0200303c(s32 tex){
    data_021521a4.lcdc = (u16)(~tex & (data_021521a4.lcdc | data_021521a4.tex));
    data_021521a4.tex = (u16)tex;
    if (tex == 0)
    {
        reg_G3X_DISP3DCNT &= 0x0000CFFE;
    }
    else
    {
        reg_G3X_DISP3DCNT = (u16)((reg_G3X_DISP3DCNT & ~0x3000) | 0x1);
        switch (tex)
        {
        case 5:
            reg_GX_VRAMCNT_A = 0x83;
            reg_GX_VRAMCNT_C = 0x8B;
            break;
        case 9:
            reg_GX_VRAMCNT_A = 0x83;
            reg_GX_VRAMCNT_D = 0x8B;
            break;
        case 10:
            reg_GX_VRAMCNT_B = 0x83;
            reg_GX_VRAMCNT_D = 0x8B;
            break;
        case 11:
            reg_GX_VRAMCNT_A = 0x83;
            reg_GX_VRAMCNT_B = 0x8B;
            reg_GX_VRAMCNT_D = 0x93;
            break;
        case 13:
            reg_GX_VRAMCNT_A = 0x83;
            reg_GX_VRAMCNT_C = 0x8B;
            reg_GX_VRAMCNT_D = 0x93;
            break;
        case 8:
            reg_GX_VRAMCNT_D = 0x83;
            break;
        case 12:
            reg_GX_VRAMCNT_D = 0x8B;
        case 4:
            reg_GX_VRAMCNT_C = 0x83;
            break;
        case 14:
            reg_GX_VRAMCNT_D = 0x93;
        case 6:
            reg_GX_VRAMCNT_C = 0x8B;
        case 2:
            reg_GX_VRAMCNT_B = 0x83;
            break;
        case 15:
            reg_GX_VRAMCNT_D = 0x9B;
        case 7:
            reg_GX_VRAMCNT_C = 0x93;
        case 3:
            reg_GX_VRAMCNT_B = 0x8B;
        case 1:
            reg_GX_VRAMCNT_A = 0x83;
            break;
        }
    }
    func_020029f8(data_021521a4.lcdc);
}

/* Assign texture palette banks, returning the old selection to LCDC.
 * Evidence: pret/pokediamond arm9/lib/NitroSDK/src/GX_vramcnt.c, GX_SetBankForTexPltt. */
void func_02003214(s32 texpltt){
    data_021521a4.lcdc = (u16)(~texpltt & (data_021521a4.lcdc | data_021521a4.texPltt));
    data_021521a4.texPltt = (u16)texpltt;
    switch (texpltt)
    {
    case 0:
        break;
    case 96:
        reg_GX_VRAMCNT_G = 0x8B;
    case 32:
        reg_GX_VRAMCNT_F = 0x83;
        break;
    case 64:
        reg_GX_VRAMCNT_G = 0x83;
        break;
    case 112:
        reg_GX_VRAMCNT_G = 0x9B;
    case 48:
        reg_GX_VRAMCNT_F = 0x93;
    case 16:
        reg_GX_VRAMCNT_E = 0x83;
        break;
    }
    func_020029f8(data_021521a4.lcdc);
}
