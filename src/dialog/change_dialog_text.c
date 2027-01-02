/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08011B30.c
 * Original SHA-256: c86a48c407ff63184dc9ea1a4100825eb5ea828dc5e6f37490604f5d51b268d1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08011B30: complete 304-byte owner. */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x14];
    u16 *tilemap;
} WindowParent;

typedef struct {
    WindowParent *parent;
    u8 unknown_04[4];
    u8 state;
    u8 unknown_09;
    u8 kind;
    u8 unknown_0b;
    u16 flags;
    s8 column;
    s8 row;
    u8 width;
    u8 height;
    u16 tile;
    u8 unknown_14[6];
    u8 base_width;
    u8 unknown_1b[0x0f];
    u8 pending;
    u8 unknown_2b[0x2d5];
    u8 *pixels;
    u8 unknown_304[4];
    u8 *current_data;
    u8 data_tag;
    u8 data_limit;
    u8 data_body[0x1fe];
    u8 scratch[0];
} WindowObject;

extern WindowObject *gDialog;
extern const u8 *SetUpDialogKindForChange(WindowObject *, u8, u16 *);
extern u16 LoadText(u8 *, const u8 *, u8 *, u16, u8 *, u8 *);
extern u8 IsSpeechDialog(u8);
extern u8 IsNoticeDialog(u8);
extern u8 IsMissionDialog(u8);
extern void ClearTextTiles(void *, u16);
extern void PlaceMissionTextTiles(u16 *, u8, u8, u8, u8, u8, u16, u8);

void ChangeDialogText(u8 kind, u16 entry)
{
    const u8 *table;
    u16 clear_width = gDialog->base_width * 2;
    u8 row_offset;
    s32 i;

    table = SetUpDialogKindForChange(gDialog, kind, &entry);
    gDialog->data_tag = 0x40;
    gDialog->data_limit = 0x63;
    LoadText(gDialog->data_body, table,
                  gDialog->scratch, entry, 0, 0);
    gDialog->current_data = &gDialog->data_tag;
    row_offset = (gDialog->flags & 0xc0) ? 2 : 1;
    if (IsSpeechDialog(gDialog->kind) ||
        IsNoticeDialog(gDialog->kind)) {
        gDialog->state = 4;
    } else if (IsMissionDialog(gDialog->kind)) {
        WindowObject *object;

        for (i = 1; i < (gDialog->height >> 1); i++)
            ClearTextTiles(gDialog->pixels +
                         i * gDialog->base_width * 64, clear_width);
        object = gDialog;
        PlaceMissionTextTiles(object->parent->tilemap, object->column + 1,
                      object->row + row_offset, object->base_width,
                      object->height >> 1, 0x20, object->tile, 0x0c);
    }
    gDialog->pending = 0;
}
