#include "ffta/unsigned_types.h"
struct InputSnapshot { u16 held, pressed, repeated; };
struct Dialog { u8 state, flags; };
struct MissionMenu { u8 unknown_00[92]; struct Dialog *dialog; };
struct MissionChoice { u8 unknown_00[16]; u8 selected, count; };
extern struct InputSnapshot KeyState;
extern struct MissionMenu MissionMenu;
extern struct MissionChoice MissionChoice;
extern void RequestDefinitionRoute(int, int);
extern void RequestFixedDefinition(u32);
extern void ResetDialogTextState(void);
extern void RenderDialogRecord(u32, u32);
u32 HandleMissionChoiceInput(void) __asm__("CoreFrontier_00023DBC");
/* Every branch has its own return: the compiler then keeps the two equal
 * dialog updates apart. */
u32 HandleMissionChoiceInput(void)
{
    u32 changed=0;
    u16 pressed=KeyState.pressed;
    struct Dialog *dialog=MissionMenu.dialog;

    if (pressed&2) {
        RequestDefinitionRoute(1,105);
        ResetDialogTextState();
        dialog->state=0;
        dialog->flags|=1;
        return 1;
    } else if (pressed&1) {
        RequestFixedDefinition(100);
        ResetDialogTextState();
        dialog->state=0;
        dialog->flags|=1;
        return 1;
    } else {
        if (pressed&16) {
            if (MissionChoice.count==1) return 0;
            changed=1;
            if (MissionChoice.selected<MissionChoice.count-1)
                MissionChoice.selected++;
            else
                MissionChoice.selected=0;
        } else if (pressed&32) {
            if (MissionChoice.count==1) return 0;
            changed=1;
            if (MissionChoice.selected!=0)
                MissionChoice.selected--;
            else
                MissionChoice.selected=MissionChoice.count-1;
        }
        if (changed) {
            RequestFixedDefinition(109);
            ResetDialogTextState();
            RenderDialogRecord(9,MissionChoice.selected);
            return 1;
        }
    }
    return 0;
}
