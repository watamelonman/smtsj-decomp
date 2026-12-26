# Post-completion audit handoff: Strange Journey (NDS) matching decompilation

This document is for the agent that takes over **after** the matching phase reaches 100%
(every function in the ROM rebuilt from C, byte for byte). It is self-contained: every
command below was checked against the repository it lives in. Run everything from the
repository root (`<repo-root>`). Paths are repo-relative unless they start with `~`.

---

## 0. Copy-paste starter prompt

~~~text
You are auditing the Strange Journey (NDS) matching decompilation in this repository after matching reached 100%.
Read docs/POST_COMPLETION_AUDIT_HANDOFF.md in full and follow it exactly, running Stage 1, Stage 2, Stage 3 and Stage 4 in order.
Gate every commit with the clean build, objdiff 100%, checksum and anticheat commands it lists; take no shortcuts and never weaken a gate, config or symbol file to make a check pass.
Work only in local commits under the anonymous git identity; never upload anything to decomp.me and never push to any remote.
Stop and ask the human for sign-off before any push, any public export push, or any force-push.
Finish by filling in the final sign-off report template at the end of the handoff.
~~~

---

## 1. Mission and non-negotiable invariants

**Mission.** Turn a 100% byte-matching decompilation into a clean, verified, human-readable
and publishable one:

1. Prove the match is real and complete, with no shortcuts (Stage 1).
2. Make the C readable and modifiable: real names, typed structs, honest uncertainty (Stage 2).
3. Triage leftover worker notes and write a real architecture document (Stage 3).
4. Refresh progress, audit privacy, build the public export, and stop for human sign-off (Stage 4).

### 1.1 Every commit is gated

Before each local commit, run the gate commands (details and caveats in Stage 1):

~~~sh
ninja -t clean && ninja
./objdiff-cli report generate -o build/report.json
python3 tools/checksum.py
FORGE_BASE=$(git rev-list --max-parents=0 HEAD) python3 tools/anticheat.py
python3 -m unittest discover -s tests -t . -q
~~~

These are the same commands the orchestrator's gates run (`forge.toml [gates.cmd]`:
`anticheat = "python3 tools/anticheat.py"`, `test = "python3 -m unittest discover -s tests -t . -q"`,
`match = "python3 tools/match_gate.py"`, `checksum = "python3 tools/checksum.py"`).
`tools/match_gate.py` only inspects C files changed since `$FORGE_BASE` (default `HEAD~1`) and
fails with "nothing was checked" when no C file changed, so for a whole-repo audit use the
full objdiff report as shown above. If you do use `tools/match_gate.py`, set
`FORGE_BASE` to the commit before your change.

A commit is allowed only if: the build succeeds, every unit and function in
`build/report.json` is at 100%, `tools/checksum.py` prints
`checksum: all artifacts byte-identical to the original`, anticheat exits 0, and the tests pass.
If a gate fails, fix the cause or revert your change. Never edit a gate, `config/**`,
`configure.py`, `objdiff.json` or the linker inputs to make a check pass.

### 1.2 Zero shortcuts

- No inline assembly (`asm`, `__asm__`, `asm void f()`), no `INCLUDE_ASM`, `INCLUDE_RODATA`,
  `GLOBAL_ASM`, `#pragma GLOBAL_ASM` or `.incbin`.
- No `NONMATCHING` / `NON_MATCHING` blocks, no `#if 0` hiding code, no stubs presented as matched.
- No raw byte/word arrays standing in for code (anticheat flags 16+ numeric literals in one initializer
  unless the opening line carries `// forge:data-ok <reason>`; real data tables are fine but must be reviewed).
- No optimizer-pragma fuzzing. `#pragma opt_*` and `#pragma peephole` must never be swept or
  guessed; invalid combinations can crash the compiler. Existing pragmas are audited in Stage 1.
- No objdiff or linker fudging: no match exceptions, no edited delink ranges, no edited
  relocations, no changed compiler flags.
- No hardcoded raw addresses where a symbol exists (see the shiftability test in Stage 1).

### 1.3 Human-readable, modifiable C

- Meaningful names for functions, globals, structs, fields and enums, following `docs/naming.md`.
- Typed structs instead of raw pointer arithmetic and magic offsets: `w->unk_007c`, not
  `*(u32 *)(p + 0x7c)`. Padding fields are `pad_XXXX[N]`.
- When the purpose is genuinely uncertain, keep a clearly neutral name
  (`UnkXXXXXX_Unk_<addr>`, `unk_<off>`, `data_<addr>`). A neutral name is correct; a guessed
  descriptive name without cited evidence is not.
- No hallucinated names. A descriptive name needs evidence (strings, callers, data use, a
  matching SDK/library symbol) stated in a comment.
- Names live in `config/arm9/symbols.txt` (plus the overlay/ITCM/DTCM symbol files) and must
  agree with the C sources. See Stage 2 for how to rename safely.

### 1.4 Privacy

