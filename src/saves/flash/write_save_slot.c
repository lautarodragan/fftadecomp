/* Complete [0x0813B2A8, 0x0813B47E): 470 bytes plus 2 alignment bytes.
 *
 * Writes one save slot to flash. The image starts with a header (signature,
 * sequence, checksum, slot and the four sectors that hold it); it is
 * written as four 4 KiB sectors, part 3 first and part 0 last. Each part
 * is programmed and verified on the next free sector the candidate list
 * offers; a sector that fails either step is erased and the part moves on
 * to the next candidate. Once part 0 is written, the sectors of the slot's
 * previous copy are erased (each retried up to four more times).
 *
 * Matching notes (patterns.md, "Global allocation priority"):
 * - The original keeps the shared index `i` in r3 with caller-save stores
 *   around every call. global.c gives a pseudo that crosses calls a
 *   call-clobbered register only when 4 * calls < refs; `i` crosses five
 *   calls and has exactly 20 loop-weighted refs here, so the original needs
 *   one more: resetting it for the erase loop inside `do { } while (0)`
 *   counts that set at loop depth 2.
 * - The chunk address is written inside the program call, so the program
 *   routine's pointer cell is loaded before the chunk is computed.
 *
 * Bindings: asm/interfaces/0813b2a8.s. */
#include "libraries/flash/agb_flash.h"

#include "saves/save.h"

#define SAVE_SECTOR_SHIFT 12
#define SAVE_ERASE_RETRIES 3

struct SaveSectorList {
    u16 count;
    u8 sectors[18];
};

#define NULL ((void *)0)

extern void *memcpy(void *dest, const void *src, unsigned long size);

extern void (*gFlashTimerIntrSlot)(void);            /* 0x030008E8 */
extern const SaveHeader gSaveSignature;        /* 0x08149FF8, 10 bytes used */
extern u32 gSaveSequence;                             /* 0x03000860 */

extern u32 UpdateCrc32(const u8 *image, u32 length, u32 seed);
extern void ListSectorsForSave(u8 slot, struct SaveSectorList *candidates,
                                        struct SaveSectorList *previous);
extern void FindSaves(void);

u32 WriteSaveSlot(u8 slot, u8 *image)
{
    struct SaveSectorList candidates;
    struct SaveSectorList previous;
    u8 selected[SAVE_PARTS];
    u32 result;
    u32 length;
    SaveHeader *header;
    u8 has_battle;
    u16 part;
    u16 i;
    u16 failures;

    length = SAVE_BYTES_SUSPEND;
    if (slot <= SAVE_SLOT_2)
        length = SAVE_BYTES;
    result = 0;
    header = (SaveHeader *)image;
    if (gFlash == NULL)
        goto fail;
    if (SetFlashTimerIntr(2, &gFlashTimerIntrSlot) != 0) {
        gFlash = NULL;
        goto fail;
    }
    if (gFlash == NULL)
        goto fail;

    has_battle = 1;
    if (slot <= SAVE_SLOT_2)
        has_battle = 0;
    memcpy(header, &gSaveSignature, 10);
    header->sequence = gSaveSequence + 1;
    header->checksum = 0;
    header->slot = slot;
    header->sectors[0] = 0;
    header->sectors[1] = 0;
    header->sectors[2] = 0;
    header->sectors[3] = 0;
    header->unknown_16 = 0;
    header->has_battle = has_battle;
    header->unknown_18[0] = 1;
    header->unknown_18[1] = 1;
    header->checksum = UpdateCrc32(image, length, 0);

    ListSectorsForSave(slot, &candidates, &previous);
    if (candidates.count > SAVE_PARTS - 1)
        goto program;
    goto fail;

done:
    result = 1;
    goto refresh;

program:
    part = SAVE_PARTS - 1;
    for (i = 0; i < candidates.count; i++) {
        u8 sector = candidates.sectors[i];
        u8 *chunk;

        selected[part] = sector;
        if (part == 0) {
            header->sectors[0] = selected[0];
            header->sectors[1] = selected[1];
            header->sectors[2] = selected[2];
            header->sectors[3] = selected[3];
        }
        if (ProgramFlashSector(sector, chunk = image + (part << SAVE_SECTOR_SHIFT)) != 0) {
            EraseFlashSector(sector);
        } else if (VerifyFlashSector(sector, chunk) != 0) {
            EraseFlashSector(sector);
        } else {
            if (part == 0)
                goto done;
            part--;
        }
    }
refresh:
    FindSaves();
    if (result == 0)
        goto fail;

    failures = 0;
    do {
        i = 0;
    } while (0);
    while (i < previous.count) {
        if (EraseFlashSector(previous.sectors[i]) != 0) {
            if (failures++ <= SAVE_ERASE_RETRIES)
                continue;
        }
        i++;
        failures = 0;
    }
    return 1;

fail:
    return 0;
}
