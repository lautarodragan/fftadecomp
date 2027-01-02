



#include "abi/upstream/shubshub/control_flags.h"
#define SHADOW g_control_flags_03000940


typedef void (*ClearCallback)(void *, u32);

struct DmaRegisters {
    const volatile void *source;
    volatile void *destination;
    u32 control;
};

struct Layer {
    u32 unknown00;
    u32 scroll_x;
    u32 scroll_y;
    u8 width;
    u8 height;
    u16 unknown14;
    void *characters;
    void *map;
};

extern volatile struct DmaRegisters MenuDma3;
extern struct Layer MenuLayerA;
extern struct Layer MenuLayerB;
extern struct Layer MenuLayerC;
extern struct Layer MenuExternalLayer;
extern ClearCallback const volatile MenuClearCallback;

extern u32 RetailCall_08137b14(void);
extern void RetailCall_08141868(const void *source, void *destination, u32 control);
extern void RetailCall_0814224c(void *buffer, u32 bytes, ClearCallback callback);



#define SET_LAYER(layer, tiles, tilemap) \
    { \
        (layer).characters = (void *)(tiles); \
        (layer).map = (void *)(tilemap); \
        (layer).scroll_y = 0; \
        (layer).scroll_x = 0; \
        (layer).height = 32; \
        (layer).width = 32; \
    }

extern struct { u16 first[256], second[256]; } MenuFillTarget __asm__("data_03003860");

/* A halfword fill by DMA 3. */
#define DMA_FILL(value, target) { \
        volatile struct DmaRegisters *dma; \
        fill = (value); \
        dma = &MenuDma3; \
        dma->source = &fill; \
        dma->destination = (target); \
        dma->control = 0x81000100; \
        (void)dma->control; \
    }

/* Each arm does both fills; the compiler merges what they have in common. */
void Registered39_00135B40(void)
{
    u32 fill_word;
    volatile u16 fill;
    const volatile ClearCallback *callback;

    if ((u8)RetailCall_08137b14() == 2) {
        DMA_FILL(0, MenuFillTarget.first);
        DMA_FILL(0, MenuFillTarget.second);
    } else {
        DMA_FILL(0x7FFF, MenuFillTarget.first);
        DMA_FILL(0x7FFF, MenuFillTarget.second);
    }
    fill_word = 0;
    RetailCall_08141868(&fill_word, (void *)0x06000000, 0x01006000);
    SHADOW.bg0vofs = SHADOW.bg0hofs = 0;
    SHADOW.bg1vofs = SHADOW.bg1hofs = 0;
    SHADOW.bg2vofs = SHADOW.bg2hofs = 0;
    SHADOW.bg3vofs = SHADOW.bg3hofs = 0;
    SHADOW.bg0cnt = 0x3D83;
    SHADOW.bg1cnt = 0x3E0A;
    SHADOW.bg2cnt = 0x3F09;
    SHADOW.bldcnt_lo = 66;
    SHADOW.bldcnt_hi = 37;
    SHADOW.winout_lo = 63;
    SHADOW.winout_hi = 0;
    SHADOW.bldalpha_lo = 11;
    SHADOW.bldalpha_hi = 14;
    SHADOW.bldy_lo = 16;
    SHADOW.winin_lo = 0;
    SHADOW.winin_hi = 0;
    SHADOW.win0h_hi = 0;
    SHADOW.win0h_lo = 0;
    SHADOW.win0v_hi = 0;
    SHADOW.win0v_lo = 0;
    SHADOW.win1h_lo = 0;
    SHADOW.win1h_hi = 0;
    SHADOW.win1v_lo = 0;
    SHADOW.win1v_hi = 0;
    SHADOW.display = 0x1040;
    SET_LAYER(MenuLayerA, 0x06000000, 0x0600E800);
    SET_LAYER(MenuLayerB, 0x06008000, 0x0600F000);
    SET_LAYER(MenuLayerC, 0x06008000, 0x0600F800);
    callback = &MenuClearCallback;
    RetailCall_0814224c(MenuLayerA.map, 2048, *callback);
    RetailCall_0814224c(MenuLayerB.map, 2048, *callback);
    RetailCall_0814224c(MenuExternalLayer.map, 2048, *callback);
}
