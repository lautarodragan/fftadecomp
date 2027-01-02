/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/08137B20.c
 * Original SHA-256: 648b682f44085aa04720f570159783499bc20bd8e5caf98b7ce52549ee0658be
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 unknown_00[8];
    u16 *large_second;
    u16 *large_first;
    u16 *small_second;
    u16 *small_first;
    u8 buffer[1];
} ResourceState;

extern u8 gLoadScreenOrigin;
extern ResourceState *gSaveScreen;
extern void CpuSet(const void *source, void *destination, u32 control);

void SetSaveScreenWork(ResourceState *resource, u8 mode)
{
    u16 zero;

    gLoadScreenOrigin = mode;
    gSaveScreen = resource;
    {
        u16 *source = &zero;

        *source = 0;
        CpuSet(source, resource, 0x01001170);
    }
}
