# src/game/unit_020aa118.c

- `Unk0aa118_Nop_0ae054` (4 B): empty callback used as a no-op function pointer.
- `Unk0aa118_Thunk_020af8d8` (12 B): forwards its three arguments to `Unk0aa118_Unk_0af8d8`.
- `Unk0aa118_Unk_0ab454` (20 B): clears the +0x18 word of the object returned by `Unk044904_Unk_04509c`.
- `Unk0aa118_Clear814` (24 B): zero-fills the 0x814-byte structure at `p`.
- `Unk0aa118_PeekItem` (24 B): returns the item at the list cursor, or 0 once the cursor is at or past the end.
- `Unk0aa118_Unk_0ab4b8` (28 B): returns non-zero when the +0x18 word of the `Unk044904_Unk_04509c` object is set.
- `func_020ab4d4` (32 B): looks up the record for id `a`, then applies bit `b` (masked to 8 bits) through `func_02049aec(record, mask, 1)` and returns its result.
- `Unk0aa118_Unk_0afb40` (36 B): returns the table base for record id `data_0214d380[i]`, or 0 when `i` is 0.

## M1-T1077 (all verified at 100% objdiff)

- `Unk0aa118_SortRemaining` (40 B): sorts four-byte list entries from cursor
  (+0x80) to count (+0x84) with `Unk0aa118_CompareItems`. The call at
  0x020aa224 and cursor-relative start support the descriptive name.
- `Unk0aa118_Unk_0ab34c` (40 B): calls `func_020aa4f4(2, 0, 0, 0)`,
  then `func_020ae1e8(data_02176b18)`; larger purpose remains unknown.
- `Unk0aa118_Unk_0af7cc` (44 B): resolves a table through `func_020491b4`,
  checks the unsigned index against `func_0205f2e4`, and selects index 0
  when out of range before calling `func_0205f41c`.
- `Unk0aa118_Unk_0af7f8` (44 B): resolves the first index with the preceding
  helper, bounds-checks the second through `func_0204fd18`, then calls
  `func_0204fdac`, substituting 0 for an out-of-range second index.
- `Unk0aa118_Unk_0afb64` (44 B): allocates 0x94 bytes, clears them through
  `func_02008848`, writes the argument to the first word, and returns storage.
- `Unk0aa118_Advance` (52 B): increments the +0x80 cursor at 0x020aa264,
  calls `func_020aa130`, clamps to +0x84 count and returns 0 at the end,
  otherwise 1. These accesses support the descriptive name.
- `Unk0aa118_Unk_0af8d8` (52 B): returns borrowed table storage for the id,
  offset by 412 when `a == 1`, with the selection inverted for nonzero `c`.
- `Unk0aa118_Unk_0ab8f8` (56 B): checks global +0x40 bit 11 and
  `func_020b081c(2)` before OR-ing bit 3 into the caller's +8 word.

These implementations were already present at task start. Rebuilding confirmed
all eight matches; this task adds their contracts and corrects stale status.

## M1-T1078 (all verified at 100% objdiff)

The eight C bodies were already present at task start. Rebuilding verified
all eight matches; this task documents their contracts and corrects stale status.
No algorithm or module boundary changed.

- `Unk0aa118_Unk_0af824` (56 B): finds a record for the id and uses its
  first two bytes to select borrowed table storage. Missing ids use table (0, 0).
- `Unk0aa118_GetTableD2f4` (60 B): reads `data_0214d2f4` at one-based index
  `i`, with offsets 3 and 6 for `k == 2` and `k == 3`; other k values use 0.
  The literal data-symbol access supports the name. The index must be in bounds.
- `Unk0aa118_CompareItems` (68 B): compares borrowed item pointers by descending
  unsigned word +0x14, breaking ties by ascending unsigned word +0. The callback
  passed to sorting at 0x020aa224 supports the name; equal keys return zero.
- `Unk0aa118_Unk_0afab0` (72 B): returns table (39, 0) storage, advanced by
  half its unsigned entry count times 22 when bits 16..23 of x equal 1.
- `Unk0aa118_Unk_0afaf8` (72 B): the same selection for table (0, 0).
- `Unk0aa118_Unk_0ab930` (76 B): returns byte +58, +59, or +60 of p for
  id classifications 4, 1, or 5 from `func_0204add4`; otherwise returns zero.
  The caller supplies storage containing these bytes.
- `Unk0aa118_Unk_0acb28` (76 B): visits ten global pointers at +0x64;
  non-null entries with nonzero bits 16..23 in their first word receive
  `func_0204a7b4(entry, 2)`. The broader purpose remains unknown.
