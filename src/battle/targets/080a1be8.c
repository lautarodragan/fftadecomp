typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
enum DirectionChoiceInput {
    DIRECTION_CHOICE_CONFIRM = 1,
    DIRECTION_CHOICE_CANCEL = 2,
    DIRECTION_CHOICE_RIGHT = 0x10,
    DIRECTION_CHOICE_LEFT = 0x20,
    DIRECTION_CHOICE_UP = 0x40,
    DIRECTION_CHOICE_DOWN = 0x80
};
enum DirectionChoiceResult {
    DIRECTION_CHOICE_PENDING = -1,
    DIRECTION_CHOICE_CANCELLED = -2
};

typedef struct DirectionNode { u8 unknown_0[84]; u32 effect_target; } DirectionNode;
typedef struct DirectionChoice {
    DirectionNode *node;
    u8 direction, initial_direction, animation_offset, countdown, animation_step;
    u8 unknown_9;
    s16 x, height, y;
    u8 draw_enabled, unknown_17[3];
} DirectionChoice;
typedef char DirectionChoiceSize[(sizeof(DirectionChoice)==20)?1:-1];
typedef char DirectionChoiceCoordinates[((u32)&((DirectionChoice *)0)->x==10)?1:-1];
typedef char DirectionChoiceDraw[((u32)&((DirectionChoice *)0)->draw_enabled==16)?1:-1];
typedef char DirectionNodeTarget[((u32)&((DirectionNode *)0)->effect_target==84)?1:-1];
typedef void (*DirectionEffect)(u32 object, u32 enabled);
extern DirectionEffect DirectionEffectSlot;
extern const void *const DirectionIndicatorLists[];
extern void ProjectDirectionCoordinates(s32 x,s32 height,s32 y,s16 *screen_x,s16 *screen_y);
extern void DrawDirectionIndicator(const void *list,s32 x,s32 y,u32 attributes,u32 attribute_12,u32 attribute_13,u32 mirror_x,u32 mirror_y,s32 tile_offset,u32 priority,u32 palette);
extern void ApplyDirectionToNode(DirectionNode *node,u32 code,s32 direction,u32 value);
extern void PlayDirectionSound(u32 sound);

s32 StepBattleDirectionChoice(
    DirectionChoice *choice, u32 input) __asm__("CoreFrontier_000A1BE8");
s32 StepBattleDirectionChoice(
    DirectionChoice *choice, u32 input)
{
    u16 pressed = input;
    s16 screen_x, screen_y;
    s32 next_direction, old_direction;
    u32 first_mask;
    int index;

    ProjectDirectionCoordinates(choice->x, choice->height, choice->y, &screen_x, &screen_y);
    screen_x -= 4;
    screen_y -= 8;
    if (choice->draw_enabled != 0) {
        for (index = 0; index < 4; ++index) {
            DrawDirectionIndicator(DirectionIndicatorLists[index], screen_x, screen_y, 0,
                0, 0, 0, 0, index == (s8)choice->direction ? (s8)choice->animation_offset : 0, 0, 0);
        }
    }
    next_direction = (s8)choice->direction;
    first_mask = pressed & DIRECTION_CHOICE_DOWN;
    old_direction = next_direction;
    if (first_mask) next_direction = 0;
    if (pressed & DIRECTION_CHOICE_LEFT) next_direction = 1;
    if (pressed & DIRECTION_CHOICE_UP) next_direction = 2;
    if (pressed & DIRECTION_CHOICE_RIGHT) next_direction = 3;
    /* Confirmation precedes both cancellation and a pending direction write.
     * The final direction load is after the observable helper calls. */
    if (pressed & DIRECTION_CHOICE_CONFIRM) {
        PlayDirectionSound(100);
        DirectionEffectSlot(choice->node->effect_target, 0);
        return (s8)choice->direction;
    }
    if (pressed & DIRECTION_CHOICE_CANCEL) {
        if (choice->node != 0) {
            ApplyDirectionToNode(choice->node, 0, (s8)choice->initial_direction, 0);
            choice->direction = choice->initial_direction;
        }
        PlayDirectionSound(104);
        DirectionEffectSlot(choice->node->effect_target, 0);
        return DIRECTION_CHOICE_CANCELLED;
    }
    if (next_direction != old_direction) {
        PlayDirectionSound(109);
        choice->direction = next_direction;
        if (choice->node != 0)
            ApplyDirectionToNode(choice->node, 0, (s8)choice->direction, 0);
    }
    choice->countdown--;
    if ((s8)choice->countdown < 0) {
        choice->animation_offset += choice->animation_step;
        if ((s8)choice->animation_step > 0) {
            if ((s8)choice->animation_offset > 3) {
                choice->animation_offset = 2;
                choice->animation_step = -1;
            }
        } else if ((s8)choice->animation_offset < 0) {
            choice->animation_offset = 0;
            choice->animation_step = 1;
        }
        choice->countdown = 4;
    }
    return DIRECTION_CHOICE_PENDING;
}
