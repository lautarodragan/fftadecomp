/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0802EC24.c
 * Original SHA-256: 7974092f8209534416bde0807c3d5351322d04399daf15b9a6cf01797d0ae6ca
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct TransferRecord TransferRecord;
typedef void (*BufferCopier)(void *destination, const void *source, u32 size);
typedef void (*BufferInitializer)(void *destination, u32 size);

typedef struct {
    u8 unknown_000[2];
    u16 base;
    u8 unknown_004[3];
    u8 rows;
    u8 unknown_008[0x460];
    u16 x;
    u16 y;
} Panel0802EC24;

extern u8 IwramBytesView[] __asm__("Import_0802EC24_Bytes03003B80");
extern u8 data_02005D30[2][0x300];
extern Panel0802EC24 *gLawWindow;
extern BufferCopier data_0836D4BC[];
extern BufferInitializer g_callbacks_0836D4B8[];
extern const u8 *func_080CB4E0(u32 identifier);
extern void func_08015110(void *context, void *destination, const u8 *text,
                          u32 mode, u32 reset);
extern void ArrangeAddedLawNameTiles(u8 *destination, const u8 *source);
extern TransferRecord *NextLawWindowTransfer(void);
extern void func_08000ADC(TransferRecord *entry, const void *source,
                          void *destination, u16 words);
extern const u8 *func_080CBABC(u32 index);

/* Complete [0x0802EC24, 0x0802ECEC): 200 bytes.
 */
void LoadAddedLawName(u8 identifier)
{
    u8 *text = data_02005D30[0];
    u8 *tiles = data_02005D30[1];
    Panel0802EC24 *panel;

    g_callbacks_0836D4B8[0](text, 0x300);
    func_08015110((u8 *)gLawWindow + 0x10, text,
                  func_080CB4E0(identifier), 0, 1);
    ArrangeAddedLawNameTiles(tiles, text);
    func_08000ADC(NextLawWindowTransfer(), tiles, (void *)0x06015C80, 0xC0);
    data_0836D4BC[0]((void *)IwramBytesView, func_080CBABC(0x15), 0x20);

    panel = gLawWindow;
    panel->x = 0xFF98;
    if (panel->rows == 0)
        panel->y = (panel->base + 2) * 8;
    else
        panel->y = ((panel->rows + 1) * 2 + panel->base) * 8;
}
