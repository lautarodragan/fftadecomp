typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
struct UnitTaskRows { u8 unknown0[6]; s16 row; };
struct LayerTileBindings { u8 unknown0[20]; u8 *tiles; };
extern struct LayerTileBindings gBackground2;
extern struct LayerTileBindings gBackground3;
extern void ClearTilemapRectangle(void *, u32, u32, u32, u32);

/* The first fill can change the live row or bindings used by the second fill. */
void ClearPrimaryTaskLayerRows(struct UnitTaskRows *payload)
{
    ClearTilemapRectangle(gBackground2.tiles + payload->row * 64, 17, 7, 0, 32);
    ClearTilemapRectangle(gBackground3.tiles + payload->row * 64, 17, 6, 0, 32);
}
