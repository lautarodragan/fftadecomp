/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0800397C.c
 * Original SHA-256: 484feb9a6c94d9bb1f6de1af92ba78e1beedf94597855dbb83b63f7b3bec055a
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */

#include "engine/game_mode.h"

extern u8 gGameModeFirstStep;
extern u16 gGameMode;
extern u8 gGameModeDepth;
extern GameModeEntry gGameModeStack[];
extern GameModeEntry *gGameModeTop;

/* Writes the stack without going through UpdateGameMode. */
void SetGameModeStackToBattle(u8 above_world_map)
{
    gGameModeFirstStep = 0;
    gGameMode = MODE_FIELD;
    if (above_world_map != 0) {
        GameModeEntry *second;

        gGameModeDepth = 2;
        gGameModeStack[0].previous = 0;
        gGameModeStack[0].mode = MODE_WORLD_MAP;
        gGameModeTop = second = &gGameModeStack[1];
        second->previous = &gGameModeStack[0];
        second->mode = MODE_FIELD;
    } else {
        gGameModeDepth = 1;
        gGameModeTop = &gGameModeStack[0];
        gGameModeStack[0].previous = 0;
        gGameModeStack[0].mode = MODE_FIELD;
    }
}
