#include "ffta/types.h"

extern u32 RetailCall_0809d6bc(s32 coordinate_delta_x, s32 coordinate_delta_y);
extern u32 RetailCall_080b7dc8(u32 unit_address, u32 action_id,
                               u32 equipment_id, u32 zero);
extern u32 RetailCall_080a12fc(u32 scratch_address, u32 source_context,
                               u32 lookup_context, s32 source_x,
                               s32 source_y, s32 radius, u32 range,
                               u32 *context_output, u32 *value_output,
                               u32 record_payload_address, u32 mode_a,
                               u32 mode_b);
extern u32 RetailCall_0812ee98(u32 unit_address, u32 equipment_id);
extern u32 RetailCall_080a05c4(u32 source_context, const void *source_point,
                               const void *target_point,
                               u32 record_payload_address);
extern u32 RetailCall_08099c1c(u32 context_address, s32 coordinate_x,
                               s32 coordinate_y);
extern u32 RetailCall_08099d08(u32 lookup_context, u32 *context_list);
extern u32 RetailCall_08099d34(u32 lookup_context, u32 *context_list);
extern u32 RetailCall_080b7c50(u32 unit_address, u32 action_id,
                               u32 equipment_id, u32 zero);
extern u32 RetailCall_080c8280(u32 unit_address);
extern u32 RetailCall_080cdcec(u32 unit_address);
extern u32 RetailCall_08002804(void);
extern s32 RetailCall_08142950(s32 dividend, s32 divisor);
extern s32 RetailCall_080b4a1c(const void *coordinate_query,
                               s32 radius, s32 include_origin,
                               u32 coordinate_list);
extern u32 RetailCall_080b4c90(u32 source_unit, u32 target_unit,
                               u32 zero, u32 equipment_id);
extern u32 RetailCall_080c8298(u32 unit_address);
extern u32 RetailCall_0812e470(u32 unit_address);
extern void RetailCall_080a3778(u32 record_block, u32 lookup_context,
                                u32 flag);
extern void RetailCall_080a3848(u32 record_block, u32 lookup_context,
                                u32 flag);
extern u32 RetailCall_0801cc18(u32 coordinate_x, u32 coordinate_y);
extern u32 RetailCall_08099644(u32 lookup_context, s32 coordinate_x,
                               s32 coordinate_y);
extern void (* volatile gCopyRecordMemory)(void *destination,
                                            const void *source,
                                            u32 byte_count);

typedef struct UnitCoordinates {
    u8 unknown_0[246];
    u8 x, y, facing;
} UnitCoordinates;

typedef struct UnitContext {
    UnitCoordinates *unit;
} UnitContext;

typedef struct TargetRow {
    UnitContext *context;
    u8 unknown_4[40];
} TargetRow;

typedef struct TargetRecord {
    UnitContext *source;
    u16 flags;
    u8 unknown_6[2];
    s8 classification;
    u8 mode, x, y, result, unknown_13;
    u16 value, action, equipment;
    u16 point_x, point_height, point_y;
    u8 unknown_26[2];
    u8 marker;
    u8 unknown_29[3];
    TargetRow rows[15];
    u8 unknown_692[12];
    u8 row_count;
} TargetRecord;

typedef struct CoordinateQuery {
    UnitCoordinates *unit;
    u8 unit_x, unit_y, requested_x, requested_y;
    u16 action, equipment;
} CoordinateQuery;

typedef struct TargetPoint {
    unsigned int x : 16;
    unsigned int height : 16;
    unsigned int y : 16;
    unsigned int unknown_6 : 16;
} TargetPoint;

typedef struct CandidateCoordinate {
    s8 x, y;
    u8 unknown_2[2];
} CandidateCoordinate;

typedef char TargetRowStride[(sizeof(TargetRow) == 44) ? 1 : -1];
typedef char TargetCountOffset[((u32)&((TargetRecord *)0)->row_count == 704) ? 1 : -1];
typedef char QuerySize[(sizeof(CoordinateQuery) == 12) ? 1 : -1];
typedef char PointSize[(sizeof(TargetPoint) == 8) ? 1 : -1];

#define APPEND_ROW(record, target) \
    ((record)->rows[(record)->row_count].context = (target), (record)->row_count++)

