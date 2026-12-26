#ifndef GUARD_LIBS_NITROSDK_SDK_020519E8_H
#define GUARD_LIBS_NITROSDK_SDK_020519E8_H

#include "types.h"

/* Opaque SDK context whose +0x48 member func_020519e8 returns. The layout is
 * private to libs/NitroSDK/sdk_020519e8.c; callers only hold the pointer. */
typedef struct Unk0519e8Context Unk0519e8Context;

/* Borrowed pointer at +0x48 of the context; see the implementation comment
 * for the caller evidence (the result is released through func_02053000). */
void *func_020519e8(Unk0519e8Context *context);

/* Forwards (context, path) to the SDK path helper func_0200bc70. Returns its
 * success flag. */
int func_020519f0(void *context, const char *path);

/* Releases the supplied block through the SDK helper func_0200c754. Returns
 * its success flag (always 1 in the current implementation). */
int func_02051b0c(void *block);

/* Returns the global FS handle at data_0215f03c + 0x24, or zero when the FS
 * subsystem has not installed one. Callers only test it (they never
 * dereference it), so it is typed as a 32-bit handle. */
u32 func_02051ba4(void);

/* Returns the status word at data_021437dc (callers compare it with 0 or 1). */
u32 func_020523a8(void);

/* Overwrites the global FS byte flag at data_0215f03c + 0x44. */
void func_020524f0(u8 value);

/* Reads the global FS byte flag at data_0215f03c + 0x44. */
u8 func_02052500(void);

/* Reads the signed byte at data_0215f48c + 0x0c. */
s8 func_02052624(void);

/* Boolean snapshot of the provider-owned byte at global +0x34. */
int func_02051bb4(void);
/* Stores the conversion input at global +0x40 and runs the converter. */
void func_02052510(u32 value);
/* Stores the conversion input at global +0x40 and raises the byte latch. */
void func_02052528(u32 value);
/* Borrows shared state through the provider with delay=0 and step=3. */
void func_0205257c(u32 mode);
/* Borrows shared state through the alternate provider with delay=0, step=3. */
void func_020525cc(u32 mode);
/* Forwards operation, mode and byte value with delay=0 and step=3. */
void func_02052634(u32 operation, u32 mode, u8 value);
/* Returns a snapshot of the provider-owned word at block +4. */
u32 func_02052728(void);
/* Applies signed half-brightness, rounded toward zero, to main-engine plane 1. */
void func_02052b2c(void);

/* Runs ordered teardown; zero mode also runs the final provider. */
void func_02051d4c(u32 mode);
/* Zero mode disables display planes before the ordered provider calls. */
void func_02051eb4(u32 mode);
/* Snapshots SDK ticks and invokes the frame providers in their required order. */
void func_02052158(void);
/* Resets shared operation state, with default step three. */
void func_02052544(void);
/* Starts operation one while idle, borrowing the provider-owned block. */
void func_02052590(u32 mode, u8 delay, u8 step);
/* Starts operation two while idle and byte +13 is one. */
void func_020525e0(u32 mode, u8 delay, u8 step);
/* Applies the selected brightness operation while byte +13 is nonzero. */
void func_020528a8(void);
/* Applies negated signed half-brightness, rounded toward zero, to plane one. */
void func_02052afc(void);

/* Initializes the embedded file and clears caller-owned progress words. */
void func_020519fc(Unk0519e8Context *context);
/* Selects a display provider using engine and the borrowed global handle. */
void func_02051d88(u32 engine, u32 value);
/* Resets provider-owned state using the original access widths and call order. */
void func_02051bd0(void);
/* Converts the shared packed color to RGB555 for the display provider. */
void func_02052494(void);
/* Draws a full-screen rectangle while intensity is nonzero; context is unused. */
void func_02052970(void *context);
/* Draws the alternate rectangle while intensity is nonzero; context is unused. */
void func_02052a90(void *context);
/* Borrows context for mode dispatch, clearing negative completion latches. */
void func_02052828(void *context);
/* Advances a signed value in [lower, upper); returns one on crossing. Mode one
 * selects the opposite edge, two carries overflow, other modes clamp. */
int func_02051b18(s32 *value, s32 step, s32 lower, s32 upper, u32 mode);

/* Steps intensity up (operation 1, to 32) or down (2, to 0); returns one once saturated. */
int func_020528e4(u32 operation);
/* Draws a rectangle of height 7*intensity from the top (null context) or bottom edge. */
void func_020529dc(void *context);
/* Reconfigures VRAM, capture and BG control for the alternate display setup. */
void func_020520a0(void);
/* Advances the context's file-load state machine; returns zero once loading is done. */
int func_02051a44(Unk0519e8Context *context, s32 size);
/* Fills and uploads the sub-engine OAM with a 4x3 grid of 64x64 bitmap objects. */
void func_02051ef0(void);
/* Starts an intensity operation and applies the selected brightness mode at once. */
void func_0205264c(u32 operation, u32 mode, u8 value, u8 delay, u8 step);
/* Selects display mode 0..3, applying the named VRAM resource for modes 0-2. */
void func_02051dd0(u32 mode, const char *name);
/* Consumes a pending display switch when GX is idle and advances frame state. */
void func_020523b8(void);
/* Resets display/3D state and reinitializes providers; zero mode also resets displays. */
void func_02051c2c(u32 mode);
/* Configures the alternate display setup (POWCNT bit 15, capture, sub BG2). */
void func_02051fb8(void);
/* Per-frame display update: counters, brightness, 3D buffer swap and tick delta. */
void func_02052198(void);
/* Advances the active brightness operation by one frame. */
void func_02052738(void);

#endif
