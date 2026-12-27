# Architecture

Updated in the SAME change as any module boundary change.

## Layers (enforced by `forge.toml [layers]`)
Arrows mean "may include/call". Nothing points upward.

(Fill in from the preset; see preset README.)

The `game/unit_020f6250` scene handlers share partial borrowed layout views in
`include/game/unit_020f6250.h`; resource data remains external to the handlers.

## Boundaries that must not be crossed

The `libs/unknown/lib_020296b8.c` library unit exposes its material and matrix
views through `include/libs/unknown/lib_020296b8.h`. It depends only on base
types, the existing geometry submission function, and the original constructor
dispatch table; it has no game-layer dependency.
`include/game/unit_020bac80.h` defines borrowed prefix views for the state,
work area, and entry table used by `src/game/unit_020bac80.c`. Providers retain
ownership; the views expose only offsets observed in the original instructions.

## Glossary

`include/libs/NitroSDK/sdk_02008dd4.h` defines caller-owned RL, LZ and Huffman
streaming contexts and the MI compression header. The initializers borrow
the destination buffer and retain its pointer in the context; Huffman tree
storage belongs to the context. This unit depends only on base types.

`include/game/unit_020a163c.h` holds private layout views and provider declarations
for the resource/list TU. The views expose only instruction-established fields;
resource providers retain their existing ownership and lifetime contracts.

`include/game/unit_0203aae8.h` defines borrowed object-prefix and eight-byte
record views for the script provider dispatchers. Only instruction-observed
fields are exposed; active work and provider storage retain their ownership.

`include/game/unit_0211d520.h` defines borrowed work, recorded-ID, slot-request,
and text-rectangle views for the list display callbacks. Offsets and descriptor
strides follow the original loads and calls. External resource providers retain
ownership; the work area owns display handles between allocation and teardown.

`include/game/unit_0204bb9c.h` exposes partial borrowed context, packed-record,
and grid-cell layouts plus provider declarations for the grid and slot helpers.
Only instruction-observed fields are named. The singleton and resource providers
retain ownership and their existing lifetime contracts.
`include/game/unit_020cb32c.h` exposes borrowed work/display prefix views and
provider declarations for the list teardown and paired drawing helpers.
Offsets follow original loads and stores; resource providers retain ownership.

`include/libs/NitroSDK/sdk_020222d8.h` adds borrowed NitroSystem material,
joint-result, model-resource and SBC scratch views. The SBC handlers depend
only on existing SDK providers and geometry hardware; model/animation storage
stays with its provider, while the draw operation owns scratch and cache flags.
`include/libs/MSL/msl_02017850.h` exposes a borrowed formatting-request prefix
for the MSL decimal formatter: only the signed precision at offset two is read.
The request and decimal output storage remain caller-owned; the helpers depend
only on existing MSL numeric routines and base types.
`include/libs/unknown/lib_02061798.h` exposes borrowed font-table and render
object views for the text library. The optional halfword table is at font
record +0x30; the render object's first pointer references a child whose
+0x84 flag is updated by device polling. These views add no ownership or
lifetime guarantees and depend only on base types and existing providers.

The MSL decimal value in `include/libs/MSL/msl_02017850.h` now has the observed
32-digit buffer (38-byte object), used by local decimal multiplication and
binary64 conversion. Inputs and output remain caller-owned. The same header
exposes the matched sine, cosine, floor and log10 routines; all depend only on
existing MSL providers and base types.
The text-library borrowed views also expose singleton mode bytes +0x54/+0x55,
its enable word +0x70 and reset byte +0x74, and a four-word metric buffer
whose +8 origin is caller supplied. Provider ownership remains unchanged.

