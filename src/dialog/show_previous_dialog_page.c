/* 0x08012C30 ShowPreviousDialogPage */
#include "ffta/unsigned_types.h"
typedef signed int s32;
extern u8 *gDialog;
extern u32 FindTextPage(const u8 *,u8);
extern u32 IsSpeechDialog(u8);
extern u32 IsSpeechOrNoticeDialog(u8);
extern void PlaceTextPen(void *,const void *);
extern void PlaceTextPenWithOffset(void *,const void *,u32,u32);
extern void SetTextPenColor(void *,u32);
extern void ClearTextTiles(void *,u16);
#define WORD(p,o) (*(u32 *)((p)+(o)))
#define HALF(p,o) (*(u16 *)((p)+(o)))
void ShowPreviousDialogPage(void);
void ShowPreviousDialogPage(void)
{
    u8 **root_address=&gDialog;
    u8 *state=*root_address;
    u8 *depth_slot=state+42;
    u16 stored_depth = *depth_slot;
    u32 raw_depth=stored_depth;
    u32 depth=raw_depth;
    u32 continuation;
    s32 row;
    if (depth==0) {
        WORD(state,776)=(u32)(state+1804);
        state[1804]=0x40;
        (*root_address)[1805]=0x63;
        {
            u8 *terminal_base=*root_address;
            u32 terminal_offset=1806;
            terminal_base[terminal_offset]=depth;
        }
        return;
    }
    {
        const u8 *source=state+780;
        raw_depth--;
        depth=0;
        *(state+42)=raw_depth;
        continuation=FindTextPage(source,(u8)raw_depth);
    }
    state=*root_address;
    WORD(state,776)=continuation;
    WORD(state,772)=WORD(state,768);
    state[64]=0;
    {
    u8 *reset_state=*root_address;
        s32 t3;
        s32 reset_flag=0x1000;
        HALF(reset_state,22)=reset_flag;
        t3 = 0x8000;
        HALF(reset_state,24)=reset_flag = t3;
    if ((u8)IsSpeechDialog(reset_state[10])) {
        u8 *extended_state=*root_address;
        PlaceTextPenWithOffset(extended_state+112,(const void *)WORD(extended_state,772),extended_state[26],1);
    } else {
        u8 *default_state=*root_address;
        PlaceTextPen(default_state+112,(const void *)WORD(default_state,772));
    }
    }
    if ((u8)IsSpeechOrNoticeDialog(gDialog[10]))
        SetTextPenColor(gDialog+112,5);
    row=0;
    while (row<(s32)(gDialog[17]>>1)) {
        u8 *row_state=gDialog;
        u32 *buffer_slot=(u32 *)(row_state+768);
        u32 row_width=row_state[26];
        u32 displacement=row*row_width;
        displacement <<= 6;
        ClearTextTiles((void *)(*buffer_slot+displacement),row_width<<1);
        row++;
    }
}
