/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801D2B8.c
 * Original SHA-256: 4e5981e42be8a4a4e03ffd07153e7f8c5ffeb1a70f57f620287986c0c871abe8
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
// Target: complete [0x0801D2B8, 0x0801D494), 476 bytes.
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"
#include "abi/upstream/shubshub/pin-ee15e505/control_flags.h"


typedef struct {
    u8 primaryLayer;
    u8 secondaryLayer;
    u8 primaryMode;
    u8 secondaryMode;
    u8 format;
    u8 unknown_05[0xB];
    void *source;
    void *primaryDestination;
    void *secondaryDestination;
    u8 unknown_1C[8];
    s16 viewportX;
    s16 viewportY;
    s16 originX;
    s16 originY;
} LayerState;

typedef void (*BufferInitializer)(void *destination, u32 size);

typedef struct {
    u8 active;
    u8 mode;
    u8 unknown_02;
    u8 unknown_03;
    u8 primaryLayer;
    u8 secondaryLayer;
    u16 unknown_06;
    u16 unknown_08;
    s16 x;
    s16 y;
    u8 unknown_0E[2];
    void *unknown_10;
    void *unknown_14;
    void *unknown_18;
    void *unknown_1C;
    void *unknown_20;
    void *unknown_24;
    u8 buffer[0x200];
} Secondary;

extern Secondary gRangeOverlay;
extern BufferInitializer const gClearBytes[];
extern u8 HasFrontMapLayer(void);
extern u8 HasBackMapLayer(void);
/* The callee takes the last two as u32.  Here they are addresses. */
extern void SetUpBackground(u8 layer, u8 format, u8 mode, s16 x, s16 y,
                          void *source, void *destination);
extern u16 GetBackgroundDisplayBit(u8 layer);
extern void ClearRangeOverlay(void);
extern void CenterRangeOverlay(void);
extern void *StartPaletteRotation(u16, u16, s16, u16, u16);

void OpenRangeOverlay(u32 a, void *b, void *c, u8 d, u16 e, u8 f)
{
    Secondary *secondary = &gRangeOverlay;
    LayerState *state = (LayerState *)((u8 *)secondary - 0x228);
    u16 width = state->viewportX - state->originX;
    u16 height = state->viewportY - state->originY;
    u16 baseX;
    u16 baseY;

    secondary->x = (state->viewportX & ~7) - 16;
    secondary->y = (state->viewportY & ~7) - 96;
    baseX = state->viewportX - secondary->x;
    baseY = state->viewportY - secondary->y;
    secondary->primaryLayer = state->primaryLayer;
    secondary->secondaryLayer = state->secondaryLayer;

    if (HasFrontMapLayer()) {
        SetUpBackground(3, state->format, state->primaryMode, width,
                      height, state->source, state->primaryDestination);
        SetUpBackground(1, 0, state->primaryMode, baseX, baseY, (void *)a, b);
        gDisplayRegisters.display |= GetBackgroundDisplayBit(3);
        gDisplayRegisters.display &= ~GetBackgroundDisplayBit(state->primaryLayer);
        state->primaryLayer = 3;
    }

    if (HasBackMapLayer()) {
        SetUpBackground(2, state->format, state->secondaryMode, width,
                      height, state->source, state->secondaryDestination);
        SetUpBackground(0, 0, state->secondaryMode, baseX, baseY, (void *)a, c);
        gDisplayRegisters.display |= GetBackgroundDisplayBit(2);
        gDisplayRegisters.display &= ~GetBackgroundDisplayBit(state->secondaryLayer);
        state->secondaryLayer = 2;
    }

    secondary->unknown_02 = f;
    secondary->unknown_03 = d;
    secondary->unknown_14 = (void *)a;
    secondary->unknown_18 = b;
    secondary->unknown_1C = c;
    secondary->unknown_10 = (void *)0x02003CB0;
    secondary->unknown_06 = (a << 18) >> 23;
    secondary->unknown_08 = e;
    secondary->mode = 0;
    gClearBytes[0](secondary->buffer, sizeof(secondary->buffer));
    secondary->active = 1;
    ClearRangeOverlay();
    CenterRangeOverlay();
    secondary->unknown_20 = StartPaletteRotation(0xA2, 7, -1, 8, 0);
    secondary->unknown_24 = StartPaletteRotation(0xA9, 7, -1, 8, 1);
}
