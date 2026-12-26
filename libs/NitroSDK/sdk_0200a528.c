/*
 * NitroSDK file-transfer helpers.
 *
 * The symbols in this translation unit are still the neutral names from
 * config/arm9/symbols.txt. The behaviour below is reconstructed from the
 * delinked instructions and from the existing callers.
 */
#include "types.h"

/* Copy helper already used across the repository (memset-like for MSL and
 * referenced as the SDK copy routine by sdk_020585a8.c). Argument order is
 * the one used by include/game/unit_020a163c.h: source, destination, size. */
extern void func_02008904(const void *source, void *destination, u32 size);

/* Bit split of the +0x1c word: func_0200c1d8 tests bit 24 and returns the
 * low 24 bits. Evidence: the `lsr #24; tst #1` and `lsl #8; lsr #8` pair in
 * the delinked body. */
typedef struct Unk0200a528Flags {
    u32 low : 24;
    u32 flag : 8;
} Unk0200a528Flags;

/* Borrowed word view of the buffers handled by the small transfer wrappers.
 * Every member is addressed by offset only; the owners retain the storage.
 * Evidence: the +0x08/+0x1c/+0x20/+0x24/+0x28/+0x2c/+0x30/+0x34/+0x38 and
 * +0x54/+0x58 members observed in the delinked bodies below. */
typedef struct Unk0200a528Work {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    union {
        u32 field_1c;
        Unk0200a528Flags flags_1c;
    } u1c;
    u32 field_20;
    u32 field_24;
    u8 *data_28;
    u32 field_2c;
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u32 field_40;
    u32 field_44;
    u32 field_48;
    u32 field_4c;
    u32 field_50;
    u32 field_54;
    u32 field_58;
} Unk0200a528Work;

/* Borrowed FSFile/FSArchive views for the 0200a5xx command helpers. The
 * layouts are the public NitroSDK FS_file.h and FS_archive.h layouts: the
 * command helpers below reproduce FSi_SeekDirDirect, FSi_ReadFileCommand,
 * FSi_WriteFileCommand, FS_InitArchive, FS_InitFile and FS_CloseFile from
 * pret/pokediamond's arm9/lib/NitroSDK FS sources. The providers still own the
 * storage; these views only expose the fields those routines touch. */
typedef struct Unk0200a528File Unk0200a528File;
typedef struct Unk0200a528Archive Unk0200a528Archive;

typedef struct Unk0200a528FileLink {
    Unk0200a528File *next;
    Unk0200a528File *prev;
} Unk0200a528FileLink;

typedef struct Unk0200a528FileId {
    Unk0200a528Archive *arc;
    u32 file_id;
} Unk0200a528FileId;

typedef struct Unk0200a528Queue {
    void *head;
    void *tail;
} Unk0200a528Queue;

struct Unk0200a528File {
    Unk0200a528FileLink link;
    Unk0200a528Archive *arc;
    u32 stat;
    u32 command;
    u32 error;
    Unk0200a528Queue queue;
    union {
        struct {
            u32 own_id;
            u32 top;
            u32 bottom;
            u32 pos;
        } file;
        struct {
            u32 pad_00;
            u32 pad_04;
            u32 pad_08;
            u32 pad_0c;
        } dir;
    } prop;
    union {
        struct {
            void *dst;
            u32 len_org;
            u32 len;
        } readfile;
        struct {
            const void *src;
            u32 len_org;
            u32 len;
        } writefile;
        struct {
            void *arc;
            u16 own_id;
            u16 index;
            u32 pos;
        } seekdir;
    } arg;
};

typedef int (*Unk0200a528ReadFunc)(Unk0200a528Archive *arc, void *dst, u32 pos, u32 len);
typedef int (*Unk0200a528WriteFunc)(Unk0200a528Archive *arc, const void *src, u32 pos, u32 len);
typedef int (*Unk0200a528TableFunc)(Unk0200a528Archive *arc, void *dst, u32 pos, u32 len);
typedef int (*Unk0200a528ProcFunc)(Unk0200a528File *file, u32 command);

struct Unk0200a528Archive {
    union {
        char ptr[4];
        u32 pack;
    } name;
    Unk0200a528Archive *next;
    Unk0200a528Archive *prev;
    Unk0200a528Queue sync_q;
    Unk0200a528Queue stat_q;
    u32 flag;
    Unk0200a528FileLink list;
    u32 base;
    u32 fat;
    u32 fat_size;
    u32 fnt;
    u32 fnt_size;
    u32 fat_bak;
    u32 fnt_bak;
    void *load_mem;
    Unk0200a528ReadFunc read_func;
    Unk0200a528WriteFunc write_func;
    Unk0200a528TableFunc table_func;
    Unk0200a528ProcFunc proc;
    u32 proc_flag;
};

