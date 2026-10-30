#ifndef SDK_0200D9C0_H
#define SDK_0200D9C0_H
#include "types.h"

/** Sleep callback invoked with the caller-owned argument stored beside it. */
typedef void (*PMSleepCallback)(void* arg);

/** Node in the SDK's pre/post-sleep callback lists; the SDK owns list heads, the caller
 * owns each node and must keep it alive until it is deleted. */
typedef struct PMiSleepCallbackInfo PMiSleepCallbackInfo;
struct PMiSleepCallbackInfo {
    PMSleepCallback callback;
    void* arg;
    PMiSleepCallbackInfo* next;
};

/** Take the PM command lock; returns false when another command owns it. Callers run with
 * interrupts disabled, so the state is not protected here. */
s32 func_0200d9c0(void);
/** Store a PM command result through the caller's optional output pointer. */
void func_0200dacc(u32 result, u32* arg);
/** Read the LCD power bit from the GX power-control register (1 on, 0 off). */
s32 func_0200e678(void);
/** Push a node onto the head of a callback list; a null list head is ignored. */
void func_0200e694(PMiSleepCallbackInfo** listp, PMiSleepCallbackInfo* info);
/** Register a pre-sleep callback at the front of the pre-sleep list. */
void func_0200e774(PMiSleepCallbackInfo* info);
/** Register a post-sleep callback at the end of the post-sleep list. */
void func_0200e78c(PMiSleepCallbackInfo* info);
/** Remove a callback from the pre-sleep list. */
void func_0200e7a4(PMiSleepCallbackInfo* info);
/** Remove a callback from the post-sleep list. */
void func_0200e7bc(PMiSleepCallbackInfo* info);
/** Unlock the PM command and invoke its optional callback after clearing it. */
void func_0200dad8(u32 result);
/** Send a synchronous LED request; return the send error or completed result. */
u32 func_0200deac(s32 status);
/** Send a synchronous backlight request for the specified LCD target. */
u32 func_0200df68(s32 target, s32 sw);
/** Retry power-off, disable interrupts and halt permanently after acceptance. */
void func_0200e03c(void);
/** Change the amplifier only while LCD power is on; otherwise return success. */
u32 func_0200e078(s32 status);
/** Retry a PM FIFO word until accepted; this call can block indefinitely. */
void func_0200e108(u32 data);
/** Normalize the LCD switch to 0/1 and request a synchronous power change. */
s32 func_0200e658(s32 sw);
/** Run caller-owned sleep nodes in order; callbacks must preserve traversal. */
void func_0200e74c(PMiSleepCallbackInfo* listp);
/** Wait for PM completion, servicing FIFO callbacks from IRQ mode. */
void func_0200d9e0(void);
/** Wait for PM completion, polling FIFO when CPSR/IME blocks IRQ delivery. */
void func_0200da20(void);
/** Wait for PM completion, polling when IRQ delivery is blocked or in IRQ mode. */
void func_0200da70(void);
/** Send a command and wait; work remains borrowed until completion. */
u32 func_0200de04(u16 command, u16 data, void* work);
/** Prepare and send power-off utility 14; callback argument stays caller-owned. */
u32 func_0200df9c(void (*callback)(u32, u32*), u32* arg);
/** Wait for a power-off command and return its completed result or send error. */
u32 func_0200dff0(void);
/** Append a caller-owned node; it must stay alive until unlinked. */
void func_0200e6a8(PMiSleepCallbackInfo** listp, PMiSleepCallbackInfo* info);
/** Unlink a caller-owned node under interrupt protection. */
void func_0200e6f4(PMiSleepCallbackInfo** listp, PMiSleepCallbackInfo* info);
/** Initialize PM FIFO registration once and snapshot the VBlank count. */
void func_0200db08(void);
/** Decode a PM FIFO result; tag is supplied by the FIFO dispatcher. */
void func_0200dba0(u32 tag, u32 data, s32 error);
/** Synchronize and request sleep with the low trigger byte and key mask. */
u32 func_0200dcf4(u32 trigger, u32 keys);
/** Submit a PM command; work and callback argument outlive completion. */
u32 func_0200dd80(u32 command, u32 data, void* work, void (*callback)(u32, u32*), u32* arg);
/** Submit LED status 1..3; other statuses return invalid-command. */
u32 func_0200de48(s32 status, void (*callback)(u32, u32*), u32* arg);
/** Submit backlight switch 0/1 for top/bottom/both target 0/1/2. */
u32 func_0200dee0(s32 target, s32 sw, void (*callback)(u32, u32*), u32* arg);
/** Read optional top/bottom backlight outputs only on command success. */
u32 func_0200e0a8(s32* top, s32* bottom);
/** Prepare LCD power for shutdown; retries until providers accept changes. */
void func_0200e7d4(void);
/** Send borrowed FIFO words, retrying until their callback reports success. */
void func_0200dc34(const u32* words, u32 count);
/** Change LCD power with frame-delay policy and optional synchronous LED update. */
s32 func_0200e440(s32 sw, s32 led, s32 skip, s32 sync);
/** Preserve displays around sleep; trigger and key masks follow the PM protocol. */
void func_0200e134(u32 trigger, u32 logic, u32 keyPattern);
#endif
