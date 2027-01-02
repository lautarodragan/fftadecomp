/* 0x080051C4 DecodeDictionaryEntry */
#include "engine/resource_dictionary.h"

extern u32 gDecodedSize;
extern u8 *gDecodeOutput;

/* Decode one literal/dictionary-reference entry into the active byte buffer.
 * The caller supplies output/count slots; original length modes and wraps stay. */

static inline void AppendByte(u8 value)
{
    u32 count = gDecodedSize;

    gDecodeOutput[count] = value;
    gDecodedSize = count + 1;
}

int DecodeDictionaryEntry(const u8 *input, const u8 *header)
{
    u16 produced = 0;
    u8 mode = *header++;
    u8 length_mode = mode;
    u32 offset_bits = *header++;
    u16 header_length = 0;
    u16 expected;
    u16 offset;
    u16 length;
    int offset_mask;
    int length_shift;

    if (mode <= 2) {
        header_length = header[0] << 8 | header[1];
        header += 2;
    }
    offset_mask = 0xffff;
    offset_mask >>= offset_bits + 1;
    offset_mask = (u16)offset_mask;
    if (mode == 0) {
        expected = header_length;
    } else if (length_mode == 3) {
        expected = input[0] << 8 | input[1];
        input += 2;
    } else {
        return 0;
    }
    if (produced == expected)
        return 1;
    length_shift = 8 - offset_bits;
    while (produced != expected) {
        if (*input & 0x80) {
            length = (*input & 0x7f) + 1;
            ++input;
            produced += length;
            for (--length; length != 0xffff; --length)
                AppendByte(*input++);
        } else {
            const u8 *next;

            /* Three statements on `length`: the shifts then work in its own
             * register instead of a temporary. */
            length = *input << 1;
            length >>= length_shift;
            length += 3;
            offset = (input[0] << 8 | input[1]) & offset_mask;
            produced += length;
            --length;
            next = input + 2;
            for (; length != 0xffff; --length)
                AppendByte(header[offset++]);
            input = next;
        }
        if (produced > expected)
            return 0;
    }
    return 1;
}
