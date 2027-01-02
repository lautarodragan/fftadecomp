/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0813FAA0.c
 * Original SHA-256: d2f2deb7338fa68716036298c45cd057778a275ecf6ddb278fda5626da23f3d8
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/control_flags.h"

typedef struct {
    u8 unknown_00[0x14];
    u16 *tile_map;
} Display0813FAA0;

extern Display0813FAA0 gBackground2;
extern u8 data_06004C20[];
extern void ClearPaletteColor(u16);
extern void FillTile(void *, u16);
extern void FillOpeningMap(void *, u16, u16);
extern void ClearOpeningMapRectangle(u16 *, u8, u8, u8, u8);

/* Complete target [0x0813FAA0, 0x0813FB0C): 108 bytes.
 */
void FrameOpeningPicture(void)
{
    ClearPaletteColor(254);
    FillTile(data_06004C20, 14);
    gDisplayRegisters.bg2hofs = 0;
    gDisplayRegisters.bg2vofs = gDisplayRegisters.bg2hofs;
    FillOpeningMap(gBackground2.tile_map, 609, 15);
    ClearOpeningMapRectangle(gBackground2.tile_map, 8, 5, 14, 11);
    gDisplayRegisters.display |= 0x400;
    gDisplayRegisters.winin_lo |= 4;
}
