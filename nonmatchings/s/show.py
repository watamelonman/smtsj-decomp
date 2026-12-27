"""Print the differing instructions for a standalone candidate (argv[1])."""
import os, sys, re, subprocess
sys.path.insert(0, os.getcwd() + '/tools/hand')
from hl import *
fn = 'func_020c8ce0'; a = BYNAME[fn][0]; n = size(fn) // 4
obj, err = compile_(open(sys.argv[1]).read())
if not obj: sys.exit(err)
words, rel = funcbytes(obj, fn)
print(compare(fn, obj))
T = [t for _, _, t in dis(a, n * 4)]
o = subprocess.run(['arm-none-eabi-objdump', '-dz', obj], capture_output=True, text=True).stdout
B, on = [], False
for l in o.splitlines():
    if re.match(r'[0-9a-f]+ <', l): on = f'<{fn}>' in l; continue
    if on and re.match(r'\s+[0-9a-f]+:\t', l): B.append(l.split('\t', 2)[-1].split('@')[0].split(';')[0].strip())
for i in range(min(n, len(words), len(B))):
    if i not in rel and words[i] != W(a + 4 * i): print(i, T[i], '|', B[i])
