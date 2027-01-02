/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08018790.c
 * Original SHA-256: 2103d4aa0130cdabda9da673344b0d9b4637884adf6b1ff8c820ea5606eb3d81
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

// Complete [0x08018790, 0x080189A0): 528 bytes, including the jump table
// and literal pools.

typedef struct {
    u8 unknown_00[0x14];
    u32 data;
} Resource;

typedef struct {
    u8 unknown_00[0x1C];
    u8 flags;
    u8 unknown_1D[0x0F];
} WindowState;

typedef struct {
    Resource *first;
    Resource *second;
    u8 phase;
    u8 width;
    u8 x;
    u8 y;
    u16 tile;
    u8 flags;
    u8 handle;
    u8 height;
    u8 unknown_11[3];
    WindowState window;
    u8 context[0x10];
    u8 buffer[0x280];
    void *unknown_2D0;
    u8 *graphics;
    u8 text[0x100];
} PanelContext;

extern PanelContext *gCaption;
extern u8 GetWindowWidthForText(u8 width, u16 flags);
extern void InitializeWindow(WindowState *state, u32 first, u32 second,
                          u8 x, u8 y, u8 width, u8 height, u16 flags,
                          u8 value_16, u16 value_18, u16 value_1A,
                          u8 value_17);
extern void SetWindowLabels(WindowState *state, u8 first, u8 second);
extern void LoadWindowLabel(WindowState *state, u8 *destination, u8 first);
extern void OpenWindow(WindowState *state, u8 mode);
extern u8 StartVBlankJob(u8 (*callback)(void), void *context);
extern u8 IsVBlankJobDone(u8 handle);
extern void DrawText(void *source, void *destination, void *buffer,
                          u8 rows, u8 width, u8 height, u8 mode);
extern void CloseWindow(WindowState *window, u8 value);
extern u8 DrawCaptionWindow(void);
extern u8 DrawCaptionBar(void);
extern u8 EraseCaptionWindow(void);
extern u8 EraseCaptionBar(void);

u8 UpdateCaption(void)
{
    WindowState *window;
    u16 flags;
    u8 width;
    u8 height;

    if (gCaption == 0)
        return 1;

    switch (gCaption->phase) {
    case 0:
        break;
    case 1:
        window = &gCaption->window;
        if (gCaption->flags & 2)
            flags = 0x800;
        else
            flags = 0x404;
        width = GetWindowWidthForText(gCaption->width, flags);
        if (gCaption->flags & 2)
            height = gCaption->height * 2 + 2;
        else
            height = 2;
        InitializeWindow(window, gCaption->first->data,
                      gCaption->second->data, gCaption->x,
                      gCaption->y, width, height, flags, 0x20, 0xD, 3,
                      0xB);
        window->flags |= 1;
        if (gCaption->flags & 2) {
            SetWindowLabels(window, 2, 0);
            LoadWindowLabel(window, gCaption->buffer, 1);
        }
        OpenWindow(window, 0x10);
        if (gCaption->flags & 2)
            gCaption->handle = StartVBlankJob(DrawCaptionWindow, 0);
        else
            gCaption->handle = StartVBlankJob(DrawCaptionBar, 0);
        gCaption->phase = 2;
        break;
    case 5:
        gCaption = 0;
        return 1;
    case 2:
        if (IsVBlankJobDone(gCaption->handle)) {
            if (gCaption->flags & 2)
                DrawText(gCaption->context, gCaption->graphics,
                              gCaption->text, gCaption->width,
                              gCaption->x, gCaption->y, 0);
            gCaption->phase = 3;
        }
        return 1;
    case 4:
        if (IsVBlankJobDone(gCaption->handle))
            gCaption->phase = 5;
        break;
    case 3:
        if (gCaption->flags & 1) {
            CloseWindow(&gCaption->window, 0x10);
            if (gCaption->flags & 2)
                gCaption->handle = StartVBlankJob(EraseCaptionWindow, 0);
            else
                gCaption->handle = StartVBlankJob(EraseCaptionBar, 0);
            gCaption->phase = 4;
        }
        break;
    }
    return 0;
}
