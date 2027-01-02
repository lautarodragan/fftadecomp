#ifndef FFTA_NUMBER_TEXT_H
#define FFTA_NUMBER_TEXT_H
#include "ffta/unsigned_types.h"
/* Number truncates to U16, field width to U8 (zero becomes one).
 * Returns bytes written including NUL; shorter widths keep leading digits. */
u16 WriteZeroPaddedNumber(void *destination, u32 number,
    u32 field_width);
/* These callback returns are U32 zero, not byte lengths. */
u32 WriteClanSkillLevel(u8 *destination, u8 index);
u32 WriteClanPoints(u8 *destination);
#endif
