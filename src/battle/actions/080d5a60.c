#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080D5A60.c; SHA256 47dc385a0aa27e84d6dee130ae3a7d660c5dac2e50d97ca1bbed8fc1c74710f0; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x080D5A60, 0x080D5C1E): 446 bytes, 212 instructions, three literal
 * words in three pools.
 */

typedef struct {
    void **object;
    s16 start_x;
    s16 start_y;
    s16 end_x;
    s16 end_y;
    s16 start_offset;
    s16 end_offset;
    u16 sample_count;
    u16 unknown_12;
    const s16 *x;
    const s16 *y;
} Movement;

typedef struct {
    u16 phase;
    u16 unknown_02;
    const Movement *movement;
    const u8 *options;
} Command;

typedef struct {
    s16 index;
    u16 unknown_02;
    void *curve_task;
    Movement movement;
    u8 override;
    u8 curve_magnitude;
    u8 direction;
} Runtime;

typedef void (*BufferCopier)(void *, const void *, u32);
extern BufferCopier data_0836D4BC[];
extern u32 BiosSwi08_08141898(u32 value) __asm__("func_08141898");
extern void *CreateCurveSampleTask(s16 start_x, s16 start_y, s16 end_x, s16 end_y,
                           u16 curve_magnitude, u8 direction, u16 sample_count,
                           const s16 *x, const s16 *y, void *parent) __asm__("func_080E0730");
extern void *PollAndReleaseCurveSampleTask(void *curve_task) __asm__("func_080E07F8");
extern void SetDefinitionResourceCoordinates(void *object, s16 x, s16 y, s16 z) __asm__("func_080107D4");

enum CurveMovementCommandPhase {
    CURVE_MOVEMENT_INITIALIZE = 0,
    CURVE_MOVEMENT_IDLE = 1,
    CURVE_MOVEMENT_BUILD_SAMPLES = 0x100,
    CURVE_MOVEMENT_WAIT_SAMPLES = 0x101,
    CURVE_MOVEMENT_PAUSE_BEFORE_POINTS = 0x102,
    CURVE_MOVEMENT_APPLY_POINT = 0x103,
    CURVE_MOVEMENT_POINTS_COMPLETE = 0x104,
};

u32 StepObjectCurveMovementCommand(void *task, Command *command,
                                   Runtime *runtime) __asm__("func_080D5A60");
u32 StepObjectCurveMovementCommand(void *task, Command *command, Runtime *runtime)
{
    switch (command->phase) {
    case CURVE_MOVEMENT_INITIALIZE:
        {
            const Movement *movement = command->movement;
            const u8 *options = command->options;

            data_0836D4BC[0](&runtime->movement, movement,
                             sizeof(runtime->movement));
            if (options != 0) {
                runtime->direction = options[1];
                runtime->curve_magnitude = options[0];
                runtime->override = 1;
            }
        }
        break;
    case CURVE_MOVEMENT_IDLE:
        break;
    case CURVE_MOVEMENT_BUILD_SAMPLES:
        {
            s16 start_x = runtime->movement.start_x;
            s16 start_y = runtime->movement.start_y;
            s16 end_x = runtime->movement.end_x;
            s16 end_y = runtime->movement.end_y;
            s32 distance;
            s16 curve_magnitude;
            u8 direction;

            start_y += runtime->movement.start_offset;
            end_y += runtime->movement.end_offset;
            distance = (u16)BiosSwi08_08141898(((end_x - start_x) * (end_x - start_x) +
                                            (end_y - start_y) * (end_y - start_y)) << 8) >> 4;
            if (distance > 80)
                curve_magnitude = 24;
            else
                curve_magnitude = 104 - distance;
            if (curve_magnitude > 48)
                curve_magnitude = 48;
            direction = 0;
            if (start_x == end_x) {
                if (start_y < end_y)
                    direction = 1;
            } else {
                if (start_x > end_x)
                    direction = 1;
            }
            if (runtime->override) {
                direction = runtime->direction;
                curve_magnitude = runtime->curve_magnitude;
            }
            runtime->curve_task = CreateCurveSampleTask(start_x, start_y, end_x, end_y,
                                               curve_magnitude, direction,
                                               runtime->movement.sample_count,
                                               runtime->movement.x,
                                               runtime->movement.y, task);
            command->phase++;
        }
        break;
    case CURVE_MOVEMENT_WAIT_SAMPLES:
        runtime->curve_task = PollAndReleaseCurveSampleTask(runtime->curve_task);
        if (runtime->curve_task == 0)
            command->phase++;
        break;
    case CURVE_MOVEMENT_PAUSE_BEFORE_POINTS:
        break;
    case CURVE_MOVEMENT_APPLY_POINT:
        SetDefinitionResourceCoordinates(*runtime->movement.object,
                      runtime->movement.x[runtime->index],
                      runtime->movement.y[runtime->index], 0);
        runtime->index++;
        if (runtime->index >= runtime->movement.sample_count)
            command->phase++;
        break;
    case CURVE_MOVEMENT_POINTS_COMPLETE:
        break;
    }
    return 0;
}
