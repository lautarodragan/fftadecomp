#include "ffta/unsigned_types.h"
typedef void (*CopyBytes)(void *, const void *, u32);
struct RecordHeader { u8 kind, unused, length; };
struct RecordState { u8 before_header[128]; u8 kind, unused, length; u8 before_result[17]; u32 *resolved; u8 before_allocation[8]; u8 *allocation; };
struct RecordRoot { u8 before_code[12]; u16 code; };
extern struct RecordRoot *RecordRootCell;
extern CopyBytes RecordCopyCell;
extern u8 RecordPalette[];
extern const u8 PackedRecordBank[];
extern const u8 *const RecordTextWords[];
extern const u8 *RecordPaletteSource_080CBABC(u32);
extern u8 *AllocateRecordBuffer_08005B28(u32);
extern u32 DecodePackedRecord_08013E9C(u8 *, const u8 *, u8 *, u32, u8 *, u8 *);
extern u32 GetRecordProperty_080CCD50(u16, u8);
extern u16 CopyRecordText_08018C24(u8 *, const u8 *);
#define FIELD_OFFSET(T,M) ((u32)&(((T *)0)->M))
typedef char result_offset[(FIELD_OFFSET(struct RecordState,resolved)==148)?1:-1];
typedef char allocation_offset[(FIELD_OFFSET(struct RecordState,allocation)==160)?1:-1];
void Source52_000273DC(struct RecordState *state)
{
    u32 header_offset = 128;
    struct RecordHeader *header;
    register struct RecordRoot **root_cell asm("r9");
    register struct RecordRoot **initial_cell asm("r1");
    u16 code;
    u16 first_category;
    header = (struct RecordHeader *)(header_offset + (u32)state);
    initial_cell = &RecordRootCell;
    root_cell = initial_cell;
    code = (*initial_cell)->code;
    first_category = code & 0x4000;
    if (first_category != 0) {
        CopyBytes *copy_cell = &RecordCopyCell;
        u8 *destination = RecordPalette;
        const u8 *source;
        u8 *allocation;
        source = RecordPaletteSource_080CBABC(0);
        (*copy_cell)(destination, source + 8, 6);
        destination += 18;
        source = RecordPaletteSource_080CBABC(0);
        (*copy_cell)(destination, source + 26, 6);
        allocation = AllocateRecordBuffer_08005B28(256);
        state->allocation = allocation;
        {
            const u8 *bank = PackedRecordBank;
            u8 *scratch;
            register struct RecordRoot **decode_cell asm("r4");
            struct RecordRoot *decode_root;
            register u32 current_code asm("r4");
            u32 category_mask;
            u32 index;
            u32 header_value;
            struct RecordHeader *header_target;
            u32 *output;
            register struct RecordRoot **result_cell asm("r2");
            scratch = allocation + 128;
            decode_cell = root_cell;
            decode_root = *decode_cell;
            current_code = decode_root->code;
            category_mask = 0x3fff;
            index = category_mask & current_code;
            DecodePackedRecord_08013E9C(allocation, bank, scratch, index, 0, 0);
            header_value = 24;
            header_target = header;
            header_target->length = header_value;
            header_value = 2;
            header_target->kind = header_value;
            output = state->resolved;
            result_cell = root_cell;
            category_mask &= (*result_cell)->code;
            *output = category_mask;
        }
    } else {
        u32 secondary_test = 0x8000;
        secondary_test &= code;
        if (secondary_test != 0) {
        u8 *allocation = AllocateRecordBuffer_08005B28(256);
        state->allocation = allocation;
        {
            const u8 *bank = PackedRecordBank;
            u8 *scratch;
            register struct RecordRoot **decode_cell asm("r4");
            struct RecordRoot *decode_root;
            register u32 current_code asm("r5");
            u32 category_mask;
            u32 index;
            u32 header_value;
            struct RecordHeader *header_target;
            u32 *output;
            register struct RecordRoot **result_cell asm("r2");
            scratch = allocation + 128;
            decode_cell = root_cell;
            decode_root = *decode_cell;
            current_code = decode_root->code;
            category_mask = 0x7fff;
            index = category_mask & current_code;
            DecodePackedRecord_08013E9C(allocation, bank, scratch, index, 0, 0);
            header_value = 24;
            header_target = header;
            header_target->length = header_value;
            header_value = 2;
            header_target->kind = header_value;
            output = state->resolved;
            result_cell = root_cell;
            category_mask &= (*result_cell)->code;
            *output = category_mask;
        }
    } else {
        state->allocation = AllocateRecordBuffer_08005B28(64);
        {
            register struct RecordRoot **property_cell asm("r1") = root_cell;
            *state->resolved = GetRecordProperty_080CCD50((*property_cell)->code, 0);
        }
        CopyRecordText_08018C24(state->allocation,
                              RecordTextWords[*state->resolved]);
    }
    }
}
