typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

struct WindowTask;

struct ScanlineRamp {
    volatile u16 value;
    u16 ticksRemaining;
    u16 error;
    u16 direction;
    u16 period;
    u16 distance;
};

extern void DrawBaseWindow(struct WindowTask *, s32, s32, u32, u32);
extern volatile u8 *GetWindowScanlines(struct WindowTask *);
extern void ResetScanlineRamp(struct ScanlineRamp *, s32, s32, s32);
extern void AdvanceScanlineRamp(struct ScanlineRamp *);

/* The preliminary byte read and each H0 sample are separate observations. */
#define EXPAND_EDGE(pair, lane)                                         \
    do {                                                                \
        u32 edge = (pair)[lane];                  \
        u32 delta;                                \
        u32 sum;                                                         \
        delta = ramp.value;                                              \
        __asm__("" : "+l"(delta));                                      \
        edge += delta;                                                   \
        __asm__("" : "+l"(edge));                                       \
        sum = (u16)edge;                                                 \
        if ((s16)sum > 240)                                             \
            sum = 240;                                                  \
        (void)(pair)[lane];                                             \
        (pair)[lane] = (u8)sum;                                          \
    } while (0)

#define CONTRACT_EDGE(pair, lane)                                       \
    do {                                                                \
        u32 edge = (pair)[lane];                                        \
        u32 delta = ramp.value;                                         \
        u32 difference = (u16)(edge - delta);                           \
        if ((s16)difference < 0)                                        \
            difference = 0;                                             \
        (void)(pair)[lane];                                             \
        (pair)[lane] = (u8)difference;                                   \
    } while (0)

void DistortWindowScanlinePairs(struct WindowTask *task, u32 rawX, u32 rawY,
                               u32 rawWidth, u32 rawRows, u32 rawDelta)
    __asm__("RemainingBand43_0011435C");
void DistortWindowScanlinePairs(struct WindowTask *task, u32 rawX, u32 rawY,
                               u32 rawWidth, u32 rawRows, u32 rawDelta)
{
    u32 width = (u16)rawWidth;
    u32 rows = (u16)rawRows;
    u32 initialDelta = (u16)rawDelta;
    s32 centerX;
    s32 centerY;
    struct ScanlineRamp ramp;
    volatile u8 *buffer;
    volatile u8 * volatile savedBuffer;
    u32 initialPackedRow;
    u32 packedRow;
    u32 row;

    centerX = (s16)rawX;
    centerY = (s16)rawY;
    DrawBaseWindow(task, centerX, centerY, width, rows);
    ResetScanlineRamp(&ramp, (s16)initialDelta, 0, (s16)rows);
    buffer = GetWindowScanlines(task);

    initialPackedRow = (rows - 1u) << 16;
    row = initialPackedRow >> 16;
    if ((s32)initialPackedRow < 0)
        return;

    do {
        u32 shiftedIndex;
        u32 loopPackedRow;
        u32 decrement;
        u32 nextPackedRow;
        s32 above, below;
        struct ScanlineRamp *stepRamp;

        stepRamp = &ramp;
        __asm__("" : "+l"(stepRamp));
        savedBuffer = buffer;
        AdvanceScanlineRamp(stepRamp);
        shiftedIndex = row << 16;
        above = centerY - ((s32)shiftedIndex >> 16);
        loopPackedRow = shiftedIndex;
        buffer = savedBuffer;
        if (above >= 0) {
            volatile u8 *pair = (volatile u8 *)(((u32)above << 1) + (u32)buffer);
            EXPAND_EDGE(pair, 1);
            EXPAND_EDGE(pair, 0);
        }
        below = centerY + ((s32)loopPackedRow >> 16);
        if (below <= 159) {
            volatile u8 *pair = (volatile u8 *)(((u32)below << 1) + (u32)buffer);
            CONTRACT_EDGE(pair, 1);
            CONTRACT_EDGE(pair, 0);
        }
        decrement = 0xffff0000u;
        nextPackedRow = loopPackedRow + decrement;
        packedRow = nextPackedRow;
        row = packedRow >> 16;
    } while ((s32)packedRow >= 0);
}
