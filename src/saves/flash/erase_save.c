/* 0x0813BC7C EraseSave */
#include "ffta/unsigned_types.h"
typedef signed int s32;
extern u16 gSaveSectors[16];
extern u32 (*gSaveSectorAction)(u16);
extern void WaitForVBlanks(u32);
extern void FindSaves(void);
void EraseSave(u32 slot_raw)
{
    u32 shifted_slot=slot_raw<<24;
    s32 index=0;
    u32 slot=shifted_slot>>24;
    for(;index<=15;index++) {
        u32 owner=gSaveSectors[index]>>8;
        if(owner==slot || owner==255) {
            u32 (**action)(u16)=&gSaveSectorAction;
            u16 sector=index;
            if((u16)(*action)(sector)!=0) {
                WaitForVBlanks(10);
                if((u16)(*action)(sector)!=0) {
                    WaitForVBlanks(10);
                    (*action)(sector);
                }
            }
        }
    }
    FindSaves();
}
