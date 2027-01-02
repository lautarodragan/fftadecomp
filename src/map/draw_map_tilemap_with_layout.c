/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: Parked/0801B5D4/0801B5D4.c
 * Original SHA-256: 4b757486ec1b29dd4cfd50fb6f0b5db0999426fe75065f739a901d5e393ca288
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

// 0x0801B5D4..0x0801B630: 92 bytes, 46 instructions.

struct Request0801B5D4 {
    u8 unknown_00;
    u8 unknown_01;
    u8 unknown_02;
    u8 unknown_03;
    u16 unknown_04;
    u16 unknown_06;
    u16 unknown_08;
    u16 unknown_0A;
    u16 unknown_0C;
    u16 unknown_0E;
    void *first;
    void *second;
};

struct State0801B5D4 {
    u8 unknown_00;
    u8 unknown_01;
    u8 unknown_02[2];
    u8 unknown_04;
    u8 unknown_05;
    u16 unknown_06;
    u16 unknown_08;
    u16 unknown_0A;
    u8 unknown_0C[0x12];
    u16 unknown_1E;
    u8 unknown_20[8];
    u16 unknown_28;
    u16 unknown_2A;
    u8 unknown_2C[4];
};

extern struct State0801B5D4 gMapView;
extern void *GetMapTilemap(u8 selector);
extern void DrawMapTilemapByDma(struct State0801B5D4 *state, void *first, void *second,
                          void *buffer, void *secondary_buffer, u8 enabled);

void DrawMapTilemapWithLayout(const struct Request0801B5D4 *request)
{
    struct State0801B5D4 state;
    void *buffer;

    state.unknown_04 = request->unknown_02;
    state.unknown_06 = request->unknown_08;
    state.unknown_08 = request->unknown_0A;
    state.unknown_0A = request->unknown_0C;
    state.unknown_00 = request->unknown_00;
    state.unknown_01 = request->unknown_01;
    state.unknown_28 = request->unknown_04;
    state.unknown_2A = request->unknown_06;
    state.unknown_1E = gMapView.unknown_1E;
    buffer = GetMapTilemap(0);
    DrawMapTilemapByDma(&state, request->first, request->second,
                  buffer, GetMapTilemap(1), 1);
}
