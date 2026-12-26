# libs/MSL/msl_02017850.c

## Current worker verification

Retained all six matching card definitions and clarified the numeric-digit,
output-storage and special-value contracts in their C comments. No new
matching definition was obtained for square root or float addition.

Two additional square-root normalization probes used ordinary unsigned C:
a left-shift loop counting leading zeros, and a binary search testing the
upper 16, 8, 4, 2 and 1 bits. With the project's mwccarm 2.0/sp1p5 flags,
these compiled to 48 and 84 bytes respectively; neither emitted CLZ.
These probes were compiled outside the repository. Together with the earlier
intrinsic probes, they leave the original CLZ normalization unresolved.

Fresh inspection of the delink confirms `_fadd + 8` branches to section
offset `0x7518` without a relocation, outside this unit's text. The existing
cross-unit relocation issue below remains for human investigation.

The objdiff report confirms 100% for `func_0201b27c`, `func_0201b8d4`,
`func_0201c648`, `func_0201bc40`, `func_0201b40c` and `func_020186d4`;
`func_0201d8c4` and `_fadd` still report 0%. The eight-function acceptance
criterion remains unmet, despite preserving all six existing matches.

Validation after these edits: anticheat passes; all nine unit tests pass;
the match gate builds successfully and reports all 26 definitions in the
changed C file at 100%; checksum reports all artifacts byte-identical.
The two missing definitions are excluded from that gate's count.

## M2-T1101 public-source verification

The current checkout already contains six matching C definitions for this card.
The two hard cases below remain unresolved; this update adds source evidence,
not additional C matches. Public-source lookup found both routines in
pret/pokediamond at commit `b623abef1b4dfe204ca50aab42447ac00c134290`:

- [`RUNTIME_d_sqrt.s`](https://github.com/pret/pokediamond/blob/b623abef1b4dfe204ca50aab42447ac00c134290/arm9/asm/RUNTIME_d_sqrt.s):
  `_dsqrt` assembles to exactly the target's 412 bytes, including all constants,
  with the unresolved errno word zero in both objects. This establishes the
  identity of `func_0201d8c4`; the external errno relocation must still be
  checked separately when comparing linked code.
- [`RUNTIME_f_add.s`](https://github.com/pret/pokediamond/blob/b623abef1b4dfe204ca50aab42447ac00c134290/arm9/asm/RUNTIME_f_add.s):
  the first 540 bytes match `_fadd` except the branch instruction at offset 8.
  The public source explicitly branches to `__fsub_start`, confirming the
  cross-unit interior entry described below. Its final eight bytes are an
  additional unreferenced NaN return, outside this target's 540-byte function.

These comparisons were performed by assembling the public sources in `/tmp`
after adapting only assembler directives and conditional mnemonic spelling,
then comparing `.text` bytes against the delinked object. No assembly source,
binary assets, or unmatched replacement C were added to the repository.
Both sources are assembly and therefore cannot serve as the card's required
readable C implementations. The existing hard list remains applicable.

Validation: anticheat, all nine unit tests, match (17 definitions selected by
the gate), and checksum pass. This does not fulfill the requirement for eight
matching card functions: square root and `_fadd` still lack C definitions.

Twenty functions in this delink unit are reconstructed as readable C and match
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

Forwards a double to `func_020188ac`. Same tail-call shape and double callers as
the other three wrappers. Matches 100%.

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

### func_0201d8c4 — square root, 412 bytes; hard

Expected signature: `double func_0201d8c4(double x)`. Evidence: exponent
normalization and restoring square-root loops, with signed-zero and domain
handling. **Not retained.** The public fdlibm `e_sqrt.c` bit-by-bit algorithm
adapted to the ARM word order compiled to 724 bytes versus 412. The target
uses CLZ normalization, ADC/SBC carry chains, RRX rounding and a shared
exception path; the C candidate uses explicit carry tests and additional
rounding operations. Original remains delinked. A dedicated ARM matching
scratch is needed; no assembly or instruction data was added.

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

Expected signature: `float _fadd(float left, float right)`; the current symbol
map already uses `_fadd`. Evidence: operand sign split, exponent alignment,
sticky-bit accumulation, normalization and nearest-even rounding in the
original. **Not retained.** A C candidate promoted operands to double, called
the existing binary64 addition provider and narrowed the result. It compiled
to 56 bytes of conversion/helper calls rather than the 540-byte ARM body.
That approach also does not establish the original NaN payload conventions.
The target uses caller registers, condition flags and RRX to implement its
own arithmetic; a normal float addition would recursively call this intrinsic.
Original remains delinked; a dedicated integer-arithmetic scratch is needed.

### M2-T1101 hard list additions

- `func_0201d8c4`: square root, 724-byte fdlibm C candidate versus 412-byte target.
- `func_0201de2c` (`_fadd`): hand-written binary32 addition, C promotion candidate
  emits helper calls rather than the original arithmetic.

### M2-T1101 validation

The six retained functions each report 100% in objdiff, including relocations.
The full build/checksum, anticheat and project unit tests pass. This card does
not require new tests; instruction comparison is the acceptance oracle.
The unit continues to link from its original delink, as required by the card.

### M2-T1101 attempt 2 — unresolved acceptance blocker

The reviewer requires both remaining functions or an explicit scope revision.
Neither function has been matched; the existing hard list is not approval to
claim this card complete.

A fresh square-root candidate expressed the original two restoring loops with
unsigned 64-bit remainder, trial, partial-root and result values, including the
original errno 33 and NaN-bit path. With the project's exact mwccarm 2.0/sp1p5
flags it produced 512 bytes, compared with the original 412. Disassembly shows
additional stack spills, generic 64-bit comparisons, and loop-based subnormal
normalization instead of the target's CLZ path. This improves on the previous
724-byte fdlibm candidate but does not establish a match.

A fresh integer-only float-add candidate split the sign, delegated opposite
signs to the existing `_fsub`, aligned extended significands with sticky bits,
and rounded ties to even. It produced 400 bytes compared with the original
540. It still differs in operand swapping, exceptional paths, register use,
and carry/rotate rounding. It is an experimental candidate, not a verified
replacement for the original NaN conventions. Neither scratch candidate is
retained in production or claimed as complete.

Direct object comparisons confirm that both scratch objects fail the exact
instruction comparison. The scratch sources and objects were compiled outside
the repository; no assembly, instruction arrays or unmatched C were added.

Infrastructure limitation: `tools/match_gate.py` enumerates only definitions
present in changed C files. It does not require all task-card symbols to be
present. Consequently a passing match gate validates the six retained card
functions but cannot prove this eight-function card complete. The gate and
human-owned configuration were not modified. An explicit acceptance-scope
revision is still required to approve the two deferrals; otherwise the card
remains incomplete.

### M2-T1101 attempt 3 — compiler and delink investigation

The two-function acceptance blocker remains unresolved. No scope revision has
been received, and no additional production C definition is claimed as matched.

For square root, the original instructions at `0x0201d9d4` and `0x0201d9ec`
are CLZ instructions used to normalize subnormal operands. Seven standalone
probes were compiled with the exact project flags (`-O4,p -proc arm946e
-enum int -lang c99 -Cpp_exceptions off -interworking -gccinc -nolink
-msgstyle gcc -sym on`) using mwccarm 2.0/sp1p5. Each probe declared
`extern unsigned NAME(unsigned);` and returned `NAME(x)` from a typed wrapper.
The tested names were `__clz`, `__CLZ`, `__builtin_clz`,
`__count_leading_zeros`, `__cntlzw`, `_CountLeadingZeros`, and
`__builtin_arm_clz`. Every object contained a 12-byte indirect tail call and an
`R_ARM_ABS32` relocation to the declared name; none emitted CLZ. These probes
rule out those spellings as compiler intrinsics under the current flags; they
do not prove that every possible C formulation fails.

For `_fadd`, inspecting the delinked object exposed an additional infrastructure
problem. The instruction at `0x0201de34` (object `.text + 0x65e4`) is
`bmi 0x0201ed68`, entering `_fsub + 12` in
`libs/NitroSDK/sdk_0201ed5c`. The target skips `_fsub`'s sign-dispatch prefix
and starts at its unsigned operand subtraction. `arm-none-eabi-readelf -r`
shows no relocation at that branch, and the protected relocation configuration
has no entry for its source address. In the delinked MSL object the instruction
therefore points outside its `.text` section (`0x7518`, section size `0x6afc`).
A normal C reference to an external helper would emit a relocation, so this
cross-unit entry needs human configuration investigation in addition to the
remaining instruction-matching work. No protected configuration was changed.

The public-source lookup was repeated against pret/pokeheartgold's current
tree and its pre-library-cleanup tree
[`763ea28d`](https://github.com/pret/pokeheartgold/tree/763ea28d0e6b5c2e1cab786c174146caabac175b/lib/MSL_C).
No replacement matching C body for either missing function was found there.
The compiler probes remained outside the repository.

Validation rerun: the build invoked by `tools/match_gate.py` succeeded;
anticheat, all nine project tests, match, and checksum passed. The report
individually confirms the six retained card functions at 100%, while
`func_0201d8c4` and `_fadd` remain at 0%. Thus these passing commands do not
satisfy this card's eight-function acceptance criterion.

### Reviewer follow-up — decision reference and remaining blocker

The MSL subtraction relocation decision now uses the unique identifier DEC-541;
the graphics-wrapper DEC-032 is unchanged. Both MSL references use DEC-541.

A further compiler capability probe used mwccarm's own `__has_intrinsic` operator,
rather than externally declaring a possible builtin. With the project flags,
it returned zero for `__clz`, `__CLZ`, `__builtin_clz`,
`__count_leading_zeros`, `__cntlzw`, `_CountLeadingZeros`,
`__builtin_arm_clz`, `_clz`, `__builtin_clzll` and `__builtin_arm_clz32`.
Each probe compiled to `mov r0, #0; bx lr`. This confirms that these names
are not advertised intrinsics; it does not prove a C match is impossible.
The scratch source/object remain outside the repository.

The requested implementations of `func_0201d8c4` and `_fadd` are still absent.
No explicit scope revision has been obtained. The card remains incomplete.
Human infrastructure follow-up: investigate the missing relocation from
`0x0201de34` to `_fsub + 12` (`0x0201ed68`) in the protected ARM9 relocation
configuration. Correcting this alone would not supply either missing C match.

The final worker follow-up also tested compiler recognition of three ordinary
C leading-zero algorithms with the exact project flags: a left-shift loop,
successive 16/8/4/2/1-bit mask tests, and a right-shift bit-count loop. The
resulting bodies were respectively 48, 84 and 32 bytes; disassembly contains
shifts and branches, with no CLZ instruction. This checks optimization of C
idioms in addition to the earlier intrinsic-name probes. Scratch code stayed
outside the repository. It does not establish that all C formulations fail.
The `_fadd` branch and absent relocation were rechecked in the delinked object;
the infrastructure issue remains. Neither requested missing definition has
been supplied, so the reviewer blocker remains unresolved.

Final worker validation: `ninja` succeeds, anticheat passes, all nine unit
tests pass, match reports all 26 selected C definitions at 100%, and checksum
reports all artifacts byte-identical. The selected-definition gate result
does not cover either absent definition or satisfy the eight-function card.

Follow-up validation: anticheat, all nine unit tests, match (1,588 selected
definitions across changed files), and checksum pass; checksum reports all
artifacts byte-identical. The fresh report individually confirms the six card
matches at 100% and both missing functions at 0%. A passing gate therefore
does not resolve the reviewer blocker. `git diff --check` also passes.

### M2-T1101 attempt 4 (claude) — status recheck

Rebuilt and re-compared each card function with `tools/hand/cmp.py`: the six
retained functions (`func_0201b27c`, `func_0201b8d4`, `func_0201c648`,
`func_0201bc40`, `func_0201b40c`, `func_020186d4`) report OK. `func_0201d8c4`
and `_fadd` are still absent; the ROM square root contains CLZ/RRX/ADCS/SBCS
sequences that mwcc 2.0/sp1p5 does not emit from C (see the probes above),
and `_fadd` branches without a relocation into `_fsub + 12` in another unit.
Both stay on the hard list for a human decision (decomp.me scratch or an
acceptance-scope revision). Gates: anticheat, tests, match and checksum pass.
