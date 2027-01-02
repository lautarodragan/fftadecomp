/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801AC78.c
 * Original SHA-256: 1f83ca7c33e71597c5b2250179c18371617d92fa515e528ef1148f5fa8548fb3
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

struct State0801AC78 {
    u8 unknown_00[0x14];
    void *first;
    void *second;
    u8 unknown_1C[0x10];
    u16 flags;
};

extern u16 data_03000E10;
extern u8 data_02009198;
extern u8 gMapTilemaps[];
extern struct State0801AC78 gMapView;
extern void func_08020BA0(u8 enabled);
extern u8 IsMapRedrawRequested(void);
extern void DrawMapTilemapByDma(struct State0801AC78 *state, void *first, void *second,
                          void *buffer, void *secondary_buffer, u32 enabled);
extern u8 IsRangeRedrawRequested(void);
extern void DrawRangeOverlay(void);
extern void ApplyRangeScroll(void);
extern void ApplyCameraScroll(void);
extern void UpdateBackdropInVBlank(void);

/* Complete [0x0801AC78, 0x0801AD1C): 164 bytes, 61 instructions. */
void UpdateMapInVBlank(void)
{
    if (data_03000E10 != 0 || data_02009198 != 0)
        return;
    data_02009198 = 1;
    func_08020BA0(1);
    if (IsMapRedrawRequested()) {
        struct State0801AC78 *state = &gMapView;

        DrawMapTilemapByDma(state, state->first, state->second,
                      gMapTilemaps, gMapTilemaps + 0x2000, 1);
        state->flags |= 0x200;
    } else {
        func_08020BA0(0);
    }
    if (IsRangeRedrawRequested()) {
        DrawRangeOverlay();
        ApplyRangeScroll();
    }
    if (gMapView.flags & 0x200)
        ApplyCameraScroll();
    UpdateBackdropInVBlank();
    data_02009198 = 0;
}
