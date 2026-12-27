#ifndef SDK_02008DD4_H
#define SDK_02008DD4_H

#include "types.h"

/* MI compression header: format parameter, compression type, byte count. */
typedef struct Unk008dd4Header {
    u32 parameter : 4;
    u32 type : 4;
    u32 size : 24;
} Unk008dd4Header;

/* Caller-owned streaming RL state; lengths count uncompressed bytes. */
typedef struct Unk008dd4RLContext {
    u8 *destination;
    s32 remaining;
    u16 buffered;
    u8 buffered_bits;
    u8 flags;
    u16 run_remaining;
} Unk008dd4RLContext;

/* Caller-owned streaming LZ state, including a partially read match length. */
typedef struct Unk008dd4LZContext {
    u8 *destination;
    s32 remaining;
    s32 length;
    u16 buffered;
    u8 buffered_bits;
    u8 flags;
    u8 flag_bits;
    u8 length_bytes;
    u8 extended;
} Unk008dd4LZContext;

/* Caller-owned Huffman state; tree points into this context's tree storage. */
typedef struct Unk008dd4HuffmanContext {
    u8 *destination;
    s32 remaining;
    u8 *tree;
    u32 input;
    u32 output;
    s16 tree_remaining;
    u8 input_bits;
    u8 output_bits;
    u8 symbol_bits;
    u8 padding[3];
    u8 tree_storage[512];
} Unk008dd4HuffmanContext;

/* Initialize caller-owned streaming contexts from a four-byte compression header. */
void func_02008dd4(Unk008dd4RLContext *context, void *destination, const Unk008dd4Header *header);
void func_02008dfc(Unk008dd4LZContext *context, void *destination, const Unk008dd4Header *header);
void func_02008e44(Unk008dd4HuffmanContext *context, void *destination, const Unk008dd4Header *header);

#endif
