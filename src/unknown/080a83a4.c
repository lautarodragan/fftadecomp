typedef unsigned int u32;
typedef unsigned short u16;
struct CoordinateAdvanceRecord { u32 words[2]; u16 step; u16 offset_x; u16 offset_y; u16 limit; };
struct CoordinatePair { u32 words[2]; };
extern struct CoordinateAdvanceRecord data_0200F898;
extern u32 AdvanceCoordinateRecord(struct CoordinateAdvanceRecord *record);

u32 ConfigureAndAdvanceGlobalCoordinates(const struct CoordinatePair *pair, u32 step, u32 limit, u32 offset_x, u32 offset_y) __asm__("BattleStateDependency_000A83A4");
u32 ConfigureAndAdvanceGlobalCoordinates(const struct CoordinatePair *pair, u32 step, u32 limit, u32 offset_x, u32 offset_y)
{
    if (pair != 0)
        *(struct CoordinatePair *)data_0200F898.words = *pair;
    data_0200F898.offset_x = offset_x;
    data_0200F898.offset_y = offset_y;
    if (step != 0)
        data_0200F898.step = step;
    if (limit != 0)
        data_0200F898.limit = limit;
    return AdvanceCoordinateRecord(&data_0200F898);
}
