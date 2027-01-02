#ifndef FFTA_GRAPHICS_PALETTE_EFFECTS_H
#define FFTA_GRAPHICS_PALETTE_EFFECTS_H

#include "ffta/unsigned_types.h"

/* Colours 0 to 255 are for backgrounds, 256 to 511 for sprites. All functions change
 * gPaletteBuffer, which UploadPalette copies to the hardware. See docs/engine.md. */
enum { PALETTE_COLORS = 512, SPRITE_COLORS = 256, LAST_COLOR = 511 };

extern u16 gPaletteBuffer[];

/* Where a fade goes, for each colour. */
typedef struct PaletteFadeColor {
    u16 color;
    u16 error[3];               /* red, green, blue: below 0 takes one more step */
    signed char change[3];      /* of the whole fade */
    u8 unknown_0b;
} PaletteFadeColor;

extern PaletteFadeColor gPaletteFades[];

enum PaletteEffectState { EFFECT_FINISHED = 0, EFFECT_RUNNING = 1, EFFECT_PAUSED = 2 };
enum PaletteEffectKind {
    EFFECT_FADE = 1, EFFECT_ROTATION = 2, EFFECT_SCROLL = 4, EFFECT_FRAMES = 8, EFFECT_SEQUENCE = 16
};
enum PaletteEffectFlag {
    EFFECT_UPWARD = 0x002,      /* rotation and scroll: to higher numbers */
    EFFECT_LOOP = 0x004,
    EFFECT_FREE_WHEN_DONE = 0x008,
    EFFECT_SKIP_BACKDROP = 0x010, /* fade: not the first colour of each 16 */
    EFFECT_HALF_SPEED = 0x020,
    EFFECT_ODD_FRAMES = 0x040,
    EFFECT_PHASES = 0x780       /* fade: only in these frames of each four */
};

typedef struct PaletteEffect {
    u16 state;
    u16 flags;
    u16 kind;
    u16 first;
    u16 last;
    u16 unknown_0a;
    u8 data[0x18];              /* depends on the kind */
    struct PaletteEffect *previous;
    struct PaletteEffect *next;
} PaletteEffect;

typedef struct PaletteEffectList {
    void *heap;
    PaletteEffect *first;
} PaletteEffectList;

extern PaletteEffectList gPaletteEffects;

/* Fades. Every one returns an effect, which the caller must free. */
PaletteEffect *AddPaletteFade(u16 first, u16 last, u16 frames, u16 flags);
PaletteEffect *FadePaletteToBlack(u16 first, u16 count, u16 frames);
PaletteEffect *FadePaletteToWhite(u16 first, u16 count, u16 frames);
PaletteEffect *FadePaletteToGray(u16 first, u16 count, u16 frames);
PaletteEffect *FadePaletteToSepia(u16 first, u16 count, u16 frames);
PaletteEffect *FadePaletteToColor(u16 first, u16 count, u16 frames, u16 red, u16 green, u16 blue);
PaletteEffect *FadePaletteToTint(u16 first, u16 count, u16 frames, u16 red, u16 green, u16 blue);
PaletteEffect *FadePaletteLighter(u16 first, u16 count, u16 frames, u8 amount);
PaletteEffect *FadePaletteDarker(u16 first, u16 count, u16 frames, u8 amount);

/* One colour. A scale of 256 changes nothing; amounts and weights are 16ths. */
u16 ScaleColor(u16 color, u16 red, u16 green, u16 blue);
u16 TintColor(u16 color, u16 red, u16 green, u16 blue);
u16 GetGrayOfColor(u16 color);
u16 LightenColor(u16 color, u8 amount);
u16 DarkenColor(u16 color, u8 amount);
u16 MixColors(u16 color, u16 other, u8 other_weight, u8 color_weight);

#endif
