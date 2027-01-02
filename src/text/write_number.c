/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08018ABC.c
 * Original SHA-256: f9aff16f1bc3adcf0579128568495678d8740f27351f938b1fcc418bca87dfc1
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08018ABC WriteNumber */
#include "text/text.h"

enum { GLYPH_ZERO = 0x8118 };

/* The digits are glyphs in a row. Numbers up to 9,999,999. */
u16 WriteNumber(u8 *destination, u32 number)
{
    u16 zero = GLYPH_ZERO;
    u8 *cursor = destination;
    u8 started = 0;
    u16 digit = 0;

    while (number >= 1000000) {
        number -= 1000000;
        digit++;
        started = 1;
    }
    if (digit != 0) {
        digit += zero;
        *cursor++ = digit >> 8;
        *cursor++ = digit;
    }

    digit = 0;
    while (number >= 100000) {
        number -= 100000;
        digit++;
        started = 1;
    }
    if (digit != 0 || started) {
        digit += zero;
        *cursor++ = digit >> 8;
        *cursor++ = digit;
    }

    digit = 0;
    while (number >= 10000) {
        number -= 10000;
        digit++;
        started = 1;
    }
    if (digit != 0 || started) {
        digit += zero;
        *cursor++ = digit >> 8;
        *cursor++ = digit;
    }

    digit = 0;
    while (number >= 1000) {
        number -= 1000;
        digit++;
        started = 1;
    }
    if (digit != 0 || started) {
        digit += zero;
        *cursor++ = digit >> 8;
        *cursor++ = digit;
    }

    digit = 0;
    while (number >= 100) {
        number -= 100;
        digit++;
        started = 1;
    }
    if (digit != 0 || started) {
        digit += zero;
        *cursor++ = digit >> 8;
        *cursor++ = digit;
    }

    digit = 0;
    while (number >= 10) {
        number -= 10;
        digit++;
        started = 1;
    }
    if (digit != 0 || started) {
        digit += zero;
        *cursor++ = digit >> 8;
        *cursor++ = digit;
    }

    digit = number;
    digit += zero;
    *cursor++ = digit >> 8;
    *cursor++ = digit;
    *cursor = 0;
    return cursor - destination;
}
