#include "ffta/types.h"

/* Other byte selectors retain both halves, as in the original. */
enum {
    WINDOW_CIRCLE_OMIT_LOWER_HALF = 1,
    WINDOW_CIRCLE_OMIT_UPPER_HALF = 2,
};

#define WINDOW_WIDTH 240
#define WINDOW_HEIGHT 160

#define FIND_WINDOW_LIMITS(center, extent) \
    do { \
        left = (center) - (extent); \
        if ((s16)left < 0) \
            left = 0; \
        right = (center) + (extent) + 1; \
        if ((s16)right > WINDOW_WIDTH) \
            right = WINDOW_WIDTH; \
    } while (0)
#define WRITE_WINDOW_ROW(row_value) \
    { \
        s16 row = (row_value); \
        if ((u16)row < WINDOW_HEIGHT) { \
            (void)scanlines[(s16)row][1]; \
            scanlines[(s16)row][1] = left; \
            (void)scanlines[(s16)row][0]; \
            scanlines[(s16)row][0] = right; \
        } \
    }

void DrawClippedWindowCircle(s16 centerX, s16 centerY, u16 radius,
                             volatile u8 (*scanlines)[2], u8 half_selector)
    __asm__("RemainingBand43_000D9F60");

void DrawClippedWindowCircle(s16 centerX, s16 centerY, u16 radius,
                             volatile u8 (*scanlines)[2], u8 half_selector)
{
    s32 horizontal;
    s32 vertical;
    s32 error;
    u16 left;
    u16 right;

    if (radius == 0)
        return;
    horizontal = radius;
    vertical = 0;
    /* 3 - 2 * radius, worked out in place. */
    error = horizontal * 2;
    error = -error;
    error += 3;
    while (horizontal >= vertical) {
        FIND_WINDOW_LIMITS(centerX, horizontal);
        if (half_selector != WINDOW_CIRCLE_OMIT_LOWER_HALF)
            WRITE_WINDOW_ROW(centerY + vertical);
        if (half_selector != WINDOW_CIRCLE_OMIT_UPPER_HALF)
            WRITE_WINDOW_ROW(centerY - vertical);
        FIND_WINDOW_LIMITS(centerX, vertical);
        if (half_selector != WINDOW_CIRCLE_OMIT_LOWER_HALF)
            WRITE_WINDOW_ROW(centerY + horizontal);
        if (half_selector != WINDOW_CIRCLE_OMIT_UPPER_HALF)
            WRITE_WINDOW_ROW(centerY - horizontal);
        if (error >= 0) {
            horizontal--;
            error -= 4 * horizontal;
        }
        vertical++;
        error += 4 * vertical + 2;
    }
}
