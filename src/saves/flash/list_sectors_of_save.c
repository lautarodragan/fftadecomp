#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0813B060.c; SHA256 6bb1ee4ec17c96615875afb5b56047c53089d63c74306daeedae005f56afbe4d; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Target: complete [0x0813B060, 0x0813B0A8), 72 bytes, 33 instructions.
 * The only caller, 0x0813B57C, passes a 20-byte stack object, which array
 * extents 15 to 18 all produce; 16 is the number of table entries.
 */
typedef struct {
    u16 count;
    u8 indices[16];
} IndexList;

extern u16 gSaveSectors[16];

u8 ListSectorsOfSave(u8 group, IndexList *output)
{
    u16 count = 0;
    u16 index;

    for (index = 0; index < 16; index++) {
        if ((gSaveSectors[index] >> 8) == group) {
            output->indices[gSaveSectors[index] & 0xff] = index;
            count++;
        }
    }
    output->count = count;
    return count;
}
