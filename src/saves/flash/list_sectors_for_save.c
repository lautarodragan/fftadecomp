/* 0x0813AF98 ListSectorsForSave */
#include "ffta/unsigned_types.h"
struct SaveSectorList { u16 count; u8 sectors[0]; };
typedef char SectorArrayOffset[(u32)&(((struct SaveSectorList *)0)->sectors)==2?1:-1];
extern u16 gSaveSectors[16];
extern u16 gVBlankCount;
u8 ListSectorsForSave(u8 slot,struct SaveSectorList *candidates,
                                       struct SaveSectorList *owned)
{
    u16 count,index,sector;
    const u16 *scan_start;
    count=0;
    index=0;
    scan_start=&gVBlankCount;
    for(;index<=15;index++) {
        if((gSaveSectors[index]>>8)==slot)
            owned->sectors[count++]=index;
    }
    owned->count=count;
    sector=*scan_start&15;
    count=0;
    index=0;
    for(;index<=15;index++) {
        if(gSaveSectors[sector]==65535)
            candidates->sectors[count++]=sector;
        if(sector<=14)sector++;
        else sector=0;
    }
    for(index=0;index<owned->count;index++)
        candidates->sectors[count++]=owned->sectors[index];
    candidates->count=count;
    return count;
}