- `Unk0aa118_FindRecord` (76 B): scans 326 records of 34 bytes in
  `data_0214d398`, comparing id against each record +2 via `func_020152cc`.
  The comparison in FindRecord at 0x020af780 supports the name. Returns the first matching
  borrowed record, or null if absent.

## Hard list

None for M1-T1077 or M1-T1078.

- `func_020aa298` (M1-T1079): all instruction matches except one. The original
  emits `mov r0,r6; popne` for the `y != 0` early return, while every C form
  tried compiles to `movne r0,r6; popne`. Trials covered direct `return x`,
  `if/else`, `switch`, `goto`, local result copies, pointer/small integer
  parameter types, all installed mwccarm 1.2/2.0 service packs, and several
  optimization/pragma variants. The rest of the function (record lookup,
  `Unk044904_Unk_044f4c`, `func_0204a9ec`, fallback through `func_020b1144`)
  was verified instruction-for-instruction with a `switch` on the
  `func_0204a9ec` result. Left out of C so the delink remains authoritative.

## M1-T1079 (verified at 100% objdiff unless noted)

- `Unk0aa118_Unk_0afb90` (76 B): allocates and clears a 0x90-byte node, links
  it at the owner's +0x18 head / +0x1c tail, increments the +4 node count and
  returns the node. The head/tail/link stores at 0x020afb90 support this.
- `func_020afbdc` (76 B): walks the +0x18 node list, frees each node, decrements
  the +4 count, stops after the +0x1c tail (or a null link), then frees the
  owner. Head/tail accesses at 0x020afbdc support this contract.
- `Unk0aa118_AddUniqueId` (80 B): adds an id to the global `Unk044904_Unk_04509c`
  object's id array when absent, capped at six entries. The +0x18 count and
  capacity check at 0x020ab468 support this.
- `Unk0aa118_Unk_0afa60` (80 B): looks up the id through `Unk09974c_Unk_099d14`,
  rejects entries that do not match `data_0214fef8` via `func_020152cc`, and
  otherwise forwards to `Unk0aa118_Unk_0af8d8`. The `data_0214fef8` literal at
  0x020afa60 supports the comparison.
- `func_020aa130` (88 B): clears bit 15 of word +8 on each entry of the three
  32-entry groups. Group k starts at +0x88 + k*0x284; the +0x308 count and
  +0x14 entry stride at 0x020aa130 support this layout.
- `func_020aa188` (88 B): inserts the borrowed entry pointer into the 32-entry
  list when absent, re-sorts the unconsumed range and returns 1; returns 0 when
  full. The +0x84 count, capacity check and `Unk0aa118_SortRemaining` call at
  0x020aa188 support this contract. The caller at 0x020efdf4 passes a record
  pointer, which fixes the pointer parameter type.
- `func_020aa298` (88 B): not done; see the hard list above.
- `Unk0aa118_Unk_0ab4f4` (88 B): returns 1 when the mode argument is 3;
  otherwise rejects mode-2 records that fail `func_0204a0e8(record, 400)` and
  forwards to `func_020b0310`. The mode check and calls at 0x020ab4f4 support
  this contract.

## M1-T1080 (seven verified at 100% objdiff)

Names remain the configured neutral symbols: the instruction sequences establish
these operations but do not establish their wider gameplay purpose.

- `func_020ae270` (104 B): resolves the category byte from the leading id
  word, submits the corresponding table, flushes requests, then chooses request
  16 or fallback `(0, 60, 17, 0)` using the two global queries. Evidence:
  the category shifts and callee sequence at 0x020ae270.
- `func_020af9f4` (108 B): tries `func_020cb1a0` then `func_020cb21c`,
  returning table storage for the first nonzero resolved id. Both failing selects
  `data_0214fef0`. Category and reversal pass through unchanged.
- `func_020ae16c` (124 B): category 1 forwards to `func_020ae0d8`, bypassing
  the counter check only when query 1 succeeds and global halfword +0x38 is
  zero. Other categories submit request 8. Evidence: the branches and halfword
  access at 0x020ae16c.
- `func_020af85c` (124 B): finds `data_0214fee4`, resolves its first two bytes
  to a table, then returns six-byte entries at index - 1, index + 2, or index + 5
  for groups 1, 2, or 3. Other groups return the base; a missing record returns
  null. Caller must provide valid group indices. Storage is borrowed.
- `func_020ab2c8` (132 B): dispatches record kind +8 equal to 5 or 6 through
  separate resolvers using id +12, then submits `(0, 32, result, 0)`; all other
  kinds do nothing. The original jump table preserves distinct return groups.
