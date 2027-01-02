#include "ffta/types.h" /* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, Parked/08031348/08031348.c; original notices retained, no additional license grant. */

// Complete target [0x08031348, 0x080314C8): 384 bytes, 131 instructions
// and 20 literal words.

typedef struct {
    u16 *control;
    u16 *horizontal_offset;
    u16 *vertical_offset;
    u8 width;
    u8 height;
    u8 *tiles;
    void *destination;
} ScreenGraphicsLayerView;

extern ScreenGraphicsLayerView gBackground0;
extern ScreenGraphicsLayerView gBackground1;
extern ScreenGraphicsLayerView gBackground2;
extern ScreenGraphicsLayerView gBackground3;
extern u8 ScreenGraphicsDecodeScratch[] __asm__("data_02003CB0");
extern u8 gPaletteBuffer[];
extern u8 ScreenGraphicsDestination0[] __asm__("data_06008000");
extern u8 ScreenGraphicsDestination2[] __asm__("data_06008A40");
extern u8 ScreenGraphicsDestination1[] __asm__("data_06010000");
extern u8 ScreenGraphicsDestination3[] __asm__("data_06010100");
extern u8 ScreenGraphicsDestination4[] __asm__("data_060134C0");
extern u8 ScreenGraphicsDestination5[] __asm__("data_06010E40");
extern const u8 ScreenIndexedGraphicsResource0[] __asm__("data_083A94CC");
extern const u8 ScreenIndexedGraphicsResource1[] __asm__("data_083A93AC");
extern const u8 ScreenByteStreamGraphicsResource0[] __asm__("data_083AD5F8");
extern const u8 ScreenByteStreamGraphicsResource1[] __asm__("data_083ADB08");
extern const u8 ScreenIndexedGraphicsResource2[] __asm__("data_083AA184");
extern const u8 ScreenByteStreamGraphicsResource2[] __asm__("data_083AE194");

extern void DecodeDictionaryEntries(const void *source, void *destination, u32 start,
                          u32 count);
extern u32 DecompressLz(void *destination, const void *source);
extern void CpuFastSet(const void *source, void *destination, u32 control);
extern void CpuSet(const void *source, void *destination, u32 control);
extern void LoadScreenPaletteWorkingBanks(u32 update) __asm__("func_080314C8");

/* Keep all five halfword fill slots and both word fill slots separate.
 * Decoding reuses one scratch region only after each synchronous BIOS copy. */
enum {
    SCREEN_GRAPHICS_SOURCE_FIXED = 0x01000000,
    SCREEN_GRAPHICS_TILE_CLEAR_CONTROL = 0x01004000,
    SCREEN_GRAPHICS_COPY_WORDS_0 = 0x290,
    SCREEN_GRAPHICS_COPY_WORDS_1 = 0x40,
    SCREEN_GRAPHICS_COPY_WORDS_2 = 0x318,
    SCREEN_GRAPHICS_COPY_WORDS_3 = 0x220,
    SCREEN_GRAPHICS_COPY_WORDS_4 = 0x5A0,
    SCREEN_GRAPHICS_COPY_WORDS_5 = 0x500,
    SCREEN_GRAPHICS_PALETTE_BANK_BYTES = 0x200,
    SCREEN_GRAPHICS_PALETTE_CLEAR_CONTROL = 0x05000080
};

void InitializeScreenGraphicsResources(void) __asm__("func_08031348");

void InitializeScreenGraphicsResources(void)
{
    u8 *buffer = ScreenGraphicsDecodeScratch;
    u16 fill0;
    u16 fill1;
    u16 fill2;
    u16 fill3;
    u16 fill4;
    u16 *source0;
    u16 *source1;
    u16 *source2;
    u16 *source3;
    u16 *source4;
    u32 zero0;
    u32 zero1;

    source0 = &fill0;
    *source0 = 0;
    CpuSet(source0, gBackground0.destination,
                  SCREEN_GRAPHICS_SOURCE_FIXED | (gBackground0.width * gBackground0.height));
    source1 = &fill1;
    *source1 = 0;
    CpuSet(source1, gBackground1.destination,
                  SCREEN_GRAPHICS_SOURCE_FIXED | (gBackground1.width * gBackground1.height));
    source2 = &fill2;
    *source2 = 0;
    CpuSet(source2, gBackground2.destination,
                  SCREEN_GRAPHICS_SOURCE_FIXED | (gBackground2.width * gBackground2.height));
    source3 = &fill3;
    *source3 = 0;
    CpuSet(source3, gBackground3.destination,
                  SCREEN_GRAPHICS_SOURCE_FIXED | (gBackground3.width * gBackground3.height));
    source4 = &fill4;
    *source4 = 0;
    CpuSet(source4, gBackground0.tiles, SCREEN_GRAPHICS_TILE_CLEAR_CONTROL);

    DecodeDictionaryEntries(ScreenIndexedGraphicsResource0, buffer, 0, 0);
    CpuFastSet(buffer, ScreenGraphicsDestination0, SCREEN_GRAPHICS_COPY_WORDS_0);
    DecodeDictionaryEntries(ScreenIndexedGraphicsResource1, buffer, 0, 0);
    CpuFastSet(buffer, ScreenGraphicsDestination1, SCREEN_GRAPHICS_COPY_WORDS_1);
    DecompressLz(buffer, ScreenByteStreamGraphicsResource0);
    CpuFastSet(buffer, ScreenGraphicsDestination2, SCREEN_GRAPHICS_COPY_WORDS_2);
    DecompressLz(buffer, ScreenByteStreamGraphicsResource1);
    CpuFastSet(buffer, ScreenGraphicsDestination3, SCREEN_GRAPHICS_COPY_WORDS_3);
    DecodeDictionaryEntries(ScreenIndexedGraphicsResource2, buffer, 0, 0);
    CpuFastSet(buffer, ScreenGraphicsDestination4, SCREEN_GRAPHICS_COPY_WORDS_4);
    DecompressLz(buffer, ScreenByteStreamGraphicsResource2);
    CpuFastSet(buffer, ScreenGraphicsDestination5, SCREEN_GRAPHICS_COPY_WORDS_5);

    zero0 = 0;
    CpuSet(&zero0, gPaletteBuffer, SCREEN_GRAPHICS_PALETTE_CLEAR_CONTROL);
    zero1 = 0;
    CpuSet(&zero1, gPaletteBuffer + SCREEN_GRAPHICS_PALETTE_BANK_BYTES, SCREEN_GRAPHICS_PALETTE_CLEAR_CONTROL);
    LoadScreenPaletteWorkingBanks(0);
}
