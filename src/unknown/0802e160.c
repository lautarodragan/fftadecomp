#include "ffta/unsigned_types.h"
struct DmaRequest;
extern u8 *PairContext;
extern u8 WorkTiles[];
struct PairBank { u8 prefix[0x3c34]; u8 pair_bytes[0]; };
extern struct PairBank PairBank;
struct Definition { u8 primary; u8 secondary; u8 unknown[14]; };
extern const struct Definition Definitions[];
extern const u8 *FallbackText;
extern u32 TransferBank[];
extern void (*ClearBytesCell)(void *, u32);
extern const u8 *LookupPairLabel(u16);
extern u32 RenderPairLabel(void *, const void *, const u8 *, u32, u32);
extern void BuildPairTileRow(void *, u8, u8, u8, u8, u8, u16, u8);
extern struct DmaRequest *TakePairRequest(void);
extern void QueuePairTiles(struct DmaRequest *, u32, u32, u16);
extern void InitializePairMarker(void);


/* Each pair has two separately rendered labels. Helpers may replace the live
 * context/count; only the selected primary ID survives those calls. */
static inline void DrawPairLabel(u8 *destination, u32 label_id)
{
    if (label_id != 0)
        RenderPairLabel(PairContext + 16, destination, LookupPairLabel(label_id), 0, 1);
    else
        RenderPairLabel(PairContext + 16, destination, FallbackText, 0, 1);
}

void CoreFrontier_0002E160(void)
{
    int row;

    for (row = 0; row < PairContext[8]; row++) {
        u8 *destination = WorkTiles + 704 * row;
        u32 label_id;

        ClearBytesCell(destination, 704);
        label_id = PairBank.pair_bytes[2 * row];
        DrawPairLabel(destination, label_id);
        BuildPairTileRow(PairContext + 0x49c + 104 * row,
                         0, 0, 11, 1, 26, 22 * row + 270, 7);
        destination = WorkTiles + 704 * (row + PairContext[8]);
        ClearBytesCell(destination, 704);
        label_id = (Definitions + label_id)->secondary;
        DrawPairLabel(destination, label_id);
        BuildPairTileRow((u8 *)(104 * row + (u32)PairContext) + 0x4b4,
                         0, 0, 11, 1, 26, 22 * (row + PairContext[8]) + 270, 8);
    }
    QueuePairTiles(TakePairRequest(), (u32)WorkTiles, TransferBank[4] + 8640,
                   PairContext[8] * 352);
    PairContext[14] = 0;
    InitializePairMarker();
}