/* Two-word identifier source passed to func_0200c230. Only the +0x18 word is
 * read; the surrounding storage belongs to the caller. */
typedef struct Unk0200a528PairSource {
    u8 pad_00[0x18];
    u32 value_18;
} Unk0200a528PairSource;

/* Same-unit providers still supplied by the delink. */
extern void func_0200b9dc(Unk0200a528Work *work, u32 mode);
extern void func_0200c070(u32 mode);
extern u32 func_02010534(void);
extern int func_0200b898(Unk0200a528Work *work, void *buffer, u32 size);
extern int func_0200a69c(Unk0200a528File *file, u32 mode);
extern int func_0200b564(Unk0200a528File *file, u32 mode);
extern void func_02008848(void *destination, int value, u32 size);
extern void func_02006cd0(void *base, u32 size);
extern void func_02006c5c(void *base, u32 size);

/* Guard word for the one-shot filesystem initializer at 0x02154218. */
extern u32 data_02154218;
/* Shared initializer state passed by func_0200c1b8 to func_0200b898. */
extern Unk0200a528Work data_02154234;

/* Block transfer over the caller's work area. It clamps the requested size to
 * the space between the +44 and +40 cursors, stores the destination at +48,
 * the requested size at +52 and the clamped size at +56, and returns the
 * transferred byte count (or -1 on failure). Evidence: the delinked body
 * 0x0200bbf4 and its use of the +40/+44/+48/+52/+56 members. */
extern int func_0200bbf4(void *work, void *destination, u32 size, int flag);

/* Walks the allocation free list rooted at data_02155d44 and merges the
 * released block back into its neighbours. Evidence: the delinked body at
 * 0x0200c664, and sdk_020519e8.c documents the same call chain. */
extern void func_0200c664(void *block);

/* Dispatch-table entry loaded from 0x0212af04 (relocation in
 * src/game/unit_02126178 at 0x02126178+0x4d8c); returns 0 without reading any
 * argument. Evidence: `mov r0, #0; bx lr` at 0x0200b1c4. */
int func_0200b1c4(void)
{
    return 0;
}

/* Forwards the third argument as the copy source, the second as the
 * destination and the fourth as the size, then returns 0; the incoming r0 is
 * ignored. The delinked body is `mov r0, r2; mov r2, r3; bl func_02008904`.
 * Evidence: 0x0200b260 plus the func_02008904 prototype. */
int func_0200b260(void *unused, void *destination, const void *source, u32 size)
{
    func_02008904(source, destination, size);
    return 0;
}

/* Forwards its arguments to func_0200bbf4 with the fourth argument set to 1.
 * The func_0200bbf4 body branches at 0x1720-0x1724 to skip func_0200bdec when
 * the flag is nonzero, so flag 1 is non-blocking: it returns at once without
 * waiting for completion.
 * Evidence: the delinked body is `ldr ip, [pc]; mov r3, #1; bx ip` with the
 * literal func_0200bbf4, so the first three arguments are forwarded unchanged. */
int func_0200bef4(void *work, void *destination, u32 size)
{
    return func_0200bbf4(work, destination, size, 1);
}

/* Forwards its arguments to func_0200bbf4 with the fourth argument set to 0.
 * With flag 0 func_0200bbf4 calls func_0200bdec and waits for the transfer to
 * complete. Evidence: the delinked body is `ldr ip, [pc]; mov r3, #0; bx ip`
 * with the literal func_0200bbf4. */
int func_0200bf04(void *work, void *destination, u32 size)
{
    return func_0200bbf4(work, destination, size, 0);
}

/* Dispatch-table entry loaded from 0x0200c1a8; returns 1. Evidence:
 * `mov r0, #1; bx lr` at 0x0200bfec. */
int func_0200bfec(void)
{
    return 1;
}

/* Dispatch-table entry loaded from 0x0200c1a4; returns 1. Evidence:
 * `mov r0, #1; bx lr` at 0x0200c060. */
int func_0200c060(void)
{
    return 1;
}

/* Dispatch-table entry loaded from 0x0200c1a0; returns 4. Evidence:
 * `mov r0, #4; bx lr` at 0x0200c068. */
int func_0200c068(void)
{
    return 4;
}

/* Releases a block through func_0200c664 and always reports success.
 * Evidence: the delinked body at 0x0200c754 calls func_0200c664 and returns 1,
 * and func_0200c7b8 branches on the result as a success flag. */
int func_0200c754(void *block)
{
    func_0200c664(block);
    return 1;
}

