#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08136A10.c; SHA256 52543e4cbe1090403c0d2b4fee0b1048002ba647194757df9941dba5ef5e76be; original notices retained. */

typedef struct {
    u8 unknown_0000[0x8620];
    u8 effects[0x334];
    u8 unknown_8954[0xE];
    u8 selection;
    u8 mode_selection;
    u8 unknown_8964[3];
    u8 result;
    u16 duration;
    u8 unknown_896A[0x29];
    u8 menu;
    u8 cursor_frame;
    u8 unknown_8995[3];
    u32 effect_seed;
} TitleMenu;

typedef struct {
    u8 unknown_0000[0x2FC2];
    unsigned mode : 2;
} GameOptions;

extern TitleMenu *gTitleWork;
extern GameOptions g_state_02000000;
extern u16 gKeys[];
extern const s16 data_083A8C6C[];
extern const s16 data_083A8C78[];
extern const u8 data_083A8C9E[], data_083A8CAC[], data_083A8CC0[];
extern const u8 data_083A8CD4[], data_083A8CE2[], data_083A8CF0[], data_083A8CFE[];
extern void PlaySound(u16 song_id);
extern void SetTitleRandomSeed(u32 value, u32 *destination);
extern void func_08135CFC(u8 mode);
extern void RestartFlyerColors(void *effects);
extern void DrawSprite(const void *source, s32 x, s32 y, u8 variant,
                          u8 flip_x, u8 flip_y, u8 flag_28, u8 flag_29,
                          u32 value, u8 mode, u32 palette_offset);

/* The title renderer numbers the normal, selected and cursor variants. */
#define DRAW(source, x, y, flipped, style) \
    DrawSprite(source, x, y, 0, 0, 0, flipped, 0, 0, 0, (style))

void UpdateTitleMenu(u8 *phase)
{
    s16 x = 0;
    s16 y = 0;
    u8 styles[3];
    u8 flip;
    s16 frame;

    styles[0] = styles[1] = styles[2] = 1;
    flip = 0;
    switch (gTitleWork->menu) {
    case 0:
        if (gKeys[2] & 0x80) {
            if (gTitleWork->selection == 2)
                gTitleWork->selection = 0;
            else
                gTitleWork->selection++;
            PlaySound(109);
        } else if (gKeys[2] & 0x40) {
            if (gTitleWork->selection == 0)
                gTitleWork->selection = 2;
            else
                gTitleWork->selection--;
            PlaySound(109);
        }
        styles[gTitleWork->selection] = 3;
        x = data_083A8C6C[gTitleWork->selection << 1];
        y = data_083A8C6C[(gTitleWork->selection << 1) + 1];
        if ((gKeys[1] & 8) || (gKeys[1] & 1)) {
            switch (gTitleWork->selection) {
            case 0:
                PlaySound(153);
                *phase = 10;
                gTitleWork->duration = 30;
                gTitleWork->result = 4;
                SetTitleRandomSeed(23, &gTitleWork->effect_seed);
                break;
            case 1:
                PlaySound(153);
                *phase = 10;
                gTitleWork->duration = 20;
                gTitleWork->result = 2;
                SetTitleRandomSeed(23, &gTitleWork->effect_seed);
                break;
            case 2:
                PlaySound(100);
                gTitleWork->menu = 1;
                gTitleWork->mode_selection = g_state_02000000.mode;
                break;
            }
        }
        break;
    case 1: {
        u8 mode_styles[3];
        mode_styles[0] = mode_styles[1] = mode_styles[2] = 1;
        if (gKeys[2] & 0x80) {
            if (gTitleWork->mode_selection == 2)
                gTitleWork->mode_selection = 0;
            else
                gTitleWork->mode_selection++;
            PlaySound(109);
        } else if (gKeys[2] & 0x40) {
            if (gTitleWork->mode_selection == 0)
                gTitleWork->mode_selection = 2;
            else
                gTitleWork->mode_selection--;
            PlaySound(109);
        }
        x = data_083A8C78[gTitleWork->mode_selection << 1];
        y = data_083A8C78[(gTitleWork->mode_selection << 1) + 1] + 3;
        if (gKeys[1] & 2) {
            PlaySound(105);
            gTitleWork->menu = 0;
            break;
        }
        if (gKeys[1] & 1) {
            PlaySound(100);
            func_08135CFC(gTitleWork->mode_selection);
            RestartFlyerColors(gTitleWork->effects);
            gTitleWork->menu = 0;
        }
        mode_styles[gTitleWork->mode_selection] = 3;
        DRAW(data_083A8CD4, 154, 80, 0, mode_styles[0]);
        DRAW(data_083A8CE2, 154, 96, 0, mode_styles[1]);
        DRAW(data_083A8CF0, 154, 112, 0, mode_styles[2]);
        flip = 1;
        break;
    }
    }
    DRAW(data_083A8C9E, 28, 72, 0, styles[0]);
    DRAW(data_083A8CAC, 20, 88, 0, styles[1]);
    DRAW(data_083A8CC0, 12, 112, 0, styles[2]);
    gTitleWork->cursor_frame++;
    gTitleWork->cursor_frame %= 30U;
    frame = gTitleWork->cursor_frame / 5U;
    DRAW(data_083A8CFE, x + frame, y, flip, 4);
}
