/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801DC5C.c
 * Original SHA-256: b3c9284e8065b50901a2db258422f4ae9b34c633bf759bfd47c2ee674098912b
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801DC5C GetBackdropColors */
#include "map/map.h"

u16 *GetBackdropColors(void)
{
    if (gMapGrid.backdrop.number == 0xFF)
        return 0;
    return gBackdropColors;
}
