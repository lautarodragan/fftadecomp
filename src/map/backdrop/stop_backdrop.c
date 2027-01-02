/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801DB78.c
 * Original SHA-256: 3ed1200817a8fbef9e9cefd1e6f53fe7de62d916a4c5b995f1f23b1d57e998eb
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
/* 0x0801DB78 StopBackdrop */
#include "map/map.h"

extern void StopHBlankDma(u8 channel);

void StopBackdrop(void)
{
    if (gMapGrid.backdrop.number != 0xFF) {
        StopHBlankDma(2);
        gMapGrid.backdrop.running = 0;
    }
}
