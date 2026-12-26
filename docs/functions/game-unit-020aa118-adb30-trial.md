# func_020adb30: unmatched reconstruction trial

M1-T1085 attempt 2. This is scratch material, **not a completed C match**.
Measured with the configured mwccarm 2.0/sp1p5 and full objdiff report:
96.38602%, 1336 compiled bytes. The original delink remains authoritative.
Attempt 3 established that the target uses mwccarm 2.0/sp2p2 or later: under
sp2p2/sp2p3/sp2p4 this same source compiles to the original 1316 bytes and the
original fixed-point chains. The pinned sp1p5 build emits an extra dead
high-word `mla` in each Q12 multiply, so 100% is unreachable without changing
`config/toolchain.toml` (protected; see the main function document). Manual
unsigned-product plus sign-correction source works under sp1p5 only with a
runtime 32-bit scale; inlining the literal 0x1800/0xc00/0xb33 constants makes
sp1p5 emit the dead high-word `mla` again. A switch/phi constant route removes
it but adds compare/branch instructions absent from the target.
The code below appends to `src/game/unit_020aa118.c` for a local trial; it
reuses that TU's private types and declarations. Extract the fenced C into
a temporary file, concatenate the TU followed by that file, then run
`python3 tools/hand/cmp.py func_020adb30 /tmp/trial.c -v`.
For the recorded score, temporarily append to the owning TU, run `ninja`
and `./objdiff-cli report generate -o /tmp/trial-report.json`, then remove
the trial body. No compiler/configuration override is needed. Do not retain
this body in production until instructions and relocations match at 100%.

```c
/* Reconstruction trial: source and global slots are borrowed. The work owns
 * temporary kind-three nodes until provider processing and release. */
int func_0204a968(u32 *record, int query);
void Unk118b04_Unk_118e50(int first, int second);
int func_020b0234(u32 *source, u32 *target);
void func_0204f364(int value, u32 id, int mode);
typedef struct TrialAdb30Slots { u8 pad[0x64]; u32 *slots[10]; } TrialAdb30Slots;
typedef struct TrialAdb30Suffix { u8 pad[0x84]; u32 ids[10]; } TrialAdb30Suffix;
int func_020adb30(u32 *request)
{
    u32 *owner = (u32 *)Unk044904_Unk_04509c();
    u32 *source;
    int classification, category, count, index;
    u32 ids[10];
    Unk0aa118Work *w;
    u32 table;
    s16 *values;
    int all;
    if (owner[6] == 0) return 0;
    all = 1;
    for (index = 0; index < (int)owner[6]; index++) {
        if (!func_0204abd8((u32 *)func_02044ec4(owner[index]), 0)) all = 0;
    }
    if (all) return 0;
    if (func_020b081c(1) || func_020b081c(2)) return 0;
    source = (u32 *)func_02044ec4(request[0]);
    classification = func_0204add4(source);
    category = (source[0] >> 16) & 255;
    count = 0;
    func_02008848(ids, 0, 40);
    for (index = 0; index < 10; index++) {
        u32 *record = ((TrialAdb30Slots *)Unk044904_Get_data_0215ee98())->slots[index];
        if (record && category == ((record[0] >> 16) & 255) && request[0] != record[0] && !func_0204a968(record, 0) && classification == func_0204add4(record)) ids[count++] = record[0];
    }
    if (count == 0) return 0;
    FIELD(u16, source, 0x1e4)++;
    for (index = 0; index < count; index++) {
        u32 *record = (u32 *)func_02044ec4(ids[index]);
        if (record) FIELD(u16, record, 0x1e4)++;
    }
    for (index = 0; index < (int)owner[6]; index++) {
        u32 *record = (u32 *)func_02044ec4(owner[index]);
        if (record) FIELD(u16, record, 0x1e4)++;
    }
    Unk118b04_Unk_118e50(3, 1);
    func_0204f0d4();
    w = (Unk0aa118Work *)Unk0aa118_Unk_0afb64(source[0]);
    w->unk_0008 |= 4;
    switch (classification) {
    case 1: w->unk_0008 = (w->unk_0008 & ~224U) | 32; break;
    case 4: w->unk_0008 = (w->unk_0008 & ~224U) | 64; break;
    case 5: w->unk_0008 = (w->unk_0008 & ~224U) | 96; break;
    }
    table = Unk0aa118_GetTableD2f4((w->unk_0008 << 24) >> 29, count);
    values = (s16 *)func_020af85c((w->unk_0008 << 24) >> 29, count);
    category = (source[0] >> 16) & 255;
    if (category == 1) category = 2;
    else if (category == 2) category = 1;
    else category = 0;
    w->unk_0010 = Unk0aa118_Unk_0af8d8(category, table, 0);
    w->unk_0008 |= 16;
    FIELD(s32, w, 0x90) = count;
    for (index = 0; index < FIELD(s32, w, 0x90); index++) ((TrialAdb30Suffix *)w)->ids[index] = ids[index];
    for (index = 0; index < (int)owner[6]; index++) {
        u32 *record = (u32 *)func_02044ec4(owner[index]);
        if (!func_0204abd8(record, 0)) {
            Unk0aa118Node *node = Unk0aa118_Unk_0afb90(w);
            int total = 0;
            int j = 0;
            int slot;
            Unk0aa118Amount *amounts;
            node->flags.bits.kind = 3;
            node->unk_0004 = record[0];
            node->unk_0080 = 18;
            slot = node->unk_0008++;
            amounts = (Unk0aa118Amount *)((u8 *)node + 12);
            for (; j < FIELD(s32, w, 0x90); j++) {
                u32 *other = (u32 *)func_02044ec4(((TrialAdb30Suffix *)w)->ids[j]);
                int value = func_020b0234(other, record) << 12;
                if (func_0204a0e8(other, 402)) value = (int)(((s64)value * (u32)0x1800 + 0x800LL) >> 12);
                total += value;
            }
            if (FIELD(s32, w, 0x90) == 2) total = (int)(((s64)total * (u32)0xc00 + 0x800LL) >> 12);
            else if (FIELD(s32, w, 0x90) == 3) total = (int)(((s64)total * (u32)0xb33 + 0x800LL) >> 12);
            amounts[slot].value = total >> 12;
            func_020ab62c(node, request[0], 0);
            if (values) {
                for (j = 0; j < 3; j++) {
                    if (values[j] >= 0) func_0204f364(values[j], record[0], 0);
                }
            }
        }
    }
    Unk0aa118_Unk_0ab8f8((u32)w);
    func_0209fd64(w);
    func_020afbdc(w);
    return 1;
}
```
