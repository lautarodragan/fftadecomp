#include "jobs/interfaces/08026580_bindings.h"
struct StageOwner {
    u8 unknown_000[24];
    u8 *selected;
    u8 unknown_01c[1124];
    u8 stage_kinds[3];
};
extern struct StageOwner *gContextSlot_0200F438;
struct JobListBox {
    u8 left, top, width, rows_shown;
    u16 row_count;
    u8 unknown_06[3];
    u8 flags;
    u8 unknown_0a[10];
};
struct JobListMenu {
    u8 unknown_00[11];
    u8 shift;
    u8 unknown_0c[116];
    struct JobListBox box;
    u32 *jobs;
    u8 *enabled;
};
struct JobContent { u16 content; u16 unknown_02; } __attribute__((packed));
extern const struct JobContent gContentBytes_08527244[];
extern const u8 *const gContentPointers_085567F0[];

#define SELECTED (gContextSlot_0200F438->selected)

void Source52_00026580(struct JobListMenu *menu)
{
    u8 scratch[4];
    struct JobListBox *box = &menu->box;
    u8 cursor = 0;
    u32 maximum;
    const u8 *const *bank;
    u32 job;
    u16 metric;
    u8 selected_index;

    selected_index = GetSelectedIndex(SELECTED);
    maximum = 6;
    CollectStageBytes((u16)(202 + selected_index), scratch);
    if (scratch[0] == 0) {
        box->row_count -= 1;
    } else {
        gContextSlot_0200F438->stage_kinds[cursor] = 13;
        menu->jobs[cursor] = GetJobProperty(scratch[0], scratch[0], 12);
        if ((u8)SelectedPredicateOne(SELECTED) != 0 || (u8)SelectedPredicateTwo(SELECTED) != 0)
            menu->enabled[cursor] = 0;
        bank = gContentPointers_085567F0;
        job = menu->jobs[cursor];
        metric = GetTextWidthInTiles(bank[((const struct JobContent *)(4 * job + (u32)gContentBytes_08527244))->content]);
        if (metric > maximum)
            maximum = metric;
        cursor++;
    }
    if (scratch[1] == 0) {
        box->row_count -= 1;
    } else {
        gContextSlot_0200F438->stage_kinds[cursor] = 14;
        menu->jobs[cursor] = GetJobProperty(scratch[1], scratch[1], 12);
        if ((u8)SelectedPredicateOne(SELECTED) != 0 || (u8)SelectedPredicateTwo(SELECTED) != 0)
            menu->enabled[cursor] = 0;
        bank = gContentPointers_085567F0;
        job = menu->jobs[cursor];
        metric = GetTextWidthInTiles(bank[((const struct JobContent *)(4 * job + (u32)gContentBytes_08527244))->content]);
        if (metric > maximum)
            maximum = metric;
        cursor++;
    }
    if (scratch[2] == 0) {
        box->row_count -= 1;
    } else {
        gContextSlot_0200F438->stage_kinds[cursor] = 15;
        menu->jobs[cursor] = GetJobProperty(scratch[2], scratch[2], 12);
        if ((u8)SelectedPredicateOne(SELECTED) != 0 || (u8)SelectedPredicateTwo(SELECTED) != 0)
            menu->enabled[cursor] = 0;
        bank = gContentPointers_085567F0;
        job = menu->jobs[cursor];
        metric = GetTextWidthInTiles(bank[((const struct JobContent *)(4 * job + (u32)gContentBytes_08527244))->content]);
        if (metric > maximum)
            maximum = metric;
    }
    box->row_count -= 3;
    box->rows_shown = box->row_count;
    if (box->row_count <= 5)
        box->top += (6 - box->rows_shown) << 1;
    box->width = maximum;
    box->left = 28 - maximum;
    if ((u8)maximum > 10) {
        u32 shift = maximum + 245;

        menu->shift = shift + menu->shift;
    } else
        box->flags &= 239;
}
