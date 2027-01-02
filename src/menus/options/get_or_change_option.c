/* 0x080094BC GetOrChangeOption */

#include "ffta/types.h"
#include "game/settings.h"

struct OptionsMenuWindow { u8 prefix[17]; u8 selected; };

enum Option {
    OPTION_COLOR_MODE, OPTION_CURSOR_TYPE, OPTION_CURSOR_SPEED, OPTION_MESSAGE_SPEED,
    OPTION_ATTACK_NAME, OPTION_SHOW_EXP, OPTION_JUDGE_POINTS, OPTION_INCLUDE_UNEQUIPPED,
    OPTION_L_BUTTON, OPTION_DEFAULTS
};
extern u8 *gOptionsMenu;
extern const Settings gDefaultSettings;
extern int AreBytesDifferent(const void *, const void *, int);
extern void SetCursorSpeed(u8);
extern u32 GetListIndex(void *, s8);
extern void memcpy(void *, const void *, u32);

/* Query the working copy, or apply the selected value to that same snapshot.
 * A callback may replace the context; retain the original settings pointer. */
u32 GetOrChangeOption(u8 option, u8 query)
{
    u8 *context = gOptionsMenu;
    Settings *settings = (Settings *)(context + 0x1bcc);
    if (query) {
        switch (option) {
        case OPTION_COLOR_MODE: return settings->color_mode;
        case OPTION_CURSOR_TYPE: return settings->cursor_type;
        case OPTION_CURSOR_SPEED: return settings->cursor_speed;
        case OPTION_MESSAGE_SPEED: return settings->message_speed != 0;
        case OPTION_ATTACK_NAME: return (((const u8 *)settings)[0] >> 6) & 1;
        case OPTION_SHOW_EXP: return ((const u8 *)settings)[1] & 1;
        case OPTION_JUDGE_POINTS: return settings->judge_points;
        case OPTION_INCLUDE_UNEQUIPPED: return (((const u8 *)settings)[1] >> 1) & 1;
        case OPTION_L_BUTTON: return settings->l_button;
        case OPTION_DEFAULTS: {
            int comparison = AreBytesDifferent(settings, &gDefaultSettings, 4);
            u32 is_default = 0;
            if (comparison == 0)
                is_default = 1;
            return is_default;
        }
        }
    } else {
        void *selection_view = context + 752;
        struct OptionsMenuWindow *window = (struct OptionsMenuWindow *)(context + 784);
        u32 row_result = GetListIndex(selection_view, (s8)window->selected);
        u8 *current_context = gOptionsMenu;
        s16 row = (s16)row_result;
        u32 value;
        current_context += row * 4;
        value = current_context[824];
        switch (option) {
        case OPTION_COLOR_MODE: settings->color_mode = value; break;
        case OPTION_CURSOR_TYPE: settings->cursor_type = value; break;
        case OPTION_CURSOR_SPEED:
            settings->cursor_speed = value;
            SetCursorSpeed(settings->cursor_speed);
            break;
        case OPTION_MESSAGE_SPEED: settings->message_speed = (0u - value) >> 31; break;
        case OPTION_ATTACK_NAME: settings->attack_name = (0u - value) >> 31; break;
        case OPTION_SHOW_EXP: settings->show_exp = (0u - value) >> 31; break;
        case OPTION_JUDGE_POINTS: settings->judge_points = (0u - value) >> 31; break;
        case OPTION_INCLUDE_UNEQUIPPED: settings->include_unequipped = (0u - value) >> 31; break;
        case OPTION_L_BUTTON: settings->l_button = value; break;
        case OPTION_DEFAULTS:
            if (value == 0)
                return 1;
            {
                u8 *reset_destination = gOptionsMenu;
                reset_destination += 0x1bcc;
                memcpy(reset_destination, &gDefaultSettings, 4);
            }
            break;
        }
    }
    return 0;
}
