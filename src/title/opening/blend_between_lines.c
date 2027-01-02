#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0813DE38.c; SHA256 dc0eb94538d9d71c28c0e5ef71b5aec3d4ea6e21152a54ebc081cb36f2807507; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

extern void StartHBlankDma(u32 channel, const void *source,
                          void *destination, u32 control);

/* Target [0x0813DE38, 0x0813DF5C), 292 complete bytes.
 */
void BlendBetweenLines(u8 channel, u16 *buffer, u8 start, u8 end,
                   u8 eva_from, u8 evb_from, u8 eva_to, u8 evb_to)
{
    u8 row;
    u8 span;
    s16 eva;
    s16 evb;
    s16 eva_step;
    s16 evb_step;

    span = end - start;
    eva = eva_from << 8;
    evb = evb_from << 8;
    eva_step = ((eva_to - eva_from) << 8) / span;
    evb_step = ((evb_to - evb_from) << 8) / span;

    for (row = 0; row < start; row++)
        buffer[row] = eva_from | (evb_from << 8);
    for (row = start; row < end; row++) {
        buffer[row] = (evb & ~0xFF) | (eva >> 8);
        eva += eva_step;
        evb += evb_step;
    }
    for (row = end; row < 160; row++)
        buffer[row] = eva_to | (evb_to << 8);
    StartHBlankDma(channel, buffer, (void *)0x04000052, 0x20400001);
}
