# sdk_02008dd4 — streaming decompression contexts

## Final reviewer follow-up: selective stores and explicit candidate diffs

Reconstructed both byte readers again in a temporary C translation unit with
typed context/input/count parameters, complete parsing loops, chunk exhaustion
and context writeback. Compiled with the configured build flags and
`#pragma avoid_byte strb`, then compared that object directly with
`build/delinks/libs/NitroSDK/sdk_02008dd4.o` using `objdiff-cli diff`:

| Reader | Candidate bytes | Target bytes | Candidate match |
| --- | ---: | ---: | ---: |
| `func_02008e8c` | 180 | 180 | 58.444443% |
| `func_02008f40` | 440 | 388 | 36.412373% |

Equal RL size does not imply matching instructions. Its candidate uses different
registers, combines context word loads/stores, masks the repeated output byte,
uses a conditional length addition and replaces the context flag store with
`swpb`. The LZ candidate additionally spills its flag-bit count to the stack.
Neither candidate meets the reviewer's required 100% result.

Tested `allow_byte` settings `none`, `local`, `global`, `all`, `on` and `off`,
each with plain, `__declspec(byte_access)` and `__declspec(no_byte_access)`
context pointer parameters. Every combination still emits `swpb` for both an
output byte assignment and a context byte assignment. Applying `byte_access`
to a struct definition or typedef is rejected; a member attribute does not
change either store. Signed bytes, volatile bytes, byte arrays and eight-bit
byte-based bitfields also fail to preserve the required context `strb`.
Word-based bitfields introduce word read/modify/write operations instead.
These are measured compiler results, not proof that every C representation
has been exhausted.

The scratch candidates and probes remain outside the repository. Per the
card's failed-match instruction, both readers remain delinked and on the hard
list below. **The reviewer blocker and all-five acceptance criterion remain
unresolved.** The three initializer matches are unchanged.

Final local validation: `ninja`, anticheat, all nine unit tests, match and
checksum pass. Match explicitly checks only three C definitions, all at 100%;
checksum verifies the image that still links both original readers. Neither
passing gate resolves the missing reader definitions.

## Reviewer follow-up: byte-store compiler option (2026-10-30)

**The all-five match requirement remains unmet.** This follow-up found a
compiler option missed by the earlier investigations below. Their statements
that compiler help exposes no swap-generation option are superseded here.

The configured mwccarm accepts `#pragma avoid_byte strb`. With the usual
`-O4,p -proc arm946e -interworking -lang c99 -gccinc` options, this probe
generates `swpb r1, r1, [r0]` followed by `bx lr`:

```c
#pragma avoid_byte strb
void store(unsigned char *destination, unsigned char value)
{
    *destination = value;
}
```

This is ordinary C with a compiler code-generation option, not an intrinsic
or embedded assembly. The option is also accepted as `-avoid_byte strb`.
Compiler executable strings expose its description, "replace STRB
instructions only"; the default `-help all` output omits this option.

Reconstructed both complete reader bodies in a temporary C translation unit,
using the SDK source linked below for RL runs, LZ10/LZ11 lengths, chunk
exhaustion and context writeback. With that pragma, the RL candidate is
188 bytes versus the original 180, and the LZ candidate is 432 bytes versus
388 (`arm-none-eabi-nm -S`). Disassembly confirms `swpb` in both output loops.
It also confirms a new mismatch: the option replaces the context's byte
writebacks with `swpb`, while the original retains `strb` there. Register
allocation, loop branches and the RL conditional length adjustment still
differ. No 100% result was obtained for either reader.

Additional small probes found that changing the pragma within a function
uses the final setting for both stores. An inline output helper with the
pragma enabled does not retain its setting when inlined into a caller with
the option disabled. Volatile output pointers do not exempt stores from
replacement. `__declspec(byte_access)` on a context pointer parameter or a
C++ reference does not exempt stores through it; applying it to a structure
member is rejected as an illegal type qualifier. These observations narrow
the next investigation; they do not prove an exact C match impossible.

