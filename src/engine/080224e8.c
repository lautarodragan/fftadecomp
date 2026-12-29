/* 0x080224E8 (608 bytes): decodes a whole token stream into OUTPUT with a
 * decoder on the stack: the init of 0x08022298 and the step of 0x080223B4
 * inlined, looping while the step reports more.
 * read_token and the step body are copied from shubshub/fftadecomp
 * ee15e50544c499f1d3c7656af3908184ba3c83e1 src/080223B4.c (SHA-256
 * 2d5ec318fe354aff57108108e7507c8cecc8278a744694df0e115d36c646a883) and the
 * init body from src/08022298.c of the same commit; authorship: upstream
 * contributors, original notices retained, no additional license grant is
 * inferred. Local work: the two static inline wrappers and func_080224E8.
 * A separate init inline is what matched: writing the init inline in the
 * function body moved three bytes. */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct Decoder Decoder;
typedef u8 (*DecoderHandler)(Decoder *decoder);

struct Decoder {
    const u8 *input;
    u8 *output;
    s32 remaining;
    u32 length;
    u32 distance;
    DecoderHandler handler;
};

/* A handler returns a byte: the ROM narrows its result before the test (lsls
 * r0, r0, #24 at 0x080223BE). */
extern u8 func_08022748(Decoder *decoder);
extern u8 func_08022770(Decoder *decoder);
extern u8 func_08022794(Decoder *decoder);
extern u8 func_080227BC(Decoder *decoder);

/* Reads one token: stores where the next one starts, the token's length and,
 * for a back-reference, its distance, and returns the handler that writes the
 * token's bytes.  The ROM has it inlined four times: from 0x080222A2 in
 * func_08022298 (src/08022298.c), 0x080223D6, 0x080224F4 and 0x08022626. */
static inline DecoderHandler read_token(const u8 *cursor, const u8 **input, u32 *length, u32 *distance)
{
    u8 header = *cursor;
    DecoderHandler handler;

    if (header & 0x80)
    {
        u16 offset;

        *length = ((header & 0x7F) >> 2) + 3;
        offset = *++cursor;
        offset |= (header & 1) ? 0x100 : 0;
        offset |= (header & 2) ? 0x200 : 0;
        *distance = offset + 1;
        cursor++;
        *input = cursor;
        handler = func_08022748;
    }
    else if (header & 0x40)
    {
        *length = (header & 0x3F) + 1;
        cursor++;
        *input = cursor;
        handler = func_080227BC;
    }
    else if (header & 0x20)
    {
        *length = (header & 0x1F) + 2;
        cursor++;
        *input = cursor;
        handler = func_08022770;
    }
    else if (header & 0x10)
    {
        u32 next;

        next = *++cursor;
        *length = ((header & 0xF) | ((next >> 2) & 0xF0)) + 4;
        *distance = (((next & 0x3F) << 8) | *++cursor) + 1;
        cursor++;
        *input = cursor;
        handler = func_08022748;
    }
    else if (header == 2)
    {
        *length = *++cursor + 3;
        cursor++;
        *input = cursor;
        handler = func_08022770;
    }
    else if (header == 0)
    {
        *length = *++cursor + 5;
        cursor++;
        *distance = (*(const u16 *)cursor + 1) & 0xFFFF;
        cursor += 2;
        *input = cursor;
        handler = func_08022748;
    }
    else if (header == 1)
    {
        *length = *++cursor + 3;
        cursor++;
        *input = cursor;
        handler = func_08022794;
    }
    else
        handler = 0;

    return handler;
}

static inline u8 step_tokens(Decoder *decoder)
{
    if (!decoder->handler(decoder))
    {
        s32 remaining = decoder->remaining - decoder->length;

        if (remaining <= 0)
            return 0;
        decoder->remaining = remaining;
        decoder->handler = read_token(decoder->input, &decoder->input, &decoder->length, &decoder->distance);
    }
    return 1;
}

static inline void start_tokens(Decoder *decoder, u8 *output, const u8 *input, s32 size)
{
    decoder->input = input;
    decoder->output = output;
    decoder->remaining = size;
    decoder->handler = read_token(decoder->input, &decoder->input, &decoder->length, &decoder->distance);
}

void func_080224E8(u8 *output, const u8 *input, s32 size)
{
    Decoder decoder;

    start_tokens(&decoder, output, input, size);
    while (step_tokens(&decoder))
        ;
}
