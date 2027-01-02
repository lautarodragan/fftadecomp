/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08016268.c
 * Original SHA-256: 406cb28e7a789921d61a811e5b597e7fdb67ab6391b3e54e5306c5047d0861b7
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08016268 DrawWindow */
#include "windows/window.h"

extern void DrawSpeechBubble(void *, u8, u8, u16, u8, u16, u16, u8);
extern void DrawNoticeWindow(void *, u8, u8, u16, u8, u16, u16, u8);
extern void DrawCaptionFrame(void *, u8, u8, u16, u8, u16, u16, u8);
extern void DrawWindowBorder(void *, u8, u8, u16, u8, u16, u8);
extern void FillWindow(void *, u8, u8, u16, u8, u16, u8);

/* tilemap: border. inner_tilemap: inside, and the whole window in all styles except the
 * normal one. */
void DrawWindow(void *tilemap, void *inner_tilemap, u8 width, u8 height,
                u16 flags, u8 stride, u16 border_tile, u16 inner_tile, u8 palette)
{
    if (flags & WINDOW_BUBBLE) {
        DrawSpeechBubble(inner_tilemap, width, height, flags, stride, border_tile, inner_tile, palette);
    } else if (flags & WINDOW_NOTICE) {
        DrawNoticeWindow(inner_tilemap, width, height, flags, stride, border_tile, inner_tile, palette);
    } else if (flags & WINDOW_CAPTION) {
        DrawCaptionFrame(inner_tilemap, width, height, flags, stride, border_tile, inner_tile, palette);
    } else {
        DrawWindowBorder(tilemap, width, height, flags, stride, border_tile, 12);
        FillWindow(inner_tilemap, width, height, flags, stride, inner_tile, palette);
    }
}
