#include "engine/tasks/task_tree.h"

extern u8 *MenuResponseWorkspace;
extern u32 ReadMenuResponseState(const void *state);
extern void RequestMenuResponseDefinition(u32 index);

static inline void SetState(void *state, u8 value)
{
    *(u8 *)state = value;
}

static inline void UpdateFromMenuResponse(u8 *controller_state)
{
    if ((u8)ReadMenuResponseState(MenuResponseWorkspace + 0x1a88) == 4) {
        RequestMenuResponseDefinition(100);
        SetState(controller_state, 60);
        MenuResponseWorkspace[0x446c] = 23;
    } else if ((u8)ReadMenuResponseState(MenuResponseWorkspace + 0x1a88) == 1) {
        RequestMenuResponseDefinition(104);
        SetState(controller_state, 62);
        MenuResponseWorkspace[0x446c] = 23;
    }
}

void CoreClosure31_0006D590(u8 *controller_state)
{
    u8 *state = controller_state;

    UpdateFromMenuResponse(state);
}