- `func_020ae1e8` (136 B): allocates temporary work, selects the
  `data_0214d318` table and clears flag 0x10, then appends kind-2 nodes from
  eight-byte records until their second word is UINT_MAX. It processes the
  work and frees the nodes and owner. Input is borrowed and sentinel terminated.
- `func_020ae0d8` (148 B): rejects global +0x40 bit 2 with request 6. When
  bypass is zero it checks global halfword +0x3a, increments that halfword even
  on failure, and rejects a failed query with request 5. Otherwise it calls
  `func_020ae058` and returns 1. The third argument is unused in the original.

### Hard list: M1-T1080

- `func_020ae058` (128 B): retained in the delinked object, without a C body.
  The assembly submits `(0, 32, 4, 0)`, loops over one eight-byte descriptor
  at `data_0213c424` (operation byte +1), submits `(70, 3, 0, 1)`, flushes,
  then submits `(0, id, 8)`. Compiled C trials with for/do loops at the default
  optimization level fold the one-iteration loop (70.09%). A local optimization
  level 2 trial retains the loop and reaches 93.22%, but generates separate
  shift/add/indexed-load instructions instead of add plus byte load, and assigns
  the cursor/counter registers differently. Typed byte and bitfield descriptors
  reached 84.19% and 89.50%; optimization levels 1 and 3 also failed to match.
  No trial body or compiler override is retained. A human can use
  `tools/decompme.py` to investigate the address generation and loop optimization.

## M1-T1081 (all eight verified at 100% objdiff)

The configured neutral symbols are retained: assembly establishes the operations
below, but does not establish wider gameplay names. Inputs and selected tables
are borrowed; temporary work and nodes are freed before returning.

- `func_020ae978` (168 B): allocates work using the source id, selects forward
  and reverse tables through `Unk0aa118_Unk_0afa60` using context halfword
  +0x20, appends nodes through `func_020ae550` for eight-byte entries until
  entry word +4 is UINT_MAX, copies the halfword to work +0x0e, processes and
  frees the work. Evidence: calls and offsets at 0x020ae978.
- `func_020aca7c` (172 B): visits ten global pointers at +0x64; dispatches
  kind-10 records to `func_020ac97c` only when query 0 is clear, bit query 2
  is set, bit query 0 is clear, and the unsigned draw from (0, 99) is <= 50.
  Evidence: the callee and comparison sequence at 0x020aca7c.
- `func_020aea20` (172 B): follows the same temporary-node processing as
  `func_020ae978`, but selects both tables directly with the explicit table id
  through `Unk0aa118_Unk_0af8d8`. Evidence: calls at 0x020aea20.
- `func_020aad08` (196 B): subtracts four byte weights from `data_0213c420`
  until an unsigned random draw falls into a bucket, defaulting to bucket 3.
  Buckets 0/2 resolve id 54, buckets 1/3 resolve id 59, then copy 64 bytes into
  caller storage. Writes kind 3 for buckets 2/3, otherwise 1, and returns the
  destination. The second parameter is unused. Evidence: table relocation,
  switch and copy calls at 0x020aad08.
- `func_020aeacc` (196 B): looks up the unchecked global slot index. A missing
  record or differing id submits request 11, flushes, and submits operation 5
  using `data_0214d320` or `data_0214d330`; a matching id submits request 13.
  Any existing slot record receives operation 13. Evidence: calls and table
  relocations at 0x020aeacc. Caller supplies a valid slot index.
- `func_020aa42c` (200 B): collects category-1 ids from global record +0x8c
  and twelve records starting +0x36c at stride 0x2e0. Optional context filters
  use flag bit 2 at +0x34, byte +0x23, the excluded id and `func_0204a9ec`.
  Writes eight-byte (id, 0) entries to `data_02176b18` and UINT_MAX to the
  next entry's second word via `data_02176b1c`. Evidence: offsets and stores
  at 0x020aa42c. The indexed slot expression preserves original address setup.
- `func_020af90c` (220 B): selects table 28 when resolved record halfword
  +0x1d8 is zero, otherwise 12. Starts at index 8 only for second == 1;
  operations 2..8 add 1..7, operation 11 adds 4, others add zero. Returns
  the table's second 412-byte region for category 1, inverted by nonzero
  reverse. Evidence: switch, halfword load and final multiply at 0x020af90c.
- `func_020ab374` (224 B): operations 8/9 consume flag 16 and return 3;
  10..13 consume flag 17 and return 3; 14/15 consume flag 17 and return 1,
  or consume flag 15 when the third argument permits it and return 1.
  No applicable set flag returns zero. Evidence: switch and paired query/clear
  calls at 0x020ab374.

No hard functions remain for this card. No new behavioral tests were required;
objdiff verifies all emitted instructions and relocations against the original.