Both readers remain on the hard list, with their original delinked bodies
retained as required by the card's failed-match fallback. The next scratch
should investigate selective byte-store replacement before tuning registers
and branches. Temporary probes stayed outside the repository.

## Current worktree verification (2026-10-30)

This task run inherited the implementation and investigation history below.
Fetched the pinned public SDK source again and verified the three initializer
bodies against it. Their C comments now cite that exact source revision.
The source declares both requested byte readers as assembly, with two `swpb`
sites per reader when `MI_USE_STRB` is unset. No additional compiler intrinsic
probe was performed in this run; the earlier probes are recorded below.

Local validation: `ninja`, anticheat, nine unit tests, match and checksum pass.
The report explicitly gives 100% for `func_02008dd4`, `func_02008dfc` and
`func_02008e44`; neither reader has a percentage. Thus this remains a partial
implementation, with the two readers retained on the hard list. Tests were
not added because the card makes them optional and the change only improves
source citations. The existing match gate checks present C definitions and
does not establish the card's all-five acceptance criterion.

The initializers retain their configured neutral symbols. Context storage and
destination buffers belong to the caller; initialization does not consume the
compressed payload. Header sizes count output bytes. The observed MI header
has a four-bit parameter, four-bit type and 24-bit size. Bitfield extraction
reproduces the original shifts; masking produced shorter, nonmatching code.

## Public-source search

