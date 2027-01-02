/* 0x0801174C StartDialog */
#include "dialog/dialog.h"

extern u32 GetGameFlag(u16 flag) __asm__("ManagedDialogReadFlag");
extern void (*const gClearBytes[])(void *destination, u32 size);

enum { GAME_FLAG_AUTOMATIC_DIALOGS = 0x252, DIALOG_CLEARED_BYTES = 0x794 };

/* x, y and the width of the text are in tiles, height in rows of tiles. 0 for width and
 * height takes the size of the text. */
void StartDialog(Dialog *dialog, u8 kind, u32 entry_arg, TextLayer *layer,
                 TextLayer *inner_layer, s16 x, s16 y, u8 text_width, u8 height, u16 tile)
{
    struct {
        u8 prefix;
        u8 padding[3];
        u16 entry;
    } input;
    const u8 *prefix = 0;
    u16 *entry = &input.entry;
    const u8 *table;

    *entry = entry_arg;
    gDialog = dialog;
    gClearBytes[0](dialog, DIALOG_CLEARED_BYTES);
    gDialog->x = x;
    gDialog->y = y;
    gDialog->layer = layer;
    gDialog->inner_layer = inner_layer;
    gDialog->palette = 12;
    gDialog->border_tile = 5;
    gDialog->inner_tile = 1;
    gDialog->kind = kind;
    gDialog->speed = DIALOG_SPEED_FAST;
    gDialog->time = DIALOG_TIME_MAX;
    gDialog->text_width = text_width;
    gDialog->height = height;
    gDialog->tile = tile;
    gDialog->text_tiles = gDialog->layer->tiles + ((u32)tile << 5);
    gDialog->motion = WINDOW_GROW_BOTH_WAYS;
    gDialog->confirm_keys = 1;
    gDialog->silent = 1;
    gDialog->automatic = GetGameFlag(GAME_FLAG_AUTOMATIC_DIALOGS);
    table = SetUpDialogKind(gDialog, kind, entry, &input.prefix);
    if (input.prefix != 0)
        prefix = &input.prefix;
    LoadDialogText(table, prefix, *entry);
    gDialog->state = DIALOG_LAY_OUT;
}
