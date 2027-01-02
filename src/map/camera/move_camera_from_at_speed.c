/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801BD2C.c
 * Original SHA-256: 6882fa99daf4074f185ea4a669d7abcb65b18dfbef0e5d32fc4c239a81ad9248
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0x0801BD2C..0x0801BD68: 60 bytes. */
extern void SetCamera(s16 x, s16 y);
extern u16 MoveCameraAtSpeed(s16 x, s16 y, u16 speed);

u16 MoveCameraFromAtSpeed(s16 x, s16 y, u16 target_x, u16 target_y, u16 speed)
{
    SetCamera(x, y);
    return MoveCameraAtSpeed((s16)target_x, (s16)target_y, speed);
}
