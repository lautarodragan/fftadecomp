typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

extern u32 object_id(void *);

void RemainingBand43_000DC224(void *object, s16 x, s16 y, s16 *out_x, s16 *out_y)
{
    if (out_x)
        *out_x = 16 - x;
    if (out_y) {
        *out_y = 48 - y;
        if ((u16)object_id(object) == 81)
            *out_y -= 4;
    }
}
