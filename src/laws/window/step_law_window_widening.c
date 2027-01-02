#include "abi/upstream/shubshub/headers-abf21d825bd8/control_flags.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0802E68C.c; SHA256 5caab2cda5ca66af93323c67f222927288bd7de191b332af65a14adfdbbfa4d8; original notices retained. */

typedef struct {
    u16 x;
    u16 y;
    u8 unknown_04[4];
    u8 height;
    u8 unknown_09[2];
    u8 step;
    u8 unknown_0C[0x49C - 0x0C];
    u16 rows[8][52];
} BorderState;

typedef struct {
    u8 unknown_00[0x14];
    u16 *map;
} BorderMap;

struct ExtendedRequestNode;

extern BorderState *gLawWindow;
extern const u16 data_083C4AA8[];
extern BorderMap data_03000990;
extern BorderMap data_030008B0;
extern void ClearAddedLawRecommendation(void);
extern void func_0802A2C0(u8 x, u8 y, u8 width, u8 height);
extern u16 GetTilemapIndex(u8 x, u8 y, u8 width);
extern void *NextLawWindowTransfer(void);
extern void func_08000BAC(struct ExtendedRequestNode *entry, u32 source,
                          u32 destination, u16 width, u16 height,
                          u16 source_stride, u16 destination_stride);

static inline void copy_four_tiles(u16 *destination, const u16 *source)
{
    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
    destination[3] = source[3];
}

/* 0802E68C..0802E890: 516 bytes, 231 instructions. */
u8 StepLawWindowWidening(void)
{
    u16 column;
    const u16 *source;
    u16 *destination;
    s32 i;
    u16 index;

    if (gLawWindow->step == 6) {
        ClearAddedLawRecommendation();
        func_0802A2C0(0, 0, 0, 0);
        g_control_flags_03000940.bldcnt_lo = (g_control_flags_03000940.bldcnt_hi = 0);
    }
    column = 24 - gLawWindow->step * 2;
    source = data_083C4AA8 + column;
    destination = data_03000990.map +
        GetTilemapIndex(gLawWindow->x + column, gLawWindow->y, 32);
    copy_four_tiles(destination, source);

    source += 26;
    destination = data_03000990.map +
        GetTilemapIndex(gLawWindow->x + column, gLawWindow->y + 1, 32);
    if (gLawWindow->step == 6)
        destination[-1] = source[-1];
    copy_four_tiles(destination, source);

    source += 26;
    destination = data_03000990.map +
        GetTilemapIndex(gLawWindow->x + column,
                      gLawWindow->height * 2 + gLawWindow->y + 2, 32);
    copy_four_tiles(destination, source);

    source += 26;
    for (i = 0; i < gLawWindow->height; i++) {
        index = GetTilemapIndex(gLawWindow->x + column,
                             gLawWindow->y + (i * 2 + 2), 32);
        destination = data_03000990.map + index;
        copy_four_tiles(destination, source);
        destination[32] = source[26];
        destination[33] = source[27];
        destination[34] = source[28];
        destination[35] = source[29];
    }

    gLawWindow->step--;
    if (gLawWindow->step == 0) {
        for (i = 0; i < gLawWindow->height; i++) {
            source = gLawWindow->rows[i];
            destination = data_030008B0.map +
                GetTilemapIndex(gLawWindow->x + 1, i * 2 + gLawWindow->y + 2, 32);
            func_08000BAC(NextLawWindowTransfer(), (u32)source, (u32)destination, 26, 2, 52, 64);
        }
    }
    return gLawWindow->step == 0;
}
