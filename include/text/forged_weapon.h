#ifndef FFTA_TEXT_FORGED_WEAPON_H
#define FFTA_TEXT_FORGED_WEAPON_H

#include "ffta/types.h"

/* The two mission items that the smith can turn into a weapon, as the texts see them. */
typedef struct MissionItem {
    u8 unknown_00[7];
    u8 elements;            /* one bit for each */
    u8 unknown_08;
    u8 attack;
    u8 defense;
    u8 magic_power;
    u8 magic_resistance;
    u8 unknown_0d[3];
} MissionItem;

struct ForgedWeapons {
    u8 unknown_00[4];
    u8 items[2];
};

extern const MissionItem gMissionItems[] __asm__("g_table_08521214");
extern const struct ForgedWeapons *gForgedWeapons __asm__("gTextContext");

#endif
