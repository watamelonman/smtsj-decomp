# NitroSDK unit 02012080

This unit is the Metrowerks MSL formatted-output support that the original link
placed in the NitroSDK region. The three symbols are the public MSL routines
`long2str`, `longlong2str` and `double2hex` from `printf.c`; the first and third
were recovered from the public MSL source used by the Zelda decomps
(`zeldaret/tww` / `zeldaret/ss` and `SMGCommunity/Petari`) and verified against
the delinked instructions. The second is the same public `longlong2str` body,
but its two 64-bit division helpers cannot be named by C (see the hard list).

The descriptor types stay private to this TU: the original passes
`print_format` by value (six bytes in r2/r3 and the two ints on the stack), and
the decimal view is the 32-digit form requested by `double2hex`. The shared
string literals (`0x0p0`, `INF`/`inf`, `NAN`/`nan`) live in the MSL data gap as
`data_0213d1bc`..`data_0213d1f0`; the C declarations refer to those existing
symbols rather than creating new read-only data. The byte copies use the
compiler's `__memcpy` intrinsic, which the original also used: it expands to the
same paired byte loads/stores with no call and no inline assembly.

| Function | Evidence and contract | Result |
| --- | --- | --- |
| `func_02012080` | Public MSL `long2str`. Converts `s32` to digits backwards from `buff`, stores the terminator at `buff[-1]` and returns the first digit. The conversion character selects base 8/10/16 and lower/upper case, `precision` and `alternate_form` control leading zeros and the `0x`/`0` prefix, and the sign mode adds `-`, `+` or a space. INT_MIN keeps its unsigned magnitude instead of overflowing. The division helper `_u32_div_f` returns quotient and remainder. | 100% |
| `func_020122cc` | Public MSL `longlong2str`. Same backward decimal/octal/hex conversion for a 64-bit value, including the INT64_MIN guard and the same precision, prefix and sign rules. The instruction sequence matches byte-for-byte, but `%` and `/` on `u64` emit relocations `_ull_mod` and `_ll_udiv`, while the delinked target records the internal target labels `.L_0201f1a0` and `func_0201f194`. objdiff therefore cannot score the two calls at 100% without a protected symbol-map change; the function is left in the delink. | Not retained (hard list) |
| `func_020125c8` | Public MSL `double2hex`. Validates the precision against `MAX_FORMAT_DIGITS` (509, the MSL 512-byte conversion buffer less prefix/sign/point/terminator headroom), converts with `func_0201c7c8` (`__num2dec`), emits the shared zero/infinity/NaN strings, then formats the exponent with `func_02012080` and walks the mantissa nibbles as `0x1.<hex>p<exp>`. The local double is byte-reversed first because the mantissa walk indexes big-endian element order, and `func_0201b3ec` supplies the absolute value for the zero test. `buff` is caller-owned; special values return up to six bytes before it, as in the original. The staging and reversal exist for code generation, not behaviour; see DEC-046. | 100% |

## Source lookup

The two retained bodies follow the public MSL sources named above; the
reconstructed `libs/MSL/msl_02012aa4.c` formatted-output engine (the C unit
built from the original 02012aa4 object) and `libs/MSL/msl_02017850.c` decimal
helpers establish the call signatures and the local decimal layout. The
unobtainable parts were reconstructed from the delinked instructions, not
guessed: the INT_MIN guard, the ARM little-endian byte reversal and argument
staging in `double2hex` (DEC-046), and the exact printer-format register
layout.

## Hard list

| Function | Best result | What was tried |
| --- | --- | --- |
| `func_020122cc` | 100% of instructions and reloc targets by address; objdiff rejects the helper names | Reproduced the public `longlong2str` body with `print_format` passed by value. The generated code matches every instruction, including both 64-bit division call sites, but the compiler emits the intrinsic names `_ull_mod` and `_ll_udiv`. The delinked target names the same addresses `.L_0201f1a0` (the internal remainder entry) and `func_0201f194` (the quotient entry). This is the same symbol-map limitation documented for `__ull2dec` in `libs-msl-msl-02017850.md`: fixing it requires adding those intrinsic names to the protected symbol configuration. No alias, assembly or gate exception was added; the function remains in the delink so the ROM stays byte-identical. A decomp.me scratch cannot make the compiler emit the protected names either, but a human can decide whether to export `_ull_mod`/`_ll_udiv` aliases. |

## Validation

`python3 tools/hand/cmp.py func_02012080 libs/NitroSDK/sdk_02012080.c` and
`python3 tools/hand/cmp.py func_020125c8 libs/NitroSDK/sdk_02012080.c` report
both retained functions identical to the ROM, including relocation symbols.
`python3 tools/match_gate.py` reports all C functions in the changed files at
100%, `python3 tools/checksum.py` reports every artifact byte-identical, and
the anticheat and unit-test gates pass.