The same text-library views expose the singleton's signed halfword pair at
+0x10/+0x12 and mode/activity words at +0x14/+0x18, plus render-object
activity words +0x18/+0x1c and mode +0x50. The slot reader returns the code
consumed by the classifier, and setup forwards the chosen provider's result.
These are borrowed views and existing provider contracts, without new ownership.
The text-library views also name the render object's +0xb0 signed state word,
child fields +0x59 and +0x8c, and the shared singleton's +0x2c/+0x30/+0x68/
+0x6c fields; all remain borrowed and provider/caller owned.
`include/libs/NitroSDK/sdk_02058370.h` exposes a borrowed graphics-resource work
view: the handle is at +0x2058 and associated state blocks begin at +0x205c and
+0x2084. The wrapper depends only on SDK bank, geometry and resource providers;
callers retain the work storage and provider calls govern resource lifetime.
`include/libs/unknown/lib_0202aeb0.h` exposes borrowed sound-capture work,
state and message-queue views. The work area's state field begins at +0x48 and
the state's channel, capture, alarm, fader and volume fields follow the
instruction-established offsets; the aliases at `data_0215cabc` and
`data_0215ca7c` keep the original per-symbol relocations. The sound subsystem
retains ownership of the work area, buffers and fader, and the helpers depend
only on existing NitroSDK sound, cache, fill and message providers.

`include/libs/unknown/lib_02029b78.h` exposes the five borrowed 24-byte frame
texture regions and the three-word frame palette manager used by those state
blocks. The save/restore helpers copy only `head`/`tail` and `lo`/`hi`; the
regions and manager remain owned by the GFD VRAM manager.
`include/libs/NitroSDK/sdk_0205c1c8.h` defines borrowed resource-prefix,
12-byte entry and 40-byte record views for the resource wrapper helpers. The
wrapper's flag distinguishes a borrowed resource from one released at teardown;
the independent 320-byte buffer is caller-owned. These helpers depend only on
base types and existing copy, fill, allocation, and resource-release providers.
`include/libs/NitroSDK/sdk_0205c3fc.h` exposes a borrowed work area with eight
28-byte `Unk05c3fc_Channel` tracks at +0x40 through +0x11f and four
`Unk05c3fc_Pair` points at +0x120. The handle at +0 supplies a borrowed resource base. Its 12-byte selection
table starts at resource +0x14 and each selection stores a resource-relative
record offset at +4. Transform outputs occupy work +0x1c through +0x28.
The tracks cache pointers into the 40-byte
record table at +0x08. Each record packs kind:3, mask:8 and flag:1 at +0x24.
The borrowed `Unk05c3fc_Sprite` handle supplies the table and transforms for
the submission providers declared in `libs/NitroSDK/sdk_0205de1c.h`. The
provider retains ownership of the work area, records, sprite and sprite table.
`include/libs/unknown/lib_0205f1d8.h` defines borrowed FBIN resource header,
size-table and 12-byte file-locator views for the resource container helpers.
The payload offset and entry sizes are read from the file header; the helpers
never allocate or own the resource, and the 0x48-byte NitroSDK file context is
stack-owned only while one open/read/close sequence runs.

`include/libs/NitroSDK/sdk_02005a08.h` exposes the borrowed volatile `OSLockWord`
view (`lockFlag`, `ownerID`, `extension`) used by the NitroSDK spin-lock
helpers; callers retain the lock storage and the OS boot state owns it.

`include/libs/NitroSDK/sdk_02007444.h` exposes the caller-owned OSAlarm prefix
(`handler`, `argument`, `tag`), borrowed OS tick/alarm/VAlarm/reset static
prefixes at `data_021525b8`/`data_021525c8`/`data_021525d4`/`data_021525e8`, a
borrowed GX DMA params prefix (`isBusy` at +0, callback at +0x10, arg at +0x14,
fifoCond at +0x18, fifoFunc at +0x1c on `data_02152604`) and typed OSIntrMode
interrupt helpers. Callers retain saved CPSR I/F bits and the GX DMA work
storage; the OS owns the tick/alarm/reset statics; the four `mrs`/`msr` bodies
stay linked from the delink (See DEC-559). The helpers depend only on base types.
The same header extends the alarm view with fire/prev/next/period/start (the caller-owned periodic origin in ticks), exposes a
borrowed firmware user-settings prefix (0x027FFC80) and the caller-owned
OwnerInfo copy; the DMA and alarm wrappers call existing SDK providers only.

