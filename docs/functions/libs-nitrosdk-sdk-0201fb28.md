# sdk_0201fb28

All eight requested functions match at 100% with the configured MWCC compiler.
Original linker names are retained because symbol configuration is human-owned.
The list and heap views are private borrowed layouts; no module boundary changes.

Public source comparison used pret/pokediamond revision
`b623abef1b4dfe204ca50aab42447ac00c134290`:

- [NNS_FND_list.c](https://github.com/pret/pokediamond/blob/b623abef1b4dfe204ca50aab42447ac00c134290/arm9/lib/libnns/src/NNS_FND_list.c)
- [NNS_FND_heapcommon.c](https://github.com/pret/pokediamond/blob/b623abef1b4dfe204ca50aab42447ac00c134290/arm9/lib/libnns/src/NNS_FND_heapcommon.c)
- [NNS_FND_frameheap.s](https://github.com/pret/pokediamond/blob/b623abef1b4dfe204ca50aab42447ac00c134290/arm9/asm/NNS_FND_frameheap.s)

## func_0201fb28 — 4 bytes

Immediate return with no arguments or side effects. The original consists solely
of `bx lr`; the empty C body is the complete observed behavior. Its wider purpose
is unknown. Match: 100%.

## func_0201fb2c — 20 bytes

Calls 020117f0 only for a non-null block. That provider forwards to the MSL
allocator release entry 0201cfd8, as documented in the neighboring SDK/MSL units.
The block must satisfy the allocator's release contract. Match: 100%.

## func_0201fc2c — 24 bytes

Initializes caller-owned intrusive list storage: clears head, tail and count,
then records the byte offset of links inside each object. Public
NNS_FndInitList has the same stores at +0/+4/+8/+10. Match: 100%.

## func_0201fdd8 — 24 bytes

Returns the head for a null object, otherwise the embedded link's next pointer.
Public NNS_FndGetNextListObject establishes the behavior and layout. The object
must belong to the list, and returned objects remain borrowed. Match: 100%.

## func_0201fdf0 — 20 bytes

Returns the tail for a null object, otherwise the embedded link's previous
pointer. Public NNS_FndGetPrevListObject establishes the behavior and layout.
The list and object storage remain caller-owned. Match: 100%.

## func_0201ff10 — 24 bytes

Finds the list containing the heap through 0201fe6c and removes it through
0201fd78. Public NNSi_FndFinalizeHeap uses exactly this provider sequence.
Requires a registered heap; neither storage nor child heaps are released here.
Match: 100%.

## func_020205d8 — 20 bytes

Restores the frame heap's head allocation pointer (+0x24) from its start
(+0x18), then clears the saved-state chain (+0x2c). Public frameheap FreeHead
confirms these stores. Caller retains the heap; head allocations and saved
states become invalid. The tail allocation pointer is preserved. Match: 100%.

## func_02020650 — 12 bytes

Tail-calls the common heap finalizer, matching public NNS_FndDestroyFrmHeap's
indirect tail branch and literal relocation. Inherits the registered-heap
contract of 0201ff10. Match: 100%.

## Validation and hard list

The objdiff match gate verifies all eight compiled functions against the target.
No new runtime tests are required by the card. No functions omitted or hard
functions remaining. The TU continues linking from its delink until a human
marks it complete.

# M2-T580 additions

This partial TU implements eight ARM functions, all verified at 100% by objdiff.
Original configured symbols remain unchanged. Storage is borrowed; no function
allocates memory or transfers ownership.

Source evidence: [NitroSystem foundation sources](https://github.com/ntrtwl/NitroSystem/tree/main/libraries/fnd/src)
(`list.c`, `heapcommon.c`, `expheap.c`, `frameheap.c`). Public NitroSDK was
checked first; these heap routines belong to NitroSystem instead.

| Function | Evidence and contract |
| --- | --- |
| `func_0201fb40` | Original instructions iterate the linker-defined `ARM9_CTOR_START` table until a null callback; invokes startup constructors. |
| `func_0201fc44` | `list.c` / `SetFirstObject`: clears both links at the caller's offset, sets list endpoints, increments the 16-bit count. Requires an empty list and unlinked object. |
| `func_0201fe6c` | `heapcommon.c` / `FindListContainHeap`: returns the containing heap's child list or the shared root list. |
| `func_0201ff28` | `heapcommon.c` / `NNS_FndFindContainHeap`: tail-calls the recursive provider with the root list and queried address. |
| `func_0201ff40` | `expheap.c` / `GetRegionOfMBlock`: includes the seven-bit alignment prefix and ends after the 16-byte header plus payload size. |
| `func_0201ff6c` | `expheap.c` / `RemoveMBlock`: reconnects neighbors, repairs endpoints, and returns the predecessor. Requires a linked block. |
| `func_0201ffc4` | `expheap.c` / `InitMBlock`: writes signature, zero attributes and links, and payload length from a valid half-open region. |
| `func_020205ec` | `frameheap.c` / `FreeTail` with final-ROM fill removed: restores saved and current tail allocators to heap end. |

Private layout views describe only instruction-observed prefixes. The constructor
routine uses the linker symbol rather than a fixed numeric table address so its
relocation matches the original. The block-range end uses the original unsigned
address addition order to preserve the compiler's operand ordering.

Hard list: none.

## M2-T581 additions

All eight additions match at 100% in objdiff. Configured linker names remain
unchanged; private types borrow the same heap and block storage as the earlier
helpers. No module boundary or ownership contract changes.

Public source was checked before implementation:
[NitroSystem expheap.c](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/expheap.c)
and [frameheap.c](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/frameheap.c).
Debug assertions and fill operations absent from the original release binary
are absent from these wrappers too.

| Function | Evidence, behavior and contract | Match |
| --- | --- | --- |
| `func_0201fb6c` | Original instructions call `020523b8` and `0208dab8`, set bit zero of the volatile DTCM IRQ-check word at base +0x3ff8, and increment the SDK counter at `0213d338` +0x10. The wider callback purpose remains unassigned. The DTCM base uses its original linker relocation. | 100% |
| `func_0201ff94` | Public `InsertMBlock`: insert an unlinked block after the optional predecessor, reconnect both neighbors and repair endpoints. Returns the inserted borrowed block. | 100% |
| `func_02020438` | Public `NNS_FndCreateExpHeapEx`: round the supplied range inward to four-byte alignment, reject inverted ranges or fewer than 76 bytes, otherwise invoke the existing initializer with the supplied option bits. Caller retains the storage. | 100% |
| `func_02020470` | Public `NNS_FndAllocFromExpHeapEx`: treat zero size as one byte and round to four bytes; positive alignment allocates from the head, negative from the tail. Alignment magnitude must be 4..32 and a multiple of four. The existing provider returns storage or null. | 100% |
| `func_02020618` | Public `NNS_FndCreateFrmHeapEx`: round the supplied range inward to four-byte alignment and require at least 48 bytes before calling the existing initializer. Caller retains the storage. | 100% |
| `func_0202065c` | Public `NNS_FndAllocFromFrmHeapEx`: normalize and round size, then select the head/tail allocator using the sign of alignment. The allocator subheader begins at heap +0x24. Alignment magnitude must be 4..32 and a multiple of four. | 100% |
| `func_02020690` | Public `NNS_FndFreeToFrmHeap`: mode bit one resets head allocations and saved states; bit two resets tail allocations. Both bits perform both resets in that order. Allocations in the selected portion become invalid. | 100% |
| `func_020206bc` | Public `NNS_FndGetAllocatableSizeForFrmHeapEx`: take absolute alignment, round the head upward, and return the remaining bytes through the current tail, or zero if alignment passes the tail. Alignment magnitude must be 4..32 and a multiple of four. | 100% |

Validation: standalone instruction comparisons followed by the real objdiff
match gate, full build/checksum, anticheat and repository unit tests. The task
card exempts new tests; the byte comparison covers the original machine-code
behavior. The TU remains linked from its delink pending human completion.

Hard list for M2-T581: none.

## M2-T582 additions

Public source was checked first: NitroSystem foundation
[list.c](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/list.c),
[expheap.c](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/expheap.c)
and [frameheap.c](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/frameheap.c).
The existing linker names and private borrowed layout conventions are retained.

| Function | Evidence, behavior and contract | Match |
| --- | --- | --- |
| `func_0201fba8` | Registers callback 0201fb6c for IRQ bit zero, enables that IRQ, reads then writes hardware IME, enables CPU IRQs through 02007a44, and enables the display flag through 020027f0. The volatile IME read preserves the SDK enable operation's original read/write sequence. No callback context is transferred. | 100% |
| `func_0201fbe8` | Original loop calls 020538dc twelve times with index zero, successive sixteen-bit masks, delay 30 and interval 6. The provider's wider purpose remains unassigned. | 100% |
| `func_0201fc70` | Public `NNS_FndAppendListObject`: initialize an empty list through SetFirstObject, otherwise connect an unlinked object after the tail and increment the halfword count. The list borrows embedded links at its byte offset. | 100% |
| `func_0201fcc4` | Public `NNS_FndPrependListObject`: initialize an empty list or connect an unlinked object before the head. Objects remain caller-owned. | 100% |
| `func_020204a0` | Public `NNS_FndFreeToExpHeap`: recover the sixteen-byte block header, obtain its region, remove it from the used list at +44, and recycle into the free list at +36. Requires a live allocation from this heap. | 100% |
| `func_020204dc` | Public `InitFrameHeap`: initialize the FRMH header with storage starting at +48, copy common start/end into frame boundaries, clear the snapshot chain. Caller supplies sufficient aligned storage and exclusive end. | 100% |
| `func_02020580` | Public `AllocFromTail`: subtract size, round downward by positive power-of-two alignment, reject crossing the head, optionally zero consumed bytes using the low option byte, and advance the tail. Returns borrowed allocation or null. | 100% |
| `func_020206f4` | Public `NNS_FndRecordStateForFrmHeap`: allocate a four-byte-aligned sixteen-byte snapshot from the head; save the prior head, current tail, tag and previous state, then link it. Returns zero on exhaustion, one on success. Snapshot storage belongs to the heap. | 100% |

Validation uses standalone instruction/relocation comparison, objdiff for the
combined TU, repository tests, anticheat, and the full build/checksum gate.
The task exempts new tests. No module boundary or ownership changes.
Hard list for M2-T582: none.

## M2-T583 additions

Public source was checked first: NitroSystem foundation
[list.c](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/list.c),
[heapcommon.c](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/heapcommon.c),
[expheap.c](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/expheap.c)
and [frameheap.c](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/frameheap.c).
Release builds omit the debug assertions, fill patterns and dumps present in the
public tree; the original release object contains none of those calls. Original
linker names and the existing borrowed layout views are retained.

| Function | Evidence, behavior and contract | Match |
| --- | --- | --- |
| `func_0201fd14` | Public `NNS_FndInsertListObject`: a null target appends through 0201fc70, the current head prepends through 0201fcc4, otherwise the object is spliced before the target using the list's byte offset and the count is incremented. All objects and links remain caller-owned; the target must already be linked. | 100% |
| `func_0201fd78` | Public `NNS_FndRemoveListObject`: repair the head or the predecessor's next link, repair the tail or the successor's previous link, clear both embedded links, and decrement the count. The object must currently belong to the list. | 100% |
| `func_0201fe04` | `heapcommon.c` / `FindContainHeap`: scan the list for a heap whose half-open `[heapStart, heapEnd)` range contains the address, recurse into that heap's child list, and return the deepest match or the current heap. Returns null when no heap contains the address. | 100% |
| `func_0201fe94` | `NNSi_FndInitHeapHead`: store the signature, exclusive start/end and the low option byte, initialize the child list with the four-byte link offset, initialize the shared root list once through the `02155d48` flag and `02155d4c` list, then append the heap to its containing list. The heap is caller-owned and already registered on return. | 100% |
| `func_0201fff0` | `expheap.c` / `InitExpHeap` (static): initialize an EXPH common header with storage beginning at heap +56, clear the group and feature fields, build one free block with the `FR` signature over the heap range, and set both free-list endpoints while clearing the used list. Returns the borrowed heap. | 100% |
| `func_020201e4` | `expheap.c` / `AllocFromHead` (static): first-fit or best-fit across the free list from its head, aligning each payload up by the requested power-of-two alignment. On success, 02020064 splits the block in the front direction. Returns borrowed storage or null when no block fits. | 100% |
| `func_02020298` | `expheap.c` / `AllocFromTail` (static): walk the free list from its tail and choose the first/best block whose payload can be aligned down without crossing its start. 02020064 splits the block in the rear direction and returns the allocation, or null when no block fits. | 100% |
| `func_02020524` | `frameheap.c` / `AllocFromHead` (static): round the head allocator up by the requested power-of-two alignment, reject an end beyond the tail allocator, optionally zero the consumed range when the heap option's low bit is set, advance the head and return the borrowed block. | 100% |

Validation: `match_gate` reports 100% for all eight functions, the full build
checksum is byte-identical to the original image, anticheat passes and the
repository unit tests pass. Hard list for M2-T583: none.

## M2-T584 additions

Public source was checked first: NitroSystem foundation
[expheap.c](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/expheap.c).
The release build omits the debug-only fills and dumps; only the option-gated
allocation fill remains. The existing borrowed layout views are reused, with one
private view of the expanded-heap header addressed through its free list.

| Function | Evidence, behavior and contract | Match |
| --- | --- | --- |
| `func_02020064` | `expheap.c` / `AllocUsedBlockFromFreeBlock`: remove the chosen free block, trim its leading and trailing remainders into free blocks when each is at least 20 bytes, fill the consumed span only when the heap option's low bit is set, then build the used block with the `UD` signature and record allocation direction, alignment, and group id before appending it to the used list. Returns the borrowed caller allocation. | 100% |
| `func_02020348` | `expheap.c` / `RecycleRegion`: scan the free list for the block at the region end and for its nearest predecessor, coalesce either neighbour when it is exactly adjacent, reject a resulting region shorter than the 16-byte block header, otherwise initialize an `FR` block and insert it after the predecessor. Returns zero on rejection, one on success; storage stays heap-owned. | 100% |

Validation: `match_gate` reports 100% for both additions and the full TU, the
full-image checksum is byte-identical, anticheat passes, and the repository unit
tests pass. Hard list for M2-T584: none.
