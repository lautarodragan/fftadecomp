/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0813BBB8.c
 * Original SHA-256: cca671d522b6661e72f6b3c26bcb9adb91f124896bcb392575697db08c7db215
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */

#include "engine/system.h"
#include "game/state.h"

enum { FRAMES_PER_SECOND = 60, PLAY_HOURS_MAX = 999 };

/* Every V-blank. A second has 60 frames here and 59.73 on the console. */
void CountPlayTime(void)
{
    if (gSystem.running != 0) {
        if (gSystem.clock_frames >= FRAMES_PER_SECOND - 1) {
            gSystem.clock_frames = 0;
            if (gGame.play_seconds >= 59) {
                gGame.play_seconds = 0;
                if (gGame.play_minutes >= 59) {
                    gGame.play_minutes = 0;
                    if (gGame.play_hours >= PLAY_HOURS_MAX) {
                        gGame.play_seconds = 59;
                        gGame.play_minutes = 59;
                    } else {
                        gGame.play_hours++;
                    }
                } else {
                    gGame.play_minutes++;
                }
            } else {
                gGame.play_seconds++;
            }
        } else {
            gSystem.clock_frames++;
        }
    }
}
