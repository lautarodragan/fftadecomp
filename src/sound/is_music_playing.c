/* 0x0814180C IsMusicPlaying */
#include "sound/sound.h"

extern SoundPlayerState gMusicPlayer;

u32 IsMusicPlaying(void)
{
    u32 tracks;

    if (gSoundEnabled & MUSIC_ENABLED)
        goto enabled;
    return 0;
enabled:
    tracks = gMusicPlayer.active_tracks;
    if (tracks != 0)
        tracks = 1;
    return tracks;
}