`include/libs/NitroSDK/sdk_0208e1f0.h` exposes a borrowed prefix view of the
module work singleton `data_02175ce8`: the word at +0x18, the halfword count at
+0x1e, the words at +0x20 and +0x28, the mode flags at +0x32/+0x33, the word
at +0x34 (func_0208e8f0 returns zero when it equals one), the sequencer words at +0x58..+0x78 and the VRAM selector at
+0x54, plus accessor and heap/teardown thunk prototypes.
The provider owns the work storage; the helpers depend only on base types and
existing NitroSDK/CRI providers.
The same header exposes a separate borrowed record with two words at +0x88 and
a signed slot index at +0x90. The provider owns the record and maintains the index.
`libs/NitroSDK/sdk_0208e1f0.c` additionally defines private borrowed views of the
0xd8-byte player allocation and its source record; they add no ownership and are
not part of the header.
The singleton also supplies the fade tick at +0x38, PCM pointers at +0x40/+0x44,
sample offset and block count at +0x48/+0x4c and floating volume at +0x7c.
The player owns its 20-byte stream and decoder buffers. The source, output
destination and PCM destinations are borrowed. The output wrapper forwards
a halfword pitch and filter mode to the converter.
`include/libs/NitroSDK/sdk_02005c80.h` adds a borrowed OSThread prefix whose
register context occupies +0x00..+0x47, state/next/id fields are at
+0x64/+0x68/+0x6c, priority at +0x70, queue at +0x78, thread links at
+0x7c/+0x80, the mutex the thread is waiting on at +0x84, embedded held-mutex
queue at +0x88/+0x8c, join queue at +0x9c, sleep alarm at +0xb0 and optional
destructor at +0xb4. Separate thread-queue and
mutex-queue views expose their head/tail links; the mutex view embeds a wait queue at +0 and adds its
held-queue links at +0x10/+0x14, the message-queue view exposes send/receive wait
queues at +0/+8 plus the caller-owned array, count, first index and used count
at +0x10/+0x14/+0x18/+0x1c, the 44-byte alarm view covers handler/arg/tag and
the fire/period/start word pairs used as OS_Sleep's stack slot, the heap-cell
view exposes the doubly linked
prev/next at +0/+4, and the thread-state view carries the scheduler disable depth at +4, a pointer to the
current thread slot at +8, the destructor stack at +0x1c, the next id at +0x20, the
running thread at +0x28, the priority-ordered thread list at +0x2c and the
switch callback at +0x30. It also covers the system switch callback at +0,
the initialized flag at +0xc, the deferred-switch flag and IRQ depth at
+0x24/+0x26 and the embedded idle and launcher threads at +0x34/+0xf4; the
thread view adds the stack bounds at +0x90..+0x98 and the heap-cell view the
size at +8. A second thread-info view at data_02152284 exposes the
scheduler flag at +0, interrupt depth at +2 and running thread at +4, plus the
thread list at +8 and switch callback at +0xc, the base
the original mutex helpers address. The idle thread at data_02152294 is the
member OS_SetThreadPriority refuses to retarget. The thread, mutex, queue, heap-cell and lock storage
remain owned by the OS subsystem; the views expose only the fields the queue,
priority, reschedule, callback and heap helpers read or write. The header also
exposes the borrowed arena-info block at HW_ARENA_INFO_BUF (0x027ffda0): nine
low bounds followed by nine high bounds, read and written by the arena
accessors; the OS owns it. It also adds borrowed views for the arena
initialization flags at data_021524dc, the heap-info/HeapDesc table at
data_021524e4, and the exception-subsystem handler slots at data_02152508;
OS_FreeToHeap, OS_InitArenaEx and OS_InitException only borrow these storage
areas and depend on base types plus existing OS helpers.

`include/libs/unknown/lib_0204915c.h` exposes borrowed singleton resource slots
+0x7990/+0x7994/+0x7998 and a callback input flag at +0x40. The lookup helpers
depend only on base types and existing resource/setup providers; they neither
allocate nor transfer ownership of the singleton, tables or returned entries.
The same resource wrapper header exposes caller-owned path output and owned
resource loading through the existing prefix, string, path-probe and loader
providers. Constructed loader paths must fit the original 64-byte stack buffer.

`include/libs/unknown/lib_02049398.h` exposes the borrowed singleton slots
+0x7994/+0x79a4/+0x79a8 used by the adjacent record-lookup unit, plus a
caller-owned 256-entry array of 56-byte records with trailing bookkeeping words.
The helpers depend only on base types and existing TBB1/TBL1/MTBL, fill and battle
record providers; the singleton, tables and returned entries remain provider owned.

