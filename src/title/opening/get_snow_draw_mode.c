/* 0x0813EF30 GetSnowDrawMode */
#include "ffta/types.h"

u8 GetSnowDrawMode(const u8 *record)
{
    return record[10];
}
