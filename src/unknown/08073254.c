#include "ffta/unsigned_types.h"

struct EquipmentMenuOwner {
    u8 unknown_000[0x95c];
    u8 unknown_95c[20];
    u8 flag_0 : 1;
    u8 moving : 1;
    u8 flags_2 : 6;
    u8 unknown_971[7];
    u16 x;
    u16 y;
    u16 step_x;
    u16 step_y;
    u16 target_x;
    u16 target_y;
    u8 frames_x;
    u8 frames_y;
    u8 unknown_986[6];
    u8 frames_scroll;
    u8 unknown_98d[3];
    u16 target_scroll;
    u16 step_scroll;
    u16 scroll;
    u8 unknown_996[2];
    u16 published_scroll;
};
extern struct EquipmentMenuOwner *gEquipmentMenuOwner;

#define ADVANCE_TRANSITION(frames, position, step, target) do {          \
    if (gEquipmentMenuOwner->frames != 0) {                              \
        gEquipmentMenuOwner->frames--;                                   \
        if (gEquipmentMenuOwner->frames != 0)                            \
            gEquipmentMenuOwner->position += gEquipmentMenuOwner->step;  \
        else                                                             \
            gEquipmentMenuOwner->position = gEquipmentMenuOwner->target; \
    }                                                                    \
} while (0)

void AdvanceEquipmentPreviewTransitions(void) __asm__("CoreScene34_00073254");
void AdvanceEquipmentPreviewTransitions(void)
{
    ADVANCE_TRANSITION(frames_x, x, step_x, target_x);
    ADVANCE_TRANSITION(frames_y, y, step_y, target_y);
    ADVANCE_TRANSITION(frames_scroll, scroll, step_scroll, target_scroll);
    gEquipmentMenuOwner->published_scroll = gEquipmentMenuOwner->scroll;
    if (gEquipmentMenuOwner->frames_scroll == 0 && gEquipmentMenuOwner->frames_y == 0) {
        if (gEquipmentMenuOwner->frames_x == 0)
            gEquipmentMenuOwner->moving = 0;
    }
}
