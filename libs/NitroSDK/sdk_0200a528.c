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

/* Borrowed FSArchiveFAT record (archive.h): the image top/bottom pair read
 * for an index in the archive FAT. */
typedef struct Unk0200a528Fat {
    u32 top;
    u32 bottom;
} Unk0200a528Fat;

/* Borrowed FSiSyncReadParam (fs_command_default.c): table-read request with
 * the owning archive and the running table position. */
typedef struct Unk0200a528SyncReadParam {
    Unk0200a528Archive *arc;
    u32 pos;
} Unk0200a528SyncReadParam;

/* Archive list link in the FSArchive layout: unlike FSFile's link, the
 * archive list stores prev at +0x20 and next at +0x24. */
typedef struct Unk0200a528ArchiveLink {
    Unk0200a528File *prev;
    Unk0200a528File *next;
} Unk0200a528ArchiveLink;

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
        struct {
            Unk0200a528FileId id;
        } openfilefast;
        struct {
            u32 top;
            u32 bottom;
            u32 index;
        } openfiledirect;
        struct {
            struct {
                Unk0200a528Archive *arc;
                u16 own_id;
                u16 index;
                u32 pos;
            } pos;
            const char *path;
            u32 find_directory;
            union {
                Unk0200a528FileId *file;
                void *dir;
            } result;
        } findpath;
    } arg;
};

/* Borrowed FSOverlayInfo (FS_overlay.h): the 0x20-byte header read from the
 * overlay table followed by the processor and ROM file range. The header's
 * last word packs compressed:24 and flag:8, matching the `lsr #24; tst` tests
 * in the overlay routines. Storage remains owned by the caller. */
typedef void (*Unk0200a528OverlayInitFunc)(void);

typedef struct Unk0200a528OverlayInfo {
    u32 id;
    u8 *ram_address;
    u32 ram_size;
    u32 bss_size;
    Unk0200a528OverlayInitFunc *sinit_init;
    Unk0200a528OverlayInitFunc *sinit_init_end;
    u32 file_id;
    u32 compressed : 24;
    u32 flag : 8;
    u32 target;
    u32 file_pos_offset;
    u32 file_pos_length;
} Unk0200a528OverlayInfo;

/* The ROM archive's global state at data_0215421c. func_0200c070 stores the
 * default DMA channel at +0x04 (the same word CARD_ReadRomAsync receives). */
typedef struct Unk0200a528RomState {
    u32 card_lock_id;
    u32 default_dma_no;
} Unk0200a528RomState;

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
    Unk0200a528ArchiveLink list;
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

/* SHA-1 context prefix updated by func_0200c854 and finalized by func_0200c9a8.
 * The five state words hold the standard SHA-1 initial values after reset, the
 * 64-bit bit count starts at +0x14 and the 64-byte block index at +0x1c. */
typedef struct Unk0200a528Hash1 {
    u32 state[5];
    u32 length_low;
    u32 length_high;
    u32 index;
} Unk0200a528Hash1;

/* SHA-1 (DGT_Hash2) context layout from include/nitro/dgt/dgt.h: five state
 * words, 64-bit bit count, current block index, 64-byte block buffer and the
 * computed/corrupted flags. The HMAC wrapper owns a local one. */
typedef struct Unk0200a528Hash2Context {
    u32 state[5];
    u32 length_low;
    u32 length_high;
    s32 index;
    u32 block[16];
    s32 computed;
    s32 corrupted;
} Unk0200a528Hash2Context;

/* Internal HMAC descriptor passed by DGT_Hash2CalcHmac (func_0200cba4) to
 * HmacCalc (func_0200cc38): digest/block sizes, the hash context, the inner
 * digest buffer and the reset/update/digest callbacks. */
typedef struct Unk0200a528HmacContext {
    s32 digest_len;
    s32 block_len;
    Unk0200a528Hash2Context *context;
    void *inner_digest;
    void (*reset)(Unk0200a528Hash2Context *context);
    void (*update)(Unk0200a528Hash2Context *context, const void *src, u32 len);
    void (*digest)(Unk0200a528Hash2Context *context, void *out);
} Unk0200a528HmacContext;

