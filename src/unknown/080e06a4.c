/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: c803ae6c4b19755e65d4b2e8202e99b71973da43
 * Original file: src/080E06A4.c
 * Original SHA-256: d5d4940ff1d4d6d3d247317cbc86ce14d5f7d29d1756dc3795fd3b694448a14c
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
/* 0x080E06A4 - 138 bytes
 */
#include "ffta.h"

void *AllocateForAnimation(u32 size);
void FreeForAnimation(void *object);
void SolveFixedSpline(s32 count, const signed long long *coordinates,
                  const signed long long *values, signed long long *result,
                  signed long long *workspace);
signed long long EvaluateFixedSpline(signed long long coordinate, s32 count,
                             const signed long long *coordinates,
                             const signed long long *values,
                             const signed long long *coefficients);

void func_080E06A4(u16 knots, const signed long long *coordinates,
                  const signed long long *values, s16 *output, u16 samples)
{
    u16 buffer_bytes;
    signed long long *coefficients;
    u16 index;
    u32 workspace_bytes;

    buffer_bytes = knots * sizeof(signed long long);
    workspace_bytes = 2 * buffer_bytes;
    coefficients = AllocateForAnimation(buffer_bytes + workspace_bytes);
    SolveFixedSpline(knots, coordinates, values, coefficients,
                  (signed long long *)((u8 *)coefficients + buffer_bytes));
    index = 0;
    do {
        output[index] = EvaluateFixedSpline((signed long long)index << 16, knots,
                                    coordinates, values, coefficients) >> 16;
        index++;
    } while (index < samples);
    FreeForAnimation(coefficients);
}
