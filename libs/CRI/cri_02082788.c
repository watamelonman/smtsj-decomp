#include "types.h"

/** Callback pair used by the CRI logging bridge: the dispatcher at 020827d8
 * calls `callback(argument, value, flags)` once a callback has been installed.
 * See DEC-047. */
typedef struct Unk02082788Callback {
    u32 unk_000;
    void (*callback)(u32 context, u32 value, u32 flags);
    u32 argument;
} Unk02082788Callback;

/** Registered CRI object; the registry at data_02174358 borrows pointers to
 * these. The field offsets come from the loads in this unit: +0x00 in
 * func_02082f08, +0x14 in func_02082db0 and +0x60 in
 * func_020830d0/func_0208316c. The two hooks take different argument lists
 * because the original call sites pass different registers. */
typedef struct Unk02082788Object {
    void (*callback)(void);                 /* +0x00 */
    void (*setup)(void (*report)(void *, u32, u32), u32 context); /* +0x04 */
    u32 (*unk_08)(const char *path);
    u32 unk_0c;
    u32 (*unk_10)(const char *path, u32 arg1, u32 arg2);
    void (*release)(u32 argument);          /* +0x14 */
    u32 (*unk_18)(u32 argument, u32 arg1, u32 arg2);
    u32 (*unk_1c)(u32 argument);
    u32 (*unk_20)(u32 argument, u32 arg1, u32 arg2);
    u8 unk_24[8];
    u32 (*unk_2c)(u32 argument);
    u8 unk_30[0x30];
    u32 (*command)(u32 argument, u32 operation, u32 arg2, u32 arg3); /* +0x60 */
} Unk02082788Object;

/** Handle passed to func_02082db0/func_0208316c: the object pointer and the
 * argument forwarded to the object's hooks. `argument` is the second word
 * loaded at 02082dd8/020831a0. */
typedef struct Unk02082788Handle {
    Unk02082788Object *object;
    u32 argument;
} Unk02082788Handle;

/** Sixteen-byte registry slot: `object` names the target and `name` is the
 * lookup key compared by func_0208291c. */
typedef struct Unk02082788Slot {
    Unk02082788Object *object;
    s8 name[12];
} Unk02082788Slot;

/** Eight-byte entry of the ten-entry table at data_02174558. A nonzero second
 * word marks the entry as occupied; func_02082c48 only tests that word and
 * returns the entry. data_021745a8 (the next symbol) is 80 bytes later, which
 * fixes the table size at ten entries. */
typedef struct Unk02082788Entry {
    u32 unk_00;
    u32 unk_04;
} Unk02082788Entry;

extern Unk02082788Callback data_0217434c;
extern u32 data_02174354;
extern Unk02082788Slot data_02174358[32];
extern Unk02082788Entry data_02174558[10];
extern char data_021746d4[];
extern u32 (*data_02173ff0)(u32 *state);

/* Message strings forwarded to the logging dispatcher. The bytes at these
 * addresses read "cvFsClose #1:handle error", "cvFsClose #2:vtb..." and
 * "cvFsIsAvailableR..." respectively. */
extern const char data_02146e10[];
extern const char data_02146e2c[];
extern const char data_02146fe4[];

extern int func_02015118(const char *text);
extern int func_020153e0(const char *first, const char *second, u32 length);
extern void func_020119a0(void *destination, const void *source, u32 length);
extern void func_020821e0(void);
extern void func_020821f0(void);
extern void func_0207c1e0(const char *message);
extern void func_020827fc(u32 value);
extern void func_02082c84(u32 *record);

/** Acquire the resource guarded by data_02173ff0. When that global holds a
 * hook (literal at 020827d4) it is called with the state pointer, which is
 * still in r0 at the `blx r1` in 020827a0, and its result is returned.
 * Otherwise the 1 store at 020827c4 is bracketed by func_020821e0/
 * func_020821f0 and the result is 1 when the old state word was not 1, else
 * 0 (the cmp/movne/moveq sequence at 020827b0..020827c0). */