/* Key pointer/length pair at data_0213ce64 used by FSi_CompareDigest. */
typedef struct Unk0200a528DigestKey {
    const void *key;
    u32 key_len;
} Unk0200a528DigestKey;
extern Unk0200a528DigestKey data_0213ce64;

/* Same-unit providers still supplied by the delink. */
extern int func_0200a69c(Unk0200a528File *file, u32 command);
extern void func_0200a640(Unk0200a528File *file, int result);
extern Unk0200a528File *func_0200b278(Unk0200a528Archive *arc);
extern void func_0200b48c(Unk0200a528File *file);
extern u32 func_0200b1cc(const char *name, int name_len);
extern int func_0200bab0(Unk0200a528File *file, const char *path,
    Unk0200a528FileId *file_id, void *dir_pos);
extern int func_0200bcf8(Unk0200a528File *file, Unk0200a528FileId file_id);
extern void func_0200b9dc(Unk0200a528Archive *arc, u32 result);
extern void func_0200c070(u32 mode);
extern u32 func_02010534(void);
extern int func_0200b898(Unk0200a528Work *work, void *buffer, u32 size);
extern int func_0200b564(Unk0200a528File *file, u32 command);
extern void func_02008848(void *destination, int value, u32 size);
extern void func_02006cd0(void *base, u32 size);
extern void func_02006c5c(void *base, u32 size);
extern u32 func_02007a58(void);
extern void func_02007a6c(u32 state);
extern void func_02010168(u32 dma, const void *src, void *dst, u32 len,
    void (*callback)(void *), void *arg, int is_async);
extern int func_0200c350(Unk0200a528OverlayInfo *info, u32 target, u32 id);
extern int func_0200c44c(Unk0200a528OverlayInfo *info);
extern void func_0200c570(Unk0200a528OverlayInfo *info);
extern void func_02006478(Unk0200a528Queue *queue);
extern int func_0200f390(u32 lockId);
extern void func_0200f3ac(u16 lockId);

/* Guard word for the one-shot filesystem initializer at 0x02154218. */
extern u32 data_02154218;
/* Shared initializer state passed by func_0200c1b8 to func_0200b898. */
extern Unk0200a528Work data_02154234;
/* Head of the registered-archive list (FS_archive.c arc_list). Evidence: the
 * +0x04 next-chain walk and name.pack compare in func_0200b734. */
extern Unk0200a528Archive *data_02154208;
/* ROM archive globals; func_0200bfa4 reads the default DMA channel at +0x04. */
extern Unk0200a528RomState data_0215421c;

/* Block transfer over the caller's work area. It clamps the requested size to
 * the space between the +44 and +40 cursors, stores the destination at +48,
 * the requested size at +52 and the clamped size at +56, and returns the
 * transferred byte count (or -1 on failure). Evidence: the delinked body
 * 0x0200bbf4 and its use of the +40/+44/+48/+52/+56 members. */
extern s32 func_0200bbf4(Unk0200a528File *file, void *destination, s32 len, int async);
extern int func_0200a87c(Unk0200a528SyncReadParam *param, void *dst, u32 len);
extern int func_0200bdec(Unk0200a528File *file);
extern void func_0200c854(Unk0200a528Hash2Context *context, const void *data, u32 len);
extern void func_0200c9a8(Unk0200a528Hash2Context *context, void *digest);
extern void func_0200cba4(void *digest, void *bin_ptr, s32 bin_len, void *key_ptr, s32 key_len);
extern void func_0200cc38(void *digest, void *bin_ptr, s32 bin_len, void *key_ptr, s32 key_len,
    Unk0200a528HmacContext *hmac);

/* Walks the allocation free list rooted at data_02155d44 and merges the
 * released block back into its neighbours. Evidence: the delinked body at
 * 0x0200c664, and sdk_020519e8.c documents the same call chain. */
