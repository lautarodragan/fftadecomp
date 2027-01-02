/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08135CFC.c
 * Original SHA-256: d732ed0fbe2ef4a905aae008581843250717f2d3e6359851d6d867fa69f03e46
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
/* Target (60 bytes).
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_0000[0x2FC2];
    unsigned mode : 2;
} State08135CFC;

extern State08135CFC g_state_02000000;
extern void func_08135D38(void);
extern void StopAllPaletteEffects(void);
extern void func_08135F40(void);

void func_08135CFC(u8 mode)
{
    if (mode != g_state_02000000.mode) {
        g_state_02000000.mode = mode;
        func_08135D38();
        StopAllPaletteEffects();
        func_08135F40();
    }
}
