#ifndef FFTA_ENGINE_GAME_MODE_H
#define FFTA_ENGINE_GAME_MODE_H

#include "ffta/unsigned_types.h"

/* What the game is doing as a whole. UpdateGameMode puts the routine of the mode in
 * slot 1 of gMainRoutines. See docs/engine.md. */
enum GameMode {
    MODE_NONE = 0,
    MODE_WORLD_MAP = 1,
    MODE_FIELD = 2,             /* battles, story scenes and the town screens */
    MODE_3 = 3,                 /* units of the clan, from the world map */
    MODE_4 = 4,
    MODE_TITLE = 5,
    MODE_SAVE = 6,
    MODE_LOAD = 7,
    MODE_8 = 8,                 /* from the world map */
    MODE_OPENING = 9,
    MODE_10 = 10,               /* from the world map, before a mission */
    MODE_LOGO = 11,
    MODE_COUNT = 12
};

enum GameModeRequest {
    REQUEST_REPLACE = 0x8000,   /* or the mode: leave the current one for good */
    REQUEST_BACK = 0xFFFE,
    REQUEST_NONE = 0xFFFF
};

/* One mode can wait below another one. There is room for two: a third one would
 * overwrite gGameModeDepth and what follows. */
typedef struct GameModeEntry {
    struct GameModeEntry *previous;
    u16 mode;
} GameModeEntry;
enum { GAME_MODES_STACKED_MAX = 2 };

#endif
