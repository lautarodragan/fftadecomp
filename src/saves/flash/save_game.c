/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0813B0D4.c
 * Original SHA-256: bc9a749ab5b759b30ead313e645ac8c666d523ca5fb501a39f8e15c6753bf802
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
    u8 unknown_05[0x103];
} Record0813B0D4;

typedef struct {
    u32 reference;
    u8 unknown_04[12];
} __attribute__((packed)) CompactRecord0813B0D4;

typedef struct {
    u8 unknown_00[0x11];
    u8 flags;
    u8 unknown_12[0x6e];
    Record0813B0D4 records[SAVE_UNIT_RECORD_COUNT];
    u8 unknown_1940[0x1538];
    CompactRecord0813B0D4 compact_records[SAVE_COMPACT_RECORD_COUNT];
    u8 unknown_2fb8[12];
    Record0813B0D4 extra_records[SAVE_EXTENDED_UNIT_RECORD_COUNT];
} RecordSet0813B0D4;

typedef struct {
    u8 unknown_00[5];
    u8 enabled;
} State0813B0D4;

extern State0813B0D4 gSystem;
extern void EraseSave(u8);
extern void FillSaveHeader(u8, void *);
extern u8 func_080C95D8(u32, void *);
extern u32 EncodeUnitReferenceIndex(Record0813B0D4 *)
    __asm__("func_080CA0F8");
extern u32 EncodeCompactReferenceIndex(CompactRecord0813B0D4 *)
    __asm__("func_080CA150");
extern u32 DecodeUnitReferenceIndex(Record0813B0D4 *)
    __asm__("func_080CA1BC");
extern u32 DecodeCompactReferenceIndex(CompactRecord0813B0D4 *)
    __asm__("func_080CA1F0");
extern void m4aMPlayAllStop(void);
extern void m4aSoundVSyncOff(void);
extern void WaitForVBlanks(u32);
extern u32 WriteSaveSlot(u8, void *);
extern void m4aSoundVSyncOn(void);

u32 SaveGame(u8 mode, void *data);

u32 SaveGame(u8 mode, void *data)
{
    RecordSet0813B0D4 *set = data;
    u8 enabled = gSystem.enabled;
    CompactRecord0813B0D4 *compact;
    u32 result;
    s32 i;

    gSystem.enabled = 0;
    if (!set) {
        EraseSave(mode);
        gSystem.enabled = enabled;
        return 1;
    }

    FillSaveHeader(mode, set);
    if (func_080C95D8(0x5ae, set))
        set->flags |= 2;

    for (i = 0; i < SAVE_UNIT_RECORD_COUNT; i++) {
        if (set->records[i].active)
            set->records[i].reference = EncodeUnitReferenceIndex(&set->records[i]);
    }
    for (i = 0; i < SAVE_COMPACT_RECORD_COUNT; i++) {
        compact = &set->compact_records[i];
        if (compact->reference)
            compact->reference =
                EncodeCompactReferenceIndex(&set->compact_records[i]);
    }
    if (mode == SAVE_EXTENDED_IMAGE_MODE) {
        for (i = 0; i < SAVE_EXTENDED_UNIT_RECORD_COUNT; i++) {
            if (set->extra_records[i].active)
                set->extra_records[i].reference =
                    EncodeUnitReferenceIndex(&set->extra_records[i]);
        }
    }

    m4aMPlayAllStop();
    m4aSoundVSyncOff();
    WaitForVBlanks(2);
    result = WriteSaveSlot(mode, data);
    m4aSoundVSyncOn();

    for (i = 0; i < SAVE_UNIT_RECORD_COUNT; i++) {
        if (set->records[i].active)
            set->records[i].reference = DecodeUnitReferenceIndex(&set->records[i]);
    }
    for (i = 0; i < SAVE_COMPACT_RECORD_COUNT; i++) {
        compact = &set->compact_records[i];
        if (compact->reference)
            compact->reference =
                DecodeCompactReferenceIndex(&set->compact_records[i]);
    }
    if (mode == SAVE_EXTENDED_IMAGE_MODE) {
        for (i = 0; i < SAVE_EXTENDED_UNIT_RECORD_COUNT; i++) {
            if (set->extra_records[i].active)
                set->extra_records[i].reference =
                    DecodeUnitReferenceIndex(&set->extra_records[i]);
        }
    }

    gSystem.enabled = enabled;
    return result;
}
