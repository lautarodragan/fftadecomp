typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

struct PositionRecord {
    u8 unknown_00[10];
    s8 x;
    s8 y;
};
extern struct PositionRecord *GetRecordPointer(void *);
extern u32 QueryPositionBoundary(u8 x, u8 y);

static inline void ReadRecordPosition(void *handle, s16 *x, s16 *y)
{
    struct PositionRecord *record = GetRecordPointer(handle);

    *x = record->x;
    *y = record->y;
}

u32 QueryRecordPositionBoundary(void *handle) __asm__("RemainingBand43_000D8CD4");
u32 QueryRecordPositionBoundary(void *handle)
{
    s16 x, y;

    ReadRecordPosition(handle, &x, &y);
    return (u8)QueryPositionBoundary(x, y);
}