- Commit only under the repository's anonymous identity. Check with
  `git config user.name; git config user.email`; it should be
  `sj-decomp` / `sj-decomp@users.noreply.github.com`. If it is anything else, stop and ask the human.
- Never write personal names, emails, hostnames, user names or absolute home paths
  (`/home/<user>/...`, `/Users/<user>/...`) into any file, commit message or report.
- Never add the private ROM repository as a remote or submodule. Never commit a ROM, extracted
  assets, the compiler, or build output.
- decomp.me scratches are public. Never create one unless the human explicitly sets
  `FORGE_DECOMPME_OK=1`. Local, no-upload scratch files are fine:
  `python3 tools/decompme.py scratch <func> --check --dry-run --write /tmp/dme/<func>`.
- Never push, publish, or force-push anything without explicit human sign-off.
- This handoff itself is kept by the public export (see Stage 4), so keep it free of private information.

---

## 2. Repository and toolchain orientation

### 2.1 Layout

| path | contents |
| --- | --- |
| `src/` | game C: 12 named TUs at the top level (`BattleTask.c`, `CampStatus.c`, `CaveArea.c`, `ScanVisor.c`, `UniteEvent.c`, ...) and `src/game/unit_<addr>.c` for unnamed TUs |
| `libs/` | library C split by origin: `libs/NitroSDK/`, `libs/CRI/`, `libs/MSL/`, `libs/NitroWiFi/`, `libs/unknown/` |
| `include/` | headers: `types.h`, `GameState.h`, `Globals.h`, `include/game/`, `include/libs/...` |
| `config/arm9/` | dsd split config: `config.yaml`, `delinks.txt`, `symbols.txt`, `relocs.txt`, plus `itcm/`, `dtcm/`, `overlays/ov000/`, `overlays/ov001/` |
| `config/` | `checksums.sha1` (expected hashes), `toolchain.toml` (compiler and flags), `target.toml`, `match_exceptions.txt` (human-owned) |
| `tools/` | `checksum.py`, `anticheat.py`, `match_gate.py`, `progress_svg.py`, `progress_graph.py`, `decompme.py`, `export_public.sh`, `verify_rom.py`, setup scripts, `tools/hand/` helpers |
| `docs/` | `ARCHITECTURE.md`, `naming.md`, `structs.md`, `DECISIONS.md`, `ENGINE.md`, `hard_functions.md`, `functions/` (per-TU notes), `todo/` (worker leftovers), `progress.json`, `progress.svg` |
| `build/` | build output (git-ignored): compiled objects `build/src/**.o`, `build/libs/**.o`, delinked originals `build/delinks/`, linked modules `build/build/*.bin`, ROM `build/rom.nds`, report `build/report.json` |
| `extract/` | extracted original modules (git-ignored, from your own ROM) |

Modules: the main ARM9 binary, ITCM, DTCM and two ARM9 overlays (`ov000`, `ov001`).
`config/checksums.sha1` lists `build/build/arm9.bin`, `itcm.bin`, `dtcm.bin`,
`arm9_ov000.bin`, `arm9_ov001.bin` and `build/rom.nds` (the ROM hash masks the four
BIOS-dependent CRC bytes at 0x6C-0x6D and 0x15E-0x15F unless `arm7_bios.bin` is present).

### 2.2 Toolchain

- Compiler: Metrowerks `mwccarm` 2.0/sp1p5 (`tools/mwccarm/2.0/sp1p5/mwccarm.exe`), run through
  `tools/wibo`. Flags (`config/toolchain.toml`):
  `-O4,p -proc arm946e -enum int -lang c99 -Cpp_exceptions off -interworking -gccinc -nolink -msgstyle gcc -sym on`.
- Linker: `mwldarm`; splitter/delinker/ROM builder: `dsd` (ds-decomp 0.12.1).
- Build system: `ninja`. `build.ninja` and `objdiff.json` are generated by `python3 configure.py`
  and are git-ignored. If either is missing, run `python3 configure.py` first.
- Diff/progress: `./objdiff-cli` (3.8.2), `./objdiff-cli report generate -o build/report.json`.
- Binutils: `arm-none-eabi-objdump`, `arm-none-eabi-readelf`, `arm-none-eabi-nm`.
- Requirements for a fresh checkout are in `LOCAL.md` and the public README build section.

### 2.3 Optional local reference material (read-only, may be absent)

If `~/sj-refs/` exists it holds read-only copies of other DS decompilations and SDK/runtime headers:

- `~/sj-refs/pokeplatinum/subprojects/NitroSDK-4.2.30001/` and `~/sj-refs/pokeheartgold/subprojects/NitroSDK-4.2.30001/`: NitroSDK 4.2 sources and `include/nitro/`.
- `~/sj-refs/msl-mwccarm-2.0/MSL_C/`: Metrowerks MSL C headers for mwccarm 2.0.
- `~/sj-refs/ph/libs/c/include/` and `~/sj-refs/ph/libs/nds/`: reconstructed MSL and NitroSDK-derived headers.
- `~/sj-refs/pokeplatinum/`, `~/sj-refs/pokeheartgold/`: game and middleware code calling SDK/MSL APIs.

