#include "ffta/unsigned_types.h"

typedef signed short s16;

enum { INTERLEAVE_PLANE_HALFWORD_COUNT = 160 };

/* Two planes of 160 halfwords, read one halfword at a time. */
struct HalfwordPlanes {
    s16 first[INTERLEAVE_PLANE_HALFWORD_COUNT];
    s16 second[INTERLEAVE_PLANE_HALFWORD_COUNT];
};

struct InterleavedBytes {
    volatile u8 first_low : 8;
    volatile u8 first_high : 8;
    volatile u8 second_low : 8;
    volatile u8 second_high : 8;
};

/* The two bytes of a halfword are stored separately. */
#define WRITE_HALFWORD(low_field, high_field, source) { \
    u16 value = (source); \
    u32 low, high; \
 \
    low = value & 0xff; \
    (low_field) = low; \
    high = value >> 8; \
    (high_field) = high; \
}

void Interleave160HalfwordPlanePairs(const volatile struct HalfwordPlanes *planes,
                                     struct InterleavedBytes *output) __asm__("Buffer55_0000DE70");

void Interleave160HalfwordPlanePairs(const volatile struct HalfwordPlanes *planes,
                                     struct InterleavedBytes *output)
{
    u8 i;

    for (i = 0; i < INTERLEAVE_PLANE_HALFWORD_COUNT; i++, output++) {
        WRITE_HALFWORD(output->first_low, output->first_high, planes->first[i]);
        WRITE_HALFWORD(output->second_low, output->second_high, planes->second[i]);
    }
}
