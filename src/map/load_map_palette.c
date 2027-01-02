#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/0801A320.c; original SHA256 0f341b40f4f4b26a6abf3224bb070a6f1a27691f88d3d5756b78751802de3592; original notices retained; no additional license grant. */

// Complete [0x0801A320, 0x0801A42C): 268 bytes, 134 instructions.

struct PackedRecord0801A320 {
    u8 unknown_00[0xC];
    u32 palette;
    u8 unknown_10[0x46];
    u8 palette_index;
    u8 unknown_57;
} __attribute__((packed));

struct CompressedHeader0801A320 {
    u8 type;
    u32 size : 24;
    u8 data[0];
} __attribute__((packed));

extern u16 gMapGrid;
extern u16 gPaletteBuffer[];
extern const struct PackedRecord0801A320 gMapResources[];
extern void (*const gCopyBytes)(void *destination, const void *source, u32 length);
extern const u16 data_08427A04[];
extern const u16 data_0842CC80[];
extern void GetMapPaletteRange(u8 *first, u8 *second);
extern u32 GetMapPaletteSet(void);
extern void CpuSet(const void *source, void *destination, u32 control);
extern void LZ77UnCompWram(const void *source, void *destination);
extern void DecompressLz(void *destination, const void *source);

void LoadMapPalette(void)
{
    if (gMapGrid == 0xFF) {
        u8 first;
        u8 count;
        u16 zero;

        GetMapPaletteRange(&first, &count);
        zero = 0;
        CpuSet(&zero, gPaletteBuffer, 0x01000000 | (count << 4));
    } else {
        u16 saved = gPaletteBuffer[0];
        u8 first;
        u8 count;
        u8 *destination;
        u8 mode;

        GetMapPaletteRange(&first, &count);
        destination = (u8 *)gPaletteBuffer + first * 32;
        mode = GetMapPaletteSet();
        if (mode == 0) {
            const struct CompressedHeader0801A320 *header =
                (const void *)((const u8 *)gMapResources
                               + gMapResources[gMapGrid].palette);
            const u8 *data = header->data;

            if (header->type == 0x10)
                LZ77UnCompWram(header, destination);
            else
                gCopyBytes(destination, data, header->size);
        } else {
            u8 index = gMapResources[gMapGrid].palette_index;

            if (mode == 1)
                DecompressLz(destination,
                              (const u8 *)data_08427A04 + data_08427A04[index]);
            else
                DecompressLz(destination,
                              (const u8 *)data_0842CC80 + data_0842CC80[index]);
        }
        gPaletteBuffer[0] = saved;
    }
}