Use them only as evidence for names, signatures and struct layouts. Never copy unrelated code
or headers verbatim, and never let a reference override what SJ's own bytes show.

Optional local helpers, if installed in `~/.local/bin`: `m2c` (C draft from assembly) and
`decomp-permuter` (bounded local search for near matches). They are matching aids; after 100%
matching they are only useful if a readability rewrite breaks a match and must be recovered.
Usage is described in `AGENTS.md` where present.

### 2.4 Rules files

`AGENTS.md` (canonical agent rules), `CLAUDE.md`, `forge.toml` (orchestrator gates and policy),
`docs/naming.md`, `docs/structs.md`, `docs/ENGINE.md`, `LOCAL.md`. If you are running as an
orchestrated task-card worker, the orchestrator commits and merges and you must not run git
write commands; if you are running directly for the human, you make the local commits yourself.

---

## 3. Stage 1: clean-room 1-to-1, anticheat and shiftability audit

### 3.1 Record the starting point

~~~sh
git status --short
git log --oneline -5
git rev-parse HEAD
git config user.name; git config user.email
~~~

The tree must be clean before you start. If it is not, stop and ask the human.
Create a local audit branch: `git switch -c audit/post-completion`.

### 3.2 Clean build and full match check

~~~sh
python3 configure.py            # regenerates build.ninja and (via ninja) objdiff.json
ninja -t clean && ninja
./objdiff-cli report generate -o build/report.json
python3 - <<'EOF'
import json
r = json.load(open("build/report.json"))
m = r["measures"]
print("code %.4f%%  functions %s/%s (%.4f%%)" % (m["matched_code_percent"], m["matched_functions"], m["total_functions"], m["matched_functions_percent"]))
bad_units = [u["name"] for u in r["units"] if float(u["measures"].get("matched_code_percent", 0)) < 100.0 and int(u["measures"].get("total_code", 0)) > 0]
bad_funcs = [(u["name"], f["name"], f.get("fuzzy_match_percent")) for u in r["units"] for f in u.get("functions", []) if float(f.get("fuzzy_match_percent", 0)) < 100.0]
print("units below 100%:", len(bad_units), bad_units[:40])
print("functions below 100%:", len(bad_funcs), bad_funcs[:40])
gaps = [(u["name"], u["measures"].get("total_code")) for u in r["units"] if u["name"].startswith("_dsd_gap") and int(u["measures"].get("total_code", 0)) > 0]
print("unsplit gap units with code:", gaps)
EOF
python3 tools/checksum.py
~~~

Pass criteria: 0 units and 0 functions below 100%, no `_dsd_gap` unit with code left
(before completion the overlays `_dsd_gap@ov000_3`, `_dsd_gap@ov001_0` and ITCM
`_dsd_gap@itcm_0` were unsplit gaps), and `checksum: all artifacts byte-identical to the original`.
If anything is below 100%, matching is not actually complete: stop, list the functions, and
report back instead of continuing.

**Stale report warning.** `build/report.json` is only trustworthy right after a successful
`ninja` and a successful `report generate`. If compiled objects are missing,
`report generate` fails (`Failed to open ... .o`) and leaves the previous
`build/report.json` in place; after `ninja -t clean`, `objdiff.json` is gone too and it fails
with `No project configuration found`. `tools/progress_svg.py` and `tools/decompme.py list`
read `build/report.json`, so they will happily report stale numbers. Always check that
`report generate` exited 0, and compare `build/report.json`'s timestamp with the build.

### 3.3 Whole-history anticheat

`tools/anticheat.py` scans only lines **added** since `$FORGE_BASE` (default `HEAD~1`) in
`src/`, `libs/` and `include/`. To scan everything ever added, compare against the root commit:

~~~sh
python3 tools/anticheat.py --selftest
FORGE_BASE=$(git rev-list --max-parents=0 HEAD) python3 tools/anticheat.py; echo "anticheat exit=$?"
python3 -m unittest discover -s tests -t . -q
~~~

It detects inline asm, asm includes, `NONMATCHING`, blob initializers and data-to-function-pointer
casts, but **not** pragmas or raw address literals, and a line added and later rewritten can
escape a diff-based scan. So also run the full-tree sweep below.

### 3.4 Shortcut and cheat sweep (full tree)

~~~sh
# assembly files anywhere in tracked sources
git ls-files | rg '\.(s|S|asm)$'
# asm includes / nonmatching markers / inline asm (review comment hits by hand)
rg -n 'INCLUDE_ASM|INCLUDE_RODATA|GLOBAL_ASM|INCLUDE_BIN|\.incbin' src libs include
rg -n 'NON_?MATCHING' src libs include
rg -n '\b(__asm__|__asm|asm)\b\s*(volatile\b)?\s*[({]|\basm\s+(void|int|u32|s32)\b' src libs include
# code hidden from compilation
rg -n '^\s*#\s*if\s+0\b' src libs include
# every pragma, grouped
rg -o '#\s*pragma\s+\w+(\s+\w+)?' src libs include | sed -E 's/^[^:]+:[0-9]+://' | sort | uniq -c | sort -rn
rg -n '#\s*pragma\s+(opt_|peephole|optimization_level)' src libs include
# reviewed-data markers that exempt tables from the blob check
rg -n 'forge:data-ok' src libs include
# stub markers
rg -n '\b(TODO|FIXME|UNIMPLEMENTED|STUB|PLACEHOLDER)\b' src libs include
# match exceptions (should be empty)
cat config/match_exceptions.txt
~~~

