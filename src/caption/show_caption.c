/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08018624.c
 * Original SHA-256: f011216492c754da490be28cdc5e04f7b121c6017de46d56c822e18f787aec11
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* 0x08018624..0x08018790: 364 bytes, 166 instructions. */
typedef struct {
    u8 unknown_00[8];
    u8 active;
    u8 width;
    u8 x;
    u8 y;
    u16 tile;
    u8 flags;
    u8 unknown_0F;
    u8 height;
    u8 unknown_11[0x2BF];
    const u8 *source;
    u8 *graphics;
    u8 text[0x80];
    u8 workspace[0x80];
} PanelContext;

typedef struct {
    u8 unknown_00[8];
    const void *argument;
    u16 value;
} TextArguments;

typedef void (*BufferCopier)(void *, const void *, u32);
extern BufferCopier data_0836D4BC[];
extern PanelContext *gCaption;
extern TextArguments gTextContext;
extern u16 MeasureTextWidth(const u8 *text);
extern u16 MeasureTextBlockWidth(const u8 *text, u8 mode);
extern u16 LoadText(u8 *destination, const u8 *source, u8 *workspace,
                         u16 index, u32 mode, u8 *height);
extern void ClearTextTiles(void *graphics, u16 count);
extern void DrawTextLine(void *context, void *graphics, const u8 *text,
                          u32 style, u32 spacing);

void ShowCaption(u8 x, u8 y, u16 text, u8 width,
                   u16 value, const void *argument)
{
    gTextContext.value = value;
    gTextContext.argument = argument;
    gCaption->flags = 0;
    if (text == 0xFFFF) {
        gCaption->height = 1;
        data_0836D4BC[0](gCaption->text, gCaption->source, 0x80);
        if (width == 0)
            width = MeasureTextWidth(gCaption->text) >> 3;
    } else {
        gCaption->flags |= 2;
        LoadText(gCaption->text, gCaption->source,
                      gCaption->workspace, text, 0,
                      &gCaption->height);
        if (width == 0)
            width = MeasureTextBlockWidth(gCaption->text, 1) >> 3;
    }
    if (width & 1)
        width++;
    switch ((s8)x) {
    case -1:
        x = (28 - width) >> 1;
        break;
    case -2:
        x = 28 - width;
        break;
    }
    switch ((s8)y) {
    case -1:
        y = 9;
        break;
    case -2:
        y = 18;
        break;
    }
    gCaption->x = x;
    gCaption->y = y;
    gCaption->width = width;
    ClearTextTiles(gCaption->graphics,
                  width * gCaption->height * 2);
    if (!(gCaption->flags & 2))
        DrawTextLine((u8 *)gCaption + 0x40,
                      gCaption->graphics, gCaption->text, 5, 1);
    gCaption->active = 1;
}
