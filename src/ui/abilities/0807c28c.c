/* 0x0807C28C BuildAbilitySelectionRows: fills the ability list object for the
 * unit screen's five selection lists (the scene's mode byte): the two ability
 * sets (modes 0 and 1), and the reaction, support and movement abilities
 * (modes 2, 3 and 5). Returns the currently selected ability; mode 1 also
 * writes the row of the current second ability set through selected_row.
 *
 * [0x0807C28C, 0x0807C7E8), 1,372 bytes, frame 0x52C. Plain C: no inline asm,
 * no register variables, no volatile. Symbols are bound in
 * asm/interfaces/0807c28c.s; the row object matches func_0807B928's
 * (src/ui/abilities/0807b928.c).
 *
 * Disclosed levers (each measured on this file; the steps and the failed
 * controls are in .agents/skills/ffta-decomp/references/patterns.md, lanes
 * 62-72, and in the undone/ history):
 * - every loop is an ordinary loop over index with the entry, row and output
 *   pointers formed per iteration from index and count: loop.c makes the
 *   preheader and the stepping pointers;
 * - modes 0 and 1 name their zero flags word (`zero`) so its set has the loop
 *   lifetime that decides which loop pass hoists it (a literal 0: 139 / 316
 *   instructions off). Mode 0 stores the index through a u16 local (135 off
 *   without it: its set lengthens the zero's loop lifetime);
 * - modes 2, 3 and 5 form their entry pointer after the two header stores,
 *   and mode 5 adds the list base second through an integer address (1 off as
 *   &entries[ability]: the operand order of one add);
 * - the clear of the first row's description is rows[count] with count 0 (as
 *   rows[0]: 334 off), the scene mode is a local (315 off), and the
 *   enumeration count is an s32 holding the callee's u8 result.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct AbilityListEntry {
    u16 name;
    u16 description;
    u8 unknown_04[2];
    u8 type;
    u8 required_points;
} AbilityListEntry;

typedef struct AbilityRow {
    u16 position;
    u16 flags;
    u32 unknown_04;
    u32 name;
    u16 description;
    u8 points;
    u8 required_points;
    u8 type;
    u8 unknown_11[3];
} AbilityRow;

typedef struct AbilityList {
    u32 count;
    const u8 *strings; /* ROM pointer role remains unresolved. */
    u32 unknown_08;
    u8 x, y, width, height;
    u16 tile;
    u8 style;
    u8 unknown_13;
    u16 first_row;
    u8 row_height;
    u8 field_17;
    AbilityRow *rows;
    u8 unknown_1c[532];
    AbilityRow entries[0x8E]; /* Capacity as in func_0807B928's view. */
} AbilityList;

typedef struct AbilityScene {
    u8 unknown_0000[0x1131];
    u8 mode;
    u8 unknown_1132;
    u8 selected_row;
    u8 row_ids[256];
    u8 unknown_1234[0x9b0];
    u8 unit[64];
    u8 unit_points[0xe8];
    u8 *ability_owner; /* ability points start at +64 */
} AbilityScene;

typedef char AbilityRowSize[(sizeof(AbilityRow) == 20) ? 1 : -1];
typedef char AbilityListEntrySize[(sizeof(AbilityListEntry) == 8) ? 1 : -1];
typedef char AbilityListEntriesOffset[((u32)&((AbilityList *)0)->entries == 560) ? 1 : -1];
typedef char AbilitySceneUnitOffset[((u32)&((AbilityScene *)0)->unit == 0x1be4) ? 1 : -1];
typedef char AbilitySceneOwnerOffset[((u32)&((AbilityScene *)0)->ability_owner == 0x1d0c) ? 1 : -1];

extern AbilityScene *gAbilityScene;
extern const AbilityListEntry *const gAbilityLists[];
extern const u8 gListDescriptor_085567F0[];
extern const void *SelectUnitAbilityList(const u8 *unit, u8 slot, u8 *first_out, u8 *second_out);
extern u32 FindJobMatchingUnitProperty12(const u8 *unit);
extern u8 CollectRecordedOrEquippedAbilityIndicesByType(u8 *owner, u8 *out, u8 ability_type);
extern const AbilityListEntry *GetAbilityListEntry(u8 list, u8 index);

static inline u8 ReadAbilityPoints(AbilityScene *scene, u32 index)
{
    u8 *points = scene->ability_owner + 64;
    return points[index];
}