u32 func_02082788(u32 *state)
{
    u32 (*hook)(u32 *state) = data_02173ff0;
    u32 result;

    if (hook != 0) {
        result = hook(state);
    } else {
        func_020821e0();
        result = *state != 1;
        *state = 1;
        func_020821f0();
    }
    return result;
}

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

/** Look up a registered object by name. The length is computed once with
 * func_02015118 (strlen) and each of the 32 slots at data_02174358 is compared
 * with func_020153e0 (strncmp) against the slot's +4 name field; the first
 * match returns the slot's object pointer, otherwise the result is null. The
 * loop and exit sequence is 02082924..02082968. */
Unk02082788Object *func_0208291c(const char *name)
{
    int length = func_02015118(name);
    u32 i;

    for (i = 0; i < 32; i++) {
        if (func_020153e0(name, (const char *)data_02174358[i].name, length) == 0)
            return data_02174358[i].object;
    }
    return 0;
}

/** Uppercase the ASCII letters of a NUL-terminated string in place. The loop
 * runs through the terminator: r1 is strlen+1 and the index is compared
 * against it with bcc (02082978..020829a8). Each byte is loaded signed
 * (ldrsb) and only the 'a'..'z' range is shifted by 32. */
void func_02082970(s8 *text)
{
    u32 count = func_02015118((const char *)text) + 1;
    u32 i;

    for (i = 0; i < count; i++) {
        int c = text[i];
        if (c >= 'a' && c <= 'z')
            text[i] = c - 'a' + 'A';
    }
}

/** Return 1 when a name of the given length is already registered in the
 * data_02174358 table and 0 when no slot matches. Unlike func_0208291c the
 * caller supplies the length in r1, so no strlen call is made (02082a2c..
 * 02082a70). */
u32 func_02082a2c(const char *name, u32 length)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (func_020153e0(name, (const char *)data_02174358[i].name, length) == 0)
            return 1;
    }
    return 0;
}

/** Return the address of the provider name buffer at 021746d4 (literal at
 * 02082a80). No copy is made; the caller borrows the buffer. */
char *func_02082a78(void)
{
    return data_021746d4;
}

/** Find the first of the ten data_02174558 entries whose +4 word is zero and
 * return it, or null when all ten are occupied. The loop keeps the table base
 * in r1 and walks with a scaled index (02082c50..02082c68), then tests the
 * final index against ten (02082c6c..02082c78). */
Unk02082788Entry *func_02082c48(void)
{
    int i;

    for (i = 0; i < 10; i++) {
        if (data_02174558[i].unk_04 == 0)
            break;
    }
    if (i == 10)
        return 0;
    return &data_02174558[i];
}

/** Clear the two leading words of a caller-owned record. The store order
 * follows the STR pair at 02082c88..02082c8c. */
void func_02082c84(u32 *record)
{
    record[1] = 0;
    record[0] = 0;
}

/** Copy the provider name buffer data_021746d4 into `dest`. The length is
 * strlen+1 (02082d7c..02082d80); an empty buffer writes just a terminator
 * (02082d88..02082d94), otherwise func_020119a0 copies the bytes. The buffer
 * base is loaded once at 02082d80 and reused for the copy at 02082da4. */
void func_02082d70(char *dest)
{
    int length = func_02015118(data_021746d4);
    s8 *name = (s8 *)data_021746d4;

    if (name[0] == 0) {
        dest[0] = 0;
        return;
    }
    func_020119a0(dest, name, length + 1);
}

/** Release a handle. A null handle forwards the "cvFsClose #1:handle error"
 * string at data_02146e10 to the dispatcher (02082dbc..02082dc4). Otherwise
 * the object's +0x14 release hook is called with the handle argument and the
 * handle is cleared by func_02082c84; when the hook is missing the
 * "cvFsClose #2:..." string at data_02146e2c is forwarded instead
 * (02082dd0..02082df4). */
