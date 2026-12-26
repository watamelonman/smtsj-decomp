# libs/MSL/msl_02012aa4.c

Twenty-two functions in this delink unit are reconstructed as readable C and
match at 100% with mwccarm 2.0/sp1p5. Seven of the eight M2-T1055 targets
match; qsort remains delinked because its epilogue is a separate symbol.
The unit stays linked from the original until a human marks it complete.

Public source was checked in pret/pokeplatinum, pret/pokeheartgold and
pret/pokediamond. The matching C was found in
[zeldaret/tp MSL string.c](https://github.com/zeldaret/tp/blob/main/libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/string.c)
and [MSL strtoul.c](https://github.com/zeldaret/tp/blob/main/libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/strtoul.c).
The non-GCN zero-byte check is required. The unsigned wrapper assigns the
saturated value before setting errno; this reproduces the original return.
Existing linker names are preserved.

The module adds no new dependency and does not change an architectural boundary.

## func_02013b50 — 68 bytes

Bounded output callback: appends `length` bytes to the state buffer, clipping to
the remaining capacity, advances the state position and returns 1. The state is
`{buffer, size, position}`; the subsequent `position` reload shows the original
updates the field in place after the copy (the copy could alias the state).
Matches 100%.

## func_02013b94 — 104 bytes

vsnprintf core: builds the `{buffer, size, position}` state on the stack, calls
`func_0201332c` with `func_02013b50` as the write callback, then terminates the
buffer. A result smaller than `size` writes at `result`; an exactly full buffer
writes at `size - 1`; a null buffer is left alone. Returns the formatter's
result, which may exceed the buffer size. Matches 100%.

## func_02013bfc — 24 bytes

vsprintf: forwards the buffer, format and argument list to `func_02013b94` with
size -1. The tail call copies only the size argument, which identifies the
unbounded variant of the formatter. Matches 100%.

## func_02013c14 — 40 bytes

snprintf: passes the caller's size to `func_02013b94` and builds the variadic
argument pointer from the rounded address of `format` plus one word. The
`push {r0-r3}` / register-save prologue is the standard AAPCS/MSL varargs
sequence. Matches 100%.

## func_02013c3c — 44 bytes

sprintf: the same varargs prologue, but the size is forced to -1, so no bound is
applied. Matches 100%.

## func_02012aa4 — 292 bytes

Decimal rounding helper used by the `%e`/`%f`/`%g` formatter: rounds the digit
string at `index` half to even, propagates the carry, and either drops trailing
zeros (setting the digit count) or bumps the decimal exponent and leaves a single
`1`. A negative index resets the value to `0` with exponent 0. The struct layout
`{sign, pad, exponent, length, digits[]}` is fixed by the only caller
`func_02012bc8`, which passes a pointer to its decimal state; the field offsets
(2, 4, 5) appear directly in the instruction stream. The two "reset to zero"
sites share one block, which is why the source uses a `zero` label. Matches 100%.

## func_0201509c — 84 bytes

vsscanf core: rejects a null or empty input with -1, initialises the
`{input, atEnd}` reader state, and calls `func_020142c4` with `func_02015018` as
the character callback. The trailing constant argument selects the scanner
variant used for strings; the engine reads it from the caller's stack. Matches
100%.

## func_020150f0 — 40 bytes

sscanf: builds the same variadic argument pointer and forwards it with the input
and format strings to `func_0201509c`, which rejects null or empty input before
scanning. Matches 100%.

## func_02015018 — 132 bytes

Character source callback for the MSL scanner: operation 0 reads the next byte
and returns -1 at the terminator (setting `atEnd`), operation 1 pushes a byte
back (or clears `atEnd`), and operation 2 reports `atEnd`. Evidence: the callback
is the value passed to `func_020142c4` by `func_0201509c`, and every branch maps
directly onto the three-operation contract of a `scanf`-style source. The pushed
byte is returned unchanged; the default operation returns 0. Matches 100%.

## func_02015118 — 28 bytes

strlen: walks the signed bytes of the string until the NUL terminator and returns
the count excluding it. The loop starts at -1 and increments before each test, so
an empty string returns zero. Matches 100%.

## func_020151fc — 80 bytes

strncpy: copies bytes until the source terminator or the count runs out; if the
terminator was copied, the remaining destination bytes are zero-filled. Returns
the destination pointer. The byte-reload in the loop is the assignment result
being retested. Matches 100%.

## func_0201524c — 48 bytes

strcat: scans to the destination terminator with a post-incrementing cursor,
steps back onto the NUL, then copies the source including its terminator. Returns
the original destination pointer. Signed-byte loads reproduce the original
instruction selection. Matches 100%.

## func_0201527c — 80 bytes

strncat: locates the destination terminator, then copies while the source is
non-empty and the count remains, always writing one final NUL. Returns the
destination pointer. The count is tested before the loop so a zero count leaves
the destination untouched apart from the terminator. Matches 100%.

## func_020152cc — 276 bytes

strcmp: compares two NUL-terminated strings and returns the signed difference of
the first differing unsigned byte pair, or zero when equal. When both pointers
share alignment the compiler emits a word-at-a-time comparison using the
`(word + 0xfefefeff) & ~word & 0x80808080` zero-byte test; the byte tail
preserves the ANSI result when the word test reports a candidate. Matches 100%.

## func_020153e0 — 52 bytes

strncmp: compares unsigned bytes up to `count`, returning the signed difference
of the first differing pair; equal prefixes stop early at NUL, and a zero count
returns zero. The byte-assignment order preserves the original register
allocation. Matches 100%.

## func_02015414 — 60 bytes

strchr: scans signed bytes with a post-incrementing pointer, returns the byte's
address when it equals the character, and returns the terminator address when the
character is zero. Otherwise a missing character returns null. Matches 100%.

## func_02015450 — 72 bytes

strrchr: keeps the current byte in a register, records the address of each match,
and advances a lookahead pointer by one. At the terminator it returns the last
record (or the terminator address when the character is zero), otherwise null.
Matches 100%.

## func_02015498 — 108 bytes

strstr: an empty substring returns the input; otherwise it tries each haystack
position whose first byte matches, comparing the remainder in lockstep and
reporting a match when the substring cursor reaches its terminator. The unsigned
byte loads distinguish it from the signed byte helpers above. Matches 100%.

## Validation

`python3 tools/match_gate.py` reports 100% for all twenty-two C
definitions in this unit, `python3 tools/checksum.py` reports all artifacts
byte-identical to the original, and `python3 tools/anticheat.py` passes. No new
unit tests are required by this card; objdiff compares the generated instructions
and relocations against the delinked object.

## func_02015134 — 200 bytes (strcpy)

Matches 100% using the public MSL alignment prefix, word-copy loop and byte
tail. Keeping the source's assignment expression for the alignment test fixes
the register allocation that blocked the earlier reconstruction.

## func_02016fa4 — 152 bytes (strtoul)

Matches 100% using the public MSL unsigned wrapper. It passes INT_MAX as the
scan width, optionally stores the end cursor, saturates to UINT_MAX and sets
ERANGE on overflow, otherwise applies unsigned negation. The earlier strtol
identification was incorrect: there is no signed-range saturation check.

## func_02016750 — 1000 bytes (32-bit integer parser)

Matches 100% using the public MSL state machine: skip whitespace, consume sign,
auto-detect octal/hexadecimal prefixes, validate digits for bases 2 through 36,
and track overflow while consuming the complete valid digit sequence. The
callback owns its context; output pointers receive count, sign and overflow.
Character classification uses the original 128-entry table at 0x0212b01c and
uppercase mapping at 0x0212af9c, with the original signed range checks.

## func_02016b38 — 1132 bytes (64-bit integer parser)

Matches 100% using the same public source with a 64-bit accumulator, maximum
value and division. The compiler emits the original 64-bit division helper.

### Symbol configuration prerequisite

The borrowed tables are declared as `data_0212b01c` (u16 classification) and
`data_0212af9c` (u8 uppercase mapping). The original literals have no relocations
and neither address has a symbol in config/arm9/symbols.txt. A human must name
these existing tables at those addresses before marking the unit complete;
otherwise the C object has unresolved table references. No table contents are
invented or copied into this TU. Absolute pointer expressions were also tried:
they produce equivalent code, but mwcc folds the addresses into additions,
reducing objdiff to 94.16% and 94.84%. Symbol declarations produce the original
literal-load instructions (100%). The checksum build still uses the delink.

## Completion status

M2-T1055 is incomplete. Passing gates for the existing C definitions does not
validate the omitted eighth target or link the C table references. See DEC-541.

Reviewer follow-up verified the full 356-byte range. Compiling the documented
candidate after the existing C definitions with the Ninja compile flags produced
a 0x164-byte function. Comparing its entire text section against the delink's
.text at offset 0x11c4 found zero byte differences, including the final two
instructions. The unconditional branch at +0x158 returns to +0x58, so execution
does not fall through to the restore at +0x15c. The configuration still splits
the range there. A byte comparison across two symbols cannot certify a
single-symbol objdiff match.

The build, anticheat, nine unit tests and checksum passed. With no changed C
definitions the match gate checked nothing. The generated unit report shows
seven requested targets at 100% and `func_02013c68` at 0%.

Human-owned configuration handoff:

- Review `config/arm9/symbols.txt`: combine the 348-byte `func_02013c68`
  body and eight-byte `func_02013dc4` restore into a 356-byte qsort symbol
  if the control flow confirms the shared boundary, then regenerate the delink.
- Define the existing tables at 0x0212b01c and 0x0212af9c with the names used
  by the C declarations before linking this TU from C.
- Reconstruct and validate qsort against the corrected boundary; require all
  eight targets at 100% and checksum validation before declaring completion.

## M2-T1056 targets

Three of the five M2-T1056 targets match at 100%; `func_0201332c` and
`func_02015504` stay linked from the delink (see the hard list). The C follows
the public MSL scanf/printf sources (zeldaret/tp `scanf.c`, `printf.c`).

### func_02013dcc — 1272 bytes (scanf parse_format)

Parses one scanf conversion spec after `%`: assignment suppression, field
width, size modifiers (`hh`, `h`, `l`, `ll`, `L`, `j`, `z`, `t`) and the
conversion character, building the `%[...]` character-set bitmap. Returns the
cursor past the spec. Evidence: its only caller is the input engine below, and
the default spec it copies first is `data_0212b11c`. Matches 100%.

### func_020142c4 — 3412 bytes (scanf __sformatter)

Formatted-input engine: matches literal and whitespace format bytes, then for
each spec reads through the `ReadProc` callback and stores integers (via
`func_02016750`/`func_02016b38`), floats (via `func_02015504`), strings,
character sets and `%n` counts. Returns the conversion count, or -1 on EOF
before any conversion. Evidence: `func_0201509c` (vsscanf) calls it with the
string reader `func_02015018`. Matches 100%.

### func_02012bc8 — 1892 bytes (printf float_conv)

Formats a double for `%e`/`%f`/`%g` conversions: converts with
`func_0201c7c8`, rounds via `func_02012aa4`, and writes digits, exponent and
sign backwards into `buff`, handling inf/nan strings. Matches 100%.

## Hard list

### func_02013c68 — 348 bytes (qsort) and func_02013dc4 — 8 bytes

The reconstruction implements the MSL heapsort (gap start `n/2 + 1`, sift-down,
swap the shrinking last element) and reproduces every instruction, but objdiff
reports 97.70% because mwcc 2.0 appends an out-of-line frame restore after the
outer loop's back edge. In the delinked image that same block is the separate
eight-byte symbol `func_02013dc4` (`add sp, sp, #16; pop {...}`), which the
splitter did not fold into `func_02013c68`. A single C function therefore cannot
match the qsort symbol while also emitting the block the original compiler placed
after it. Both blocks are left in the delinked object; revisit only if the symbol
boundary itself is corrected.

Attempt 3 re-derived the candidate from the zeldaret/tp MSL qsort. The swap
loop needs `signed char` elements (for `ldrsb`) and `n = size` as the first
for-initialiser (for the `mov r2, r8` ordering). With those, `tools/hand/cmp.py`
shows all 87 instructions identical, and the C body has only one extra
`add sp, sp, #16; pop {...}` at the end. With the real build, objdiff reports
97.70%, and all of the difference is that trailing block. The original object
therefore had the same dead epilogue inside qsort, so this is purely a
symbol-boundary problem. The verified source:

```c
typedef s32 (*MslCompareFn)(const void *left, const void *right);

void func_02013c68(void *base, u32 count, u32 size, MslCompareFn compare)
{
    u32 left, right, child;
    s8 *leftPtr, *rightPtr, *parentPtr, *childPtr, *siblingPtr;
    s8 *p, *q, t;
    u32 n;

    if (count < 2)
        return;
    right = count;
    left = right / 2 + 1;
    leftPtr = (s8 *)base + size * (left - 1);
    rightPtr = (s8 *)base + size * (right - 1);
    for (;;) {
        if (left > 1) {
            left--;
            leftPtr -= size;
        } else {
            for (n = size, p = rightPtr, q = leftPtr, n++; --n;) {
                t = *q; *q++ = *p; *p++ = t;
            }
            if (--right == 1)
                return;
            rightPtr -= size;
        }
        child = left;
        childPtr = (s8 *)base + size * (child - 1);
        while (child * 2 <= right) {
            child *= 2;
            parentPtr = childPtr;
            childPtr = (s8 *)base + size * (child - 1);
            if (child < right) {
                siblingPtr = childPtr + size;
                if (compare(childPtr, siblingPtr) < 0) {
                    child++;
                    childPtr = siblingPtr;
                }
            }
            if (compare(parentPtr, childPtr) < 0) {
                for (n = size, p = childPtr, q = parentPtr, n++; --n;) {
                    t = *q; *q++ = *p; *p++ = t;
                }
            } else
                break;
        }
    }
}
```

Status: the candidate matches the original instruction for instruction across
the 348 bytes of the current `func_02013c68` symbol. It is not a match: objdiff
scores it 97.70%. The aligned diff marks all 87 target instructions as matches
and the two extra base instructions (`add sp, sp, #16; pop`) as
`DIFF_INSERT`, but objdiff subtracts insertions from the score: 85/87 =
97.70115%, so only an 87-instruction function can reach 100%. The submitted
object leaves the target at 0% because the function is not in the TU.

Attempt 3 verified that no source form can remove that trailing block with the
pinned toolchain:

- MWCC 2.0/sp1p5 emits the function's default epilogue unconditionally. Every
  framed loop shape tried (`for (;;)`, `while (1)`, `do/while`, `goto`,
  nested loops, with and without an early return, with an unreachable
  post-loop `return`, `__declspec(noreturn)`) still ends with the two extra
  instructions, even though all real returns are already conditional pops.
- Every `opt_*` pragma named in `mwccarm.exe` was applied off/on around the
  function. None yields 348 bytes: `opt_rotateloops`/`opt_propagation` give a
  344-byte function with a changed loop layout, `optimize_for_size`
  gives 284 bytes, `opt_dead_code off` is an internal compiler error, and all
  others keep 356 bytes.
- All 26 bundled mwccarm version directories (1.2/*, 2.0/*, dsi/*) were tried
  with the project flags. None produces the 348-byte function, so this is not
  a version selection issue that the TU could fix.
- A scan of all B/BL instructions in `extract/arm9/arm9.bin` finds zero
  branches to 0x02013dc4, confirming the eight-byte block is qsort's
  unreachable epilogue and not a shared entry point.

A full match therefore depends on a maintainer editing `config/arm9/symbols.txt`
(protected for workers), merging the eight-byte `func_02013dc4` into a
0x164-byte `func_02013c68`, and regenerating the delink. After that, append the
implementation above to the TU and confirm 100% with objdiff before marking the
target done.

### func_0201332c — 2084 bytes (printf __pformatter): 95.11%

Attempted from the MSL `printf.c` `__pformatter` (zeldaret/tp layout). The
disassembly confirms the structure: `strchr`/`strlen` (`func_02015414`,
`func_02015118`) for literal runs, `func_02011af0` (parse_format) with the
address of the va cursor, `func_02012080`/`func_020122cc` (long/long long),
`func_02012bc8` (double), `func_020125c8` (hex double), `func_02011928`
(wcstombs), `func_020119d4` (memchr), a 512-byte buffer at sp+0x2c, and the
seven `write` calls in the original order. objdiff scores the candidate below
at 95.11% (2036 vs 2084 bytes). Using `s8` for the format cursors fixed the
`ldrsb` loads. The remaining blocker is the `format.conversion_char` switch:
the original emits one jump table for `'d'..'u'` with `'c'`, `'x'` and `0xFF`
as compares. The candidate emits a table for `'d'..'o'` and compares for
`'s'`, `'u'` and `'x'`, which shifts every later block. Removing `case 0xFF`
drops the dead `cmp #0xff` the original keeps. Adding a `case 'p'` turns the
table into `'d'..'x'`. Neither matches. The case set is identical to the
original (checked against both tables), so the next step is case-order or
`argument_options` type experiments, or a permuter run. The candidate is not
in the TU because the match gate requires 100%.

```c
extern const s8 *func_02011af0(const s8 *format, MslVaList *arg, print_format *spec);
extern s8 *func_020122cc(s64 num, s8 *buff, print_format format);
extern s8 *func_020125c8(double num, s8 *buff, print_format format);
extern s32 func_02011928(s8 *dest, const wchar_t *src, u32 size);
extern void *func_020119d4(const void *source, s32 value, u32 count);
extern const wchar_t data_0213d1f4[];
extern const s8 data_0213d1f8[];

/** MSL formatted-output engine (__pformatter): copies literal text through
 * `write`, formats each conversion into a 512-byte stack buffer filled from
 * the end, then pads to the field width. Returns the number of characters
 * produced, or -1 when `write` fails. Caller: vsnprintf func_02013b94. */
s32 func_0201332c(s32 (*write)(MslOutBuffer *, const void *, u32),
                  MslOutBuffer *state, const char *format_str, MslVaList arg)
{
    s32 num_chars, chars_written, field_width;
    const s8 *format_ptr;
    const s8 *curr_format;
    print_format format;
    s32 long_num;
    s64 long_long_num;
    double long_double_num;
    s8 buff[512];
    s8 *buff_ptr;
    s8 *string_end;
    s8 fill_char = ' ';

    format_ptr = (const s8 *)format_str;
    chars_written = 0;

    while (*format_ptr) {
        if (!(curr_format = func_02015414(format_ptr, '%'))) {
            num_chars = func_02015118((const char *)format_ptr);
            chars_written += num_chars;
            if (num_chars && !write(state, format_ptr, num_chars))
                return -1;
            break;
        }

        num_chars = curr_format - format_ptr;
        chars_written += num_chars;
        if (num_chars && !write(state, format_ptr, num_chars))
            return -1;

        format_ptr = curr_format;
        format_ptr = func_02011af0(format_ptr, &arg, &format);

        switch (format.conversion_char) {
        case 'd':
        case 'i':
            if (format.argument_options == long_argument)
                long_num = va_arg_int(arg);
            else if (format.argument_options == long_long_argument)
                long_long_num = va_arg_ll(arg);
            else if (format.argument_options == intmax_argument)
                long_long_num = va_arg_ll(arg);
            else if (format.argument_options == size_argument)
                long_num = va_arg_int(arg);
            else if (format.argument_options == ptrdiff_argument)
                long_num = va_arg_int(arg);
            else
                long_num = va_arg_int(arg);

            if (format.argument_options == short_argument)
                long_num = (short)long_num;
            if (format.argument_options == char_argument)
                long_num = (signed char)long_num;

            if (format.argument_options == long_long_argument ||
                format.argument_options == intmax_argument) {
                if (!(buff_ptr = func_020122cc(long_long_num, buff + 512, format)))
                    goto conversion_error;
            } else {
                if (!(buff_ptr = func_02012080(long_num, (char *)buff + 512, format)))
                    goto conversion_error;
            }
            num_chars = buff + 512 - 1 - buff_ptr;
            break;

        case 'o':
        case 'u':
        case 'x':
        case 'X':
            if (format.argument_options == long_argument)
                long_num = va_arg_uint(arg);
            else if (format.argument_options == long_long_argument)
                long_long_num = va_arg_ll(arg);
            else if (format.argument_options == intmax_argument)
                long_long_num = va_arg_ll(arg);
            else if (format.argument_options == size_argument)
                long_num = va_arg_uint(arg);
            else if (format.argument_options == ptrdiff_argument)
                long_num = va_arg_int(arg);
            else
                long_num = va_arg_uint(arg);

            if (format.argument_options == short_argument)
                long_num = (unsigned short)long_num;
            if (format.argument_options == char_argument)
                long_num = (unsigned char)long_num;

            if (format.argument_options == long_long_argument ||
                format.argument_options == intmax_argument) {
                if (!(buff_ptr = func_020122cc(long_long_num, buff + 512, format)))
                    goto conversion_error;
            } else {
                if (!(buff_ptr = func_02012080(long_num, (char *)buff + 512, format)))
                    goto conversion_error;
            }
            num_chars = buff + 512 - 1 - buff_ptr;
            break;

        case 'f':
        case 'F':
        case 'e':
        case 'E':
        case 'g':
        case 'G':
            if (format.argument_options == long_double_argument)
                long_double_num = va_arg_ldbl(arg);
            else
                long_double_num = va_arg_dbl(arg);
            if (!(buff_ptr = func_02012bc8(long_double_num, (char *)buff + 512, format)))
                goto conversion_error;
            num_chars = buff + 512 - 1 - buff_ptr;
            break;

        case 'a':
        case 'A':
            if (format.argument_options == long_double_argument)
                long_double_num = va_arg_ldbl(arg);
            else
                long_double_num = va_arg_dbl(arg);
            if (!(buff_ptr = func_020125c8(long_double_num, buff + 512, format)))
                goto conversion_error;
            num_chars = buff + 512 - 1 - buff_ptr;
            break;

        case 's':
            if (format.argument_options == wchar_argument) {
                const wchar_t *wcs_ptr = va_arg_ptr(arg);
                if (wcs_ptr == 0)
                    wcs_ptr = data_0213d1f4;
                if ((num_chars = func_02011928(buff, wcs_ptr, sizeof(buff))) < 0)
                    goto conversion_error;
                buff_ptr = &buff[0];
            } else {
                buff_ptr = va_arg_ptr(arg);
            }

            if (buff_ptr == 0)
                buff_ptr = (s8 *)data_0213d1f8;

            /* '#' marks a Pascal string: the first byte is its length. */
            if (format.alternate_form) {
                num_chars = (unsigned char)*buff_ptr++;
                if (format.precision_specified && num_chars > format.precision)
                    num_chars = format.precision;
            } else if (format.precision_specified) {
                num_chars = format.precision;
                if ((string_end = func_020119d4(buff_ptr, 0, num_chars)) != 0)
                    num_chars = string_end - buff_ptr;
            } else {
                num_chars = func_02015118((const char *)buff_ptr);
            }
            break;

        case 'n':
            buff_ptr = va_arg_ptr(arg);
            switch (format.argument_options) {
            case normal_argument:
                *(int *)buff_ptr = chars_written;
                break;
            case short_argument:
                *(short *)buff_ptr = chars_written;
                break;
            case long_argument:
                *(long *)buff_ptr = chars_written;
                break;
            case intmax_argument:
                *(intmax_t *)buff_ptr = chars_written;
                break;
            case size_argument:
                *(size_t *)buff_ptr = chars_written;
                break;
            case ptrdiff_argument:
                *(ptrdiff_t *)buff_ptr = chars_written;
                break;
            case long_long_argument:
                *(long long *)buff_ptr = chars_written;
                break;
            }
            continue;

        case 'c':
            buff_ptr = buff;
            *buff_ptr = va_arg_int(arg);
            num_chars = 1;
            break;

        case '%':
            buff_ptr = buff;
            *buff_ptr = '%';
            num_chars = 1;
            break;

        case 0xFF:
        default:
        conversion_error:
            num_chars = func_02015118((const char *)curr_format);
            chars_written += num_chars;
            if (num_chars && !write(state, curr_format, num_chars))
                return -1;
            return chars_written;
        }

        field_width = num_chars;

        if (format.justification_options != left_justification) {
            fill_char = (format.justification_options == zero_fill) ? '0' : ' ';
            if ((*buff_ptr == '+' || *buff_ptr == '-' || *buff_ptr == ' ') && fill_char == '0') {
                if (!write(state, buff_ptr, 1))
                    return -1;
                ++buff_ptr;
                num_chars--;
            }
            while (field_width < format.field_width) {
                if (!write(state, &fill_char, 1))
                    return -1;
                ++field_width;
            }
        }

        if (num_chars && !write(state, buff_ptr, num_chars))
            return -1;

        if (format.justification_options == left_justification) {
            while (field_width < format.field_width) {
                s8 blank = ' ';
                if (!write(state, &blank, 1))
                    return -1;
                ++field_width;
            }
        }

        chars_written += field_width;
    }

    return chars_written;
}
```

### func_02015504 — 4684 bytes (scanf __strtold): 94.53%

The MSL `__strtold` transcription from attempt 1 (commit `eacf820e`) was
recovered and compared with `tools/hand/cmp.py`. Concrete mismatch: the
original frame is 168 bytes and saves r3 (`push {r3-r11,lr}`). The candidate's
frame is 148 bytes and the function is 92 bytes shorter. Right after the first
`fetch()`, the original copies the two local model strings onto the stack:
9 bytes from 0x0212b149 ("INFINITY") to sp+0x4d and 5 bytes from 0x0212b144
("NAN(") to sp+0x30. The candidate initialises its `model[]` arrays only inside
the `16384`/`8192` states. Next step: declare both arrays at function scope
with initialisers, then permute the hexadecimal packing. In this session the
sandbox permission policy denied `decomp-permuter import` and `m2c`, so the
permuter step could not be run. Even at 100%, adding the ~600-line body would
push the diff past the policy gate's 1575-line limit, so it needs its own
card.