extern void func_0200c664(void *block);

/* FSi_ReleaseCommand: under an interrupt lock, unlink the file from the
 * archive list, clear its BUSY/CANCEL/SYNC/ASYNC/OPERATING status bits
 * (0x4f), store the release result in file->error and wake the file queue.
 * Reproduces the public NitroSDK FS_command.c body. Evidence: the
 * link.next/link.prev unlink at +0x00/+0x04, `bic r1, #0x4f` at +0x0c, result
 * store at +0x14 and WakeupThread with the queue at +0x18 in 0x0200a640. */
void func_0200a640(Unk0200a528File *file, int result)
{
    u32 state = func_02007a58();
    Unk0200a528File *next = file->link.next;
    Unk0200a528File *prev = file->link.prev;

    if (next != 0)
        next->link.prev = prev;
    if (prev != 0)
        prev->link.next = next;
    file->link.next = 0;
    file->link.prev = 0;
    file->stat &= ~0x4fu;
    file->error = result;
    func_02006478(&file->queue);
    func_02007a6c(state);
}

/* FSi_StrNICmp: compare up to len bytes case-insensitively. Each byte is
 * normalized by subtracting 'A' and adding 32 when it falls in A-Z, so the
 * first mismatch returns the normalized difference and equal prefixes return
 * 0. Reproduces the public NitroSDK FS_command_default.c body. Evidence: the
 * paired ldrb/sub #65/cmp #25/addls #32 sequence returning subne at
 * 0x0200a82c. */
s32 func_0200a82c(const char *str1, const char *str2, u32 len)
{
    int i;

    for (i = 0; i < len; i++) {
        u32 c = (u32)((u8)str1[i] - 'A');
        u32 d = (u32)((u8)str2[i] - 'A');
        if (c <= 'Z' - 'A')
            c += 'a' - 'A';
        if (d <= 'Z' - 'A')
            d += 'a' - 'A';
        if (c != d)
            return c - d;
    }
    return 0;
}

/* Dispatch-table entry loaded from 0x0212af04 (relocation in
 * src/game/unit_02126178 at 0x02126178+0x4d8c); returns 0 without reading any
 * argument. Evidence: `mov r0, #0; bx lr` at 0x0200b1c4. */
int func_0200b1c4(void)
{
    return 0;
}

/* FSi_GetPackedName: packs up to three non-NUL bytes of name into a word,
 * mapping A-Z to a-z while leaving other bytes unchanged, with byte i at bit
 * 8*i. Lengths above three or an early NUL stop packing. Reproduces the public
 * NitroSDK FS_archive.c body. Evidence: the `cmp r1, #3`, NUL break and
 * `sub #65; addls #97; addhi #65; orr ... lsl lr` loop at 0x0200b1cc. */
