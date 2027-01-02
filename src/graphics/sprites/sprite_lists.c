/* Object [0x08000EC8, 0x080012BC): six functions compiled as one translation
 * unit, as in the original.  The unit is required by ClearLateSpriteLists: agbcc
 * numbers constant-pool labels (*.LCn) across the whole translation unit
 * and GCSE hashes those names, so the labels used by the five preceding
 * functions (38) decide a register-allocation tie in ClearLateSpriteLists; compiled
 * alone it differs in six instructions (patterns.md, "Constant-pool label
 * numbering").  Starting the unit at 0x08000FC8 or 0x080007C8 is not exact.
 *
 * Provenance (also recorded per function in the module's upstream_functions):
 * - DmaCopy32, DmaCopy16, FindOrAddSpriteMatrix: this
 *   repository's sources (previously src/graphics/dma/08000ec8.c,
 *   src/graphics/dma/08000f48.c, src/engine/cache/08000fc8.c).
 * - InitializeSpriteLists: imported from https://github.com/shubshub/fftadecomp,
 *   commit f6df61ff17768901c47265fab4b261ca541e802c, src/0800105C.c
 *   (SHA-256 5b7ddd18c595c1597ede4aab0fea508c442f14dc184fcdf4f647e8666162fc82).
 * - ClearSpriteLists: imported from the same repository, commit
 *   6b07e0a673d4ac15c5c45abb51cefd2b6be73f94, src/08001194.c
 *   (SHA-256 bac3d3446061300801239f173494bfff2e0d9a92bae3a3dec1675eb72b554d9e).
 * - ClearLateSpriteLists: imported from the same repository, commit
 *   ee15e50544c499f1d3c7656af3908184ba3c83e1, src/08001244.c
 *   (SHA-256 626bb674ac4812479c14f456834eda99f3fbc3cad2f654c6984efb5ead1e5703).
 * Upstream authorship and notices are retained; no additional license grant
 * is inferred.  Local adaptation: one shared set of declarations (the
 * imported files' OAM list declarations, from oam_lists.h) for the whole
 * unit; function bodies unchanged.
 *
 * FindOrAddSpriteMatrix is emitted as FindOrAddSpriteMatrix: asm/external_thumb_symbols.s
 * defines the FindOrAddSpriteMatrix alias unconditionally for other modules. */
#include "graphics/dma.h"

typedef signed short s16;
typedef signed int s32;

/* The eight-byte record cache (engine/cache.h). */
struct Record8 {
    u16 words[4];
};

extern u8 gRecordBankIndex __asm__("gSpriteBuffer");
extern u8 gRecordSlotUsed[] __asm__("gSpriteMatrixUsed");
extern struct Record8 gRecordEntries[] __asm__("gSpriteMatrices");

int FindOrAddSpriteMatrix(const volatile struct Record8 *record);

/* Double-buffered OAM sprite lists (shubshub's oam_lists.h). */
typedef struct AffineMatrix {
    s16 pa, pb, pc, pd;
} AffineMatrix;

typedef unsigned long long u64;
typedef void (*BufferInitializer)(void *destination, u32 size);

extern u8 gSpriteBuffer;
extern u8 gLateSpriteBuffer;
extern s32 gFrontSpriteCounts[2];
extern s32 gUpperSpriteCounts[2];
extern s32 gSpriteCounts[2];
extern s32 gBackSpriteCounts[2];
extern u64 gFrontSprites[2][0x30];
extern u64 gUpperSprites[2][0x20];
extern u64 gSprites[2][0x80];
extern u64 gBackSprites[2][0x10];
extern u8 gSpriteMatrixUsed[2][32];
extern AffineMatrix gSpriteMatrices[2][32];
extern BufferInitializer gClearBytes[];
extern void func_0814224C(void *destination, u32 size,
                          BufferInitializer callback);

#define HIDDEN_OAM_ENTRY 0x00F800A8

static inline void HideEntries(u64 *entry, s32 count)
{
    for (; count > 0; count--)
        *entry++ = HIDDEN_OAM_ENTRY;
}

/* Program one immediate 32-bit DMA transfer on a usable channel. */
int DmaCopy32(u32 source, u32 destination, u16 count)
{
    const u32 low_address_limit = LAST_RAM_ADDRESS;
    int channel;
    int selected;

    if (destination > low_address_limit) {
        channel = 3;
    } else {
        channel = 0;
        if (source > low_address_limit) {
            channel = 1;
        }
    }

    for (; channel <= 3; channel++) {
        if (gDmaReserved[channel] == 0 &&
            (gHBlankDmaRequests[channel].state == HBLANK_DMA_OFF ||
             gHBlankDmaRequests[channel].state == HBLANK_DMA_STOP)) {
            selected = channel;
            goto channel_selected;
        }
    }

    selected = -1;
channel_selected:
    if (selected >= 0) {
        u32 control = (u32)count | (DMA_CONTROL_ENABLE | DMA_CONTROL_WORD_SIZE_32);
        volatile u32 *hardware = gDmaRegisters[selected];
        hardware[0] = source;
        hardware[1] = destination;
        hardware[2] = control;
    }
    return selected;
}

