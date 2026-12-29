/* Unmatched pure-C candidate for [0x080A12FC, 0x080A15FE), 770 bytes
 * (near-miss lane, 2026-12-29; replaces the register-pinned worker
 * candidate, git show 45fa58de:undone/080A12FC.c).  Starts a range-limited
 * motion like its matched sibling 0x080A84E8 (src/unknown/080a84e8.c, 70%
 * of the opcode skeleton, whose FindRangeEndpoint walk is reused here),
 * then asks func_080A0DEC for up to two candidates and picks one.
 *
 * Same size; the only differences are the order of five spill slots
 * (sp+108..124): the original numbers (s16)speed's and (s8)range's shifted
 * values first and (s8)start_y's last, this source puts &candidate_count
 * and the results base first.  All five are inserted before the walk loop
 * by GCSE's PRE, which creates their pseudos in expression-hash order; the
 * hash mixes operand register numbers and is taken modulo n_insns / 2, so
 * the order follows the function's insn count at GCSE time rather than any
 * one statement.  Declaration order, cursor/while forms of the candidate
 * loop and an inline motion helper did not change it.  `target == found[i]`
 * (operand order) and the else-if order of the selection came from a
 * bounded permuter run and the block layout. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct {
    u8 unknown000[246];
    u8 x;
    u8 y;
} Unit080A12FC;

typedef struct {
    Unit080A12FC *unit;
} Actor080A12FC;

typedef struct {
    u8 unknown00[72];
    s16 candidate_count;
    u8 unknown4A[2];
    u16 candidate_phase;
} Motion080A12FC;

extern int func_08099C1C(Actor080A12FC *actor, s8 x, s8 y);
extern void func_080A0BB8(Motion080A12FC *motion, int start_x, int start_z,
    int start_y, int end_x, int end_z, int end_y, int limit, int speed,
    void *callback, int reversed);
extern u32 func_080A0DEC(Motion080A12FC *motion, Actor080A12FC *source, s32 index,
    u32 scale, Actor080A12FC **found, u32 filter, int reversed);
extern u8 func_080C8240(Unit080A12FC *unit);
extern u16 func_08002804(void);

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

u32 CoreClosure31_000A12FC(Motion080A12FC *motion, Actor080A12FC *source,
    Actor080A12FC *target, u8 start_x, u8 start_y, u8 range, s32 speed,
    Actor080A12FC **found_out, u32 *result_out, u32 filter, void *callback,
    int reversed)
{
    int last_x, last_y;
    int start_z, end_z;
    Actor080A12FC *found[2];
    u32 results[2];
    s32 i;
    u32 selection = 0;

    *found_out = 0;
    FindRangeEndpoint((s8)start_x, (s8)start_y, target->unit->x,
        target->unit->y, (s8)range, &last_x, &last_y);
    start_z = (s16)(func_08099C1C(source, (s8)start_x, (s8)start_y) << 4);
    end_z = (s16)(func_08099C1C(target, (s8)last_x, (s8)last_y) << 4);
    func_080A0BB8(motion, (s8)start_x * 32 + 16, start_z,
        (s8)start_y * 32 + 16, (s16)(last_x * 32 + 16), end_z,
        (s16)(last_y * 32 + 16), (s8)range * 32, (s16)speed, callback, reversed);

    found[0] = 0;
    found[1] = 0;
    for (i = 0; i < motion->candidate_count; i++) {
        motion->candidate_phase = 0;
        results[i] = func_080A0DEC(motion, source, i, 0x10000, &found[i],
            filter, reversed);
    }
    if (motion->candidate_count > 0) {
        if (found[0] != 0 && found[1] == 0) {
            if (func_080C8240(target->unit) != func_080C8240(found[0]->unit)
                && motion->candidate_count > 1)
                selection = 1;
        } else if (found[0] == 0) {
            if (found[1] != 0) {
            if (func_080C8240(target->unit) == func_080C8240(found[1]->unit))
                selection = 1;
            }
        } else if (found[0] != found[1]) {
            if (target == found[0])
                selection = 0;
            else if (target == found[1])
                selection = 1;
            else if (func_080C8240(target->unit) == func_080C8240(found[0]->unit))
                selection = 0;
            else if (func_080C8240(target->unit) == func_080C8240(found[1]->unit))
                selection = 1;
            else
                selection = (s16)func_08002804() % 2;
        }
    }
    *result_out = results[selection];
    *found_out = found[selection];
    return selection;
}
