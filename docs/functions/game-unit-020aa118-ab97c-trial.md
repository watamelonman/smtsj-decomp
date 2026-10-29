# func_020ab97c: unmatched reconstruction trial

M1-T1085 attempt 2. This is scratch material, **not a completed C match**.
Measured with the configured mwccarm 2.0/sp1p5 and full objdiff report:
89.74512%, 4072 compiled bytes. The original delink remains authoritative.
The code below appends to `src/game/unit_020aa118.c` for a local trial; it
reuses that TU's private types and declarations. Extract the fenced C into
a temporary file, concatenate the TU followed by that file, then run
`python3 tools/hand/cmp.py func_020ab97c /tmp/trial.c -v`.
For the recorded score, temporarily append to the owning TU, run `ninja`
and `./objdiff-cli report generate -o /tmp/trial-report.json`, then remove
the trial body. No compiler/configuration override is needed. Do not retain
this body in production until instructions and relocations match at 100%.

```c
/* Reconstruction trial only: not linked; not a verified match. Borrowed records
 * and context configure node amounts and deferred state. Evidence: 020ab97c. */
int func_0204a120(u32 *record, int mode);
int func_0204a140(u32 *record, int mode);
u32 func_0204a178(u32 *record, int mode);
u32 func_0204a200(u32 *record, int mode);
u32 func_0204a218(u32 *record, int mode);
int func_020b00c0(u32 *source, u32 *target, int base, int scale, u32 operation);
int func_020b017c(u32 *source, u32 *target, int scale, u32 operation);
int func_020afdf8(u32 *source, u32 *target);
int Unk0b0b5c_Unk_0b0c78(u32 *record, int value);
int Unk0b0b5c_Unk_0b0cf4(u32 *record, int value);
void Unk0afc28_Unk_0afc28(Unk0aa118Work *w, int value);
void func_020afc80(Unk0aa118Work *w, u32 id, int value);
void Unk0afc28_Unk_0afc38(Unk0aa118Work *w, void *state);
/* Preserve the signed Q12 narrowing between the two shifts. */
static inline int TrialAb97cScale(int amount, int scale)
{
    return (int)(((s64)(amount << 12) * scale + 0x800) >> 12) >> 12;
}
void func_020ab97c(Unk0aa118Work *w, Unk0aa118Node *node,
    u8 *context, u32 id, u32 *entry, int mode)
{
    u32 *source = (u32 *)func_02044ec4(id);
    u32 *target = (u32 *)func_02044ec4(entry[0]);
    u32 operation, value, kind, modifier, chance;
    u32 count = 1;
    int base, scale, state;
    int critical = context == 0;
    int useBase = 1;
    if (func_0204abd8(target, 0)) {
        node->flags.bits.kind = 0;
        return;
    }
    if (func_0204abd8(source, 0)) {
        if (!context || ((FIELD(u32, context, 0x24) << 23) >> 28) != 5) {
            node->flags.bits.kind = 0;
            return;
        }
    }
    node->flags.bits.kind = 3;
    node->unk_0004 = target[0];
    node->unk_0008 = 0;
    if (context) {
        if ((FIELD(u32, context, 0x34) << 16) >> 25) node->flags.bits.kind = 9;
        if ((FIELD(u32, context, 0x34) << 23) >> 31) node->flags.bits.kind = 8;
        base = func_0204a120(source, (FIELD(u32, context, 0x24) << 20) >> 31);
        scale = func_0200219c(FIELD(u16, context, 0x28) << 12, 0x64000);
        operation = (FIELD(u32, context, 0x24) << 15) >> 27;
        chance = context[0x2a];
        if (chance == 254) chance = Unk0aa118_Unk_0ab930(context, (u32)target);
        if ((FIELD(u32, context, 0x34) << 8) >> 31) {
            if (((target[0] >> 16) & 255) == 1 && FIELD(u16, target, 0x1d8) == 0) chance = 0;
        }
        kind = context[0x2b];
        switch (kind) {
        case 12: break;
        case 13: case 14: kind = 2; break;
        case 15: case 16: break;
        }
        value = context[0x2c];
        modifier = context[0x2d];
        if (value == 254) value = Unk0aa118_Unk_0ab930(context, (u32)target);
        if ((FIELD(u32, context, 0x34) << 8) >> 31) {
            if (((target[0] >> 16) & 255) == 1 && FIELD(u16, target, 0x1d8) == 0) value = 0;
        }
        if (context[0x23] == 1) useBase = 0;
        if (((FIELD(u32, context, 0x24) << 23) >> 28) == 0) {
            u32 high = (FIELD(u32, context, 0x24) << 7) >> 28;
            if (high >= 1) {
                count = (FIELD(u32, context, 0x24) << 11) >> 28;
                if (high != count) count += func_02050074(0, high - count);
            }
        }
    } else {
        int alternate = mode == 7;
        u32 high, range;
        base = func_0204a120(source, alternate);
        scale = func_0200219c(func_0204a140(source, alternate) << 12, 0x64000);
        operation = func_0204a160(source, alternate);
        chance = func_0204a178(source, alternate);
        kind = func_0204a1e8(source, alternate);
        value = func_0204a200(source, alternate);
        modifier = func_0204a218(source, alternate);
        high = func_0204a190(source, alternate);
        count = high;
        range = func_0204a1d0(source, alternate);
        if (range == 6) count = 1;
        else if (range == 0 && high >= 1) {
            u32 low = func_0204a1b0(source, alternate);
            if (low != high) {
                if (low < high) { count = low; low = high; }
                count += func_02050074(0, low - count);
            }
        }
    }
    {
        u8 *global = (u8 *)Unk044904_Get_data_0215ee98();
        scale = (int)(((s64)scale * FIELD(s32, global, ((id >> 16) & 255) == 1 ? 0x44 : 0x48) + 0x800) >> 12);
    }
    node->unk_0080 = operation;
    state = func_020ab374(target, Unk0afc28_Unk_0afcd4(operation), kind == 1);
    if (!state) state = func_02049f6c(target, Unk0afc28_Unk_0afcd4(operation));
    while (count--) {
        Unk0aa118Amount *amount = (Unk0aa118Amount *)((u8 *)node + 12) + node->unk_0008++;
        int handled = 0;
        if (operation <= 1) amount->flags.raw |= 64;
        else amount->flags.raw &= ~64U;
        if (!Unk0aa118_Unk_0ab4f4(chance, (u32)source, (u32)target, state)) amount->flags.raw |= 4;
        if (context && !(amount->flags.bits.blocked)) {
            if ((FIELD(u32, context, 0x34) << 15) >> 31) {
                amount->value = func_02049d80(target, 0);
                amount->value -= func_0204ab98(target) + 1;
                handled = 1;
            }
            if ((FIELD(u32, context, 0x34) << 16) >> 25) {
                int percent;
                node->flags.bits.kind = 9;
                percent = FIELD(s32, (u8 *)Unk02e000_GetWorkArea(), 0x344) * ((FIELD(u32, context, 0x34) << 16) >> 25);
                amount->value = FIELD(s32, (u8 *)Unk02e000_GetWorkArea(), 0x344) - percent / 100;
                handled = 1;
            }
            if ((FIELD(u32, context, 0x34) << 23) >> 31) {
                node->flags.bits.kind = 8;
                amount->value = func_02049d80(target, 1) / 2;
                handled = 1;
            }
        }
        if (!handled && !(amount->flags.bits.blocked)) {
            if (state == 1) node->flags.raw |= 1024;
            else if (useBase) {
                amount->value = func_020b00c0(source, target, base, scale, operation);
                if (func_0204a67c(source, 18) == 1) {
                    amount->value = TrialAb97cScale(amount->value, 0x2333);
                    func_0204a688(source, 18);
                }
                if (func_0204a244(source) == 11) amount->value = TrialAb97cScale(amount->value, 0x2000);
            } else {
                amount->value = func_020b017c(source, target, scale, operation);
                if (func_0204a67c(source, 19) == 1) {
                    amount->value = TrialAb97cScale(amount->value, 0x2333);
                    func_0204a688(source, 19);
                } else if (func_0204a67c(source, 20) == 1) amount->value = TrialAb97cScale(amount->value, 0x1800);
            }
            if (critical && func_020afdf8(source, target)) {
                amount->flags.raw = (amount->flags.raw & ~1U) | 1;
                amount->value = TrialAb97cScale(amount->value, 0x1400);
            }
            amount->value = TrialAb97cScale(amount->value, func_02049fb4(source, operation));
            if (entry[1] == 2) amount->value = TrialAb97cScale(amount->value, 0x1800);
            if (context) {
                switch (FIELD(u32, context, 0x34) & 3) {
                case 1: if (Unk03e43c_Unk_03fa28() == 0) amount->value = TrialAb97cScale(amount->value, 0x1800); break;
                case 2: if (Unk03e43c_Unk_03fa28() == 8) amount->value = TrialAb97cScale(amount->value, 0x1800); break;
                }
                switch ((FIELD(u32, context, 0x34) << 25) >> 29) {
                case 1: if (func_0204add4(target) == 4) amount->value = TrialAb97cScale(amount->value, 0x2000); break;
                case 2: if (func_0204add4(target) == 1) amount->value = TrialAb97cScale(amount->value, 0x2000); break;
                case 3: if (func_0204add4(target) == 5) amount->value = TrialAb97cScale(amount->value, 0x2000); break;
                }
                if ((FIELD(u32, context, 0x34) << 24) >> 31) {
                    if ((FIELD(u8, source, 0x282) & 4) || (Unk044904_Unk_045460((source[0] >> 16) & 255) && !FIELD(u16, (u8 *)Unk044904_Get_data_0215ee98(), 0x38)))
                        amount->value = TrialAb97cScale(amount->value, 0x2000);
                }
                if (!(node->flags.raw & 1024)) {
                    if (context[0x38]) {
                        int value;
                        amount->value = Unk0b0b5c_Unk_0b0c78(target, amount->value);
                        value = amount->value * context[0x38] / 100;
                        if (amount->value != 0 && value <= 0) value = 1;
                        if (w->unk_0008 & 1) { w->unk_0080 += value; w->unk_0008 |= 2; }
                        else { node->unk_0070 += value; node->flags.raw |= 16384; }
                    }
                    if (context[0x39]) {
                        int value;
                        if (!context[0x38]) amount->flags.bits.mode = 1;
                        else {
                            amount[1] = *amount;
                            amount++;
                            node->unk_0008++;
                            amount->flags.bits.mode = 2;
                        }
                        amount->value = Unk0b0b5c_Unk_0b0cf4(target, amount->value);
                        value = amount->value * context[0x39] / 100;
                        if (amount->value != 0 && value <= 0) value = 1;
                        FIELD(s32, node, 0x74) += value;
                        node->flags.raw |= 32768;
                    }
                }
            }
            switch (state) {
            case 2:
                if (!func_0204a7f4(target, 0)) {
                    amount->flags.raw |= 2;
                    if (((source[0] >> 16) & 255) == 1 && !func_0204a7f4(source, 8) && ((source[0] >> 16) & 255) != ((target[0] >> 16) & 255)) Unk0aa118_AddUniqueId(target[0]);
                }
                break;
            case 3: node->flags.raw |= 512; Unk0afc28_Unk_0afc28(w, amount->value); amount->value = 0; break;
            case 4: node->flags.raw |= 2048; func_020afc80(w, node->unk_0004, amount->value); amount->value = 0; break;
            }
            if (!func_0204a7f4(source, 8) && operation <= 1 && ((source[0] >> 16) & 255) != ((target[0] >> 16) & 255)) {
                switch (state) {
                case 0: case 2: case 5: {
                    u16 *ids = (u16 *)func_0204a0d8(target);
                    int i;
                    for (i = 0; i < 6; i++) {
                        u8 *ctx;
                        if (!ids[i]) continue;
                        ctx = (u8 *)func_020cb21c(ids[i]);
                        if (!ctx || !ctx[0x24]) continue;
                        if (func_02050074(0, 99) < ctx[0x24]) {
                            FIELD(u16, target, 0x290) = FIELD(u16, ctx, 0x20);
                            func_0204a780(target, 8);
                            FIELD(u16, target, 0x292) = 1;
                            break;
                        }
                    }
                    break;
                }
                }
            }
        }
        if (!func_0204a7f4(source, 8) && context && func_0204a0e8(target, 407)) {
            switch (operation) {
            case 2: case 3: case 4: case 5: case 6: case 7: case 18:
                FIELD(u16, target, 0x290) = 407;
                func_0204a780(target, 9);
                FIELD(u16, target, 0x292) = 1;
                break;
            }
        }
        if (!func_020ab62c(node, id, node->unk_0008 - 1) && !(node->flags.raw & 256) && !(node->flags.raw & 1024) && !(node->flags.raw & 2048) && !(amount->flags.bits.blocked)) {
            if (kind && !node->unk_0064) {
                u32 selected;
                if (node->flags.raw & 512) {
                    if (kind == 10) kind = 0;
                    else kind = func_020ab54c(kind, value, operation, target, source);
                    selected = target[0];
                } else {
                    kind = func_020ab54c(kind, value, operation, source, target);
                    selected = source[0];
                }
                node->flags.raw |= 4096;
                if (kind) {
                    Unk0afc28_Unk_0b0930(&node->unk_0064, selected, modifier, kind);
                    if (node->flags.raw & 512) Unk0afc28_Unk_0afc38(w, &node->unk_0064);
                    else func_020ab62c(node, id, -1);
                } else node->flags.raw |= 262144;
            }
            if (context && func_020aefc4(id, node, context)) { node->flags.raw |= 8192; node->flags.raw &= ~262144U; }
        }
        if (func_0204abd8(target, 0)) break;
    }
    if (node->unk_0008 == 1 && (FIELD(u32, node, 0x10) & 4)) node->flags.raw |= 256;
    func_020ab4d4(id, operation);
    if (node->flags.raw & 16384) {
        node->unk_0070 = Unk0b0b5c_Unk_0b0c30(source, node->unk_0070);
        func_0204ab58(source, -node->unk_0070);
    }
    if (node->flags.raw & 32768) {
        FIELD(s32, node, 0x74) = Unk0b0b5c_Unk_0b0cac(source, FIELD(s32, node, 0x74));
        func_0204aad4(source, -FIELD(s32, node, 0x74));
    }
}
```
