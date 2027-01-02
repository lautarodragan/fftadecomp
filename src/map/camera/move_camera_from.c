/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801BCF8.c
 * Original SHA-256: 7e33975f1933ce650db73e6631a6cdc81c42b5ed4b157f77a77045d6c1ecdad2
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801BCF8 MoveCameraFrom */
#include "map/map.h"

u16 MoveCameraFrom(s16 from_x, s16 from_y, u16 x, u16 y)
{
    SetCamera(from_x, from_y);
    return MoveCamera((s16)x, (s16)y);
}