For each hit decide: legitimate (for example `#pragma thumb` or `#pragma interworking` in SDK
code, a comment mentioning an `.s` file, a real data table) or a shortcut. List every
`#pragma opt_*` / `#pragma optimization_level` with file, line and the function it covers.
Do not delete them blindly: removing one usually breaks the match. Record them in the sign-off
report as "compiler-control pragmas to review", with your assessment of whether plain C could
replace each one, and leave the decision to the human.

### 3.5 Raw address literals

~~~sh
# raw RAM/ITCM address literals in code (comments included; review)
rg -n '\b0x0?(2[0-9a-fA-F]{6}|1ff[0-9a-fA-F]{4})\b' src libs include
# casts of a literal address to a pointer, the usual non-shiftable form
rg -n '\)\s*0x0?(2[0-9a-fA-F]{6}|1ff[0-9a-fA-F]{4}|27[ef][0-9a-fA-F]{4})\b' src libs include
# raw offset pointer arithmetic that should be a struct field access
rg -n '\*\s*\(\s*(u8|u16|u32|s8|s16|s32|int|void|char|unsigned|float)\s*\*?\s*\)\s*\(\s*[A-Za-z_]\w*\s*\+\s*0x' src libs include
~~~

Hardware registers (0x04xxxxxx), the shared-memory area at the top of main RAM, and genuinely
fixed hardware addresses can be legitimate; addresses of game code or data are not.

Object-level check, which finds literal-pool words that carry a RAM address but no relocation
(a symbol reference always has an `R_ARM_ABS32` relocation; a hardcoded address does not):

~~~sh
ninja   # make sure objects exist
python3 - <<'EOF'
import subprocess, glob, re
total = 0
for f in sorted(glob.glob("build/src/**/*.o", recursive=True) + glob.glob("build/libs/**/*.o", recursive=True)):
    lines = subprocess.run(["arm-none-eabi-objdump", "-dr", "-j", ".text", f], capture_output=True, text=True).stdout.splitlines()
    hits = []
    for i, l in enumerate(lines):
        m = re.search(r"\.word\s+0x(0?2[0-9a-f]{6}|01ff[0-9a-f]{4})\b", l)
        if m and "R_ARM" not in (lines[i + 1] if i + 1 < len(lines) else ""):
            hits.append(l.strip())
    if hits:
        total += len(hits)
        print(f, len(hits), hits[:5])
print("unrelocated RAM-address words:", total)
EOF
~~~

### 3.6 Shiftability test (temporary branch, discarded afterwards)

Goal: confirm that references to code and data are symbols resolved by the linker, not baked-in
addresses. Insert padding early in the ARM9 link, relink, and check that address words moved.

~~~sh
git switch -c audit/shift-test
ninja                                   # build/arm9.lcf and build/objects.txt must exist
LD="tools/wibo tools/mwccarm/2.0/sp1p5/mwldarm.exe -proc arm946e -nodead -nostdlib -interworking -map closure,unused -msgstyle gcc -m Entry"
mkdir -p /tmp/sj-shift

# link the compiled C objects where they exist, otherwise the delinked original
python3 - <<'EOF'
import os
out = []
for l in open("build/objects.txt"):
    p = l.strip().strip('"')
    q = p.replace("build/delinks/", "build/", 1)
    out.append(q if os.path.exists(q) else p)
open("/tmp/sj-shift/objects.txt", "w").write("\n".join('"%s"' % p for p in out) + "\n")
print("compiled objects linked:", sum("/delinks/" not in p for p in out), "of", len(out))
EOF

$LD @/tmp/sj-shift/objects.txt build/arm9.lcf -o build/arm9.o > /tmp/sj-shift/base.log 2>&1
grep -c Undefined /tmp/sj-shift/base.log
cp build/build/arm9.bin /tmp/sj-shift/arm9_base.bin

# insert 0x100 bytes before the first game unit (mwldarm accepts ". = . + N;", not ". += N;")
python3 - <<'EOF'
import re
s = open("build/arm9.lcf").read()
s2, n = re.subn(r"(?m)^(\s*)unit_02000c04\.o\(\.text\)", lambda m: m.group(1) + ". = . + 0x100;\n" + m.group(0), s, count=1)
assert n == 1
open("build/arm9_shift.lcf", "w").write(s2)
EOF
$LD @/tmp/sj-shift/objects.txt build/arm9_shift.lcf -o build/arm9.o > /tmp/sj-shift/shift.log 2>&1
grep -cE 'Undefined|command file error' /tmp/sj-shift/shift.log
cp build/build/arm9.bin /tmp/sj-shift/arm9_shift.bin

