/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801DC18.c
 * Original SHA-256: 0ccadffa63ac913ec33a53335a3ede5ee75fa216eeb03f99f69922c3a22f2cc0
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
/* 0x0801DC18 GetBackdrop */
#include "map/map.h"

u16 GetBackdrop(void)
{
    return gMapGrid.backdrop.number;
}
