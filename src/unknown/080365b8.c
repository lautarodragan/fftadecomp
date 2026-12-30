#include "ffta/unsigned_types.h"
#define ADDRESS_03002810 0x03002810
#define ADDRESS_03000E30 0x03000e30

/* Field roles are inferred from accesses; unknown bytes remain unnamed. */
typedef struct ScenePositionRecord {
    u8 flags;               /* +0: bit 0 allows display position updates */
    u8 unknown_1[2];
    u8 mode_flags;          /* +3: low bits select full-height behavior */
    u8 unknown_4[2];
    u16 source_y;           /* +6 */
    u16 bottom_y;           /* +8 */
    u8 previous_source_y;  /* +10 */
    u8 visible_height;     /* +11 */
    u16 top_y;              /* +12 */
    u8 unknown_14[4];
    u8 layout_mode;         /* +18: observed modes 0, 1, and 2 */
} ScenePositionRecord;

extern void SetDisplayRecordPosition(void *display, u16 slot, u8 y, u8 height);

/* The state pointer is reread at the observed boundaries. */
#define SCENE ((u8 *)*(volatile u32 *)ADDRESS_03002810)
#define RECORD ((ScenePositionRecord *)*(u32 *)(SCENE + 4))

static __inline__ void *GetActiveDisplayRecords(void)
{
    void **display_base = (void **)ADDRESS_03000E30;
    /* Keep the base load followed by a +4 field load, as in retail. */
    return display_base[1];
}

#define DISPLAY GetActiveDisplayRecords()

/* Refresh the vertical display window and its one-byte transition timer. */
void UpdateScenePositionRecord(void)
{
    u32 shift;
    u32 height;
    u32 shift_gate;
    ScenePositionRecord *record;
    u8 *scene;

    record = RECORD;
    /* A nonzero low-seven-bit phase chooses an eight-pixel adjustment. */
    shift_gate = (((u8 *)record)[0x8c] - 1) & 0x7f;
    shift = 0;
    if (shift_gate != 0)
        shift -= 8;
    record->previous_source_y = (u8)record->source_y;

    record = RECORD;
    {
        u32 bottom = record->bottom_y;
        u32 top = record->top_y;
        /* Preserve the retail subtraction and 16-bit wrap before clamping. */
        bottom -= top;
        height = (u16)bottom;
    }
    if (height > 239)
        height = 240;
    record->visible_height = (u8)height;

    scene = SCENE;
    if (*(u16 *)(scene + 0x9e) == 0) {
        record = *(ScenePositionRecord **)(scene + 4);
        if ((record->flags & 1) != 0 && scene[0xf3e] == 0) {
            switch (record->layout_mode) {
            case 0:
                SetDisplayRecordPosition(DISPLAY, 0, record->previous_source_y,
                                         (u8)height);
                break;
            case 1:
                if ((record->mode_flags & 15) > 2)
                    SetDisplayRecordPosition(DISPLAY, 0,
                                             (u8)(record->previous_source_y + shift),
                                             (u8)(height - shift));
                else
                    SetDisplayRecordPosition(DISPLAY, 0, record->previous_source_y, 240);
                break;
            case 2:
                if ((record->mode_flags & 7) > 1)
                    SetDisplayRecordPosition(DISPLAY, 0,
                                             (u8)(record->previous_source_y + shift),
                                             (u8)(height - shift));
                else
                    SetDisplayRecordPosition(DISPLAY, 0, record->previous_source_y, 240);
                break;
            }
            goto after_display;
        }
    }
    SetDisplayRecordPosition(DISPLAY, 0, RECORD->previous_source_y, 240);
after_display:
    {
        u32 scene_address =
            *(volatile u32 *)ADDRESS_03002810;
        u8 *counter;
        counter = (u8 *)(scene_address + 0xf3e);
        if (*counter != 0)
            --*counter;
    }
}
