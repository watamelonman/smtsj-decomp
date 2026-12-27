"""Random hill-climb over source choices for func_020c8ce0 (scratch, delete after)."""
import os, sys, random, subprocess, time, threading, shutil, pickle
sys.path.insert(0, os.getcwd() + '/tools/hand')
from hl import *

fn = 'func_020c8ce0'; a = BYNAME[fn][0]; n = size(fn) // 4
TW = [W(a + 4 * i) for i in range(n)]

D = dict(
    l1=['helper', 'main', 'iter'], l2=['helper', 'main', 'iter', 'with3'], l3=['main', 'helper', 'iter', 'iter2'],
    r1=['cur', 'idx', 'per'], r2=['cur', 'idx', 'per'], init1=list(range(5)), init2=list(range(5)),
    loads=['main', 'inside'], off=['imp', 'struct', 'exp', 'ptrmul', 'mode'], form=['for', 'while', 'do'],
    order=list(range(720)), slot=['int', 'long', 's32', 'u32', 'register int'], cnt=['int', 's32', 'long', 'u32'],
    word=['raw', 'bits', 'u16', 'mask', 'direct'], map=['inl', 'tern', 'ifelse', 'inl2', 'minus', 'pre'],
    area=['struct', 'arith', 'getter', 'ptr', 's8tmp'], path=['block', 'func', 'first'],
    res=['entry', 'u16', 'common', 'direct'], store=['idx', 'ptr', 'setter', 'tmp'], skip=['continue', 'goto', 'nest'],
    branch=['if', 'not'], arg=['u8', 'res'], sprintf=['fixed', 'var'], s3=['work', 'none', 'mode'],
    a1428=['int', 'u16', 'u32'], rec=['int', 'u32'], j3=['own', 'j', 'i'], battle=['direct', 'local', 'getter'],
)

LD = ['    work->unk_0180 = func_0205dcd4(data_021505ac, mode);\n    work->unk_0184 = func_0205c2c4(data_021505c0);\n',
      '    work->unk_0188 = func_0205dcd4(data_021505d4, mode);\n    work->unk_018c = func_0205c2c4(data_021505e8);\n']
INIT = ['int i, j;', 'int i = 0, j = 0;', 'int j = 0, i = 0;', 'int j;\n    int i;', 's32 j = 0;\n    s32 i = 0;']

def inner(k, rec):
    if k == 1:
        return ('func_020614b0(&R.unk_005c);\nfor (j = 0; j < 2; j++) {\nR.handles[j] = func_0205c3c0();\n'
                'func_0205c3fc(R.handles[j], work->unk_0180, work->unk_0184);\nfunc_0205c408(R.handles[j], j);\n'
                'func_0205c6e0(R.handles[j]);\n}\n').replace('R.', rec)
    return ('for (j = 0; j < 2; j++) {\nR.effects[j] = func_0205c3c0();\n'
            'func_0205c3fc(R.effects[j], work->unk_0188, work->unk_018c);\nfunc_0205c408(R.effects[j], j + 2);\n}\n').replace('R.', rec)

def loop12(k, c, placement):
    """-> (helper text, main text, main decls)"""
    r = c['r%d' % k]; init = INIT[c['init%d' % k]]
    rec = 'work->records[i].' if r == 'idx' else 'record->'
    tail = 'func_020c85c8(arg, i, 1);\n' if k == 1 else ''
    load = LD[k - 1]
    if placement == 'iter':
        iv = init.split(';')[0]
        h = 'static inline void one%d(Res *work, Rec *record)\n{\n    int j;\n%s}\n' % (k, inner(k, 'record->'))
        body = 'one%d(work, %s);\n' % (k, 'record' if r == 'cur' else '&work->records[i]') + tail
        dec = ['int i;'] + (['Rec *record;'] if r == 'cur' else [])
    else:
        body = inner(k, rec) + tail
        dec = [init] + ([] if r == 'idx' else ['Rec *record;'])
        h = ''
    pre = ''
    if r == 'cur':
        pre = 'record = work->records;\n'; body += 'record++;\n'
    if r == 'per':
        body = 'record = &work->records[i];\n' + body
    loop = '%sfor (i = 0; i < 4; i++) {\n%s}\n' % (pre, body)
    return h, load, loop, dec

