#include "ffta/unsigned_types.h"
#include "platform/gba/bios.h"

typedef signed char s8;
struct MenuTileRows {
    u8 unknown_prefix[21];
    u8 width;
    u8 last_row;
    u8 unknown_23[5];
    u16 first_tile;
};
struct TileLayer {
    u8 unknown_prefix[16];
    u8 *tiles;
};
extern struct TileLayer MenuTileLayer;
struct MenuContent {
    u8 unknown_000[0x9c4];
    const u8 *categories[1];
};
extern const struct MenuContent MenuContentArchive;
enum { OFFSET_OF_CATEGORIES = 0x9c4 };
extern void LoadItemIconGraphic(u16 *output, u16 entry_index);
extern u32 QuerySelectionIndex(struct MenuTileRows *, int row);
extern int SignedModulo(int value, int divisor);
extern void ClearTileUnits(u8 *output, u16 count);
extern void ProcessText(void *context, u8 *destination, const u8 *text,
                        u8 glyph, u32 mode);
/* The archive is addressed by byte offset: its base first, then the scaled
 * category and the start of the category list. */
static inline const u8 *CategoryText(u16 category)
{
    const u8 *archive = (const u8 *)&MenuContentArchive;
    u32 offset = category * 4 + OFFSET_OF_CATEGORIES;

    return *(const u8 *const *)(archive + offset);
}

void RenderMenuCategoryText(struct MenuTileRows *, void *, u16, u16, u32)
    __asm__("CoreClosure31_00054314");
void RenderMenuCategoryText(struct MenuTileRows *rows, void *text_context,
                           u16 requested_row, u16 category_input, u32 glyph_input)
{
    u16 icon_pixels[64];
    u32 category = category_input;
    u8 glyph = glyph_input;
    u16 row;
    u16 tile;
    u16 text_id;
    u8 *row_tiles;
    u8 *text_tiles;

    if (category > 85)
        LoadItemIconGraphic(icon_pixels, 394);
    else
        LoadItemIconGraphic(icon_pixels, 393);
    row = QuerySelectionIndex(rows, (s8)requested_row);
    tile = SignedModulo(row, rows->last_row + 1) * rows->width * 2;
    row_tiles = MenuTileLayer.tiles + (rows->first_tile + tile) * 32;
    text_tiles = row_tiles + 128;
    ClearTileUnits(text_tiles, (u16)((rows->width - 2) * 2));
    BiosCpuSet(icon_pixels, row_tiles, 64);
    text_id = category > 85 ? category - 85 : category;
    ProcessText(text_context, text_tiles, CategoryText(text_id), glyph, 1);
}