`include/libs/unknown/lib_02027eac.h` defines the borrowed NitroSystem G3D joint
result used by the basic and Maya scale/SRT cgtool routines. The cgtool code owns
no storage: results and scale arrays are caller-owned, identity bits belong to
the shared render state, and the 24-byte parent scale cache remains provider
owned. The unit depends only on existing geometry submission and cache data.
`include/libs/NitroSDK/sdk_020116a8.h` defines borrowed locale, message, work
and global-prefix views for the message pump and single-byte conversion
wrappers. The work slot at +0xc0 is volatile because the interrupt-disabled loop
re-reads it after each wait call; the 36-byte message is stack-owned only while
its handlers run. The global-prefix view spans the following BSS symbol only to
describe the byte at +0x26 cleared by the pump.

`include/libs/unknown/lib_02028d00.h` exposes caller-owned 4x4 Q12 matrix
storage and a borrowed NitroSystem material-animation layout. The four 3ds Max
texture helpers write only entries 00, 01, 10, 11, 30 and 31 and depend on the
existing asynchronous SDK division providers. No ownership is transferred.
`include/libs/unknown/lib_02028578.h` declares the borrowed NitroSystem G3D joint
result used by the Maya joint-SRT sender and reuses the shared material/matrix
views of the neighbouring cgtool units. The texture-matrix constructor table at
0x0213d584 and the geometry submission routine belong to their existing
providers; the packet matrix, the joint result and the material result are all
caller- or provider-owned, and this unit allocates and retains nothing.

`include/libs/NitroSDK/sdk_0205bf18.h` exposes the caller-owned record stack,
28-byte transfer requests and 128-slot ring. Buffers, status words and callback
contexts remain borrowed through completion. The unit depends only on existing
lock, interrupt, cache, copy and termination providers plus VCOUNT hardware.
`include/libs/NitroSDK/sdk_02052b58.h` exposes the borrowed 16-byte state
prefix used by the SDK helpers: index/count/flag words and a pointer to
caller-owned two-byte records. The provider owns the state and callers retain
the record storage; the wrappers depend only on existing library providers.

`include/libs/unknown/lib_02028a2c.h` reuses the neighbouring 3ds Max unit's
borrowed material and caller-owned matrix layouts. The SI3D sender owns its
stack geometry packet only during submission; both routines depend solely on
existing SDK division and geometry providers and retain no storage.
`include/libs/unknown/lib_02048e90.h` exposes a borrowed singleton layout for
its setup, teardown and update wrappers: the latch words at +0x50/+0x54, ten
object pointers at +0x64, resource slot +0x7870, nine resource pointers at
+0x798c and initialization guard +0x7a3c. The wrappers depend only on base
types and existing providers; providers retain ownership of objects and state,
and resource release remains governed by the existing teardown provider.

`include/libs/unknown/lib_0202162c.h` exposes the caller-owned NitroSystem
animation/render layouts and the borrowed model count prefix for the G3D kernel.
The helpers depend only on the existing word-fill provider, format initializer
registry and default blend callbacks. Resource ownership stays with providers;
list attachment borrows animation chains and performs no allocation.

`include/libs/NitroSDK/sdk_0202546c.h` exposes borrowed G3D resource-file,
dictionary, model-set, texture-pattern-animation and animation-object prefixes.
The accessors and frame-value walker depend only on base types; the frame clamp
forwards to the SRT track evaluator in the same unit. Resource blocks and
animation storage remain provider- or caller-owned; no ownership is transferred.
`include/libs/NitroSDK/sdk_020276f8.h` exposes borrowed NitroSystem texture
SRT resource/dictionary and model prefixes plus caller-owned animation objects
with trailing material mappings. It reuses the existing material result layout;
the evaluators depend only on dictionary-name lookup, halfword fill and the
animation kernel callback registry. No resource ownership is transferred.
`include/libs/NitroSDK/sdk_02053c08.h` exposes the borrowed five-entry
touch-sample table: each 14-byte record holds the current and previous touch
flag and calibrated x/y coordinates, plus one never-read alignment halfword.
The sample shift, three touch-state queries, the rectangle hit test and the
integer-distance check depend only on base types and the existing touch-panel,
integer-distance and GX providers. The table and calibration storage remain
provider-owned; this unit allocates and releases nothing.

