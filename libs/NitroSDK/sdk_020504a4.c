#include "types.h"

/* Borrowed provider state: only the halfword and pointer at +0/+4 are read.
 * No helper in this partial unit acquires ownership of the backing buffers. */
typedef struct Unk020504a4Buffer {
    u8 pad_00[28];
    void *unk_1c;
} Unk020504a4Buffer;

typedef struct Unk020504a4State {
    u16 unk_00;
    u16 pad_02;
    Unk020504a4Buffer *unk_04;
} Unk020504a4State;

extern Unk020504a4State data_0215f010;
extern u32 data_021437c0[6];
extern int func_0200fbdc(void);
extern int func_020504a4(void);
extern u32 func_020505f4(void);
extern void func_02008848(void *destination, int value, u32 size);
extern int func_02050afc(void);
extern int func_02050c40(u32 index, int mode);
int func_0205135c(void);

/* Tests membership in the six-word table at 021437c0: CMP and early BX at
 * 020504f4..02050500. The input and table entries are compared as raw words. */
int func_020504e8(u32 value)
{
    u32 i;
    for (i = 0; i < 6; i++) {
        if (value == data_021437c0[i]) {
            return 1;
        }
    }
    return 0;
}

/* Sums size signed bytes from caller-owned storage, as shown by LDRSB at
 * 020505bc. A zero size reads nothing; the sum wraps in 32 bits. */
u32 func_020505ac(const s8 *bytes, u32 size)
{
    u32 sum = 0;
    u32 i;
    for (i = 0; i < size; i++) {
        sum += bytes[i];
    }
    return sum;
}

/* Normalizes the unsigned halfword at state +0 to a boolean (LDRH/CMP at
 * 020505dc..020505e0); shared state remains provider-owned. */
int func_020505d8(void)
{
    return data_0215f010.unk_00 != 0;
}

/* Clears the provider buffer at state->unk_04 +28, using the byte count
 * returned by 020505f4. Evidence: ordered BL/LDR/BL at 020506b0..020506c8.
 * The provider must have supplied a valid state and writable buffer. */
void func_020506ac(void)
{
    u32 size = func_020505f4();
    func_02008848(data_0215f010.unk_04->unk_1c, 0, size);
}

/* Returns 2 when provider 0200fbdc reports zero, otherwise forwards the
 * result of 020504a4 (conditional return at 02050aec..02050af0). */
int func_02050ae0(void)
{
    if (!func_0200fbdc()) {
        return 2;
    }
    return func_020504a4();
}

/* Tests the borrowed pointer at state +4 without dereferencing it: LDR/CMP
 * at 02051360..02051364. No ownership or lifetime change occurs. */
int func_0205135c(void)
{
    return data_0215f010.unk_04 != 0;
}

/* Requires the state pointer before forwarding to 02050afc; the original
 * conditional return at 0205104c yields status 8 when absent. */
int func_02051040(void)
{
    if (!func_0205135c()) {
        return 8;
    }
    return func_02050afc();
}

/* Forwards an index with mode zero only when the state pointer exists;
 * 02051100..02051114 establishes the status-8 guard and constant mode. */
int func_020510f4(u32 index)
{
    if (!func_0205135c()) {
        return 8;
    }
    return func_02050c40(index, 0);
}

