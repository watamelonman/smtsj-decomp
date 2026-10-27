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

