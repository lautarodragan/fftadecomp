#include "abi/interfaces/081253cc_bindings.h"

void BeginSceneEntityTransition_081253CC(void)
{
    u32 selector = gSceneContentSave.selector;
    const struct SceneContentDefinition *definition = &gSceneContentDefinitions[selector];
    if (definition->flags & 4) {
        struct Unit *unit = FindUnitPoolRecordById(2);
        void *context = GetContentConsumerContext();
        if (ResolveContentConsumerSelection(context, unit) != 0)
            SetUnitStateEDBit7(unit, 1);
    }
    UpdateSceneEntityActions(255);
    gTitleResult.state = 0;
    gTitleResult.flags = (gTitleResult.flags & 0xfffe) | 2;
    gTitleResult.mode = 0;
}
