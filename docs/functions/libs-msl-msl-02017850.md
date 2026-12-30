# libs/MSL/msl_02017850.c

## M2-T1101 status

Six of the eight card functions match at 100% objdiff (`func_0201b27c`,
`func_0201b8d4`, `func_0201c648`, `func_0201bc40`, `func_0201b40c`,
`func_020186d4`). `func_0201d8c4` and `func_0201de2c` (`_fadd`) have no C
definition; both are on the hard list below and need a human decision
(decomp.me scratch or an acceptance-scope revision). Note that
`tools/match_gate.py` only checks definitions present in changed files, so a
passing gate does not cover the two absent functions.

Public-source identity (pret/pokediamond `b623abef`): both are hand-written
runtime assembly, not C:
[`RUNTIME_d_sqrt.s`](https://github.com/pret/pokediamond/blob/b623abef1b4dfe204ca50aab42447ac00c134290/arm9/asm/RUNTIME_d_sqrt.s)
assembles to exactly the target's 412 bytes, and
[`RUNTIME_f_add.s`](https://github.com/pret/pokediamond/blob/b623abef1b4dfe204ca50aab42447ac00c134290/arm9/asm/RUNTIME_f_add.s)
matches `_fadd`'s 540 bytes apart from its branch to `__fsub_start`. These were
assembled only in `/tmp` for comparison; no assembly was added.

Twenty-one functions in this delink unit are reconstructed as readable C and match
the delinked original at 100% with mwccarm 2.0/sp1p5. Twelve further routines
remain delinked; their individual limits are recorded below. M2-T1100 adds four
matches and records four hard cases, as permitted by the card's fallback rule.

The unit is part of the MSL double-precision math library. No public NitroSDK
MSL source matches this ROM build byte for byte, so the bodies and call sites in
`libs/CRI/cri_0208aba0.c` and `libs/NitroSDK/sdk_020116a8.s` were used as
evidence, together with the public MSL reconstructions in pret/pokeheartgold
(`lib/MSL_C/src/msl_fp_runtime.c`, `msl_fp_ansi_str2dec.c`) and pokebw2
(`lib/msl/src/fp/fp_fastI.s`). Those sources confirm which routines were C
(`__str2dec`, the decimal rounding helpers) and which were already hand-written
assembly in MSL (the comparison primitives and the double-to-u64 conversion).
The four wrappers only load a target address and branch with the argument
registers untouched, which is the MSL tail-call shape; every caller in CRI
passes the result of `_f2d`, so the argument and result are `double`.

The module adds no dependency and does not change an architectural boundary.
The unit stays linked from its delinked original until a human marks it complete.

## func_0201ba48 — 12 bytes

Forwards a double to `func_02017058`. The body is `ldr ip, [pc]; bx ip` with the
literal `func_02017058`; only the target address is loaded, so all argument
registers reach the callee unchanged. Matches 100%.

## func_0201ba54 — 12 bytes

Forwards a double to `func_02017850`, the first major routine in this unit.
Evidence is the same untouched-register tail call and the `_f2d` caller in
`cri_0208aba0.c`. Matches 100%.

## func_0201ba60 — 12 bytes

Forwards a double to `func_020186d4`. Callers pass a double constant (for
example `0.0` and `960.0`) built as a register pair, confirming the double
contract. Matches 100%.

## func_0201ba6c — 12 bytes

Forwards two doubles to `func_020188ac`, the power helper. Same tail-call shape
as the other three wrappers; `libs/CRI/cri_0208aba0.c` calls it as
`pow(base, exponent)`. Matches 100%.

## func_0201bb30 — 4 bytes

No-op. The whole body is `bx lr`, so the routine returns without touching any
register that carries a result. The name stays neutral because no caller or
string identifies the routine's purpose. Matches 100%.

## func_0201cf28 — 20 bytes

Returns the sign bit of a double as an `s32` (`0x80000000` when negative, zero
otherwise). The original saves the four argument registers, loads the high word
at `[sp, #4]` and masks it with `0x80000000`. Expressing the parameter as a
`MslDoubleBits` union pointer reproduces the argument spill and the high-word
load exactly. Matches 100%.

## func_0201cfd8 — 24 bytes

Releases a heap block through `func_02007170` with arena 0 and heap index -1,
which selects the arena's default heap. The result is returned unchanged
(`ldr ip, [pc, #12]; mov r2, r0; mov r0, #0; sub r1, r0, #1; bx ip`).
`func_020117f0` calls it only for a non-null pointer and ignores the result,
which is the usual `free` contract. Matches 100%.

## func_0201e048 — 8 bytes

Returns the largest positive signed 32-bit value, `0x7fffffff`. The body is
`mvn r0, #0x80000000`, the immediate complement of the requested constant.
Matches 100%.

## func_0201b3ec — 32 bytes

Returns the absolute value bit pattern of a double: the high word is masked with
`0x7fffffff` while the low word is returned untouched. Taking the address of the
parameter reproduces the original's `push {r0-r3}` home area and the in-place
high-word store. The name stays neutral because no caller or string identifies
the public entry point. Matches 100%.

## func_0201b254 — 40 bytes

Copies the sign of the second double onto the first (`copysign` semantics): the
high word of the first argument is masked with `0x7fffffff` and ORed with the
high-word sign of the second argument. Writing the masks as one expression on the
parameter pairs reproduces the original load order and avoids a stack frame.
Matches 100%.

## func_0201cfac — 44 bytes

Adds the integer third argument to a double's binary exponent. `func_0201b5cc`
splits the double into mantissa plus exponent, the exponent is adjusted, and
`func_0201b688` rebuilds the double; both helpers are read from their bodies as
frexp/ldexp-style split and combine. Matches 100%.

## func_0201bb34 — 64 bytes

Sets the decimal digit count at offset +4 and propagates the rounding increment.
The body rejects non-positive counts and counts that do not shrink the current
length, stores the new count, asks `func_0201ba78` whether the digit list is
usable, and only then calls `func_0201bae4`. The store must happen before the
negative-result test, which is why the helper result is held in a local. Matches
100%.

## func_0201ba78 — 108 bytes

Round-up decision for the decimal mantissa. Returns 1 when the digit at `digits`
is greater than 5; returns -1 when it is less than 5; for an exact 5 it scans the
remaining digits to the mantissa length and rounds up if any is nonzero,
otherwise it rounds to even by testing the previous digit's low bit. This is the
`__must_round` contract used by `func_0201bb34` (which increments only for a
non-negative result) and by `__str2dec` in the public MSL source. Matches 100%.

## func_0201bdc4 — 156 bytes

Parses the integer digit run at `text` into the decimal value: stores the binary
exponent, clears the sign byte, copies at most 32 characters minus `'0'` into
`digits[+5]`, stores the count at +4, then applies the same round-half-to-even
decision to the first discarded character (skipping following zeros) and calls
`func_0201bae4` when it must increment. This is the MSL `__str2dec` routine; the
body and the public reconstructed source (`msl_fp_ansi_str2dec.c`) agree,
including the signed-byte loads, which require the source pointer to be
`const s8 *`. Matches 100%.

## func_0201ce94 — 148 bytes

Returns the population count of a 64-bit word (0..64) with the standard SWAR
sequence and the masks `0x55555555`, `0x33333333` and `0x0f0f0f0f`, finishing
with a low-byte mask. The dtoa caller `func_0201c648` subtracts the count from
53; applied to the mask below a normalised mantissa's lowest set bit, that gives
the significant-bit run used to choose the decimal exponent. Passing the value
as `u64` reproduces the r0/r1 argument pair and the exact instruction selection.
Matches 100%.

## func_0201cf3c — 112 bytes

Classifies a double from its IEEE-754 bits, returning 1 for NaN, 2 for
infinity, 3 for zero, 4 for a normal value and 5 for a denormal. The exponent
field is isolated with `0x7ff00000`; when it is zero or all ones the mantissa and
low word decide between zero/denormal or infinity/NaN. Callers such as
`func_0201c648` compare the result with 1 and 2, confirming the encoding. The
argument is inspected through its address, which reproduces the original
`push {r0-r3}` home-area save. Matches 100%.

## func_0201d40c (`_dfix`) — 76 bytes

Double to signed 32-bit conversion with saturation. **Not matched.** The body is
hand-scheduled runtime assembly: it masks the high word, loads the bias constant
after the mask, fuses `1054 - exponent` into `subs ...; ble`, builds the mantissa
in r3, and materialises overflow as `mvn r0, r1, asr #31; add r0, #0x80000000`.
A readable C version with the same bit algorithm is 80 bytes and only reaches
33% because the compiler hoists the constant and the sign shift and splits the
compare from the subtract. Left as delinked assembly.

## func_0201d4e4 (`_dflt`) — 64 bytes

Signed integer to double. **Not matched.** The body starts with `clz ip, r0` and
normalises the mantissa with `lsls`, then assembles the IEEE exponent and
mantissa directly. mwccarm 2.0/sp1p5 exposes no C intrinsic that emits `clz`
(`__builtin_clz`, `__cntlzw`, `_clz` and `#pragma intrinsic` all produce an
external call), and a C normalisation loop compiles to a byte-at-a-time loop.
Left as delinked assembly.

## func_0201d524 (`_dfltu`) — 60 bytes

Unsigned integer to double. **Not matched.** Same runtime shape as `_dflt`, with
an early `cmp r0, #0; bxeq lr`, a sign-bit branch that skips normalisation, and
the same `clz` instruction. For the same reason as `_dflt` there is no C
spelling in this compiler that emits the original `clz`. Left as delinked
assembly.

## func_0201bae4 — 76 bytes

Increments a fixed-length decimal mantissa stored at +5, carrying from the least
significant digit and setting a leading 1 plus `exponent++` on overflow.
**Not matched.** A C `for (;;)` loop produces the exact instruction sequence but
mwcc always appends an unreachable `bx lr` epilogue (80 bytes, 94.74%). The ROM
has no fourth return: the spare `bx lr` at `0x0201bb30` is the separately named
no-op `func_0201bb30`, and no relocation or branch targets it, so the symbol
split treats it as a different function. Left as delinked assembly.

## func_0201d458 (`_ll_ufrom_d` / `_d_dtoull`) — 140 bytes

Double to unsigned 64-bit conversion, truncating; finite negative values give 0,
a negative NaN gives all ones, and values at or above 2^64 give all ones.
**Not matched.** The routine is hand-written MSL runtime assembly (identical to
`_ll_ufrom_d` in pokebw2's `fp_fastI.s` and `d_dtoull` in pokeheartgold's
`msl_fp_runtime.c`). A readable C version is 168 bytes: it reproduces the
positive path and the shared zero/all-ones returns, but mwcc materialises the
negative-range constant `0xFFF00000` in a register and uses a branchless
select, whereas the ROM uses `cmn r1, #0x100000; cmpeq r0, #0; bhi` and a shared
tail block. No C spelling tried (`u64` and two-`u32` signatures, comparison with
`0xFFF0000000000000`, subtraction and carry tests) produced the `cmn` form.
Left as delinked assembly.

## _dgeq (`func_0201e050`) — 152 bytes

Double comparison `a >= b`, returning 1/0 and also leaving the result in the
CPSR carry flag for callers that branch immediately after the call.
**Not matched.** The routine is hand-written MSL runtime assembly (the same body
appears as `_dgeq` in pokebw2's `fp_fastI.s` and pokeheartgold's
`msl_fp_runtime.c`). It tests both operands for infinity/NaN with
`cmn r12, r1, lsl #1`, orders finite values by sign, and writes CPSR with
`mrs`/`msr`. C cannot both return the boolean and set the caller-visible CPSR
flag, and emitting the `mrs`/`msr` sequence would require inline assembly, which
the project forbids. Left as delinked assembly.

## _dgr (`func_0201e0e8`) — 152 bytes

Double comparison `a > b`, with the same return-plus-CPSR-carry contract as
`_dgeq`. **Not matched.** Same hand-written runtime body and same reason: the
condition-code side effect is not expressible in portable C without inline
assembly. Left as delinked assembly.

## _deq (`func_0201e2c0`) — 140 bytes

Double comparison `a == b`, returning 1/0 and leaving equality in the CPSR Z
flag. **Not matched.** Hand-written MSL runtime assembly (it explicitly
sets/clears `0x40000000` for the unordered case). The CPSR side effect is not
expressible in portable C without inline assembly, which the project forbids.
Left as delinked assembly. (The neighbouring `_dleq`, `_dls` and `_dneq` belong
to other cards and have the same shape.)

## M2-T1100 source evidence

Before implementation, the current pret/pokeplatinum, pret/pokeheartgold and
zeldaret/ph trees were searched for MSL sources. Current HeartGold has removed
its MSL tree; the archived revision
[`763ea28d`](https://github.com/pret/pokeheartgold/tree/763ea28d0e6b5c2e1cab786c174146caabac175b/lib/MSL_C/asm)
provides matching named assembly:
[`MSL_DPMath_s_frexp.s`](https://github.com/pret/pokeheartgold/blob/763ea28d0e6b5c2e1cab786c174146caabac175b/lib/MSL_C/asm/MSL_DPMath_s_frexp.s)
and [`MSL_fp_ansi.s`](https://github.com/pret/pokeheartgold/blob/763ea28d0e6b5c2e1cab786c174146caabac175b/lib/MSL_C/asm/MSL_fp_ansi.s).
These identify `frexp`, `__ull2dec`, `__equals_dec`, `__less_dec` and `__num2dec`.
No public C body was found in those checked trees. Implementations here use the
observed instructions and these named routines as evidence, retaining the ROM's
existing symbol names. No assembly was copied into production sources.

## func_0201b5cc (`frexp`) — 188 bytes

`double func_0201b5cc(double value, int *exponent)` splits a double into a
signed fraction in [0.5, 1) in magnitude and a binary exponent. Zero and
nonfinite values pass through with exponent zero; subnormals are scaled by
2^54 before extraction. Matches 100%, including the `_dmul` relocation.
The archived `frexp` has the same instructions. A union-based bit view initially
produced 180 bytes (93.70%); the signed-word pointer view used by the original
MSL algorithm preserves the stack reloads and matches the 188-byte target.

## func_0201c1e4 (`__equals_dec`) — 224 bytes

`int func_0201c1e4(const MslDecimal *left, const MslDecimal *right)` compares
numeric decimal magnitudes. A leading zero denotes zero; otherwise exponents
must agree, paired digits must match, and any remaining digits must be zero.
Signs are ignored. Matches 100%. Source evidence: archived `__equals_dec`.

## func_0201c2c4 (`__less_dec`) — 224 bytes

`int func_0201c2c4(const MslDecimal *left, const MslDecimal *right)` orders
numeric decimal magnitudes using leading-zero checks, signed exponents and
lexicographic digit comparison. Extra zero digits do not change the magnitude.
Signs are ignored. Matches 100%. Source evidence: archived `__less_dec`.
For both comparison helpers, declaring the index before the shared length
reproduces the original register allocation.

## func_0201c7c8 (`__num2dec`) — 168 bytes

`void func_0201c7c8(const MslDecimalFormat *format, double number,
MslDecimal *value)` obtains the precision from request offset two, converts with
`func_0201c648`, rounds with `func_0201bb34`, pads to the requested precision
(capped at 32), adjusts the decimal exponent and translates digits to ASCII.
Special values whose first digit exceeds nine pass through. Matches 100%.
Source evidence: archived `__num2dec`, including the three-argument ABI with the
double occupying r1/r2 and output pointer in r3. The header exposes only the
observed request prefix, with caller-owned storage.

## func_0201bb74 (`__ull2dec`) — 204 bytes

Expected signature: `void func_0201bb74(MslDecimal *value, u64 integer)`.
Converts an unsigned integer to numeric decimal digits by remainder/division
by ten and reversal, clearing sign and setting exponent to length minus one.
Zero produces length zero and exponent -1. **Not retained.** A readable C
implementation emits the exact 204-byte instruction sequence after ordering
the reversal pointer declarations to match registers, but objdiff is 99.27%:
`integer % 10` references compiler intrinsic `_ull_mod`, whereas the target
relocation names `.L_0201f1a0`, an internal label inside `func_0201f194`.
The division call likewise names `_ll_udiv` instead of `func_0201f194`.
Archived `__ull2dec` confirms both intrinsic names. Renaming/splitting those
runtime symbols requires human changes to protected configuration; no symbol
alias, assembly or gate exception was introduced. Original remains delinked.

## _d2f (`func_0201d308`) — 260 bytes

Expected signature: `float _d2f(double value)`. Converts IEEE binary64 to
binary32 with nearest-even rounding, handling subnormal results, infinities,
NaNs and signed zero. **Not retained.** A standalone C bit algorithm using
64-bit significand shifts, remainder/halfway comparison and an explicit float
bit view compiled to 412 bytes rather than 260. The original uses `ip` for the
exponent and instruction flags (`lsls`, `andseq`, `addne`) to fold sticky-bit
rounding into shifts. A normal C float cast would call `_d2f` itself, so it
cannot implement this runtime intrinsic. Original remains delinked.

## _dleq (`func_0201e180`) — 164 bytes

Expected arguments: two doubles; returns an integer boolean plus CPSR flags.
Implements less-than-or-equal, testing unordered operands and signed zeros.
**Not retained.** The disassembly explicitly reads/writes CPSR using `mrs` and
`msr CPSR_f`, including carry and zero bits for special cases. C comparisons
would call this same runtime primitive and cannot express its caller-visible
flag contract. As with the previously documented `_dgeq`, inline assembly
would be needed to reproduce that sequence. Original remains delinked.

## _dls (`func_0201e224`) — 156 bytes

Expected arguments: two doubles; returns an integer boolean plus CPSR flags.
Implements strict less-than, including unordered operands and signed zeros.
**Not retained.** It explicitly sets CPSR carry using `mrs`, `orr` and
`msr CPSR_f` for unordered/zero paths. The same C and inline-assembly limits as
`_dleq` apply. Original remains delinked. The current symbol map already names
these three runtime intrinsics, while the task card uses their old addresses.

## Validation

`python3 tools/match_gate.py` reports 100% for all C definitions in this unit,
`python3 tools/checksum.py` reports all artifacts byte-identical to the original,
and `python3 tools/anticheat.py` passes. No unit tests are required by this card;
objdiff compares the generated instructions and relocations against the
delinked object.

## Hard list

- `func_0201d40c` (`_dfix`): hand-scheduled conversion; C scheduling differs.
- `func_0201d4e4` (`_dflt`): `clz` not reachable from C in this compiler.
- `func_0201d524` (`_dfltu`): `clz` not reachable from C in this compiler.
- `func_0201bae4`: C always emits a trailing `bx lr`; the ROM epilogue is
  symbolised separately as `func_0201bb30`.
- `func_0201d458` (`_ll_ufrom_d` / `_d_dtoull`): hand-written assembly; the
  `cmn`/`cmpeq` range test and shared return blocks do not come from C.
- `_dgeq`, `_dgr`, `_deq`: hand-written comparisons that return a boolean and
  leave the answer in CPSR for the caller; inline assembly would be required.

- `func_0201bb74` (`__ull2dec`): identical instructions, but the remainder and
  division runtime symbols need human configuration correction.
- `_d2f` (`func_0201d308`): C significand/rounding implementation is 412 bytes
  against the hand-scheduled 260-byte runtime intrinsic.
- `_dleq` (`func_0201e180`) and `_dls` (`func_0201e224`): CPSR-writing comparisons.

These twelve are candidates for a decomp.me scratch
(`FORGE_DECOMPME_OK=1 python3 tools/decompme.py`) or a human-written assembly
file if the project later allows per-function asm.

## M2-T1101 source evidence and results

Public known sources were checked before implementation. In addition to the
archived HeartGold assembly cited above, the reconstructed MSL C in zeldaret/tp
provides [`ansi_fp.c`](https://github.com/zeldaret/tp/blob/main/libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common_Embedded/Src/ansi_fp.c)
and [`e_log10.c`](https://github.com/zeldaret/tp/blob/main/libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_log10.c).
Sun's [fdlibm sources](https://www.netlib.org/fdlibm/) provide `s_cos.c`,
`s_sin.c`, `s_floor.c` and `e_sqrt.c`. Existing ROM symbol names are retained.
See DEC-541 for why typed calls to `_dadd` implement subtraction here.

### func_0201b27c — cosine, 368 bytes

`double func_0201b27c(double x)` uses the cosine kernel directly within pi/4,
propagates nonfinite inputs through x minus x, and otherwise reduces by pi/2
and selects signed sine/cosine by quadrant. Evidence: fdlibm `s_cos.c` and the
original kernel calls. **100% objdiff.** Initializing a local zero before the
range branch preserves the original register scheduling.

### func_0201b8d4 — sine, 372 bytes

`double func_0201b8d4(double x)` follows fdlibm `s_sin.c`: direct sine kernel
for small radians, nonfinite propagation, then quadrant-dependent signed
kernels after argument reduction. **100% objdiff.**

### func_0201c648 — __num2dec_internal, 384 bytes

`void func_0201c648(MslDecimal *value, double number)` handles signed zero and
single-character NaN/infinity markers, then decomposes the finite magnitude,
counts trailing mantissa bits, constructs a decimal power of two, converts the
integral significand and multiplies. Evidence: archived HeartGold
`__num2dec_internal` and public MSL `ansi_fp.c`. **100% objdiff.** A separate
bit-copy of the fraction preserves its register lifetime across the count
helper. The 32-digit local objects are 38 bytes, established by the original
stack offsets +12 and +50; the former oversized header buffer is corrected.

### func_0201bc40 — __timesdec, 388 bytes

`void func_0201bc40(MslDecimal *out, const MslDecimal *left,
const MslDecimal *right)` multiplies numeric magnitudes using a 64-byte digit
workspace and column carries. It retains 32 digits and rounds ties to even.
Evidence: public MSL `__timesdec`, which reproduces the original exactly.
**100% objdiff.** An initial independently reconstructed loop had the correct
388-byte size but different register allocation; the public C loop's separate
length temporary and pointer increments resolve it.

### func_0201d8c4 — square root (`_dsqrt`), 412 bytes; hard

Expected signature: `double func_0201d8c4(double x)`. **Not matched.** The
original uses CLZ normalization, ADCS/SBCS carry chains and RRX rounding.
Experiments with the project flags: fdlibm `e_sqrt.c` gave 724 bytes; a
restoring-loop u64 rewrite gave 512 bytes (extra spills, loop normalization).
No CLZ could be produced: ten candidate intrinsic names (extern calls and
`__has_intrinsic`) and three C leading-zero idioms (48/84/32 bytes) all
compiled to ordinary shifts, branches or calls. The two CLZ instructions
are at 0x0201d9d4 and 0x0201d9ec (low and high word respectively).
A further normalization probe counting shifts while the signed word was
positive emitted a 36-byte loop with LSL, CMP, ADD and BGT.


### func_0201b40c — floor, 448 bytes

`double func_0201b40c(double x)` rounds toward negative infinity by masking
fractional bits and propagating a carry for negative inputs. It preserves
signed zero and handles nonfinite values through addition. Evidence: fdlibm
`s_floor.c` matches all masks and the large-addition inexact checks.
**100% objdiff**, using the existing binary64 addition provider.

### func_020186d4 — log10, 472 bytes

`double func_020186d4(double x)` scales subnormals, splits the binary exponent,
and combines the logarithm with split log10(2) constants. Zero and negative
inputs set existing errno storage to 33 before exceptional division. Evidence:
public MSL `e_log10.c`. **100% objdiff.** Reading both words through signed
integer pointers reproduces the original reloads; a mixed signed/unsigned
pointer version emitted 464 bytes.

### func_0201de2c / _fadd — binary32 addition, 540 bytes; hard

Expected signature: `float _fadd(float left, float right)`. **Not matched.**
At `0x0201de34` the original has `bmi 0x0201ed68`, entering `_fsub + 12` in
`libs/NitroSDK/sdk_0201ed5c` past its sign dispatch. C cannot branch into
another function's interior, and the delink has no relocation for this branch
(needs human configuration follow-up). Experiments: promoting to double and
calling `_dadd` gave 56 bytes of helper calls; an integer-only rewrite gave
400 bytes with different operand swapping, register use and rounding.
An isolated sign-dispatch probe with a declared external `__fsub_start`
and `return __fsub_start(left, -right)` emitted stack saves, TEQ/BPL,
then BL relocations for both `_fsub` and `__fsub_start`. The target uses
EORS, EORMI and BMI without saving registers.

### M2-T1101 hard list

- `func_0201d8c4` (`_dsqrt`): CLZ/carry-chain runtime assembly; no C path to CLZ.
- `func_0201de2c` (`_fadd`): runtime assembly entering `_fsub + 12`; missing
  relocation at `0x0201de34` needs human configuration review.

Both functions have typed prototypes and comments in
`include/libs/MSL/msl_02017850.h`, are recorded in DEC-552 and on the shared
hard list in `docs/hard_functions.md`. Per the card's hard-function fallback
rule they stay delinked until a human opens a decomp.me scratch or revises the
card scope; matching them would instead need a per-function assembly exception,
the missing `__fsub_start` relocation and a CLZ-capable compiler path.

### M2-T1101 validation

Anticheat and all nine unit tests pass. The build reproduces every original
artifact byte for byte. With the previous documentation-only commit as the
diff, the default match gate checks nothing and exits 1. Running against
`FORGE_BASE=00fc9ac0^` includes the earlier C changes and passes for existing
definitions. Direct `tools/hand/cmp.py` checks confirm six exact matches and
report sizes 0/412 for `func_0201d8c4` and 0/540 for `_fadd`.

## M2-T1102 results

Four of the eight functions match. `func_0201afd8` and the three binary64
runtime routines stay in the delink. For the three runtime routines, typed C
implementations were built and measured before applying the hard-list fallback;
the public runtime sources and the concrete compiler results are recorded under
each function below.

### func_0201a0fc — cosine kernel, 800 bytes

`double func_0201a0fc(double x, double y)`: cosine of x + y radians for a
reduced angle. Evidence: fdlibm `k_cos.c` coefficients, thresholds and branch
structure. **100% objdiff.** A `hz = 0.5 * z` temporary in the small-angle
branch reproduces the evaluation order.

### func_0201b688 — ldexp/scalbn, 588 bytes

`double func_0201b688(double x, int n)`: x times 2^n with saturation.
Evidence: fdlibm `s_scalbn.c`; `func_0201cfac` calls it with a split exponent.
**100% objdiff.**

### func_0201be60 — __two_exp, 900 bytes

`void func_0201be60(MslDecimal *value, int exponent)`: decimal form of
2^exponent, from a string table or by recursive squaring. Evidence: the
converter `func_0201c648` and the structure of public MSL `ansi_fp.c`.
**100% objdiff.** The halving is written as the explicit sign-bit addition and
shift, because `exponent / 2` emits one instruction less than the original.

### func_0201c3a4 — decimal subtraction (__minus_dec), 676 bytes

`void func_0201c3a4(MslDecimal *result, const MslDecimal *left,
const MslDecimal *right)`: subtract magnitudes (left >= right), round half to
even on digits of right that fall beyond the result, and trim zeros. Evidence:
public MSL `ansi_fp.c` `__minus_dec`. **100% objdiff.** Earlier hand-written
variants differed in register allocation and were 672 bytes; the exact public
body (named `ib`/`i`/`ie`, `jb`/`j`/`jn` pointers, reset `ib` before the
trailing-zero trim, and the combined copy loop) reproduces the original. A
bounded 10-minute `decomp-permuter` run on the earlier 672-byte variant found
lower-scoring 684-byte candidates but no match; the public-body translation
then matched byte for byte.

### func_0201afd8 — sine kernel, 636 bytes; hard

`double func_0201afd8(double x, double y, int iy)`: fdlibm `k_sin.c`. **Not
matched** (hard). Two source forms were exercised:

- The exact public fdlibm `k_sin.c` source compiled with mwccarm 2.0/sp1p5 has
  the target's exact 636-byte instruction layout and register allocation, but
  its ten double-arithmetic calls use compiler runtime names: six `+` calls
  relocate to `_dadd` where the original calls `func_0201cff0`, and four `-`
  calls relocate to `_dsub` where the original calls `_dadd` at 0x0201da78
  (the same symbol-map mismatch recorded for `func_02017058`/`func_0201cff0`).
  No C operator can select different runtime helper names.
- Replacing additions/subtractions with explicit typed calls to the observed
  providers fixes every relocation and keeps the 636-byte size, but changes
  register allocation: the high word of `z` is kept in r7 instead of r6, and
  `v`/`r` shift from r7/r8/r6 to r8/r6/r7. A 1620-shape search over literals vs
  `static const`, high-word access form, stepwise polynomial, branch shape,
  integer types, operand and declaration order did not converge. Local
  `decomp-permuter import` + `timeout 600 decomp-permuter
  nonmatchings/func_0201afd8 -j 4 --stop-on-zero` was then run per AGENTS.md;
  it spent 10 minutes at base score 670 with no better candidate, confirming
  the gap is the explicit-call AST shape rather than a tunable declaration.
  Making `r` `volatile` changed the high-register choice to r6/r7 but forced
  stack spills, and a `static` `r` shrunk the function to 624 bytes; neither is
  a match. This joins the same runtime-symbol-name issue as `func_02017058`
  and needs a human compiler/symbol-map decision or a decomp.me scratch.

### Binary64 runtime source evidence (func_0201cff0, _dmul, _dadd)

The checked public NitroSDK/MSL reconstructions do not contain C bodies for
these routines. The matching source is hand-written runtime assembly in
pret/pokediamond (`b623abef`) under `arm9/asm/`:

- `RUNTIME_d_add.s` `_dadd`: 198 instructions (792 bytes), exactly
  `func_0201cff0`.
- `RUNTIME_d_mul.s` `_dmul`: 217 instructions (868 bytes), exactly `_dmul` at
  0x0201d560.
- `RUNTIME_d_sub.s` `_dsub`: 237 instructions (948 bytes), exactly the ROM symbol
  `_dadd` at 0x0201da78 (the symbol-map name mismatch is DEC-541).

Normalising only objdump alias syntax (`mov rd, rm, lsl #n` vs `lsl rd, rm, #n`,
`bhs` vs `bcs`, `blo` vs `bcc`, and local branch labels) makes each archived body
instruction-for-instruction identical to its 0x0201cff0/0x0201d560/0x0201da78
target. The archived sources also contain the paired interior entry labels
`__dadd_start` and `__dsub_start`: `func_0201cff0` branches to
`0x0201da88` (`_dadd + 0x10`) when the operand signs differ, and `_dadd`
branches to `0x0201d000` (`func_0201cff0 + 0x10`) when they differ. Those two
entry points are interior offsets of the opposite constructor symbol.

### func_0201cff0 — binary64 addition, 792 bytes; hard

`double func_0201cff0(double left, double right)` adds two IEEE binary64
values, with the sign-dispatched magnitude compare/swap, mantissa alignment,
carry/rounding and overflow/NaN/subnormal paths seen in `RUNTIME_d_add.s`.

C attempt (mwccarm 2.0/sp1p5, exact project flags): a typed standalone
implementation unpacked the two doubles through a `union { double; struct {
u32 lo, hi; } }`, extracted sign/exponent/53-bit significands, shifted the
smaller operand with sticky bits, added or subtracted magnitudes, normalised,
and rounded half-to-even. Representative core:

```c
double func_0201cff0(double left, double right) {
    MslAttemptDouble a, b, out;
    u32 ahi, alo, bhi, blo, asign, bsign, aexp, bexp, sign;
    u64 am, bm, mantissa;
    a.value = left; b.value = right;
    /* unpack sign, exponent and mantissa, handle inf/NaN/zero/subnormal */
    if (asign == bsign) mantissa = am + bm;
    else { /* compare/swap magnitudes, mantissa = am - bm */ }
    /* normalise, round half-to-even, pack into out.word.{lo,hi} */
}
```

Compiled result: **1312 bytes, 328 instructions, no relocations** vs target
792 bytes (198 instructions). `tools/hand/cmp.py` reports
`size 1312 vs 792`. The candidate has an 8-register frame with `sub sp`/spills
where the target has `push {r4, lr}`, and none of the target's three `adcs`,
one `adc` or three `rrx`/`rrxs` carry-rotation instructions; in particular C
cannot emit the conditional `bmi` into `_dadd + 0x10`. A second trivial probe
`return left + right;` compiles to a 12-byte `ldr ip; bx ip; .word _dadd`
tail rather than a body. Neither form can be retained. Original stays delinked.

### func_0201d560 (_dmul) — binary64 multiplication, 868 bytes; hard

`double _dmul(double left, double right)` multiplies two IEEE binary64 values.
Its body is `RUNTIME_d_mul.s`: `umull` partial products, an `adds`/`adcs`/`adc`
carry chain, exponent addition, and normalisation with two `clz` instructions.

C attempt (same compiler and flags): a typed standalone implementation unpacked
both words, added exponent fields, formed the 56-bit significand product,
normalised in a C loop, and rounded half-to-even. Result: **1116 bytes, 279
instructions, no relocations** vs target 868 bytes (217 instructions);
`tools/hand/cmp.py` reports `size 1116 vs 868`. The candidate has an
8-register frame with stack spills and loop normalisation, 0 `clz` against the
target's 2, and only 1 `umull` against the target's 4; it also lacks the
target's `adcs`/`movs` carry chains. A trivial `return left * right;` probe is
a 12-byte `ldr ip; bx ip; .word _dmul` tail. No earlier intrinsic probe emitted
`clz` from C, so the target's normalisation sequence is not reachable either.
Original stays delinked.

### func_0201da78 (_dadd) — binary64 subtraction, 948 bytes; hard

`double _dadd(double left, double right)` subtracts `right` from `left`
(DEC-541); its body is `RUNTIME_d_sub.s`: sign dispatch, magnitude compare and
subtraction, alignment with sticky bit, normalisation using `clz`, round/halfway
handling and the exponent-overflow paths.

C attempt (same compiler and flags): a typed standalone implementation unpacked
the words, toggled the right operand sign, aligned exponents with a sticky bit,
computed the signed magnitude difference, normalised in a C loop, and rounded
half-to-even. Result: **1316 bytes, 329 instructions, no relocations** vs target
948 bytes (237 instructions); `tools/hand/cmp.py` reports `size 1316 vs 948`.
The candidate has an 8-register frame with `sub sp`/spills, 0 `clz` against the
target's 2, 0 `sbcs` against 3, and no `adcs`; its first opposing-sign path also
enters through a normal branch inside the function rather than the target's
`bmi` to `func_0201cff0 + 0x10` (0x0201d000). A trivial `return left - right;`
probe is a 12-byte tail relocating to `_dsub`. Original stays delinked.

### M2-T1102 hard list

- `func_0201afd8` (sine kernel): exact fdlibm C matches instructions/registers
  but needs the `+` helper to relocate to `func_0201cff0` instead of `_dadd`
  and `-` to `_dadd` instead of `_dsub`; explicit calls preserve relocations
  but change register allocation, and a 10-minute local permuter run (score
  670) did not resolve it. Candidate for a human symbol-map/compiler decision
  or decomp.me scratch.
- `func_0201cff0`: hand-written `RUNTIME_d_add.s` assembly; typed C attempt
  1312 vs 792 bytes with no `adcs`/`rrx` carry rotates, and it conditionally
  branches to the interior entry `_dadd + 0x10` (0x0201da88), which C cannot
  express without inline assembly or a new symbol-map entry. Candidate for a
  per-function assembly exception or decomp.me scratch.
- `_dmul` (`func_0201d560`): hand-written `RUNTIME_d_mul.s`; typed C attempt
  1116 vs 868 bytes, lacking `clz` normalization, the four `umull` partial
  products and the `adds`/`adcs` chain. Needs compiler intrinsic/assembly support.
- `_dadd` (`func_0201da78`): hand-written `RUNTIME_d_sub.s`; typed C attempt
  1316 vs 948 bytes, lacking `clz`/`sbcs`/`adcs` sequences and branching to
  `func_0201cff0 + 0x10` (0x0201d000). Needs compiler intrinsic/assembly support.

## M2-T1119 results

### func_0201c870 — __dec2num, 1572 bytes

`double func_0201c870(const MslDecimal *d)` converts an MSL decimal value to
binary64. Evidence: the decimal copy, digit normalization, `__str2dec` overflow
bound, power-of-ten accumulation, `pow(5.0, ...)`/`ldexp` scaling, neighbour
refinement loop and sign restore match the public MSL `ansi_fp.c` `__dec2num`
body instruction for instruction. Shared constants and tables are referenced at
`data_0213cf90`, `data_0213d310` and `data_0213d1fc`; `pow` goes through the
two-argument wrapper `func_0201ba6c`. **100% objdiff.**

The decimal sign field must be `s8` so its reads emit `ldrsb`, matching the
original. Explicit calls to `_dmul` and `func_0201cff0` preserve the required
relocations and reproduce the original `r9`/`sl` high-word allocation; the
infinity test in the refinement loop is written as a `switch` on
`func_0201cf3c(next_guess)` so its `case 2` branch takes the original `beq`
shape.

## M2-T1120 results

### func_02019a34 — __ieee754_rem_pio2, 1736 bytes

`int func_02019a34(double x, double *y)` reduces `x` modulo pi/2 into
`y[0] + y[1]` and returns the quadrant. Evidence: the pi/4 early return, the
signed special cases near pi/2 with the split pi/2 constants, the medium-size
`fabs`/`_dfix`/`_dflt` scaling with up to three refinement stages, and the
large-argument `_dfix`/`_dflt`/`two24` split feeding `func_0201a41c`
(`__kernel_rem_pio2`) match the public fdlibm `e_rem_pio2.c` body instruction
for instruction. **100% objdiff.**

The `npio2_hw` and `two_over_pi` tables sit in the delinked rodata gap at
`0x0212b184` and `0x0212b204` with no `symbols.txt` entry. `two_over_pi` is
passed as its fixed ROM address; `npio2_hw` is anchored through the preceding
code symbol as `(u8 *)func_021261d8 + 0x4fac` so the literal load matches
without emitting a new rodata section (See DEC-009). Explicit `_dadd`,
`func_0201cff0`, `_dmul` and `_deq` calls preserve the original helper
relocations; writing the `_deq` zero-term loop as a truthiness test reproduces
the original flag-based branches.

## M2-T1121 results

### func_02017f9c — __ieee754_log, 1848 bytes

`double func_02017f9c(double x)` is the natural logarithm. Evidence: public
fdlibm `e_log.c` matches the subnormal scaling by `two54`, exponent/mantissa
split and `0x95f64` normalization, small-|f| series, the rational
approximation constants `Lg1`..`Lg7`, the `0x6147a`/`0x6b851` branch selector,
and the `ln2_hi`/`ln2_lo` reduction. Zero returns `-two54/zero`, negative inputs
store `EDOM` (33) in the existing errno storage and return `(x-x)/zero`.
**100% objdiff.**

`zero` is the existing MSL zero at `data_02155d34`, and additions/subtractions
use the observed `func_0201cff0`/`_dadd` providers (DEC-541) while `_dmul`,
`/` and casts keep their compiler spellings. Two source forms are required for
the original callee-saved register allocation: the `ln2_hi * dk` small-argument
return uses `*`, and the series computes `w = z * z` with `*`; explicitly
calling `_dmul` in those two places swaps `r6`/`r7` and `fp`/`sl` and leaves
the frame one word short (40 vs 44 bytes).
