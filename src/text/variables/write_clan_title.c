/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801928C.c
 * Original SHA-256: 12ef952fde8d75d7dec30b64730ab34cba577aa5dc06dbbf70311c59130e3b1e
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801928C WriteClanTitle */
#include "text/text_variables.h"
#include "game/state.h"

extern const u8 *const gClanTitles[];

u32 WriteClanTitle(u8 *output)
{
    if (gGame.clan_title != 0)
        CopyText(output, gClanTitles[gGame.clan_title]);
    return 0;
}
