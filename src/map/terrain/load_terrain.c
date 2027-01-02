/* 0x0801F438 LoadTerrain */
#include "ffta/unsigned_types.h"
extern void BiosCpuFastSet(const void *,void *,u32);
extern void BiosLz77UnCompWram(const void *,void *);
extern void WriteTerrainRuns(const u8 *,const u16 *);
struct TerrainSourceHeader { u32 format:8; u32 index:24; } __attribute__((packed));
struct TerrainMapRecord { u8 unknown00[16]; u32 terrain_relative; u8 unknown14[68]; } __attribute__((packed));
typedef char CheckHeaderSize[sizeof(struct TerrainSourceHeader)==4?1:-1];
typedef char CheckRecordSize[sizeof(struct TerrainMapRecord)==88?1:-1];
typedef char CheckTerrainOffset[(u32)&((struct TerrainMapRecord *)0)->terrain_relative==16?1:-1];
extern const struct TerrainMapRecord gMapResources[];
extern u8 gMapCells[],gMapTerrainScratch[];

void LoadTerrain(const u8 *);
void LoadTerrain(const u8 *source)
{
    const struct TerrainSourceHeader *header=(const struct TerrainSourceHeader *)source;
    const u8 *runs;
    u32 empty;
    if(header->format==16) {
        BiosLz77UnCompWram(source,gMapCells);
        return;
    }
    if(header->format==1) {
        u32 index=header->index;
        if(index!=0xffffff) {
            const struct TerrainMapRecord *record=&gMapResources[index];
            u32 offset=record->terrain_relative;
            LoadTerrain((const u8 *)gMapResources+offset);
        } else {
            empty=0;
            BiosCpuFastSet(&empty,gMapCells,0x01000080);
        }
        runs=source+4;
        goto apply_runs;
    }
    if(header->format!=17)goto raw_copy;
    {
        u32 index=header->index;
        if(index!=0xffffff) {
            const struct TerrainMapRecord *record=&gMapResources[index];
            u32 offset=record->terrain_relative;
            LoadTerrain((const u8 *)gMapResources+offset);
        } else {
            empty=0;
            BiosCpuFastSet(&empty,gMapCells,0x01000080);
        }
        BiosLz77UnCompWram(source+4,gMapTerrainScratch);
        runs=gMapTerrainScratch;
    }
apply_runs:
    WriteTerrainRuns(runs,0);
    goto done;
raw_copy:
    BiosCpuFastSet(source+4,gMapCells,128);
done:
    return;
}