void func_02082db0(Unk02082788Handle *handle)
{
    if (handle == 0) {
        func_020827fc((u32)data_02146e10);
        return;
    }
    if (handle->object->release != 0) {
        handle->object->release(handle->argument);
        func_02082c84((u32 *)handle);
        return;
    }
    func_020827fc((u32)data_02146e2c);
}

/** Run every registered object's first-word callback, in slot order. The
 * registry pointer comes from the literal at 02082f3c. Null objects and null
 * callbacks are skipped; the callbacks take no arguments. */
void func_02082f08(void)
{
    int i;
    for (i = 0; i < 32; i++) {
        Unk02082788Object *object = data_02174358[i].object;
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

/** Command a handle's object. A null handle forwards the
 * "cvFsIsAvailableR..." string at data_02146fe4 and returns 0
 * (02083178..02083184). A missing +0x60 hook returns 1 (02083190..02083198);
 * otherwise the hook is called with the handle argument, the literal 400 from
 * `mov r1, #400` at 020831a8, and two zero words, and its result returned. */
u32 func_0208316c(Unk02082788Handle *handle)
{
    if (handle == 0) {
        func_020827fc((u32)data_02146fe4);
        return 0;
    }
    if (handle->object->command == 0)
        return 1;
    return handle->object->command(handle->argument, 400, 0, 0);
}

/** Adapt the three-word callback used by the 020830a8 registration to the
 * provider's one-argument report routine: the second word carries the message
 * and the context/flags words are ignored (literal at 020831c4 selects
 * func_0207c1e0). */
void func_020831b8(void *unused, const char *message, u32 flags)
{
    func_0207c1e0(message);
}

extern const char data_02146c98[], data_02146cbc[], data_02146ce0[];
extern const char data_02146d04[], data_02146d2c[];
extern const char data_02146e44[], data_02146e60[];
extern const char data_02146e78[], data_02146e94[];
extern const char data_02146eac[], data_02146ec8[];
extern const char data_02146ee0[], data_02146efc[], data_02146fac[];
extern const char data_02146fdc[];
extern char data_021745a8[];
extern Unk02082788Object *func_02082888(char *name, Unk02082788Object *(*factory)(void));
extern char *func_0208d68c(char *destination, u32 size, const char *source);
extern s32 func_0208d6d4(char *buffer, u32 size, const char *format, ...);

/** Register the borrowed named object and install the reporting bridge through
 * its +4 hook; null inputs and registration failure report distinct messages. */
void func_02082818(char *name, Unk02082788Object *(*factory)(void), u32 context)
{
    Unk02082788Object *object;
    if (name == 0) {
        func_020827fc((u32)data_02146c98);
        return;
    }
    if (factory == 0) {
        func_020827fc((u32)data_02146cbc);
        return;
    }
    object = func_02082888(name, factory);
    if (object == 0) {
        func_020827fc((u32)data_02146ce0);
        return;
    }
    if (object->setup != 0)
        object->setup(func_020827d8, 0);
}

/** Select a registered provider name after uppercasing the caller-owned string.
 * Empty input clears the default; only an existing registry key is copied. */
void func_020829b0(char *name)
{
    int length;
    if (name == 0) {
        func_020827fc((u32)data_02146d04);
        return;
    }
    length = func_02015118(name);
    if (length == 0) {
        data_021746d4[0] = 0;
        return;
    }
    func_02082970((s8 *)name);
    if (func_02082a2c(name, length) == 1)
        func_020119a0(data_021746d4, name, length + 1);
    else
        func_020827fc((u32)data_02146d2c);
}

/** Forward the handle argument through the +0x1c hook; missing handles or
 * hooks report their own diagnostic and return zero. Storage stays borrowed. */
u32 func_02082e00(Unk02082788Handle *handle)
{
    u32 result;
    if (handle == 0) {
        func_020827fc((u32)data_02146e44);
        return 0;
    }
    if (handle->object->unk_1c != 0)
        result = handle->object->unk_1c(handle->argument);
    else {
        result = 0;
        func_020827fc((u32)data_02146e60);
    }
    return result;
}

/** Forward two opaque words through the borrowed object's +0x18 hook;
 * either missing handle or missing hook reports an error and returns zero. */
u32 func_02082e58(Unk02082788Handle *handle, u32 arg1, u32 arg2)
{
    u32 result;
    if (handle == 0) {
        func_020827fc((u32)data_02146e78);
        return 0;
    }
    if (handle->object->unk_18 != 0)
        result = handle->object->unk_18(handle->argument, arg1, arg2);
    else {
        result = 0;
        func_020827fc((u32)data_02146e94);
    }
    return result;
}

/** Forward two opaque words through the borrowed object's +0x20 hook;
 * error paths report distinct messages and return zero. */
u32 func_02082eb0(Unk02082788Handle *handle, u32 arg1, u32 arg2)
{
    u32 result;
    if (handle == 0) {
        func_020827fc((u32)data_02146eac);
        return 0;
    }
    if (handle->object->unk_20 != 0)
        result = handle->object->unk_20(handle->argument, arg1, arg2);
    else {
        result = 0;
        func_020827fc((u32)data_02146ec8);
    }
    return result;
}

/** Query the borrowed object's +0x2c hook. Missing handles or hooks report
 * their diagnostic and preserve the original default result of three. */
u32 func_02082f40(Unk02082788Handle *handle)
{
    u32 result = 3;
    if (handle == 0) {
        func_020827fc((u32)data_02146ee0);
        return result;
    }
    if (handle->object->unk_2c != 0)
        result = handle->object->unk_2c(handle->argument);
    else
        func_020827fc((u32)data_02146efc);
    return result;
}

/** Dispatch command 300 through the borrowed handle's +0x60 hook. The
 * instruction-defined defaults are -1 for null and 0x7fffffff without a hook. */
u32 func_02083054(Unk02082788Handle *handle)
{
    u32 result;
    if (handle == 0) {
        func_020827fc((u32)data_02146fac);
        return -1;
    }
    result = 0x7fffffff;
    if (handle->object->command != 0)
        result = handle->object->command(handle->argument, 300, 0, 0);
    return result;
}

/** Prefix the caller-owned path only when command 100 returns one. A null
 * name borrows the default name; both provider calls use the original 297 bound. */
void func_02083108(const char *name, char *path)
{
    if (name == 0)
        name = func_02082a78();
    if (func_020830d0(name) != 1)
        return;
    func_0208d68c(data_021745a8, 297, path);
    func_0208d6d4(path, 297, data_02146fdc, name, data_021745a8);
}

extern const char data_02146d54[], data_02146d74[], data_02146d94[];
extern const char data_02146db8[], data_02146dd8[], data_02146df0[];
extern const char data_02146f18[], data_02146f40[], data_02146f68[], data_02146f8c[];
extern const char data_02147024[];
extern char data_02147054[], data_02147058[];
extern char data_02147060[];
extern volatile u32 data_021746e0;
extern void func_02083a84(void);
extern Unk02082788Object *func_02085464(void), *func_02083a78(void);

/** Register a factory's borrowed object in the first unused name slot.
 * The BLX at 02082898 establishes the factory contract; names are uppercased. */
Unk02082788Object *func_02082888(char *name, Unk02082788Object *(*factory)(void))
{
    int i;
    Unk02082788Object *object;
    func_02082970((s8 *)name);
    object = factory();
    if (func_0208291c(name) != 0)
        return object;
    for (i = 0; i < 32; i++) {
        if (data_02174358[i].name[0] == 0)
            break;
    }
    if (i == 32)
        return 0;
    data_02174358[i].object = object;
    func_020119a0(data_02174358[i].name, name, func_02015118(name) + 1);
    return object;
}

/** Resolve a provider using the default name when necessary, then preserve
 * the fallback path in the caller's buffer with the observed 297-byte bound. */
Unk02082788Object *func_02082a84(char *name, char *path, char *saved)
{
    Unk02082788Object *object;
    if (((s8 *)name)[0] == 0) {
        func_02082d70(name);
        if (((s8 *)name)[0] == 0)
            return 0;
    }
    func_02083108(name, path);
    object = func_0208291c(name);
    if (object == 0) {
        func_02082d70(name);
        object = func_0208291c(name);
        if (object == 0)
            return 0;
        func_0208d68c(path, 297, saved);
    }
    return object;
}

/** Split a borrowed path at its colon, uppercasing the provider prefix.
 * A one-character prefix stays part of the path; each scan stops at 297. */
void func_02082c94(char *name, char *path, const s8 *source)
{
    int i, j;
    if (source == 0)
        return;
    for (i = 0; i < 297; i++) {
        int c = source[i];
        if (c == ':' || c == 0)
            break;
        name[i] = c;
    }
    if (source[i] == 0) {
        name[i] = 0;
        func_020119a0(path, name, func_02015118(name) + 1);
        name[0] = 0;
        return;
    }
    name[i] = 0;
    i++;
    if (i == 2) {
        i = 0;
        name[0] = 0;
    }
    for (j = i; j < 297; j++) {
        int c = source[j];
        if (c == 0)
            break;
        path[j - i] = c;
    }
    path[j - i] = 0;
    func_02082970((s8 *)name);
}

/** Open through the provider's +0x10 hook into a free borrowed handle slot.
 * Diagnostic strings at 02146d54..02146df0 establish the cvFsOpen errors. */
Unk02082788Handle *func_02082b08(const char *source, u32 arg1, u32 arg2)
{
    char name[298], path[298];
    Unk02082788Handle *handle;
    if (source == 0) {
        func_020827fc((u32)data_02146d54);
        return 0;
    }
    func_02082c94(name, path, (const s8 *)source);
    if (((s8 *)path)[0] == 0) {
        func_020827fc((u32)data_02146d74);
        return 0;
    }
    handle = (Unk02082788Handle *)func_02082c48();
    if (handle == 0) {
        func_020827fc((u32)data_02146d94);
        return 0;
    }
    handle->object = func_02082a84(name, path, (char *)source);
    if (handle->object == 0) {
        func_02082c84((u32 *)handle);
        func_020827fc((u32)data_02146db8);
        return 0;
    }
    if (handle->object->unk_10 != 0)
        handle->argument = handle->object->unk_10(path, arg1, arg2);
    else {
        func_02082c84((u32 *)handle);
        func_020827fc((u32)data_02146dd8);
        return 0;
    }
    if (handle->argument != 0)
        return handle;
    func_02082c84((u32 *)handle);
    func_020827fc((u32)data_02146df0);
    return 0;
}

/** Query a provider's +8 hook with a resolved path. Missing providers report
 * an error and continue as in 02083010; the reporter may terminate execution. */
u32 func_02082f98(const char *source)
{
    char name[297], path[297];
    Unk02082788Object *object;
    if (source == 0) {
        func_020827fc((u32)data_02146f18);
        return 0;
    }
    func_02082c94(name, path, (const s8 *)source);
    if (((s8 *)path)[0] == 0) {
        func_020827fc((u32)data_02146f40);
        return 0;
    }
    object = func_02082a84(name, path, (char *)source);
    if (object == 0)
        func_020827fc((u32)data_02146f68);
    if (object->unk_08 != 0)
        return object->unk_08(path);
    func_020827fc((u32)data_02146f8c);
    return 0;
}

/** Initialize the MFS/NITRO providers once. The repeated-call diagnostic
 * says ADXNITRO_SetupFs; the registration strings identify both providers. */
void func_020831c8(void)
{
    /* The unrelocated literal at 02083238 reads the version-string pointer
     * table at 0212ec74 even though the result is unused. See DEC-048. */
    const char *version = *(const char * volatile *)0x0212ec74;
    if (data_021746e0 == 1) {
        func_0207c1e0(data_02147024);
        return;
    }
    func_02083a84();
    func_020830a8((void (*)(u32, u32, u32))func_020831b8, 0);
    func_02082818(data_02147054, func_02085464, 0);
    func_02082818(data_02147058, func_02083a78, 0);
    func_020829b0(data_02147060);
    data_021746e0 = 1;
}
