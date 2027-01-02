/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08136DEC.c
 * Original SHA-256: 19587f1124e9df5c18d332e821e21c93a76d2abeedd203a38931d372d63b3cc4
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

// Target: complete [0x08136DEC, 0x08137040), 596 bytes.
typedef struct {
    u8 unknown_0000[0x898b];
    u8 timer;
    u8 count;
    u8 phase;
    u8 skipped;
} TitleState;

extern TitleState *gTitleWork;
extern u16 gKeys[];
extern const u8 data_083A8C84[];
extern void *FadePaletteToWhite(u16 first, u16 count, u16 duration);
extern void PlaySound(u16 song_id);
extern void DrawSprite(const void *source, s32 x, s32 y, u8 obj_mode,
                          u8 mosaic, u8 color_256, u8 flip_x, u8 flip_y,
                          u32 value, u8 mode, u32 palette);

u32 UpdatePushStart(void)
{
    s16 x = 65;
    s16 y = 105;
    u8 visible = 1;

    switch (gTitleWork->phase) {
    case 0:
        gTitleWork->timer++;
        x = 300 - gTitleWork->timer * 4;
        if (x <= 64) {
            x = 65;
            gTitleWork->timer = gTitleWork->count = 0;
            gTitleWork->phase++;
        }
        break;
    case 1:
        gTitleWork->timer++;
        if (gTitleWork->timer > 34)
            visible = 0;
        if (gTitleWork->timer > 49) {
            gTitleWork->count++;
            gTitleWork->timer = 0;
        }
        if (gTitleWork->count > 7) {
            gTitleWork->timer = gTitleWork->count = 0;
            gTitleWork->phase++;
        }
        break;
    case 2:
        gTitleWork->timer++;
        x = 65 - gTitleWork->timer * 4;
        if (x < -100) {
            gTitleWork->timer = gTitleWork->count = 0;
            visible = 0;
            gTitleWork->phase++;
        }
        break;
    case 3:
        visible = 0;
        gTitleWork->timer++;
        if (gTitleWork->timer > 64) {
            gTitleWork->phase = gTitleWork->timer = gTitleWork->count = 0;
        }
        break;
    case 4:
        visible = 1;
        gTitleWork->timer++;
        if (gTitleWork->timer > 5) {
            FadePaletteToWhite(336, 16, 15);
            gTitleWork->timer = 0;
            gTitleWork->phase = 5;
        }
        break;
    case 5:
        gTitleWork->timer++;
        x = 65 - gTitleWork->timer * 8;
        if (x < -100) {
            gTitleWork->timer = gTitleWork->count = 0;
            return 1;
        }
        break;
    }

    if (visible)
        DrawSprite(data_083A8C84, x, y, 0, 0, 0, 0, 0, 0, 0, 0);

    if (gKeys[1] & 8) {
        if (!gTitleWork->skipped) {
            PlaySound(153);
            gTitleWork->skipped = 1;
            gTitleWork->phase = 4;
            gTitleWork->timer = 0;
        }
    }
    return 0;
}