Revalidation after the run-cap rejection confirmed all eight functions at 100%
in `build/report.json`; the match gate, anticheat and checksum gates pass.
The unittest gate runs nine tests with one infrastructure error:
`tests.test_tools.DecompMe.test_payload_fields` calls `decompme.payload`, which
does not exist. The protected `tools/**` implementation and existing tests were
left unchanged.

- `Unk0aa118_PeekItem`: hand-matched
- `Unk0aa118_Clear814`: hand-matched
- `Unk0aa118_CompareItems`: hand-matched
- `Unk0aa118_AddUniqueId`: hand-matched
- `Unk0aa118_Unk_0ab930`: hand-matched
- `Unk0aa118_Unk_0acb28`: hand-matched
- `Unk0aa118_GetTableD2f4`: hand-matched
- `Unk0aa118_FindRecord`: hand-matched
- `Unk0aa118_Unk_0afa60`: hand-matched
- `Unk0aa118_Unk_0afab0`: hand-matched
- `Unk0aa118_Unk_0afaf8`: hand-matched
- `Unk0aa118_Unk_0afb40`: hand-matched

### M1-T1080 review corrections

Node id (+0x04) and kind/flags (+0x84), work flags (+0x08) and table
pointer (+0x10) now use typed members. The shared global prefix is declared
in `include/game/unit_020aa118.h` and documented in `docs/structs.md`.
`func_020af9f4` returns borrowed `u8 *` storage; existing integer-address
consumers cast explicitly. The jump-table return groups and bit-2 shift test
have source comments. The deferred `func_020ae058` trials above are unchanged.

## M1-T1082 (six verified at 100% objdiff)

The existing TU was extended rather than recreated. Names retain the configured
neutral symbols because the instructions establish operations, not gameplay names.
No behavioral tests are required by this card; comparisons cover instructions
and relocations against the original object.

- `func_020ae888` (240 B): constructs temporary work with both context-selected
  tables, sets work bit 4 from the context query, and processes eight-byte entries
  until their second word is UINT_MAX. Successful node predicates set bit 13 and
  clear bit 18. Copies context halfword +0x20 to work +0x0c and frees temporary
  work and nodes. Evidence: loads, masks and provider calls at 0x020ae888.
- `func_020aa4f4` (256 B): collects ids from ten global slots, optionally
  restricting category. For a supplied context, bit 2 at +0x34 enables exclusion
  by byte +0x23 and id; nonzero record queries enable the context predicate.
  A nonzero filter id enables a second predicate for queried records. Writes
  eight-byte (id, 0) entries and a UINT_MAX second-word sentinel to the existing
  global output buffer. Evidence: branches and stores at 0x020aa4f4.
- `func_020aabf4` (276 B): draws an unsigned outcome 0..6. Outcomes 0/2,
  3/4 and 5/6 copy 64 bytes from resolved tables 106, 124 and 129 and write
  kind 3/1 respectively. Outcome 1 resolves id 57, collects filtered ids,
  processes them through `func_020aea20`, and returns null. Other outcomes return
  caller-owned destination storage. Evidence: jump table and calls at 0x020aabf4.
- `Unk0aa118_Unk_0acb74` (296 B): skips records failing its query-zero guard;
  otherwise optionally submits request 32, allocates temporary work, selects
  opposite-category tables (1 maps to 2, 2 maps to 1), and appends a kind-4 node.
  Sets node bit 12, processes the work, then frees it and its node. Replaced the
  existing decompiler-derived integer-address body with typed work/node accesses.
  Evidence: table calls and flag stores at 0x020acb74.
- `func_020aa2f0` (316 B): returns -1 for absent records and kinds 1/2/7.
  Kind 8 uses an unsigned draw 0..99: below 25 rejects; 25..49 requires category
  1 and nonzero record halfword +0x1d8, then writes (id, 3, -1, -1) to request
  words 1..4. Kinds 5/11 resolve a new id and write operation 10. Other accepted
  cases return 1. Evidence: jump table, comparisons and stores at 0x020aa2f0.
- `func_020aeb90` (340 B): handles category-1 requests. A zero record halfword
  +0x1d8 selects a replacement id from request word 4's low halfword. It checks
  the current slot and duplicate-id query before submitting request 19 or 18;
  otherwise submits the replacement and dispatches `func_020aeacc`. A nonzero
  halfword submits request 13 and marks operation 13. Negative slots mean no
  current record; nonnegative slots must index valid global storage. Evidence:
  halfword access and provider sequence at 0x020aeb90.

### Hard list: M1-T1082