/* Resets four cursor words from the saved values at +0x30/+0x34/+0x38.
 * Evidence: the delinked body copies +0x30 to +0x24 and +0x2c, +0x34 to
 * +0x28 and +0x38 to +0x20, then returns 0. */
int func_0200b19c(Unk0200a528Work *work)
{
    work->field_24 = work->field_30;
    work->field_2c = work->field_30;
    work->data_28 = (u8 *)work->field_34;
    work->field_20 = work->field_38;
    return 0;
}

/* Copies size bytes from work->data_28 + offset into destination; the block
 * base comes from the caller's work area. Evidence: `ldr r0,[r0,#0x28];
 * add r0,r0,r2; mov r2,r3; bl func_02008904` at 0x0200b224. */
int func_0200b224(Unk0200a528Work *work, void *destination, u32 offset, u32 size)
{
    func_02008904(work->data_28 + offset, destination, size);
    return 0;
}

/* Copies size bytes from source into work->data_28 + offset; the reverse of
 * func_0200b224. Evidence: `ldr ip,[r0,#0x28]; mov r0,r1; add r1,ip,r2;
 * mov r2,r3; bl func_02008904` at 0x0200b240. */
int func_0200b240(Unk0200a528Work *work, const void *source, u32 offset, u32 size)
{
    func_02008904(source, work->data_28 + offset, size);
    return 0;
}

/* Stores two words at +0x54/+0x58, clearing the first when the second is zero
 * and clearing the second when the first is zero, so the pair is either both
 * nonzero or both zero. Evidence: the paired `cmp/moveq` sequence at
 * 0x0200b9bc. */
void func_0200b9bc(Unk0200a528Work *work, u32 first, u32 second)
{
    if (second == 0) {
        first = 0;
    } else if (first == 0) {
        second = 0;
    }
    work->field_54 = first;
    work->field_58 = second;
}

/* Runs the one-shot filesystem initializer once, guarded by data_02154218,
 * and forwards the mode to func_0200c070. Evidence: the `ldr`/`cmp`/`popne`
 * guard in the delinked body at 0x0200ba60 and its caller in sdk_02051378.c. */
void func_0200ba60(u32 mode)
{
    if (data_02154218) {
        return;
    }
    data_02154218 = 1;
    func_0200c070(mode);
}

/* Selects mode 5 when the card/provider query func_02010534 succeeds and mode
 * 0 otherwise, then hands the work area to func_0200b9dc. Evidence: the
 * `bl func_02010534; cmp; movne r1,#5; moveq r1,#0` sequence at
 * 0x0200bf80. */
void func_0200bf80(Unk0200a528Work *work)
{
    func_0200b9dc(work, func_02010534() ? 5 : 0);
}

/* Forwards the shared state and the caller's buffer/size to func_0200b898.
 * Evidence: the tail call at 0x0200c1b8 loads data_02154234 into r0 and moves
 * the original r0/r1 into r1/r2; sdk_02051378.c uses the return value as the
 * required buffer size. */
int func_0200c1b8(void *buffer, u32 size)
{
    return func_0200b898(&data_02154234, buffer, size);
}

/* Returns the low 24 bits of the flag word at +0x1c when its high byte has bit
 * 0 set, otherwise the word at +0x08. Evidence: the `lsr #24; tst #1` test and
 * the `lsl #8; lsr #8` masking at 0x0200c1d8. */
u32 func_0200c1d8(Unk0200a528Work *work)
{
    if (work->u1c.flags_1c.flag & 1) {
        return work->u1c.flags_1c.low;
    }
    return work->field_08;
}

/* Seeks a directory by id: sets the +0xc SYNC status bit, copies the archive
 * pointer into the seek argument at +0x30, clears the +0x38 position and +0x36
 * index, stores the 16-bit id at +0x34, then dispatches command 2 (SEEKDIR).
 * Reproduces the public NitroSDK FSi_SeekDirDirect body. Evidence: the
 * `orr #4`, `str +0x30/+0x38/strh +0x36/+0x34` and `mov r1,#2; bx ip` sequence
 * at 0x0200a93c. */
int func_0200a93c(Unk0200a528File *file, u16 id)
{
    file->stat |= 4;
    file->arg.seekdir.arc = file->arc;
    file->arg.seekdir.pos = 0;
    file->arg.seekdir.index = 0;
    file->arg.seekdir.own_id = id;
    return func_0200a69c(file, 2);
}

/* Executes a queued read: snapshots the +0x2c file position, +0x38 read length
 * and +0x30 destination, advances the position by the length, then calls the
 * archive's +0x48 read function with (archive, destination, old position,
 * length). Reproduces the public NitroSDK FSi_ReadFileCommand body. Evidence:
 * the four loads and `add ip,r2,r3; str ip,[r0,#44]` before `ldr ip,[lr,#72]`
 * at 0x0200a970. */
