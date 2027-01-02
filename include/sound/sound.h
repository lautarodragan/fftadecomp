#ifndef FFTA_SOUND_SOUND_H
#define FFTA_SOUND_SOUND_H

#include "ffta/unsigned_types.h"

enum SoundEnabled { MUSIC_ENABLED = 1, SOUND_EFFECTS_ENABLED = 2 };
enum SoundPlayer { SOUND_PLAYER_1 = 1, SOUND_PLAYER_2 = 2 };
enum { NO_MUSIC = 0xFFFF };

/* Music and effects are numbers in gSongs. */
typedef struct Song {
    const void *header;
    u16 player;
    u16 priority;
} Song;

/* The m4a driver's player; the rest is in libraries/m4a. */
typedef struct SoundPlayerState {
    const void *song;
    u16 active_tracks;
    u16 paused;
} SoundPlayerState;

extern u8 gSoundEnabled;
extern const Song gSongs[];

void PlayMusic(u32 number);
void StopMusic(void);
void FadeOutMusic(u32 speed);
void ContinueMusic(u16 number);
void PlaySound(u16 number);
void StopSound(u16 player);

#endif
