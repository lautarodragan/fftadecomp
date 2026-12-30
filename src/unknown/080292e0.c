typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;
struct ActionDrawPoint { s16 x, y; u8 remaining[4]; };
extern const u8 ActionPairAssetA[], ActionPairAssetB[];
extern void DrawActionPair_08001F34(const u8 *, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
void TaskConstructor45_000292E0(u8 *object)
{
    int index = 0;
    const u8 *asset = ActionPairAssetA;
    u32 zero;
    struct ActionDrawPoint *point;
    zero = 0;
    point = (struct ActionDrawPoint *)(object + 128);
    do {
        DrawActionPair_08001F34(asset, point->x + 8, point->y, 0,
            zero, zero, zero, zero, index != 0 ? 16 : index, zero, zero);
        DrawActionPair_08001F34(ActionPairAssetB, point->x, point->y, 0,
            zero, zero, zero, zero, zero, zero, zero);
        ++point;
        ++index;
    } while (index <= 1);
}
