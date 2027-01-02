#define RESOURCE_ENTRY_OFFSET_MASK 0x0FFFFFFF

/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801F548.c
 * Original SHA-256: 4477730dbef3dbe774ca899127bffeb00e52849fb0fec4188c92b808cbf0d460
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* 0x0801F548..0x0801F62C: 228 bytes, 103 instructions. */
typedef struct {
    u8 unknown_00[0x168];
    void *transfer;
    u8 unknown_16C[4];
    void *relocation_base;
    u8 unknown_174[12];
    u8 flags;
} ResourceState;

extern ResourceState gMapView;
extern u8 data_02003CB0[];
extern void LZ77UnCompWram(const void *source, void *destination);
extern void *WriteTilemapRuns(const void *source, void *relocation_base, u8 flags,
                         u32 mode, u32 x, u32 y, u32 attributes, u32 size);

u32 ApplyTilemapPatch(const s32 *resource, u16 index)
{
    const s32 *header = resource;
    u16 first_index;
    s32 entry;
    const u8 *source;
    void **relocation_base;

    while (!*header) {
        header++;
    }
    first_index = (*header - 4) >> 2;
    if (gMapView.transfer) {
        return 0;
    }
    gMapView.flags = 0;
    relocation_base = &gMapView.relocation_base;
    entry = resource[first_index];
    *relocation_base = (u8 *)resource + (entry & RESOURCE_ENTRY_OFFSET_MASK);
    if (entry == -1) {
        *relocation_base = 0;
    } else {
        if (entry < 0) {
            gMapView.flags = 1;
        }
        if (resource[first_index] & 0x40000000) {
            gMapView.flags |= 2;
        }
    }
    if (resource[index]) {
        source = (const u8 *)resource + resource[index];
        if (*source) {
            LZ77UnCompWram(source, data_02003CB0);
            source = data_02003CB0;
        } else {
            source += 4;
        }
        gMapView.transfer = (void *)source;
        gMapView.transfer = WriteTilemapRuns(source, gMapView.relocation_base,
                                       gMapView.flags, 0, 0, 0, 0, 0x800);
    }
    return 1;
}
