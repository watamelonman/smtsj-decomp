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
