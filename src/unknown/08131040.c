#include "ffta/types.h"

typedef struct {
    u8 unknown_00[48];
    const u8 *data;
} Record08131040;

u8 func_08131040(Record08131040 *record)
{
    return *record->data;
}