int func_0200a970(Unk0200a528File *file)
{
    Unk0200a528Archive *const arc = file->arc;
    const u32 pos = file->prop.file.pos;
    const u32 len = file->arg.readfile.len;
    void *const dst = file->arg.readfile.dst;

    file->prop.file.pos += len;
    return (*arc->read_func)(arc, dst, pos, len);
}

/* Executes a queued write: snapshots the +0x2c file position, +0x38 write
 * length and +0x30 source, advances the position by the length, then calls the
 * archive's +0x4c write function with (archive, source, old position, length).
 * Reproduces the public NitroSDK FSi_WriteFileCommand body. Evidence: the same
 * four loads as func_0200a970 but `ldr ip,[lr,#76]` at 0x0200a99c. */
int func_0200a99c(Unk0200a528File *file)
{
    Unk0200a528Archive *const arc = file->arc;
    const u32 pos = file->prop.file.pos;
    const u32 len = file->arg.writefile.len;
    const void *const src = file->arg.writefile.src;

    file->prop.file.pos += len;
    return (*arc->write_func)(arc, src, pos, len);
}

/* Initializes an archive record: zero-fills the whole 0x5c-byte FSArchive and
 * then clears the heads/tails of its two thread queues. The chained assignments
 * keep the original tail-before-head store order. Reproduces the public
 * NitroSDK FS_InitArchive body. Evidence: the 0x5c-byte fill followed by the
 * +0x10/+0xc and +0x18/+0x14 stores at 0x0200b708. */
void func_0200b708(Unk0200a528Archive *arc)
{
    func_02008848(arc, 0, 92);
    arc->sync_q.head = arc->sync_q.tail = 0;
    arc->stat_q.head = arc->stat_q.tail = 0;
}

/* Initializes an FSFile: clears link.next/prev, the thread-queue head/tail,
 * the archive pointer and the status word, and sets command to 14
 * (FS_COMMAND_INVALID). The chained queue assignment keeps the +0x1c-before-
 * +0x18 store order. Reproduces the public NitroSDK FS_InitFile body. Evidence:
 * the seven stores and `mov r1,#14` at 0x0200ba88. */
void func_0200ba88(Unk0200a528File *file)
{
    file->link.next = 0;
    file->link.prev = 0;
    file->queue.head = file->queue.tail = 0;
    file->arc = 0;
    file->command = 14;
    file->stat = 0;
}

/* Closes an FSFile: sends command 8 through func_0200b564 (FSi_SendCommand)
 * and returns 0 if it fails; otherwise clears the archive pointer, resets the
 * command to 14 and clears the IS_FILE/IS_DIR status bits 4 and 5. Reproduces
 * the public NitroSDK FS_CloseFile body. Evidence: the `mov r1,#8` call, the
 * +8/+0x10 stores and `bic #48` at 0x0200bdb0. */
int func_0200bdb0(Unk0200a528File *file)
{
    if (func_0200b564(file, 8) == 0)
        return 0;
    file->arc = 0;
    file->command = 14;
    file->stat &= ~0x30;
    return 1;
}

/* Invalidates the instruction and data caches over [base, base + offset +
 * size) span, then zero-fills [base + offset, base + offset + size). base is at
 * +0x04, offset at +0x08 and size at +0x0c. func_02006cd0/02006c5c are the
 * SDK's IC_InvalidateRange/DC_InvalidateRange and func_02008848 is its fill helper.
 * Evidence: `ldr r1,[r0,#12]; ldmib r0,{r4,r5}; add r6,r5,r1`, the two cache
 * calls and `add r0,r4,r5; sub r2,r6,r5` before the fill at 0x0200c1f4. */
void func_0200c1f4(Unk0200a528Work *work)
{
    u8 *base = (u8 *)work->field_04;
    u32 offset = work->field_08;
    u32 end = offset + work->field_0c;

    func_02006cd0(base, end);
    func_02006c5c(base, end);
    func_02008848(base + offset, 0, end - offset);
}

/* Builds a two-word file identifier from the shared archive at data_02154234
 * and the +0x18 word of source. Caller func_020519fc passes the result to
 * func_0200bcf8, which consumes it as the two-word file-id argument, matching
 * the FS_OpenFileFast path of the public NitroSDK; the local copy explains the
 * temporary stack pair. Evidence: the +0x18 load, data_02154234 literal and
 * two pair stores at 0x0200c230. */
void func_0200c230(Unk0200a528FileId *id, Unk0200a528PairSource *source)
{
    Unk0200a528FileId local;

    local.arc = (Unk0200a528Archive *)&data_02154234;
    local.file_id = source->value_18;
    *id = local;
}