`include/libs/unknown/lib_0205f70c.h` exposes the borrowed renderer and
callback-state words from +0x04 through +0xa8 (flags, mode, text slot, font,
color, signed limits, dirty word, redraw flag and destination). The creation
thunk, pixel copier, text renderer and polling callback depend only on existing
library providers and base types; the provider retains ownership of state,
font, text and destination storage.

`include/libs/unknown/lib_020b8ac8.h` exposes borrowed provider and command
prefixes for the script wrappers. Only the provider word and command fields
observed in the original loads/stores are described; providers retain storage
ownership. The unit depends on existing state, registration and script providers.
`include/libs/unknown/lib_0204f064.h` defines the caller-owned 56-byte queue
record used by the record-construction wrappers. The unit depends only on base
types and existing fill, resource-lookup, queue and state providers; submission
copies the record, and provider-owned state and table entries remain borrowed.
`include/libs/unknown/lib_0205fb4c.h` exposes borrowed 204-byte text-work and
caller-owned rectangle views. The four helpers depend only on existing
allocation, slot initialization, fill, font metric, glyph sampling and surface
providers. The provider owns allocated work; rectangle and pixel storage remain
caller-owned, and synchronous pixel copying retains no pointers.
`include/libs/NitroSDK/sdk_0205de1c.h` exposes borrowed object/provider and
range-table prefixes, caller-owned 24-byte records, and the 56-byte submission
packet. The wrappers depend only on existing drawing and provider-state helpers
and geometry stack registers. Providers retain all table and resource storage;
auxiliary state is temporarily rebound and restored around submission.
`libs/CRI/cri_0207a8d0.c` keeps its partial CRI work-area view private: the
state word at +4, the released child pointer at +8, the result words at
+0x90/+0x94 and the boolean flag at +0xac. The accessors, state setter, release
path and halfword row-shift helpers depend only on base types and the
neighbouring CRI release provider (0x0208095c). The caller owns the work area
and its child object; this unit allocates and retains nothing.

`include/libs/CRI/cri_0208995c.h` exposes the borrowed CRI player handle only
as far as this unit observes it: the bit-reader pointer at +4, signed state byte
at +9, bit-stream source at +0x10, byte position at +0x24, accumulated offset
at +0x28 and owner-defined word at +0x30. The accessors and setters borrow the
handle, and the three setup wrappers tail-call the existing providers in
`cri_02086b70.c`; no storage is allocated or retained here.

`include/libs/NitroSDK/sdk_020054d0.h` declares nine argument-free IRQ
entry points in this partial TU: eight dispatch fixed callback indices and one
returns immediately. It also declares the borrowed IRQ queue initializer,
three unsigned IRQ-mask helpers, and the GX texture/palette load and cleanup
helpers. The IRQ mask helpers access volatile IME/IE hardware
registers and preserve IME; they return the previous IE mask. Queue storage
stays with the SDK, and no callback ownership crosses this boundary.
The CRI work-area view also exposes format bytes +0xd/+0xe/+0xf, borrowed
input/output pointers +0x48/+0x5c, row bookkeeping +0x64..+0x74 and callbacks
with contexts at +0x78/+0x7c, +0x80/+0x84 and +0xe8/+0xec. Child-state
providers control progression; callbacks borrow the work-area fields during
calls. The result and progress words extend through +0xe4; ownership remains
with the caller and existing providers.
The CRI setup/result paths additionally expose signed row boundaries +0x40/+0x44
and divisors/scales +0x50/+0x54/+0x58. They bound requests using the existing
child submission providers and shift caller-owned rows through the existing
halfword helpers; no new module dependency or ownership transfer is introduced.
`libs/CRI/cri_0207ca2c.c` keeps private borrowed views of the CRI work area
and the 0xb4-byte player record at `data_02172dac`. The work view exposes the
words at +0x2c..+0x44, the callback/context pair at +0x48/+0x4c, and the
state halfword at +0x98 plus the flag halfword at +0x9a read by
`func_0207ca2c`. The player view exposes the borrowed work pointer at +4, the
stream at +8, the two channel pointers at +0x0c/+0x10, the input block at
+0x14, the per-channel blocks at +0x1c/+0x24, the position words at
+0x2c..+0x44, the callback/context pairs at +0x48/+0x4c, +0x50/+0x54 and
+0x58/+0x5c, the 64-byte header buffer at +0x60, and the counters at
+0xa0..+0xb0. The unit now calls neighbouring CRI and buffer helpers
(`func_020820d8`, `func_020119a0`/`func_020119c0`, `func_0207ae14`/
`func_0207ae20`, `func_0207b70c`, `func_020815b0`, `func_0207c23c` and the
existing `cri_02079ea0.c` work-area queries); it gains those call dependencies
but all storage remains with the caller and ownership does not transfer.
Its seven accessors take the work area directly; the tail-call wrappers and
`func_0207d748` take the player handle and forward the borrowed work pointer
at +4 to the existing `cri_02079ea0.c` readers.

