/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08013060.c
 * Original SHA-256: 5eb5e196786310bf02337152dc1a6e6b97f9e287801c43b1a142b85d692adc61
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

struct Context08013060 {
    u8 unknown_00[0x24];
    s16 value;
    u8 unknown_26[0x0e];
    u16 first_offset;
    u16 second_offset;
    s8 phase;
    u8 timer;
    u16 flags;
    u8 unknown_3c[5];
    u8 stride;
    u8 unknown_42;
    u8 count;
};

extern struct Context08013060 *gDialog;
extern const u8 gDialogMarkDurations[];
extern const u8 gListMarkImage[];
extern void DrawFrontSprite(const u8 *, u32, u16, u32,
                          u32, u32, u32, u32, s32, u32, u32);

/* Target: [0x08013060, 0x08013108), 168 bytes, 76 instructions. */
void DrawDialogChoiceCursor(void)
{
    if (gDialog->flags & 1) {
        if (gDialog->timer++ >= gDialogMarkDurations[gDialog->phase]) {
            gDialog->phase++;
            if (gDialog->phase > 2)
                gDialog->phase = 0;
            gDialog->timer = 0;
        }
        DrawFrontSprite(gListMarkImage,
                       gDialog->stride * (gDialog->count + 11) +
                           gDialog->first_offset,
                       gDialog->second_offset, 0, 0, 0, 0, 0,
                       gDialog->phase + gDialog->value, 0, 0);
    }
}
