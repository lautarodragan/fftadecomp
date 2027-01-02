#include "ffta/unsigned_types.h"

struct StridedRows {
    u8 unknown00[8];
    u8 *destination;
    u8 unknown0c[6];
    u8 halfword_count;
};

struct StridedRowsContext {
    u8 unknown00[80];
    struct StridedRows rows;
};

extern void CpuSet(const void *source, void *destination, u32 control);

enum {
    ROW_COUNT = 8,
    ROW_STRIDE = 64,
    CPU_SET_SOURCE_FIXED = 0x01000000
};

void ClearEightStridedHalfwordRows(struct StridedRowsContext *context) __asm__("RemainingCore48_00068620");

/* Clear eight rows at a fixed byte stride. The halfword count is read again
 * for each BIOS call. */
void ClearEightStridedHalfwordRows(struct StridedRowsContext *context)
{
    struct StridedRows *rows = &context->rows;
    u8 *destination = rows->destination;
    int row;

    for (row = 0; row < ROW_COUNT; row++) {
        volatile u16 zero = 0;

        CpuSet((const void *)&zero, destination, rows->halfword_count | CPU_SET_SOURCE_FIXED);
        destination += ROW_STRIDE;
    }
}
