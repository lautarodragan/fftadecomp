/* Object [0x08000EC8, 0x080012BC): six functions compiled as one translation
 * unit, as in the original.  The unit is required by func_08001244: agbcc
 * numbers constant-pool labels (*.LCn) across the whole translation unit
 * and GCSE hashes those names, so the labels used by the five preceding
 * functions (38) decide a register-allocation tie in func_08001244; compiled
 * alone it differs in six instructions (patterns.md, "Constant-pool label
 * numbering").  Starting the unit at 0x08000FC8 or 0x080007C8 is not exact.
 *
 * Provenance (also recorded per function in the module's upstream_functions):
 * - TryStartDmaCopy32, TryStartDmaCopy16, FindOrInsertRecord8: this
 *   repository's sources (previously src/graphics/dma/08000ec8.c,
 *   src/graphics/dma/08000f48.c, src/engine/cache/08000fc8.c).
 * - func_0800105C: imported from https://github.com/shubshub/fftadecomp,
 *   commit f6df61ff17768901c47265fab4b261ca541e802c, src/0800105C.c
 *   (SHA-256 5b7ddd18c595c1597ede4aab0fea508c442f14dc184fcdf4f647e8666162fc82).
 * - func_08001194: imported from the same repository, commit
 *   6b07e0a673d4ac15c5c45abb51cefd2b6be73f94, src/08001194.c
 *   (SHA-256 bac3d3446061300801239f173494bfff2e0d9a92bae3a3dec1675eb72b554d9e).
 * - func_08001244: imported from the same repository, commit
 *   ee15e50544c499f1d3c7656af3908184ba3c83e1, src/08001244.c
 *   (SHA-256 626bb674ac4812479c14f456834eda99f3fbc3cad2f654c6984efb5ead1e5703).
 * Upstream authorship and notices are retained; no additional license grant
 * is inferred.  Local adaptation: one shared set of declarations (the
 * imported files' OAM list declarations, from oam_lists.h) for the whole
 * unit; function bodies unchanged.
 *
 * FindOrInsertRecord8 is emitted as func_08000FC8: asm/external_thumb_symbols.s
 * defines the FindOrInsertRecord8 alias unconditionally for other modules. */
#include "graphics/dma.h"

typedef signed short s16;
typedef signed int s32;

/* The eight-byte record cache (engine/cache.h). */
struct Record8 {
    u16 words[4];
};

extern u8 gRecordBankIndex;
extern u8 gRecordSlotUsed[];
extern struct Record8 gRecordEntries[];

int FindOrInsertRecord8(const volatile struct Record8 *record) __asm__("func_08000FC8");

enum {
    DMA_NON_CARTRIDGE_ADDRESS_MAX = 0x07ffffff,
    DMA_SHADOW_IDLE = 0,
    DMA_SHADOW_CANCEL = 2,
    DMA_CONTROL_ENABLE = 0x80000000u,
    DMA_CONTROL_WORD_SIZE_32 = 0x04000000u
};

/* Double-buffered OAM sprite lists (shubshub's oam_lists.h). */
typedef struct AffineMatrix {
    s16 pa, pb, pc, pd;
} AffineMatrix;

typedef unsigned long long u64;
typedef void (*BufferInitializer)(void *destination, u32 size);

extern u8 data_03000028;
extern u8 data_03002F58;
extern s32 data_03002C50[2];
extern s32 data_03002F60[2];
extern s32 data_03000020[2];
extern s32 data_03003168[2];
extern u64 data_03002C58[2][0x30];
extern u64 data_03002F68[2][0x20];
extern u64 data_03000030[2][0x80];
extern u64 data_03003170[2][0x10];
extern u8 data_03003270[2][32];
extern AffineMatrix data_030032B0[2][32];
extern BufferInitializer g_callbacks_0836D4B8[];
extern void func_0814224C(void *destination, u32 size,
                          BufferInitializer callback);

#define HIDDEN_OAM_ENTRY 0x00F800A8

