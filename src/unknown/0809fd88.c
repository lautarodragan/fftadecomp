/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/0809FD88.c
 * Original SHA-256: fb539735d3f21161b5336748435484d9fc8d988ef082ed48c820bc79f76501a6
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    s16 x;
    s16 y;
} Point0809FD88;

/* Target [0809FD88, 0809FDC0).
 */
s32 func_0809FD88(const Point0809FD88 *first,
                   const Point0809FD88 *second, s32 divisor)
{
    s32 delta_x = first->x - second->x;
    s32 delta_y;

    if (delta_x < 0)
        delta_x = -delta_x;
    delta_y = first->y - second->y;
    if (delta_y < 0)
        delta_y = -delta_y;
    if (delta_x >= delta_y)
        delta_y = delta_x;
    return delta_y / divisor;
}