`libs/NitroSDK/sdk_020054d0.c` also keeps private borrowed GX texture-load and
12-byte IRQ callback record views. The shared GX state at `data_021521dc`
exposes `sTexLCDCBlk1` at +4, `sTexPlttLCDCBlk` at +8, `sTexPltt` at +12,
`sTex` at +20, `sTexLCDCBlk2` at +24 and `sSzTexBlk1` at +28, matching the
`TexLoadState` already documented for `sdk_02005238.c`. The load helper copies
caller-owned source into the LCDC block plus byte offset; the cleanup helpers
wait on `GXi_DmaId` (`data_0213ce44`) and restore the saved texture/palette bank
masks. DMA/timer registration borrows callbacks and arguments and uses the
existing IRQ-mask provider; the timer symbols alias records 4..7 of the same
OSIrqCallbackInfo table. The header exposes typed registration and GX cleanup
contracts.

The IRQ unit also exposes `SDK054d0IrqFunction` and its mask-based lookup: the
lowest selected IRQ bit 0..21 returns a borrowed handler from the existing
DTCM IRQ table or DMA/timer callback records, without changing registration.

`include/libs/NitroSDK/sdk_0200d380.h` exposes caller-owned eight-byte raw
touch samples and Q2-origin/Q8-scale calibration parameters. The unit depends
only on existing FIFO and interrupt providers, firmware user information and
divider hardware. Shared touch state and its calibration alias remain SDK-owned.

`libs/CRI/cri_0208325c.c` keeps a private borrowed state prefix for the
word at +0x0c in `data_021746e4` and `data_02174740`. Its accessors and
wrappers depend only on base types and existing CRI providers. Callback
registration borrows a callback/context pair; providers retain the pair and
callers keep its context alive. No allocation or ownership transfer occurs.
`include/libs/unknown/lib_0204e9d8.h` exposes borrowed request/object prefixes,
the ten-slot singleton view and callback contracts for ID selection. The three
implemented wrappers depend on existing request, lookup, candidate-collection and
selection providers; requests, objects and entries remain provider-owned. The
six-ID candidate array is local to the selector and no pointers are retained.

The CRI `cri_0208325c.c` private views also expose nesting count +8, dispatch
word +0x20, and two callback/context pairs in `data_02174700`. The nesting
entry reads volatile hardware IE and uses existing SDK IRQ-mask providers;
the mode-two path passes provider-owned thread storage to the existing SDK
thread helper. No new ownership crosses these boundaries.

`include/libs/unknown/lib_02090068.h` exposes the borrowed Mobiclip stream
wrapper: the method-table pointer at +0x00, position +8, file pointer +0x0c
and the open byte +0x10. The close, seek and read helpers depend only on base
types and the existing FS primitives; the wrapper, its file and its method
table remain provider owned. The unrolled YUV blit at 020901e0 stays in the
delinked object.

`include/libs/NitroSDK/sdk_02021a10.h` exposes borrowed NitroSystem texture,
model, material, dictionary and binding prefixes for key assignment, palette
upload and binding release. Resources stay provider-owned; key output words
remain caller-owned. The helpers depend only on existing GX upload and G3D
texture-binding release providers.

The `sdk_02021a10.h` resource views also expose borrowed texture/palette entries,
material dimensions and Q12 magnifications, and an embedded model-set dictionary.
Binding uses the existing SDK dictionary-name lookup and Q12 division providers;
texture upload uses the existing GX providers. Model-set traversal borrows all
models and binding indices, and neither binding nor release allocates storage.