def build(c):
    off = c['off']; cn = 'i'; sl = 'slot'
    if c['j3'] == 'j': sl = 'j'
    if c['j3'] == 'i': sl, cn = 'i', 'n'
    helpers = ''
    types = ('typedef struct Ent { u32 word; u8 p0[0x1d4]; u16 res; u8 p1[0x106]; } Ent;\n'
             'typedef struct EntB { u32 id:16, type:8, hi:8; } EntB;\n'
             'typedef struct Bat { u8 pad[0x36c]; Ent entries[12]; } Bat;\n')
    # battle branch
    base = 'Unk044904_Get_data_0215ee98()'
    if c['battle'] == 'getter':
        types += 'static inline u8 *getBat(void) { return Unk044904_Get_data_0215ee98(); }\n'; base = 'getBat()'
    b = ''
    if c['battle'] == 'local':
        b += 'u8 *bat = %s;\n' % base; base = 'bat'
    if off == 'struct':
        ent = '&((Bat *)%s)->entries[%s]' % (base, cn)
    else:
        o = {'imp': cn + ' * 0x2e0', 'exp': 'off', 'mode': 'mode', 'ptrmul': '0x2e0 * ' + cn}[off]
        ent = '%s + 0x36c + %s' % (base, o)
    b = ('u32 word;\n' if c['word'] not in ('bits', 'direct') else '') + b
    b += 'entry = (u8 *)(%s);\n' % ent
    w = c['word']
    if w == 'bits':
        cond, ident = '((EntB *)entry)->type != 1', '((EntB *)entry)->id'
    elif w == 'direct':
        cond, ident = '((*(u32 *)entry >> 16) & 0xff) != 1', '((*(u32 *)entry << 16) >> 16)'
    else:
        b += 'word = *(u32 *)entry;\n'
        cond = {'mask': '(word & 0xff0000) != 0x10000', 'u16': '(u8)(word >> 16) != 1'}.get(w, '((word >> 16) & 0xff) != 1')
        ident = {'u16': '(u16)word', 'mask': '(word & 0xffff)'}.get(w, '((word << 16) >> 16)')
    m = c['map']
    if m == 'inl': mp = 'S = Unk0c855cSlot(%s);\n' % ident
    elif m == 'tern': mp = 'S = (u16)%s >= 100 ? (u16)%s - 100 : (u16)%s - 1;\n' % (ident, ident, ident)
    elif m == 'ifelse': mp = 'if ((u16)%s >= 100) S = (u16)%s - 100; else S = (u16)%s - 1;\n' % (ident, ident, ident)
    elif m == 'inl2':
        types += 'static inline int slot2(u16 id) { if (id >= 100) return id - 100; return id - 1; }\n'
        mp = 'S = slot2(%s);\n' % ident
    elif m == 'minus': mp = 'S = (u16)%s - ((u16)%s >= 100 ? 100 : 1);\n' % (ident, ident)
    else:
        mp = '{ u16 id = %s; S = id >= 100 ? id - 100 : id - 1; }\n' % ident
    # area branch
    ar = c['area']; ab = ''
    if ar == 'struct': ab = 'S = ((Area *)Unk02e000_GetWorkArea())->resources[%s];\n' % cn
    elif ar == 'arith': ab = 'S = *(s8 *)(Unk02e000_GetWorkArea() + %s + 0x348);\n' % cn
    elif ar == 'ptr': ab = 'S = ((s8 *)(Unk02e000_GetWorkArea() + 0x348))[%s];\n' % cn
    elif ar == 's8tmp': ab = '{ s8 v = ((Area *)Unk02e000_GetWorkArea())->resources[%s]; S = v; }\n' % cn
    else:
        types += 'static inline int areaSlot(int k) { return ((Area *)Unk02e000_GetWorkArea())->resources[k]; }\n'
        ab = 'S = areaSlot(%s);\n' % cn
    skip = {'continue': 'continue', 'goto': 'goto next', 'nest': 'continue'}[c['skip']]
    if c['l3'].startswith('iter'): skip = 'return'
    neg = '(int)S < 0'
    rs = c['res']
    brid = '*(u16 *)(entry + 0x1d8)' if off != 'struct' else '((Ent *)entry)->res'
    arid = 'Unk02e000_GetAreaRecord(S)[0x1b]'
    if rs == 'entry':
        bb = 'entry = func_020a1428(%s);\n' % brid; aa = 'entry = func_020a1428(%s);\n' % arid; use = '*(u16 *)(entry + 0x60)'; com = ''
    elif rs == 'u16':
        bb = 'value = *(u16 *)(func_020a1428(%s) + 0x60);\n' % brid; aa = 'value = *(u16 *)(func_020a1428(%s) + 0x60);\n' % arid; use = 'value'; com = ''
    elif rs == 'common':
        bb = 'data = func_020a1428(%s);\n' % brid; aa = 'data = func_020a1428(%s);\n' % arid; use = '*(u16 *)(data + 0x60)'; com = ''
    else:
        bb = 'entry = func_020a1428(%s);\n' % brid; aa = 'entry = func_020a1428(%s);\n' % arid; use = '((u16 *)entry)[0x30]'; com = ''
    st = c['store']
    call = 'func_02051610(path)'
    if st == 'idx': s = 'work->resources[S] = %s;\n' % call
    elif st == 'ptr': s = '*(work->resources + S) = %s;\n' % call
    elif st == 'tmp': s = '{ u32 h = %s; work->resources[S] = h; }\n' % call
    else:
        types += 'static inline void setRes(Res *w, int k, u32 v) { w->resources[k] = v; }\n'
        s = 'setRes(work, S, %s);\n' % call
    battle = b + 'if (%s) %s;\n' % (cond, skip) + mp + bb
    area = ab + 'if (%s) %s;\n' % (neg, skip) + aa
    if c['branch'] == 'if':
        br = 'if (BattleTask_Unk_0481d4()) {\n%s} else {\n%s}\n' % (battle, area)
    else:
        br = 'if (!BattleTask_Unk_0481d4()) goto area;\n{\n%s}\ngoto done;\narea:\n%sdone:\n' % (battle, area)
    body = br + 'func_02013c3c(path, data_021505fc, %s);\n' % use + s
    body = body.replace('S', sl) if False else __import__('re').sub(r'\bS\b', sl, body)
    # declarations for loop 3
    d3 = {'entry': 'u8 *entry;'}
    if sl == 'slot': d3['slot'] = c['slot'] + ' slot;'
    if off == 'exp': d3['off'] = 'int off;'
    if rs == 'u16': d3['value'] = 'int value;'
    if rs == 'common': d3['data'] = 'u8 *data;'
    if c['path'] != 'block': d3['path'] = 'char path[0x40];'
    else: body = 'char path[0x40];\n' + body
    step = cn + '++' + (', off += 0x2e0' if off == 'exp' else (', mode += 0x2e0' if off == 'mode' else ''))
    start = cn + ' = 0' + (', off = 0' if off == 'exp' else (', mode = 0' if off == 'mode' else ''))
    nxt = 'next:;\n' if c['skip'] == 'goto' and not c['l3'].startswith('iter') else ''
    def loop3(inside):
        if c['form'] == 'for':
            return 'for (%s; %s < 12; %s) {\n%s%s}\n' % (start, cn, step, inside, nxt)
        inc = step.replace(', ', ';\n') + ';\n'
        ini = start.replace(', ', ';\n') + ';\n'
        if c['skip'] != 'goto' and not c['l3'].startswith('iter'):
            return 'for (%s; %s < 12; %s) {\n%s}\n' % (start, cn, step, inside)
        if c['form'] == 'while':
            return '%swhile (%s < 12) {\n%s%s%s}\n' % (ini, cn, inside, nxt, inc)
        return '%sdo {\n%s%s%s} while (%s < 12);\n' % (ini, inside, nxt, inc, cn)
    # assemble
    h1, ld1, lp1, dec1 = loop12(1, c, c['l1'])
    h2, ld2, lp2, dec2 = loop12(2, c, 'helper' if c['l2'] == 'with3' else c['l2'])
    main, mdec, funcs = [], [], [types]
    def wrap(name, decls, text, params='Res *work, u8 *arg, int mode'):
        funcs.append('static inline void %s(%s)\n{\n%s%s}\n' % (name, params, ''.join('    %s\n' % x for x in decls), text))
    for k, h, ld, lp, dec, pl in ((1, h1, ld1, lp1, dec1, c['l1']), (2, h2, ld2, lp2, dec2, c['l2'])):
        funcs.append(h)
        if pl == 'with3': continue
        if pl == 'helper':
            if c['loads'] == 'inside': wrap('g%d' % k, dec, ld + lp); main.append('g%d(work, arg, mode);\n' % k)
            else: wrap('g%d' % k, dec, lp); main.append(ld + 'g%d(work, arg, mode);\n' % k)
        else:
            main.append(ld + lp); mdec += dec
    decl3 = [cnt_decl for cnt_decl in [c['cnt'] + ' ' + cn + ';']] + [c['slot'] + ' j;' for _ in [0] if sl == 'j'] + list(d3.values())
    random.Random(c['order']).shuffle(decl3)
    with3 = c['l2'] == 'with3'
    l3 = c['l3']
    if l3.startswith('iter'):
        inside_decl = [x for x in decl3 if x.split()[-1] not in (cn + ';', 'off;')]
        outer = [x for x in decl3 if x not in inside_decl]
        ps = ['Res *work', 'int %s' % cn] + (['int off'] if off == 'exp' else []) + (['int mode'] if off == 'mode' else [])
        args = ['work', cn] + (['off'] if off == 'exp' else []) + (['mode'] if off == 'mode' else [])
        if l3 == 'iter2': ps.reverse(); args.reverse()
        wrap('one3', inside_decl, body, ', '.join(ps))
        text = loop3('one3(%s);\n' % ', '.join(args))
        decl3 = outer
    else:
        text = loop3(body)
    if with3:
        names = set()
        decls = []
        for x in dec2 + decl3:
            got = set(__import__('re').findall(r'\b(i|j|n)\b', x))
            if got & names: continue
            names |= got; decls.append(x)
        pre = ld2 if c['loads'] == 'inside' else ''
        wrap('g23', decls, pre + lp2 + text)
        main.append(('' if pre else ld2) + 'g23(work, arg, mode);\n')
    elif l3 == 'helper':
        wrap('g3', decl3, text, {'work': 'Res *work', 'none': 'Res *work, u8 *arg, int mode', 'mode': 'Res *work, int mode'}[c['s3']])
        main.append('g3(%s);\n' % {'work': 'work', 'none': 'work, arg, mode', 'mode': 'work, mode'}[c['s3']])
    else:
        mdec += decl3; main.append(text)
    seen, decls = set(), []
    for x in mdec:
        names = set(__import__('re').findall(r'\b(i|j|n|off|slot|record|entry|value|data|path)\b', x))
        if names & seen: continue
        seen |= names; decls.append(x)
    random.Random(c['order'] + 1).shuffle(decls)
    if c['arg'] == 'u8':
        head = 'void func_020c8ce0(u8 *arg, int mode)\n{\n    Res *work = (Res *)arg;\n'
    else:
        head = 'void func_020c8ce0(Res *work, int mode)\n{\n'
        main = [x.replace('(work, arg, mode)', '(work, (u8 *)work, mode)') for x in main]
    src = ''.join(funcs) + head + ''.join('    %s\n' % x for x in decls) + 'data_02176bbc = work;\n' + ''.join(main)
    src += ('work->display = func_020629ac(3, 3, 0, 0);\nfunc_02061e98(work->display, 0x10, 1);\n'
            'func_020c8b18((u8 *)work);\n}\n')
    if c['arg'] == 'res':
        src = src.replace('func_020c85c8(arg,', 'func_020c85c8((u8 *)work,')
    return src

