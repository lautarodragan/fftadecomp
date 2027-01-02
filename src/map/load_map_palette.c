/* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/0801A320.c; original SHA256 0f341b40f4f4b26a6abf3224bb070a6f1a27691f88d3d5756b78751802de3592; original notices retained; no additional license grant. */
/* 0x0801A320 LoadMapPalette */
#include "map/map.h"
#include "map/map_resource.h"

extern u16 gPaletteBuffer[];
extern const u16 gPaletteSet1[] __asm__("data_08427A04");
extern const u16 gPaletteSet2[] __asm__("data_0842CC80");
extern void CpuSet(const void *source, void *destination, u32 control);
extern void LZ77UnCompWram(const void *source, void *destination);
extern void DecompressLz(void *destination, const void *source);

struct PaletteHeader {
    u8 format;              /* 0x10: LZ77 */
    u32 bytes : 24;
    u8 colors[0];
} __attribute__((packed));

enum { PALETTE_LZ77 = 0x10 };

extern void (*const gCopyBytes)(void *destination, const void *source, u32 size);
extern void GetMapPaletteRange(u8 *first, u8 *count);
extern u8 GetMapPaletteSet(void);

void LoadMapPalette(void)
{
    if (gMapGrid.map == MAP_NONE) {
        u8 first;
        u8 count;
        u16 zero;

        GetMapPaletteRange(&first, &count);
        zero = 0;
        CpuSet(&zero, gPaletteBuffer, 0x01000000 | (count << 4));
    } else {
        u16 backdrop = gPaletteBuffer[0];
        u8 first;
        u8 count;
        u8 *destination;
        u8 set;

        GetMapPaletteRange(&first, &count);
        destination = (u8 *)gPaletteBuffer + first * 32;
        set = GetMapPaletteSet();
        if (set == 0) {
            const struct PaletteHeader *header = (const void *)
                ((const u8 *)gMapResources + gMapResources[gMapGrid.map].palette);
            const u8 *colors = header->colors;

            if (header->format == PALETTE_LZ77)
                LZ77UnCompWram(header, destination);
            else
                gCopyBytes(destination, colors, header->bytes);
        } else {
            u8 number = gMapResources[gMapGrid.map].other_palette;

            if (set == 1)
                DecompressLz(destination, (const u8 *)gPaletteSet1 + gPaletteSet1[number]);
            else
                DecompressLz(destination, (const u8 *)gPaletteSet2 + gPaletteSet2[number]);
        }
        gPaletteBuffer[0] = backdrop;
    }
}
