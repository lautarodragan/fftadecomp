/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08012950.c
 * Original SHA-256: a135a0c9d14cd884a5fa8366d8a396b1e231d63e87e3a2b753df3cf40c0784e2
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 unknown_00[8];
    u8 status;
    u8 unknown_09[2];
    u8 variant;
    u16 flags;
    u8 unknown_0e[8];
    u16 scale;
    u16 limit;
    u8 unknown_1a[0x0d];
    u8 handle;
    u8 sound_played;
    u8 unknown_29[2];
    u8 extra;
    u8 unknown_2c[0x0e];
    u16 options;
    u8 unknown_3c[8];
    u8 object[0x2c];
    u8 renderer[0x290];
    u8 *buffer;
    u8 *selected;
    const u8 *active;
} Context08012950;

typedef struct {
    u8 unknown_0000[0x2fc0];
    u8 sound_flags;
} Global08012950;

extern Context08012950 *gDialog;
extern Global08012950 g_state_02000000;
extern u8 ReturnFromTextVariable(void);
extern void CloseWindow(void *, u8);
extern void UpdateDialogWindow(void);
extern u8 func_080098F4(void (*)(void), u8);
extern void DrawGlyph(void *, u16);
extern void func_08141540(u16);
extern u8 RunTextControl(void);

/* 0x08012950..0x08012A98: 328 bytes, 139 instructions. */
u8 PrintDialogText(u8 immediate)
{
    s32 forced = 0;

    if (immediate) {
        gDialog->limit = 0x8000;
        forced = 1;
    } else {
        if (gDialog->limit + gDialog->scale <= 0x7fff)
            gDialog->limit += gDialog->scale;
    }

    while (gDialog->limit > 0x100) {
        u8 code = *gDialog->active;

        if (code == 0) {
            if (!ReturnFromTextVariable()) {
                CloseWindow(gDialog->object, gDialog->variant);
                if (gDialog->extra)
                    gDialog->options &= 0xfeff;
                if (!(gDialog->flags & 0x1000))
                    gDialog->handle = func_080098F4(UpdateDialogWindow, 0);
                gDialog->status = 3;
                break;
            }
        } else if (code & 0x80) {
            DrawGlyph(gDialog->renderer,
                          ((code << 8) | gDialog->active[1]) & 0x7fff);
            gDialog->active += 2;
            if (!gDialog->sound_played && !forced) {
                func_08141540(0x6e);
                if ((g_state_02000000.sound_flags & 0x18) == 8)
                    gDialog->sound_played = 1;
            }
        } else if (code == 0x40) {
            if (RunTextControl())
                break;
        }
        gDialog->limit -= 0x100;
    }
    return gDialog->status;
}