u32 ResolveActionTargets(TargetRecord *record,
    UnitContext *required_context, u32 lookup_context, UnitContext *source,
    u8 requested_x, u8 requested_y, u16 action,
    u16 equipment, u8 mode,
    UnitContext *override_context, const CandidateCoordinate *coordinates,
    u8 flag) asm("ActionDependency_000A39F8");

u32 ResolveActionTargets(TargetRecord *record,
    UnitContext *required_context, u32 lookup_context, UnitContext *source,
    u8 requested_x, u8 requested_y, u16 action,
    u16 equipment, u8 mode,
    UnitContext *override_context, const CandidateCoordinate *coordinates,
    u8 flag)
{
    CoordinateQuery query;
    u32 mode3_scratch[96], scratch[96];
    u32 mode3_context, mode3_value, selected_context_output, selected_value;
    TargetPoint source_point, target_point;
    u16 original_action;
    u32 enable_second_processor = 1;
    u16 flags;
    s32 x, y;

    original_action = action;
    if (original_action == 223)
        action = 0;
    x = (s8)requested_x;
    y = (s8)requested_y;
    record->source = source;
    record->action = action;
    record->equipment = equipment;
    record->x = x;
    record->y = y;
    record->mode = mode;
    record->marker = 255;
    if (source) {
        record->classification = (x == source->unit->x && y == source->unit->y) || mode == 12
            ? source->unit->facing
            : RetailCall_0809d6bc((s8)(x - source->unit->x), (s8)(y - source->unit->y));
    }
    flags = record->flags;
    if (flag)
        flags |= 16;
    record->flags = flags;

    if (mode == 12) {
        APPEND_ROW(record, source);
        record->action = original_action;
        return 1;
    }
    if (mode == 3) {
        u32 result;
        u8 radius = RetailCall_080b7dc8((u32)record->source->unit, action, equipment, 0);

        mode3_context = RetailCall_08099644(lookup_context, (s8)requested_x, (s8)requested_y);
        result = RetailCall_080a12fc((u32)mode3_scratch, (u32)source,
            mode3_context, (s8)source->unit->x, (s8)source->unit->y,
            (s8)radius, 1024, &mode3_context, &mode3_value,
            (u32)&record->point_x, 1, 0);
        record->value = mode3_value;
        record->result = result;
        if (mode3_context)
            APPEND_ROW(record, (UnitContext *)mode3_context);
        record->action = original_action;
        return 1;
    }

    {
        u32 tag = (u8)RetailCall_0812ee98((u32)source->unit, equipment);

        if (action == 0 && (tag == 13 || tag == 14)) {
            UnitContext *target;
            u32 result;
            u8 radius = RetailCall_080b7dc8((u32)source->unit, 0, equipment, 0);

            target = (UnitContext *)RetailCall_08099644(lookup_context, (s8)requested_x, (s8)requested_y);
            result = RetailCall_080a12fc((u32)scratch,
                (u32)source, (u32)target,
                (s8)source->unit->x, (s8)source->unit->y,
                (s8)radius, mode == 2 ? 2304 : 1024,
                &selected_context_output, &selected_value,
                (u32)&record->point_x, 0, mode == 2 ? 1 : 0);
            record->value = selected_value;
            record->result = result;
            if (mode != 2)
                target = (UnitContext *)selected_context_output;
            if (override_context)
                target = override_context;
            if (target)
                APPEND_ROW(record, target);
        } else if (action == 0 && tag == 19) {
            UnitContext *target = (UnitContext *)RetailCall_08099644(lookup_context, (s8)requested_x, (s8)requested_y);

            if (mode != 2) {
                u8 *source_x_address = &source->unit->x;
                s32 source_y = (s8)source->unit->y;
                u16 *output = &record->point_x;
                s32 source_x = (s8)*source_x_address;

                source_point.x = source_x * 32 + 16;
                source_point.y = source_y * 32 + 16;
                source_point.height = (RetailCall_08099c1c((u32)source, source_x, source_y) << 4) + 24;
                target_point.x = target->unit->x * 32 + 16;
                target_point.y = target->unit->y * 32 + 16;
                target_point.height = ((u8)RetailCall_0801cc18(target->unit->x, target->unit->y) << 4) + 24;
                target = (UnitContext *)RetailCall_080a05c4((u32)source,
                    &source_point, &target_point, (u32)output);
            } else {
                record->point_x = target->unit->x * 32 + 16;
                record->point_height = ((u8)RetailCall_0801cc18(target->unit->x, target->unit->y) << 4) + 16;
                record->point_y = target->unit->y * 32 + 16;
            }
            if (target)
                APPEND_ROW(record, target);
        } else if ((RetailCall_080b7c50((u32)source->unit, action, equipment, 0) & 15) == 4) {
            UnitContext **contexts;
            s32 index, count;

            contexts = (UnitContext **)scratch;
            count = RetailCall_08099d08(lookup_context, (u32 *)contexts);
            for (index = 0; index < count; index++) {
                if (action == 301 && (u8)RetailCall_080c8280((u32)contexts[index]->unit))
                    continue;
                if ((u8)RetailCall_080cdcec((u32)contexts[index]->unit))
                    continue;
                APPEND_ROW(record, contexts[index]);
            }
            contexts = (UnitContext **)scratch;
            count = RetailCall_08099d34(lookup_context, (u32 *)contexts);
            for (index = 0; index < count; index++) {
                if (action == 301 && (u8)RetailCall_080c8280((u32)contexts[index]->unit))
                    continue;
                if ((u8)RetailCall_080cdcec((u32)contexts[index]->unit))
                    continue;
                APPEND_ROW(record, contexts[index]);
            }
            if (action == 301) {
                s32 selected = RetailCall_08142950((s16)RetailCall_08002804(), record->row_count);
                if (selected != 0)
                    gCopyRecordMemory(&record->rows[0], &record->rows[selected], 44);
                record->row_count = 1;
            }
        } else {
            s32 index, count;

            query.unit = source->unit;
            query.unit_x = source->unit->x;
            query.unit_y = source->unit->y;
            query.requested_x = requested_x;
            query.requested_y = requested_y;
            query.action = action;
            query.equipment = equipment;
            count = RetailCall_080b4a1c(&query, record->classification, 1, (u32)coordinates);
            if (count == 1)
                enable_second_processor = 0;
            if (mode == 2) {
                UnitContext *target = (UnitContext *)RetailCall_08099644(lookup_context, (s8)requested_x, (s8)requested_y);
                if (target && (u8)RetailCall_080b4c90((u32)source->unit, (u32)target->unit, 0, equipment)) {
                    APPEND_ROW(record, target);
                } else {
                    for (index = 0; index < count; index++) {
                        UnitContext *target = (UnitContext *)RetailCall_08099644(
                            lookup_context, coordinates[index].x, coordinates[index].y);
                        if (!target)
                            continue;
                        if ((u8)RetailCall_080c8298((u32)target->unit))
                            continue;
                        if (action == 0 && override_context != target &&
                            (u8)RetailCall_0812e470((u32)target->unit) == 0)
                            continue;
                        APPEND_ROW(record, target);
                        record->x = record->rows[0].context->unit->x;
                        record->y = record->rows[0].context->unit->y;
                        break;
                    }
                }
            } else {
                for (index = 0; index < count; index++) {
                    UnitContext *target = (UnitContext *)RetailCall_08099644(
                        lookup_context, coordinates[index].x, coordinates[index].y);
                    if (!target)
                        continue;
                    if ((u8)RetailCall_080c8298((u32)target->unit))
                        continue;
                    if (action == 0 && override_context != target &&
                        (u8)RetailCall_0812e470((u32)target->unit) == 0)
                        continue;
                    APPEND_ROW(record, target);
                }
            }
        }
    }

    if (record->action != 0 && record->action != 301) {
        RetailCall_080a3778((u32)record, lookup_context, flag);
        if (mode != 9 && enable_second_processor)
            RetailCall_080a3848((u32)record, lookup_context, flag);
    }
    if (required_context && (mode == 4 || mode == 6)) {
        s32 index;

        if (record->row_count == 0)
            return 0; /* ORIGINAL BUG: action is not restored */
        for (index = 0; index < record->row_count; index++) {
            if (record->rows[index].context == required_context) {
                record->action = original_action;
                return 1;
            }
        }
        record->action = original_action;
        return 0;
    }
    record->action = original_action;
    return 1;
}