python3 - <<'EOF'
import struct
a = open("/tmp/sj-shift/arm9_base.bin", "rb").read()
b = open("/tmp/sj-shift/arm9_shift.bin", "rb").read()
BASE, SHIFT, AT = 0x02000000, 0x100, 0x02000c04
print("sizes", len(a), len(b))
moved = same = 0; stuck = []
for off in range(AT + SHIFT - BASE, len(a) - SHIFT, 4):
    va = struct.unpack_from("<I", a, off)[0]
    vb = struct.unpack_from("<I", b, off + SHIFT)[0]
    if AT <= va < 0x02400000:          # points at something that moved
        if vb == va + SHIFT: moved += 1
        elif vb == va: same += 1; stuck.append((hex(BASE + off), hex(va)))
print("address words moved with the shift:", moved, " unchanged:", same)
for s in stuck[:60]: print("  unchanged word at", s[0], "value", s[1])
EOF
~~~

Notes:

- The checksum is expected to fail on the shifted image; that is not the test. The test is
  which address words moved.
- If the link reports `Undefined` symbols, some compiled objects do not define every symbol of
  their unit (possible while parts are still linked from the delink). Then rerun with
  `@build/objects.txt` (all delinked originals) to validate the mechanism, and rely on the
  object-level relocation check in 3.5 for the C objects.
- "Unchanged" words are candidates, not proof: data tables can legitimately hold constants that
  look like addresses, and a word can be unchanged for other reasons. Map each candidate back to
  its object and source line (`arm-none-eabi-nm`, `arm-none-eabi-objdump -dr`, `config/arm9/symbols.txt`).
- Optionally repeat with the insertion point moved to a data section boundary to test data shifts.

Afterwards discard the experiment:

~~~sh
git switch audit/post-completion
git branch -D audit/shift-test
rm -f build/arm9_shift.lcf
ninja -t clean && ninja && python3 tools/checksum.py
~~~

Catalog every confirmed non-shiftable raw address in the sign-off report (source file, line,
address, what it refers to, proposed symbol). Fix them only as separate, gated commits that
replace the literal with the symbol (`extern` declaration of the named object), and only if the
match and checksum still pass.

Stage 1 ends with a local commit only if you changed files; otherwise just record results.

---

## 4. Stage 2: subsystem-by-subsystem naming, typing and readability pass

### 4.1 Inventory

~~~sh
echo "func_ address names:";   rg -o '\bfunc_0[0-9a-f]{7}\b' src libs include | wc -l
echo "unit_ file names:";      git ls-files 'src/**' 'libs/**' 'include/**' | rg -c 'unit_0[0-9a-f]{7}'
echo "neutral UnkXXXXXX_ names:"; rg -o '\bUnk[0-9a-fA-F]{6}_' src libs include | wc -l
echo "data_ address names:";   rg -o '\bdata_0[0-9a-f]{7}\b' src libs include | wc -l
echo "unk_ fields:";           rg -o '\bunk_[0-9a-fA-F]+\b' src libs include | wc -l
echo "argN parameters:";       rg -o '\barg[0-9]\b' src libs include | wc -l
echo "tmpN/localN locals:";    rg -o '\b(tmp|temp|local|var)[0-9]+\b' src libs include | wc -l
echo "raw offset casts:";      rg -n '\*\s*\(\s*(u8|u16|u32|s8|s16|s32|int|void|char|unsigned|float)\s*\*?\s*\)\s*\(\s*[A-Za-z_]\w*\s*\+\s*0x' src libs include | wc -l
# per-file ranking, worst first
rg -c '\bfunc_0[0-9a-f]{7}\b' src libs | sort -t: -k2 -nr | head -40
~~~

Record these counts before and after Stage 2. (`D_02...` is not used in this project; unnamed
data is `data_<addr>`.)

### 4.2 Recommended subsystem order

1. Core loop and engine: `main` (`src/game/unit_02000c04.c`), boot/init, game state (`include/GameState.h`, `include/Globals.h`).
2. Math and utilities: fixed-point math, memory, lists, allocation helpers.
3. Graphics and UI: `src/ImageBg.c`, `src/ImageBgDual3D.c`, `src/ImageObj.c`, menus, `src/CampStatus.c`, `src/SaveLoadTask.c`, `src/StaffRoll.c`.
4. Dungeon and exploration: `src/CaveArea.c`, `src/CaveNpc.c`, `src/ScanVisor.c`, map and movement units.
5. Battle, demons and fusion: `src/BattleTask.c`, `src/BattleShowingTask.c`, `src/UniteEvent.c`.
6. Scripting and events.
7. Audio and CRI middleware: `libs/CRI/`.
8. NitroSDK, NitroWiFi, MSL C and `libs/unknown/`: prefer the official SDK/MSL names from `~/sj-refs/` when the bytes and symbols agree.

