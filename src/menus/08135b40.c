typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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

union ShadowRegisters {
    u16 half[13];
    u8 byte[79];
};

enum { MENU_DMA_DESTINATION_ADDRESS = 0x03003860 };

extern volatile struct DmaRegisters MenuDma3;
extern volatile union ShadowRegisters MenuDisplayShadow;
extern volatile struct Layer MenuLayerA;
extern volatile struct Layer MenuLayerB;
extern volatile struct Layer MenuLayerC;
extern volatile struct Layer MenuExternalLayer;
extern ClearCallback const volatile MenuClearCallback;

extern u32 RetailCall_08137b14(void);
extern void RetailCall_08141868(const void *source, void *destination, u32 control);
extern void RetailCall_0814224c(void *buffer, u32 bytes, ClearCallback callback);



#define WRITE_SHADOW(reg, value) do { \
    (void)(reg); \
    (reg) = (value); \
} while (0)

#define COPY_SHADOW(target, source) do { \
    u32 remembered = (source); \
    (void)(target); \
    (target) = remembered; \
} while (0)

void Registered39_00135B40(void)
{
    volatile u16 fill;
    u32 fill_word;
    u32 dma_destination;
    u32 dma_control;
    u32 fill_value;
    volatile u16 *fill_source;
    volatile u8 *cursor;
    register u32 byte_zero __asm__("r2");
    volatile u16 *shadow;
    void *map_a;
    void *characters_b;
    volatile struct Layer *layer_b;

    if ((u8)RetailCall_08137b14() == 2) {
        fill_source = &fill;
        fill_value = 0;
    } else {
        register u32 bright_fill __asm__("r1");

        fill_source = &fill;
        bright_fill = 0x7FFF;
        __asm__ volatile("" : "+r"(bright_fill));
        fill_value = bright_fill;
    }

    *fill_source = fill_value;
    {
        volatile struct DmaRegisters *dma = &MenuDma3;
        volatile u16 *source = &fill;
        u32 readback;
        u32 step;

        dma->source = source;
        dma_destination = MENU_DMA_DESTINATION_ADDRESS;
        __asm__ volatile("" : "+r"(dma_destination));
        dma->destination = (void *)dma_destination;
        dma_control = 0x81000100;
        dma->control = dma_control;
        readback = dma->control;

        source = &fill;
        *source = fill_value;
        dma->source = source;
        step = 0x200;
        dma_destination += step;
        dma->destination = (void *)dma_destination;
        dma->control = dma_control;
        (void)dma->control;
    }

    fill_word = 0;
    RetailCall_08141868(&fill_word, (void *)0x06000000, 0x01006000);

    shadow = MenuDisplayShadow.half;
    (void)shadow[5];
    byte_zero = 0;
    shadow[5] = 0;
    COPY_SHADOW(shadow[6], shadow[5]);
    WRITE_SHADOW(shadow[7], 0);
    COPY_SHADOW(shadow[8], shadow[7]);
    WRITE_SHADOW(shadow[9], 0);
    COPY_SHADOW(shadow[10], shadow[9]);
    WRITE_SHADOW(shadow[11], 0);
    COPY_SHADOW(shadow[12], shadow[11]);
    {
        u32 layer_control;

        (void)shadow[1];
        layer_control = 0x3D83;
        shadow[1] = layer_control;
        (void)shadow[2];
        layer_control = 0x3E0A;
        shadow[2] = layer_control;
        (void)shadow[3];
        layer_control = 0x3F09;
        shadow[3] = layer_control;
    }

    cursor = MenuDisplayShadow.byte + 74;
    WRITE_SHADOW(*cursor, 66);
    ++cursor;
    WRITE_SHADOW(*cursor, 37);
    cursor -= 7;
    WRITE_SHADOW(*cursor, 63);
    ++cursor;
    WRITE_SHADOW(*cursor, byte_zero);
    cursor += 7;
    WRITE_SHADOW(*cursor, 11);
    ++cursor;
    WRITE_SHADOW(*cursor, 14);
    ++cursor;
    WRITE_SHADOW(*cursor, 16);
    cursor -= 12;
    WRITE_SHADOW(*cursor, byte_zero);
    ++cursor;
    WRITE_SHADOW(*cursor, byte_zero);
    cursor -= 8;
    WRITE_SHADOW(*cursor, byte_zero);
    --cursor;
    WRITE_SHADOW(*cursor, byte_zero);
    cursor += 5;
    WRITE_SHADOW(*cursor, byte_zero);
    --cursor;
    WRITE_SHADOW(*cursor, byte_zero);
    {
        register volatile u8 *even_slot __asm__("r0");
        volatile u8 *odd_slot;

        even_slot = MenuDisplayShadow.byte + 60;
        WRITE_SHADOW(*even_slot, byte_zero);
        odd_slot = MenuDisplayShadow.byte + 61;
        WRITE_SHADOW(*odd_slot, byte_zero);
        even_slot = MenuDisplayShadow.byte + 64;
        WRITE_SHADOW(*even_slot, byte_zero);
        odd_slot = MenuDisplayShadow.byte + 65;
        WRITE_SHADOW(*odd_slot, byte_zero);
    }
    {
        u32 display_control = 0x1040;

        shadow[0] = display_control;
    }

    {
        volatile struct Layer *layer_a = &MenuLayerA;

        layer_a->characters = (void *)0x06000000;
        map_a = (void *)0x0600E800;
        layer_a->map = map_a;
        layer_a->scroll_y = 0;
        layer_a->scroll_x = 0;
        ((struct Layer *)layer_a)->height = 32;
        ((struct Layer *)layer_a)->width = 32;

        layer_b = &MenuLayerB;
        characters_b = (void *)0x06008000;
        layer_b->characters = characters_b;
        layer_b->map = (void *)0x0600F000;
        layer_b->scroll_y = 0;
        layer_b->scroll_x = 0;
        ((struct Layer *)layer_b)->height = 32;
        ((struct Layer *)layer_b)->width = 32;
    }

    MenuLayerC.characters = characters_b;
    MenuLayerC.map = (void *)0x0600F800;
    MenuLayerC.scroll_y = 0;
    MenuLayerC.scroll_x = 0;
    ((struct Layer *)&MenuLayerC)->height = 32;
    ((struct Layer *)&MenuLayerC)->width = 32;

    {
        ClearCallback const volatile *callback_slot = &MenuClearCallback;

        RetailCall_0814224c(map_a, 2048, *callback_slot);
        RetailCall_0814224c(layer_b->map, 2048, *callback_slot);
        RetailCall_0814224c(MenuExternalLayer.map, 2048, *callback_slot);
    }
}
