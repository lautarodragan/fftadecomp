#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080D66F0.c; SHA256 7f4e2ff209f2f0c3dda82d33f20104a22c612d6329f562315a83981148fb1483; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x080D66F0, 0x080D6798): 168 bytes, 81 instructions, one literal
 * word.
 */

/* Read the next byte of a plain or run-encoded byte stream.  An encoded
 * stream is a sequence of runs.  Each starts with a little-endian halfword,
 * read a byte at a time, whose low 14 bits give the run length; then comes
 * either one byte and a padding byte (bit 15: values count up from that byte,
 * bit 14: it repeats) or the bytes themselves, padded to an even count. */
typedef struct __attribute__((packed)) {
    u16 header;
    u8 data[0];
} ByteRun;

u8 func_080D66F0(const u8 **stream, u16 *index, u8 encoded)
{
    u8 result;

    if (encoded) {
        const ByteRun *run = (const ByteRun *)*stream;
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
                *stream += 4;
            } else {
                u32 size = length;

                if (size & 1)
                    size++;
                *stream += 2;
                *stream += size;
            }
            *index = 0;
        }
    } else {
        const u8 *data = *stream;

        result = data[*index];
        (*index)++;
    }
    return result;
}
