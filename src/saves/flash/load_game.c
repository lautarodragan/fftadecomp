/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0813B480.c
 * Original SHA-256: 07cfbfe9cd6e32b87b0dbad50e22de8ff501f872c0e2b047dc0ee535198258f7
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

enum {
    SAVE_UNIT_RECORD_COUNT = 24,
    SAVE_COMPACT_RECORD_COUNT = 20,
    SAVE_EXTENDED_UNIT_RECORD_COUNT = 12,
    SAVE_EXTENDED_IMAGE_MODE = 2
};

typedef struct {
    u32 reference;
    u8 active;
    u8 unknown_05[0x23];
    u16 flags;
    u8 unknown_2A[0xDE];
} UnitRecord;

typedef struct {
    u32 reference;
    u8 unknown_04[12];
} __attribute__((packed)) CompactRecord;

typedef struct {
    u8 unknown_00[0x80];
    UnitRecord records[SAVE_UNIT_RECORD_COUNT];
    u8 unknown_1940[0x1538];
    CompactRecord compactRecords[SAVE_COMPACT_RECORD_COUNT];
    u8 unknown_2FB8[12];
    UnitRecord extraRecords[SAVE_EXTENDED_UNIT_RECORD_COUNT];
} RecordSet;

typedef struct {
    u8 unknown_00[5];
    u8 enabled;
} UpdateState;

extern UpdateState gSystem;
extern u32 ReadSaveSlot(u8 mode, void *data);
extern u32 DecodeUnitReferenceIndex(UnitRecord *record)
    __asm__("func_080CA1BC");
extern u32 DecodeCompactReferenceIndex(CompactRecord *record)
    __asm__("func_080CA1F0");

u32 LoadGame(u8 mode, void *data);

u32 LoadGame(u8 mode, void *data)
{
    RecordSet *set = data;
    CompactRecord *compact;
    u32 result;
    s32 i;

    gSystem.enabled = 0;
    result = ReadSaveSlot(mode, data);
    /* ORIGINAL BUG: result is not tested before the records are converted, so
     * after a failed read this works on whatever the buffer held. See
     * docs/original-bugs.md. */
    for (i = 0; i < SAVE_UNIT_RECORD_COUNT; i++)
    {
        if (set->records[i].active)
            set->records[i].reference = DecodeUnitReferenceIndex(&set->records[i]);
    }
    for (i = 0; i < SAVE_COMPACT_RECORD_COUNT; i++)
    {
        compact = &set->compactRecords[i];
        if (compact->reference)
            compact->reference = DecodeCompactReferenceIndex(&set->compactRecords[i]);
    }
    if (mode == SAVE_EXTENDED_IMAGE_MODE)
    {
        for (i = 0; i < SAVE_EXTENDED_UNIT_RECORD_COUNT; i++)
        {
            if (set->extraRecords[i].active)
                set->extraRecords[i].reference = DecodeUnitReferenceIndex(&set->extraRecords[i]);
        }
    }
    set->records[0].flags &= 0xBFFF;
    gSystem.enabled = 1;
    return result;
}
