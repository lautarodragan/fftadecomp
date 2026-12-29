#include "ffta/types.h"

typedef struct {
    u8 unknown_00[12];
    u16 flags;
} Record080DD574;

/* Bit 7 of the halfword at +0x0C. */
u32 func_080DD574(Record080DD574 *record)
{
    return (record->flags >> 7) & 1;
}
