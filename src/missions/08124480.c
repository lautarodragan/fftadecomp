/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08124480.c
 * Original SHA-256: 0237033e02621d3d74b6da316c56ee39e21691e599698a9a27587028711f5da5
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x28];
    u16 flags;
    u8 unknown_2A[0xCC];
    u8 x;
    u8 y;
    u8 facing;
    u8 previousX;
    u8 previousY;
    u8 unknown_FB[0xD];
} SceneRecord;

typedef struct {
    SceneRecord *record;
    u8 unknown_04[0x2C];
    u32 flags;
} SceneObject;

extern SceneRecord gSceneUnitRecords[24] __asm__("g_state_02000080");

SceneRecord *ResolveSceneBoundUnitRecord(u8 selector) __asm__("func_08121CB4");
SceneRecord *FindUnitPoolRecordById(u8 selector) __asm__("func_080C83CC");
void *GetCurrentBattleContext(void) __asm__("func_08096D7C");
SceneObject *FindPrimaryBattleActor(void *context, SceneRecord *record) __asm__("func_08099560");
void SetContentEntryPosition(void *object, s8 x, s8 y) __asm__("func_08099E68");
void UpdateSceneActorFacingAndHandleFlags(SceneObject *object, u8 update, u8 value) __asm__("func_08124710");

static inline SceneRecord *findActiveRecord(void)
{
    SceneRecord *record = gSceneUnitRecords;
    s32 index;

    for (index = 0; index < 24; index++, record++) {
        if (record->flags & 0x400)
            return record;
    }
    return 0;
}

void ConfigureSceneUnitPositionAndFacing(u8 selector, u8 x, u8 y, u8 facing, u8 enabled) __asm__("func_08124480");
void ConfigureSceneUnitPositionAndFacing(u8 selector, u8 x, u8 y, u8 facing, u8 enabled)
{
    SceneRecord *record;
    SceneObject *object;

    if (selector == 0xFF) {
        record = findActiveRecord();
    } else if ((s8)selector < 0) {
        record = ResolveSceneBoundUnitRecord(selector);
    } else {
        record = FindUnitPoolRecordById(selector);
    }
    record->x = x;
    record->y = y;
    record->facing = facing;
    object = FindPrimaryBattleActor(GetCurrentBattleContext(), record);
    SetContentEntryPosition(object, (s8)object->record->x, (s8)object->record->y);
    object->record->previousX = object->record->x;
    object->record->previousY = object->record->y;
    UpdateSceneActorFacingAndHandleFlags(object, 1, facing);
    if (enabled)
        object->flags &= ~1;
    else
        object->flags |= 1;
}
