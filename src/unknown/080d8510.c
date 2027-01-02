#include "ffta/unsigned_types.h"
typedef signed short s16;
extern u32 GetCellHeight(u32,u32);
extern void CellToWorld(u32,u32,u32,s16*,s16*,s16*);
extern void WorldToMap(s16,s16,s16,u16*,u16*,u16*);
extern u32 MoveCameraEased(int,int,u32,u32,u32);

u32 QueryTilePositionBoundary(u32 x_word,u32 y_word) __asm__("RemainingBand43_000D8510");
u32 QueryTilePositionBoundary(u32 x_word,u32 y_word)
{
    s16 current_x,current_height,current_y;
    u16 projected_x,projected_y,projected_depth;
    u32 x=(u8)x_word,y=(u8)y_word;
    u32 kind,low_result;
    int adjusted_y;
    kind=(u8)GetCellHeight(x,y);
    CellToWorld(x,kind,y,&current_x,&current_height,&current_y);
    WorldToMap(current_x,current_height,current_y,
                       &projected_x,&projected_y,&projected_depth);
    projected_x-=120;
    adjusted_y=projected_y-96;
    projected_y=adjusted_y;
    low_result=(u16)MoveCameraEased((s16)projected_x,
                                                (s16)adjusted_y,4,16,4);
    return (0u-low_result)>>31;
}
