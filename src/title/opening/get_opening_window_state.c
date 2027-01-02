/* 0x0813EC60 GetOpeningWindowState */
#include "ffta/types.h"

u8 GetOpeningWindowState(const u8 *record)
{
    return record[0];
}
