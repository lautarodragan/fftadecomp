typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
struct NativeShopItemWidget {
    u8 unknown00[12]; u8 stride; u8 unknown13[3];
    u8 *pixels; u16 *tilemap;
};
struct NativeShopItemRecord { u16 text_index; u8 unknown02[30]; };
extern const struct NativeShopItemRecord gNativeShopItemRecords[];
extern const u8 *const gNativeShopItemText[];
extern void ClearNativeShopItemText(void *,u16);
extern void LoadNativeShopItemIcon(u8 *,u16);
extern void CopyNativeShopItemIcon(const void *,void *,u32);
extern u32 DrawNativeShopItemText(void *,void *,const u8 *,u32,u32);
extern u32 ReadNativeShopItemPalette(u16);

void RebuildNativeShopItemStrip(void *,struct NativeShopItemWidget *,
    struct NativeShopItemWidget *,u16,u16,u8,u8) __asm__("SceneTaskDependency_0002B164");
void RebuildNativeShopItemStrip(void *text_context,struct NativeShopItemWidget *destination,
    struct NativeShopItemWidget *source,u16 tile_base,u16 item_id,u8 x,u8 y)
{
    u8 icon_graphic[128];
    u16 position = source->stride * y + x;
    u16 *tilemap;
    u8 *pixels;
    u16 i;

    for (i = 0; i < 13; i++) {
        source->tilemap[position + i] = source->tilemap[position + i + source->stride] = 0xC001;
    }
    LoadNativeShopItemIcon(icon_graphic,item_id);
    pixels = destination->pixels + tile_base * 32;
    ClearNativeShopItemText(pixels,26);
    CopyNativeShopItemIcon(icon_graphic,pixels,64);
    DrawNativeShopItemText(text_context,pixels + 128,
                          gNativeShopItemText[gNativeShopItemRecords[item_id].text_index],0,1);
    for (i = 0; i < 2; i++) {
        destination->tilemap[position + i] =
            (tile_base + i) | (((u8)ReadNativeShopItemPalette(item_id) + 0xD) << 12);
        destination->tilemap[position + i + destination->stride] =
            (i + 2 + tile_base) | (((u8)ReadNativeShopItemPalette(item_id) + 0xD) << 12);
    }
    for (i = 2; i < 13; i++) {
        destination->tilemap[position + i] = (2 * i + tile_base) | 0xB000;
        destination->tilemap[position + i + destination->stride] = (2 * i + tile_base + 1) | 0xB000;
    }
}
