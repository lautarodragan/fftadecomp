/* 0x08019758 WriteMissionPlaceName */
#include "text/text_variables.h"

typedef struct {
    u8 unknown_00[69];
    u8 place;
} __attribute__((packed)) MissionPlaceView;

extern const MissionPlaceView gMissions[] __asm__("gMissionDefinitions");
extern const u8 gMissionPlaces[][12] __asm__("g_table_08563A70");

enum { FIRST_PLACE_NAME = 717 };

/* Where the clan has to go. */
u32 WriteMissionPlaceName(u8 *output)
{
    const MissionPlaceView *mission;
    const u8 *place;
    const u8 *name;

    if (gTextContext.subject.mission != 0)
        mission = &gMissions[gTextContext.subject.mission->mission];
    else
        mission = &gMissions[gTextContext.number_0c];
    place = gMissionPlaces[mission->place];
    name = gNames[FIRST_PLACE_NAME + place[0]];
    CopyText(output, name);
    return 0;
}
