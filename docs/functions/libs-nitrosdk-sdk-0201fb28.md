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
