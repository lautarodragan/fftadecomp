#include "ffta/unsigned_types.h"

struct StatusUnit {
    u8 unknown_00[9];
    u8 level;
    u8 unknown_0a[16];
    u16 first_total;
    u8 unknown_1c[2];
    u16 second_total;
    u8 unknown_20[182];
    u16 points;
};
struct StatusView {
    u8 unknown_00[12];
    struct StatusUnit *unit;
    u16 flags;
};
struct Game {
    u8 unknown_00[181];
    u8 alternate_layout;
};
extern struct Game gTextContext;
extern u8 *gResources;
extern void Decimal(u8 *, u32, u32);
extern void Labeled(u8 *, u32, u32);
extern void Split(u8 *, u32, u32, u32, u32);
extern void QueryCounts(void *, void *, u16 *, u16 *);
extern void Indicators(void *);
extern void TemplateCopy(u32, u32);
extern void *NextRequest(void);
extern void QueueDmaCopy32(void *, const void *, void *, u16);
extern void QueueDmaFill32(void *, u32, void *, u16);

void TaskConstructor45_0002C270(struct StatusView *view)
{
    u16 current;
    u16 total;
    u32 second_tile;
    u16 suppressed = view->flags & 16;

    if (suppressed)
        return;
    Decimal((u8 *)view + 1000, view->unit->points, 608);
    QueryCounts(view, view->unit, &current, &total);
    Labeled((u8 *)view + 1128, current, 928);
    Decimal((u8 *)view + 1192, total, 1216);
    /* Set before the branch: a constant whose only use is in another block is
     * moved to that use, here after the fifth argument's store. */
    second_tile = 1088;
    if (gTextContext.alternate_layout == 0) {
        u32 tile;

        QueueDmaCopy32(NextRequest(), gResources + 0xBDC, (void *)0x060139C0, 16);
        tile = 1024;
        Decimal((u8 *)view + 1064, view->unit->level, tile);
        QueueDmaFill32(NextRequest(), 0, (void *)0x060139A0, 8);
        QueueDmaFill32(NextRequest(), 0, (void *)0x06013AA0, 24);
        QueueDmaFill32(NextRequest(), 0, (void *)0x06013D40, 8);
    } else {
        TemplateCopy(992, 160);
        TemplateCopy(992, 416);
        Split((u8 *)view + 1256, view->unit->first_total, 192, 1024, 0);
        Split((u8 *)view + 1384, view->unit->second_total, 448, second_tile, 1);
    }
    Indicators(view->unit);
}
