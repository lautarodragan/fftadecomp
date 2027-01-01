/* The table role is not yet established. Only its observed 30-by-12 layout
 * and the tested byte-1 bits are named here. */
#include "symbol-map/abi.h"

struct StatusRecord {
    u8 unknown_0;
    u8 flags;
    u8 unknown_2[10];
};

#define STATUS_RECORDS ((const struct StatusRecord *)data_02002CC0)

u8 CountStatusRecordsWithBits0And1(void)
{
    int count = 0;
    int index;

    for (index = 0; index < 30; index++) {
        if ((STATUS_RECORDS[index].flags & 1) && (STATUS_RECORDS[index].flags & 2))
            count++;
    }
    return count;
}
