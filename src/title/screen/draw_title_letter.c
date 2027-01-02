/* 0x08136944 DrawTitleLetter */
#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef struct NativeIntroDrawRow {
    const u8 *sprite_list;
    u8 state, affine_enabled;
    u16 tick;
    s16 x,y,start_x,start_y,target_x,target_y;
    s16 scale_x,scale_y;
    u8 draw_flag;
} NativeIntroDrawRow;
extern void DrawScaledSprite(const u8*,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
extern void DrawSprite(const u8*,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
void DrawTitleLetter(NativeIntroDrawRow *row);
void DrawTitleLetter(NativeIntroDrawRow *row)
{
    if(row->draw_flag) {
        if(row->affine_enabled) {
            DrawScaledSprite(row->sprite_list,row->x,row->y,0,
                0,0,0,2,0,row->scale_x,row->scale_y,0,1);
        } else {
            DrawSprite(row->sprite_list,row->x,row->y,0,
                0,0,0,0,0,2,0);
        }
    }
}
