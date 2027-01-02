/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801BD68.c
 * Original SHA-256: ea8651a6be7574f824f187b4e83d5f0673e0bc51c571184ae796eccef0a8f86c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801BD68 MoveCameraFromInFrames */
#include "map/map.h"

u16 MoveCameraFromInFrames(s16 from_x, s16 from_y, u16 x, u16 y, u16 frames)
{
    SetCamera(from_x, from_y);
    return MoveCameraInFrames((s16)x, (s16)y, frames);
}
