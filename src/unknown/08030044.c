typedef unsigned char u8;
typedef unsigned int u32;
struct SceneProgressContext { u8 *records; };
extern struct SceneProgressContext *gSceneProgress;

/* Byte stores may alias the published root; retain each observed reload. */
u32 InitializeSavedSelectorSlot(u32 slot, u32 selector, u32 enabled)
{
    u8 *first = gSceneProgress->records;
    u32 offset = slot * 12;
    /* Keep the initialized row offset live across all four root reloads. */
    first += offset;
    first[176] = 0;
    {
        u8 *second = gSceneProgress->records;
        second += offset;
        second[177] = enabled;
    }
    {
        u8 *third = gSceneProgress->records + offset;
        selector += 1;
        third[179] = selector;
    }
    {
        u8 *last = gSceneProgress->records;
        last += offset;
        last[178] = 0;
    }
    return 0;
}
