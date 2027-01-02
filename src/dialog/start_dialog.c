/* 0x0801174C StartDialog */
#include "ffta/unsigned_types.h"

struct DialogBackingData {
    u8 unknown_00[16];
    u8 *tile_data;
};
struct gDialog {
    struct DialogBackingData *first_data;
    void *second_data;
    u8 active;
    u8 unknown_09;
    u8 selector;
    u8 initialized;
    u16 format;
    u8 x;
    u8 y;
    u8 unknown_10;
    u8 height;
    u16 tile_index;
    u8 unknown_14[2];
    u16 scale_x;
    u16 scale_y;
    u8 width;
    u8 unknown_1b;
    u8 flag_252;
    u8 layout_columns;
    u8 layout_rows;
    u8 unknown_1f;
    u16 output_flags;
    u8 unknown_22[6];
    u8 pending;
    u8 unknown_29[727];
    u8 *tile_address;
    u8 unknown_304[1168];
};
struct DialogRecordInput {
    u8 prefix_byte;
    u8 padding[3];
    u16 record;
};
extern struct gDialog *gDialog;
extern void (*const ManagedDialogClearCallback)(void *, u32);
extern u8 ManagedDialogReadFlag(u16);
extern const u8 *SetUpDialogKind(struct gDialog *, u32, u16 *, u8 *);
extern void LoadDialogText(const u8 *, const u8 *, u32);

void StartDialog(struct gDialog *object,
                                  u8 selector, u32 record_input,
                                  struct DialogBackingData *first_data,
                                  void *second_data, u16 x, u16 y,
                                  u8 width, u8 height, u16 tile_index)
{
    struct DialogRecordInput input;
    const u8 *prefix = 0;
    u16 *record = &input.record;
    const u8 *bank;

    *record = record_input;
    gDialog = object;
    ManagedDialogClearCallback(object, 1940);
    gDialog->x = x;
    gDialog->y = y;
    gDialog->first_data = first_data;
    gDialog->second_data = second_data;
    gDialog->unknown_1f = 12;
    gDialog->layout_columns = 5;
    gDialog->layout_rows = 1;
    gDialog->selector = selector;
    gDialog->scale_x = 4096;
    gDialog->scale_y = 32768;
    gDialog->width = width;
    gDialog->height = height;
    gDialog->tile_index = tile_index;
    gDialog->tile_address =
        gDialog->first_data->tile_data + ((u32)tile_index << 5);
    gDialog->initialized = 1;
    gDialog->output_flags = 1;
    gDialog->pending = 1;
    gDialog->flag_252 = ManagedDialogReadFlag(0x252);
    bank = SetUpDialogKind(gDialog, selector,
                                     record, &input.prefix_byte);
    if (input.prefix_byte != 0)
        prefix = &input.prefix_byte;
    LoadDialogText(bank, prefix, *record);
    gDialog->active = 0;
}
