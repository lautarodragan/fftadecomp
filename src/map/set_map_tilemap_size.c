/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801E098.c
 * Original SHA-256: d9c40bab4bd5d3496995185077a85a62e6b60b130ced3393afb26a2b4a1a7fcc
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[4];
    u8 field_04;
    u8 unknown_05;
    u16 field_06;
    u16 field_08;
    u16 field_0A;
    u16 field_0C;
    u16 field_0E;
} State0801E098;

extern State0801E098 gMapView;
extern u16 gTilemapWidths[];
extern u16 gTilemapHeights[];
extern u16 gTilemapBytes[];

/* Target 0801E098..0801E0DC: 68 bytes.
 */
void SetMapTilemapSize(u8 index)
{
    gMapView.field_04 = index;
    gMapView.field_08 = gTilemapWidths[index];
    gMapView.field_0A = gTilemapHeights[index];
    gMapView.field_06 = gTilemapBytes[index];
    gMapView.field_0C = (gMapView.field_08 - 240) >> 1;
    gMapView.field_0E = (gMapView.field_0A - 160) >> 1;
}
