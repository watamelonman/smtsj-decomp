# libs/MSL/msl_02012aa4.c

Eighteen functions in this delink unit are reconstructed as readable C and match
the delinked original at 100% with the configured mwccarm 2.0/sp1p5. Five further
functions in the unit (strcpy, qsort and the three strtol-family converters) are
left linked from the delinked object; they are listed in the hard list with the
evidence gathered while attempting them. The unit stays linked from its delinked
original until a human marks it complete.

The public-source check used the standard MSL/ANSI C contracts: the formatting
wrappers all target `func_02013b94`, the scanning wrapper targets
`func_0201509c`, and the string helpers have the byte-at-a-time semantics of
strncpy, strncat, strchr, strrchr, strstr, strlen, strcat, strcmp and strncmp.
Linker symbol names remain unchanged because the symbol configuration is
human-owned and relocations refer to the `func_` names.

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

`FORGE_BASE=main python3 tools/match_gate.py` reports 100% for all eighteen C
definitions in this unit, `python3 tools/checksum.py` reports all artifacts
byte-identical to the original, and `python3 tools/anticheat.py` passes. No new
unit tests are required by this card; objdiff compares the generated instructions
and relocations against the delinked object.

## Hard list

### func_02015134 — 200 bytes (strcpy)

A complete C reconstruction (aligned prefix, word copy with the `0xfefefeff`
zero-byte test, byte tail) reproduces the original instruction sequence but
objdiff reports 95.2%: mwccarm 2.0/sp1p5 colors the three live scalars
`srcAlign`/`dstAlign`/`d` as r3/r2/r4, while the original uses r4/r3/r2. Changing
declaration order, pointer signedness, `register`, a saved return alias and the
initialisation order (864 permutations) did not change the coloring. This needs
the original MSL `strcpy` source or a matching service pack; decomp.me scratch is
the next step.

### func_02013c68 — 348 bytes (qsort) and func_02013dc4 — 8 bytes

The reconstruction implements the MSL heapsort (gap start `n/2 + 1`, sift-down,
swap the shrinking last element) and reproduces every instruction, but objdiff
reports 95.3% because mwcc 2.0 appends an out-of-line frame restore after the
outer loop's back edge. In the delinked image that same block is the separate
eight-byte symbol `func_02013dc4` (`add sp, sp, #16; pop {...}`), which the
splitter did not fold into `func_02013c68`. A single C function therefore cannot
match the qsort symbol while also emitting the block the original compiler placed
after it. Both blocks are left in the delinked object; revisit only if the symbol
boundary itself is corrected.

### func_02016fa4 — 152 bytes (strtol wrapper)

The wrapper is reconstructed as the `func_02016750` call with limit
`0x7fffffff`, the `endptr` store, the `ERANGE` (34) store and the sign
adjustment. All instructions match except the overflow return: the original ends
with `mvn r0, #0`, while mwcc 2.0/sp1p5 always folds `return -1` into
`sub r0, r1, #35` because r1 already holds the stored ERANGE value. The same
source compiles to `mvn` with mwccarm 1.2 but the rest of this object clearly uses
2.0-style `pop {.., pc}` returns, so the peephole cannot be reproduced from C at
this optimisation level. objdiff reports 98.4%; decomp.me on another compiler
family is the next step.

### func_02016750 — 1000 bytes (32-bit integer parser)

The parser for the `strtol` family (leading space, sign, `0x`/`0` prefixes,
auto-detected base, digit validation, overflow accumulation) is reconstructed and
matches the algorithm, but objdiff reports 72.5%. The residual is register and
stack-slot coloring across the 250-instruction function (mwcc 2.0 keeps `state`,
`count` and `c` in a different three-register rotation and places `maxPerBase`
and `consumed` in swapped frame slots). Reordering declarations, splitting the
initial assignment order and reviewing public MSL sources did not reproduce the
coloring. Needs the original MSL source.

### func_02016b38 — 1132 bytes (64-bit integer parser)

The 64-bit counterpart of `func_02016750` is reconstructed around the `u64`
accumulator and `func_0201f194` for the `2^64-1 / base` limit, but objdiff reports
68.7% for the same coloring reason plus the 64-bit multiply sequence. Needs the
original MSL source.
