#include "ffta/unsigned_types.h"
typedef signed char s8;
struct SelectionTextData { u8 unknown00[21]; u8 width_units; };
struct SelectionTextWorkspace { u8 unknown00[16]; u8 *tile_base; };
extern struct SelectionTextWorkspace gSelectionTextWorkspace;
extern u8 *gSceneStateRoot;
extern u32 GetListRowTile(struct SelectionTextData *,u32);
extern void ClearTextTiles(void *,u16);
extern u32 DrawTextLine(void *,u32,const u8 *,u32,u32);

void RenderSelectionText(const u8 *text,struct SelectionTextData *data,
                            s8 row,u8 glyph)
    asm("SceneTaskDependency_0005C3D4");
void RenderSelectionText(const u8 *text,struct SelectionTextData *data,
                            s8 row,u8 glyph)
{
    u32 tile_offset=GetListRowTile(data,row);
    u8 *destination=gSelectionTextWorkspace.tile_base+((u32)(u16)tile_offset<<5);
    ClearTextTiles(destination,data->width_units*2);
    /* This is an embedded context, not a word loaded from offset0x1184. */
    DrawTextLine(gSceneStateRoot+0x1184,(u32)destination,text,glyph,1);
}