Searched pret/pokediamond, pret/pokeheartgold, zeldaret/ph and
nitro-decomp/nitro for `InitUncompContext` and `ReadUncomp`; no matching
streaming implementation was found. The related public
[pokediamond MI_uncompress.c](https://github.com/pret/pokediamond/blob/master/arm9/lib/NitroSDK/src/MI_uncompress.c)
implements non-streaming decompression in assembly. Its `MI_UncompressLZ8`
uses the same eight flag bits, length/displacement encoding and `swpb` output
writes seen in this unit. This provides format evidence, not an allowed C
implementation of these streaming functions.

### Attempt 2: exact public SDK source found

The public [NitroSDK streaming implementation](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/dae3b0e96624b8ad17300b82cc7b560057ca8131/libraries/mi/src/mi_uncomp_stream.c)
contains these five functions as `MI_InitUncompContextRL`,
`MI_InitUncompContextLZ`, `MI_InitUncompContextHuffman`, `MI_ReadUncompRL8`
and `MI_ReadUncompLZ8`, respectively. The three initializers agree with the
existing C. Both readers are explicitly `asm s32` functions. Their register
assignments, context offsets, parsing operations and output writes agree with
the delinked instructions. The RL flag adjustment is conditional `addne` in
that source, whereas this game's object uses branches around the addition.
The source's `MI_USE_STRB` alternative is not selected in this game's object:
both readers use `swpb` followed by a separate destination increment.

Additional compiler probes used the configured mwccarm 2.0/sp1p5 with
`-O4,p -proc arm946e -lang c99 -gccinc`. The candidate names `__swp`,
`__swpb`, `__SWPB`, `__builtin_arm_swp`, `__builtin_arm_swpb`,
`__sync_lock_test_and_set`, `__builtin_swap` and `__swap` all compiled as
external calls (confirmed by `R_ARM_PC24` relocations), not instructions.
A volatile byte read followed by a volatile byte write compiled to `ldrb`
and `strb`, not an atomic exchange. Compiler help exposes no swap-generation
option. These probes were temporary files, not production additions.

This does not establish that every possible compiler extension is unavailable,
but no allowed representation of the required byte exchange was found.
Copying the located assembly would violate the card's explicit anticheat
criterion. The two readers therefore remain on the hard list below, as the
card's Notes require when matching fails after real effort. **The all-five
acceptance criterion and the attempt-1 reviewer request remain unmet.** A
passing automated gate must not be interpreted as completion of this card.

## Functions

| Symbol | Bytes | Result and behavior |
| --- | ---: | --- |
| `func_02008dd4` | 40 | Exact match. Initializes destination, output size, RL flag/run state and halfword buffering. The adjacent reader consumes seven-bit run lengths and a high-bit compression flag. |
| `func_02008dfc` | 72 | Exact match. Initializes destination, output size, LZ flags, partial length and buffering. The header parameter selects extended lengths; the reader consumes LZ10/LZ11 length/displacement records. |
| `func_02008e44` | 72 | Exact match. Initializes destination, output size, symbol width, tree pointer, tree-length sentinel and input/output bit buffers. The following Huffman reader at `020090c4` confirms the inline tree and symbol-width uses. |
| `func_02008e8c` | 180 | Remains delinked. Resumes RL decompression using the supplied compressed byte count and saves destination, output bytes remaining, flags and unfinished run length. Returns output bytes remaining. |
| `func_02008f40` | 388 | Remains delinked. Resumes LZ10/LZ11 decompression, retaining flag bits and partial length bytes across input chunks. Copies matches from already written output and returns output bytes remaining. |

## Hard list

- `func_02008e8c`: reconstructed literal/run loops and state writeback in a
  temporary C scratch. Configured mwccarm 2.0/sp1p5 produced 176 bytes rather
  than 180. Output stores became `strb`; the original uses `swpb` with a
  discarded result. Register allocation and loop branching also differ.
- `func_02008f40`: reconstructed ordinary/extended length parsing, match
  copying, chunk exhaustion and state writeback in a temporary C scratch.
  This produced 408 bytes rather than 388, including `strb` instead of `swpb`,
  a stack spill and different conditional branches. The public non-streaming
  reference also obtains `swpb` through assembly. No matching compiler intrinsic
  was identified. A human scratch should resolve an allowed representation of
  that operation before tuning register allocation and control flow.

Neither reader is defined in the new C translation unit; their original
delinked implementations remain available. No split configuration was changed.

## Attempt 2 validation and gate limitation

`ninja`, `python3 tools/anticheat.py`, all nine unit tests,
`python3 tools/match_gate.py` and `python3 tools/checksum.py` pass locally.
The generated objdiff report independently shows 100% for the three
initializers and no match percentage for either absent reader.
`tools/match_gate.py` iterates C definitions in changed files, so it cannot
reject missing requested functions. The checksum still uses the delinked
original readers. Neither gate result establishes the all-five criterion.
No gate, task card or protected configuration was changed.

## Attempt 3: intrinsic availability check

Revisited the reviewer blocker before changing either reader. Downloaded the
public SDK source cited above again and confirmed that both eight-bit readers
are assembly functions with `swpb` output operations. The sixteen-bit readers
are separate routines and cannot replace these byte-output entry points.

A temporary translation unit queried mwccarm's `__has_intrinsic` under the
configured `-O4,p -proc arm946e -lang c99 -gccinc` options. Each positive query
was guarded by `#error`, so successful compilation established a negative
result for every queried name: `__swp`, `__swpb`, `__SWP`, `__SWPB`,
`__builtin_arm_swp`, `__builtin_arm_swpb`, `__sync_lock_test_and_set`,
`__atomic_exchange_n`, `__swap`, `__builtin_swap`, `__rev`, and `__clz`.
This extends the prior external-call probes; it is not proof that no other
compiler spelling exists. The probe and downloaded source stayed outside the
repository. No assembly or generated instruction data was added.

The reviewer blocker remains unresolved: neither reader has a C definition or
an explicit 100% objdiff result. They remain on the hard list under the card's
failed-match instruction. Existing gate success covers only the three
initializers and the image linked from original readers; it does not satisfy
the requested all-five match.

Attempt 3 validation: `ninja`, anticheat, all nine unit tests, match and
checksum gates passed. The objdiff report still supplies no match percentage
for either reader. These gate results do not resolve the reviewer blocker.
