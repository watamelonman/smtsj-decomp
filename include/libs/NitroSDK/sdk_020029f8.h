#ifndef SDK_020029F8_H
#define SDK_020029F8_H

#include "types.h"

/* Map selected VRAM banks A-I to LCDC; mask uses bits 0-8. */
void func_020029f8(u32 mask);

/* Assign main OBJ extended palette banks; zero disables the palette. */
void func_02002f90(s32 objextpltt);

/* Add the selected banks to the LCDC mask without replacing other banks. */
void func_020032fc(s32 lcdc);

/* Assign sub OBJ banks, returning the previous selection to LCDC. */
void func_020033c4(s32 subobj);

/* Assign sub BG extended palette bank H; zero disables the palette. */
void func_02003434(s32 subbgextpltt);

/* Assign sub OBJ extended palette bank I; zero disables the palette. */
void func_020034b4(s32 subobjextpltt);

/* Reset a caller-selected bank-state slot, map its banks to LCDC and return its old mask. */
u32 func_02003534(u16 *ptr);

/* Assign main BG banks, returning the old selection to LCDC. Bank masks must be supported by this engine. */
void func_02002ab0(s32 bg);

/* Assign main OBJ banks, returning the old selection to LCDC. Bank masks must be supported by this engine. */
void func_02002d40(s32 obj);

/* Assign main BG extended palette banks; zero disables the palette. Bank masks must be supported by this engine. */
void func_02002e90(s32 bgextpltt);

/* Assign texture banks and enable texturing exactly when the mask is nonzero. Bank masks must be supported by this engine. */
void func_0200303c(s32 tex);

/* Assign texture palette banks, returning the old selection to LCDC. Bank masks must be supported by this engine. */
void func_02003214(s32 texpltt);

#endif
