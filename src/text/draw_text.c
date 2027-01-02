/* 0x080161D4 DrawText */
#include "text/text.h"
#include "windows/window.h"

/* For text on a light window that is open on gBackground2. tiles: gBackground2.tiles + 32 * the
 * tile that PlaceTextTiles shows; x and y as there. */
void DrawText(TextPen *pen, u8 *tiles, const u8 *text, u8 width, u8 x, u8 y, u8 fixed_width)
{
    DrawTextBlock(pen, tiles, text, width, x, y, fixed_width, &gBackground2, WINDOW_NOTICE);
}