`include/libs/NitroSDK/sdk_020029f8.h` declares GX bank-mask setters and the
borrowed halfword bank-slot reset helper. The C unit keeps its SDK-owned GX
state view private (LCDC at +0, palette/sub-engine slots at +16..+24) and
accesses volatile GX registers directly; it allocates and retains no storage.
`libs/unknown/lib_02029de4.c` adds private borrowed sound-main/sleep-callback
views and uses the provider-owned sixteen-player pool and signed decibel table.
Initialization registers SDK-owned callback records; heap creation carves storage
from the supplied parent heap, while allocation/shutdown borrow handles and
return sequence heaps to their owner's list. No game-layer dependency is added.

The CRI `cri_0208995c.h` view additionally exposes the borrowed child at +0,
the request word at +0x0c and caller parameters at +0x50/+0x54. Child wrappers
use the existing 02087268 providers; setup/global setters borrow storage through
02086e40 and the externally owned 02175c30/02175c2c slots. No ownership changes.

The CRI `cri_0208995c.h` view also exposes the normalized word at +0x34 and a
caller-owned output prefix with a halfword at +0x0e. State dispatch uses the
existing CRI providers; clearing uses the existing memory-fill provider. The
0214895c word pair and 02175c1c counter remain provider-owned.


The CRI 0208995c handle view additionally exposes reset words +0x1c/+0x20
and +0x38..+0x40. Its caller-owned setup prefix is distinct from the player
handle. The private global view describes the count and setup words at
02175c1c/+4/+8; the separate 02175c34 count remains provider-owned. Setup,
release and range splitting depend only on existing CRI and memory providers.

`libs/NitroSDK/sdk_020504a4.c` keeps private borrowed views for the state
halfword at `data_0215f010` +0, its block pointer at +4 and that block's
buffer pointer at +28. Its queries, checksum and guarded wrappers depend only
on base types and existing SDK providers; buffer clearing borrows provider
storage and transfers no ownership.
`include/CampStatus.h` exposes the borrowed transform prefix used by handler 4
of table 0213c1d8: translation/position vectors, the vector at +0x88, and the
angle/radius pair. Rendering providers retain their shared state and resource
ownership; handler matrices and vectors are caller-owned stack storage.

`include/libs/NitroSDK/sdk_0200d9c0.h` also declares the three PM wait policies,
the synchronous command wrapper and power-off requests. Result storage stays
caller-owned until completion, and asynchronous arguments must outlive their
callback. The unit uses the existing SDK FIFO/processor-state providers and
volatile IME/command-lock reads; its wait-hook changes introduce no ownership
transfer or game-layer dependency.
`include/libs/unknown/lib_020207dc.h` extends its borrowed G2D controller view
with current/active frame pointers and the enable word at +12. Borrowed
sequences expose the count and frame array; eight-byte frames expose only
content and duration. The resource loaders, frame selection/reset and callback
record setter retain no storage and depend on existing G2D and fill providers.

`libs/CRI/cri_020815b0.c` keeps private borrowed views for the nesting state
at 02173d84 (+4 pending word, volatile +8 count) and the word pair at 02173ff4.
The wrappers depend only on existing CRI providers and base types; shared
storage and returned object slots remain provider-owned.
The G2D `lib_020207dc.h` views also expose direction/speed, sequence start,
optional cell-bank extension pointers and the caller-owned cell-animation prefix.
Controller initialization requires inline callback storage at +32. The cache
reset borrows SDK-owned arrays; relocation mutates provider storage exactly once.
The private `sdk_020504a4.c` block view also exposes its borrowed 20-byte
record array, size halfword +8 and enable word +24. Records borrow a buffer
and synchronous copy callbacks; indexed flag and callback access requires valid
caller-supplied indices. Packet storage remains caller-owned.

The CRI `cri_020815b0.c` private views also describe borrowed two-word buffer
descriptors (pointer +0, signed size +4). Protected forwarding uses existing
CRI providers; descriptor/output storage remains caller-owned. Registration
providers retain supplied labels, whose storage must outlive registration.
Message composition owns a temporary 64-byte stack buffer during synchronous
forwarding and depends only on existing CRI copy/append and message providers.
The private `sdk_020504a4.c` block view additionally exposes alignment +10,
packet capacity +12 and temporary packet +20. Lock acquisition allocates this
packet through existing providers; release frees it and clears the slot. Record
buffers and callbacks remain borrowed, with no new module dependency.

