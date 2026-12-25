#include "libs/NitroSDK/sdk_0205c3fc.h"

/** Stores the second argument at +0x30 and the third at +0; work must be writable. */
void func_0205c3fc(Unk05c3fc_Work *work, u32 unk_30, u32 unk_00)
{
    work->unk_30 = unk_30;
    work->unk_00 = unk_00;
}

/** Stores the value at +0x0c and tail-calls func_0205c41c with zero. */
void func_0205c408(Unk05c3fc_Work *work, u32 value)
{
    work->unk_0c = value;
    func_0205c41c(work, 0);
}

/** Stores two into the work word at +0x34. */
void func_0205c6e0(Unk05c3fc_Work *work)
{
    work->unk_34 = 2;
}

/** Stores zero into the work word at +0x34. */
void func_0205c6ec(Unk05c3fc_Work *work)
{
    work->unk_34 = 0;
}

/** Stores one into the work word at +0x34. */
void func_0205c6f8(Unk05c3fc_Work *work)
{
    work->unk_34 = 1;
}

/** The original computes the previous 40-byte record (index * 40 - 36) and reads its +4 field. */
u32 func_0205ca88(Unk05c3fc_Work *work)
{
    return *(u32 *)((u8 *)work->unk_08 + work->unk_04->unk_08 * sizeof(Unk05c3fc_Entry) - 36);
}

/** Reads the work word stored at +0x3c. */
u32 func_0205caa0(Unk05c3fc_Work *work)
{
    return work->unk_3c;
}

/** Calls func_0205c408 with the value, then func_0205c6e0; preserves work across both calls. */
void func_0205caa8(Unk05c3fc_Work *work, u32 value)
{
    func_0205c408(work, value);
    func_0205c6e0(work);
}