PRE = open('nonmatchings/s/pre.h').read()

def preamble(c):
    p = PRE
    if c['sprintf'] == 'var':
        p = p.replace('void func_02013c3c(char *dst, const void *fmt, int value);', 'int func_02013c3c(char *dst, const void *fmt, ...);')
    p = p.replace('u8 *func_020a1428(int id);', 'u8 *func_020a1428(%s id);' % c['a1428'])
    if c['rec'] == 'u32':
        p = p.replace('void func_020c85c8(u8 *arg, int index,', 'void func_020c85c8(u8 *arg, u32 index,')
    return p

def evaluate(c, d):
    try:
        src = HDR + preamble(c) + build(c)
    except Exception as e:
        return 9999, ''
    open(d + '/t.c', 'w').write(src)
    if os.path.exists(d + '/t.o'): os.remove(d + '/t.o')
    r = subprocess.run(['nice', '-n', '10', SJ + '/tools/wibo', SJ + '/tools/mwccarm/2.0/sp1p5/mwccarm.exe', *FLAGS,
                        '-c', 't.c', '-o', 't.o'], capture_output=True, text=True, cwd=d)
    if r.returncode or not os.path.exists(d + '/t.o'): return 9999, r.stdout + r.stderr
    words, rel = funcbytes(d + '/t.o', fn)
    if not words: return 9999, 'nofn'
    score = sum(1 for i in range(min(n, len(words))) if i not in rel and words[i] != TW[i]) + 2 * abs(len(words) - n)
    if score == 0 and not compare(fn, d + '/t.o')[0]: score = 1
    return score, ''

