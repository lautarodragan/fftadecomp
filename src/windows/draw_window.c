/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08016268.c
 * Original SHA-256: 406cb28e7a789921d61a811e5b597e7fdb67ab6391b3e54e5306c5047d0861b7
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"

enum { TEXT_FRAME_SHAPED_END = 0x20, TEXT_FRAME_EIGHT_TILE_BORDER = 0x800,
       TEXT_FRAME_FLIPPED_CORNERS = 0x400 };

/* 0x08016268..0x08016344: 220 bytes. */
extern void DrawSpeechBubble(void *, u8, u8, u16, u8, u16, u16, u8);
extern void DrawNoticeWindow(void *, u8, u8, u16, u8, u16, u16, u8);
extern void DrawCaptionFrame(void *, u8, u8, u16, u8, u16, u16, u8);
extern void DrawWindowBorder(void *, u8, u8, u16, u8, u16, u8);
extern void FillWindow(void *, u8, u8, u16, u8, u16, u8);

void DrawWindow(void *primary, void *secondary, u8 width, u8 height,
                  u16 flags, u8 stride, u16 border_tile, u16 fill_tile, u8 palette);

void DrawWindow(void *primary, void *secondary, u8 width, u8 height,
                  u16 flags, u8 stride, u16 border_tile, u16 fill_tile, u8 palette)
{
    if (flags & TEXT_FRAME_SHAPED_END) {
        DrawSpeechBubble(secondary, width, height, flags, stride, border_tile, fill_tile, palette);
    } else if (flags & TEXT_FRAME_EIGHT_TILE_BORDER) {
        DrawNoticeWindow(secondary, width, height, flags, stride, border_tile, fill_tile, palette);
    } else if (flags & TEXT_FRAME_FLIPPED_CORNERS) {
        DrawCaptionFrame(secondary, width, height, flags, stride, border_tile, fill_tile, palette);
    } else {
        DrawWindowBorder(primary, width, height, flags, stride, border_tile, 12);
        FillWindow(secondary, width, height, flags, stride, fill_tile, palette);
    }
}
