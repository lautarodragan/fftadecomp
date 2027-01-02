#ifndef FFTA_TEXT_CAPTION_H
#define FFTA_TEXT_CAPTION_H

#include "text/text.h"
#include "windows/window.h"

/* A short text over the battle or a menu: a line in a bar, or a small window. The easiest
 * way to show something: InitializeCaption, ShowCaption, and UpdateCaption every frame;
 * CloseCaption, and UpdateCaption until gCaption is 0. */

enum CaptionState {
    CAPTION_IDLE = 0,
    CAPTION_OPEN_WINDOW = 1,
    CAPTION_OPENING = 2,
    CAPTION_SHOWN = 3,
    CAPTION_CLOSING = 4,
    CAPTION_CLOSED = 5,
};

enum CaptionFlag {
    CAPTION_CLOSE = 1,
    CAPTION_WINDOW = 2,
};

#define CAPTION_TEXT_ONLY 0xFFFF

typedef struct Caption {
    TextLayer *layer;       /* 0x000 */
    TextLayer *inner_layer;
    u8 state;               /* 0x008: enum CaptionState */
    u8 width;
    u8 x;
    s8 y;
    u16 tile;               /* 0x00C */
    u8 flags;               /* 0x00E: enum CaptionFlag */
    u8 job;
    u8 lines;               /* 0x010 */
    u8 unknown_11[3];
    Window window;          /* 0x014 */
    TextPen pen;            /* 0x040 */
    const u8 *texts;        /* 0x2D0 */
    u8 *text_tiles;
    u8 text[0x100];         /* 0x2D8 */
} Caption;

typedef char CaptionSizeCheck[sizeof(Caption) == 0x3D8 ? 1 : -1];

extern Caption *gCaption;

extern void InitializeCaption(Caption *caption, const u8 *texts, TextLayer *layer,
                              TextLayer *inner_layer, u16 tile);
extern void ShowCaption(u8 x, u8 y, u16 entry, u8 width, u16 item, const void *number);
extern u8 UpdateCaption(void);
extern void CloseCaption(void);

#endif
