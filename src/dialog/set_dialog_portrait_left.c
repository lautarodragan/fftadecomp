/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080131A4.c
 * Original SHA-256: 7b966ec985ee460f0a600020a77325e183c7ddfefdb12403537ffabbc219c43c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0xB];
    u8 flags_0B;
    u16 flags_0C;
    u8 unknown_0E[0x1D];
    u8 flags_2B;
    u32 selection;
    u32 value;
    u8 unknown_34[6];
    u16 flags_3A;
    u8 unknown_3C[0x718];
    void *resource;
} State080131A4;

extern State080131A4 *gDialog;
extern void *func_080CB968(u8 key);

/* Target [080131A4, 08013210).
 */
void SetDialogPortraitLeft(u8 key, u8 selection)
{
    u32 value = 0x4800;

    gDialog->flags_3A &= 0xFF7F;
    gDialog->selection = (key << 8) | selection;
    gDialog->value = value;
    gDialog->resource = func_080CB968(key);
    gDialog->flags_2B &= 0xFD;
    gDialog->flags_2B |= 1;
    gDialog->flags_0C &= 0xFFEF;
    gDialog->flags_0B &= 0xFD;
}
