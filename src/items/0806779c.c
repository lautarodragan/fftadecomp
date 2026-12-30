#include "items/property_access.h"
#include "items/interfaces/0806779c_bindings.h"
const char *RemainingCore48_0006779C(struct SelectionMenu *menu,u16 index)
{
    switch(menu->kind) {
    case 1: {
        const char *const *bank = battle_names;
        return bank[choices_one[(s16)index]];
    }
    case 2: {
        const char *const *bank = battle_names;
        return bank[choices_two[(s16)index]];
    }
    case 3: {
        const struct SelectedRecord *record = menu->parent->entries[(s16)index].record;
        const char *const *bank = quest_names;
        return bank[record->id];
    }
    case 4: {
        u16 name = ReadItemNameId(*menu->parent->entries[(s16)index].item);
        return content_names[name];
    }
    case 5: {
        const u8 *category = menu->parent->entries[(s16)index].category;
        register u32 name_base __asm__("r2") = 498;
        register u32 name __asm__("r0");
        __asm__("" : "+r"(category), "+r"(name_base));
        name = name_base;
        __asm__("" : "+r"(name));
        name += *category;
        __asm__("" : "+r"(name));
        return content_names[name];
    }
    case 6: {
        struct SelectionParent *parent = menu->parent;
        u32 offset = (s16)index * 4;
        union SelectionEntry *entry;
        entry = parent->entries;
        entry = (union SelectionEntry *)((u8 *)entry + offset);
        return GetCategoryName(entry->id);
    }
    case 7:
        return *menu->parent->entries[(s16)index].text;
    default:
        return battle_names[0];
    }
}
