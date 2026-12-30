#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef void (*CopyBytes)(void *, const void *, u32);
struct ActionPositions { u16 x, y, x_copy, y_copy, x_other, y_other, x_next, y_next; };
struct WidgetPosition { u8 before_xy[8]; u16 x, y; };
struct ActionWork { u8 text[44]; u8 *widget; u32 vram; };
extern u8 *ActionRootCell;
extern u8 ActionScratch[], ActionSecondConverted[], ActionPalette[];
extern u8 ActionWordBank[], ActionCoordinateBank[];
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
void TaskConstructor45_000280F4(u8 *object_argument)
{
    struct ActionWork work;
    register u8 *object asm("r9") = object_argument;
    u8 *root;
    u8 *word_bank;
    register u8 *scratch asm("r4");
    register u8 *append asm("r6");
    void *request;
    u8 *converted;
    const u8 *palette;
    u32 selection;
    u8 *coordinates;
    work.widget = object_argument + 88;
    {
        register u8 **initial_cell asm("r1") = &ActionRootCell;
        u8 *initial_root;
        initial_root = *initial_cell;
        root = initial_root;
    }
    request = root + 708;
    {
        register u32 initial_vram asm("r2") = 0x06015800;
        work.vram = initial_vram;
    }
    scratch = ActionScratch;
    {
        CopyBytes *copy_cell = &ActionCopyCell;
        const u8 *palette_argument;
        CopyBytes copy;
        palette_argument = GetActionPalette_080CBABC(0);
        copy = *copy_cell;
        copy(ActionPalette, palette_argument, 32);
    }
    {
        void *submitted = request;
        u32 source_argument;
        u32 destination_argument;
        request = root + 736;
        source_argument = (u32)scratch;
        destination_argument = work.vram;
        QueueActionDma_08000ADC(submitted, source_argument, destination_argument, 160);
    }
    {
        u32 increment = 640;
        register u32 next_vram asm("r1");
        next_vram = work.vram + increment;
        work.vram = next_vram;
        scratch += increment;
    }
    ActionClearCell(scratch, 512);
    work.text[0] = 140;
    work.text[1] = 101;
    WriteActionPrefix_08018CB8(work.text + 2, -2);
    append = work.text + 5;
    {
        u8 *bank_start = ActionWordBank;
        word_bank = bank_start;
    }
    CopyActionText_08018C24(append, *(const u8 **)(word_bank + 220));
    {
        register u8 **text_cell asm("r2") = &ActionRootCell;
        RenderActionText_08015110(*text_cell + 52, (u32)scratch, work.text, 5, 1);
    }
    {
        register u32 converted_offset asm("r2") = 512;
        asm("" : "+r" (converted_offset));
        converted = scratch + converted_offset;
    }
    ReorderActionText_0802807C(converted, scratch);
    {
        void *submitted = request;
        register u32 source_argument asm("r1");
        u32 destination_argument;
        request = root + 764;
        source_argument = (u32)converted;
        destination_argument = work.vram;
        QueueActionDma_08000ADC(submitted, source_argument, destination_argument, 128);
    }
    {
        u32 next_vram = work.vram;
        u32 increment;
        increment = 512;
        next_vram += increment;
        work.vram = next_vram;
        {
            register u32 scratch_step asm("r2") = 1024;
            asm("" : "+r" (scratch_step));
            scratch += scratch_step;
        }
        ActionClearCell(scratch, increment);
    }
    {
        u32 increment = 224;
        register u8 *word_cell asm("r2");
        word_bank += increment;
        asm("" : "+r" (word_bank));
        word_cell = word_bank;
        {
            const u8 *source_text = *(const u8 **)word_cell;
            CopyActionText_08018C24(append, source_text);
        }
    }
    {
        register u8 **text_cell asm("r1") = &ActionRootCell;
        void *text_context;
        register u32 initialization_flags asm("r2");
        text_context = *text_cell + 52;
        initialization_flags = 1;
        RenderActionText_08015110(text_context, (u32)scratch, work.text, 5,
                                 initialization_flags);
    }
    {
        u8 *converted_argument = ActionSecondConverted;
        asm("" : "+r" (converted_argument));
        ReorderActionText_0802807C(converted_argument, scratch);
    }
    {
        register void *submitted asm("r0") = request;
        u32 source_argument;
        register u32 destination_argument asm("r2");
        source_argument = (u32)ActionSecondConverted;
        destination_argument = work.vram;
        QueueActionDma_08000ADC(submitted, source_argument, destination_argument, 128);
    }
    selection = GetActionSelection_08027D10();
    coordinates = ActionCoordinateBank + selection * 20;
    object += 128;
    {
        u32 first_coordinate = coordinates[0] * 8;
        struct ActionPositions *positions;
        positions = (struct ActionPositions *)object;
        positions->x_copy = first_coordinate;
        positions->y_copy = coordinates[1] * 8;
        positions->x = coordinates[0] * 8;
        positions->y = coordinates[1] * 8;
        positions->x_next = (coordinates[0] + 1) * 8;
        positions->y_next = (coordinates[1] + 2) * 8;
        positions->x_other = coordinates[0] * 8;
        positions->y_other = coordinates[1] * 8;
    }
    {
        register void (*callback)(void *) asm("r2") = DrawActionWidget_08017E80;
        InitializeActionWidget_08017C28(work.widget, 0, callback, 7);
    }
    {
        struct ActionPositions *positions = (struct ActionPositions *)object;
        register struct WidgetPosition *widget asm("r2");
        u32 adjusted;
        adjusted = positions->x_copy - 6;
        widget = (struct WidgetPosition *)work.widget;
        widget->x = adjusted;
        adjusted = positions->y_copy + 3;
        widget->y = adjusted;
    }
}
