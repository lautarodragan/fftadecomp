/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0812AC08.c
 * Original SHA-256: ec5a32b999e0bd068198ea2081f550f591fb80e14e00a2d42518a5e519b3cf4a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* 0x0812AC08..0x0812AD14: 268 bytes. */
typedef struct {
    u8 unknown_00[4];
    u16 pressed;
} InputState __asm__("gKeys");

typedef struct {
    u8 unknown_00[0x2F6];
    s8 page;
    u8 unknown_2F7[5];
    void *contents;
} PageMenu;

extern InputState gKeys;
extern u8 data_0600A280[];
extern u8 data_06016300[];
extern const u8 data_083A82E4[];
extern const u8 data_083A82DC[];

extern void CancelKeyRepeat(InputState *input);
extern void PlaySound(u32 sound);
extern void *TakeNameEntryTransfer(PageMenu *menu);
extern void CopyKeyboardLetters(void *view, void *contents, void *destination, u8 page);
extern void CopyKeyboardTitle(void *view, void *destination, u8 page);
extern void DrawSprite(const void *image, u32 x, u32 y, u32 a3,
                        u32 a4, u32 a5, u32 a6, u32 a7, u32 a8,
                        u32 a9, u32 a10);

void ChangeNameKeyboard(PageMenu *menu)
{
    if (gKeys.pressed & 0x100) {
        CancelKeyRepeat(&gKeys);
        PlaySound(0x66);
        if (++menu->page > 1)
            menu->page = 0;
        CopyKeyboardLetters(TakeNameEntryTransfer(menu), menu->contents,
                      data_0600A280, (u8)menu->page);
        CopyKeyboardTitle(TakeNameEntryTransfer(menu), data_06016300,
                      (u8)menu->page);
    } else if (gKeys.pressed & 0x200) {
        CancelKeyRepeat(&gKeys);
        PlaySound(0x66);
        if (--menu->page < 0)
            menu->page = 1;
        CopyKeyboardLetters(TakeNameEntryTransfer(menu), menu->contents,
                      data_0600A280, (u8)menu->page);
        CopyKeyboardTitle(TakeNameEntryTransfer(menu), data_06016300,
                      (u8)menu->page);
    }
    DrawSprite(data_083A82E4, 0x18, 3, 0, 0, 0, 0, 0, 0, 0, 0);
    DrawSprite(data_083A82DC, 0x98, 3, 0, 0, 0, 0, 0, 0, 0, 0);
}
