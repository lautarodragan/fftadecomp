/* 0x0813BB04 FillSaveHeader */
#include "ffta/types.h"
#include "game/state.h"

typedef void (*CopyFunction)(void *destination, const void *source, u32 bytes);
#define COPY_BYTES (*(CopyFunction *)0x0836D4BC)        /* gCopyBytes */

extern u32 CountCompletedMissions(Game *game);
extern u32 GetSavedPlace(Game *game, u8 kind);

/* What the save and load screens show without reading the whole save. */
void FillSaveHeader(u8 slot, Game *game)
{
    SaveHeader *header = &game->save_header;
    u32 place;
    u8 level;

    COPY_BYTES(header->player_name, game->player_name, 20);
    level = game->units[0].level;
    header->player_level = level;
    header->hours = game->play_hours;
    header->minutes = game->play_minutes;
    COPY_BYTES(header->clan_name, game->clan_name, 20);
    level = game->unknown_21b4[0][0];
    header->clan_level = level;
    header->completed_missions = CountCompletedMissions(game);
    header->version = 1;
    place = GetSavedPlace(game, game->unknown_2182[0]);
    header->place = place;
    header->place_high = place >> 16;
}