The private `sdk_020504a4.c` view also exposes the polling state at block +16.
Initialization installs the existing block at `data_0215f018`, allocates its
record array and header through SDK providers, and leaves packet allocation to
lock acquisition. Packet read/write wrappers retain no caller storage; asynchronous
polling requires the index and provider state to remain valid until completion.
The read poller's dispatch uses a volatile state view to preserve the original
pointer reread (DEC-542), without introducing a synchronization guarantee.
The CRI `cri_020815b0.c` private object view exposes the active word +4 and
query/replacement words +0x1c/+0x20/+0x24. Lifecycle clears borrow the word-aligned
216-byte and 576-byte provider tables; entry borrows the callback/context at
021742c4 and tag/count state at 02173fd4. Buffer splitting writes caller-owned
descriptors and retains no storage. No game-layer dependency is introduced.

The CRI 020815b0 callback paths also borrow the exit callback at 021742bc and
shared 128-byte message storage at 021742cc. The 02173ff4 pair supplies the
message callback and context. Object reset uses words +0x0c/+0x10/+0x18;
formatting and notification depend only on existing CRI and fill providers.
No callback, context, table or object ownership changes.

The CRI `cri_02084384.c` private borrowed player view now exposes signed
state/count bytes, the halfword at +24, child pointers at +32/+36 and the
halfword at +44 within a 72-byte slot. Four provider-owned slots at 021750f4
precede the signed count at +300. Shared callback/context words at 02175238
and the 256-byte message buffer at 02175240 remain provider-owned; synchronous
callback dispatch and child updates introduce no ownership transfer.

The CRI player layouts in `include/libs/CRI/cri_02084384.h` describe the
provider-owned 324-byte table, including eight channel IDs, their use flags
and an optional synchronous ID selector. The selector borrows its output
byte only for the call. Each slot holds up to two entries and child pointers.

`include/libs/NitroSDK/sdk_020090c4.h` exposes the sound bank instrument cursor
by value. The caller owns the cursor and retains the bank. Alarm callback storage
and PXI readiness bits remain private to the SDK.

The sound SDK header `include/libs/NitroSDK/sdk_020090c4.h` also exposes an
opaque SDK command pool record and the PXI receiver signature. The borrowed
wave archive view includes its bank link head at +0x18. The SDK clears and
flushes the links under its mutex while the bank retains their storage.

`include/libs/unknown/lib_0202b124.h` exposes the sound archive's FAT with
16-byte file entries and a caller-owned four-word fader. Cached file addresses
are borrowed. The archive record starts with the 0x30-byte NNSSndArcHeader
(symbol/info/FAT/file-image offset and size pairs at +0x10..+0x2c) that
NNS_SndArcSetup reads from the open file. Wave table disposal uses the existing
NitroSDK counted archive view to disconnect bank links after clearing the
cached address.
It also exposes the archive info block with its six offset tables at
+0x08..+0x1c, a borrowed archive-stream player view with signed state bits at
+0x110, channel users at +0x120, an optional handle at +0x14c and a dispose
callback at +0x168, plus the command-list work selector at `data_0215d0b0 + 4`
and global command list `data_0215d740`. The smaller stream-user and flag-owner
prefix views name only the offsets those release/reset helpers touch. The 32-byte
sound heap block header (link, size, dispose callback, two user words), the
stream command view (player at +0x08) and the by-value FSFileID pair are
borrowed too; the frame heap and command pool own that storage. Owners keep
the storage; the helpers depend only on existing NitroSDK/NitroSystem stream,
list, interrupt and driver-command providers.

The text library in `include/libs/unknown/lib_02061798.h` borrows a halfword
stream and views the render object's +0x50 region as a five-slot line ring
during paging. The caller owns the stream and saved offsets. The command
reader receives the skip count as a word and narrows it after decrement. The
same view names the caption mode at +0x8c, the row and caption counts at
+0x90/+0x91, and the ten per-row cursor sizes at +0x93; all remain borrowed
from the render object.

The command expander `func_02062a88` in the same text library reads borrowed
8-byte id entries and a record byte at +0x22 (`Unk061798IdEntry`,
`Unk061798NameRecord`); both stay owned by their providers.

