#include "ffta/unsigned_types.h"
typedef void (*CopyBytes)(void *, const void *, u32);
struct RecordHeader { u8 kind, unused, length; } __attribute__((packed));
struct RecordState { u8 before_header[128]; struct RecordHeader header; u8 before_result[17]; u32 *resolved; u8 before_allocation[8]; u8 *allocation; };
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
void Source52_000273DC(struct RecordState *state)
{
    struct RecordHeader *header = &state->header;

    if (RecordRootCell->code & 0x4000) {
        RecordCopyCell(RecordPalette, RecordPaletteSource_080CBABC(0) + 8, 6);
        RecordCopyCell(RecordPalette + 18, RecordPaletteSource_080CBABC(0) + 26, 6);
        {
        u8 *allocation = AllocateRecordBuffer_08005B28(256);

        state->allocation = allocation;
        DecodePackedRecord_08013E9C(allocation, PackedRecordBank, allocation + 128, RecordRootCell->code & 0x3fff, 0, 0);
        header->length = 24;
        header->kind = 2;
        *state->resolved = RecordRootCell->code & 0x3fff;
        }
    } else if (RecordRootCell->code & 0x8000) {
        u8 *allocation = AllocateRecordBuffer_08005B28(256);

        state->allocation = allocation;
        DecodePackedRecord_08013E9C(allocation, PackedRecordBank, allocation + 128, RecordRootCell->code & 0x7fff, 0, 0);
        header->length = 24;
        header->kind = 2;
        *state->resolved = RecordRootCell->code & 0x7fff;
    } else {
        state->allocation = AllocateRecordBuffer_08005B28(64);
        *state->resolved = GetRecordProperty_080CCD50(RecordRootCell->code, 0);
        CopyRecordText_08018C24(state->allocation, RecordTextWords[*state->resolved]);
    }
}
