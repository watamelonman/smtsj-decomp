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
#endif
