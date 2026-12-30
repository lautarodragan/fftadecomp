/* Complete [0x0813B2A8, 0x0813B47E): 470 bytes plus 2 alignment bytes.
 *
 * Writes one save slot to flash. The image starts with a header (signature,
 * sequence, checksum, slot and the four sectors that hold it); it is
 * written as four 4 KiB sectors, block 3 first and block 0 last. Each block
 * is programmed and verified on the next free sector the candidate list
 * offers; a sector that fails either step is erased and the block moves on
 * to the next candidate. Once block 0 is written, the sectors of the slot's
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

#define SAVE_SECTOR_SHIFT 12
#define SAVE_STANDARD_IMAGE_BYTES 0x2FC4
#define SAVE_EXTENDED_IMAGE_BYTES 0x3CA8
#define SAVE_BLOCKS 4
#define SAVE_ERASE_RETRIES 3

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
    u8 sectors[SAVE_BLOCKS];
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
    u8 selected[SAVE_BLOCKS];
    u32 result;
    u32 length;
    struct SaveHeader *header;
    u8 extended;
    u16 block;
    u16 i;
    u16 failures;

    length = SAVE_EXTENDED_IMAGE_BYTES;
    if (slot <= 1)
        length = SAVE_STANDARD_IMAGE_BYTES;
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
    if (candidates.count > SAVE_BLOCKS - 1)
        goto program;
    goto fail;

done:
    result = 1;
    goto refresh;

program:
    block = SAVE_BLOCKS - 1;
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
        if (ProgramFlashSector(sector, chunk = image + (block << SAVE_SECTOR_SHIFT)) != 0) {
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
