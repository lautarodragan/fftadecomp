/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08012014.c
 * Original SHA-256: 33d7ee508f35311711da9d1b0def4ed6b41d5d0d9dc6f8a65e37a299535b6984
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
/* 0x08012014 LoadDialogPortrait */
#include "dialog/dialog.h"

extern u8 gDecompressionBuffer[] __asm__("data_02003CB0");
extern u8 gPortraitPalette[] __asm__("data_03003B20");
extern u8 gObjectVram[] __asm__("data_06010000");
extern void (*const gCopyBytes[])(void *destination, const void *source, u32 size);
extern u8 GetUnitPortraitGraphics(void *unit) __asm__("func_080CB78C");
extern u8 GetUnitPortraitPalette(void *unit, u8 enemy) __asm__("func_080CB7C0");
extern u8 IsClanUnit(void *unit) __asm__("func_080C8240");
extern u16 DecompressPortrait(void *destination, u8 graphics) __asm__("func_080CB8B4");
extern void DecompressPortraitPalette(void *destination, u8 palette) __asm__("func_080CB8D4");
extern void QueueDmaCopy32(DialogTransfer *transfer, const void *source, void *destination,
                           u16 words);

/* Two transfers, so that no VBlank gets too long. */
void LoadDialogPortrait(void)
{
    u8 graphics;
    u8 palette;
    u16 size;
    u16 half;

    if (!(gDialog->options & DIALOG_UNIT_PORTRAIT)) {
        graphics = gDialog->portrait.packed >> 8;
        palette = gDialog->portrait.packed;
    } else {
        void *unit = gDialog->portrait.unit;

        graphics = GetUnitPortraitGraphics(unit);
        palette = GetUnitPortraitPalette(unit, !IsClanUnit(unit));
    }

    size = DecompressPortrait(gDecompressionBuffer, graphics);
    half = size >> 1;
    QueueDmaCopy32(&gDialog->portrait_transfers[0], gDecompressionBuffer,
                   gObjectVram + gDialog->portrait_vram, half >> 2);
    QueueDmaCopy32(&gDialog->portrait_transfers[1], gDecompressionBuffer + half,
                   gObjectVram + gDialog->portrait_vram + half, half >> 2);
    DecompressPortraitPalette(gDecompressionBuffer + size, palette);
    gCopyBytes[0](gPortraitPalette, gDecompressionBuffer + size, 0x60);
}
