/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08138A3C.c
 * Original SHA-256: 1a75ab7c1659c0b725f2f660c7d55baa1f55719cdc30e87000b90362d10f3279
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0x10];
    const void *second;
    const void *first;
} Sources08138A3C;

typedef struct {
    u8 unknown_00[0x14];
    u16 *tiles;
} Buffers08138A3C;

typedef struct {
    u8 unknown_00[0x0e];
    u16 tile;
    u8 unknown_10[8];
    u16 *first_plane;
    u16 *second_plane;
    u8 unknown_20[8];
    u8 stride;
    u8 height;
    u8 unknown_2a[10];
    u8 x;
    u8 y;
    u8 unknown_36[22];
} Window08138A3C;

extern Sources08138A3C *data_030027D8;
extern Buffers08138A3C data_03002740;
extern Window08138A3C data_030009E0[];
extern u8 data_02003CB0[];
extern u8 data_0600CD20[];

void *func_0808A268(s32 index, u8 kind, const void *first,
    const void *second, u16 *first_tiles, u16 *second_tiles,
    void *third, void *fourth, u8 left, u8 top, u8 width, u8 height,
    u8 x, u8 y, u8 first_width, u8 first_height, u8 second_width,
    u8 second_height);
void func_0814186C(const void *source, void *destination, u32 control);
void DrawWindowBorder(u16 *tiles, u8 width, u8 height, u16 flags,
                   u8 stride, u16 tile, u8 palette);
void FillWindow(u16 *tiles, u8 width, u8 height, u16 flags,
                   u8 stride, u16 tile, u8 palette);
u16 *func_0808B8E4(u32 index, u32 plane, s32 x, s32 y);
u32 LoadWindowLabelTiles(u8 *buffer, u16 tile, u8 variant);
void func_08035678(u16 value, u16 *destination, u32 count, u16 step);

void func_08138A3C(void)
{
    u8 *buffer = data_02003CB0;
    u16 zero;
    u16 *destination;
    u32 count;

    func_0808A268(5, 12, data_030027D8->first, data_030027D8->second,
                  data_03002740.tiles, data_03002740.tiles + 182, 0, 0,
                  16, 5, 13, 14, 16, 5, 13, 14, 13, 14);
    data_030009E0[5].x = 16;
    data_030009E0[5].y = 5;
    data_030009E0[5].tile = 617;
    zero = 0;
    func_0814186C(&zero, data_0600CD20, 0x01000600);
    DrawWindowBorder(data_030009E0[5].second_plane,
                  data_030009E0[5].stride, data_030009E0[5].height,
                  0xc0, data_030009E0[5].stride, 5, 12);
    FillWindow(data_030009E0[5].first_plane, 13, 14,
                  0xc0, 13, 1, 12);
    {
        u16 value = 0xc044;
        destination = func_0808B8E4(5, 1, 1, 1);
        count = LoadWindowLabelTiles(buffer, 0x44, 0x20);
        func_08035678(value, destination, count, 1);
    }
}
