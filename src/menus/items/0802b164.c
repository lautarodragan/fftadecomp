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
    u32 position = (u16)(source->stride * y + x);
    u16 i;
    u16 *old_tilemap;
    u16 *last_tilemap;
    u16 *bottom_tilemap;
    u8 *pixels;
    i = 0;
    old_tilemap = source->tilemap;
    do {
        u32 index = position + i;
        u32 top_address = index << 1;
        u16 *top;
        top_address += (u32)old_tilemap;
        top = (u16 *)top_address;
        old_tilemap[index + source->stride] = 0xC001;
        *top = 0xC001;
        i++;
    } while (i < 13);
    LoadNativeShopItemIcon(icon_graphic,item_id);
    {
        u32 tile_working = tile_base;
        u32 pixel_offset;
        pixel_offset = tile_working << 5;
        pixels = destination->pixels + pixel_offset;
    }
    ClearNativeShopItemText(pixels,26);
    CopyNativeShopItemIcon(icon_graphic,pixels,64);
    pixels += 128;
    DrawNativeShopItemText(text_context,pixels,
                          gNativeShopItemText[gNativeShopItemRecords[item_id].text_index],0,1);
    for (i = 0; i < 2; i++) {
        register u32 palette __asm__("r0");
        u32 top_index;
        u32 bottom_index;
        u32 palette_bias;
        u16 *tiles;
        u32 tile_value;
        palette = ReadNativeShopItemPalette(item_id);
        top_index = position + i;
        tiles = destination->tilemap;
        {
        u32 top_address = top_index << 1;
        top_address += (u32)tiles;
        tile_value = tile_base + i;
        /* Original top destination/value intervals end at this actual STRH. */
        palette = (u32)(u8)palette << 12;
        palette_bias = 0xD000;
        __asm__("" : "+r" (palette_bias));
        tile_value |= palette + palette_bias;
        /* This fullword tile carrier is consumed by the original halfword store. */
        *(u16 *)top_address = tile_value;
        }
        palette = ReadNativeShopItemPalette(item_id);
        bottom_index = top_index + destination->stride;
        bottom_tilemap = destination->tilemap;
        {
        u32 bottom_address = bottom_index << 1;
        bottom_address += (u32)bottom_tilemap;
        /* Native forms i+2 first, then consumes that word with the tile base. */
        tile_value = i + 2;
        tile_value += tile_base;
        /* The top index dies before the distinct bottom address is formed. */
        palette = (u32)(u8)palette << 12;
        palette_bias = 0xD000;
        __asm__("" : "+r" (palette_bias));
        tile_value |= palette + palette_bias;
        /* This fullword tile carrier is consumed by the original halfword store. */
        *(u16 *)bottom_address = tile_value;
        }
    }
    {
        u32 fill_attribute;
        register u16 *post_map __asm__("r4");
        i = 2;
        post_map = bottom_tilemap;
        {
            register u32 attribute_word __asm__("r0") = 0xFFFFB000u;
            /* Actual constant producer ends before the loop-held attribute begins. */
            __asm__("" : "+r" (attribute_word));
            fill_attribute = attribute_word;
        }
        /* Native defines this fullword attribute before the final row pair loop. */
        for (; i < 13; i++) {
            register u32 position_working __asm__("r1") = position;
            register u32 top_index __asm__("r2");
            u32 top_address;
            u32 first_tile;
            /* This real position snapshot dies at the index sum; R1 is then reused. */
            __asm__("" : "+l" (position_working));
            top_index = position_working + i;
            top_address = top_index << 1;
            /* Original forms this destination before the independently reused tile. */
            top_address += (u32)post_map;
            first_tile = 2 * i + tile_base;
            *(u16 *)top_address = first_tile | fill_attribute;
            top_index += destination->stride;
            post_map[top_index] = (first_tile + 1) | fill_attribute;
        }
    }
}