Use `docs/functions/*.md`, `docs/structs.md`, `docs/DECISIONS.md` and callers/strings as evidence.

### 4.3 Renaming rules

- Follow `docs/naming.md`: module prefix from the file name, `g` + PascalCase for globals,
  `UnkXXXXXX_` neutral prefix for unnamed TUs, hedged forms (`_GetUnkField<off>`, `_Unk_<addr>`)
  when only the shape is known.
- A rename of a global symbol must be applied everywhere it appears: the C definition, all
  declarations and callers, the matching `config/arm9/symbols.txt` (or
  `config/arm9/overlays/ov000/symbols.txt`, `config/arm9/overlays/ov001/symbols.txt`,
  `config/arm9/itcm/symbols.txt`), and `docs/functions/`. A mismatch makes the symbol
  undefined at link time or makes objdiff report the function as not found.
- `config/**` is protected for orchestrated workers, so symbol-table renames are done by the
  direct agent or by the human, never by a task card.
- Rename with whole-word replacement and check for collisions first:

~~~sh
rg -n '\bOLD\b' src libs include docs config
rg -n '^NEW\b' config/arm9/symbols.txt config/arm9/*/symbols.txt config/arm9/overlays/*/symbols.txt   # must print nothing
~~~

- Renaming a file (`unit_<addr>.c` to a descriptive name) also changes `config/arm9/delinks.txt`
  and `objdiff.json`; do not rename files unless the human asks for it.
- After editing any `include/*.h`, rebuild clean (`ninja -t clean && ninja`): the build does not track header dependencies.

### 4.4 Execution modes

**Mode A: direct single-agent loop.** One agent works translation unit by translation unit.

1. Pick the next TU in the subsystem order.
2. Read the TU, its header, its `docs/functions/` note, callers and callees.
3. Replace raw offset casts with typed struct fields; introduce or extend structs only from observed accesses.
4. Rename locals and parameters (`arg0`, `tmp1`) to meaningful names; these are not in `symbols.txt`.
5. Rename functions/globals only with evidence, updating `symbols.txt` as in 4.3.
6. Add short comments for non-obvious behaviour and cite evidence for descriptive names.
7. Run the full gate from 1.1. If the match drops, find the cause (often a changed type width,
   signedness, declaration order or a struct layout) and fix it, or revert that edit.
8. Commit locally, one TU per commit: `git commit -m "audit: readability pass <path>"`.
9. Update the inventory counts and continue.

**Mode B: parallel orchestrated refactor cards.** If the repository is driven by the task-card
orchestrator (`forge`), create one card per TU. Card format (TOML front matter, as in `tasks/`):

~~~markdown
+++
id = "R1-T001"
title = "Readability pass src/game/unit_0202cad4"
milestone = 3
deps = []
agent = "any"
owns = ["src/game/unit_0202cad4.c", "include/game/unit_0202cad4.h", "docs/functions/game-unit-0202cad4.md"]
docs = ["docs/functions/game-unit-0202cad4.md"]
tests_required = false
may_edit_tests = false
scene_edits = false
+++
## Goal
Make src/game/unit_0202cad4.c readable and modifiable without changing any generated byte.

