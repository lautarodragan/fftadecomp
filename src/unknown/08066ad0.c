#define Z

#include "ffta/unsigned_types.h"
struct InputSnapshot { u16 held, pressed, repeated; };
struct ChoiceState { void *owner; u16 flags, current; u8 mode, continuation; u16 choice; };
struct ChoiceView { u8 prefix[16]; u8 selected, count; };
extern struct InputSnapshot KeyState;
extern struct ChoiceView ChoiceView;
extern void RequestDefinitionRoute(int, int);
extern void RequestFixedDefinition(u32);
extern void ResetDialogTextState(void);
extern void RenderDialogRecord(u32, u32);

u32 ProcessChoiceInput(struct ChoiceState *) __asm__("RemainingCore48_00066AD0");
/* Every branch has its own return: the compiler then keeps the two equal
 * flag updates apart. */
u32 ProcessChoiceInput(struct ChoiceState *state)
{
    u32 changed = 0;
    u16 pressed = KeyState.pressed;

    if (pressed & 2) {
        if (state->mode != 10)
            RequestDefinitionRoute(1, 105);
        ResetDialogTextState();
        state->continuation = 0;
        state->choice = 0xFFFF;
        if (state->mode == 10)
            state->flags |= 256;
        else
            state->flags |= 64;
        return 1;
    } else if (pressed & 1) {
        if (state->mode != 10)
            RequestFixedDefinition(100);
        ResetDialogTextState();
        state->continuation = 0;
        state->choice = 0xFFFE;
        if (state->mode == 10)
            state->flags |= 256;
        else
            state->flags |= 64;
        return 1;
    } else {
        if (pressed & 16) {
            changed = 1;
            if (ChoiceView.selected < ChoiceView.count - 1)
                ChoiceView.selected++;
            else
                ChoiceView.selected = 0;
        } else if (pressed & 32) {
            changed = 1;
            if (ChoiceView.selected == 0)
                ChoiceView.selected = ChoiceView.count - 1;
            else
                ChoiceView.selected--;
        }
        if (changed) {
            RequestFixedDefinition(109);
            ResetDialogTextState();
            RenderDialogRecord(9, ChoiceView.selected);
            return 1;
        }
    }
    return 0;
}