u32 func_0200b1cc(const char *name, int name_len)
{
    u32 ret = 0;
    if (name_len <= 3) {
        int i = 0;
        for (; i < name_len; i++) {
            u32 c = (u8)name[i];
            if (!c)
                break;
            c = (u32)(c - 'A');
            if (c <= (u32)('Z' - 'A'))
                c = (u32)(c + 'a');
            else
                c = (u32)(c + 'A');
            ret |= (u32)(c << (i * 8));
        }
    }
    return ret;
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

/* FSi_OnRomReadDone: reports the completed ROM read to the archive. The
 * callback argument is the FSArchive passed as the DMA user word; func_02010534
 * is CARD_IsPulledOut, so a pulled card maps to FS_RESULT_ERROR (5) and a
 * present card to FS_RESULT_SUCCESS (0). Evidence: the compare/select sequence
 * at 0x0200bf80 and the matching body in pret/pokediamond FS_rom.c. */
void func_0200bf80(void *work)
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

/* FSi_ExecuteSyncCommand: translate and release the file's queued command,
 * then start the next command of the same archive asynchronously. Returns
 * whether the released command left FS_RESULT_SUCCESS in file->error.
 * Reproduces the public NitroSDK FS_archive.c body. Evidence: the
 * command (+0x10) argument, the release call, the +0x08 archive next-command
 * walk and the +0x14 success test at 0x0200b520. */
int func_0200b520(Unk0200a528File *file)
{
    Unk0200a528File *target;
    int result = func_0200a69c(file, file->command);

    func_0200a640(file, result);
    target = func_0200b278(file->arc);
    if (target != 0)
        func_0200b48c(target);
    return file->error == 0;
}

/* FS_FindArchive: packs the name with func_0200b1cc (FSi_GetPackedName) and
 * returns the first registered archive with the same packed name, or null.
 * The search runs with interrupts disabled because the archive list is shared.
 * Reproduces the public NitroSDK FS_archive.c body. Evidence: the name.pack
 * compare and +0x04 next-chain walk at 0x0200b734. */
Unk0200a528Archive *func_0200b734(const char *name, int name_len)
{
    const u32 pack = func_0200b1cc(name, name_len);
    const u32 state = func_02007a58();
    Unk0200a528Archive *arc = data_02154208;

    while (arc != 0 && arc->name.pack != pack)
        arc = arc->next;
    func_02007a6c(state);
    return arc;
}

/* FS_LoadArchive: install base/FAT/FNT ranges and their backups, select the
 * memory read/write callbacks when none are supplied, mirror read_func into
 * table_func, clear load_mem, mark the archive LOADED (bit 1) and return 1.
 * Reproduces the public NitroSDK FS_archive.c body. Evidence: the +0x28..+0x40
 * stores, null-default literal loads of func_0200b224/func_0200b240, +0x48
 * copy to +0x50 and `orr #2` at 0x0200b828. */
int func_0200b828(Unk0200a528Archive *arc, u32 base, u32 fat, u32 fat_size,
    u32 fnt, u32 fnt_size, Unk0200a528ReadFunc read_func,
    Unk0200a528WriteFunc write_func)
{
    arc->base = base;
    arc->fat_size = fat_size;
    arc->fat = arc->fat_bak = fat;
    arc->fnt_size = fnt_size;
    arc->fnt = arc->fnt_bak = fnt;
    arc->read_func = (read_func != 0) ? read_func : (Unk0200a528ReadFunc)func_0200b224;
    arc->write_func = (write_func != 0) ? write_func : (Unk0200a528WriteFunc)func_0200b240;
    arc->table_func = arc->read_func;
    arc->load_mem = 0;
    arc->flag |= 2;
    return 1;
}

/* FS_ConvertPathToFileID: resolve a ROM path to a file identifier. A local
 * FSFile is initialized and func_0200bab0 (FSi_FindPath) walks it; the caller
 * owns the returned identifier and the path string.
 * Reproduces the public NitroSDK FS_file.c body. Evidence: the 0x48-byte local
 * FSFile, FS_InitFile call and FSi_FindPath call with a null dir result at
 * 0x0200bc70. */
int func_0200bc70(Unk0200a528FileId *file_id, const char *path)
{
    Unk0200a528File dir;

    func_0200ba88(&dir);
    if (!func_0200bab0(&dir, path, file_id, 0))
        return 0;
    return 1;
}

/* FS_OpenFileDirect: open a file whose image range is already known. The
 * archive pointer and the caller's image top/bottom/index are stored into the
 * file, then command 7 (FS_COMMAND_OPENFILEDIRECT) is queued. On success the
 * file is marked as a file and cleared as a directory.
 * Reproduces the public NitroSDK FS_file.c body. Evidence: the +0x08/+0x30/
 * +0x34/+0x38 stores, `mov r1,#7` and the +0x0c `orr #16`/`bic #32` at
 * 0x0200bcb0. */
int func_0200bcb0(Unk0200a528File *file, Unk0200a528Archive *arc, u32 top, u32 bottom, u32 index)
{
    file->arc = arc;
    file->arg.openfiledirect.index = index;
    file->arg.openfiledirect.top = top;
    file->arg.openfiledirect.bottom = bottom;
    if (!func_0200b564(file, 7))
        return 0;
    file->stat |= 0x10;
    file->stat &= ~0x20u;
    return 1;
}

/* FS_OpenFile: resolve path to a file identifier with func_0200bc70 and open
 * it with func_0200bcf8 (FS_OpenFileFast). The local identifier exists only
 * for the two calls. Reproduces the public NitroSDK FS_file.c body. Evidence:
 * the FS_ConvertPathToFileID call, two-word load and FS_OpenFileFast call at
 * 0x0200bd68. */
int func_0200bd68(Unk0200a528File *file, const char *path)
{
    Unk0200a528FileId file_id;

    return func_0200bc70(&file_id, path) && func_0200bcf8(file, file_id);
}

/* FS_CancelFile: under an interrupt lock, mark a busy file as canceling and
 * mark its archive as canceling so the next command walk drops it. The bool
 * local reproduces the inlined FS_IsBusy test. Evidence: the +0x0c status
 * `tst #1`, `orr #2` and archive +0x1c `orr #32` at 0x0200beac. */
void func_0200beac(Unk0200a528File *file)
{
    volatile Unk0200a528File *volatile_file = file;
    const u32 state = func_02007a58();
    const int busy = (volatile_file->stat & 0x1) ? 1 : 0;

    if (busy) {
        file->stat |= 0x2;
        file->arc->flag |= 0x20;
    }
    func_02007a6c(state);
}

/* FSi_ReadRomCallback: start an asynchronous card read for the archive's
 * read function and report FS_RESULT_PROC_ASYNC (6) immediately. src is a ROM
 * offset, dst the caller's buffer, and the DMA completion user word is the
 * archive. func_0200bf80 is FSi_OnRomReadDone.
 * Reproduces the public NitroSDK FS_rom.c body. Evidence: the seven-argument
 * card-read call with callback 0x0200bf80, async flag 1 and return 6 at
 * 0x0200bfa4. */
int func_0200bfa4(Unk0200a528Archive *arc, void *dst, u32 src, u32 len)
{
    func_02010168(data_0215421c.default_dma_no, (const void *)src, dst, len,
        func_0200bf80, arc, 1);
    return 6;
}

/* FS_SeekFile: translate offset by the selected origin (0 = top, 1 = current
 * position, 2 = bottom; other values fail), clamp the signed result to the
 * file's top/bottom image range, store it as the current position and return
 * 1. Reproduces the public NitroSDK FS_file.c body. Evidence: the +0x24/+0x2c/
 * +0x28 origin loads, signed movlt/movgt clamps and +0x2c store at
 * 0x0200bf14. */
int func_0200bf14(Unk0200a528File *file, s32 offset, u32 origin)
{
    switch (origin) {
    case 0:
        offset += (s32)file->prop.file.top;
        break;
    case 1:
        offset += (s32)file->prop.file.pos;
        break;
    case 2:
        offset += (s32)file->prop.file.bottom;
        break;
    default:
        return 0;
    }
    if (offset < (s32)file->prop.file.top)
        offset = (s32)file->prop.file.top;
    if (offset > (s32)file->prop.file.bottom)
        offset = (s32)file->prop.file.bottom;
    file->prop.file.pos = (u32)offset;
    return 1;
}

/* FSi_RomArchiveProc: handle ROM archive status commands. ACTIVATE (9) locks
 * the card through func_0200f390 and IDLE (10) unlocks through func_0200f3ac,
 * both passing the low 16-bit lock id at data_0215421c and returning success
 * 0; WRITEFILE (1) returns UNSUPPORTED (4) and all other commands return
 * PROC_UNKNOWN (8). Reproduces the public NitroSDK FS_rom.c body. Evidence:
 * the compare chain for 1/9/10, `lsl #16; lsr #16` lock-id extraction and
 * returns 4/0/0/8 at 0x0200bff4. */
int func_0200bff4(Unk0200a528File *file, u32 command)
{
    switch (command) {
    case 9:
        func_0200f390((u16)data_0215421c.card_lock_id);
        return 0;
    case 10:
        func_0200f3ac((u16)data_0215421c.card_lock_id);
        return 0;
    case 1:
        return 4;
    default:
        return 8;
    }
}

/* FS_LoadOverlay: load the 0x2c-byte overlay info for target/id through
 * func_0200c350 (FS_LoadOverlayInfo), load its image through func_0200c44c
 * (FS_LoadOverlayImage), start it through func_0200c570 (FS_StartOverlay) and
 * report success; a failed info or image load returns 0. Reproduces the public
 * NitroSDK FS_overlay.c body. Evidence: the 44-byte stack frame and the three
 * info-pointer calls at 0x0200c764. */
int func_0200c764(u32 target, u32 id)
{
    Unk0200a528OverlayInfo info;

    if (!func_0200c350(&info, target, id) || !func_0200c44c(&info))
        return 0;
    func_0200c570(&info);
    return 1;
}

/* FS_UnloadOverlay: load the overlay info for target/id through
 * func_0200c350 (FS_LoadOverlayInfo) and release the image through
 * func_0200c754 (FS_UnloadOverlayImage). Failure to load the info leaves the
 * image untouched. Reproduces the public NitroSDK FS_overlay.c body. Evidence:
 * the 0x2c-byte info local, info-load call and image-unload call at
 * 0x0200c7b8. */
int func_0200c7b8(u32 target, u32 id)
{
    Unk0200a528OverlayInfo info;

    if (!func_0200c350(&info, target, id) || !func_0200c754(&info))
        return 0;
    return 1;
}

/* Reset the SHA-1 context in this SDK's DGT_Hash1 layout: load the standard
 * SHA-1 initial state words (0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476,
 * 0xc3d2e1f0) and clear the 64-bit bit count and block index at +0x14/+0x18/
 * +0x1c. The update/finalize pair func_0200c854/func_0200c9a8 and the HMAC
 * table func_0200cba4 reference this reset at 0x0200c804. */
void func_0200c804(Unk0200a528Hash1 *context)
{
    context->state[0] = 0x67452301;
    context->state[1] = 0xefcdab89;
    context->state[2] = 0x98badcfe;
    context->state[3] = 0x10325476;
    context->state[4] = 0xc3d2e1f0;
    context->length_low = 0;
    context->length_high = 0;
    context->index = 0;
}

/* FSi_OpenFileFastCommand: read the FAT entry for the file id stored in the
 * file's openfilefast argument, copy its top/bottom image bounds into the
 * openfiledirect argument and translate command 7. A FAT offset beyond
 * fat_size returns FS_RESULT_FAILURE, and a table-read error is propagated.
 * Reproduces the public NitroSDK FS_command_default.c body. Evidence: the
 * fat_size compare with index*8, the FSi_ReadTable call through
 * func_0200a87c and the command 7 translation at 0x0200b11c. */
int func_0200b11c(Unk0200a528File *file)
{
    Unk0200a528Archive *const arc = file->arc;
    const u32 index = file->arg.openfilefast.id.file_id;
    const u32 pos = index * sizeof(Unk0200a528Fat);
    int result;

    if (pos >= arc->fat_size) {
        result = 1;
    } else {
        Unk0200a528Fat fat;
        Unk0200a528SyncReadParam param;

        param.arc = arc;
        param.pos = arc->fat + pos;
        result = func_0200a87c(&param, &fat, sizeof(fat));
        if (result == 0) {
            file->arg.openfiledirect.top = fat.top;
            file->arg.openfiledirect.bottom = fat.bottom;
            file->arg.openfiledirect.index = index;
            result = func_0200a69c(file, 7);
        }
    }
    return result;
}

/* FSi_ExecuteAsyncCommand: walk the archive's pending files, marking each
 * file operating, switching it to async unless it is in sync mode and
 * translating its queued command. Sync-mode files wake their queue and stop;
 * an async command also stops the walk; otherwise move to the next archive
 * command via func_0200b278. Reproduces the public NitroSDK FS_archive.c body.
 * Evidence: the +0x40/+0x8 status writes, the +0x4 sync test and the
 * func_0200a69c/func_0200b278 loop at 0x0200b48c. */
void func_0200b48c(Unk0200a528File *file)
{
    Unk0200a528Archive *const arc = file->arc;

    while (file != 0) {
        volatile Unk0200a528File *volatile_file = file;
        u32 state = func_02007a58();
        int sync_mode;

        file->stat |= 0x40;
        sync_mode = (volatile_file->stat & 0x4) ? 1 : 0;
        if (sync_mode) {
            func_02006478(&file->queue);
            func_02007a6c(state);
            break;
        } else {
            file->stat |= 0x8;
        }
        func_02007a6c(state);
        if (func_0200a69c(file, file->command) == 6)
            break;
        file = func_0200b278(arc);
    }
}

/* FS_NotifyArchiveAsyncEnd: report an asynchronous or synchronous archive
 * operation end. In async mode clear IS_ASYNC, release the head file with the
 * result and continue the next queued command; in sync mode store the result
 * in the head file, clear IS_SYNC under interrupts and wake the sync queue.
 * Reproduces the public NitroSDK FS_archive.c body. Evidence: the +0x100 flag
 * test, +0x24 list head load, func_0200a640/func_0200b278 calls and else-branch
 * wakeup at 0x0200b9dc. */
void func_0200b9dc(Unk0200a528Archive *arc, u32 result)
{
    const volatile Unk0200a528Archive *volatile_arc = arc;
    int is_async = (volatile_arc->flag & 0x100) ? 1 : 0;

    if (is_async) {
        Unk0200a528File *file = arc->list.next;

        arc->flag &= ~0x100u;
        func_0200a640(file, result);
        file = func_0200b278(arc);
        if (file != 0)
            func_0200b48c(file);
    } else {
        Unk0200a528File *file = arc->list.next;
        u32 state = func_02007a58();

        file->error = result;
        arc->flag &= ~0x200u;
        func_02006478(&arc->sync_q);
        func_02007a6c(state);
    }
}

/* FSi_ReadFileCore: clamp the requested read length to the remaining file
 * bytes, store the destination and requested/clamped lengths in the file's
 * readfile argument, mark synchronous requests and send command 0 (READFILE).
 * Synchronous calls wait through func_0200bdec and return the bytes advanced,
 * or -1 on failure; asynchronous calls return the clamped length immediately.
 * Reproduces the public NitroSDK FS_file.c body. Evidence: the +0x28/+0x2c
 * clamp, +0x30/+0x34/+0x38 argument stores, command 0 and func_0200bdec wait
 * at 0x0200bbf4. */
s32 func_0200bbf4(Unk0200a528File *file, void *destination, s32 len, int async)
{
    const s32 pos = (s32)file->prop.file.pos;
    const s32 rest = (s32)file->prop.file.bottom - pos;
    const u32 org = (u32)len;

    if (len > rest)
        len = rest;
    if (len < 0)
        len = 0;

    file->arg.readfile.dst = destination;
    file->arg.readfile.len_org = org;
    file->arg.readfile.len = (u32)len;

    if (!async) {
        file->stat |= 0x4;
    }
    func_0200b564(file, 0);
    if (!async) {
        if (func_0200bdec(file))
            len = (s32)file->prop.file.pos - pos;
        else
            len = -1;
    }
    return len;
}

/* FS_OpenFileFast: attach the archive and two-word file id to the file, send
 * command 6 (OPENFILEFAST), and on success mark the handle as a file and not a
 * directory. A null archive pointer fails before sending. Reproduces the
 * public NitroSDK FS_file.c body. Evidence: the null arc test, +0x08/+0x30/
 * +0x34 stores, command 6 call and +0x0c status updates at 0x0200bcf8. */
int func_0200bcf8(Unk0200a528File *file, Unk0200a528FileId file_id)
{
    if (file_id.arc == 0)
        return 0;

    file->arc = file_id.arc;
    file->arg.openfilefast.id = file_id;
    if (!func_0200b564(file, 6))
        return 0;

    file->stat |= 0x10;
    file->stat &= ~0x20u;
    return 1;
}

/* FS_LoadOverlayImage: open the overlay's ROM file, compute its binary size,
 * clear the overlay image area, read the image into ram_address and close the
 * handle. Returns 0 if opening or reading the full size fails. Reproduces the
 * public NitroSDK FS_overlay.c body. Evidence: the 0x48-byte local FSFile,
 * func_0200c230 id build, func_0200bcf8 open, func_0200c1d8/c1f4 helpers and
 * func_0200bf04 read against the size at 0x0200c44c. */
int func_0200c44c(Unk0200a528OverlayInfo *info)
{
    Unk0200a528File file;
    Unk0200a528FileId id;
    s32 size;

    func_0200ba88(&file);
    func_0200c230(&id, (Unk0200a528PairSource *)info);
    if (!func_0200bcf8(&file, id))
        return 0;

    size = (s32)func_0200c1d8((Unk0200a528Work *)info);
    func_0200c1f4((Unk0200a528Work *)info);
    if (func_0200bf04(&file, info->ram_address, (u32)size) != size) {
        func_0200bdb0(&file);
        return 0;
    }
    func_0200bdb0(&file);
    return 1;
}

/* DGT_Hash2CalcHmac: build the SHA-1 HMAC descriptor (20-byte digest, 64-byte
 * block, a local DGT_Hash2 context, a local inner-digest buffer and the
 * reset/update/digest callbacks) and run HmacCalc (func_0200cc38). Reproduces
 * the public NitroSDK DGT Hash2 HMAC body. Evidence: the 28-byte template copy,
 * the three callback relocations func_0200c804/0200c854/0200c9a8 and the
 * func_0200cc38 call at 0x0200cba4. */
void func_0200cba4(void *digest, void *bin_ptr, s32 bin_len, void *key_ptr, s32 key_len)
{
    Unk0200a528Hash2Context context;
    u8 inner_digest[20];
    Unk0200a528HmacContext hmac = { 20, 64 };

    hmac.context = &context;
    hmac.inner_digest = inner_digest;
    hmac.reset = (void (*)(Unk0200a528Hash2Context *))func_0200c804;
    hmac.update = func_0200c854;
    hmac.digest = func_0200c9a8;
    func_0200cc38(digest, bin_ptr, bin_len, key_ptr, key_len, &hmac);
}

/* FSi_CompareDigest: clear a 20-byte digest, copy the SDK HMAC key through
 * func_02008904, compute the overlay HMAC with the key/length pair stored at
 * data_0213ce64 and compare the result word-by-word with the expected digest.
 * Returns 1 only when all 20 bytes match. Reproduces the public NitroSDK
 * FS_overlay.c body. Evidence: the 20-byte clear, 64-byte key copy from
 * data_0213ce64, HMAC call func_0200cba4 and 4-byte comparison loop at
 * 0x0200c4dc. */
int func_0200c4dc(const u8 *spec_digest, void *src, int len)
{
    int i;
    u8 digest[20];
    u8 digest_key[64];

    func_02008848(digest, 0, sizeof(digest));
    func_02008904(data_0213ce64.key, digest_key, data_0213ce64.key_len);
    func_0200cba4(digest, src, len, digest_key, (s32)data_0213ce64.key_len);

    for (i = 0; i < sizeof(digest); i += sizeof(u32)) {
        if (*(const u32 *)(digest + i) != *(const u32 *)(spec_digest + i))
            break;
    }
    return i == sizeof(digest);
}
