typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

struct WindowTask;

struct ScanlineRamp {
    u16 value;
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
        edge += delta;                                                   \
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

void DistortWindowScanlinePairs(struct WindowTask *task, s16 x, s16 y,
                               u16 width, u16 rows, u16 delta)
    __asm__("RemainingBand43_0011435C");
void DistortWindowScanlinePairs(struct WindowTask *task, s16 x, s16 y,
                               u16 width, u16 rows, u16 delta)
{
    struct ScanlineRamp ramp;
    volatile u8 *buffer;
    s16 row;

    DrawBaseWindow(task, x, y, width, rows);
    ResetScanlineRamp(&ramp, (s16)delta, 0, (s16)rows);
    buffer = GetWindowScanlines(task);
    for (row = rows - 1; row >= 0; row--) {
        AdvanceScanlineRamp(&ramp);
        if (y - row >= 0) {
            volatile u8 *pair = (volatile u8 *)(2 * (y - row) + (u32)buffer);

            EXPAND_EDGE(pair, 1);
            EXPAND_EDGE(pair, 0);
        }
        if (y + row <= 159) {
            volatile u8 *pair = (volatile u8 *)(2 * (y + row) + (u32)buffer);

            CONTRACT_EDGE(pair, 1);
            CONTRACT_EDGE(pair, 0);
        }
    }
}
