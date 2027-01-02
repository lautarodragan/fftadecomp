#include "jobs/interfaces/08026d44_bindings.h"

struct AbilityDefinition {
    u16 content;
    u8 unknown_02[2];
    u8 cost;
    u8 value;
    u8 unknown_06[22];
};
struct AbilityRecord {
    u8 unknown_00[4];
    u16 ability;
    u8 kind;
    u8 unknown_07;
};
struct SelectedUnit {
    u8 unknown_00[28];
    u16 points;
};
struct SceneContext {
    u8 unknown_00[24];
    struct SelectedUnit *selected;
};
struct SaveState {
    u8 unknown_0000[0x1f64];
    u32 gold;
};
extern struct SaveState gInitialSaveImage;
extern struct SceneContext *gContextSlot_0200F438;
#define SELECTED (gContextSlot_0200F438->selected)
extern const struct AbilityDefinition gDefinitionBytes_0855187C[];
extern const u8 *const gContentPointers_085567F0[];

/* Reads the cost of the current ability and raises the stage status for it. */
#define MEASURE_COST() \
    do { \
        cost = MeasureDefinitionValue(SELECTED, definition->cost); \
        if (state->status <= 2) \
            state->status = 3; \
        if (cost > 99) \
            state->status = 4; \
    } while (0)

#define REJECT_ABILITY() \
    do { \
        context->stage_bytes[count] = 0; \
    } while (0)

/* The one-trip loops below and in the macros change no instruction; they weigh
 * the variables used in them as the original register assignment needs. */

/* Lists the abilities of a stage that the selected unit has, and marks the
 * ones it cannot use now. */
void Source52_00026D44(StageContext *context, StageState *state)
{
    u8 *terminal = context->terminal_bytes;
    const struct AbilityDefinition *definition;
    struct AbilityRecord *record;
    u32 count;
    int ordinal;
    u8 width;
    u8 cost;

    state->status = 0;
    ordinal = state->first_ordinal;
    count = 0;
    for (; ordinal <= state->last_ordinal; ordinal++) {
        record = (struct AbilityRecord *)state->record_base + ordinal;
        if (record->kind != 1 && record->kind != 4)
            continue;
        if (!(u8)QualifiesRecord(SELECTED, ordinal))
            continue;
        definition = &gDefinitionBytes_0855187C[record->ability];
        context->stage_words[count] = ordinal;
        if ((u8)ReadSaveByte(13) == 1)
            goto restricted;
unrestricted:
        if ((u8)IsSelectedContextActive(SELECTED) && GetAbilityProperty(record->ability, 20) == 0) {
            if (definition->cost != 0) {
                MEASURE_COST();
            }
            REJECT_ABILITY();
            goto listed;
        }
        if (definition->cost != 0) {
            MEASURE_COST();
            if (SELECTED->points < cost)
                context->stage_bytes[count] = 0;
            goto listed;
        }
        do {
            if ((u8)SelectedContextCondition(SELECTED) && state->mode_marker == 21 && ordinal != 26) {
                context->stage_bytes[count] = 0;
                goto listed;
            }
        } while (0);
        if (record->ability == 217 && gInitialSaveImage.gold <= 99) {
            context->stage_bytes[count] = 0;
            goto listed;
        }
        if ((record->ability == 148 || record->ability == 211) && !(u8)TestDefinitionClass()) {
            REJECT_ABILITY();
            goto listed;
        }
        do {
            if ((record->ability == 222 || record->ability == 124)
                && !(u8)TestDefinitionValue(SELECTED, definition->value)) {
                context->stage_bytes[count] = 0;
                goto listed;
            }
        } while (0);
        if (record->ability == 88) {
            if ((u8)TestDefinitionCode(SELECTED))
                context->stage_bytes[count] = 0;
            goto listed;
        }
        if (record->ability >= 202 && record->ability <= 210 && !(u8)TestDefinitionRange(record->ability)) {
            context->stage_bytes[count] = 0;
            goto listed;
        }
        if (record->ability == 33 && !(u8)TestSpecialContext(context))
            context->stage_bytes[count] = 0;
        goto listed;
restricted:
        if (GetAbilityProperty(record->ability, 31) != 0)
            goto unrestricted;
        context->stage_bytes[count] = 0;
listed:
        count++;
        width = GetTextWidthInTiles(gContentPointers_085567F0[definition->content]);
        if (width > state->maximum_metric)
            state->maximum_metric = width;
    }
    if (state->status != 0)
        terminal[13] = 9;
    state->stage_count = count;
}
