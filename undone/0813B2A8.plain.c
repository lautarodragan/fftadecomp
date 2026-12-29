/* Pure-C alternative for 0x0813B2A8 (470 B + 2 alignment), lane F 2026-12-29.
 * Same size as the original; 183 bytes differ, all register allocation:
 * the ROM keeps the header copy in r10 and the loop index in r3 with
 * caller-save stores to sp+48, and shares one EraseFlashSector call between
 * the program and verify failure arms; here the header copy is spilled to
 * sp+48 instead.  The block order (success block before the loop, single
 * failure exit) needs the gotos.  Bindings: gFlash 0x0200F370,
 * ProgramFlashSector 0x0200F36C, EraseFlashSector 0x0200F37C,
 * gFlashTimerIntrSlot 0x030008E8, gSaveSignature 0x08149FF8, gSaveSequence
 * 0x03000860, SetFlashTimerIntr 0x08141984, VerifyFlashSector 0x08141BE0,
 * CalculateSaveChecksum 0x0813ADF0, CollectSaveSectorCandidates 0x0813AF98,
 * RefreshSaveSectorMap 0x0813AE30. */
#include "libraries/flash/agb_flash.h"

/* Flash save slots: a slot is written as 4 KiB sectors (block 3 first,
 * block 0 last), each programmed and verified, retrying on spare sectors;
 * the sectors of the slot's previous copy are erased afterwards. */

struct SaveSectorList {
    u16 count;
    u8 sectors[18];
};

struct SaveHeader {
    u8 signature[8];
    u32 sequence;
    u32 checksum;
    u8 slot;
    u8 unknown_11;
    u8 sectors[4];
    u8 unknown_16;
    u8 extended;
    u8 enabled_a;
    u8 enabled_b;
};

#define NULL ((void *)0)

extern void *memcpy(void *dest, const void *src, unsigned long size);

extern void (*gFlashTimerIntrSlot)(void);            /* 0x030008E8 */
extern const struct SaveHeader gSaveSignature;        /* 0x08149FF8, 10 bytes used */
extern u32 gSaveSequence;                             /* 0x03000860 */

extern u32 CalculateSaveChecksum(const u8 *image, u32 length, u32 seed);
extern void CollectSaveSectorCandidates(u8 slot, struct SaveSectorList *candidates,
                                        struct SaveSectorList *previous);
extern void RefreshSaveSectorMap(void);

u32 WriteSaveSlot(u8 slot, u8 *image)
{
    struct SaveSectorList candidates;
    struct SaveSectorList previous;
    u8 selected[4];
    u32 result;
    u32 length;
    struct SaveHeader *header;
    u8 extended;
    u16 block;
    u16 i;
    u16 failures;

    length = 0x3CA8;
    if (slot <= 1)
        length = 0x2FC4;
    result = 0;
    header = (struct SaveHeader *)image;
    if (gFlash == NULL)
        goto fail;
    if (SetFlashTimerIntr(2, &gFlashTimerIntrSlot) != 0) {
        gFlash = NULL;
        goto fail;
    }
    if (gFlash == NULL)
        goto fail;

    extended = 1;
    if (slot <= 1)
        extended = 0;
    memcpy(header, &gSaveSignature, 10);
    header->sequence = gSaveSequence + 1;
    header->checksum = 0;
    header->slot = slot;
    header->sectors[0] = 0;
    header->sectors[1] = 0;
    header->sectors[2] = 0;
    header->sectors[3] = 0;
    header->unknown_16 = 0;
    header->extended = extended;
    header->enabled_a = 1;
    header->enabled_b = 1;
    header->checksum = CalculateSaveChecksum(image, length, 0);

    CollectSaveSectorCandidates(slot, &candidates, &previous);
    if (candidates.count > 3)
        goto program;
    goto fail;

done:
    result = 1;
    goto refresh;

program:
    block = 3;
    for (i = 0; i < candidates.count; i++) {
        u8 sector = candidates.sectors[i];
        u8 *chunk;

        selected[block] = sector;
        if (block == 0) {
            header->sectors[0] = selected[0];
            header->sectors[1] = selected[1];
            header->sectors[2] = selected[2];
            header->sectors[3] = selected[3];
        }
        chunk = image + (block << 12);
        if (ProgramFlashSector(sector, chunk) != 0) {
            EraseFlashSector(sector);
        } else if (VerifyFlashSector(sector, chunk) != 0) {
            EraseFlashSector(sector);
        } else {
            if (block == 0)
                goto done;
            block--;
        }
    }
refresh:
    RefreshSaveSectorMap();
    if (result == 0)
        goto fail;

    failures = 0;
    for (i = 0; i < previous.count;) {
        if (EraseFlashSector(previous.sectors[i]) != 0) {
            if (failures++ <= 3)
                continue;
        }
        i++;
        failures = 0;
    }
    return 1;

fail:
    return 0;
}
