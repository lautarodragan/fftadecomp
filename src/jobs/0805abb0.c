#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed int s32;

struct MenuRowView {
    u8 unknown00[17];
    u8 row;
};

extern u8 *gMenuOwner;
extern const u16 gMenuKeyShadow;
extern const u8 gSelectionState[];
extern const u8 gCommonTextPointers[];
extern void *PreserveMenuScrollObject(void *, u32);
extern u32 QueryClampedSelectionIndex(void *, s32);
extern const u8 *ReadMappedJobContentPointer(u8);
/* The row is the full saved byte; this callee interprets its LOW8 as signed. */
extern void RenderSelectionText(const u8 *, void *, u32, u32);
/* The original explicitly passes a third word of one. The selected callee
 * consumes only the first two arguments; no meaning is assigned to the extra. */
extern void ApplySceneKeyIfResolved(void *, u16, ...);



void RefreshMappedJobList(void) __asm__("CoreClosure31_0005ABB0");

void RefreshMappedJobList(void)
{
    u8 *owner = gMenuOwner;
    struct MenuRowView *controls =
        (struct MenuRowView *)(owner + 0xd40);
    u8 row;
    u32 keys;

    /* The actual control base is formed before its separate byte field read. */
    row = controls->row;
    keys = gMenuKeyShadow;

    if (keys & 64) {
        u32 selected;
        u32 record_offset;
        u32 record_base;

        row = (u8)(row - 1);
        PreserveMenuScrollObject(owner + 0xd54, 64);
        selected = (u8)QueryClampedSelectionIndex(gMenuOwner + 0xd20, (s8)row);
        record_base = (u32)gSelectionState;
        record_offset = (u32)selected * 16;

        if (*(u32 *)(record_offset + record_base + 0x2e78) != 0) {
            const u8 *text = ReadMappedJobContentPointer(selected);
            RenderSelectionText(text, gMenuOwner + 0xd20, row, 0);
        } else {
            u32 flag_base = record_base + 0x2e7c;
            if (*(u8 *)(record_offset + flag_base) != 0) {
                const u8 *text = ReadMappedJobContentPointer(selected);
                RenderSelectionText(text, gMenuOwner + 0xd20, row, 4);
            } else {
                const u8 *table = gCommonTextPointers;
                const u8 *text;
                text = *(const u8 *const *)(table + 152);
                RenderSelectionText(text, gMenuOwner + 0xd20, row, 0);
            }
        }
        ApplySceneKeyIfResolved(gMenuOwner + 0xd20, 64, 1);
        return;
    }

    {
    u32 active_keys = (u32)keys & 128;
    /* This fullword predicate is the original R0 result, separate from keys. */
    __asm__("" : "+r"(active_keys));
    if (active_keys) {
        u32 selected;
        u32 record_offset;
        u32 record_base;

        row = (u8)(row + 1);
        PreserveMenuScrollObject(owner + 0xd54, 128);
        selected = (u8)QueryClampedSelectionIndex(gMenuOwner + 0xd20, (s8)row);
        record_base = (u32)gSelectionState;
        record_offset = (u32)selected * 16;

        if (*(u32 *)(record_offset + record_base + 0x2e78) != 0) {
            const u8 *text = ReadMappedJobContentPointer(selected);
            RenderSelectionText(text, gMenuOwner + 0xd20, row, 0);
        } else {
            u32 flag_base = record_base + 0x2e7c;
            if (*(u8 *)(record_offset + flag_base) != 0) {
                const u8 *text = ReadMappedJobContentPointer(selected);
                RenderSelectionText(text, gMenuOwner + 0xd20, row, 4);
            } else {
                const u8 *table = gCommonTextPointers;
                const u8 *text;
                text = *(const u8 *const *)(table + 152);
                RenderSelectionText(text, gMenuOwner + 0xd20, row, 0);
            }
        }
        ApplySceneKeyIfResolved(gMenuOwner + 0xd20, 128, 1);
    }
    }
}
