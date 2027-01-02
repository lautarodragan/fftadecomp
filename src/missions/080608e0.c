/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
struct SceneObjectView { u8 unknown00[16]; u8 flags; };
struct SceneStateView { u8 unknown00[29]; u8 mode; u16 scene_id; u8 unknown20[1424]; void *handle; };
extern struct SceneStateView *SceneStatePointerView __asm__("Import_080608E0_StatePointer");
extern u32 UpdateDialog(void *);
extern void SetListCursorFlags(void *,u32);
extern void UpdateScrollArrowFlags(struct SceneObjectView *);
extern void SetCurrentDialog(void *);
extern void SetGameFlag(u32,u32);

u32 AdvanceSceneInputAndSpecialFlag(void *context)
{
    void *primary=(u8 *)context+92;
    struct SceneObjectView *secondary=(struct SceneObjectView *)((u8 *)context+112);
    struct SceneStateView **root;
    if (!(u16)UpdateDialog(context))
        return 0;
    root=&SceneStatePointerView;
    SetListCursorFlags(primary,(*root)->mode);
    if (secondary != 0) {
        secondary->flags &= 191;
        UpdateScrollArrowFlags(secondary);
    }
    SetCurrentDialog((*root)->handle);
    if ((*root)->scene_id==0x479)
        SetGameFlag(0x581,1);
    return 1;
}
