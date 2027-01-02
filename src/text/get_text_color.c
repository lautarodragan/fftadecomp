/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08013794.c
 * Original SHA-256: b45ff1f20ba3bc53f34389217f1e770f6762ed208fafcce0c29bde5ea585cadb
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08013794 GetTextColor */
#include "game/state.h"

/* Four for each colour mode. */
extern const u16 gTextColors[];

/* color: 1 to 4. */
u16 GetTextColor(u8 color)
{
    return gTextColors[(u16)(gGame.settings.color_mode * 4 + color - 1)];
}
