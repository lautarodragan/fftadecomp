/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801DC04.c
 * Original SHA-256: 415e41f13536990c093774b3ecb79e568183731412ed97f2f9a24bebd8bb121e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
/* 0x0801DC04 ReloadBackdrop */
#include "map/map.h"

extern void ChangeBackdrop(u16 number);

void ReloadBackdrop(void)
{
    MapGrid *grid = &gMapGrid;

    ChangeBackdrop(grid->backdrop.number);
}
