/* 0x08017E80 DrawListCursor */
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
struct gTextContext {
    u8 unknown[176];
    s16 tile_offset;
};
extern struct gTextContext gTextContext;
extern const u8 gListMarkImage[];
extern const u8 gListHandImage[];
extern void DrawFrontSpritePlain(const u8 *, u32, u32, u32, u32, u32);
extern void DrawFrontSprite(const u8 *, u32, u32, u32,
                                            u8, u8, u32, u32, u32, u8, u32);

static inline void DrawManagedSelectionPhaseBody(struct SelectionPhaseWidget *widget)
{
    if (widget->flags & 4) {
        DrawFrontSpritePlain(gListMarkImage,
                                  widget->x + 15,
                                  1 + (widget->y + widget->y_offset),
                                  widget->phase + gTextContext.tile_offset,
                                  0, 0);
    } else {
        int x_offset = (widget->flags & 8) ? 24 : 0;

        DrawFrontSprite(gListHandImage,
                                        widget->x + x_offset,
                                        widget->y + widget->y_offset, 0,
                                        0, 0, (widget->flags >> 3) & 1, 0, 0, 0, 0);
    }
}

void DrawListCursor(struct SelectionPhaseWidget *widget)
{
    struct SelectionPhaseWidget *widget_view = widget;
    DrawManagedSelectionPhaseBody(widget_view);
}
