#include "ffta/unsigned_types.h"

extern u16 ReadCurrentContentIndex(void);
#define CONTENT_RECORDS (data_0854CD54)

extern const u8 data_0854CD54[];
u8 IsCurrentContentRecordByte21Nonzero(void)
{
    u16 record_index = ReadCurrentContentIndex();
    u32 record_offset = (u32)record_index * 40;
    const u8 *record_base = CONTENT_RECORDS;

    return record_base[record_offset + 33] != 0;
}
