/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08018790.c
 * Original SHA-256: 2103d4aa0130cdabda9da673344b0d9b4637884adf6b1ff8c820ea5606eb3d81
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08018790 UpdateCaption */
#include "text/caption.h"

extern u8 StartVBlankJob(u32 (*job)(void), u32 argument);
extern u8 IsVBlankJobDone(u8 slot);
extern u32 DrawCaptionBar(void);
extern u32 EraseCaptionBar(void);
extern u32 DrawCaptionWindow(void);
extern u32 EraseCaptionWindow(void);

/* Every frame. 0: still opening or closing. */
u8 UpdateCaption(void)
{
    Window *window;
    u16 flags;
    u8 width;
    u8 height;

    if (gCaption == 0)
        return 1;

    switch (gCaption->state) {
    case CAPTION_IDLE:
        break;
    case CAPTION_OPEN_WINDOW:
        window = &gCaption->window;
        if (gCaption->flags & CAPTION_WINDOW)
            flags = WINDOW_NOTICE;
        else
            flags = WINDOW_CAPTION | WINDOW_NO_ROW_MARGINS;
        width = GetWindowWidthForText(gCaption->width, flags);
        if (gCaption->flags & CAPTION_WINDOW)
            height = gCaption->lines * 2 + 2;
        else
            height = 2;
        InitializeWindow(window, gCaption->layer->tilemap, gCaption->inner_layer->tilemap,
                         gCaption->x, gCaption->y, width, height, flags, 32, 13, 3, 11);
        window->state |= WINDOW_SILENT;
        if (gCaption->flags & CAPTION_WINDOW) {
            SetWindowLabels(window, 2, 0);
            LoadWindowLabel(window, (u8 *)gCaption->pen.columns, 1);
        }
        OpenWindow(window, WINDOW_AT_ONCE);
        if (gCaption->flags & CAPTION_WINDOW)
            gCaption->job = StartVBlankJob(DrawCaptionWindow, 0);
        else
            gCaption->job = StartVBlankJob(DrawCaptionBar, 0);
        gCaption->state = CAPTION_OPENING;
        break;
    case CAPTION_CLOSED:
        gCaption = 0;
        return 1;
    case CAPTION_OPENING:
        if (IsVBlankJobDone(gCaption->job)) {
            if (gCaption->flags & CAPTION_WINDOW)
                DrawText(&gCaption->pen, gCaption->text_tiles, gCaption->text, gCaption->width,
                         gCaption->x, gCaption->y, 0);
            gCaption->state = CAPTION_SHOWN;
        }
        return 1;
    case CAPTION_CLOSING:
        if (IsVBlankJobDone(gCaption->job))
            gCaption->state = CAPTION_CLOSED;
        break;
    case CAPTION_SHOWN:
        if (gCaption->flags & CAPTION_CLOSE) {
            CloseWindow(&gCaption->window, WINDOW_AT_ONCE);
            if (gCaption->flags & CAPTION_WINDOW)
                gCaption->job = StartVBlankJob(EraseCaptionWindow, 0);
            else
                gCaption->job = StartVBlankJob(EraseCaptionBar, 0);
            gCaption->state = CAPTION_CLOSING;
        }
        break;
    }
    return 0;
}
