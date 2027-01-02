/* 0x080197BC WriteRewardName */
#include "items/property_access.h"
#include "ffta/unsigned_types.h"

typedef struct MissionContentContext {
    u32 selected_record_address;
    u32 tagged_content;
} MissionContentContext;
extern volatile MissionContentContext gTextContext;
#define TEXT_CONTEXT ((volatile u8 *)&gTextContext)
extern volatile const u32 MissionContextTextPointers[];
#define CONTEXT_TEXT_POINTERS_08526680 MissionContextTextPointers

extern u32 GetItemProperty(u16 item_id, u8 property_id);
extern u16 DecodeMissionItemId(u8 encoded_id);
extern u32 GetContentPointer123(u16 content_index);
extern u32 ResolveContextTextPointerFromByte(u16 encoded_value);
extern u32 ResolveContextRecordTextPointer(const void *record);
extern u16 CopyText(u8 *output, const u8 *source);

#if defined(FFTA_TEXT_CALLBACK_M_197BC)
u32 WriteRewardName(u8 *output)
{
    u32 context_word = gTextContext.tagged_content;
    u16 category = (u16)(context_word >> 16);
    u16 context_value = (u16)context_word;
    const u8 *source;

    switch (category) {
    case 1: {
        u16 content_index = DecodeMissionItemId((u8)context_value);
        source = (const u8 *)GetContentPointer123(content_index);
        break;
    }
    case 2:
        source = (const u8 *)ResolveContextTextPointerFromByte(context_value);
        break;
    default: {
        volatile const u32 *text_pointers = CONTEXT_TEXT_POINTERS_08526680;
        u32 item_text_index = ReadItemNameId(context_value);
        source = (const u8 *)text_pointers[item_text_index];
        break;
    }
    }

    CopyText(output, source);
    return 0;
}
#endif

#if defined(FFTA_TEXT_CALLBACK_M_19814)
u32 WriteContextRecordSelectedText(u8 *output)
{
    u32 context_word = gTextContext.tagged_content;
    const u8 *resolved_source = (const u8 *)
        ResolveContextRecordTextPointer((const void *)context_word);

    if (context_word != 0) {
        CopyText(output, resolved_source);
    } else {
        const u8 *fallback_source =
            (const u8 *)CONTEXT_TEXT_POINTERS_08526680[0];
        CopyText(output, fallback_source);
    }

    return 0;
}
#endif
