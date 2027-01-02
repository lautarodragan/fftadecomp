/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0802E520.c
 * Original SHA-256: 8129a73e9798de30efde605797233bb4a0582862d5babb96bc07af30bb5552c6
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 x;
    u8 unknown_01;
    u8 y;
    u8 unknown_03[5];
    u8 height;
    u8 unknown_09[0x465 - 9];
    u8 initial;
    u8 progress;
    u8 unknown_467[0x7DC - 0x467];
    u16 tiles[26];
} BorderState;

typedef struct {
    u8 unknown_00[0x14];
    u16 *map;
} BorderMap;

extern BorderState *gLawWindow;
extern BorderMap data_03000990;
extern BorderMap data_030008B0;

void *NextLawWindowTransfer(void);
u16 GetTilemapIndex(u8 x, u8 y, u8 width);
void func_08000A98(void *request, const void *source, void *destination,
                   u16 count);
void func_08000BAC(void *request, const void *source, void *destination,
                   u16 width, u16 height, u16 source_stride,
                   u16 destination_stride);

/* Complete target: [0x0802E520, 0x0802E68C), 364 bytes. */
u32 StepLawWindowClosing(void)
{
    if (gLawWindow->progress != 0) {
        u8 y = gLawWindow->y + 2;
        const u16 *source = gLawWindow->tiles;
        u16 *destination;

        destination = data_03000990.map +
            GetTilemapIndex(gLawWindow->x,
                          y + gLawWindow->height * 2, 32);
        if (gLawWindow->progress == gLawWindow->initial)
            func_08000A98(NextLawWindowTransfer(), source, destination, 26);

        destination = data_03000990.map +
            GetTilemapIndex(gLawWindow->x,
                          y + (gLawWindow->progress - 1) * 2, 32);
        func_08000BAC(NextLawWindowTransfer(), source, destination, 26, 2, 52, 64);

        destination = data_030008B0.map +
            GetTilemapIndex(gLawWindow->x + 1,
                          y + (gLawWindow->progress - 1) * 2, 32);
        func_08000BAC(NextLawWindowTransfer(), source, destination, 26, 2, 52, 64);
    }

    gLawWindow->progress--;
    if (gLawWindow->progress == 0) {
        void *request = NextLawWindowTransfer();
        u16 *destination = data_03000990.map +
            GetTilemapIndex(gLawWindow->x, gLawWindow->y, 32);

        func_08000BAC(request, gLawWindow->tiles,
                       destination, 26, 2, 52, 64);
    }
    return gLawWindow->progress == 0;
}