Both functions remain absent from C, so their original delinked implementations
remain authoritative. The project uses delinked objects rather than assembly
inclusion stubs; no assembly inclusion was added.

- `func_020ab54c` (224 B): the candidate implements the record-kind guard,
  operation-12/15/16 search over 1..11 with endpoint exclusions and operation-15
  exclusions 9/10, and direct dispatch for other operations. The compiler removes
  the original initial loop-bound comparison, producing 216 bytes rather than
  224. Tried signed/unsigned counters, `< 12`/`<= 11`, for/while loops,
  continue/nested conditions, switch dispatch, and moving counter initialization.
  Full objdiff scored the tested candidate 90.50%. Needs a decomp.me scratch.
- `func_020ac97c` (256 B): candidate computes a source-record stat difference,
  visits same-category global slots, submits updates and optional operation 25,
  and advances its offset by four only for matching slots. All instructions
  match except one comparison: compiler emits `cmp r1,r0` where the original
  emits `cmp r0,r1`. Tried operand reversal, explicit category locals, casts,
  equality/inequality nesting and subtraction/xor forms. Full objdiff scored
  the closest candidate 99.84%. Needs a decomp.me scratch.

Validation: build and match gate pass; all six retained functions are 100% in
`build/report.json`. Anticheat passes, all nine unittest tests pass, and checksum
reports every artifact byte-identical to the original. The earlier unittest
infrastructure error recorded for M1-T1081 did not recur in this run.

## M1-T1083

Five functions retained in C match at 100% in the full objdiff report. Parameter
storage is borrowed; temporary work and nodes use the existing allocation,
processing and release providers. Names remain address-based because no strings
or established callers identify a wider gameplay purpose.

- `func_020ad5f8` (344 B): selects opposite-category forward/reverse tables,
  copies the context +0x20 halfword, sets work bit 0 for two or more entries,
  and creates one node per eight-byte input entry. A successful `func_020ad30c`
  sets node bit 12. Evidence: category branches, sentinel loop and flag stores
  at 0x020ad5f8. Input terminates when its second word is UINT_MAX.
- `func_020ad750` (424 B): uses the same table selection and input sentinel.
  Queried records clear the node kind; identical source/target ids produce kind
  1 with bits 8 and 24; distinct ids produce kind 4, operation 18 and bit 12,
  followed by the +0x64 provider setup and `func_020ab62c` with -1. Evidence:
  record comparisons and node writes at 0x020ad750. Returns 1 after processing.
- `func_020aa76c` (504 B): dispatches modes 0/2/7 to a possibly adjusted single
  id, mode 4 to the source id, and modes 1/3/5/6/8 to existing collectors.
  Mode 6 draws an inclusive count between ordered endpoints; a non-null context
  supplies endpoints from bits 17..20 and 21..24 of word +0x24. Mode 8 uses
  `func_020aa42c`. Evidence: jump tables and collector calls at 0x020aa76c.
- `func_020acc9c` (528 B): resets collection state and visits target records
  unless the source has query 8. Skips queried targets and kinds 1/2/5/7;
  a queried source ends traversal. Nonzero target halfword +0x292 selects a
  pending count. Query 9 decrements it and dispatches `Unk0aa118_Unk_0acb74`;
  query 8 builds a variable-length local entry array, dispatches
  `func_020aceac`, and clears the count. Halfword +0x290 equal to 392 selects
  entry kind 2, otherwise 0. Evidence: halfword accesses and variable stack
  allocation at 0x020acc9c. The six-word request reserves the original 24-byte
  frame; only its first three words are populated and passed to the provider.
- `func_020ad108` (516 B): builds mode-six nodes from copied eight-byte entries.
  Queried records accept replacement only for entry kind 1 and a provider id
  with nonzero category. Work bit 0 records multiple entries; bit 1 enables
  the +0x80 adjustment through the existing record providers. Releases work
  before calling `func_020acc9c` with the original inputs. Evidence: stack
  entry copy, mode-six call and provider sequence at 0x020ad108.

### Hard list: M1-T1083

These candidates were compiled and compared, then removed because they did not
reach 100%. Their original delinked implementations remain authoritative; this
project does not use INCLUDE_ASM stubs. Each needs a human decomp.me scratch.

- `func_020aa5f4` (376 B): candidate collects up to ten filtered ids, then draws
  candidates and scans cyclically to avoid duplicates unless repeats are enabled.
  Output entries have second word 1 and a UINT_MAX second-word sentinel. Best
  full-report match: 98.72%. Tried delaying count initialization, signed and
  unsigned counts, reversing the cyclic termination comparison, declaration
  order permutations, a register hint and reusing the category parameter for
  output count. Remaining differences are register allocation among category,
  context, candidate count, output count and the random starting index.
