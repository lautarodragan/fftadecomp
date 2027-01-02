/* 0x080185C8 InitializeCaption */
#include "text/caption.h"

extern void (*gClearBytes)(void *destination, u32 size);

enum { CAPTION_CLEARED_BYTES = 984 };

/* texts: a text table, or a single text for CAPTION_TEXT_ONLY. tile: first free tile of the
 * background for the text. */
void InitializeCaption(Caption *caption, const u8 *texts, TextLayer *layer, TextLayer *inner_layer,
                       u16 tile)
{
    gCaption = caption;
    gClearBytes(caption, CAPTION_CLEARED_BYTES);
    gCaption->layer = layer;
    gCaption->inner_layer = inner_layer;
    gCaption->tile = tile;
    gCaption->texts = texts;
    gCaption->text_tiles = layer->tiles + (tile << 5);
}
