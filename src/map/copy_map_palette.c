/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0801A42C.c; SHA256 a426d6f13e91c1b12f4bbb91a506620f410c2594b2609fca6f40daa2ebcefaab; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */
/* 0x0801A42C CopyMapPalette */
#include "game/state.h"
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

static inline u8 GetPaletteSet(void)
{
    u8 option = gGame.settings.color_mode;

    if (gGame.settings.color_mode == 2)
        return 1;
    if (gGame.settings.color_mode == 1)
        return 2;
    return 0;
}

/* map: from 0, -1: the selected one. */
void CopyMapPalette(s16 map, void *destination)
{
    u8 set;

    if (map == -1)
        map = gMapGrid.map;
    set = GetPaletteSet();
    if (set == 0) {
        const struct PaletteHeader *header = (const struct PaletteHeader *)
            ((const u8 *)gMapResources + gMapResources[map].palette);
        const void *colors = header + 1;

        if (header->format == PALETTE_LZ77)
            LZ77UnCompWram(header, destination);
        else
            CpuSet(colors, destination, (header->bytes >> 1) & 0x1FFFFF);
    } else {
        u8 number = gMapResources[map].other_palette;

        if (set == 1)
            DecompressLz(destination, (const u8 *)gPaletteSet1 + gPaletteSet1[number]);
        else
            DecompressLz(destination, (const u8 *)gPaletteSet2 + gPaletteSet2[number]);
    }
}
