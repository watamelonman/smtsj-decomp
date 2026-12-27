#include "libs/NitroSDK/sdk_02008dd4.h"

/* Source evidence: ljtpetersen/ntrtwl-NitroSDK, commit
 * dae3b0e96624b8ad17300b82cc7b560057ca8131,
 * libraries/mi/src/mi_uncomp_stream.c. See the unit documentation for URL. */

/* Initialize RL streaming state. Evidence: the matching MI compression header
 * size shift and MI_InitUncompContextRL in the source above; output is borrowed. */
void func_02008dd4(Unk008dd4RLContext *context, void *destination, const Unk008dd4Header *header)
{
    context->destination = destination;
    context->remaining = header->size;
    context->flags = 0;
    context->run_remaining = 0;
    context->buffered = 0;
    context->buffered_bits = 0;
}

/* Initialize LZ streaming state, matching MI_InitUncompContextLZ above.
 * Destination is borrowed; a nonzero header nibble enables extended lengths. */
void func_02008dfc(Unk008dd4LZContext *context, void *destination, const Unk008dd4Header *header)
{
    context->destination = destination;
    context->remaining = header->size;
    context->flags = 0;
    context->flag_bits = 0;
    context->length = 0;
    context->length_bytes = 3;
    context->buffered = 0;
    context->buffered_bits = 0;
    context->extended = header->parameter != 0;
}

/* Initialize Huffman state, matching MI_InitUncompContextHuffman above.
 * The tree is context-owned; the destination buffer remains caller-owned. */
void func_02008e44(Unk008dd4HuffmanContext *context, void *destination, const Unk008dd4Header *header)
{
    context->destination = destination;
    context->remaining = header->size;
    context->symbol_bits = header->parameter;
    context->tree_remaining = -1;
    context->tree = context->tree_storage;
    context->output = 0;
    context->output_bits = 0;
    context->input = 0;
    context->input_bits = 0;
}
