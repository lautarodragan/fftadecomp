/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080A8BC4.c
 * Original SHA-256: eb3d9d2179daff2e983240af975e705871e07b72de6a1169e999229989f81fbe
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct TransferRecord {
    u8 status;
    u8 kind;
    u8 unknown_02[2];
    const void *source;
    void *destination;
    u32 control;
    u8 unknown_10[8];
    struct TransferRecord *next;
} TransferRecord;

/* The graphics an effect kind loads: its animations and sprites, the first
 * tile of its tiles in the unpacked sheet and their size in bytes. */
typedef struct {
    const u8 *animations;
    const u8 *sprites;
    u16 tile;
    u16 size;
} EffectGraphic;

/* One of the two tile banks: the kind loaded in it, 0 while it is empty, and
 * how many effects started since it was last used. */
typedef struct {
    u16 kind;
    u16 age;
} EffectBank;

typedef struct {
    const u8 *sprites;
    const u8 *animations;
    s16 number;
    u8 digits[4];
    s16 index;
    s16 remaining;
    u8 unknown_12[2];
    const u8 *current;
    const u8 *script;
    u8 palette;
    u8 active;
    u8 kind;
    u8 unknown_1F;
    s16 x;
    s16 height;
    s16 z;
    s16 screen_x;
    s16 screen_y;
    s16 depth;
} EffectSlot;

typedef struct {
    u8 unknown_00[0x10];
    TransferRecord transfers[2];
    u8 transfer;
    u8 unknown_49;
    u16 tile;
    u8 *graphics;
} EffectManager;

extern const u8 data_0841BE70[];
extern const u8 data_0841D050[];
extern const EffectGraphic data_083943FC[];
extern u8 data_06010000[];
extern void func_0801C918(s16 x, s16 height, s16 z, s16 *screen_x,
                          s16 *screen_y, s16 *depth);
extern void func_08000ADC(TransferRecord *entry, const void *source,
                          void *destination, u16 words);

/* 0x080A8BC4..0x080A8DB8: 500 bytes, including the literal pools.
 * Starts an effect in a free slot.  Kinds 0 and 1 show a number: its decimal
 * digits, without leading zeros and ended by 0xFF.  Any other kind needs its
 * graphics in one of two tile banks: a bank that holds the kind is reused,
 * otherwise an empty bank or the one unused for longest is loaded.
 */
void func_080A8BC4(void *list, EffectSlot *slot, s16 value, s16 x, s16 height,
                   s16 z, s32 kind, EffectBank *banks, EffectManager *manager)
{
    s32 i;

    slot->active = 1;
    slot->x = x;
    slot->height = height;
    slot->z = z;
    slot->number = value < 0 ? -value : value;
    slot->kind = kind;
    slot->palette = 0;
    switch (kind) {
    case 0:
    case 1: {
        s32 count;
        s32 rest;
        s32 divisor;
        s32 place;

        /* The byte is already 0 for a negative number, so the ROM stores only
         * the 1 (0x080A8C0E). */
        if (value < 0)
            slot->palette = 0;
        else
            slot->palette = 1;
        slot->animations = data_0841BE70;
        slot->sprites = data_0841D050;
        count = 0;
        rest = slot->number;
        for (place = 0, divisor = 100; place < 3; place++, divisor /= 10) {
            s32 digit = rest / divisor;

            rest -= digit * divisor;
            if (digit != 0 || count != 0) {
                slot->digits[count++] = digit;
                slot->digits[count] = 0xFF;
            }
        }
        slot->script = slot->animations + *(const u32 *)slot->animations;
        break;
    }
    default:
        slot->animations = data_083943FC[kind].animations;
        slot->sprites = data_083943FC[kind].sprites;
        slot->script = slot->animations + *(const u32 *)slot->animations;
        for (i = 0; ; i++) {
            /* The kind is in neither bank.  The ROM enters the loop at this
             * test (0x080A8CC4 to 0x080A8CDA) and has the comparison of the
             * kinds, 0x080A8CCC-0x080A8CD6, in front of it. */
            if (i >= 2) {
                s32 offset;
                s32 tile;
                s32 oldest = 0;
                s32 bank = 0;
                s32 j;

                for (j = 0; j < 2; j++) {
                    if (banks[j].kind == 0) {
                        bank = j;
                        break;
                    }
                    if (banks[j].age > oldest) {
                        bank = j;
                        oldest = banks[j].age;
                    }
                }
                banks[bank].kind = kind;
                banks[bank].age = 0;
                slot->number = bank;
                /* The ROM computes both, all but the + 10, before the record's
                 * address (0x080A8D2E-0x080A8D38). */
                offset = data_083943FC[kind].tile * 32;
                tile = slot->number * 9 + 10;
                func_08000ADC(&manager->transfers[manager->transfer],
                              manager->graphics + offset,
                              data_06010000 + (tile + manager->tile) * 32,
                              data_083943FC[kind].size / 4);
                if (++manager->transfer > 1)
                    manager->transfer = 0;
                break;
            }
            if (banks[i].kind == kind) {
                banks[i].age = 0;
                slot->number = i;
                break;
            }
        }
        break;
    }
    slot->remaining = 0;
    slot->index = 0;
    func_0801C918(slot->x, slot->height, slot->z, &slot->screen_x,
                  &slot->screen_y, &slot->depth);
    slot->depth = slot->x + slot->height + slot->z;
}