- `func_020ad8f8` (508 B): candidate builds kind-3 nodes, stores the difference
  of two provider values in eight-byte slots, adds a context-byte percentage
  to node +0x70, and optionally copies twelve bytes from record +0x170 and
  clamps node halfword +0x6c to zero. Best full-report match: 97.91%. Tried
  scalar versus two-word array indexing, multiplication operand order and local
  declaration permutations. The two-word array removes an extra shift, but
  register allocation and multiply operands still differ.
- `func_020af59c` (484 B): candidate selects category-1 records with nonzero
  +0x1d8, skips kind 7, and draws against context thresholds +0x3a/+0x3b/+0x3c
  for classifications 4/1/5. Successful kind-1 nodes store slot/id metadata and
  set bit 17; failures set bit 8. Empty output receives a kind-zero node.
  Best full-report match: 99.01%. Tried bit extraction forms, early continues,
  a shared loop-end label, flattened guards and separate conditional flag/store
  checks. The remaining mismatch is conditional ARM instructions versus a
  branch around the three-instruction bit-8 update.


## M1-T1084

Six functions retained in C verify at 100% in the full objdiff report. The
existing TU was extended. Configured address-based names are retained because
the instructions establish operations but do not establish gameplay names.
All request, context and record pointers are borrowed. Temporary work and nodes
are processed synchronously and released through the existing providers.

- `func_020aceac` (604 B): builds opposite-category forward/reverse tables using
  record queries selected by request operation 7, sets work bit 4 and marks
  multiple entries. Queried targets accept category-provider replacements only
  for entry kind 1. Creates nodes through `func_020ab97c`, applies the optional
  work +0x80 adjustment, processes/releases the work, then dispatches pending
  counts. Evidence: provider calls and stores at 0x020aceac. Entries terminate
  at a UINT_MAX second word.
- `func_020ae2d8` (632 B): rejects queried sources, initializes kind-six target
  nodes, and checks queried targets against the context predicate. Context
  +0x32's upper nibble selects target-state consumption, with special requests
  12/13/14; its low twelve bits or byte +0x3d compute a provider-adjusted amount.
  Stores that amount at node +0x0c and sets bit 8 when neither amount nor state
  applies. Evidence: packed halfword loads and provider sequence at 0x020ae2d8.
- `func_020aa964` (656 B): validates a request and dispatches operations 1..10
  to collectors, node builders and request providers. Operation 5 uses context
  halfword +0x22 and flag bit 7 at +0x2a; operation 6 can return 2. Clears queries
  8/9 and halfword +0x292 for all ten populated global slots after dispatch.
  Evidence: jump table and final slot loop at 0x020aa964. Null requests and
  zero operations return -1; a failed initial provider result is returned.
- `func_020ab62c` (716 B): rejects node flag bits 8/10/11, selecting the source
  record for bit 9 and the target otherwise. Kind-three indexed amounts use
  eight-byte entries at +0x0c, with bit 2 rejection and bits 3..4 adjustment.
  Kinds 3/4 apply node +0x64 state; recovery metadata fills +0x88..+0x8e and
  bits 19/21. Category-1 records with zero +0x1d8 and operations 6/7 can consume
  provider id 106. Evidence: calls and field accesses at 0x020ab62c. A
  nonnegative index must address a valid caller-populated amount entry.
- `func_020aece4` (736 B): builds kind-six slot requests using source word 4.
  Optionally applies `func_020ae2d8`; eligible absent records store slot/id at
  +0x78/+0x7c and set bit 17. After processing/releases, emits rejection requests
  18/19 or dispatches `func_020aeacc`. Evidence: two sentinel loops and record
  queries at 0x020aece4. Nonnegative slots must index valid global storage.
- `func_020ad30c` (748 B): initializes kind-four nodes, reads context bytes
  +0x2b..+0x2d and operation bits 12..16, and applies flag-22/23 overrides.
  Resolves kind through providers, optionally adds a context +0x38 percentage
  to node +0x70, applies the node and records rejection/special flags. Returns
  whether the resulting kind is nonzero. Evidence: branches, providers and
  percentage arithmetic at 0x020ad30c.

### Hard list: M1-T1084

These two candidates were compiled and compared, then removed because neither
reached 100%. Their original delinked implementations remain authoritative;
this project does not use INCLUDE_ASM stubs. Each needs a human decomp.me scratch
through `tools/decompme.py`; no upload was made.

