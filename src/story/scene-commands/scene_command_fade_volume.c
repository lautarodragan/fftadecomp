#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08123714.c; SHA256 0dfc420baee02a54a7f7d83f8485f395311aeee3ebf8e0eccbe987e61b3b3a3f; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x08123714, 0x08123770), 92 bytes. */
u8 GetSceneMusic(void);
void ContinueMusic(u16 value);
void StartSceneVolumeFade(void *context, u32 target, u16 duration, u8 channels);

u32 SceneCommandFadeVolume(void *context, const u8 *script)
{
    u8 value = script[1];
    u8 channels = script[4];
    u32 duration = script[2] | (script[3] << 8);
    u32 lane = value;
    u32 target = 0;
    int index;

    for (index = 0; index < 4; index++, lane <<= 8) {
        if ((channels >> index) & 1)
            target |= lane;
    }

    if ((channels & 1) && target != 0)
        ContinueMusic(GetSceneMusic());
    StartSceneVolumeFade(context, target, duration, channels);
    return 0x115;
}
