/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08012A98.c
 * Original SHA-256: faaf0cf48a686ff38b92b0c51c1d808bbe3824c0d12b4e691382b1406ec1d5f5
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 unknown_00[0x14];
    const void *data;
} Resource08012A98;

typedef struct {
    Resource08012A98 *resource;
    u8 unknown_04[6];
    u8 mode;
    u8 unknown_0b;
    u16 flags;
    u8 column;
    u8 row;
    u8 unknown_10;
    u8 height;
    u16 parameter;
    u8 unknown_14[6];
    u8 stride;
    u8 unknown_1b[0x10];
    u8 column_flags;
    u8 unknown_2c[0x44];
    u8 drawing[0x290];
    u8 *buffer;
    const void *input;
} Context08012A98;

extern Context08012A98 *gDialog;

extern u8 IsSpeechDialog(u8 mode);
extern u8 IsSpeechOrNoticeDialog(u8 mode);
extern u8 IsMissionDialog(u8 mode);
extern void PlaceTextPenWithOffset(void *drawing, const void *input, u8 stride, u32 mode);
extern void PlaceTextPen(void *drawing, const void *input);
extern void SetTextPenColor(void *drawing, u32 value);
extern void ClearTextTiles(void *buffer, u32 length);
extern void PlaceTextTiles(const void *source, u8 column, u8 row, u8 stride,
                          u32 rows, u32 width, u16 parameter, u32 mode);
extern void PlaceMissionTextTiles(const void *source, u8 column, u8 row, u8 stride,
                          u32 rows, u32 width, u16 parameter, u32 mode);

/* 0x08012A98 - 338 bytes, including literal pools. */
void StartDialogText(void)
{
    u8 column;
    s32 i;
    u32 mode;
    u8 row_offset;

    if (IsSpeechDialog(gDialog->mode)) {
        PlaceTextPenWithOffset(gDialog->drawing, gDialog->input,
                      gDialog->stride, 1);
    } else {
        PlaceTextPen(gDialog->drawing, gDialog->input);
    }
    if (IsSpeechOrNoticeDialog(gDialog->mode))
        SetTextPenColor(gDialog->drawing, 5);

    if (gDialog->column_flags != 0 || (gDialog->flags & 0x10)) {
        if (gDialog->column_flags & 1)
            column = gDialog->column + 8;
        else
            column = gDialog->column + 3;
    } else {
        column = gDialog->column + 1;
    }

    for (i = 0; i < gDialog->height / 2; i++) {
        ClearTextTiles(gDialog->buffer + i * gDialog->stride * 64,
                      gDialog->stride * 2);
    }

    mode = IsSpeechOrNoticeDialog(gDialog->mode) ? 11 : 12;
    row_offset = (gDialog->flags & 0xc0) ? 2 : 1;

    if (!IsMissionDialog(gDialog->mode)) {
        Context08012A98 *context = gDialog;

        PlaceTextTiles(context->resource->data, column,
                      (u8)(row_offset + context->row), context->stride,
                      context->height / 2, 32, context->parameter, mode);
    } else {
        Context08012A98 *context = gDialog;

        PlaceMissionTextTiles(context->resource->data, column,
                      (u8)(row_offset + context->row), context->stride,
                      context->height / 2, 32, context->parameter, mode);
    }
}
