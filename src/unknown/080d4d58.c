#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080D4D58.c; SHA256 cfd4122f0b113651cc6f598bd2377ab8c6de2a9b1d34ff590e0c96e0c09fde13; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Target: 0x080D4D58..0x080D4DA0, 72 bytes including the literal pool.
 */
typedef struct {
    u16 *control[4];
} BackgroundControls;

/* The BG0CNT..BG3CNT shadows at 0x03000942..0x03000948. */
extern const BackgroundControls data_08149AB4;

void func_080D4D58(u8 background, u8 mosaic)
{
    BackgroundControls controls = data_08149AB4;

    if (mosaic)
        *controls.control[background] |= 0x40;
    else
        *controls.control[background] &= ~0x40;
}
