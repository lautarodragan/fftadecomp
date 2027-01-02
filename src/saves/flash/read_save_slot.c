/* 0x0813B57C ReadSaveSlot */
#include "ffta/types.h"

#include "saves/save.h"

enum { SAVE_SECTOR_BYTES = 0x1000, SAVE_SECTOR_BYTE_MASK = 0xfff, SAVE_READ_LAST_RETRY = 2 };

struct SaveSlotSectorList { u16 count; u8 sectors[16]; };
typedef char SaveSlotSectorListSize[sizeof(struct SaveSlotSectorList)==20?1:-1];
extern const void *gFlash;
extern const u8 gSaveSignature[8];
extern u8 gLastSaveSlot;
extern u32 ListSectorsOfSave(u8,struct SaveSlotSectorList *);
extern void ReadFlash(u16,u32,void *,u32);
extern int memcmp(const void *,const void *,u32);
extern u32 UpdateCrc32(const u8 *,u32,u32);
u32 ReadSaveSlot(u8 slot,u8 *image)
{
    struct SaveSlotSectorList sectors;
    u32 length = SAVE_BYTES_SUSPEND;
    SaveHeader *header;
    u32 last_sector_bytes;
    u16 attempt;
    u32 valid;
    if (slot <= SAVE_SLOT_2)
        length = SAVE_BYTES;
    header = (SaveHeader *)image;
    if (gFlash == 0)
        return 0;
    if ((u8)ListSectorsOfSave(slot,&sectors) != 4)
        return 0;
    last_sector_bytes = length - ((((length + SAVE_SECTOR_BYTE_MASK) >> 12) - 1) << 12);
    valid = 0;
    for (attempt = 0; attempt <= SAVE_READ_LAST_RETRY; ++attempt) {
        u16 sector_index;
        for (sector_index = 0; sector_index < sectors.count; ++sector_index) {
            u8 sector = sectors.sectors[sector_index];
            if (sector_index < sectors.count - 1)
                ReadFlash(sector,0,image + sector_index * SAVE_SECTOR_BYTES,SAVE_SECTOR_BYTES);
            else
                ReadFlash(sector,0,image + sector_index * SAVE_SECTOR_BYTES,last_sector_bytes);
        }
        if (memcmp(image,gSaveSignature,SAVE_SIGNATURE_BYTES) == 0) {
            u32 expected_checksum = header->checksum;
            header->checksum = 0;
            header->sectors[0] = 0;
            header->sectors[1] = 0;
            header->sectors[2] = 0;
            header->sectors[3] = 0;
            header->unknown_16 = 0;
            if (UpdateCrc32(image,length,0) == expected_checksum) {
                header->checksum = expected_checksum;
                valid = 1;
                break;
            }
        }
    }
    if (valid) {
        if (slot <= SAVE_SLOT_2)
            gLastSaveSlot = slot;
        return 1;
    }
    return 0;
}
