/* 0x0802E160 DrawLawWindowText */
#include "ffta/unsigned_types.h"
struct DmaRequest;
extern u8 *gLawWindow;
extern u8 WorkTiles[];
struct PairBank { u8 prefix[0x3c34]; u8 law_bytes[0]; };
extern struct PairBank PairBank;
struct Definition { u8 primary; u8 recommended; u8 unknown[14]; };
extern const struct Definition gLaws[];
extern const u8 *FallbackText;
extern u32 TransferBank[];
extern void (*ClearBytesCell)(void *, u32);
extern const u8 *LookupPairLabel(u16);
extern u32 RenderPairLabel(void *, const void *, const u8 *, u32, u32);
extern void BuildPairTileRow(void *, u8, u8, u8, u8, u8, u16, u8);
extern struct DmaRequest *NextLawWindowTransfer(void);
extern void QueuePairTiles(struct DmaRequest *, u32, u32, u16);
extern void StartLawWindowOpening(void);


/* Each pair has two separately rendered labels. Helpers may replace the live
 * context/count; only the selected primary ID survives those calls. */
static inline void DrawPairLabel(u8 *destination, u32 label_id)
{
    if (label_id != 0)
        RenderPairLabel(gLawWindow + 16, destination, LookupPairLabel(label_id), 0, 1);
    else
        RenderPairLabel(gLawWindow + 16, destination, FallbackText, 0, 1);
}

void DrawLawWindowText(void)
{
    int row;

    for (row = 0; row < gLawWindow[8]; row++) {
        u8 *destination = WorkTiles + 704 * row;
        u32 label_id;

        ClearBytesCell(destination, 704);
        label_id = PairBank.law_bytes[2 * row];
        DrawPairLabel(destination, label_id);
        BuildPairTileRow(gLawWindow + 0x49c + 104 * row,
                         0, 0, 11, 1, 26, 22 * row + 270, 7);
        destination = WorkTiles + 704 * (row + gLawWindow[8]);
        ClearBytesCell(destination, 704);
        label_id = (gLaws + label_id)->recommended;
        DrawPairLabel(destination, label_id);
        BuildPairTileRow((u8 *)(104 * row + (u32)gLawWindow) + 0x4b4,
                         0, 0, 11, 1, 26, 22 * (row + gLawWindow[8]) + 270, 8);
    }
    QueuePairTiles(NextLawWindowTransfer(), (u32)WorkTiles, TransferBank[4] + 8640,
                   gLawWindow[8] * 352);
    gLawWindow[14] = 0;
    StartLawWindowOpening();
}
