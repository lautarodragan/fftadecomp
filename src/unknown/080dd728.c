#include "ffta/types.h"

typedef struct {
    u8 unknown_00[48];
    u32 flags;
} Record080DD728;

/* Clears the given bits of the word at +0x30 (func_080DD720 sets them). */
void func_080DD728(Record080DD728 *record, u32 mask)
{
    record->flags &= ~mask;
}