## Acceptance criteria
- [ ] objdiff still reports 100% for every function in this TU, and the full checksum still passes.
- [ ] No inline asm, asm includes, byte blobs, NONMATCHING blocks or new #pragma opt_* lines.
- [ ] Raw offset casts replaced by typed struct field accesses; structs only from observed accesses.
- [ ] Locals and parameters have meaningful names; neutral names kept where the purpose is unknown.
- [ ] Every new descriptive name cites its evidence in a comment.
- [ ] Do not edit config/** (symbols.txt); list proposed global renames under LEFT OUT instead.
- [ ] docs/functions/game-unit-0202cad4.md updated with the names used.
~~~

Keep the existing gate configuration (`forge.toml [gates]`: order
`["policy", "anticheat", "test", "match", "checksum"]`). Cards must not own overlapping files;
schedule cards that touch shared headers (`include/GameState.h`, `include/Globals.h`) one at a
time. Creating cards, changing `forge.toml` and starting runs are the human's actions unless the
human explicitly asks you to do them. After the cards merge, the direct agent applies the
proposed global renames to `symbols.txt` in gated batches.

### 4.5 Per-TU checklist before committing

- [ ] Clean build succeeds; every function in the TU and all its callers are still 100%.
- [ ] `tools/checksum.py` reports all artifacts byte-identical.
- [ ] Anticheat and tests pass.
- [ ] No new raw offset casts, raw address literals, pragmas or stubs.
- [ ] Names follow `docs/naming.md`; uncertain names are neutral; descriptive names cite evidence.
- [ ] `symbols.txt` and the sources agree on every renamed global symbol.
- [ ] No unrelated refactoring, no formatting-only churn across other files.
- [ ] No private information added anywhere.

---

## 5. Stage 3: `docs/todo/` triage and `docs/ARCHITECTURE.md`

### 5.1 `docs/todo/`

At the time of writing, `docs/todo/` held 61 tracked files named `M1-T<nnn>.md` / `M2-T<nnn>.md`.
Each starts with `# <card>: Match <tu> (<n> functions)` and
"From the worker's final report. Delete this file once a human has done it.", followed by
`LEFT OUT:` items (functions a worker could not match, sometimes with reasons) and/or
`SPEC/INFRA ISSUES:` items (tooling and environment problems). Recount before you start:

~~~sh
ls docs/todo | wc -l
rg -c 'LEFT OUT' docs/todo | wc -l
rg -n 'SPEC/INFRA' docs/todo | wc -l
rg -l '^## Hard list' docs/functions | wc -l
~~~

Triage each file:

1. **Resolved leftovers**: "LEFT OUT: none", stale environment notes (missing `extract/` in a fresh
   worktree, command permission problems), or functions that are now matched. Delete the file.
2. **Function-specific knowledge** (why a function is shaped a certain way, evidence for a name,
   observed struct fields): fold it into the matching `docs/functions/<tu>.md` or a source comment.
3. **Still-true infrastructure problems** (for example a helper that only handles `src/` TUs, or a
   symbol boundary problem): summarize them in the sign-off report for the human. Do not fix
   protected tooling yourself.
4. **Real design decisions**: add a numbered entry to `docs/DECISIONS.md`.
5. Anything that says a function could not be expressed in C: check it against the Stage 1
   results. If the function is matched now, the note is obsolete; if not, matching is incomplete.

Also review `docs/hard_functions.md` and the `## Hard list` sections in `docs/functions/*.md`
the same way. Delete with `git rm`, commit the triage as one gated commit, and list what was
deleted, folded or kept.

### 5.2 `docs/ARCHITECTURE.md`

The current `docs/ARCHITECTURE.md` is a stub ("Layers" is still a placeholder) followed by many
per-header notes appended by workers. Rewrite it into a real document, keeping useful facts from
those notes (move per-TU detail to `docs/functions/` where it belongs). Required outline:

1. **Overview**: what the project is, target (USA, game code `BMTE`), what "matching" means.
2. **ROM and overlay map**: ARM9 main module, ITCM, DTCM, overlays `ov000`/`ov001`; address ranges
   from `config/arm9/**/delinks.txt`; which TUs belong to each.
3. **Memory layout**: `.text`, `.rodata`, `.ctor`, `.data`, `.bss` ranges; key globals
   (`gGameState`), heaps and shared memory where known.
4. **Boot and main loop**: `Entry`, initialization, `main`, the frame/VBlank loop, mode/state transitions.
5. **Subsystem map**: core/engine, math/utils, graphics/UI, dungeon/exploration, battle/demon/fusion,
   scripting/events, audio/CRI, NitroSDK/NitroWiFi/MSL, with the TUs in each and their dependencies.
6. **Key data structures**: pointer to `docs/structs.md` plus the central structs.
7. **Build and verify guide**: configure, clean build, objdiff report, checksum, anticheat, tests.
8. **Modding and porting notes**: shiftability status from Stage 1, symbol names, what is safe to change.
9. **Open questions**: neutral-named areas and unresolved items.

Commit it as a docs-only gated commit (the full objdiff report and checksum still apply;
`tools/match_gate.py` is not meaningful for docs-only changes).

---

## 6. Stage 4: progress refresh, privacy audit and public export

### 6.1 Progress refresh

~~~sh
ninja -t clean && ninja
./objdiff-cli report generate -o build/report.json && echo report_ok
python3 tools/progress_svg.py          # writes docs/progress.svg and docs/progress.json
python3 tools/progress_graph.py        # optional: build/progress.png and build/progress.html
python3 -c "import json; d=json.load(open('docs/progress.json')); print(d['matched_code_percent'], d['matched_functions'], d['total_functions'])"
~~~

At completion the numbers must be 100% of code and all functions matched. Commit the refreshed
`docs/progress.json` and `docs/progress.svg`.

### 6.2 Privacy leak scan (working tree and history)

~~~sh
# absolute home paths in tracked files
git grep -nE '/home/[A-Za-z0-9._-]+|/Users/[A-Za-z0-9._-]+' -- . ':!docs/PUBLISHING.md'
# absolute home paths anywhere in history
git log --all -p | rg -n '/home/[A-Za-z0-9._-]+|/Users/[A-Za-z0-9._-]+' | head -50
# email addresses in tracked files (review each; noreply/example addresses are fine)
git grep -nE '[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}' -- . | rg -v 'users\.noreply\.github\.com|example\.' | head -50
# identities in history
git log --all --format='%an <%ae>' | sort | uniq -c
git log --all --format='%cn <%ce>' | sort | uniq -c
# host and user names: compare against the local machine without writing them anywhere
git grep -nIi "$(hostname)" -- . ; git grep -nIw "$USER" -- .
git log --all --format='%H %an %cn %B' | rg -i "$(hostname)" | head
# ROM or binary files tracked by mistake
git ls-files | rg -i '\.(nds|srl|exe|dll|zip|7z|sav|bin|o|elf|a)$'
# decomp.me claim tokens must not be tracked
git ls-files config/scratches.tsv
~~~

The private history contains personal identities; that is expected and is rewritten by the
export. What matters is that no private information is added now, and that the export's own leak
scan passes. Never paste the personal strings you find into reports; describe them by file and line.

### 6.3 Public export

`tools/export_public.sh [TARGET]` (default `~/sj-public`, `--force` to rebuild) makes a sanitized
copy of `main` in a separate directory and never modifies this checkout. It removes private and
agent-only paths from all history (`forge.toml`, `.forge/`, `.claude/`, `.codex/`, `prompts/`,
`schemas/`, `spec/`, `tasks/`, `AGENTS.md`, `CLAUDE.md`, `LOCAL.md`, `tools/cloud_setup.sh`,
`tools/export_public.sh`, `docs/PUBLISHING.md`, build/ROM/tool paths and binary globs), rewrites
authors and committers to the anonymous identity, replaces identity text, and leak-scans every
blob, commit and ref. **`docs/POST_COMPLETION_AUDIT_HANDOFF.md` is not in its strip list, so it is
kept in the public export.**

Export from `main`, so first report to the human and let the human merge `audit/post-completion`
into `main` (or tell you to). Then:

~~~sh
tools/export_public.sh --force                 # builds ~/sj-public; must end with: LEAK SCAN PASSED
SJ_EXPORT_SCAN_ONLY=1 tools/export_public.sh ~/sj-public
git -C ~/sj-public log --format='%an <%ae>' | sort | uniq -c
ls ~/sj-public/docs/POST_COMPLETION_AUDIT_HANDOFF.md
git -C ~/sj-public status --short
~~~

If `~/sj-public` already has an `origin`, the script fetches public `main` and merges it so the
update fast-forwards; no force-push is needed.

### 6.4 STOP AND ASK THE HUMAN

**Stop here.** Do not push to any remote, do not create a public repository, do not force-push,
and do not upload anything to decomp.me. Report the export path, the leak-scan result and the
sign-off report, and wait for the human to review and push. For reference only, the documented
publish commands (human only) are:

~~~sh
gh repo create <owner>/<repo> --public --source ~/sj-public --remote origin --push
# later updates, fast-forward only:
git -C ~/sj-public push origin main
~~~

---

## 7. Final sign-off report template

~~~text
POST-COMPLETION AUDIT REPORT
Branch / HEAD: <branch> <commit>
Git identity used: <name> <email>   (must be the anonymous identity)

STAGE 1 - MATCH, ANTICHEAT, SHIFTABILITY
- Clean build (ninja -t clean && ninja): <ok/fail>
- objdiff report generated fresh: <yes/no>; code matched: <x.xx>%; functions matched: <n>/<total>
- Units below 100%: <n> <list>; functions below 100%: <n> <list>
- Unsplit _dsd_gap units with code: <list or none>
- Checksum: <exact output line>
- Whole-history anticheat (FORGE_BASE=root): <exit code, findings>
- Tests: <result>
- .s/.asm files, INCLUDE_ASM, NONMATCHING, #if 0, inline asm: <counts and verdicts>
- Compiler-control pragmas (#pragma opt_*, optimization_level): <count, file:line list, assessment>
- forge:data-ok tables: <count, reviewed yes/no>
- Raw address literals in C: <count>; unrelocated RAM-address words in objects: <count>
- Shiftability test: <ran/skipped + reason>; address words moved: <n>; unchanged: <n>
- Non-shiftable raw addresses to symbolize: <file:line, address, refers to, proposed symbol>

STAGE 2 - READABILITY
- Inventory before -> after: func_ <a>-><b>; unit_ files <a>-><b>; UnkXXXXXX_ <a>-><b>;
  data_ <a>-><b>; unk_ fields <a>-><b>; argN <a>-><b>; raw offset casts <a>-><b>
- TUs processed, by subsystem: <list>
- Global symbols renamed (symbols.txt updated): <count>; proposed but not applied: <list>
- Commits made: <count>, each gated: <yes/no>

STAGE 3 - DOCS
- docs/todo files before -> after: <a>-><b>; deleted <n>, folded into docs/functions or comments <n>, kept <n>
- Infrastructure issues for the human: <list>
- docs/ARCHITECTURE.md rewritten with all required sections: <yes/no>

STAGE 4 - PROGRESS, PRIVACY, EXPORT
- docs/progress.json / docs/progress.svg refreshed: <yes/no>; shown progress: <x.xx>%, <n>/<total> functions
- Privacy scan working tree: <clean / findings by file:line, no private strings quoted>
- Privacy scan history: <summary>
- Merged to main: <by human / not yet>
- Public export: <built / not built>; leak scan: <LEAK SCAN PASSED / FAILED>; handoff present in export: <yes/no>
- Pushes performed: none (awaiting human sign-off)

OPEN ITEMS AND RISKS
- <list or none>
~~~
