/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0813BCF0.c
 * Original SHA-256: 6097eb1c6c31d8c0cf277c51f8b35238801243b45094708c0b009e8ea85ad24f
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 unknown_00[0x1C];
} Transfer0813BCF0;

typedef struct {
    u16 timer;
    u8 image[0x800];
    u16 unknown_802;
    Transfer0813BCF0 transfer;
} State0813BCF0;

typedef struct {
    u8 unknown_00[0x14];
    void *destination;
} Display0813BCF0;

typedef void (*BufferInitializer0813BCF0)(void *, u32);

extern u8 gLoadScreenOrigin;
extern State0813BCF0 *data_0200F3B4;
extern Display0813BCF0 gBackground0;
extern BufferInitializer0813BCF0 gClearBytes[];

extern void InitializeTitleHeap(void);
extern void *AllocateTitleMemory(u32 bytes);
extern void FreeTitleMemory(u8 *object);
extern void DisposeTitleHeap(void);
extern void InitializeLogoDisplay(void);
extern void LoadLogoGraphics(void);
extern void QueueDmaCopy16(void *transfer, const void *source,
                          void *destination, u32 bytes);
extern void FadePaletteToBlack(u32 first, u32 second, u32 duration);
extern void SetGameMode(u32 scene);

void UpdateLogoScreen(void *context, u8 *phase)
{
    switch (*phase) {
    case 0:
        gLoadScreenOrigin = 0;
        InitializeTitleHeap();
        data_0200F3B4 = AllocateTitleMemory(sizeof(State0813BCF0));
        gClearBytes[0](data_0200F3B4, sizeof(State0813BCF0));
        InitializeLogoDisplay();
        LoadLogoGraphics();
        *phase = 1;
        break;
    case 1:
        ++data_0200F3B4->timer;
        if (data_0200F3B4->timer == 20) {
            QueueDmaCopy16(&data_0200F3B4->transfer, data_0200F3B4->image,
                          gBackground0.destination, 0x400);
        } else if (data_0200F3B4->timer == 200) {
            FadePaletteToBlack(0, 0x100, 30);
            data_0200F3B4->timer = 0;
            *phase = 2;
        }
        break;
    case 2:
        if (++data_0200F3B4->timer > 30)
            *phase = 0xFF;
        break;
    case 0xFF:
        FreeTitleMemory((u8 *)data_0200F3B4);
        DisposeTitleHeap();
        SetGameMode(9);
        break;
    }
}
