/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801BD2C.c
 * Original SHA-256: 6882fa99daf4074f185ea4a669d7abcb65b18dfbef0e5d32fc4c239a81ad9248
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801BD2C MoveCameraFromAtSpeed */
#include "map/map.h"

u16 MoveCameraFromAtSpeed(s16 from_x, s16 from_y, u16 x, u16 y, u16 speed)
{
    SetCamera(from_x, from_y);
    return MoveCameraAtSpeed((s16)x, (s16)y, speed);
}
