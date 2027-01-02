/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
typedef signed char s8;
struct Root {u8 gap[16];void *selected;};
struct State {struct Root *root;u16 flags;u16 current;u8 index;u8 continuation;u16 choice;u8 opaque[32];void *frame;void *dialog;};
struct Event {u16 state;u8 gap[18];u16 argument;};
struct View {void *selected;u8 gap[12];u8 mode;u8 kind;};
extern struct Root *gRoot;
extern struct View gTextContext;
extern void * AllocateTaskMemory(u32);
extern void FreeTaskMemory(void *);
extern u32 UpdateDialog(void);
extern int GetDialogChoice(void);
extern void SetCurrentDialog(void *);
extern void OpenDialog(void *,u8);
extern u8 ProcessInput(struct State *);
extern void AdvanceContinuation(struct State *);
extern void PrepareState(struct State *);

int AdvanceDialogSelectionState(void *unused,struct Event *event,struct State *state)
{
    u8 result;
    u16 event_state = event->state;
    u16 active_state = 260;
    switch (event_state) {
    case 1:
        if (state->frame) {
            FreeTaskMemory(state->frame);
            state->frame = 0;
        }
        if (state->dialog) {
            FreeTaskMemory(state->dialog);
            state->dialog = 0;
        }
        break;
    case 0:
        state->index = event->argument;
        state->root = gRoot;
        gTextContext.selected = state->root->selected;
        gTextContext.mode = 0;
        gTextContext.kind = 3;
        break;
    case 256:
        state->frame = AllocateTaskMemory(0x794);
        PrepareState(state);
        goto active;
    case 260:
        if ((u16)UpdateDialog()) {
            if (state->flags & 64) {
                state->continuation = 0;
                event->state = 259;
            } else {
                goto resume;
            }
        }
        break;
    case 262:
        if (state->flags & 128) {
            state->flags &= 0xff7f;
            event->state = 3;
        }
        break;
    case 261:
        if (ProcessInput(state)) {
            if (state->flags & 256) {
                state->flags &= 0xfeff;
                event->state = 265;
            } else goto active;
        }
        break;
    case 259:
        FreeTaskMemory(state->frame);
        state->frame = 0;
        state->current = state->choice;
        event->state = 262;
        break;
    case 265:
        state->dialog = AllocateTaskMemory(0xa04);
        OpenDialog(state->dialog,2);
        event->state = 266;
        break;
    case 266:
        if ((u16)UpdateDialog()) {
            result = GetDialogChoice();
            SetCurrentDialog(state->frame);
            FreeTaskMemory(state->dialog);
            state->dialog = 0;
            if ((s8)result < 0) {
resume:
                state->continuation = 1;
                event->state = 261;
            } else {
                if ((s8)result > 0) {
                    state->choice = 0xffff;
                    state->flags = 64;
                } else {
                    state->choice = 0xfffe;
                    state->flags |= 64;
                }
active:
                event->state = active_state;
            }
        }
        break;
    }
    AdvanceContinuation(state);
    return 0;
}
