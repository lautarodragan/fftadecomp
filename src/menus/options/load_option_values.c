/* 0x080088D8 LoadOptionValues */
#include "ffta/unsigned_types.h"
struct SavedOptionCell { u8 value, choice_count, column, enabled; };
struct SavedOptionDefinition { u16 choice_count, column, text_ids[8]; };
extern u8 *gOptionsMenu;
extern const struct SavedOptionDefinition gOptionDefinitions[];
extern u32 GetOrChangeOption(u8, u8);

/* Capture the ten display cells before querying the settings working copy. */
void LoadOptionValues(void)
{
    struct SavedOptionCell *cell = (struct SavedOptionCell *)(gOptionsMenu + 824);
    int option = 0;
    u32 cleared_value = 0;
    const struct SavedOptionDefinition *definition = gOptionDefinitions;
    for (; option <= 9; ++definition, ++option, ++cell) {
        cell->choice_count = definition->choice_count;
        cell->column = definition->column;
        if (option == 9) {
            u32 result;
            u32 enabled;
            cell->value = cleared_value;
            result = GetOrChangeOption(9, 1);
            enabled = 0;
            if ((u8)result == 0)
                enabled = 1;
            cell->enabled = enabled;
        } else {
            cell->value = GetOrChangeOption(option, 1);
            cell->enabled = 1;
        }
    }
}
