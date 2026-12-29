/* Complete [0x080A84E8, 0x080A86BA): 466 bytes.  Builds a motion from a
 * starting cell towards the target unit's cell: the walk stops at the last
 * cell within `range` (Manhattan distance) on a Bresenham line, and both
 * cell heights come from func_08099C1C.
 *
 * func_080A0BB8 is called with full-width integers: only the end X/Y
 * coordinates are narrowed to s16 at the call (the original sign-narrows
 * those two and passes the start coordinates and the limit unchanged).  A
 * prototype with s16 parameters narrows every argument and changes the
 * register allocation of the whole function. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

typedef struct {
    u8 unknown000[246];
    u8 x;
    u8 y;
} Unit080A84E8;

typedef struct {
    Unit080A84E8 *unit;
} Actor080A84E8;

typedef struct {
    Actor080A84E8 *source;
    Actor080A84E8 *target;
    u32 progress;
    u32 phase;
    u8 unknown10[58];
    u16 timer;
    u16 delay;
    u8 unknown4E[306];
} Motion080A84E8;

typedef char Motion080A84E8HasOriginalSize[sizeof(Motion080A84E8) == 384 ? 1 : -1];

extern int func_08099C1C(Actor080A84E8 *actor, s8 x, s8 y);
extern void func_080A0BB8(Motion080A84E8 *motion, int start_x, int start_z,
    int start_y, int end_x, int end_z, int end_y, int limit, int speed,
    void *callback, int reversed);

static inline void FindRangeEndpoint(int origin_x, int origin_y, int target_x,
    int target_y, int range, int *last_x, int *last_y)
{
    int dx = target_x - origin_x;
    int dy = target_y - origin_y;
    int abs_x = dx < 0 ? -dx : dx;
    int abs_y = dy < 0 ? -dy : dy;
    int major, minor, error;
    int step_x, step_y;
    int x, y;

    if (abs_x >= abs_y) {
        major = abs_x;
        minor = abs_y;
    } else {
        major = abs_y;
        minor = abs_x;
    }
    error = major >> 1;
    step_y = 0;
    step_x = 0;
    if (dx)
        step_x = dx / (dx < 0 ? -dx : dx);
    if (dy)
        step_y = dy / (dy < 0 ? -dy : dy);
    x = origin_x;
    y = origin_y;
    *last_x = x;
    *last_y = y;
    for (;;) {
        int distance_x = x - origin_x;
        int distance_y;

        if (distance_x < 0)
            distance_x = -distance_x;
        distance_y = y - origin_y;
        if (distance_y < 0)
            distance_y = -distance_y;
        if (distance_x + distance_y > range)
            break;
        *last_x = x;
        *last_y = y;
        if (target_x == x && target_y == y)
            break;
        if (abs_x >= abs_y) {
            x += step_x;
            error -= minor;
            if (error < 0) {
                error += major;
                y += step_y;
            }
        } else {
            y += step_y;
            error -= minor;
            if (error < 0) {
                error += major;
                x += step_x;
            }
        }
    }
}

void CoreRegion30_000A84E8(Motion080A84E8 *motion, Actor080A84E8 *source,
    Actor080A84E8 *target, u8 start_x, u8 start_y, u8 range, void *callback)
{
    int last_x, last_y;
    int start_z, end_z;

    FindRangeEndpoint((s8)start_x, (s8)start_y, target->unit->x,
        target->unit->y, (s8)range, &last_x, &last_y);
    start_z = (s16)(func_08099C1C(source, (s8)start_x, (s8)start_y) << 4);
    end_z = (s16)(func_08099C1C(target, (s8)last_x, (s8)last_y) << 4);
    func_080A0BB8(motion, (s8)start_x * 32 + 16, start_z,
        (s8)start_y * 32 + 16, (s16)(last_x * 32 + 16), end_z,
        (s16)(last_y * 32 + 16), (s8)range * 32, 1024, callback, 0);
    motion->source = source;
    motion->target = target;
    motion->timer = 0;
    motion->delay = 0;
    motion->progress = 0;
    motion->phase = 0;
}