static inline void HideEntries(u64 *entry, s32 count)
{
    for (; count > 0; count--)
        *entry++ = HIDDEN_OAM_ENTRY;
}

/* Program one immediate 32-bit DMA transfer on a usable channel. */
int TryStartDmaCopy32(u32 source, u32 destination, u16 count)
{
    const u32 low_address_limit = DMA_NON_CARTRIDGE_ADDRESS_MAX;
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
        if (gDmaChannelBusy[channel] == 0 &&
            (gDmaPendingChannels[channel].state == DMA_SHADOW_IDLE ||
             gDmaPendingChannels[channel].state == DMA_SHADOW_CANCEL)) {
            selected = channel;
            goto channel_selected;
        }
    }

    selected = -1;
channel_selected:
    if (selected >= 0) {
        u32 control = (u32)count | (DMA_CONTROL_ENABLE | DMA_CONTROL_WORD_SIZE_32);
        volatile u32 *hardware = gDmaHardwareChannels[selected];
        hardware[0] = source;
        hardware[1] = destination;
        hardware[2] = control;
    }
    return selected;
}

/* Program one immediate 16-bit DMA transfer on a usable channel. */
int TryStartDmaCopy16(u32 source, u32 destination, u16 count)
{
    const u32 low_address_limit = DMA_NON_CARTRIDGE_ADDRESS_MAX;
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
        if (gDmaChannelBusy[channel] == 0 &&
            (gDmaPendingChannels[channel].state == DMA_SHADOW_IDLE ||
             gDmaPendingChannels[channel].state == DMA_SHADOW_CANCEL)) {
            selected = channel;
            goto channel_selected;
        }
    }

    selected = -1;
channel_selected:
    if (selected >= 0) {
        u32 control = (u32)count | DMA_CONTROL_ENABLE;
        volatile u32 *hardware = gDmaHardwareChannels[selected];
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
int FindOrInsertRecord8(const volatile struct Record8 *record)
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
void func_0800105C(void)
{
    data_03000028 = data_03002F58 = 0;
    data_03002C50[1] = 0;
    data_03002C50[0] = 0;
    data_03002F60[1] = 0;
    data_03002F60[0] = 0;
    data_03000020[1] = 0;
    data_03000020[0] = 0;
    data_03003168[1] = 0;
    data_03003168[0] = 0;

    HideEntries(data_03002C58[0], 0x30);
    HideEntries(data_03002C58[1], 0x30);
    HideEntries(data_03002F68[0], 0x20);
    HideEntries(data_03002F68[1], 0x20);
    HideEntries(data_03000030[0], 0x80);
    HideEntries(data_03000030[1], 0x80);
    HideEntries(data_03003170[0], 0x10);
    HideEntries(data_03003170[1], 0x10);

    func_0814224C(data_03003270, sizeof(data_03003270), g_callbacks_0836D4B8[0]);
    func_0814224C(data_030032B0, sizeof(data_030032B0), g_callbacks_0836D4B8[0]);
}

/* 0x08001194: clears the active buffer's areas and entries and its counts. */
void func_08001194(void)
{
    BufferInitializer const *callbacks = g_callbacks_0836D4B8;

    func_0814224C(data_03003270[data_03000028], 0x20, callbacks[0]);
    func_0814224C(data_030032B0[data_03000028], 0x100, callbacks[0]);

    HideEntries(data_03002C58[data_03000028], data_03002C50[data_03000028]);
    HideEntries(data_03000030[data_03000028], data_03000020[data_03000028]);

    data_03002C50[data_03000028] = data_03000020[data_03000028] = 0;
}

/* 0x08001244: hides the active buffer's remaining entries of two lists. */
void func_08001244(void)
{
    HideEntries(data_03002F68[data_03002F58], data_03002F60[data_03002F58]);
    HideEntries(data_03003170[data_03002F58], data_03003168[data_03002F58]);

    data_03002F60[data_03002F58] = data_03003168[data_03002F58] = 0;
}