/* Program one immediate 16-bit DMA transfer on a usable channel. */
int DmaCopy16(u32 source, u32 destination, u16 count)
{
    const u32 low_address_limit = LAST_RAM_ADDRESS;
    int channel;
    int selected;

    if (destination > low_address_limit) {
        channel = 3;
    } else {
        channel = 0;
        if (source > low_address_limit) {
            channel = 1;
        }
    }

    for (; channel <= 3; channel++) {
        if (gDmaReserved[channel] == 0 &&
            (gHBlankDmaRequests[channel].state == HBLANK_DMA_OFF ||
             gHBlankDmaRequests[channel].state == HBLANK_DMA_STOP)) {
            selected = channel;
            goto channel_selected;
        }
    }

    selected = -1;
channel_selected:
    if (selected >= 0) {
        u32 control = (u32)count | DMA_CONTROL_ENABLE;
        volatile u32 *hardware = gDmaRegisters[selected];
        hardware[0] = source;
        hardware[1] = destination;
        hardware[2] = control;
    }
    return selected;
}

/* Reuse an equal record in the active bank, or claim its first free slot.
 * Volatile accesses retain the retail read order and the read-before-write
 * sequence when a free slot is populated.
 */
int FindOrAddSpriteMatrix(const volatile struct Record8 *record)
{
    u8 active_bank = gRecordBankIndex;
    volatile u8 *slot_used = gRecordSlotUsed + active_bank * 32;
    struct Record8 *bank_records = gRecordEntries + active_bank * 32;
    int record_index;

    for (record_index = 0; record_index < 32; record_index++) {
        volatile struct Record8 *candidate = &bank_records[record_index];
        if (slot_used[record_index] != 0 &&
            record->words[0] == candidate->words[0] &&
            record->words[1] == candidate->words[1] &&
            record->words[2] == candidate->words[2] &&
            record->words[3] == candidate->words[3]) {
            return record_index;
        }
    }

    for (record_index = 0; record_index < 32; record_index++) {
        volatile struct Record8 *free_record = &bank_records[record_index];
        if (slot_used[record_index] == 0) {
            slot_used[record_index] = 1;
            free_record->words[0] = record->words[0];
            free_record->words[1] = record->words[1];
            free_record->words[2] = record->words[2];
            free_record->words[3] = record->words[3];
            return record_index;
        }
    }
    return 0;
}

/* 0x0800105C: resets the double-buffered sprite lists (both selectors, the
 * per-buffer entry counts, hidden entries everywhere, and the 0x20- and
 * 0x100-byte areas through the buffer-clear callback). */
void InitializeSpriteLists(void)
{
    gSpriteBuffer = gLateSpriteBuffer = 0;
    gFrontSpriteCounts[1] = 0;
    gFrontSpriteCounts[0] = 0;
    gUpperSpriteCounts[1] = 0;
    gUpperSpriteCounts[0] = 0;
    gSpriteCounts[1] = 0;
    gSpriteCounts[0] = 0;
    gBackSpriteCounts[1] = 0;
    gBackSpriteCounts[0] = 0;

    HideEntries(gFrontSprites[0], 0x30);
    HideEntries(gFrontSprites[1], 0x30);
    HideEntries(gUpperSprites[0], 0x20);
    HideEntries(gUpperSprites[1], 0x20);
    HideEntries(gSprites[0], 0x80);
    HideEntries(gSprites[1], 0x80);
    HideEntries(gBackSprites[0], 0x10);
    HideEntries(gBackSprites[1], 0x10);

    func_0814224C(gSpriteMatrixUsed, sizeof(gSpriteMatrixUsed), gClearBytes[0]);
    func_0814224C(gSpriteMatrices, sizeof(gSpriteMatrices), gClearBytes[0]);
}

/* 0x08001194: clears the active buffer's areas and entries and its counts. */
void ClearSpriteLists(void)
{
    BufferInitializer const *callbacks = gClearBytes;

    func_0814224C(gSpriteMatrixUsed[gSpriteBuffer], 0x20, callbacks[0]);
    func_0814224C(gSpriteMatrices[gSpriteBuffer], 0x100, callbacks[0]);

    HideEntries(gFrontSprites[gSpriteBuffer], gFrontSpriteCounts[gSpriteBuffer]);
    HideEntries(gSprites[gSpriteBuffer], gSpriteCounts[gSpriteBuffer]);

    gFrontSpriteCounts[gSpriteBuffer] = gSpriteCounts[gSpriteBuffer] = 0;
}

/* 0x08001244: hides the active buffer's remaining entries of two lists. */
void ClearLateSpriteLists(void)
{
    HideEntries(gUpperSprites[gLateSpriteBuffer], gUpperSpriteCounts[gLateSpriteBuffer]);
    HideEntries(gBackSprites[gLateSpriteBuffer], gBackSpriteCounts[gLateSpriteBuffer]);

    gUpperSpriteCounts[gLateSpriteBuffer] = gBackSpriteCounts[gLateSpriteBuffer] = 0;
}
