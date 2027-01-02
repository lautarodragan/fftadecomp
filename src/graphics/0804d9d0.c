#include "abi/upstream/shubshub/ffta.h"

typedef struct DisplayLayerRecord {
    u32 binding0;
    u32 binding4;
    u32 binding8;
    u8 width;
    u8 height;
    u8 unknown_14[2];
    u32 source;
    u32 destination;
} DisplayLayerRecord;

/* Four byte-wide members of the IRQ-consumed LCD shadow at +0x4A.
 * Full-width bitfields preserve the native read before every byte store.
 * The retained ASM also accesses BLDY high as a bitfield; do not globally
 * change the upstream control_flags.h declaration from this local evidence. */
typedef struct DisplayShadowPrefix {
    u16 display;
    u8 unaccessed_registers[0x48];
    volatile u8 alpha_low : 8;
    volatile u8 alpha_high : 8;
    volatile u8 brightness_low : 8;
    volatile u8 brightness_high : 8;
} DisplayShadowPrefix;

typedef void (*BufferCopier)(void *destination, const void *source, u32 size);

extern void SetUpBackground(u8 layer, u8 format, u8 mode, u16 x, u16 y,
                                  u32 source, u32 destination);
extern void CpuSet(const void *source, void *destination, u32 control);
extern void *func_0804CA8C(void);
extern void QueueDmaFill16(void *request, u16 source,
                                  u32 destination, u16 count);
extern const u8 *func_080CBA3C(u8 index);
extern const u8 *CoreFrontier_000CBA84(u8 index);
extern void DarkenColors(const u16 *source, u16 *destination,
                          u16 count, u8 amount);
extern BufferCopier gCopyBytes[];
extern u8 data_03000942[];
extern u16 gPaletteBuffer[];
extern DisplayLayerRecord gBackground0;
extern DisplayLayerRecord gBackground1;
extern DisplayLayerRecord gBackground2;
extern DisplayLayerRecord gBackground3;
extern const u8 data_0841B280[];
extern const u8 data_0841BD60[];
extern const u8 data_0841A780[];
/* Native root02000000 + field offset2FC2, unrelated bytes not accessed. */
typedef struct __attribute__((packed)) SceneStatePrefix {
    u8 unaccessed_state[0x2FC2];
    u8 mode : 2;
    u8 remaining : 6;
} SceneStatePrefix;
extern const SceneStatePrefix data_02000000;

void CoreRegion_0004D9D0(void)
{
    u8 *register_base;
    DisplayShadowPrefix *control;
    DisplayLayerRecord *layer0;
    DisplayLayerRecord *layer1;
    DisplayLayerRecord *layer2;
    DisplayLayerRecord *layer3;
    /* SDK CpuFill16 source objects, with distinct native SP12/14/16/18 slots. */
    volatile u16 fill_pattern;
    volatile u16 zero0;
    volatile u16 zero1;
    volatile u16 zero2;
    void *request;
    const u8 *palette;

    SetUpBackground(0, 2, 1, 0, 0, 0x06000000,
                          0x06005000);
    SetUpBackground(1, 2, 2, 0, 0, 0x06008000,
                          0x06006000);
    SetUpBackground(2, 0, 0, 0, 0, 0x06008000,
                          0x06007000);
    SetUpBackground(3, 0, 0, 0, 0, 0x06008000,
                          0x06007800);

    layer0 = &gBackground0;
    register_base = data_03000942;
    layer0->binding0 = (u32)(register_base + 0);
    layer0->binding4 = (u32)(register_base + 8);
    layer0->binding8 = (u32)(register_base + 10);
    layer1 = &gBackground1;
    layer1->binding0 = (u32)(register_base + 2);
    layer1->binding4 = (u32)(register_base + 12);
    layer1->binding8 = (u32)(register_base + 14);
    layer2 = &gBackground2;
    layer2->binding0 = (u32)(register_base + 4);
    layer2->binding4 = (u32)(register_base + 16);
    layer2->binding8 = (u32)(register_base + 18);
    layer3 = &gBackground3;
    layer3->binding0 = (u32)(register_base + 6);
    layer3->binding4 = (u32)(register_base + 20);
    layer3->binding8 = (u32)(register_base + 22);

    control = (DisplayShadowPrefix *)(register_base - 2);
    control->alpha_high = 0;
    control->alpha_low = control->alpha_high;
    control->brightness_high = 0;
    control->brightness_low = control->brightness_high;
    control->display = 0x0840;

    fill_pattern = 0x1111;
    CpuSet((const void *)&fill_pattern,
               (void *)(layer3->source + 0x7FE0), 0x01000010);
    request = func_0804CA8C();
    QueueDmaFill16(request, 0xC3FF, layer3->destination,
                          (u32)layer3->width * (u32)layer3->height);

    zero0 = 0;
    CpuSet((const void *)&zero0, (void *)layer0->destination,
               0x01000000 | ((u32)layer0->width * (u32)layer0->height));
    zero1 = 0;
    CpuSet((const void *)&zero1, (void *)layer1->destination,
               0x01000000 | ((u32)layer1->width * (u32)layer1->height));
    zero2 = 0;
    CpuSet((const void *)&zero2, (void *)layer2->destination,
               0x01000000 | ((u32)layer2->width * (u32)layer2->height));

    gCopyBytes[0](gPaletteBuffer + 256, func_080CBA3C(0), 512);
    gCopyBytes[0](gPaletteBuffer, CoreFrontier_000CBA84(0), 512);

    switch (data_02000000.mode) {
    case 2:
        palette = data_0841B280;
        break;
    case 1:
        palette = data_0841BD60;
        break;
    case 0:
    default:
        palette = data_0841A780;
        break;
    }

    gCopyBytes[0](gPaletteBuffer, palette, 160);
    gPaletteBuffer[0] = 0;
    DarkenColors(gPaletteBuffer + 208,
                  gPaletteBuffer + 96, 48, 6);
}