- `func_020af2f8` (676 B): candidate builds kind-five nodes, computes same-id
  amounts from the context and sets bit 22, then moves the source-id node to
  the list tail before processing. Best full-report match: 99.56%. Instructions
  through the amount loop match; remaining differences allocate the final list
  head/tail/cursor/found locals to different registers. Tried function/block
  declarations, register hints, hoisting record/target locals and all 120
  declaration-order permutations of five list/record locals.
- `func_020aefc4` (820 B): candidate copies three signed context modifiers,
  interprets modes -8..-5 against provider values, updates packed node +0x60
  fields and handles context +0x31 requests. Best full-report match: 97.76%.
  Tried conditional expressions versus explicit stores, typed adjusted-node
  indexing to preserve the original subtract/add, initialization placement,
  register hints, source-local scope and all 120 declaration-order permutations
  of the five primary locals. Remaining differences include register allocation
  for the changed flag, target, loop index and category.

Validation: the match gate verifies all 63 C-defined functions in the changed
file at 100%; the six functions added here are 100%, while `func_020af2f8`
and `func_020aefc4` remain delinked, with candidate matches of 99.56%/97.76%. No behavioral tests were added (`tests_required = false`); objdiff
compares emitted instructions and relocations against the original.

Review clarification: `func_020aece4` at 0x020aee80..0x020aee8c loads a
word, zero-extends its low halfword with two shifts, then stores a full word
at node +0x7c. The explicit `(u16)` conversion preserves that sequence.
The two recovery-metadata blocks in `func_020ab62c` intentionally remain
in place to preserve the verified instruction layout and register allocation.

## M1-T1085

Two functions are retained in C and verify at 100% in the full objdiff report.
The existing TU was extended. Request, context and record pointers are borrowed;
temporary work and nodes are processed synchronously and released through the
existing providers.

- `func_020ae550` (824 B): configures a kind-six target node. A queried source
  clears the node kind; a queried target is rejected unless
  `Unk09974c_IsKind1or14(context)` succeeds. The packed 7-bit request at context
  +0x2a consumes target state using the 12/13/14 special cases and exact-state
  fallback; context halfword +0x24 and byte +0x28 (or +0x26 and +0x29) gate the
  two provider-adjusted amount slots, with the second slot setting amount bit 5.
  Context halfword +0x20 selects the two random outcomes: 61 may record provider
  id 50/kind 3 and set node bit 12; 62 adds a clamped half amount and marks amount
  bits 3..4. A node with neither amounts nor consumed state sets bit 8. Evidence:
  the branch table and calls at 0x020ae550.
- `func_020aadcc` (1276 B): resolves a request context and dispatches the
  category-8 node builders. Operation 5 copies the provider table through its
  +0x22 count; operation 6 rejects target kinds 6 and over-count requests before
  applying the count. The context +0x23 byte selects builders 0..4/7/8/9; byte 8
  has value cases 247 (no-op), 254/255 and 305..307. Value cases 51/145 build and
  submit a temporary request; 254 resolves request 4 and stores its output words.
  Context +0x34 bits 2/3 select the final record adjustment and optional request
  25 submission. Evidence: the two jump tables and provider calls at 0x020aadcc.
  Context +0x34 is read through the 1-bit fields `f2`/`f3`; the bitfield form is
  required to reproduce the original `lsl`/`lsr` extraction and register pairing.
  See DEC-538.

### Hard list: M1-T1085

These functions remain absent from C, so their original delinked
implementations stay authoritative. No assembly inclusion was added.

- `func_020adb30` (1316 B): the candidate collects category/classification
  matching ids from the ten global slots, increments the +0x1e4 counters,
  builds an amount-scaled kind-three work list and applies the three-short
  provider values. The attempt-2 candidate scores **96.38602%** (1336 B) with
  the pinned compiler; the earlier attempt-1 96.25% figure is superseded and
  is not relied on. See the compiler-version note below: recompiling the same
  candidate with mwccarm 2.0/sp2p2 produces the original 1316-byte size and the
  original fixed-point instruction chains; the remaining differences are
  register and stack-slot allocation.
- `func_020ab97c` (4096 B): absent from production C. Attempt 1 inspected the
  request/kind dispatcher but produced no candidate. Attempt 2 reconstructs
  the complete dispatcher and measures it at 89.74512%; see the source and
  remaining differences below. The original delink remains authoritative.


### M1-T1085 attempt 2: reconstruction evidence and acceptance status

**Incomplete: the four-function acceptance criterion is not satisfied.**
The hard-function exception permits leaving unmatched bodies delinked after
real effort. This submission uses that exception to preserve scratch work;
it does not establish or claim approval of reduced acceptance scope. Two
retained functions still match; the other two need further matching work or
an explicit scope decision by the task owner. Passing the match/checksum
gates alone does not establish completion of this card.

