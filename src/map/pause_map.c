/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801AE58.c
 * Original SHA-256: 2d119be8cfbac9fd5b0e7c7c1d86dc222aa239e3ef5c53ca299edb54d302bb26
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801AE58 PauseMap */
#include "map/map.h"

void PauseMap(u8 paused)
{
    if (paused)
        gMapView.flags |= MAP_PAUSED;
    else
        gMapView.flags &= 0xFFFF & ~MAP_PAUSED;
}
