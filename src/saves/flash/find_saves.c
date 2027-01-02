/* 0x0813AE30 FindSaves */
#include "ffta/unsigned_types.h"
typedef signed int s32;
#include "saves/save.h"
extern u32 gSaveSequence;
extern u8 gExistingSaves;
extern u16 gSaveSectors[16];
extern u8 gLastSaveSlot;
extern const u8 gSaveSignature[8];
extern void ReadFlash(u16,u32,void *,u32);
extern int memcmp(const void *,const void *,u32);
void FindSaves(void)
{
    SaveHeader header;
    /* Native workspace spans16B; only slots0..2 are accessed. */
    s32 best_version[4];
    u8 best_sector[3];
    u32 selected_slot;
    u16 index,slot,sector;
    selected_slot=255;
    gSaveSequence=0;
    gExistingSaves=0;
    for(index=0;index<=15;index++)gSaveSectors[index]|=SAVE_SECTOR_FREE;
    for(slot=0;slot<=SAVE_SLOT_SUSPEND;slot++) {
        best_version[slot]=-1;
        best_sector[slot]=255;
        for(sector=0;sector<=15;sector++) {
            ReadFlash(sector,0,&header,128);
            if(memcmp(&header,gSaveSignature,SAVE_SIGNATURE_BYTES)==0 && header.slot==slot) {
                gExistingSaves|=1<<slot;
                if(best_version[slot]<(s32)header.sequence) {
                    best_version[slot]=header.sequence;
                    best_sector[slot]=sector;
                }
                if(gSaveSequence<header.sequence) {
                    gSaveSequence=header.sequence;
                    if(slot<=SAVE_SLOT_2)selected_slot=(u8)slot;
                }
            }
        }
    }
    for(slot=0;slot<=SAVE_SLOT_SUSPEND;slot++) {
        if(best_sector[slot]!=255) {
            ReadFlash(best_sector[slot],0,&header,128);
            gSaveSectors[header.sectors[0]]=slot<<8;
            gSaveSectors[header.sectors[1]]=(slot<<8)|1;
            gSaveSectors[header.sectors[2]]=(slot<<8)|2;
            gSaveSectors[header.sectors[3]]=(slot<<8)|3;
        }
    }
    if(selected_slot!=255)gLastSaveSlot=*(u8 *)&selected_slot;
    else gLastSaveSlot=0;
}