- `func_020adb30`: rebuilt a complete candidate covering the initial owner
  guard, classification/category collection, all three counter loops, table
  selection, node construction, signed Q12 scaling, three-short dispatch,
  processing and cleanup. The full objdiff report scores **96.38602%**;
  compiled size is **1336 B**, original **1316 B**. Typed indexed global/work
  views removed strength-reduced offset induction variables. Moving `all = 1`
  after the empty-owner guard restored its initialization placement. Remaining
  differences include source/classification/category/count register allocation,
  spill ordering and redundant high-word multiply terms in fixed-point scaling.
  Direct expressions, an inline helper, 64-bit literals and unsigned constant
  casts did not eliminate those multiply terms. The previous 96.25% candidate
  is not relied on as evidence for this attempt. Reproducible source:
  [adb30 trial](game-unit-020aa118-adb30-trial.md).
- `func_020ab97c`: reconstructed the entire dispatcher from 0x020ab97c through
  0x020ac96c, including both early record guards; context/provider parameter
  paths; randomized repetition count; global Q12 scale; amount loop; context
  override precedence; provider, critical, category and percentage adjustments;
  state cases 2/3/4; six-id random recovery scan; operation cases 2..7/18;
  deferred-state submission; termination and final source adjustments. The
  first compiled candidate was **4060 B / 89.50781%**. Replacing raw amount
  blocked/mode accesses with the existing bitfields reached **4072 B /
  89.74512%**, versus **4096 B** original. Remaining instruction differences
  include raw node/context bit extraction, branch layout, fixed-point code
  generation and register/spill assignment. Full candidate source:
  [ab97c trial](game-unit-020aa118-ab97c-trial.md). This supersedes the prior
  inspection-only hard-list entry; a human can use `tools/decompme.py` with
  this source without reconstructing the dispatcher again.

The trials were compiled together in the owning TU for full-report measurement;
`func_020ae550` and `func_020aadcc` remained at 100%. Both unmatched trial bodies
were then removed from production. No assembly, binary payload, configuration
change or claimed match was substituted for either function.

### M1-T1085 attempt 3: compiler service-pack blocker

The two hard functions cannot reach 100% with the pinned build compiler while
remaining honest C. The `func_020adb30` trial is the decisive evidence: compile
the same source with every installed 2.0 service pack and compare the emitted
size against the original 1316 bytes.

| mwccarm 2.0 pack | compiled size |
| --- | --- |
| base, sp1, sp1p2, sp1p5, sp1p6, sp1p7, sp2 | 1336 B |
| sp2p2, sp2p3, sp2p4 | 1316 B |

The 1336-byte output contains an extra high-word `mla` for each signed Q12
multiply (0x1800, 0xc00, 0xb33). sp2p2 and later omit those dead terms and emit
the original's `umull`/`asr`/`mla` sign-correction chain. No C spelling tried
(direct expressions, a 64-bit local, inline helper, `LL`/`s64` constants,
unsigned casts, or manual high/low composition) removes the extra instruction
under sp1p5. `config/toolchain.toml` pins `mwcc_dir = "tools/mwccarm/2.0/sp1p5"`,
whose comment already records that the game-code service pack is unpinned.

The same service-pack split is independently recorded for `func_0203675c` and
`func_020368e8` in `docs/functions/game-unit-0202f2a8.md`, where the configured
sp1p5 candidate stops at 96.63% and the same source is 100% under sp2p4. Further
experiments here decomposed the Q12 multiply into a 32-bit unsigned product plus
explicit sign correction: with a runtime `u32` scale this emits the target
single-`mla` chain under sp1p5, but constant-folding the literal scales
reintroduces the zero high-word `mla` terms. Routing the constant through a
switch/phi avoids those terms only by leaving extra compare/branch instructions
that the target does not contain. No honest C spelling tested produces the
target multiply chain under sp1p5 without such extra instructions.

This is an infrastructure decision, not a source rewrite: the card cannot be
completed under sp1p5. With sp2p2 the trial reaches the correct 1316-byte size
and the fixed-point chains match; only register/stack allocation differences
remain, which are addressable once the build uses the matching service pack.
`func_020ab97c` is in the same TU and therefore also compiled by sp2p2; its
source still needs the additional 72 bytes that sp2p2 folds out of the current
reconstruction. Both remain on the hard list and the delink stays authoritative.

Final validation after removing trial bodies: `ninja` (through the match gate)
and all four prescribed gates pass. The match gate checks 111 retained C
functions, unittest runs nine tests, anticheat passes, and checksum reports
all artifacts byte-identical. These results do not verify the two hard-listed
functions as C matches. No new tests were required by this card.
