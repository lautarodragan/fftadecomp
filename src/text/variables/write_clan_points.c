/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/080193CC.c
 * Original SHA-256: 12647408fabcab3716087d3969f6f42ca7d036492c862003ddfd5a56611e02e6
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x080193CC WriteClanPoints */
#include "text/text_variables.h"

typedef struct {
    u8 unknown_00;
    u8 points;
} ClanPoints;

extern ClanPoints gClanPoints __asm__("data_020021B4");

u32 WriteClanPoints(u8 *output)
{
    ClanPoints *clan = &gClanPoints;
    u8 *cursor = output;

    if (clan->points < 10)
        cursor += WriteTextSpace(cursor, DIGIT_WIDTH);
    WriteNumber(cursor, clan->points);
    return 0;
}
