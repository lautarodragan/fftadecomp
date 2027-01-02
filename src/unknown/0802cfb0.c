typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
struct UnitTaskRows { u8 unknown0[6]; s16 row; };
struct LayerTileBindings { u8 unknown0[20]; u8 *tiles; };
struct TaskVisualRecord;
extern struct LayerTileBindings gBackground2;
extern struct LayerTileBindings gBackground3;
extern struct TaskVisualRecord *TakeUnitTaskRingRecord(void);
extern void QueueDmaCopyRows16(struct TaskVisualRecord *, const void *, void *,
                               u32, u32, u32, u32);

/* Exact source offsets identify buffers; the call dimensions do not prove their capacity. */
void RestorePrimaryTaskLayerRows(struct UnitTaskRows *payload)
{
    QueueDmaCopyRows16(TakeUnitTaskRingRecord(), (u8 *)payload + 1064,
                       gBackground3.tiles + payload->row * 64, 17, 6, 34, 64);
    QueueDmaCopyRows16(TakeUnitTaskRingRecord(), (u8 *)payload + 808,
                       gBackground2.tiles + payload->row * 64, 17, 7, 34, 64);
}
