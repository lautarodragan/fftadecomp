#ifndef FFTA_GAME_SETTINGS_H
#define FFTA_GAME_SETTINGS_H

#include "ffta/unsigned_types.h"

/* The options menu, in gGame.settings. */
typedef struct Settings {
    u8 cursor_type : 1;
    u8 cursor_speed : 2;        /* SetCursorSpeed */
    u8 message_speed : 2;
    u8 unused_5 : 1;
    u8 attack_name : 1;
    u8 judge_points : 1;
    u8 show_exp : 1;
    u8 include_unequipped : 1;
    u8 l_button : 3;            /* what the L button opens */
    u8 unused_13 : 3;
    u8 color_mode : 2;          /* also on the title screen */
    u8 unused_18 : 6;
    u8 unused_24;
} __attribute__((packed)) Settings;

typedef char SettingsSizeCheck[sizeof(Settings) == 4 ? 1 : -1];

#endif
