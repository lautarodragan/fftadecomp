#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080D663C.c; SHA256 99bc17222ea250c29fdaefb52477ecb3073669954eda6bd7bdcb23e890b9caaf; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x080D663C, 0x080D66EE): 178 bytes, 87 instructions, one literal
 * word.
 */

/* Read the next halfword of a plain or run-encoded halfword stream.  An
 * encoded stream is a sequence of runs.  Each starts with a little-endian
 * halfword, read a byte at a time, whose low 14 bits give the run length;
 * then comes either one halfword (bit 15: values count up from it, bit 14:
 * it repeats) or the halfwords themselves, also read a byte at a time. */
typedef struct __attribute__((packed)) {
    u16 header;
    u16 data[0];
} HalfwordRun;

u16 func_080D663C(const u16 **stream, u16 *index, u8 encoded)
{
    u16 result;

    if (encoded) {
        const HalfwordRun *run = (const HalfwordRun *)*stream;
        u16 length = run->header & 0x3FFF;
        u32 mode = 0;

        if (run->header & 0x8000) {
            mode = 1;
            result = run->data[0] + *index;
        } else if (run->header & 0x4000) {
            mode = 2;
            result = run->data[0];
        } else {
            result = run->data[*index];
        }
        (*index)++;
        if (*index == length) {
            if (mode) {
                *stream += 2;
            } else {
                *stream += 1;
                *stream += length;
            }
            *index = 0;
        }
    } else {
        const u16 *data = *stream;

        result = data[*index];
        (*index)++;
    }
    return result;
}
