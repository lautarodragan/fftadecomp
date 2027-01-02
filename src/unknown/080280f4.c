#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef void (*CopyBytes)(void *, const void *, u32);
struct ActionPositions { u16 x, y, x_copy, y_copy, x_other, y_other, x_next, y_next; };
struct WidgetPosition { u8 before_xy[8]; u16 x, y; };
struct ActionWork { u8 text[44]; u8 *widget; u32 vram; };
struct ActionRoot;
extern struct ActionRoot *ActionRootCell;
extern u8 ActionScratch[], ActionPalette[];
extern const u8 *const ActionWordBank[];
struct ActionCoordinates;
extern CopyBytes ActionCopyCell;
extern void (*ActionClearCell)(void *, u32);
extern const u8 *GetActionPalette_080CBABC(u32);
extern void QueueActionDma_08000ADC(void *, u32, u32, u16);
extern u16 WriteActionPrefix_08018CB8(u8 *, s8);
extern u16 CopyActionText_08018C24(u8 *, const u8 *);
extern u32 RenderActionText_08015110(void *, u32, const u8 *, u32, u32);
extern void ReorderActionText_0802807C(u8 *, const u8 *);
extern u32 GetActionSelection_08027D10(void);
extern void DrawActionWidget_08017E80(void *);
extern void InitializeActionWidget_08017C28(void *, void *, void (*)(void *), u32);
struct ActionRequest { u8 unknown_00[28]; };
struct ActionRoot {
    u8 unknown_000[52];
    u8 text_context[656];
    u8 first_request[28];
    u8 second_request[28];
    u8 third_request[28];
};
struct ActionCoordinates { u8 x, y; u8 unknown_02[18]; };
extern const struct ActionCoordinates ActionCoordinateBank[];
struct ActionObject {
    u8 unknown_00[88];
    struct WidgetPosition widget;
    u8 unknown_64[28];
    struct ActionPositions positions;
};

/* Output of the second label. Two loads of it share one pool word. */
#define SECOND_CONVERTED ((u8 *)0x02004530)
#define ADVANCE_TILES(vram_bytes, buffer_bytes) do { \
        vram += (vram_bytes); \
        scratch += (buffer_bytes); \
    } while (0)
#define CLEAR_TILES(tiles) { \
        void (**clear)(void *, u32) = &ActionClearCell; \
        (*clear)((tiles), 512); \
    }

/* Inlines: the argument registers are set in order, constants in place. */
static inline void ReorderText(u8 *output, const u8 *tiles)
{
    ReorderActionText_0802807C(output, tiles);
}

static inline void QueueDma(void *request, u32 source, u32 vram, u16 count)
{
    QueueActionDma_08000ADC(request, source, vram, count);
}

void TaskConstructor45_000280F4(struct ActionObject *object)
{
    u8 text[44];
    struct WidgetPosition *widget = &object->widget;
    struct ActionRoot *root = ActionRootCell;
    const struct ActionCoordinates *coordinates;
    struct ActionRequest *request = (struct ActionRequest *)root->first_request;
    u32 vram = 0x06015800;
    u8 *scratch = ActionScratch;
    const u8 *const *word;
    struct ActionPositions *positions;

    {
        CopyBytes *cell = &ActionCopyCell;
        const u8 *palette = GetActionPalette_080CBABC(0);
        CopyBytes copy = *cell;

        copy(ActionPalette, palette, 32);
    }
    QueueDma(request++, (u32)scratch, vram, 160);
    ADVANCE_TILES(640, 640);
    CLEAR_TILES(scratch);
    text[0] = 140;
    text[1] = 101;
    WriteActionPrefix_08018CB8(text + 2, -2);
    CopyActionText_08018C24(text + 5, (word = ActionWordBank)[55]);
    RenderActionText_08015110(ActionRootCell->text_context, (u32)scratch, text, 5, 1);
    ReorderText(scratch + 512, scratch);
    QueueDma(request++, (u32)(scratch + 512), vram, 128);
    ADVANCE_TILES(512, 1024);
    CLEAR_TILES(scratch);
    word += 56;
    CopyActionText_08018C24(text + 5, *word);
    RenderActionText_08015110(ActionRootCell->text_context, (u32)scratch, text, 5, 1);
    ReorderText(SECOND_CONVERTED, scratch);
    QueueDma(request, (u32)SECOND_CONVERTED, vram, 128);
    coordinates = &ActionCoordinateBank[GetActionSelection_08027D10()];
    positions = &object->positions;
    positions->x_copy = coordinates->x * 8;
    positions->y_copy = coordinates->y * 8;
    positions->x = coordinates->x * 8;
    positions->y = coordinates->y * 8;
    positions->x_next = (coordinates->x + 1) * 8;
    positions->y_next = (coordinates->y + 2) * 8;
    positions->x_other = coordinates->x * 8;
    positions->y_other = coordinates->y * 8;
    InitializeActionWidget_08017C28(widget, 0, DrawActionWidget_08017E80, 7);
    widget->x = positions->x_copy - 6;
    widget->y = positions->y_copy + 3;
}
