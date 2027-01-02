#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0801DB98.c; SHA256 c18afe726519d86ce7ed27371c8e58f792db248cf762b736a4620753f630708f; upstream contributors; original notices retained; no additional license grant inferred. */

typedef struct __attribute__((packed)) {
    u8 unknown_00[0x50];
    u32 resource_offset;
    u8 normal;
    u8 alternate;
    u8 unknown_56[2];
} ResourceRecord;

typedef struct {
    u16 selected;
} ResourceSelection;

extern ResourceSelection gMapGrid;
extern const ResourceRecord gMapResources[];
extern u8 GetMapPaletteSet(void);

/* Complete [0x0801DB98, 0x0801DC04): 108 bytes, 47 instructions. */
u8 GetMapBackdrop(s16 index)
{
    u8 result;

    if (index == -1)
        index = gMapGrid.selected;
    result = 0xFF;
    if (index != 0xFF) {
        u8 use_alternate = 0;

        if (GetMapPaletteSet() != 0)
            use_alternate = gMapResources[index].alternate != 0xFF;
        if (use_alternate == 0)
            result = gMapResources[index].normal;
        else
            result = gMapResources[index].alternate;
    }
    return result;
}