u32 BuildAbilitySelectionRows(AbilityList *list, s32 *selected_row)
{
    struct {
        u16 emitted_ids[256];
        u8 first, last;
    } range_scratch;
    u8 reaction_ids[256];
    u8 support_ids[256];
    u8 movement_ids[256];
    u32 selected;
    s32 index, count, available_count;
    u8 choice;
    u32 raw_choice;
    u32 mode;
    AbilityScene *initial_scene;
    AbilityRow *rows;

    selected = 0;
    *selected_row = selected;
    list->strings = gListDescriptor_085567F0;
    list->x = 0;
    list->y = 0;
    list->width = 20;
    list->height = 13;
    list->tile = 0x1a7;
    list->style = 0;
    list->first_row = 0;
    list->row_height = 16;
    list->field_17 = 0;
    rows = list->entries;
    list->rows = rows;

    initial_scene = gAbilityScene;
    raw_choice = initial_scene->row_ids[initial_scene->selected_row];
    choice = raw_choice;

    mode = initial_scene->mode;
    if (mode == 0) {
        const AbilityListEntry *entries;

        entries = SelectUnitAbilityList(initial_scene->unit, 1, &range_scratch.first, &range_scratch.last);
        selected = gAbilityScene->unit[7];
        count = 0;
        rows[count].description = count;
        for (index = range_scratch.first; index <= range_scratch.last; ++index) {
            const AbilityListEntry *entry = &entries[index];
            AbilityRow *row = &rows[count];
            u16 *emitted = &range_scratch.emitted_ids[count];

            if (ReadAbilityPoints(gAbilityScene, index) && entry->type) {
                u32 zero = 0;
                u16 emitted_id = index;

                *emitted = emitted_id;
                row->position = count;
                row->flags = zero;
                row->name = entry->name;
                row->description = entry->description;
                if (entry->required_points)
                    row->points = gAbilityScene->unit_points[index];
                else
                    row->points = 255;
                GetAbilityListEntry(gAbilityScene->unit[6], index);
                row->required_points = entry->required_points;
                row->type = entry->type;
                ++count;
            }
        }
        list->count = count;
        return selected;
    } else if (mode == 1) {
        const AbilityListEntry *entries;

        initial_scene->unit[54] = raw_choice;
        gAbilityScene->unit[8] = FindJobMatchingUnitProperty12(gAbilityScene->unit);
        selected = gAbilityScene->unit[8];
        entries = SelectUnitAbilityList(gAbilityScene->unit, 2, &range_scratch.first, &range_scratch.last);
        count = 0;
        rows[count].description = count;
        for (index = range_scratch.first; index <= range_scratch.last; ++index) {
            const AbilityListEntry *entry = &entries[index];
            AbilityRow *row = &rows[count];
            u16 *emitted = &range_scratch.emitted_ids[count];
            u32 zero = 0;

            if (choice != 1 && (!ReadAbilityPoints(gAbilityScene, index) || !entry->type))
                continue;
            if (gAbilityScene->unit[53] == index)
                *selected_row = count;
            *emitted = index;
            row->position = count;
            row->flags = zero;
            row->name = entry->name;
            row->description = entry->description;
            if (entry->required_points)
                row->points = gAbilityScene->unit_points[index];
            else
                row->points = 255;
            GetAbilityListEntry(gAbilityScene->unit[6], index);
            row->required_points = entry->required_points;
            row->type = entry->type;
            ++count;
        }
        list->count = count;
        return selected;
    } else if (mode == 2) {
        const AbilityListEntry *entries;

        entries = gAbilityLists[initial_scene->unit[6]];
        initial_scene->unit[58] = raw_choice;
        selected = raw_choice;
        available_count = CollectRecordedOrEquippedAbilityIndicesByType(gAbilityScene->unit, reaction_ids, 2);
        count = 0;
        for (index = 0; index < available_count; ++index) {
            u8 ability = reaction_ids[index];
            AbilityRow *row = &rows[count];
            const AbilityListEntry *entry;

            row->position = count;
            row->flags = 0;
            entry = &entries[ability];
            row->name = entry->name;
            row->description = entry->description;
            row->points = ReadAbilityPoints(gAbilityScene, ability);
            row->required_points = entry->required_points;
            row->type = entry->type;
            gAbilityScene->row_ids[count] = ability;
            ++count;
        }
        list->count = count;
        return selected;
    } else if (mode == 3) {
        const AbilityListEntry *entries;

        entries = gAbilityLists[initial_scene->unit[6]];
        initial_scene->unit[59] = raw_choice;
        selected = raw_choice;
        available_count = CollectRecordedOrEquippedAbilityIndicesByType(gAbilityScene->unit, support_ids, 3);
        count = 0;
        for (index = 0; index < available_count; ++index) {
            u8 ability = support_ids[index];
            AbilityRow *row = &rows[count];
            const AbilityListEntry *entry;

            row->position = count;
            row->flags = 0;
            entry = &entries[ability];
            row->name = entry->name;
            row->description = entry->description;
            row->points = ReadAbilityPoints(gAbilityScene, ability);
            row->required_points = entry->required_points;
            row->type = entry->type;
            gAbilityScene->row_ids[count] = ability;
            ++count;
        }
        list->count = count;
        return selected;
    } else {
        const AbilityListEntry *entries;

        entries = gAbilityLists[initial_scene->unit[6]];
        initial_scene->unit[60] = choice;
        selected = choice;
        available_count = CollectRecordedOrEquippedAbilityIndicesByType(gAbilityScene->unit, movement_ids, 5);
        count = 0;
        for (index = 0; index < available_count; ++index) {
            u8 ability = movement_ids[index];
            AbilityRow *row = &rows[count];
            const AbilityListEntry *entry;

            row->position = count;
            row->flags = 0;
            entry = (const AbilityListEntry *)(ability * sizeof(AbilityListEntry) + (u32)entries);
            row->name = entry->name;
            row->description = entry->description;
            row->points = ReadAbilityPoints(gAbilityScene, ability);
            row->required_points = entry->required_points;
            row->type = entry->type;
            gAbilityScene->row_ids[count] = ability;
            ++count;
        }
        list->count = count;
        return selected;
    }
}
