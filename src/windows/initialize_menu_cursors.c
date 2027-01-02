/* 0x08015D58 InitializeMenuCursors */
#include "ffta/unsigned_types.h"
struct ManagedController {
    u8 unknown_00[20]; u16 flags; u8 unknown_16[22];
    u8 shared_data[32]; u8 primary[20]; u8 secondary[20];
};
extern void InitializeListCursor(void *, void *, void *, u32);
extern void InitializeScrollArrows(void *, void *, void *, u32);
void InitializeMenuCursors(struct ManagedController *controller,
                                  void *primary_callback, void *secondary_callback)
{
    void *data = controller->shared_data;
    u32 flags = 3;
    if (controller->flags & 0x100) flags = 7;
    if ((controller->flags & 0xc0) == 0x80) flags |= 8;
    InitializeListCursor(controller->primary, data, primary_callback, flags);
    flags = (controller->flags & 2) ? 49 : 0;
    InitializeScrollArrows(controller->secondary, data, secondary_callback, flags);
}