best, pool, seen, lock = [999], [], set(), threading.Lock()
count = [0, 0]
seed = int(sys.argv[2]); limit = time.time() + int(sys.argv[1])

def worker(w):
    rng = random.Random(seed * 10 + w); d = 'nonmatchings/s/w%d' % w; os.makedirs(d, exist_ok=True)
    while time.time() < limit and best[0] > 0:
        with lock: parents = list(pool)
        if parents and rng.random() < 0.8:
            c = dict(rng.choice(parents)[1])
            for k in rng.sample(list(D), rng.choice((1, 1, 2, 2, 3, 5))): c[k] = rng.choice(D[k])
        else:
            c = {k: rng.choice(v) for k, v in D.items()}
        key = tuple(c[k] for k in D)
        if key in seen: continue
        seen.add(key)
        s, err = evaluate(c, d)
        with lock:
            count[0] += 1; count[1] += s == 9999
            if s == 9999 and count[1] == 1: open('nonmatchings/s/err.txt', 'w').write(err[-800:])
            if s < best[0]:
                best[0] = s; print('score', s, 'after', count, flush=True)
                open('nonmatchings/s/best.c', 'w').write(preamble(c) + build(c))
                pickle.dump(c, open('nonmatchings/s/best.pkl', 'wb'))
            if s < 9999:
                pool.append((s, c, rng.random())); pool.sort(key=lambda t: (t[0], -t[2] if rng.random() < 0.02 else t[2])); del pool[150:]

ts = [threading.Thread(target=worker, args=(w,)) for w in range(4)]
[t.start() for t in ts]; [t.join() for t in ts]
print('done: best', best[0], 'evaluated/errors', count)
