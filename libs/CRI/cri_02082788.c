#include "types.h"

/** Callback pair used by the CRI logging bridge: the dispatcher at 020827d8
 * calls `callback(argument, value, flags)` once a callback has been installed.
 * See DEC-047. */
typedef struct Unk02082788Callback {
    u32 unk_000;
    void (*callback)(u32 context, u32 value, u32 flags);
    u32 argument;
} Unk02082788Callback;

/** Registered target whose first word is the callback run by func_02082f08. */
typedef struct Unk02082788Target {
    void (*callback)(void);
} Unk02082788Target;

/** Sixteen-byte registry slot: `object` names the target and `name` is the
 * lookup key compared by func_0208291c. */
typedef struct Unk02082788Slot {
    Unk02082788Target *object;
    char name[12];
} Unk02082788Slot;

extern Unk02082788Callback data_0217434c;
extern u32 data_02174354;
extern Unk02082788Slot data_02174358[32];
extern char data_021746d4[];

extern void func_0207c1e0(const char *message);
extern void *func_0208291c(const char *name);

/** Invoke the installed CRI callback with its stored context plus the two
 * forwarded words. The literal at 020827f8 selects data_0217434c; a null
 * callback is ignored and no values are retained. */
void func_020827d8(void *unused, u32 value, u32 flags)
{
    if (data_0217434c.callback != 0)
        data_0217434c.callback(data_0217434c.argument, value, flags);
}

/** Forward an opaque value through the callback dispatcher with the state
 * word at data_02174354. The literal at 02082810 selects func_020827d8. */
void func_020827fc(u32 value)
{
    func_020827d8(&data_02174354, value, 0);
}

/** Return the address of the provider name buffer at 021746d4 (literal at
 * 02082a80). No copy is made; the caller borrows the buffer. */
char *func_02082a78(void)
{
    return data_021746d4;
}

/** Clear the two leading words of a caller-owned record. The store order
 * follows the STR pair at 02082c88..02082c8c. */
void func_02082c84(u32 *record)
{
    record[1] = 0;
    record[0] = 0;
}

/** Run every registered object's first-word callback, in slot order. The
 * registry pointer comes from the literal at 02082f3c. Null objects and null
 * callbacks are skipped; the callbacks take no arguments. */
void func_02082f08(void)
{
    int i;
    for (i = 0; i < 32; i++) {
        Unk02082788Target *object = data_02174358[i].object;
        if (object != 0 && object->callback != 0)
            object->callback();
    }
}

/** Install or remove the global callback pair at data_0217434c. A null
 * callback clears both the callback and its argument; the literal at
 * 020830cc selects the pair. */
void func_020830a8(void (*callback)(u32 context, u32 value, u32 flags), u32 argument)
{
    if (callback != 0) {
        data_0217434c.callback = callback;
        data_0217434c.argument = argument;
    } else {
        data_0217434c.callback = 0;
        data_0217434c.argument = 0;
    }
}

/** Look up a registered object by name and invoke its +0x60 hook with the raw
 * command literal 100 and zeroed side arguments. The argument order follows the
 * `mov r1, #100` at 020830f0; no symbol or name evidence identifies the command,
 * so it stays a literal. Returns zero when the object or hook is absent;
 * otherwise the hook's result is returned unchanged. */
u32 func_020830d0(const char *name)
{
    void *object = func_0208291c(name);
    u32 (*hook)(u32 command, u32 value, u32 arg2, u32 arg3);
    if (object == 0)
        return 0;
    hook = *(u32 (**)(u32, u32, u32, u32))((u8 *)object + 0x60);
    if (hook == 0)
        return 0;
    return hook(0, 100, 0, 0);
}

/** Adapt the three-word callback used by the 020830a8 registration to the
 * provider's one-argument report routine: the second word carries the message
 * and the context/flags words are ignored (literal at 020831c4 selects
 * func_0207c1e0). */
void func_020831b8(void *unused, const char *message, u32 flags)
{
    func_0207c1e0(message);
}
