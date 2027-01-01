#include "ffta/unsigned_types.h"
typedef signed short s16;

struct SelectionPhaseWidget {
    void *callback;
    void *data;
    u16 x;
    u16 y;
    u16 counter;
    u16 y_offset;
    u8 flags;
    u8 blink;
    u8 phase;
    u8 unknown_13;
};
struct SelectionPhaseDrawingState {
    u8 unknown[176];
    s16 tile_offset;
};
extern struct SelectionPhaseDrawingState SelectionPhaseDrawingState;
extern const u8 SelectionPhasePlainSprite[];
extern const u8 SelectionPhaseTransformedSprite[];
extern void SubmitSelectionPhasePlain(const u8 *, u32, u32, u32, u32, u32);
extern void SubmitSelectionPhaseTransformed(const u8 *, u32, u32, u32,
                                            u8, u8, u32, u32, u32, u8, u32);

static inline void DrawManagedSelectionPhaseBody(struct SelectionPhaseWidget *widget)
{
    if (widget->flags & 4) {
        SubmitSelectionPhasePlain(SelectionPhasePlainSprite,
                                  widget->x + 15,
                                  1 + (widget->y + widget->y_offset),
                                  widget->phase + SelectionPhaseDrawingState.tile_offset,
                                  0, 0);
    } else {
        int x_offset = (widget->flags & 8) ? 24 : 0;

        SubmitSelectionPhaseTransformed(SelectionPhaseTransformedSprite,
                                        widget->x + x_offset,
                                        widget->y + widget->y_offset, 0,
                                        0, 0, (widget->flags >> 3) & 1, 0, 0, 0, 0);
    }
}

void DrawManagedSelectionPhase(struct SelectionPhaseWidget *widget)
{
    struct SelectionPhaseWidget *widget_view = widget;
    DrawManagedSelectionPhaseBody(widget_view);
}
