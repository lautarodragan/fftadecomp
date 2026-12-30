#include "jobs/interfaces/08026d44_bindings.h"
extern u8 gInitialSaveImage[0x3ca8];


extern u8 *gContextSlot_0200F438;
#define GLOBAL_CONTEXT (gContextSlot_0200F438)
extern const u8 gDefinitionBytes_0855187C[];
#define ABILITY_ROWS (&gDefinitionBytes_0855187C[0])
extern const u8 *const gContentPointers_085567F0[];
#define CONTENT_POINTERS (&gContentPointers_085567F0[0])

/* Preserve the separate decisions and callback-visible loads for each row. */
void Source52_00026D44(StageContext *context, StageState *state)
{
    u8 *terminal = context->terminal_bytes;
    register int ordinal asm("r10");
    register u32 cursor asm("r9");
    register u8 *record asm("r5");
    const u8 *definition;
    u16 record_id;
    u8 measured;
    u16 content_index;
    u8 metric;
    u8 *selected;

    state->status = 0;
    ordinal = state->first_ordinal;
    cursor = 0;
    while (ordinal <= state->last_ordinal) {
        {
            int row_ordinal = ordinal;
            register u32 row_offset asm("r1");
            register u8 *row_base asm("r0");
            row_offset = 8 * row_ordinal;
            row_base = state->record_base;
            record = row_base + row_offset;
        }
        if (record[6] != 1 && record[6] != 4)
            goto next_record;
        selected = *(u8 **)(GLOBAL_CONTEXT + 24);
        if ((u8)QualifiesRecord(selected, (u8)ordinal) == 0)
            goto next_record;

        record_id = *(u16 *)(record + 4);
        {
            const u8 *definition_work =
                (const u8 *)(28 * record_id + (u32)ABILITY_ROWS);
            definition = definition_work;
        }
        context->stage_words[cursor] = ordinal;
        if ((u8)ReadSaveByte(13) == 1)
            goto save_mode_gate;

after_save_mode_gate:
        selected = *(u8 **)(GLOBAL_CONTEXT + 24);
        if ((u8)IsSelectedContextActive(selected) != 0 &&
            GetAbilityProperty(*(u16 *)(record + 4), 20) == 0) {
            if (definition[4] != 0) {
                measured = (u8)MeasureDefinitionValue(
                    *(u8 **)(GLOBAL_CONTEXT + 24), definition[4]);
                if (state->status <= 2)
                    state->status = 3;
                if (measured > 99)
                    state->status = 4;
            }
            context->stage_bytes[cursor] = 0;
            goto processed;
        }

        if (definition[4] != 0) {
            measured = (u8)MeasureDefinitionValue(
                *(u8 **)(GLOBAL_CONTEXT + 24), definition[4]);
            if (state->status <= 2)
                state->status = 3;
            if (measured > 99)
                state->status = 4;
            selected = *(u8 **)(GLOBAL_CONTEXT + 24);
            if (*(u16 *)(selected + 28) < measured)
                context->stage_bytes[cursor] = 0;
            goto processed;
        }

        selected = *(u8 **)(GLOBAL_CONTEXT + 24);
        if ((u8)SelectedContextCondition(selected) != 0 &&
            state->mode_marker == 21 && ordinal != 26) {
            context->stage_bytes[cursor] = 0;
            goto processed;
        }

        {
        u32 raw_id = *(u16 *)(record + 4);
        register u32 gate_id asm("r1") = raw_id;
        register u32 normalized_id asm("r0");
        asm("" : "+r"(gate_id) : "r"(raw_id));
        if (gate_id == 217) {
            u32 image_base = (u32)gInitialSaveImage;
            if (*(u32 *)(image_base + 0x1f64) <= 99) {
                context->stage_bytes[cursor] = 0;
                goto processed;
            }
        }
        normalized_id = (u16)gate_id;
        if ((normalized_id == 148 || normalized_id == 211) &&
            (u8)TestDefinitionClass() == 0) {
            context->stage_bytes[cursor] = 0;
            goto processed;
        }
        }
        {
        u32 value_gate = *(u16 *)(record + 4);
        if ((value_gate == 222 || value_gate == 124) &&
            (u8)TestDefinitionValue(
                *(u8 **)(GLOBAL_CONTEXT + 24), definition[5]) == 0) {
            context->stage_bytes[cursor] = 0;
            goto processed;
        }
        }
        {
        u32 range_work = *(u16 *)(record + 4);
        if (range_work == 88) {
            if ((u8)TestDefinitionCode(*(u8 **)(GLOBAL_CONTEXT + 24)) != 0)
                context->stage_bytes[cursor] = 0;
            goto processed;
        }
        range_work -= 202;
        if ((u16)range_work <= 8 &&
            (u8)TestDefinitionRange(*(volatile u16 *)(record + 4)) == 0) {
            context->stage_bytes[cursor] = 0;
            goto processed;
        }
        }
        {
        u32 context_gate = *(u16 *)(record + 4);
        if (context_gate == 33 && (u8)TestSpecialContext(context) == 0) {
            /* Caller explicitly normalizes R0 into R1 before the shared store. */
            context->stage_bytes[cursor] = 0;
        }
        }

        goto processed;
save_mode_gate:
        if (GetAbilityProperty(*(u16 *)(record + 4), 31) != 0)
            goto after_save_mode_gate;
        context->stage_bytes[cursor] = 0;
processed:
        cursor++;
        {
            const u8 *const *metric_bank = CONTENT_POINTERS;
            content_index = *(u16 *)definition;
            metric = (u8)MetricFromContent(metric_bank[content_index]);
        }
        if (metric > state->maximum_metric)
            state->maximum_metric = metric;
next_record:
        ordinal++;
    }
    if (state->status != 0)
        terminal[13] = 9;
    state->stage_count = (u8)cursor;
}
