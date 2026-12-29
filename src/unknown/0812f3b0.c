#include "ffta/types.h"

typedef struct {
    u8 unknown_00[40];
    u8 index;
    u8 unknown_29[3];
    const u8 *indices;
    const u32 *entry;
} Cursor0812F3B0;

extern const u32 data_08553E70[];

/* Selects element `index`: entry = &data_08553E70[indices[index]]. */
void func_0812F3B0(Cursor0812F3B0 *cursor, u8 index)
{
    cursor->index = index;
    cursor->entry = &data_08553E70[cursor->indices[cursor->index]];
}
